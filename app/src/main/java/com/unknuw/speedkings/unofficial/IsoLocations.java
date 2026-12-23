package com.unknuw.speedkings.unofficial;

import java.io.File;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Locale;
import java.util.Set;
import java.util.function.Predicate;

// Where the player's ISO may live (0.1.83): the internal SpeedKings
// folder, a SpeedKings folder on a removable volume (microSD / OTG,
// /storage/<volume>/SpeedKings), or one exact external file the player
// picked, which then wins over an older internal copy. Pure java.io so
// the ordering and the document-id resolution are host-testable; the
// launcher supplies the real /storage root and the strict validator.
final class IsoLocations {

    static final String INTERNAL_PREFIX = "/storage/emulated/0/";

    private IsoLocations() {}

    // A Storage Access Framework document id to a plain path, or null
    // when it cannot be resolved safely. "primary:Download/x.iso" is
    // internal storage; "1234-ABCD:Games/x.iso" is a removable volume;
    // some providers hand out "raw:/storage/...". Anything with a ".."
    // segment, an empty relative part, or a path outside /storage is
    // refused: the caller falls back to copying through the Uri.
    static String resolveDocumentPath(String docId) {
        if (docId == null) return null;
        int colon = docId.indexOf(':');
        if (colon <= 0) return null;
        String volume = docId.substring(0, colon);
        String rest = docId.substring(colon + 1);
        if (rest.isEmpty() || rest.startsWith("/") && !volume.equals("raw"))
            return null;
        if (volume.equals("raw")) {
            return isSafeStoragePath(rest) ? rest : null;
        }
        if (hasDotDot(rest)) return null;
        if (volume.equals("primary")) return INTERNAL_PREFIX + rest;
        if (!volume.matches("[A-Za-z0-9][A-Za-z0-9_-]*")) return null;
        return "/storage/" + volume + "/" + rest;
    }

    static boolean isSafeStoragePath(String path) {
        return path != null && path.startsWith("/storage/")
                && !path.equals("/storage/") && !hasDotDot(path)
                && path.indexOf('\\') < 0;
    }

    private static boolean hasDotDot(String path) {
        for (String seg : path.split("/"))
            if (seg.equals("..")) return true;
        return false;
    }

    // True for a path on a removable volume, false for internal.
    static boolean isExternalPath(String path) {
        return isSafeStoragePath(path)
                && !path.startsWith(INTERNAL_PREFIX)
                && !path.startsWith("/storage/self/");
    }

    // ISO candidates in scan order: internal SpeedKings folder first,
    // then each removable volume's SpeedKings folder, volumes and
    // files sorted so the choice is stable between launches.
    static List<File> scanCandidates(File storageRoot, File sharedDir) {
        List<File> out = new ArrayList<>();
        addIsos(out, sharedDir);
        File[] volumes = storageRoot != null ? storageRoot.listFiles() : null;
        if (volumes != null) {
            Arrays.sort(volumes, Comparator.comparing(File::getName));
            for (File volume : volumes) {
                String name = volume.getName();
                if (name.equals("emulated") || name.equals("self")
                        || !volume.isDirectory())
                    continue;
                addIsos(out, new File(volume, "SpeedKings"));
            }
        }
        return out;
    }

    private static void addIsos(List<File> out, File dir) {
        File[] files = dir != null ? dir.listFiles(
                (d, name) -> name.toLowerCase(Locale.US).endsWith(".iso"))
                : null;
        if (files == null) return;
        Arrays.sort(files, Comparator.comparing(File::getName));
        out.addAll(Arrays.asList(files));
    }

    // The explicitly picked ISO goes first (it must beat an older
    // internal copy), then the scan order, duplicates removed.
    static List<File> orderedCandidates(File chosen, List<File> scanned) {
        List<File> out = new ArrayList<>();
        Set<String> seen = new LinkedHashSet<>();
        if (chosen != null && seen.add(chosen.getAbsolutePath()))
            out.add(chosen);
        for (File f : scanned)
            if (seen.add(f.getAbsolutePath())) out.add(f);
        return out;
    }

    // First candidate that exists and validates, else null. A chosen
    // file that was removed or turned invalid simply falls through to
    // the next candidate instead of keeping MAIN lit on a stale path.
    static File choose(List<File> candidates, Predicate<File> valid) {
        for (File f : candidates)
            if (f != null && f.isFile() && valid.test(f)) return f;
        return null;
    }
}
