package com.unknuw.speedkings.unofficial;

import android.app.Activity;
import android.content.Intent;
import android.content.pm.PackageInfo;
import android.content.pm.PackageManager;
import android.content.pm.Signature;
import android.content.pm.SigningInfo;
import android.database.Cursor;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.LinearGradient;
import android.graphics.Paint;
import android.graphics.Path;
import android.graphics.Shader;
import android.graphics.Typeface;
import android.graphics.drawable.Drawable;
import android.graphics.drawable.GradientDrawable;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.os.Environment;
import android.os.Handler;
import android.os.Looper;
import android.provider.DocumentsContract;
import android.provider.OpenableColumns;
import android.provider.Settings;
import android.util.TypedValue;
import android.view.Gravity;
import android.view.View;
import android.widget.Button;
import android.widget.FrameLayout;
import android.widget.ImageView;
import android.widget.LinearLayout;
import android.widget.ProgressBar;
import android.widget.ScrollView;
import android.widget.TextView;
import android.widget.Toast;
import androidx.core.content.FileProvider;

import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.StandardCopyOption;
import java.security.MessageDigest;
import java.util.HashMap;
import java.util.HashSet;
import java.util.Map;
import java.util.Locale;
import java.util.Set;

// Pre-game launcher: pick the player's own Speed Kings (USA) ISO once.
// Internal picks are copied into the SpeedKings folder; a pick on a
// removable volume (microSD / OTG) whose path resolves is played in
// place, remembered in selected-iso.txt, and wins over an older
// internal copy. MAIN starts the game. Indonesian first,
// English from the language pill (bottom right).
//
// Layout (approved preview 0.1.57): the sunset and cover photos crossfade
// behind a dark left/bottom gradient, one left column carries everything -
// red accent, SPEED / KINGS, version, ISO status pill, the big red MAIN,
// PILIH ISO + BAGIKAN LOG side by side. The update pill sits bottom right,
// above the language pill, clear of Port by - UnknuwProjects at bottom left.
//
// The ISO copy never writes the destination directly: it goes to a .part
// file first and is renamed over the ISO only after the whole copy
// validates as an Xbox disc image. Writing the destination in place
// truncated a good ISO to 0 bytes when the picked file was the destination
// itself (0.1.1).
public class LauncherActivity extends Activity {

    private static final String SHARED = "/storage/emulated/0/SpeedKings";
    private static final String ISO_NAME = "Speed Kings (USA).iso";
    // The exact external ISO the player picked (one absolute path).
    // The native side reads the same file before its folder scan, so
    // launcher and game always agree which ISO boots. Saves, logs and
    // settings stay internal whatever this points at.
    private static final String SELECTED_ISO = "selected-iso.txt";
    private static final int REQ_ISO = 43;

    // Public repo whose GitHub Releases carry the update APKs. The repo is
    // not public yet: until it exists (or while offline) the check fails
    // quietly and no update pill ever shows. Change this one line when the
    // public repo is created.
    private static final String UPDATE_REPO = "UnknuwProjects/SpeedKings-Port-Android";

    private static final int RED = Color.rgb(227, 30, 36);
    private static final int GREEN = Color.rgb(74, 222, 128);
    private static final int AMBER = Color.rgb(251, 191, 36);

    private final Handler ui = new Handler(Looper.getMainLooper());
    private float scale = 1f;
    private boolean id = true;  // Indonesian by default, whatever the phone locale
    private volatile boolean copying;

    // background crossfade
    private ImageView bgFront, bgBack;
    private View[] dots;
    private int bgIndex = 0;
    private static final int[] BG_IMAGES = {
            R.drawable.launcher_sunset, R.drawable.launcher_cover};
    private final Runnable bgSwap = this::swapBackground;

    // column views (kept for the language toggle)
    private TextView subtitle, statusPill, noteText, langButton;
    private Button playButton, pickButton, shareButton;
    private int statusKind; // 0 ready, 1 warning, 2 busy
    private boolean isoReady; // a supported USA ISO is in the folder
    // validation cache: path -> "length:mtime:result", so onResume does
    // not re-hash the xbe every time the launcher comes forward
    private final Map<String, String> isoCache = new HashMap<>();

    // update state
    private static final int UPD_NONE = 0, UPD_AVAILABLE = 1,
            UPD_DOWNLOADING = 2, UPD_INFO = 3;
    private int updateState = UPD_NONE;
    private UpdateLogic.Release pendingRelease;
    private LinearLayout updatePill;
    private TextView updateTitle, updateSub;
    private ProgressBar updateBar;
    private FrameLayout whatsNewOverlay;
    private TextView whatsNewTitle, whatsNewVersion, whatsNewNotes;
    private Button whatsNewDownload, whatsNewLater;
    private File pendingInstall; // verified APK waiting for install permission

