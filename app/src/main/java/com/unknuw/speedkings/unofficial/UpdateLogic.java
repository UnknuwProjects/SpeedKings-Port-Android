package com.unknuw.speedkings.unofficial;

import java.util.ArrayList;
import java.util.List;
import java.util.Locale;

// Pure update logic: version comparison and GitHub "latest release"
// parsing. No Android imports on purpose, so it can be host-tested with
// plain javac/java. The network, download and install steps live in
// LauncherActivity.
final class UpdateLogic {

    private UpdateLogic() {}

    static final class Release {
        String tag = "";        // e.g. "v1.0.1"
        String version = "";    // tag without the leading v, e.g. "1.0.1"
        String name = "";       // release title
        String notes = "";      // release body (markdown)
        String apkUrl = "";     // browser_download_url of the chosen .apk
        String apkName = "";
        long apkSize = -1;
    }

    // "v1.0.1" -> "1.0.1"; anything else is returned trimmed as-is.
    static String stripV(String version) {
        if (version == null) return "";
        String v = version.trim();
        if ((v.startsWith("v") || v.startsWith("V")) && v.length() > 1
                && Character.isDigit(v.charAt(1)))
            v = v.substring(1);
        return v;
    }

    // Numeric dotted comparison: 1.0 == 1.0.0, 0.1.57 < 1.0.0, a trailing
    // suffix on a part ("1.0.1-beta") counts as its number only.
    // Returns <0, 0 or >0 like Comparable.
    static int compareVersions(String a, String b) {
        int[] pa = parts(a), pb = parts(b);
        int n = Math.max(pa.length, pb.length);
        for (int i = 0; i < n; i++) {
            int x = i < pa.length ? pa[i] : 0;
            int y = i < pb.length ? pb[i] : 0;
            if (x != y) return x < y ? -1 : 1;
        }
        return 0;
    }

    private static int[] parts(String version) {
        String v = stripV(version);
        if (v.isEmpty()) return new int[0];
        String[] raw = v.split("\\.");
        int[] out = new int[raw.length];
        for (int i = 0; i < raw.length; i++) {
            String digits = "";
            for (int j = 0; j < raw[i].length(); j++) {
                char c = raw[i].charAt(j);
                if (Character.isDigit(c)) digits += c;
                else break;
            }
            try {
                out[i] = digits.isEmpty() ? 0 : Integer.parseInt(digits);
            } catch (NumberFormatException e) {
                out[i] = 0;
            }
        }
        return out;
    }

    static boolean isNewer(String releaseVersion, String currentVersion) {
        if (releaseVersion == null || releaseVersion.trim().isEmpty()) return false;
        return compareVersions(releaseVersion, currentVersion) > 0;
    }

    // Parse the GitHub releases/latest JSON. Returns null when the body is
    // not a release (404 {"message":"Not Found"}, rate limit, garbage) or
    // when it carries no downloadable .apk asset. Among .apk assets a
    // plain build wins over a "-compat" one.
    static Release parseLatestRelease(String json) {
        if (json == null || json.isEmpty()) return null;
        String tag = jsonString(json, "tag_name");
        if (tag == null || tag.isEmpty()) return null;
        Release r = new Release();
        r.tag = tag;
        r.version = stripV(tag);
        String name = jsonString(json, "name");
        r.name = name != null ? name : tag;
        String body = jsonString(json, "body");
        r.notes = body != null ? body : "";

        // walk the assets array object by object
        int assetsAt = json.indexOf("\"assets\"");
        if (assetsAt < 0) return null;
        List<String> objects = jsonObjects(json.substring(assetsAt));
        Release best = null;
        for (String obj : objects) {
            String url = jsonString(obj, "browser_download_url");
            String assetName = jsonString(obj, "name");
            if (url == null || assetName == null) continue;
            if (!assetName.toLowerCase(Locale.US).endsWith(".apk")) continue;
            if (!url.startsWith("https://")) continue;
            Release cand = new Release();
            cand.apkUrl = url;
            cand.apkName = assetName;
            cand.apkSize = jsonLong(obj, "size");
            if (best == null
                    || (isCompat(best.apkName) && !isCompat(cand.apkName)))
                best = cand;
        }
        if (best == null) return null;
        r.apkUrl = best.apkUrl;
        r.apkName = best.apkName;
        r.apkSize = best.apkSize;
        return r;
    }

    private static boolean isCompat(String assetName) {
        return assetName.toLowerCase(Locale.US).contains("compat");
    }

