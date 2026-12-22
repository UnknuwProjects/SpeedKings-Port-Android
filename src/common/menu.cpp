// The in-game panel: a gear button opens settings (graphics, touch,
// language) and the FPS meter.
// everything here works, nothing is decorative-only.
#include "common/menu.h"

#include <imgui.h>

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdio>
#include <string>

#include "app/app.h"
#include "common/aspect.h"
#include "common/controls.h"
#include "common/gpu_info.h"
#include "common/graphics_preset.h"
#include "common/gyro_calibration.h"
#include "common/meter.h"
#include "common/options.h"
#include "common/pad_panel_logic.h"
#include "common/panel_gestures.h"
#include "common/save_button_logic.h"
#include "common/stats.h"
#include "common/ui_tick.h"
#include "game/cheats.h"
#include "game/translate.h"
#include "build_info.h"
#include "host.h"

namespace game {
namespace {

bool g_open = false;
int g_tab = 0;  // Cheat/Bahasa/Grafis/Rasio/Kontrol
gestures::DragScroll g_scroll;  // drag-the-text scrolling, panel_gestures.h
bool g_scroll_top = false;      // tab just changed: rows start at the top
bool g_nav_focus = false;       // gamepad: focus the tab on open/tab switch
bool g_dirty = false;       // settings changed, save debounced (below)
bool g_was_open = false;    // panel-open edge: snapshot restart fields
savebtn::RestartFields g_restart_at_open;
enum class CalState { Idle, Instruct, Sampling, FailedMoved, FailedNotFlat, Done };
CalState g_cal = CalState::Idle;
gyrocal::Sampler g_cal_sampler;
savebtn::RestartFields RestartNow() {
    return {Opt().language, app::Get().render_percent, app::Get().vsync,
            Opt().aspect_ratio, Opt().ultrawide};
}
double g_last_change = 0;
std::string g_gpu_name;

bool Id() { return Opt().language == 1; }
const char* L(const char* en, const char* id) { return Id() ? id : en; }


// SK panel theme: near-black glass, racing red accents, white text -
// the same language as the touch overlay and the game's own menus
void PushPanelStyle() {
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.03f, 0.03f, 0.05f, 0.97f));
    ImGui::PushStyleColor(ImGuiCol_TitleBg, ImVec4(0.35f, 0.03f, 0.05f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_TitleBgActive, ImVec4(0.55f, 0.05f, 0.07f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.10f, 0.10f, 0.13f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4(0.16f, 0.10f, 0.12f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4(0.25f, 0.06f, 0.08f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_CheckMark, ImVec4(0.89f, 0.12f, 0.14f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_SliderGrab, ImVec4(0.89f, 0.12f, 0.14f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, ImVec4(1.0f, 0.25f, 0.25f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.14f, 0.05f, 0.07f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.45f, 0.06f, 0.08f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.65f, 0.08f, 0.10f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_Separator, ImVec4(0.89f, 0.12f, 0.14f, 0.55f));
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.96f, 0.96f, 0.97f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_TextDisabled, ImVec4(0.62f, 0.62f, 0.66f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarBg, ImVec4(0.05f, 0.05f, 0.07f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrab, ImVec4(0.55f, 0.05f, 0.07f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabHovered, ImVec4(0.75f, 0.08f, 0.10f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabActive, ImVec4(0.89f, 0.12f, 0.14f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 10.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 6.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.5f);
    ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarSize, 26.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarRounding, 8.0f);
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.89f, 0.12f, 0.14f, 0.8f));
    ImGui::PushStyleColor(ImGuiCol_NavHighlight, ImVec4(1.0f, 0.35f, 0.38f, 1.0f));
}
void PopPanelStyle() {
    ImGui::PopStyleVar(5);
    ImGui::PopStyleColor(22);
}

// PES-style rows (0.1.39): every setting is one aligned row, label in
// the left column, its control in the right column, and at most one
// short description line under it. The 0.1.38 panel stacked controls
// over paragraph-long descriptions that filled the whole screen.
constexpr float kLabelCol = 0.40f;  // share of the row the label owns
// 0.1.71: halfway between 0.1.69's small rows and 0.1.70's 2.0 scale,
// which made segmented labels and the aspect choices overlap.
constexpr float kPanelFontScale = 1.45f;

// category header (0.1.41, PES-style layout in SK colours): a solid
// racing-red bar, the section title left in white, its purpose
// right-aligned in pale pink on the same line. Both are drawn text at
// fixed offsets (the 0.1.39 SameLine purpose landed on the title), the
// purpose is dropped when it would not fit, and the Dummy reserves
// exactly the bar's height, so nothing can overlap.
void Section(const char* title, const char* purpose) {
    ImGui::Spacing();
    ImVec2 p = ImGui::GetCursorScreenPos();
    float line_h = ImGui::GetTextLineHeight();
    float h = line_h * 1.6f;
    float w = ImGui::GetContentRegionAvail().x;
    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilledMultiColor(p, ImVec2(p.x + w, p.y + h),
                                IM_COL32(150, 14, 20, 255), IM_COL32(80, 7, 12, 255),
                                IM_COL32(80, 7, 12, 255), IM_COL32(150, 14, 20, 255));
    float ty = p.y + (h - line_h) * 0.5f;
    dl->PushClipRect(p, ImVec2(p.x + w - 12.0f, p.y + h), true);
    dl->AddText(ImVec2(p.x + 20.0f, ty), IM_COL32(255, 255, 255, 255), title);
    float purpose_w = ImGui::CalcTextSize(purpose).x;
    if (20.0f + ImGui::CalcTextSize(title).x + 32.0f + purpose_w < w - 20.0f)
        dl->AddText(ImVec2(p.x + w - 20.0f - purpose_w, ty),
                    IM_COL32(255, 205, 208, 255), purpose);
    dl->PopClipRect();
    ImGui::Dummy(ImVec2(w, h));
    ImGui::Spacing();
}
// one short line under a row, never a paragraph
void Desc(const char* text) {
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
    ImGui::TextWrapped("%s", text);
    ImGui::PopStyleColor();
}
// start a setting row: label left, cursor parked at the control column.
// Returns the control column width.
float RowLabel(const char* label) {
    float avail = ImGui::GetContentRegionAvail().x;
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(label);
    ImGui::SameLine(avail * kLabelCol);
    return avail * (1.0f - kLabelCol);
}
// hairline between setting rows, PES-style
void RowLine() {
    ImGui::PushStyleColor(ImGuiCol_Separator, ImVec4(1.0f, 1.0f, 1.0f, 0.10f));
    ImGui::Separator();
    ImGui::PopStyleColor();
}
// toggle row: label left, a drawn switch flush at the right edge
// (red track + white knob on, grey track off), description under it
bool ToggleRow(const char* label, const char* id, bool* v, const char* desc) {
    const float avail = ImGui::GetContentRegionAvail().x;
    const float sw_w = 104.0f, sw_h = 56.0f;
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(label);
    ImGui::SameLine(avail - sw_w);
    ImVec2 p = ImGui::GetCursorScreenPos();
    bool clicked = ImGui::InvisibleButton(id, ImVec2(sw_w, sw_h));
    if (clicked) *v = !*v;
    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(p, ImVec2(p.x + sw_w, p.y + sw_h),
                      *v ? IM_COL32(200, 22, 28, 255) : IM_COL32(58, 58, 66, 255),
                      sw_h * 0.5f);
    float knob_x = p.x + (*v ? sw_w - sw_h * 0.5f : sw_h * 0.5f);
    dl->AddCircleFilled(ImVec2(knob_x, p.y + sw_h * 0.5f), sw_h * 0.5f - 5.0f,
                        IM_COL32(255, 255, 255, 255));
    if (desc) Desc(desc);
    RowLine();
    return clicked;
}


// Meter FPS + Watermark on ONE compact row (Connor 2026-12-21: the
// three stacked rows pushed the FPS line off the panel): switch,
// MERGE|PISAH, and the PISAH place only while apart. No watermark
// on/off - it follows the meter.
bool MeterWatermarkRow(const char* meter_label, bool* show_fps,
                       int* wm_mode, int* wm_pos,
                       const char* const* pos_opts) {
    bool changed = false;
    const float h = 56.0f;
    ImDrawList* dl = ImGui::GetWindowDrawList();
    auto seg = [&](const char* id, const char* const* opts, int count,
                   int* sel, float cell_w) {
        ImVec2 p = ImGui::GetCursorScreenPos();
        float w = cell_w * float(count);
        dl->AddRectFilled(p, ImVec2(p.x + w, p.y + h),
                          IM_COL32(38, 38, 44, 255), h * 0.5f);
        ImVec2 a(p.x + cell_w * float(*sel) + 3.0f, p.y + 3.0f);
        ImVec2 b(p.x + cell_w * float(*sel + 1) - 3.0f, p.y + h - 3.0f);
        dl->AddRectFilled(a, b, IM_COL32(200, 22, 28, 255), (h - 6.0f) * 0.5f);
        for (int i = 0; i < count; i++) {
            if (i) ImGui::SameLine(0, 0);
            ImGui::PushID(id); ImGui::PushID(i);
            if (ImGui::InvisibleButton("##seg1", ImVec2(cell_w, h)) && *sel != i) {
                *sel = i; changed = true;
            }
            ImGui::PopID(); ImGui::PopID();
            ImVec2 ts = ImGui::CalcTextSize(opts[i]);
            dl->AddText(ImVec2(p.x + cell_w * (float(i) + 0.5f) - ts.x * 0.5f,
                               p.y + (h - ImGui::GetTextLineHeight()) * 0.5f),
                        IM_COL32(255, 255, 255, 255), opts[i]);
        }
    };
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(meter_label);
    ImGui::SameLine(0, 16.0f);
    {
        const float sw_w = 104.0f;
        ImVec2 p = ImGui::GetCursorScreenPos();
        if (ImGui::InvisibleButton("##show_fps1", ImVec2(sw_w, h))) {
            *show_fps = !*show_fps; changed = true;
        }
        dl->AddRectFilled(p, ImVec2(p.x + sw_w, p.y + h),
                          *show_fps ? IM_COL32(200, 22, 28, 255)
                                    : IM_COL32(58, 58, 66, 255), h * 0.5f);
        float kx = p.x + (*show_fps ? sw_w - h * 0.5f : h * 0.5f);
        dl->AddCircleFilled(ImVec2(kx, p.y + h * 0.5f), h * 0.5f - 5.0f,
                            IM_COL32(255, 255, 255, 255));
    }
    ImGui::SameLine(0, 36.0f);
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted("Watermark");
    ImGui::SameLine(0, 16.0f);
    const char* wm_opts[2] = {"MERGE", "PISAH"};
    seg("##wm1", wm_opts, 2, wm_mode, 150.0f);
    if (*wm_mode == 1) {
        ImGui::SameLine(0, 24.0f);
        seg("##wmpos1", pos_opts, 3, wm_pos, 150.0f);
    }
    RowLine();
    return changed;
}

// segmented row: label left, a pill of choices flush at the right edge
// (red segment = picked, dark = the rest), same height as the toggle
// switches. Disabled rows stay visible but dimmed and untappable, so
// the layout never jumps when a choice stops applying.
bool SegmentedRow(const char* label, const char* id, const char* const* opts,
                  int count, int* sel, bool enabled) {
    const float avail = ImGui::GetContentRegionAvail().x;
    const float seg_h = 56.0f;
    float widest = 0.0f;
    for (int i = 0; i < count; i++)
        widest = std::max(widest, ImGui::CalcTextSize(opts[i]).x);
    // Grow past the old fixed cap when the labels need it (KIRI /
    // TENGAH / KANAN in the half-width FPS column), but never into
    // the row label: at least a small gap stays between them.
    const float wanted = std::max(std::min(avail * 0.54f, 520.0f),
                                  float(count) * (widest + 40.0f));
    const float room = std::max(avail - ImGui::CalcTextSize(label).x - 24.0f,
                                avail * 0.45f);
    const float seg_w = std::min({wanted, room, 680.0f});
    const float cell_w = seg_w / float(count);
    ImGui::AlignTextToFramePadding();
    if (!enabled)
        ImGui::PushStyleColor(ImGuiCol_Text,
                              ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
    ImGui::TextUnformatted(label);
    if (!enabled) ImGui::PopStyleColor();
    ImGui::SameLine(avail - seg_w);
    ImVec2 p = ImGui::GetCursorScreenPos();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(p, ImVec2(p.x + seg_w, p.y + seg_h),
                      IM_COL32(38, 38, 44, 255), seg_h * 0.5f);
    if (*sel >= 0 && *sel < count) {
        ImVec2 a(p.x + cell_w * float(*sel) + 3.0f, p.y + 3.0f);
        ImVec2 b(p.x + cell_w * float(*sel + 1) - 3.0f, p.y + seg_h - 3.0f);
        dl->AddRectFilled(a, b,
                          enabled ? IM_COL32(200, 22, 28, 255)
                                  : IM_COL32(96, 34, 38, 255),
                          (seg_h - 6.0f) * 0.5f);
    }
    bool clicked = false;
    if (enabled) {
        for (int i = 0; i < count; i++) {
            if (i) ImGui::SameLine(0, 0);
            ImGui::PushID(id);
            ImGui::PushID(i);
            if (ImGui::InvisibleButton("##seg", ImVec2(cell_w, seg_h)) && *sel != i) {
                *sel = i;
                clicked = true;
            }
            ImGui::PopID();
            ImGui::PopID();
        }
    } else {
        ImGui::Dummy(ImVec2(seg_w, seg_h));
    }
    const float line_h = ImGui::GetTextLineHeight();
    for (int i = 0; i < count; i++) {
        ImVec2 ts = ImGui::CalcTextSize(opts[i]);
        dl->PushClipRect(ImVec2(p.x + cell_w * float(i) + 4.0f, p.y),
                         ImVec2(p.x + cell_w * float(i + 1) - 4.0f, p.y + seg_h),
                         true);
        dl->AddText(ImVec2(p.x + cell_w * (float(i) + 0.5f) - ts.x * 0.5f,
                           p.y + (seg_h - line_h) * 0.5f),
                    enabled ? IM_COL32(255, 255, 255, 255)
                            : IM_COL32(150, 150, 156, 255),
                    opts[i]);
        dl->PopClipRect();
    }
    RowLine();
    return clicked;
}

// a gamepad source's player-facing name (controls.h sources: SDL button
// values, the two triggers, or none)
const char* PadSourceName(int src) {
    switch (src) {
        case controls::kPadNone: return L("(none)", "(kosong)");
        case controls::kPadTrigL: return "LT";
        case controls::kPadTrigR: return "RT";
        case 0: return "A";
        case 1: return "B";
        case 2: return "X";
        case 3: return "Y";
        case 4: return "Back";
        case 5: return "Guide";
        case 6: return "Start";
        case 7: return "L3";
        case 8: return "R3";
        case 9: return "LB";
        case 10: return "RB";
        case 11: return L("D-Pad Up", "D-Pad Atas");
        case 12: return L("D-Pad Down", "D-Pad Bawah");
        case 13: return L("D-Pad Left", "D-Pad Kiri");
        case 14: return L("D-Pad Right", "D-Pad Kanan");
        case 15: return "Share";
        case 16: return "Paddle R1";
        case 17: return "Paddle L1";
        case 18: return "Paddle R2";
        case 19: return "Paddle L2";
        case 20: return "Touchpad";
        default: return "Misc";
    }
}

// the remappable game functions, panel order: label + controls::Action
struct BindRow { const char* en; const char* id; int action; };
constexpr BindRow kBindRows[] = {
    {"GAS", "GAS", controls::kA},
    {"BRAKE (front)", "REM (depan)", controls::kX},
    {"SLIDE (rear brake)", "SLIDE (rem belakang)", controls::kRT},
    {"ATTACK", "SERANG", controls::kB},
    {"DUCK", "REBAH", controls::kY},
    {"BOOST", "BOOST", controls::kWhite},
    {"TRICK", "TRIK", controls::kLT},
    {"CAMERA", "KAMERA", controls::kBack},
    {"PAUSE", "PAUSE", controls::kStart},
    {"STEER LEFT", "BELOK KIRI", controls::kStickLeft},
    {"STEER RIGHT", "BELOK KANAN", controls::kStickRight},
    {"LEAN FORWARD", "CONDONG", controls::kDUp},
    {"WHEELIE", "WHEELIE", controls::kDDown},
    {"MENU LEFT", "MENU KIRI", controls::kDLeft},
    {"MENU RIGHT", "MENU KANAN", controls::kDRight},
};

double g_capture_since = 0;  // when the current binding capture started
int g_drag_spot = -1;        // layout editor: button being dragged, or -1
float g_drag_dx = 0, g_drag_dy = 0;  // grab offset from its centre, fractions
bool g_pinching = false;     // layout editor: two fingers sizing a button
int g_pinch_spot = -1;
float g_pinch_start_dist = 0, g_pinch_start_scale = 1;  // px, spot scale

// the touch layout editor's bar + gestures, drawn over the live overlay
// while controls::LayoutEdit() is on and the panel is closed. One
// finger drags a button to move it; two fingers pinching on a button
// size it (0.1.40, Connor: no size slider, pinch only); the bar's one
// slider is opacity.
void LayoutEditorUi(float W, float H) {
    controls::Profile& prof = controls::Prof();
    int& sel = controls::LayoutSelected();
    if (sel < 0 || sel >= controls::kSpotCount) sel = 2;
    ImGuiIO& io = ImGui::GetIO();

    PushPanelStyle();
    ImGui::SetNextWindowPos(ImVec2(W * 0.5f, H * 0.06f), ImGuiCond_Always, ImVec2(0.5f, 0));
    ImGui::SetNextWindowSize(ImVec2(std::min(W * 0.58f, 900.0f), 0), ImGuiCond_Always);
    ImGui::Begin(L("Arrange touch buttons", "Atur tombol sentuh"), nullptr,
                 ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize |
                     ImGuiWindowFlags_NoMove | ImGuiWindowFlags_AlwaysAutoResize);
    ImGui::SetWindowFontScale(1.60f);
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(10.0f, 12.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(10.0f, 8.0f));
    // selected button + its size on one line, the gesture hint under it
    controls::Spot& spot = prof.spot[sel];
    ImGui::TextColored(ImVec4(1.0f, 0.35f, 0.35f, 1.0f), "%s: %s - %s %d%%",
                       L("Selected", "Terpilih"),
                       Id() ? controls::kSpotDefs[sel].label_id
                            : controls::kSpotDefs[sel].label_en,
                       L("Size", "Ukuran"), int(spot.s * 100.0f + 0.5f));
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
    ImGui::TextWrapped("%s", L("Drag with one finger to move. Pinch with two fingers on a button to size it.",
                               "Seret satu jari untuk memindah. Cubit dua jari pada tombol untuk mengubah ukurannya."));
    ImGui::PopStyleColor();
    ImGui::Separator();
    // label column left, slider fills the rest of the row, value in %
    const float label_w = ImGui::CalcTextSize(L("Opacity", "Opasitas")).x + 24.0f;
    int op_pct = int(spot.o * 100.0f + 0.5f);
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(L("Opacity", "Opasitas"));
    ImGui::SameLine(label_w);
    ImGui::SetNextItemWidth(-1.0f);
    if (ImGui::SliderInt("##opacity", &op_pct, 10, 100, "%d%%")) {
        spot.o = op_pct / 100.0f;
        controls::ClampSpot(spot);
        g_dirty = true;
        g_last_change = ImGui::GetTime();
    }
    ImGui::Separator();
    // three equal buttons filling the row, Done in racing red
    const float avail = ImGui::GetContentRegionAvail().x;
    const float btn_w = (avail - 20.0f) / 3.0f;
    const float btn_h = ImGui::GetTextLineHeight() * 2.0f;
    if (ImGui::Button(L("Reset this", "Reset ini"), ImVec2(btn_w, btn_h))) {
        controls::ResetSpot(prof, sel);
        g_dirty = true;
        g_last_change = ImGui::GetTime();
    }
    ImGui::SameLine();
    if (ImGui::Button(L("Reset all", "Reset semua"), ImVec2(btn_w, btn_h))) {
        controls::ResetSpots(prof);
        g_dirty = true;
        g_last_change = ImGui::GetTime();
    }
    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.55f, 0.05f, 0.07f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.75f, 0.08f, 0.10f, 1.0f));
    if (ImGui::Button(L("Done", "Selesai"), ImVec2(btn_w, btn_h))) {
        controls::LayoutEdit() = false;
        g_drag_spot = -1;
        g_pinching = false;
        app::Save();
        g_dirty = false;
    }
    ImGui::PopStyleColor(2);
    ImGui::PopStyleVar(2);
    bool bar_wants_mouse = io.WantCaptureMouse;
    ImVec2 bar_pos = ImGui::GetWindowPos(), bar_size = ImGui::GetWindowSize();
    ImGui::End();
    PopPanelStyle();

    // pinch: two fingers on a button size it. The pinch's midpoint
    // picks the button (nearest centre within a generous reach, so
    // two fingers spread around a small button still land on it) and
    // selects it; the size then follows the fingers' distance ratio
    // from where the pinch started, centre fixed. A pinch starting on
    // the editor bar is the bar's (opacity slider), never a resize.
    float fingers[4][2];
    int finger_count = touch::EditorFingers(fingers, 4);
    if (finger_count >= 2) {
        float dx = (fingers[0][0] - fingers[1][0]) * W;
        float dy = (fingers[0][1] - fingers[1][1]) * H;
        float dist = std::sqrt(dx * dx + dy * dy);
        if (!g_pinching) {
            float mx = (fingers[0][0] + fingers[1][0]) * 0.5f;
            float my = (fingers[0][1] + fingers[1][1]) * 0.5f;
            bool on_bar = mx * W >= bar_pos.x && mx * W <= bar_pos.x + bar_size.x &&
                          my * H >= bar_pos.y && my * H <= bar_pos.y + bar_size.y;
            int best = -1;
            float best_d = 1e9f;
            if (!on_bar)
                for (int i = 0; i < controls::kSpotCount; i++) {
                    float ddx = (mx - prof.spot[i].x) * (W / H), ddy = my - prof.spot[i].y;
                    float d = std::sqrt(ddx * ddx + ddy * ddy);
                    float reach = std::max(controls::kSpotDefs[i].r * prof.spot[i].s * 2.2f,
                                           110.0f / H);
                    if (d <= reach && d < best_d) { best_d = d; best = i; }
                }
            if (best >= 0 && dist > 1.0f) {
                sel = best;
                g_pinching = true;
                g_pinch_spot = best;
                g_pinch_start_dist = dist;
                g_pinch_start_scale = prof.spot[best].s;
                g_drag_spot = -1;  // the pinch owns both fingers now
            }
        }
        if (g_pinching) {
            controls::Spot& sp = prof.spot[g_pinch_spot];
            sp.s = gestures::PinchScale(g_pinch_start_scale, g_pinch_start_dist, dist);
            controls::ClampSpot(sp);
            g_dirty = true;
            g_last_change = ImGui::GetTime();
        }
    } else if (g_pinching) {
        // a finger lifted: size is final and saved; the remaining
        // finger does not become a drag (drag starts on a fresh press)
        g_pinching = false;
        g_drag_spot = -1;
        app::Save();
        g_dirty = false;
    }

    // drag: a press near a button picks it (nearest centre wins), motion
    // moves it with the grab offset kept, release saves. One finger
    // only: with two down the pinch above owns the gesture.
    if (finger_count < 2 && ImGui::IsMouseClicked(0) && !bar_wants_mouse) {
        float mx = io.MousePos.x / W, my = io.MousePos.y / H;
        int best = -1;
        float best_d = 1e9f;
        for (int i = 0; i < controls::kSpotCount; i++) {
            float dx = (mx - prof.spot[i].x) * (W / H), dy = my - prof.spot[i].y;
            float d = std::sqrt(dx * dx + dy * dy);
            float reach = std::max(controls::kSpotDefs[i].r * prof.spot[i].s * 1.25f,
                                   44.0f / H);
            if (d <= reach && d < best_d) { best_d = d; best = i; }
        }
        if (best >= 0) {
            sel = best;
            g_drag_spot = best;
            g_drag_dx = prof.spot[best].x - mx;
            g_drag_dy = prof.spot[best].y - my;
        }
    }
    if (g_drag_spot >= 0 && finger_count >= 2) {
        g_drag_spot = -1;  // second finger down: no longer a one-finger drag
        app::Save();
        g_dirty = false;
    }
    if (g_drag_spot >= 0) {
        if (ImGui::IsMouseDown(0)) {
            controls::Spot& sp = prof.spot[g_drag_spot];
            sp.x = io.MousePos.x / W + g_drag_dx;
            sp.y = io.MousePos.y / H + g_drag_dy;
            controls::ClampSpot(sp);
            // the MENU gear owns the top-right corner; a button parked
            // under it could never be pressed, so keep centres below it
            if (sp.y <= 0.15f && sp.x >= 1.0f - 0.15f * H / W) sp.y = 0.16f;
        } else {
            g_drag_spot = -1;
            app::Save();
            g_dirty = false;
        }
    }
    if (g_dirty && ImGui::GetTime() - g_last_change > 0.5) {
        app::Save();
        g_dirty = false;
    }
}

}  // namespace

void SetGpuName(const char* name) { g_gpu_name = name ? name : ""; }
const char* GpuName() { return g_gpu_name.c_str(); }
bool PanelOpen() { return g_open; }

void MenuUi(double fps) {
    Options& o = Opt();
    ApplyUnlockAll();  // cheat pin, every frame (src/game/cheats.cpp)
    ApplyCheatFlags();  // race cheat flags, same pin
    ApplyLanguage();   // ID/EN game texts (src/game/translate.cpp)
    if (o.panel_toggle) {
        o.panel_toggle = false;
        g_open = !g_open;
    }
    o.panel_open = g_open;
    // opening the panel ends the layout editor (its bar and the panel never
    // share the screen); closing it cancels a listening binding capture
    if (g_open && controls::LayoutEdit()) {
        controls::LayoutEdit() = false;
        g_drag_spot = -1;
        g_pinching = false;
        app::Save();
        g_dirty = false;
    }
    if (!g_open) controls::CaptureAction() = -1;
    if (controls::CaptureAction() >= 0) {
        int src = controls::kPadNone;
        if (input::PollPadCapture(src)) {
            controls::BindPad(controls::Prof(), controls::CaptureAction(), src);
            controls::CaptureAction() = -1;
            g_dirty = true;
            g_last_change = ImGui::GetTime();
        } else if (ImGui::GetTime() - g_capture_since > 15.0) {
            controls::CaptureAction() = -1;  // nobody pressed anything: give up
        }
    }

    const ImGuiViewport* vp = ImGui::GetMainViewport();
    const float W = vp->Size.x, H = vp->Size.y;

    // FPS meter + watermark + MENU gear: common/meter.cpp draws
    // them (meter.h); this file owns the panel below. A drag on the
    // unlocked meter reports back so the new place is saved.
    if (DrawFpsMeter(fps)) {
        g_dirty = true;
        g_last_change = ImGui::GetTime();
    }
    if (DrawGearButton(g_open, g_open ? L("CLOSE", "TUTUP") : "MENU"))
        g_open = !g_open;
    o.panel_open = g_open;
    if (g_open && !g_was_open) {
        g_restart_at_open = RestartNow();
        // a pad player lands on the selected tab, ready for D-pad/stick;
        // without this ImGui nav has no focus and ignores the pad
        if (input::PadConnected()) g_nav_focus = true;
    }
    g_was_open = g_open;
    if (!g_open) {
        g_scroll.Reset();  // no leftover fling when the panel reopens
        if (controls::LayoutEdit()) {
            SetUiActive(true);  // editor needs the re-present tick too
            LayoutEditorUi(W, H);
            return;
        }
        SetUiActive(false);
        if (g_dirty) {  // closed via gear/toggle before the debounce fired
            app::Save();
            g_dirty = false;
        }
        return;
    }
    // panel (and the calibration card over it) must keep redrawing
    // even where the guest presents nothing - Tekan A prompt froze
    // it at FPS 1 in 0.1.71; ui_tick.h drives the re-present tick
    SetUiActive(true);

    PushPanelStyle();
    // Paten (0.1.39): fixed size and place, no resize grip. 0.1.41
    // header, PES-style in SK colours: no ImGui title bar (its small
    // text was the untidy part), a drawn header instead - big title
    // left, subtitle after it, version right - then the tab bar, the
    // scrolling rows, and a CLOSE button pinned bottom-right.
    ImGui::SetNextWindowPos(ImVec2(W * 0.5f, H * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(W * 0.88f, H * 0.94f), ImGuiCond_Always);
    ImGui::Begin("##sk_panel", nullptr,
                 ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse |
                     ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
                     ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
    ImGui::SetWindowFontScale(kPanelFontScale);
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(16, 18));
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(16, 14));
    bool changed = false;

    {
        const float w = ImGui::GetContentRegionAvail().x;
        const float h = 78.0f;
        ImVec2 p = ImGui::GetCursorScreenPos();
        ImDrawList* dl = ImGui::GetWindowDrawList();
        dl->AddRectFilledMultiColor(p, ImVec2(p.x + w, p.y + h),
                                    IM_COL32(105, 10, 15, 255), IM_COL32(28, 8, 12, 255),
                                    IM_COL32(28, 8, 12, 255), IM_COL32(105, 10, 15, 255));
        dl->AddRectFilled(p, ImVec2(p.x + 8.0f, p.y + h), IM_COL32(227, 30, 36, 255));
        ImFont* font = ImGui::GetFont();
        const char* title = "SPEED KINGS";
        // Port by sits right beside the title, Pengaturan + version
        // at the right edge (Connor 2026-12-21, preview-18)
        const char* port_pre = "Port by - ";
        const char* port_name = "UnknuwProjects";
        char right[64];
        std::snprintf(right, sizeof(right), "%s %s",
                      L("Settings", "Pengaturan"), BUILD_VERSION);
        dl->PushClipRect(p, ImVec2(p.x + w - 16.0f, p.y + h), true);
        dl->AddText(font, 46.0f, ImVec2(p.x + 28.0f, p.y + (h - 46.0f) * 0.5f),
                    IM_COL32(255, 255, 255, 255), title);
        float right_w = font->CalcTextSizeA(30.0f, FLT_MAX, 0.0f, right).x;
        float port_x = p.x + 28.0f + font->CalcTextSizeA(46.0f, FLT_MAX, 0.0f, title).x + 22.0f;
        float port_pre_w = font->CalcTextSizeA(30.0f, FLT_MAX, 0.0f, port_pre).x;
        float port_name_w = font->CalcTextSizeA(30.0f, FLT_MAX, 0.0f, port_name).x;
        if (port_x + port_pre_w + port_name_w < p.x + w - 24.0f - right_w - 16.0f) {
            float port_y = p.y + (h - 30.0f) * 0.5f + 4.0f;
            dl->AddText(font, 30.0f, ImVec2(port_x, port_y),
                        IM_COL32(190, 190, 196, 255), port_pre);
            dl->AddText(font, 30.0f, ImVec2(port_x + port_pre_w, port_y),
                        IM_COL32(255, 255, 255, 255), port_name);
        }
        dl->AddText(font, 30.0f, ImVec2(p.x + w - 24.0f - right_w, p.y + (h - 30.0f) * 0.5f),
                    IM_COL32(200, 200, 206, 255), right);
        dl->PopClipRect();
        ImGui::Dummy(ImVec2(w, h));
    }

    // Gamepad panel control (1.0.2): L1/R1 switch tabs, B closes.
    // A slider being tweaked keeps L1/R1/B for itself (ImGui's tweak
    // and cancel), and a binding capture keeps every press.
    if (controls::CaptureAction() < 0 && g_cal == CalState::Idle &&
        !ImGui::IsAnyItemActive()) {
        int dir = (ImGui::IsKeyPressed(ImGuiKey_GamepadR1) ? 1 : 0) -
                  (ImGui::IsKeyPressed(ImGuiKey_GamepadL1) ? 1 : 0);
        if (dir != 0) {
            g_tab = padpanel::CycleTab(g_tab, dir);
            g_scroll.Reset();
            g_scroll_top = true;
            g_nav_focus = true;
        } else if (ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight)) {
            g_open = false;
            o.panel_open = false;
        }
    }

    // tab bar pinned above the scrolling rows: selected tab is a
    // solid red block, the rest plain text on the panel background
    const char* tabs[5] = {"CHEAT", L("LANGUAGE", "BAHASA"), L("GRAPHICS", "GRAFIS"),
                           L("ASPECT", "RASIO"), L("CONTROLS", "KONTROL")};
    float tab_w = (ImGui::GetContentRegionAvail().x - 16.0f) / 5.0f;
    for (int i = 0; i < 5; i++) {
        if (i) ImGui::SameLine(0, 4);
        bool sel = g_tab == i;
        ImGui::PushStyleColor(ImGuiCol_Button,
                              sel ? ImVec4(0.72f, 0.07f, 0.09f, 1.0f)
                                  : ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.40f, 0.05f, 0.07f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_Text,
                              sel ? ImVec4(1.0f, 1.0f, 1.0f, 1.0f)
                                  : ImVec4(0.78f, 0.78f, 0.82f, 1.0f));
        char label[64];
        std::snprintf(label, sizeof(label), "%s##tab%d", tabs[i], i);
        if (g_nav_focus && sel) {
            ImGui::SetKeyboardFocusHere();
            g_nav_focus = false;
        }
        if (ImGui::Button(label, ImVec2(tab_w, 68)) && g_tab != i) {
            g_tab = i;
            g_scroll.Reset();
            g_scroll_top = true;
        }
        ImGui::PopStyleColor(3);
    }
    ImGui::Separator();

    // Every tab scrolls the PES/Battle Realms way: drag the rows from
    // a label, a description or empty space and they slide (with a
    // fling on release); drag a slider, button or checkbox and that
    // control owns the finger; the red scrollbar and the wheel work
    // too. The child keeps the tab bar pinned and the panel itself
    // never moves. The drag decision is made after the rows below
    // (gestures::DragScroll): 0.1.39 checked !IsAnyItemActive() here
    // during the drag, but a press on text/empty space activates the
    // window's move id, so that check was false for the whole drag
    // and drag-scroll never started - only the scrollbar moved.
    ImGui::BeginChild("##panel_scroll", ImVec2(0, ImGui::GetContentRegionAvail().y - 104.0f), false,
                      ImGuiWindowFlags_AlwaysVerticalScrollbar | ImGuiWindowFlags_NoMove);
    ImGui::SetWindowFontScale(kPanelFontScale);
    if (g_scroll_top) {
        ImGui::SetScrollY(0.0f);
        g_scroll_top = false;
    }

    if (g_tab == 0) {
    Section("CHEAT", L("the game's own cheats", "cheat bawaan game aslinya"));
    changed |= ToggleRow(L("Unlock all", "Buka semua"), "##unlock_all", &o.unlock_all,
                         L("All bikes, tracks, license and respect tasks (borkbork + BlingBling). Off restores your progress.",
                           "Semua motor, track, lisensi, dan tugas respect (borkbork + BlingBling). Mati = progresmu kembali."));
    changed |= ToggleRow(L("Freeze timer", "Waktu berhenti"), "##cheat_time_stop", &o.cheat_time_stop,
                         L("The race timer does not count down (built-in Vindaloo / TimeToggle).",
                           "Timer race tidak berkurang (cheat bawaan Vindaloo / TimeToggle)."));
    changed |= ToggleRow("FastToggle", "##cheat_fast", &o.cheat_fast,
                         L("Built-in EggNChips cheat. Feel it in the race handling.",
                           "Cheat bawaan EggNChips. Rasakan efeknya di handling race."));
    changed |= ToggleRow("Bouncy", "##cheat_bouncy", &o.cheat_bouncy,
                         L("Collisions bounce (built-in RubberTime).",
                           "Tabrakan jadi memantul (cheat bawaan RubberTime)."));
    changed |= ToggleRow("Mr Perfect", "##cheat_perfect", &o.cheat_perfect,
                         L("Built-in perfection cheat.", "Cheat bawaan perfection."));
    changed |= ToggleRow("Al Gore", "##cheat_algore", &o.cheat_algore,
                         L("Built-in Dracklier cheat.", "Cheat bawaan Dracklier."));
    Desc(L("These are the original game's own profile-name cheats; the panel just switches them.",
           "Semua ini cheat nama profil bawaan game aslinya; panel hanya menyalakannya."));
    changed |= ToggleRow(L("NOS refill (PowerBand)", "NOS isi ulang (PowerBand)"), "##cheat_nos_refill", &o.cheat_nos_refill,
                         L("Boost meter starts full, drains normally while boosting, then refills to full once empty.",
                           "Meter boost mulai penuh, berkurang normal saat boost, lalu terisi penuh lagi setelah habis."));
    changed |= ToggleRow(L("Always NOS (PowerBand always full)", "Always NOS (PowerBand penuh terus)"), "##cheat_nos", &o.cheat_nos,
                         L("Boost meter stays full; press BOOST any time while moving.",
                           "Meter boost selalu penuh; tekan BOOST kapan saja sambil jalan."));
    }
    if (g_tab == 1) {
    Section(L("LANGUAGE", "BAHASA"), L("game and panel", "game dan panel"));
    RowLabel(L("Language", "Bahasa"));
    if (ImGui::RadioButton("Bahasa Indonesia", o.language == 1)) { o.language = 1; changed = true; }
    ImGui::SameLine();
    if (ImGui::RadioButton("English", o.language == 0)) { o.language = 0; changed = true; }
    Desc(L("Restart to apply.", "Mulai ulang untuk menerapkan."));
    RowLine();
    }
    if (g_tab == 2) {
    Section(L("GRAPHICS", "GRAFIS"), L("quality and smoothness", "kualitas dan kelancaran"));
    if (o.migration_note)  // one-time settings migration at this boot, one line
        Desc(L("Settings moved once to 70% render + dynamic resolution for smoother FPS. Change freely below.",
               "Pengaturan dipindah sekali ke render 70% + resolusi dinamis biar FPS mulus. Bebas diubah di bawah."));
    // presets rata tanah -> rata kanan (common/graphics_preset.h): one
    // tap sets render scale / dynamic resolution / bloom / fog / FPS
    // cap (always 60; a 30 cap is only the player's pick below). The
    // active preset is derived from the live values, so a manual
    // tweak reads back as Custom. PES-style radio row (0.1.41): the
    // three presets as radios with their render scale, the active
    // state named at the end of the description line.
    {
        const int active = MatchGraphicsPreset(app::Get().render_percent, o.dyn_res,
                                               o.bloom, o.fog, app::Get().fps_cap);
        const char* names[kPresetCount] = {L("Kentang 50%", "Kentang 50%"),
                                           L("Balanced 70%", "Seimbang 70%"),
                                           L("Max 100%", "Maks 100%")};
        RowLabel(L("Graphics preset", "Preset grafis"));
        for (int i = 0; i < kPresetCount; i++) {
            if (i) ImGui::SameLine(0, 36);
            ImGui::PushID(i);
            if (ImGui::RadioButton(names[i], active == i)) {
                ApplyGraphicsPreset(i);
                changed = true;
            }
            ImGui::PopID();
        }
        char desc[256];
        std::snprintf(desc, sizeof(desc), "%s %s",
                      L("Sets render scale, dynamic resolution, bloom, fog, VSync and the 60 FPS cap at once. Active:",
                         "Mengatur skala render, resolusi dinamis, bloom, kabut, VSync, dan batas 60 FPS sekaligus. Mulai ulang untuk menerapkan. Aktif:"),
                      active == kPresetCustom ? L("Custom", "Kustom")
                      : active == 0 ? L("Kentang", "Kentang")
                      : active == 1 ? L("Balanced", "Seimbang") : L("Max", "Maks"));
        Desc(desc);
        RowLine();
    }
    {
        // PES-style slider: label left, value right, track full width
        const float avail = ImGui::GetContentRegionAvail().x;
        int render = int(app::Get().render_percent);
        char val[16];
        std::snprintf(val, sizeof(val), "%d%%", render);
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted(L("Render scale", "Skala render"));
        ImGui::SameLine(avail - ImGui::CalcTextSize(val).x);
        ImGui::TextColored(ImVec4(1.0f, 0.42f, 0.42f, 1.0f), "%s", val);
        ImGui::SetNextItemWidth(-1.0f);
        if (ImGui::SliderInt("##render_scale", &render, 40, 150, "")) {
            app::Get().render_percent = uint32_t(render);
            changed = true;
        }
        Desc(L("Internal resolution. 70% recommended; higher is sharper but heavier. Restart to apply.",
               "Resolusi internal. Disarankan 70%; lebih tinggi lebih tajam, lebih berat. Mulai ulang untuk menerapkan."));
        RowLine();
    }
    if (o.migration_fps_note)  // migration 2 lifted a silent 30 cap at this boot
        Desc(L("FPS cap moved once from 30 to 60 (the old preset set 30 silently). Pick 30 below if wanted.",
               "Batas FPS dipindah sekali dari 30 ke 60 (preset lama memasang 30 diam-diam). Pilih 30 di bawah kalau mau."));
    // display cap only, never game speed: Unlimited removes it, the
    // guest still paces at its native 60 Hz
    RowLabel(L("FPS cap", "Batas FPS"));
    if (ImGui::RadioButton("30 FPS", app::Get().fps_cap == 30)) { app::Get().fps_cap = 30; changed = true; }
    ImGui::SameLine();
    if (ImGui::RadioButton("60 FPS", app::Get().fps_cap == 60)) { app::Get().fps_cap = 60; changed = true; }
    ImGui::SameLine();
    if (ImGui::RadioButton(L("Unlimited", "Tanpa batas"),
                           app::Get().fps_cap == 0 || app::Get().fps_cap > 60)) {
        app::Get().fps_cap = 0;
        changed = true;
    }
    Desc(app::Get().fps_cap == 30
             ? L("30 FPS active: cooler, saves battery. Game speed stays normal.",
                 "30 FPS aktif: lebih adem, hemat baterai. Kecepatan game tetap normal.")
             : L("Display cap for battery/heat. Game itself runs at native 60 Hz.",
                 "Batas tampilan buat baterai/panas. Game jalan di 60 Hz bawaan."));
    RowLine();
    changed |= ToggleRow("VSync", "##vsync", &app::Get().vsync,
                         L("Syncs to the screen, removes tearing. Restart to apply.", "Sinkron ke layar, gambar tidak sobek. Mulai ulang untuk menerapkan."));
    changed |= ToggleRow(L("Dynamic resolution", "Resolusi dinamis"), "##dyn_res", &o.dyn_res,
                         L("Drops resolution briefly when FPS falls.", "Resolusi turun sesaat saat FPS turun."));
    changed |= ToggleRow("Bloom", "##bloom", &o.bloom,
                         L("Glow around bright lights.", "Cahaya menyebar di lampu terang."));
    changed |= ToggleRow(L("Fog", "Kabut"), "##fog", &o.fog,
                         L("Distance fog from the original game.", "Kabut jarak jauh bawaan game asli."));
    // FPS HUD (Connor 2026-12-21, preview-16/18): two columns of
    // plain switches, no descriptions. Watermark has no on/off, only
    // MERGE (end of the FPS bar, the default) or PISAH (apart along
    // the bottom, place picked under it, active only while PISAH).
    Section("FPS HUD", "");
    RowLabel("");
    if (ImGui::Button(L("Reset FPS HUD", "Reset FPS HUD"),
                      ImVec2(ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x, 0))) {
        // back to simple: FPS+AVG+graph+Port by merged, top centre
        o.show_fps = true;
        o.fps_show_fps = o.fps_show_avg = o.fps_show_graph = true;
        o.meter_graph = true;
        o.fps_show_frametime = o.fps_show_gpu = o.fps_show_cpu = false;
        o.fps_show_soc = o.fps_show_ram = o.fps_show_bat = false;
        o.watermark_merge = o.wm_merge = true;
        o.meter_x = 500;
        o.meter_y = 8;
        o.fps_lock = o.meter_lock = true;
        changed = true;
    }
    RowLine();
    {
        int wm_mode = o.watermark_merge ? 0 : 1;
        int wm_pos_sel = o.watermark_pos <= 2 ? int(o.watermark_pos) : 0;
        const char* wm_pos_opts[3] = {L("LEFT", "KIRI"), L("CENTRE", "TENGAH"),
                                      L("RIGHT", "KANAN")};
        if (MeterWatermarkRow(L("FPS meter", "Meter FPS"), &o.show_fps,
                              &wm_mode, &wm_pos_sel, wm_pos_opts)) {
            o.watermark_merge = wm_mode == 0;
            o.wm_merge = o.watermark_merge;
            o.watermark_pos = uint32_t(wm_pos_sel);
            o.wm_pos = o.watermark_pos;
            changed = true;
        }
    }
    {
        const float col_gap = 36.0f;
        const float col_w = (ImGui::GetContentRegionAvail().x - col_gap) * 0.5f;
        const float row_h = 56.0f + ImGui::GetStyle().ItemSpacing.y * 2.0f + 2.0f;
        const float col_h = row_h * 5.0f + 8.0f;  // item rows per column
        ImGui::BeginChild("##fps_hud_left", ImVec2(col_w, col_h), false,
                          ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse |
                              ImGuiWindowFlags_NoMove);
        ImGui::SetWindowFontScale(kPanelFontScale);
        changed |= ToggleRow("FPS", "##fps_show_fps", &o.fps_show_fps, nullptr);
        changed |= ToggleRow("AVG", "##fps_show_avg", &o.fps_show_avg, nullptr);
        changed |= ToggleRow("Frametime (ms)", "##fps_show_frametime",
                             &o.fps_show_frametime, nullptr);
        if (ToggleRow(L("FPS graph (ECG)", "Grafik FPS (ECG)"), "##fps_show_graph",
                      &o.fps_show_graph, nullptr)) {
            o.meter_graph = o.fps_show_graph;  // legacy mirror for the current HUD
            changed = true;
        }
        changed |= ToggleRow("GPU", "##fps_show_gpu", &o.fps_show_gpu, nullptr);
        ImGui::EndChild();
        ImGui::SameLine(0, col_gap);
        ImGui::BeginChild("##fps_hud_right", ImVec2(col_w, col_h), false,
                          ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse |
                              ImGuiWindowFlags_NoMove);
        ImGui::SetWindowFontScale(kPanelFontScale);
        changed |= ToggleRow("CPU", "##fps_show_cpu", &o.fps_show_cpu, nullptr);
        changed |= ToggleRow("SoC", "##fps_show_soc", &o.fps_show_soc, nullptr);
        changed |= ToggleRow("RAM", "##fps_show_ram", &o.fps_show_ram, nullptr);
        changed |= ToggleRow("BAT", "##fps_show_bat", &o.fps_show_bat, nullptr);
        if (ToggleRow(L("Lock FPS position", "Kunci posisi FPS"), "##fps_lock",
                      &o.fps_lock, nullptr)) {
            o.meter_lock = o.fps_lock;  // legacy mirror for the current HUD
            changed = true;
        }
        ImGui::EndChild();
    }
    }
    if (g_tab == 3) {
    Section(L("ASPECT RATIO", "RASIO LAYAR"), L("how 4:3 fills your screen", "cara 4:3 mengisi layar"));
    {
        // Choices wrap by measured width inside the control column,
        // so a wider font can never push the last choice (FULL
        // SCREEN) past the panel edge or over its neighbour.
        const float avail = ImGui::GetContentRegionAvail().x;
        const float label_px = avail * kLabelCol;
        const float spacing = ImGui::GetStyle().ItemSpacing.x;
        RowLabel(L("Aspect ratio", "Rasio layar"));
        float used = 0.0f;
        bool first = true;
        for (const AspectChoice& a : kAspects) {
            const float item_w = ImGui::GetFrameHeight() +
                                 ImGui::GetStyle().ItemInnerSpacing.x +
                                 ImGui::CalcTextSize(a.name).x;
            if (!first && used + spacing + item_w > avail - label_px) {
                ImGui::NewLine();
                ImGui::SameLine(label_px);
                used = 0.0f;
                first = true;
            } else if (!first) {
                ImGui::SameLine(0, spacing);
                used += spacing;
            }
            ImGui::PushID(a.name);
            if (ImGui::RadioButton(a.name, o.aspect_ratio == a.code)) {
                o.aspect_ratio = a.code;
                changed = true;
            }
            ImGui::PopID();
            used += item_w;
            first = false;
        }
    }
    Desc(L("FULL SCREEN fills the screen. With Ultrawide view on the camera widens instead of stretching. 4:3 is the original shape with side bars. Restart to apply.",
           "FULL SCREEN memenuhi layar. Dengan Pandangan ultrawide menyala kamera melebar, bukan meregang. 4:3 bentuk asli, bar di samping. Mulai ulang untuk menerapkan."));
    RowLine();
    changed |= ToggleRow(L("Ultrawide view", "Pandangan ultrawide"), "##ultrawide", &o.ultrawide,
                         L("Wider camera instead of stretching (experimental). Only above 4:3. Restart to apply.",
                           "Kamera lebih lebar, bukan meregang (percobaan). Hanya di atas 4:3. Mulai ulang untuk menerapkan."));
    }
    if (g_tab == 4) {
    Section(L("CONTROLS", "KONTROL"), L("touch overlay and gamepad", "overlay sentuh dan gamepad"));
    changed |= ToggleRow(L("Touch controls", "Kontrol sentuh"), "##touch_controls", &o.touch_controls,
                         L("Show the on-screen buttons.", "Tampilkan tombol di layar."));
    RowLabel(L("Touch layout", "Layout sentuh"));
    {
        float ctrl_w = ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x;
        if (ImGui::Button(L("Arrange buttons", "Atur tombol"), ImVec2(ctrl_w * 0.60f, 0))) {
            controls::LayoutEdit() = true;
            g_open = false;  // the editor works over the live overlay
            if (changed || g_dirty) { app::Save(); g_dirty = false; changed = false; }
        }
        ImGui::SameLine();
        if (ImGui::Button(L("Reset layout", "Reset layout"), ImVec2(ctrl_w * 0.40f, 0))) {
            controls::ResetSpots(controls::Prof());
            changed = true;
        }
    }
    Desc(L("Drag to move, pinch with two fingers to size, slider for opacity. Saved automatically.",
           "Seret untuk memindah, cubit dua jari untuk ukuran, slider untuk opasitas. Tersimpan otomatis."));
    Desc(L("GAS/REM/SLIDE/SERANG/REBAH/BOOST/TRIK: the small chip on each button is its Xbox button.",
           "GAS/REM/SLIDE/SERANG/REBAH/BOOST/TRIK: chip kecil di tombol adalah tombol Xbox-nya."));
    RowLine();

    Section(L("STEERING", "STEER"), L("buttons or analog", "tombol atau analog"));
    {
        const char* steer_opts[2] = {L("Buttons", "Tombol"), "Analog"};
        int mode = int(o.steer_mode > 1 ? 0 : o.steer_mode);
        if (SegmentedRow("Steer", "##steer_mode", steer_opts, 2, &mode, true)) {
            o.steer_mode = uint32_t(mode);
            changed = true;
        }
        Desc(L("Buttons: KIRI/KANAN. Analog: drag the touch stick.",
               "Tombol: KIRI/KANAN. Analog: geser stick sentuh."));
        RowLine();
    }
    Section("GYRO",
            L("tilt adds to the steer", "miring menambah steer"));
    changed |= ToggleRow("Gyro", "##gyro_assist",
                         &o.gyro_assist,
                         L("Tilting the phone adds steer on top of the buttons or analog stick.",
                           "Miringkan HP menambah steer di atas tombol atau stick analog."));
    {
        int gst = int(o.gyro_strength);
        RowLabel(L("Strength", "Kekuatan"));
        ImGui::SetNextItemWidth(-1.0f);
        if (ImGui::SliderInt("##gyro_strength", &gst, 0, 100, "%d%%")) {
            o.gyro_strength = uint32_t(gst);
            changed = true;
        }
        int gs = int(o.gyro_sens);
        RowLabel(L("Gyro sensitivity", "Sensitivitas gyro"));
        ImGui::SetNextItemWidth(-1.0f);
        if (ImGui::SliderInt("##gyro_sens", &gs, 50, 200, "%d%%")) {
            o.gyro_sens = uint32_t(gs);
            changed = true;
        }
        int gd = int(o.gyro_deadzone);
        RowLabel("Deadzone gyro");
        ImGui::SetNextItemWidth(-1.0f);
        if (ImGui::SliderInt("##gyro_deadzone", &gd, 0, 30, "%d%%")) {
            o.gyro_deadzone = uint32_t(gd);
            changed = true;
        }
        RowLine();
    }
    RowLabel(L("Gyro centre", "Tengah gyro"));
    {
        float ctrl_w = ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x;
        if (ImGui::Button(L("Calibrate", "Kalibrasi"), ImVec2(ctrl_w * 0.60f, 0)))
            g_cal = CalState::Instruct;
    }
    Desc(L("Place the phone flat, screen up, then confirm.",
           "Letakkan HP di permukaan datar, layar menghadap ke atas, lalu konfirmasi."));
    changed |= ToggleRow(L("Invert gyro", "Balik gyro"), "##gyro_invert", &o.gyro_invert,
                         L("Flip the tilt direction.", "Balik arah miringnya."));

    Section(L("GAMEPAD BUTTONS", "TOMBOL GAMEPAD"),
            L("tap a function, press its button", "tap fungsi, tekan tombolnya"));
    {
        char status[160];
        if (input::PadConnected())
            std::snprintf(status, sizeof(status), "%s: %s (%d)",
                          L("Connected", "Terhubung"), input::PadName(),
                          input::PadCount());
        else
            std::snprintf(status, sizeof(status), "%s",
                          L("No gamepad detected - connect one to remap. Bindings are saved either way.",
                            "Gamepad belum terdeteksi - sambungkan untuk remap. Mapping tetap tersimpan."));
        Desc(status);
        // button test: name whatever is held right now
        int held = input::PadHeldSource();
        char test[160];
        std::snprintf(test, sizeof(test), "%s: %s",
                      L("Button test", "Tes tombol"),
                      held == controls::kPadNone
                          ? L("press a button...", "tekan tombol...")
                          : PadSourceName(held));
        Desc(test);
        RowLine();
    }
    {
        int dz = int(o.pad_deadzone);
        RowLabel("Deadzone");
        ImGui::SetNextItemWidth(-1.0f);
        if (ImGui::SliderInt("##pad_deadzone", &dz, 0, 40, "%d%%")) {
            o.pad_deadzone = uint32_t(dz);
            changed = true;
        }
        Desc(L("Stick movement inside this is ignored (drift guard).",
               "Gerakan stick di dalam ini diabaikan (anti drift)."));
        RowLine();
    }
    changed |= ToggleRow(L("Vibration", "Getar"), "##pad_rumble", &o.pad_rumble,
                         L("Gamepad rumble from the game.", "Getaran gamepad dari game."));
    {
        int rs = int(o.pad_rumble_strength);
        RowLabel(L("Vibration strength", "Kekuatan getar"));
        ImGui::SetNextItemWidth(-1.0f);
        if (ImGui::SliderInt("##pad_rumble_strength", &rs, 10, 100, "%d%%")) {
            o.pad_rumble_strength = uint32_t(rs);
            changed = true;
        }
        RowLine();
    }
    Desc(L("Panel from the gamepad: L3+R3 or Back+Start opens it, D-pad/left stick moves, A selects, B closes, L1/R1 switch tabs, right stick scrolls. Touch buttons hide while a gamepad is connected.",
           "Panel dari gamepad: L3+R3 atau Back+Start membuka, D-pad/stick kiri bergerak, A memilih, B menutup, L1/R1 ganti tab, stick kanan scroll. Tombol sentuh sembunyi selama gamepad terhubung."));
    RowLabel(L("Test vibration", "Tes getar"));
    {
        float ctrl_w = ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x;
        ImGui::BeginDisabled(!input::PadConnected());
        if (ImGui::Button(L("Vibrate", "Getarkan"), ImVec2(ctrl_w * 0.60f, 0)))
            input::PadTestRumble();
        ImGui::EndDisabled();
    }
    Desc(L("Needs a connected gamepad with motors.",
           "Butuh gamepad terhubung yang punya motor getar."));
    RowLine();
    Desc(L("Left stick always steers. A taken button swaps functions.",
           "Stick kiri selalu belok. Tombol yang sudah dipakai akan bertukar fungsi."));
    // Every row has the same three cells: label left, binding button
    // centre, Hapus right, flush with the panel edge. 0.1.40 called
    // SameLine() before a Hapus button that only existed for bound
    // rows; on an empty row (BELOK KIRI) that SameLine stayed pending
    // and the next rows' labels climbed onto the same line, stacking
    // BELOK KIRI / CONDONG / BELOK KANAN over each other (Connor's
    // screenshot). Hapus is now always drawn, disabled while empty,
    // so the row structure can never collapse.
    const float bind_avail = ImGui::GetContentRegionAvail().x;
    const float bind_ctrl = bind_avail * (1.0f - kLabelCol) - ImGui::GetStyle().ItemSpacing.x;
    const float bind_w = bind_ctrl * 0.70f;
    const float hapus_w = bind_ctrl - bind_w;
    for (const BindRow& row : kBindRows) {
        ImGui::PushID(row.action);
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted(Id() ? row.id : row.en);
        ImGui::SameLine(bind_avail * kLabelCol);
        bool listening = controls::CaptureAction() == row.action;
        bool empty = controls::Prof().pad[row.action] == controls::kPadNone;
        char label[96];
        if (listening)
            std::snprintf(label, sizeof(label), "%s",
                          L("Press a gamepad button...", "Tekan tombol gamepad..."));
        else
            std::snprintf(label, sizeof(label), "%s",
                          PadSourceName(controls::Prof().pad[row.action]));
        if (listening)
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.55f, 0.05f, 0.07f, 1.0f));
        if (ImGui::Button(label, ImVec2(bind_w, 0))) {
            if (listening) {
                controls::CaptureAction() = -1;  // tap again cancels
            } else {
                controls::CaptureAction() = row.action;
                controls::CaptureKind() = 0;
                g_capture_since = ImGui::GetTime();
            }
        }
        if (listening) ImGui::PopStyleColor();
        ImGui::SameLine();
        ImGui::BeginDisabled(empty);
        if (ImGui::Button(L("Clear", "Hapus"), ImVec2(hapus_w, 0))) {
            controls::BindPad(controls::Prof(), row.action, controls::kPadNone);
            if (listening) controls::CaptureAction() = -1;
            changed = true;
        }
        ImGui::EndDisabled();
        ImGui::PopID();
    }
    RowLabel("");
    if (ImGui::Button(L("Reset gamepad buttons", "Reset tombol gamepad"), ImVec2(bind_w, 0))) {
        controls::ResetPad(controls::Prof());
        controls::CaptureAction() = -1;
        changed = true;
    }
    if (controls::CaptureAction() >= 0) {
        ImGui::SameLine();
        if (ImGui::Button(L("Cancel", "Batal"), ImVec2(hapus_w, 0)))
            controls::CaptureAction() = -1;
    }
    }
    // right-stick scroll: full tilt crosses the panel in about a
    // second; D-pad/stick focus movement scrolls on its own
    {
        const ImGuiIO& io = ImGui::GetIO();
        auto analog = [&io](ImGuiKey k) {
            return io.KeysData[k - ImGuiKey_KeysData_OFFSET].AnalogValue;
        };
        float ry = analog(ImGuiKey_GamepadRStickDown) -
                   analog(ImGuiKey_GamepadRStickUp);
        float step = padpanel::ScrollStep(ry, ImGui::GetIO().DeltaTime);
        if (step != 0.0f)
            ImGui::SetScrollY(std::clamp(ImGui::GetScrollY() + step, 0.0f,
                                         ImGui::GetScrollMaxY()));
    }
    // drag-scroll, decided now that this frame's rows are submitted:
    // on the click frame a control under the finger is already the
    // active item, while text/empty space has activated nothing yet
    // (the window move id only claims it at end of frame), so the two
    // are told apart exactly here and latched for the whole drag
    {
        ImGuiIO& io = ImGui::GetIO();
        float step = g_scroll.Update(ImGui::IsMouseClicked(0),
                                     ImGui::IsWindowHovered(ImGuiHoveredFlags_ChildWindows),
                                     ImGui::IsAnyItemActive(), ImGui::IsMouseDown(0),
                                     io.MouseDelta.y, io.DeltaTime);
        if (step != 0.0f) {
            float y = ImGui::GetScrollY();
            if ((y <= 0.0f && step < 0.0f) || (y >= ImGui::GetScrollMaxY() && step > 0.0f))
                g_scroll.velocity = 0.0f;  // fling dies at the end of the list
            else
                ImGui::SetScrollY(y + step);
        }
    }
    ImGui::EndChild();  // ##panel_scroll
    ImGui::Separator();
    {
        // One dynamic button (Connor 2026-12-21, PES-style): SIMPAN
        // while only live settings changed; SIMPAN & MULAI ULANG once
        // a restart-bound setting (language, render scale, VSync,
        // aspect, ultrawide - marked in their rows) differs from the
        // panel-open snapshot. Two buttons invited mis-taps.
        const bool restart = savebtn::RestartPending(g_restart_at_open, RestartNow());
        const float avail = ImGui::GetContentRegionAvail().x;
        ImGui::AlignTextToFramePadding();
        ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
        ImGui::TextUnformatted(restart
            ? L("A change needs a restart to apply.", "Ada perubahan yang perlu mulai ulang.")
            : L("Changes apply right away.", "Perubahan langsung berlaku."));
        ImGui::PopStyleColor();
        const float btn_h = 64.0f;
        const float btn_w = restart ? 500.0f : 260.0f;
        ImGui::SameLine(avail - btn_w);
        if (restart) {
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.62f, 0.06f, 0.08f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.78f, 0.08f, 0.10f, 1.0f));
        }
        if (ImGui::Button(restart ? L("SAVE & RESTART", "SIMPAN & MULAI ULANG")
                                  : L("SAVE", "SIMPAN"),
                          ImVec2(btn_w, btn_h))) {
            app::Save();
            g_dirty = false;
            changed = false;
            if (restart) host::RestartApp();
            else g_open = false;
        }
        if (restart) ImGui::PopStyleColor(2);
    }
    // Debounced save: slider drags used to write settings.toml each time (log 0.1.18: saves ~33 ms apart).
    // Save once the panel has been quiet for 0.5 s, or on close.
    if (changed) {
        g_dirty = true;
        g_last_change = ImGui::GetTime();
    }
    if (g_dirty && (ImGui::GetTime() - g_last_change > 0.5 || !g_open)) {
        app::Save();
        g_dirty = false;
    }
    ImGui::PopStyleVar(2);
    ImGui::End();
    PopPanelStyle();

    // Gyro calibration overlay (Connor 2026-12-21): modern card over
    // a dimmed screen. Instruct -> player confirms -> 3 s untouched
    // sampling -> done, or failed if the phone shifted / was not flat.
    if (g_cal != CalState::Idle) {
        // Light dim only, drawn as its own window UNDER the card. The
        // old foreground-draw-list rect rendered on top of everything
        // (foreground list is topmost in ImGui), so alpha 170 dimmed
        // the card itself too (Connor 0.1.62: "Jadi gelap").
        ImGui::SetNextWindowPos(ImVec2(0, 0), ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(W, H), ImGuiCond_Always);
        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0, 0, 0, 0.35f));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
        ImGui::Begin("##gyro_dim", nullptr,
                     ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs |
                         ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoSavedSettings);
        ImGui::End();
        ImGui::PopStyleVar(2);
        ImGui::PopStyleColor();
        PushPanelStyle();
        // Card brighter than the panel behind it: lifted bg, pure
        // white text, stronger border, so it reads clearly.
        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.09f, 0.09f, 0.12f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.95f, 0.20f, 0.22f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.22f, 0.10f, 0.12f, 1.0f));
        ImGui::SetNextWindowPos(ImVec2(W * 0.5f, H * 0.5f), ImGuiCond_Always,
                                ImVec2(0.5f, 0.5f));
        ImGui::SetNextWindowSize(ImVec2(std::min(W * 0.52f, 820.0f), 0),
                                 ImGuiCond_Always);
        ImGui::Begin("##gyro_cal", nullptr,
                     ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse |
                         ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
                         ImGuiWindowFlags_AlwaysAutoResize);
        ImGui::SetWindowFontScale(1.60f);
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(14, 16));
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(16, 12));
        ImGui::TextColored(ImVec4(1.0f, 0.55f, 0.55f, 1.0f), "%s",
                           L("GYRO CALIBRATION", "KALIBRASI GYRO"));
        ImGui::Separator();
        const float avail = ImGui::GetContentRegionAvail().x;
        const float btn_h = 64.0f;
        auto primary = [&](const char* label, float w) {
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.80f, 0.10f, 0.13f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.95f, 0.16f, 0.19f, 1.0f));
            bool hit = ImGui::Button(label, ImVec2(w, btn_h));
            ImGui::PopStyleColor(2);
            return hit;
        };
        if (g_cal == CalState::Instruct) {
            ImGui::TextWrapped("%s", L(
                "Place the phone on a flat surface, screen facing up. "
                "Let go of the phone, then tap Start. Keep it still for 3 seconds.",
                "Letakkan HP di permukaan datar, layar menghadap ke atas. "
                "Lepaskan tangan, lalu ketuk Mulai. Diamkan selama 3 detik."));
            if (primary(L("START", "MULAI"), avail * 0.62f)) {
                g_cal_sampler.Begin(ImGui::GetTime());
                g_cal = CalState::Sampling;
            }
            ImGui::SameLine();
            if (ImGui::Button(L("CANCEL", "BATAL"), ImVec2(avail * 0.34f, btn_h)))
                g_cal = CalState::Idle;
        } else if (g_cal == CalState::Sampling) {
            float raw[3] = {0, 0, 0}, axis = 0;
            gyrocal::Status st = gyrocal::Status::FailedNotFlat;
            if (touch::GyroRaw(raw, axis))
                st = g_cal_sampler.Add(ImGui::GetTime(), raw, axis);
            if (st == gyrocal::Status::FailedMoved) g_cal = CalState::FailedMoved;
            else if (st == gyrocal::Status::FailedNotFlat) g_cal = CalState::FailedNotFlat;
            else if (st == gyrocal::Status::Done) {
                o.gyro_center = uint32_t(std::clamp(
                    g_cal_sampler.Centre() * 1000.0f + 1000.0f, 0.0f, 20000.0f));
                app::Save();
                g_cal = CalState::Done;
            }
            double prog = g_cal_sampler.Progress(ImGui::GetTime());
            ImGui::TextWrapped("%s", L("Calibrating... do not touch the phone.",
                                       "Mengkalibrasi... jangan sentuh HP."));
            ImGui::ProgressBar(float(prog), ImVec2(avail, 28.0f));
            ImGui::Text("%d", int(std::ceil(gyrocal::kDuration * (1.0 - prog))));
            if (ImGui::Button(L("CANCEL", "BATAL"), ImVec2(avail * 0.34f, btn_h)))
                g_cal = CalState::Idle;
        } else if (g_cal == CalState::FailedMoved || g_cal == CalState::FailedNotFlat) {
            ImGui::TextWrapped("%s", g_cal == CalState::FailedMoved
                ? L("Calibration failed: the phone moved. Place it flat, screen up, and try again.",
                    "Kalibrasi gagal: HP bergeser. Letakkan di permukaan datar, layar menghadap ke atas, lalu coba lagi.")
                : L("Calibration failed: the phone is not flat, screen up. Place it on a flat surface and try again.",
                    "Kalibrasi gagal: HP tidak datar layar ke atas. Letakkan di permukaan datar lalu coba lagi."));
            if (primary(L("TRY AGAIN", "COBA LAGI"), avail * 0.62f))
                g_cal = CalState::Instruct;
            ImGui::SameLine();
            if (ImGui::Button(L("CANCEL", "BATAL"), ImVec2(avail * 0.34f, btn_h)))
                g_cal = CalState::Idle;
        } else {  // Done
            ImGui::TextWrapped("%s", L("Calibration complete. Pick the phone up and play.",
                                       "Kalibrasi berhasil. Ambil HP dan main."));
            if (primary(L("DONE", "SELESAI"), avail * 0.62f))
                g_cal = CalState::Idle;
        }
        ImGui::PopStyleVar(2);
        ImGui::End();
        ImGui::PopStyleColor(4);
        PopPanelStyle();
    }
    o.panel_open = g_open;
}

}  // namespace game