    private String L(String en, String idn) { return id ? idn : en; }
    private int dp(float v) { return Math.round(v * scale
            * getResources().getDisplayMetrics().density); }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        id = getSharedPreferences("launcher", MODE_PRIVATE)
                .getBoolean("indonesian", true);
        int heightDp = (int) (getResources().getDisplayMetrics().heightPixels
                / getResources().getDisplayMetrics().density);
        scale = Math.max(0.72f, Math.min(1.15f, heightDp / 480f));
        buildUi();
        askStorageAccess();
        refreshStatus();
        checkForUpdate();
    }

    @Override
    protected void onResume() {
        super.onResume();
        hideSystemBars();
        if (!copying) refreshStatus();
        ui.removeCallbacks(bgSwap);
        ui.postDelayed(bgSwap, 6000);
        // back from the "install unknown apps" settings with a verified
        // update waiting: hand it to the installer now
        if (pendingInstall != null && canInstallPackages()) {
            File apk = pendingInstall;
            pendingInstall = null;
            launchInstaller(apk);
        }
    }

    @Override
    protected void onPause() {
        super.onPause();
        ui.removeCallbacks(bgSwap);
        if (bgFront != null) bgFront.animate().cancel();
        if (bgBack != null) bgBack.animate().cancel();
    }

    @Override
    public void onWindowFocusChanged(boolean hasFocus) {
        super.onWindowFocusChanged(hasFocus);
        if (hasFocus) hideSystemBars();
    }

    @SuppressWarnings("deprecation")
    private void hideSystemBars() {
        getWindow().getDecorView().setSystemUiVisibility(
                View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY
                        | View.SYSTEM_UI_FLAG_FULLSCREEN
                        | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                        | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                        | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                        | View.SYSTEM_UI_FLAG_LAYOUT_STABLE);
    }

    private String appVersion() {
        try {
            String v = getPackageManager()
                    .getPackageInfo(getPackageName(), 0).versionName;
            return v != null ? v : "";
        } catch (Exception e) {
            return "";
        }
    }

    private long appVersionCode() {
        try {
            return getPackageManager()
                    .getPackageInfo(getPackageName(), 0).getLongVersionCode();
        } catch (Exception e) {
            return -1;
        }
    }

    // ---------------------------------------------------------------- UI

    private void buildUi() {
        FrameLayout root = new FrameLayout(this);
        root.setBackgroundColor(Color.BLACK);

        bgBack = backgroundImage(BG_IMAGES[1]);
        bgBack.setAlpha(0f);
        bgFront = backgroundImage(BG_IMAGES[0]);
        root.addView(bgBack, matchParent());
        root.addView(bgFront, matchParent());

        View shade = new View(this);
        shade.setBackground(shadeDrawable());
        root.addView(shade, matchParent());

        root.addView(buildColumn());
        root.addView(buildBottomBar());

        // Update pill: bottom right, stacked above the language pill.
        // The bottom bar is 56dp tall with the language pill at its base,
        // so a 64dp bottom margin clears it with a small gap.
        updatePill = buildUpdatePill();
        updatePill.setVisibility(View.GONE);
        int widthPx = getResources().getDisplayMetrics().widthPixels;
        FrameLayout.LayoutParams updLp = new FrameLayout.LayoutParams(
                Math.min(dp(380), (int) (widthPx * 0.42f)),
                FrameLayout.LayoutParams.WRAP_CONTENT,
                Gravity.BOTTOM | Gravity.END);
        updLp.bottomMargin = dp(64);
        updLp.rightMargin = dp(28);
        root.addView(updatePill, updLp);

        whatsNewOverlay = buildWhatsNew();
        whatsNewOverlay.setVisibility(View.GONE);
        root.addView(whatsNewOverlay, matchParent());

        setContentView(root);
        applyLanguage();
    }

    private FrameLayout.LayoutParams matchParent() {
        return new FrameLayout.LayoutParams(
                FrameLayout.LayoutParams.MATCH_PARENT,
                FrameLayout.LayoutParams.MATCH_PARENT);
    }

    private ImageView backgroundImage(int res) {
        ImageView iv = new ImageView(this);
        iv.setImageResource(res);
        iv.setScaleType(ImageView.ScaleType.CENTER_CROP);
        return iv;
    }

    // dark gradient from the left (behind the column) and from the bottom
    private Drawable shadeDrawable() {
        return new Drawable() {
            private final Paint paint = new Paint();
            @Override public void draw(Canvas c) {
                int w = getBounds().width(), h = getBounds().height();
                paint.setShader(new LinearGradient(0, 0, w * 0.66f, 0,
                        new int[]{Color.argb(205, 5, 5, 10),
                                  Color.argb(120, 5, 5, 10),
                                  Color.argb(0, 5, 5, 10)},
                        new float[]{0f, 0.55f, 1f}, Shader.TileMode.CLAMP));
                c.drawRect(0, 0, w, h, paint);
                paint.setShader(new LinearGradient(0, h * 0.55f, 0, h,
                        Color.argb(0, 5, 5, 10), Color.argb(190, 5, 5, 10),
                        Shader.TileMode.CLAMP));
                c.drawRect(0, 0, w, h, paint);
                paint.setShader(null);
            }
            @Override public void setAlpha(int a) {}
            @Override public void setColorFilter(android.graphics.ColorFilter f) {}
            @Override public int getOpacity() {
                return android.graphics.PixelFormat.TRANSLUCENT;
            }
        };
    }

    private View buildColumn() {
        int widthPx = getResources().getDisplayMetrics().widthPixels;
        int colWidth = Math.min(dp(440), (int) (widthPx * 0.46f));

        LinearLayout col = new LinearLayout(this);
        col.setOrientation(LinearLayout.VERTICAL);
        col.setPadding(dp(36), dp(26), dp(8), dp(64));

        col.addView(accentBar());

        TextView speed = titleText("SPEED", Color.WHITE);
        col.addView(speed, topMargin(dp(10)));
        col.addView(titleText("KINGS", RED));

        subtitle = text("", 15, Color.rgb(235, 235, 235), false);
        col.addView(subtitle, topMargin(dp(8)));

        statusPill = text("", 13.5f, GREEN, true);
        statusPill.setPadding(dp(14), dp(7), dp(14), dp(7));
        statusPill.setMaxLines(2);
        statusPill.setEllipsize(android.text.TextUtils.TruncateAt.END);
        col.addView(statusPill, topMargin(dp(10)));

        playButton = new Button(this);
        playButton.setTextSize(TypedValue.COMPLEX_UNIT_SP, 24 * scale);
        playButton.setTypeface(Typeface.DEFAULT_BOLD);
        playButton.setTextColor(Color.WHITE);
        playButton.setAllCaps(false);
        GradientDrawable playBg = new GradientDrawable(
                GradientDrawable.Orientation.TOP_BOTTOM,
                new int[]{Color.rgb(245, 45, 52), Color.rgb(205, 18, 28)});
        playBg.setCornerRadius(dp(14));
        playButton.setBackground(playBg);
        playButton.setElevation(dp(10)); // the glow under MAIN
        playButton.setStateListAnimator(null);
        playButton.setOnClickListener(v -> {
            if (copying) {
                toast(L("Wait for the ISO copy to finish",
                        "Tunggu salinan ISO selesai"));
                return;
            }
            if (!isoReady) {
                toast(L("Pick a valid Speed Kings (USA) ISO first",
                        "Pilih ISO Speed Kings (USA) yang valid dulu"));
                return;
            }
            Intent i = new Intent(this, MainActivity.class);
            i.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
            startActivity(i);
        });
        LinearLayout.LayoutParams playLp = new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT, dp(64));
        playLp.topMargin = dp(16);
        col.addView(playButton, playLp);

        LinearLayout row = new LinearLayout(this);
        row.setOrientation(LinearLayout.HORIZONTAL);
        pickButton = smallButton();
        pickButton.setOnClickListener(v -> {
            Intent i = new Intent(Intent.ACTION_OPEN_DOCUMENT);
            i.addCategory(Intent.CATEGORY_OPENABLE);
            i.setType("*/*");
            startActivityForResult(i, REQ_ISO);
        });
        shareButton = smallButton();
        shareButton.setOnClickListener(v -> shareNewestLog());
        row.addView(pickButton, weightLp(0));
        row.addView(shareButton, weightLp(dp(10)));
        LinearLayout.LayoutParams rowLp = new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT, dp(48));
        rowLp.topMargin = dp(12);
        col.addView(row, rowLp);

        noteText = text("", 13, Color.argb(220, 255, 255, 255), false);
        col.addView(noteText, topMargin(dp(12)));

        ScrollView scroll = new ScrollView(this);
        scroll.setVerticalScrollBarEnabled(false);
        scroll.addView(col, new ScrollView.LayoutParams(
                ScrollView.LayoutParams.MATCH_PARENT,
                ScrollView.LayoutParams.WRAP_CONTENT));
        FrameLayout.LayoutParams lp = new FrameLayout.LayoutParams(
                colWidth, FrameLayout.LayoutParams.MATCH_PARENT, Gravity.START);
        scroll.setLayoutParams(lp);
        return scroll;
    }

    private LinearLayout.LayoutParams topMargin(int top) {
        LinearLayout.LayoutParams lp = new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.WRAP_CONTENT,
                LinearLayout.LayoutParams.WRAP_CONTENT);
        lp.topMargin = top;
        return lp;
    }

    private LinearLayout.LayoutParams weightLp(int leftMargin) {
        LinearLayout.LayoutParams lp = new LinearLayout.LayoutParams(
                0, LinearLayout.LayoutParams.MATCH_PARENT, 1f);
        lp.leftMargin = leftMargin;
        return lp;
    }

    // the slanted red accent above SPEED
    private View accentBar() {
        View v = new View(this) {
            private final Paint paint = new Paint(Paint.ANTI_ALIAS_FLAG);
            @Override protected void onDraw(Canvas c) {
                paint.setColor(RED);
                Path p = new Path();
                float w = getWidth(), h = getHeight(), slant = h * 1.1f;
                p.moveTo(slant, 0);
                p.lineTo(w, 0);
                p.lineTo(w - slant, h);
                p.lineTo(0, h);
                p.close();
                c.drawPath(p, paint);
            }
        };
        v.setLayoutParams(new LinearLayout.LayoutParams(dp(58), dp(13)));
        return v;
    }

    private TextView titleText(String s, int color) {
        TextView t = text(s, 44, color, true);
        t.setIncludeFontPadding(false);
        t.setLineSpacing(0, 0.95f);
        t.setLetterSpacing(0.01f);
        return t;
    }

    private TextView text(String s, float sp, int color, boolean bold) {
        TextView t = new TextView(this);
        t.setText(s);
        t.setTextSize(TypedValue.COMPLEX_UNIT_SP, sp * scale);
        t.setTextColor(color);
        if (bold) t.setTypeface(Typeface.DEFAULT_BOLD);
        return t;
    }

    private Button smallButton() {
        Button b = new Button(this);
        b.setTextSize(TypedValue.COMPLEX_UNIT_SP, 14.5f * scale);
        b.setTypeface(Typeface.DEFAULT_BOLD);
        b.setTextColor(Color.WHITE);
        b.setAllCaps(false);
        GradientDrawable bg = new GradientDrawable();
        bg.setColor(Color.argb(205, 12, 12, 18));
        bg.setCornerRadius(dp(12));
        bg.setStroke(Math.max(1, dp(1)), Color.argb(160, 255, 255, 255));
        b.setBackground(bg);
        b.setStateListAnimator(null);
        return b;
    }

    private View buildBottomBar() {
        FrameLayout bar = new FrameLayout(this);
        FrameLayout.LayoutParams barLp = new FrameLayout.LayoutParams(
                FrameLayout.LayoutParams.MATCH_PARENT, dp(56), Gravity.BOTTOM);
        bar.setLayoutParams(barLp);
        bar.setPadding(dp(36), 0, dp(28), dp(16));

        TextView portBy = text("Port by - UnknuwProjects", 14, Color.WHITE, true);
        bar.addView(portBy, new FrameLayout.LayoutParams(
                FrameLayout.LayoutParams.WRAP_CONTENT,
                FrameLayout.LayoutParams.WRAP_CONTENT,
                Gravity.START | Gravity.BOTTOM));

        LinearLayout dotsRow = new LinearLayout(this);
        dotsRow.setOrientation(LinearLayout.HORIZONTAL);
        dotsRow.setGravity(Gravity.CENTER);
        dots = new View[BG_IMAGES.length];
        for (int i = 0; i < dots.length; i++) {
            dots[i] = new View(this);
            LinearLayout.LayoutParams dlp = new LinearLayout.LayoutParams(
                    dp(7), dp(7));
            dlp.leftMargin = dp(4);
            dlp.rightMargin = dp(4);
            dotsRow.addView(dots[i], dlp);
        }
        bar.addView(dotsRow, new FrameLayout.LayoutParams(
                FrameLayout.LayoutParams.WRAP_CONTENT,
                FrameLayout.LayoutParams.WRAP_CONTENT,
                Gravity.CENTER_HORIZONTAL | Gravity.BOTTOM));
        refreshDots();

        langButton = text("", 13.5f, Color.WHITE, false);
        langButton.setPadding(dp(16), dp(7), dp(16), dp(7));
        GradientDrawable langBg = new GradientDrawable();
        langBg.setColor(Color.argb(205, 12, 12, 18));
        langBg.setCornerRadius(dp(20));
        langBg.setStroke(Math.max(1, dp(1)), Color.argb(140, 255, 255, 255));
        langButton.setBackground(langBg);
        langButton.setOnClickListener(v -> {
            id = !id;
            getSharedPreferences("launcher", MODE_PRIVATE).edit()
                    .putBoolean("indonesian", id).apply();
            applyLanguage();
            refreshStatus();
        });
        bar.addView(langButton, new FrameLayout.LayoutParams(
                FrameLayout.LayoutParams.WRAP_CONTENT,
                FrameLayout.LayoutParams.WRAP_CONTENT,
                Gravity.END | Gravity.BOTTOM));
        return bar;
    }

    private void refreshDots() {
        for (int i = 0; i < dots.length; i++) {
            boolean active = i == bgIndex;
            GradientDrawable d = new GradientDrawable();
            d.setColor(active ? Color.WHITE : Color.argb(110, 255, 255, 255));
            d.setCornerRadius(dp(4));
            dots[i].setBackground(d);
            LinearLayout.LayoutParams lp =
                    (LinearLayout.LayoutParams) dots[i].getLayoutParams();
            lp.width = dp(active ? 22 : 7);
            dots[i].setLayoutParams(lp);
        }
    }

    private void swapBackground() {
        bgIndex = (bgIndex + 1) % BG_IMAGES.length;
        final ImageView incoming = bgBack, outgoing = bgFront;
        incoming.setImageResource(BG_IMAGES[bgIndex]);
        incoming.setAlpha(0f);
        incoming.animate().alpha(1f).setDuration(900).withEndAction(() -> {
            outgoing.setAlpha(0f);
            bgFront = incoming;
            bgBack = outgoing;
        }).start();
        refreshDots();
        ui.postDelayed(bgSwap, 6000);
    }

    private void applyLanguage() {
        subtitle.setText("Port Android  •  Xbox 2003  •  " + appVersion());
        playButton.setText("▶   " + L("PLAY", "MAIN"));
        pickButton.setText(L("PICK ISO", "PILIH ISO"));
        shareButton.setText(L("SHARE LOG", "BAGIKAN LOG"));
        noteText.setText(L(
                "No game data is included — use your own Speed Kings (USA) ISO.",
                "Data game tidak disertakan — pakai ISO Speed Kings (USA) milikmu."));
        langButton.setText(id ? "Bahasa Indonesia" : "English");
        renderUpdatePill();
        renderWhatsNew();
    }

    // ------------------------------------------------------------- status

    private void setStatus(String msg, int kind) {
        statusKind = kind;
        int color = kind == 0 ? GREEN : kind == 1 ? AMBER : Color.WHITE;
        statusPill.setText("●  " + msg);
        statusPill.setTextColor(color);
        GradientDrawable bg = new GradientDrawable();
        bg.setColor(Color.argb(200, 8, 18, 12));
        bg.setCornerRadius(dp(20));
        bg.setStroke(Math.max(1, dp(1)), color);
        statusPill.setBackground(bg);
    }

    private void refreshStatus() {
        if (statusPill == null || copying) return;
        File chosen = chosenIso();
        java.util.List<File> candidates = IsoLocations.orderedCandidates(
                chosen, IsoLocations.scanCandidates(
                        new File("/storage"), new File(SHARED)));
        File ready = IsoLocations.choose(candidates,
                f -> validateIso(f) == IsoValidator.Result.OK);
        isoReady = ready != null;
        updatePlayButton();
        if (ready != null) {
            boolean external = IsoLocations.isExternalPath(
                    ready.getAbsolutePath());
            // A remembered external ISO that is gone (card pulled)
            // falls back to whatever valid ISO remains; say so instead
            // of silently booting a different copy than the player set.
            boolean chosenGone = chosen != null && !chosen.isFile()
                    && !ready.equals(chosen);
            String where = external
                    ? L("external storage", "penyimpanan luar")
                    : L("internal", "internal");
            String note = chosenGone
                    ? L(" \u2022 external removed", " \u2022 luar lepas") : "";
            setStatus(L("ISO ready \u2022 " + where + " \u2022 "
                            + mb(ready.length()) + note,
                        "ISO siap \u2022 " + where + " \u2022 "
                            + mb(ready.length()) + note), 0);
            return;
        }
        for (File f : candidates) {
            if (!f.isFile()) continue;
            // an .iso is there but the native side would reject it: say
            // exactly why here instead of booting to a black screen (#1)
            setStatus(isoProblem(validateIso(f)), 1);
            return;
        }
        if (chosen != null) {
            setStatus(L("External ISO not found \u2022 tap PICK ISO",
                        "ISO luar tidak ditemukan \u2022 ketuk PILIH ISO"), 1);
        } else {
            setStatus(L("No ISO yet \u2022 tap PICK ISO",
                        "Belum ada ISO \u2022 ketuk PILIH ISO"), 1);
        }
    }

    // The remembered external pick, or null. Read fresh every refresh
    // so pulling the card is noticed on the next onResume.
    private File chosenIso() {
        try {
            File f = new File(SHARED, SELECTED_ISO);
            if (!f.isFile()) return null;
            String path = new String(Files.readAllBytes(f.toPath()),
                    StandardCharsets.UTF_8).trim();
            int nl = path.indexOf('\n');
            if (nl >= 0) path = path.substring(0, nl).trim();
            return IsoLocations.isSafeStoragePath(path)
                    ? new File(path) : null;
        } catch (Exception e) {
            return null;
        }
    }

    // Remember (or clear, with null) the external pick. Written via a
    // .part rename so a crash mid-write cannot leave a half path the
    // native side would chase. Only called after the new ISO has
    // validated, so an invalid pick never replaces the old choice.
    private boolean saveChosenIso(String path) {
        try {
            File dir = new File(SHARED);
            if (!dir.exists() && !dir.mkdirs()) return false;
            File dest = new File(dir, SELECTED_ISO);
            if (path == null) return !dest.exists() || dest.delete();
            File part = new File(dir, SELECTED_ISO + ".part");
            Files.write(part.toPath(),
                    (path + "\n").getBytes(StandardCharsets.UTF_8));
            Files.move(part.toPath(), dest.toPath(),
                    StandardCopyOption.REPLACE_EXISTING);
            return true;
        } catch (Exception e) {
            return false;
        }
    }

    // MAIN only lights up for a supported ISO; while copying it stays off.
    private void updatePlayButton() {
        if (playButton == null) return;
        boolean on = isoReady && !copying;
        playButton.setEnabled(on);
        playButton.setAlpha(on ? 1f : 0.45f);
    }

    // Why an ISO will not boot, in the player's words.
    private String isoProblem(IsoValidator.Result r) {
        switch (r) {
            case WRONG_RELEASE:
                return L("Wrong release ISO \u2014 use the Speed Kings (USA) Xbox disc",
                         "ISO rilis lain \u2014 pakai Speed Kings (USA) Xbox");
            case NO_XBE:
                return L("ISO has no default.xbe \u2014 not Speed Kings (USA)",
                         "ISO tanpa default.xbe \u2014 bukan Speed Kings (USA)");
            case CORRUPT:
                return L("ISO damaged or incomplete \u2014 copy the .iso again",
                         "ISO rusak atau tidak lengkap \u2014 salin ulang file .iso");
            default:
                return L("Not an Xbox ISO \u2014 pick the extracted .iso",
                         "Bukan ISO Xbox \u2014 pilih file .iso hasil ekstrak");
        }
    }

    private IsoValidator.Result validateIso(File f) {
        String stamp = f.length() + ":" + f.lastModified();
        String cached = isoCache.get(f.getAbsolutePath());
        if (cached != null && cached.startsWith(stamp + ":"))
            return IsoValidator.Result.valueOf(
                    cached.substring(stamp.length() + 1));
        IsoValidator.Result r = IsoValidator.validate(f);
        isoCache.put(f.getAbsolutePath(), stamp + ":" + r.name());
        return r;
    }

    // ------------------------------------------------------------- update

    private LinearLayout buildUpdatePill() {
        LinearLayout pill = new LinearLayout(this);
        pill.setOrientation(LinearLayout.VERTICAL);
        pill.setPadding(dp(16), dp(12), dp(16), dp(12));
        GradientDrawable bg = new GradientDrawable();
        bg.setColor(Color.argb(215, 10, 10, 16));
        bg.setCornerRadius(dp(18));
        bg.setStroke(Math.max(1, dp(1.2f)), RED);
        pill.setBackground(bg);
        pill.setOnClickListener(v -> {
            if (updateState == UPD_AVAILABLE || updateState == UPD_INFO)
                showWhatsNew();
        });

        updateTitle = text("", 17, Color.WHITE, true);
        pill.addView(updateTitle);
        updateSub = text("", 13, Color.argb(215, 255, 255, 255), false);
        pill.addView(updateSub, topMargin(dp(2)));

        updateBar = new ProgressBar(this, null,
                android.R.attr.progressBarStyleHorizontal);
        updateBar.setMax(100);
        updateBar.setProgressTintList(
                android.content.res.ColorStateList.valueOf(RED));
        updateBar.setProgressBackgroundTintList(
                android.content.res.ColorStateList.valueOf(
                        Color.argb(90, 255, 255, 255)));
        updateBar.setVisibility(View.GONE);
        LinearLayout.LayoutParams barLp = new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT, dp(8));
        barLp.topMargin = dp(8);
        pill.addView(updateBar, barLp);
        return pill;
    }

    private void renderUpdatePill() {
        if (updatePill == null) return;
        if (updateState == UPD_NONE || pendingRelease == null) {
            updatePill.setVisibility(View.GONE);
            return;
        }
        updatePill.setVisibility(View.VISIBLE);
        if (updateState == UPD_AVAILABLE) {
            updateTitle.setText(L("⬇  New version available  •  ",
                                  "⬇  Versi baru tersedia  •  ")
                    + pendingRelease.version);
            updateSub.setText(L("Tap to download & install",
                                "Ketuk untuk download & pasang"));
            updateBar.setVisibility(View.GONE);
        } else if (updateState == UPD_INFO) {
            updateTitle.setText(L("Public release  •  ",
                                  "Rilis publik  •  ")
                    + pendingRelease.version);
            updateSub.setText(L("This beta is newer — tap for info",
                                "Beta ini lebih baru — ketuk untuk info"));
            updateBar.setVisibility(View.GONE);
        }
        // while downloading the progress callback owns the texts
    }

    // Silent check when the launcher opens. Any failure - repo not public
    // yet (404), offline, rate limited, no .apk asset, not newer - simply
    // leaves the pill hidden.
    private void checkForUpdate() {
        // the .beta side-by-side build never offers the public APK:
        // different package, so it could only confuse or fail install
        if (getPackageName().endsWith(".beta")) return;
        new Thread(() -> {
            try {
                HttpURLConnection conn = (HttpURLConnection) new URL(
                        "https://api.github.com/repos/" + UPDATE_REPO
                                + "/releases/latest").openConnection();
                conn.setConnectTimeout(8000);
                conn.setReadTimeout(8000);
                conn.setRequestProperty("Accept", "application/vnd.github+json");
                conn.setRequestProperty("User-Agent", "SpeedKings-Android");
                if (conn.getResponseCode() != 200) return;
                String json;
                try (InputStream in = conn.getInputStream()) {
                    ByteArrayOutputStream out = new ByteArrayOutputStream();
                    byte[] buf = new byte[16384];
                    int n;
                    while ((n = in.read(buf)) > 0) out.write(buf, 0, n);
                    json = out.toString(StandardCharsets.UTF_8.name());
                }
                UpdateLogic.Release release = UpdateLogic.parseLatestRelease(json);
                if (release == null) return;
                int offer = UpdateLogic.updateOffer(release, appVersion(),
                        appVersionCode());
                if (offer == UpdateLogic.OFFER_NONE) return;
                runOnUiThread(() -> {
                    if (updateState != UPD_NONE) return;
                    pendingRelease = release;
                    updateState = offer == UpdateLogic.OFFER_INSTALL
                            ? UPD_AVAILABLE : UPD_INFO;
                    renderUpdatePill();
                });
            } catch (Exception e) {
                // offline or repo missing: stay silent
            }
        }).start();
    }

    private FrameLayout buildWhatsNew() {
        FrameLayout overlay = new FrameLayout(this);
        overlay.setBackgroundColor(Color.argb(170, 0, 0, 0));
        overlay.setOnClickListener(v -> overlay.setVisibility(View.GONE));

        LinearLayout card = new LinearLayout(this);
        card.setOrientation(LinearLayout.VERTICAL);
        card.setPadding(dp(24), dp(20), dp(24), dp(20));
        GradientDrawable bg = new GradientDrawable();
        bg.setColor(Color.rgb(18, 18, 24));
        bg.setCornerRadius(dp(18));
        bg.setStroke(Math.max(1, dp(1)), Color.argb(90, 255, 255, 255));
        card.setBackground(bg);
        card.setOnClickListener(v -> { /* taps on the card stay here */ });

        whatsNewTitle = text("", 20, Color.WHITE, true);
        card.addView(whatsNewTitle);
        whatsNewVersion = text("", 14, RED, true);
        card.addView(whatsNewVersion, topMargin(dp(4)));

        whatsNewNotes = text("", 14, Color.argb(230, 255, 255, 255), false);
        ScrollView notesScroll = new ScrollView(this);
        notesScroll.addView(whatsNewNotes);
        int widthPx = getResources().getDisplayMetrics().widthPixels;
        int heightPx = getResources().getDisplayMetrics().heightPixels;
        LinearLayout.LayoutParams notesLp = new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT,
                Math.min(dp(220), (int) (heightPx * 0.42f)));
        notesLp.topMargin = dp(12);
        card.addView(notesScroll, notesLp);

        LinearLayout row = new LinearLayout(this);
        row.setOrientation(LinearLayout.HORIZONTAL);
        whatsNewLater = smallButton();
        whatsNewLater.setOnClickListener(
                v -> whatsNewOverlay.setVisibility(View.GONE));
        whatsNewDownload = new Button(this);
        whatsNewDownload.setTextSize(TypedValue.COMPLEX_UNIT_SP, 15 * scale);
        whatsNewDownload.setTypeface(Typeface.DEFAULT_BOLD);
        whatsNewDownload.setTextColor(Color.WHITE);
        whatsNewDownload.setAllCaps(false);
        GradientDrawable dlBg = new GradientDrawable();
        dlBg.setColor(RED);
        dlBg.setCornerRadius(dp(12));
        whatsNewDownload.setBackground(dlBg);
        whatsNewDownload.setStateListAnimator(null);
        whatsNewDownload.setOnClickListener(v -> {
            whatsNewOverlay.setVisibility(View.GONE);
            downloadUpdate();
        });
        row.addView(whatsNewLater, weightLp(0));
        row.addView(whatsNewDownload, weightLp(dp(10)));
        LinearLayout.LayoutParams rowLp = new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT, dp(50));
        rowLp.topMargin = dp(16);
        card.addView(row, rowLp);

        FrameLayout.LayoutParams cardLp = new FrameLayout.LayoutParams(
                Math.min(dp(560), (int) (widthPx * 0.82f)),
                FrameLayout.LayoutParams.WRAP_CONTENT, Gravity.CENTER);
        overlay.addView(card, cardLp);
        return overlay;
    }

    private void renderWhatsNew() {
        if (whatsNewTitle == null) return;
        boolean infoOnly = updateState == UPD_INFO;
        whatsNewTitle.setText(infoOnly
                ? L("Release info", "Info rilis")
                : L("What's new", "Versi baru tersedia"));
        whatsNewDownload.setText(infoOnly
                ? L("This beta is newer", "Beta ini lebih baru")
                : L("Download & install", "Download & Pasang"));
        whatsNewDownload.setEnabled(!infoOnly);
        whatsNewDownload.setAlpha(infoOnly ? 0.45f : 1f);
        whatsNewLater.setText(infoOnly
                ? L("Close", "Tutup") : L("Later", "Nanti"));
        if (pendingRelease != null) {
            whatsNewVersion.setText(L("Version ", "Versi ")
                    + pendingRelease.version
                    + (pendingRelease.apkSize > 0
                            ? "  •  " + mb(pendingRelease.apkSize) : ""));
            String notes = UpdateLogic.shortNotes(pendingRelease.notes, 1200);
            whatsNewNotes.setText(notes.isEmpty()
                    ? L("Bug fixes and improvements.",
                        "Perbaikan bug dan peningkatan.")
                    : notes);
        }
    }

    private void showWhatsNew() {
        renderWhatsNew();
        whatsNewOverlay.setVisibility(View.VISIBLE);
    }

    private void downloadUpdate() {
        if (pendingRelease == null || updateState != UPD_AVAILABLE) return;
        final UpdateLogic.Release release = pendingRelease;
        updateState = UPD_DOWNLOADING;
        updatePill.setVisibility(View.VISIBLE);
        updateBar.setVisibility(View.VISIBLE);
        updateBar.setProgress(0);
        updateTitle.setText(L("⬇  Downloading update…  0%",
                              "⬇  Mengunduh update…  0%"));
        updateSub.setText(L("Don't close the app", "Jangan tutup aplikasi"));

        new Thread(() -> {
            File dir = new File(getCacheDir(), "updates");
            File part = new File(dir, "update.apk.part");
            File apk = new File(dir, "update.apk");
            try {
                if (!dir.exists() && !dir.mkdirs())
                    throw new Exception("cannot create updates dir");
                HttpURLConnection conn = (HttpURLConnection)
                        new URL(release.apkUrl).openConnection();
                conn.setConnectTimeout(15000);
                conn.setReadTimeout(30000);
                conn.setRequestProperty("User-Agent", "SpeedKings-Android");
                if (conn.getResponseCode() != 200)
                    throw new Exception("HTTP " + conn.getResponseCode());
                long total = conn.getContentLengthLong();
                if (total <= 0) total = release.apkSize;
                long done = 0;
                int shownPct = -1;
                try (InputStream in = conn.getInputStream();
                     FileOutputStream fos = new FileOutputStream(part)) {
                    byte[] buf = new byte[65536];
                    int n;
                    while ((n = in.read(buf)) > 0) {
                        fos.write(buf, 0, n);
                        done += n;
                        int pct = total > 0 ? (int) (done * 100 / total) : -1;
                        if (pct != shownPct) {
                            shownPct = pct;
                            final int p = pct;
                            final long d = done;
                            runOnUiThread(() -> {
                                if (p >= 0) {
                                    updateBar.setProgress(p);
                                    updateTitle.setText(L(
                                            "⬇  Downloading update…  " + p + "%",
                                            "⬇  Mengunduh update…  " + p + "%"));
                                }
                                updateSub.setText(mb(d) + L(
                                        "  •  don't close the app",
                                        "  •  jangan tutup aplikasi"));
                            });
                        }
                    }
                    fos.flush();
                    fos.getFD().sync();
                }
                if (part.length() <= 0) throw new Exception("empty download");
                if (release.apkSize > 0 && part.length() != release.apkSize)
                    throw new Exception("size mismatch");
                Files.move(part.toPath(), apk.toPath(),
                        StandardCopyOption.REPLACE_EXISTING);
                String problem = verifyUpdateApk(apk);
                if (problem != null) {
                    apk.delete();
                    throw new Exception(problem);
                }
                runOnUiThread(() -> {
                    updateState = UPD_AVAILABLE;
                    renderUpdatePill();
                    if (canInstallPackages()) {
                        launchInstaller(apk);
                    } else {
                        pendingInstall = apk;
                        toast(L("Allow installing apps, then come back",
                                "Izinkan pasang aplikasi, lalu kembali"));
                        try {
                            startActivity(new Intent(
                                    Settings.ACTION_MANAGE_UNKNOWN_APP_SOURCES,
                                    Uri.parse("package:" + getPackageName())));
                        } catch (Exception e) {
                            pendingInstall = null;
                            toast(L("Could not open install settings",
                                    "Pengaturan pasang gagal dibuka"));
                        }
                    }
                });
            } catch (Exception e) {
                part.delete();
                runOnUiThread(() -> {
                    // fail safe: the pill comes back, nothing was installed
                    updateState = UPD_AVAILABLE;
                    renderUpdatePill();
                    toast(L("Update failed — tap the pill to retry",
                            "Update gagal — ketuk pill untuk coba lagi"));
                });
            }
        }).start();
    }

    private boolean canInstallPackages() {
        return Build.VERSION.SDK_INT < 26
                || getPackageManager().canRequestPackageInstalls();
    }

    // The downloaded APK must be this same app: same package, same signer,
    // and a higher version code. Anything else is rejected before install.
    private String verifyUpdateApk(File apk) {
        try {
            if (apk.length() <= 0) return "empty file";
            PackageManager pm = getPackageManager();
            PackageInfo archive = pm.getPackageArchiveInfo(apk.getAbsolutePath(),
                    PackageManager.GET_SIGNING_CERTIFICATES);
            if (archive == null) return "not an APK";
            if (!getPackageName().equals(archive.packageName))
                return "different package";
            PackageInfo installed = pm.getPackageInfo(getPackageName(),
                    PackageManager.GET_SIGNING_CERTIFICATES);
            if (archive.getLongVersionCode() <= installed.getLongVersionCode())
                return "version not newer";
            Set<String> archiveSigners = signerHashes(archive.signingInfo);
            Set<String> installedSigners = signerHashes(installed.signingInfo);
            if (archiveSigners.isEmpty() || !archiveSigners.equals(installedSigners))
                return "different signer";
            return null;
        } catch (Exception e) {
            return "verification failed";
        }
    }

    private Set<String> signerHashes(SigningInfo info) throws Exception {
        Set<String> out = new HashSet<>();
        if (info == null) return out;
        Signature[] signers = info.getApkContentsSigners();
        if (signers == null) return out;
        MessageDigest sha = MessageDigest.getInstance("SHA-256");
        for (Signature s : signers) {
            byte[] digest = sha.digest(s.toByteArray());
            StringBuilder hex = new StringBuilder();
            for (byte b : digest) hex.append(String.format(Locale.US, "%02x", b));
            out.add(hex.toString());
        }
        return out;
    }

    private void launchInstaller(File apk) {
        try {
            Uri uri = FileProvider.getUriForFile(this,
                    getPackageName() + ".fileprovider", apk);
            Intent i = new Intent(Intent.ACTION_VIEW);
            i.setDataAndType(uri, "application/vnd.android.package-archive");
            i.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION
                    | Intent.FLAG_ACTIVITY_NEW_TASK);
            startActivity(i);
        } catch (Exception e) {
            toast(L("Could not start the installer",
                    "Pemasang gagal dibuka"));
        }
    }

    // ------------------------------------------------------------ ISO/log

    private void toast(String s) {
        Toast.makeText(this, s, Toast.LENGTH_LONG).show();
    }

    // share the newest log from SpeedKings/logs through the system
    // share sheet (bug reports); copied to cache for FileProvider
    private void shareNewestLog() {
        try {
            File dir = new File(SHARED, "logs");
            File[] logs = dir.listFiles((d, n) -> n.endsWith(".log"));
            if (logs == null || logs.length == 0) {
                toast(L("No log yet - play once first",
                        "Belum ada log - main dulu sekali"));
                return;
            }
            File newest = logs[0];
            for (File f : logs)
                if (f.lastModified() > newest.lastModified()) newest = f;
            File outDir = new File(getCacheDir(), "shared");
            outDir.mkdirs();
            File out = new File(outDir, newest.getName());
            try (FileInputStream in = new FileInputStream(newest);
                 FileOutputStream o = new FileOutputStream(out)) {
                byte[] buf = new byte[65536];
                int n;
                while ((n = in.read(buf)) > 0) o.write(buf, 0, n);
            }
            Uri uri = FileProvider.getUriForFile(this,
                    getPackageName() + ".fileprovider", out);
            Intent i = new Intent(Intent.ACTION_SEND);
            i.setType("text/plain");
            i.putExtra(Intent.EXTRA_STREAM, uri);
            i.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION);
            startActivity(Intent.createChooser(i, L("Share log", "Bagikan log")));
        } catch (Exception e) {
            toast(L("Could not share log", "Log gagal dibagikan"));
        }
    }

    // As strict as the native side: XDVDFS volume, root default.xbe, and
    // its SHA-1 must be the supported USA release (see IsoValidator);
    // IsoLocations orders internal, removable-volume and chosen files.

    private static String mb(long bytes) {
        return String.format(Locale.US, "%.0f MB", bytes / 1048576.0);
    }

    private void askStorageAccess() {
        if (Build.VERSION.SDK_INT >= 30 && !Environment.isExternalStorageManager()) {
            try {
                startActivity(new Intent(
                        Settings.ACTION_MANAGE_APP_ALL_FILES_ACCESS_PERMISSION,
                        Uri.parse("package:" + getPackageName())));
            } catch (Exception e) {
                startActivity(new Intent(
                        Settings.ACTION_MANAGE_ALL_FILES_ACCESS_PERMISSION));
            }
        }
    }

    // The picked document's real path when it resolves to a plain
    // file under /storage: internal ("primary:..."), a removable
    // volume ("1234-ABCD:..." microSD / OTG), or a provider's
    // "raw:/storage/..." id. Null when it cannot be resolved safely;
    // those picks fall back to copying through the Uri.
    private String pickedPath(Uri uri) {
        try {
            if ("file".equals(uri.getScheme())) {
                String path = uri.getPath();
                return IsoLocations.isSafeStoragePath(path) ? path : null;
            }
            return IsoLocations.resolveDocumentPath(
                    DocumentsContract.getDocumentId(uri));
        } catch (Exception e) {
            return null;
        }
    }

    private long pickedSize(Uri uri) {
        try (Cursor c = getContentResolver().query(uri,
                new String[]{OpenableColumns.SIZE}, null, null, null)) {
            if (c != null && c.moveToFirst() && !c.isNull(0)) return c.getLong(0);
        } catch (Exception e) {
            // size unknown: progress falls back to bytes copied
        }
        return -1;
    }

    private void setCopying(boolean on) {
        copying = on;
        runOnUiThread(() -> {
            pickButton.setEnabled(!on);
            updatePlayButton();
        });
    }

    @Override
    protected void onActivityResult(int requestCode, int resultCode,
                                    Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        if (requestCode != REQ_ISO || resultCode != RESULT_OK
                || data == null || data.getData() == null)
            return;
        Uri uri = data.getData();
        File dir = new File(SHARED);
        File dest = new File(dir, ISO_NAME);
        String path = pickedPath(uri);

        // Picked the ISO already in the SpeedKings folder: it is the
        // destination, so there is nothing to copy - just validate it.
        // A valid pick here also clears any remembered external ISO,
        // so what the player just chose is what boots.
        if (path != null) {
            try {
                if (new File(path).getCanonicalPath()
                        .equals(dest.getCanonicalPath())) {
                    IsoValidator.Result r = validateIso(dest);
                    if (r == IsoValidator.Result.OK) {
                        saveChosenIso(null);
                        toast(L("That ISO is already in place - tap PLAY",
                                "ISO itu sudah di tempatnya - ketuk MAIN"));
                    } else {
                        toast(isoProblem(r));
                    }
                    refreshStatus();
                    return;
                }
            } catch (Exception e) {
                // fall through: external check / .part copy below
            }
        }

        // A pick on a removable volume that resolves to a real file
        // is played in place - no 637 MB copy into internal storage.
        // It is validated first and only then remembered, so a bad
        // pick never replaces the previous choice. If the resolved
        // path turns out unreadable, fall back to the copy flow and
        // say so.
        if (path != null && IsoLocations.isExternalPath(path)) {
            File external = new File(path);
            if (external.isFile() && external.canRead()) {
                setCopying(true);
                setStatus(L("Checking external ISO...",
                            "Memeriksa ISO penyimpanan luar..."), 2);
                new Thread(() -> {
                    IsoValidator.Result r = validateIso(external);
                    runOnUiThread(() -> {
                        setCopying(false);
                        if (r == IsoValidator.Result.OK
                                && saveChosenIso(path)) {
                            toast(L("External ISO used directly - tap PLAY",
                                    "ISO penyimpanan luar dipakai langsung - ketuk MAIN"));
                        } else if (r == IsoValidator.Result.OK) {
                            toast(L("Could not remember the external ISO - allow all-files access",
                                    "ISO luar gagal diingat - izinkan akses semua file"));
                        } else {
                            toast(isoProblem(r));
                        }
                        refreshStatus();
                    });
                }).start();
                return;
            }
            toast(L("External path not readable directly - copying to internal",
                    "Path luar tidak terbaca langsung - menyalin ke internal"));
        } else if (path == null) {
            // Provider gave no resolvable path (some OTG/cloud
            // providers): the copy flow below is the honest fallback.
            toast(L("Location cannot be played in place - copying to internal",
                    "Lokasi tidak bisa dimainkan langsung - menyalin ke internal"));
        }

        startCopy(uri, dir, dest);
    }

    // Copy a picked ISO into the internal SpeedKings folder via a
    // .part file, replacing the destination only after the whole
    // copy validates. A successful copy clears any remembered
    // external ISO: the copy the player just made is what boots.
    private void startCopy(Uri uri, File dir, File dest) {
        setCopying(true);
        setStatus(L("Copying ISO...", "Menyalin ISO..."), 2);
        new Thread(() -> {
            File part = new File(dir, ISO_NAME + ".part");
            try {
                if (!dir.exists() && !dir.mkdirs())
                    throw new Exception("cannot create " + SHARED);
                long total = pickedSize(uri);
                long done = 0;
                long shownPct = -1;
                long shownBytes = 0;
                try (InputStream in = getContentResolver().openInputStream(uri);
                     FileOutputStream fos = new FileOutputStream(part)) {
                    if (in == null) throw new Exception("cannot open picked file");
                    byte[] buf = new byte[1 << 20];
                    int n;
                    while ((n = in.read(buf)) > 0) {
                        fos.write(buf, 0, n);
                        done += n;
                        long pct = total > 0 ? done * 100 / total : -1;
                        if (pct >= 0 ? pct != shownPct
                                     : done - shownBytes >= (16 << 20)) {
                            shownPct = pct;
                            shownBytes = done;
                            final String msg = pct >= 0
                                    ? L("Copying ISO... " + pct + "%",
                                        "Menyalin ISO... " + pct + "%")
                                    : L("Copying ISO... " + mb(done),
                                        "Menyalin ISO... " + mb(done));
                            runOnUiThread(() -> setStatus(msg, 2));
                        }
                    }
                    fos.flush();
                    fos.getFD().sync();
                }
                IsoValidator.Result picked = IsoValidator.validate(part);
                if (picked != IsoValidator.Result.OK) {
                    part.delete();
                    runOnUiThread(() -> {
                        setCopying(false);
                        // the old ISO (if any) is untouched; refreshStatus
                        // re-reads the folder and keeps MAIN honest
                        refreshStatus();
                        toast(isoProblem(picked));
                    });
                    return;
                }
                // whole copy validated: only now replace the destination
                Files.move(part.toPath(), dest.toPath(),
                        StandardCopyOption.REPLACE_EXISTING);
                saveChosenIso(null);
                final long size = dest.length();
                runOnUiThread(() -> {
                    setCopying(false);
                    toast(L("ISO copied (" + mb(size) + ") - tap PLAY",
                            "ISO tersalin (" + mb(size) + ") - ketuk MAIN"));
                    refreshStatus();
                });
            } catch (Exception e) {
                part.delete();
                runOnUiThread(() -> {
                    setCopying(false);
                    setStatus(L("Copy failed - allow all-files access, retry",
                                "Gagal menyalin - izinkan akses semua file, coba lagi"), 1);
                    toast(L("Copy failed, allow all-files access and retry",
                            "Gagal menyalin, izinkan akses semua file lalu coba lagi"));
                });
            }
        }).start();
    }
}