    // Short plain-text notes for the What's New card: markdown headings,
    // links and images flattened, blank runs collapsed, capped.
    static String shortNotes(String body, int maxChars) {
        if (body == null) return "";
        String s = body.replace("\r\n", "\n");
        s = s.replaceAll("!\\[[^\\]]*\\]\\([^)]*\\)", "");      // images
        s = s.replaceAll("\\[([^\\]]+)\\]\\([^)]*\\)", "$1");   // links -> text
        StringBuilder out = new StringBuilder();
        boolean lastBlank = true;
        for (String line : s.split("\n")) {
            String t = line.trim()
                    .replaceAll("^#{1,6}\\s*", "")
                    .replaceAll("^[-*+]\\s+", "• ")
                    .replace("**", "").replace("__", "").replace("`", "");
            if (t.isEmpty()) {
                if (!lastBlank && out.length() > 0) out.append('\n');
                lastBlank = true;
                continue;
            }
            if (out.length() > 0 && !lastBlank) out.append('\n');
            out.append(t);
            lastBlank = false;
            if (out.length() >= maxChars) break;
        }
        String result = out.toString().trim();
        if (result.length() > maxChars)
            result = result.substring(0, maxChars).trim() + "…";
        return result;
    }

    // --- minimal JSON reading (just enough for the releases API) ---

    // First "key": "value" string in the text, unescaped; null if absent.
    static String jsonString(String json, String key) {
        int at = json.indexOf("\"" + key + "\"");
        if (at < 0) return null;
        int colon = json.indexOf(':', at + key.length() + 2);
        if (colon < 0) return null;
        int i = colon + 1;
        while (i < json.length() && Character.isWhitespace(json.charAt(i))) i++;
        if (i >= json.length() || json.charAt(i) != '"') return null; // null/number/object
        StringBuilder sb = new StringBuilder();
        for (i++; i < json.length(); i++) {
            char c = json.charAt(i);
            if (c == '"') return sb.toString();
            if (c == '\\' && i + 1 < json.length()) {
                char e = json.charAt(++i);
                switch (e) {
                    case 'n': sb.append('\n'); break;
                    case 'r': sb.append('\r'); break;
                    case 't': sb.append('\t'); break;
                    case 'b': sb.append('\b'); break;
                    case 'f': sb.append('\f'); break;
                    case 'u':
                        if (i + 4 < json.length()) {
                            try {
                                sb.append((char) Integer.parseInt(
                                        json.substring(i + 1, i + 5), 16));
                                i += 4;
                            } catch (NumberFormatException ex) {
                                sb.append('u');
                            }
                        } else {
                            sb.append('u');
                        }
                        break;
                    default: sb.append(e); break; // \" \\ \/ and friends
                }
            } else {
                sb.append(c);
            }
        }
        return null; // unterminated
    }

    static long jsonLong(String json, String key) {
        int at = json.indexOf("\"" + key + "\"");
        if (at < 0) return -1;
        int colon = json.indexOf(':', at + key.length() + 2);
        if (colon < 0) return -1;
        int i = colon + 1;
        while (i < json.length() && Character.isWhitespace(json.charAt(i))) i++;
        int start = i;
        if (i < json.length() && json.charAt(i) == '-') i++;
        while (i < json.length() && Character.isDigit(json.charAt(i))) i++;
        if (i == start) return -1;
        try {
            return Long.parseLong(json.substring(start, i));
        } catch (NumberFormatException e) {
            return -1;
        }
    }

    // Top-level {...} objects of the first [...] array in the text,
    // string-aware so braces inside strings do not split an object.
    static List<String> jsonObjects(String text) {
        List<String> out = new ArrayList<>();
        int open = text.indexOf('[');
        if (open < 0) return out;
        int depth = 0, start = -1;
        boolean inString = false, escaped = false;
        for (int i = open; i < text.length(); i++) {
            char c = text.charAt(i);
            if (inString) {
                if (escaped) escaped = false;
                else if (c == '\\') escaped = true;
                else if (c == '"') inString = false;
                continue;
            }
            if (c == '"') inString = true;
            else if (c == '{') {
                if (depth == 0) start = i;
                depth++;
            } else if (c == '}') {
                depth--;
                if (depth == 0 && start >= 0) {
                    out.add(text.substring(start, i + 1));
                    start = -1;
                }
            } else if (c == ']' && depth == 0) {
                break;
            }
        }
        return out;
    }
}
