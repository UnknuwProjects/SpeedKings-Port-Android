// The one-line FPS meter and the MENU gear (common/meter.h), split
// out of common/menu.cpp so the panel and the overlay evolve apart.
// The bar is one pill at the top centre: FPS | AVG | ms | ECG |
// GPU % temp | CPU % | SoC temp | RAM % | BAT temp, each item its
// own switch, the watermark merged at its end or separate along the
// bottom edge. Figures are the real readings (common/stats.h, the
// renderer's frame rate and GPU busy share); what the phone will
// not say is left out, never filled in.
#include "common/meter.h"

#include <imgui.h>

#include <algorithm>
#include <chrono>
#include <cmath>

#include "common/gpu_info.h"
#include "common/meter_logic.h"
#include "common/options.h"
#include "common/stats.h"
#include "core/log.h"

namespace game {
namespace {

using clock = std::chrono::steady_clock;

// frame history for the AVG and the ECG trace, fed every UI frame
// whether the bar is up or not, so neither starts cold when the
// player switches the meter on mid-race
meter::RollingAvg g_avg;
float g_ecg_ms[180] = {};
int g_ecg_n = 0, g_ecg_head = 0;

void FeedHistory(double fps) {
    static clock::time_point last = clock::now();
    static clock::time_point last_sample = last;
    const auto now = clock::now();
    const float dt_ms =
        std::chrono::duration<float, std::milli>(now - last).count();
    last = now;
    if (meter::EcgSampleOk(dt_ms)) {
        g_ecg_ms[g_ecg_head] = dt_ms;
        g_ecg_head = (g_ecg_head + 1) % 180;
        if (g_ecg_n < 180) g_ecg_n++;
    }
    // the renderer's rate is a half-second window; sampling it at
    // that cadence makes the AVG a mean of windows, not of repeats
    if (std::chrono::duration<float>(now - last_sample).count() >= 0.45f) {
        last_sample = now;
        g_avg.Push(fps);
    }
}

// One line per boot saying which readings this phone actually gave,
// once the activity has had its first pushes (it sends every two
// seconds): a missing figure in the bar can then be told apart
// from a phone that keeps the reading to itself.
void LogAvailability(const DeviceStats& st, int gpu_load, bool gpu_vendor) {
    static const clock::time_point boot = clock::now();
    static bool logged = false;
    if (logged) return;
    if (std::chrono::duration<float>(clock::now() - boot).count() < 4.5f)
        return;
    logged = true;
    LOGI("meter: readings gpu_load=%s gpu_temp=%s cpu=%s soc=%s ram=%s bat=%s",
         gpu_load < 0 ? "none" : gpu_vendor ? "vendor" : "renderer",
         meter::TempOk(st.gpu_temp) ? "yes" : "no",
         meter::PercentOk(st.cpu_load) ? "yes" : "no",
         meter::TempOk(st.cpu_temp) ? "yes" : "no",
         meter::PercentOk(st.ram_pct) ? "yes" : "no",
         meter::TempOk(st.battery_temp) ? "yes" : "no");
}

void DrawWatermarkPill(float W, float H, int pos) {
    const float text_px = std::clamp(H * 0.032f, 24.0f, 40.0f);
    const float scale = text_px / ImGui::GetFontSize();
    const ImVec2 ts = ImGui::CalcTextSize(meter::kWatermarkText);
    const float pad_x = H * 0.014f, pad_y = H * 0.008f;
    const float pill_w = ts.x * scale + pad_x * 2.0f;
    const float pill_h = ts.y * scale + pad_y * 2.0f;
    // flush to the bottom edge, only a small safe inset; the side
    // follows watermark_pos (0 left, 1 centre, 2 right)
    const float inset = std::max(6.0f, H * 0.006f);
    const float x = meter::WatermarkX(pos, W, pill_w, inset);
    const float y = H - pill_h - inset;
    ImGui::SetNextWindowPos(ImVec2(x, y), ImGuiCond_Always);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::Begin("##wm", nullptr,
                 ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs |
                     ImGuiWindowFlags_AlwaysAutoResize |
                     ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoNav |
                     ImGuiWindowFlags_NoSavedSettings);
    const ImVec2 p = ImGui::GetCursorScreenPos();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(p, ImVec2(p.x + pill_w, p.y + pill_h),
                      IM_COL32(5, 5, 8, 165), pill_h * 0.30f);
    dl->AddRect(p, ImVec2(p.x + pill_w, p.y + pill_h),
                IM_COL32(227, 30, 36, 200), pill_h * 0.30f, 0, 1.5f);
    const ImVec2 tp(p.x + pad_x, p.y + pad_y);
    dl->AddText(ImGui::GetFont(), text_px, ImVec2(tp.x + 1.5f, tp.y + 1.5f),
                IM_COL32(0, 0, 0, 170), meter::kWatermarkText);
    dl->AddText(ImGui::GetFont(), text_px, tp, IM_COL32(255, 255, 255, 255),
                meter::kWatermarkText);
    ImGui::Dummy(ImVec2(pill_w, pill_h));
    ImGui::End();
    ImGui::PopStyleVar();
}

}  // namespace

bool DrawFpsMeter(double fps) {
    Options& o = Opt();
    FeedHistory(fps);
    const ImGuiViewport* vp = ImGui::GetMainViewport();
    const float W = vp->Size.x, H = vp->Size.y;
    const DeviceStats& st = Stats();

    // the GPU's busy share: the vendor counter when the phone
    // exposes one, else the renderer's own timestamp share
    int gpu_load = st.gpu_load;
    const bool gpu_vendor = meter::PercentOk(gpu_load);
    if (!gpu_vendor) {
        const float busy = host::VulkanGpuLoad();
        gpu_load = busy >= 0 ? int(std::lround(busy)) : -1;
    }
    LogAvailability(st, gpu_load, gpu_vendor);

    // the watermark follows the meter (Connor 2026-12-21): merged
    // at the bar's end or separate along the bottom, and hidden
    // with the meter off in both modes - no pill left behind
    if (!meter::WatermarkVisible(o.show_fps)) return false;
    const bool wm_merged = o.watermark_merge;

    const meter::Items items{o.fps_show_fps, o.fps_show_avg,
                             o.fps_show_frametime, o.fps_show_graph,
                             o.fps_show_gpu, o.fps_show_cpu, o.fps_show_soc,
                             o.fps_show_ram, o.fps_show_bat};
    const meter::Values values{fps, g_avg.Mean(fps), gpu_load, st.gpu_temp,
                               st.cpu_load, st.cpu_temp, st.ram_pct,
                               st.battery_temp};
    const auto segs = meter::BuildSegments(items, values, wm_merged);
    if (!o.watermark_merge) DrawWatermarkPill(W, H, int(o.watermark_pos));
    if (segs.empty()) return false;

    // bigger, readable type, shrunk only as far as the screen width
    // demands: the whole bar stays one line at any item selection
    const float font_px = ImGui::GetFontSize();
    const float desired = std::clamp(H * 0.036f, 26.0f, 44.0f) / font_px;
    const float graph_w = std::clamp(W * 0.070f, 70.0f, 190.0f);
    const float pad_x = H * 0.016f, pad_y = H * 0.009f;
    const float sep_w = ImGui::CalcTextSize(" | ").x;
    float content_w = 0;
    bool has_graph = false;
    for (size_t i = 0; i < segs.size(); i++) {
        if (i) content_w += sep_w;
        if (segs[i].kind == meter::Kind::kGraph) {
            has_graph = true;
        } else {
            float w = ImGui::CalcTextSize(segs[i].text.c_str()).x;
            if (segs[i].kind == meter::Kind::kWatermark) w *= 0.85f;
            content_w += w;
        }
    }
    const float fixed_w = (has_graph ? graph_w : 0.0f) + pad_x * 2.0f;
    const float scale =
        meter::FitScale(desired, content_w, fixed_w, W * 0.96f);
    const float text_px = font_px * scale;
    const float line_h = ImGui::GetTextLineHeight() * scale;
    const float bar_w = content_w * scale + fixed_w;
    const float bar_h = line_h + pad_y * 2.0f;

    const float centre_x = W * float(o.meter_x) / 1000.0f;
    const float top_y = H * float(o.meter_y) / 1000.0f;
    const float left = std::clamp(centre_x - bar_w * 0.5f, 4.0f,
                                  std::max(4.0f, W - 4.0f - bar_w));
    ImGui::SetNextWindowPos(ImVec2(left, top_y),
                            o.fps_lock ? ImGuiCond_Always
                                         : ImGuiCond_Appearing);
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration |
                             ImGuiWindowFlags_AlwaysAutoResize |
                             ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoNav |
                             ImGuiWindowFlags_NoSavedSettings;
    if (o.fps_lock) flags |= ImGuiWindowFlags_NoInputs;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::Begin("##fps", nullptr, flags);
    const ImVec2 p = ImGui::GetCursorScreenPos();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(p, ImVec2(p.x + bar_w, p.y + bar_h),
                      IM_COL32(8, 8, 10, 150), bar_h * 0.32f);
    dl->AddRect(p, ImVec2(p.x + bar_w, p.y + bar_h),
                IM_COL32(255, 255, 255, 36), bar_h * 0.32f, 0, 1.0f);

    float x = p.x + pad_x;
    const float y = p.y + pad_y;
    for (size_t i = 0; i < segs.size(); i++) {
        if (i) {
            dl->AddText(ImGui::GetFont(), text_px, ImVec2(x, y),
                        IM_COL32(150, 150, 155, 255), " | ");
            x += sep_w * scale;
        }
        const meter::Segment& s = segs[i];
        if (s.kind == meter::Kind::kGraph) {
            // the ECG trace inline: real frame intervals, newest at
            // the right with its pulse dot, 60 FPS mid-trace
            const float gy = y + line_h * 0.08f;
            const float gh = line_h * 0.84f;
            const float y60 = meter::EcgY(16.667f, gy, gh);
            dl->AddLine(ImVec2(x, y60), ImVec2(x + graph_w, y60),
                        IM_COL32(255, 255, 255, 45), 1.0f);
            const int n = std::min(g_ecg_n, 120);
            for (int j = 1; j < n; j++) {
                const float ms0 =
                    g_ecg_ms[(g_ecg_head - n + j - 1 + 360) % 180];
                const float ms1 = g_ecg_ms[(g_ecg_head - n + j + 360) % 180];
                dl->AddLine(
                    ImVec2(x + graph_w * float(j - 1) / float(n - 1),
                           meter::EcgY(ms0, gy, gh)),
                    ImVec2(x + graph_w * float(j) / float(n - 1),
                           meter::EcgY(ms1, gy, gh)),
                    IM_COL32(90, 255, 130, 255), 2.0f);
            }
            if (n > 1) {
                const float last = g_ecg_ms[(g_ecg_head + 179) % 180];
                dl->AddCircleFilled(
                    ImVec2(x + graph_w, meter::EcgY(last, gy, gh)), 3.5f,
                    IM_COL32(90, 255, 130, 255));
            }
            x += graph_w;
        } else {
            const bool wm = s.kind == meter::Kind::kWatermark;
            const float px = wm ? text_px * 0.85f : text_px;
            const float ty = wm ? y + line_h * 0.075f : y;
            const ImU32 col = s.kind == meter::Kind::kFps
                                  ? (fps >= 55 ? IM_COL32(90, 255, 130, 255)
                                     : fps >= 30
                                         ? IM_COL32(255, 217, 77, 255)
                                         : IM_COL32(255, 110, 110, 255))
                                  : IM_COL32(245, 245, 247, 255);
            dl->AddText(ImGui::GetFont(), px, ImVec2(x, ty), col,
                        s.text.c_str());
            x += ImGui::CalcTextSize(s.text.c_str()).x * scale *
                 (wm ? 0.85f : 1.0f);
        }
    }
    ImGui::Dummy(ImVec2(bar_w, bar_h));

    bool moved = false;
    if (!o.fps_lock) {
        const ImVec2 wp = ImGui::GetWindowPos();
        const uint32_t nx = uint32_t(std::clamp(
            (wp.x + bar_w * 0.5f) / W * 1000.0f, 0.0f, 1000.0f));
        const uint32_t ny =
            uint32_t(std::clamp(wp.y / H * 1000.0f, 0.0f, 1000.0f));
        if (nx != o.meter_x || ny != o.meter_y) {
            o.meter_x = nx;
            o.meter_y = ny;
            moved = true;
        }
    }
    ImGui::End();
    ImGui::PopStyleVar();
    return moved;
}

bool DrawGearButton(bool panel_open, const char* label) {
    const ImGuiViewport* vp = ImGui::GetMainViewport();
    const float W = vp->Size.x, H = vp->Size.y;
    const float gear = H * kGearSizeH, gm = H * kGearMarginH;
    ImGui::SetNextWindowPos(ImVec2(W - gear - gm, gm), ImGuiCond_Always);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::Begin("##gear", nullptr,
                 ImGuiWindowFlags_NoDecoration |
                     ImGuiWindowFlags_AlwaysAutoResize |
                     ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoNav |
                     ImGuiWindowFlags_NoSavedSettings);
    const ImVec2 gp = ImGui::GetCursorScreenPos();
    const bool clicked = ImGui::InvisibleButton("##gearbtn", ImVec2(gear, gear));
    const bool hov = ImGui::IsItemHovered() || ImGui::IsItemActive();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const ImVec2 gc(gp.x + gear * 0.5f, gp.y + gear * 0.38f);
    dl->AddRectFilled(gp, ImVec2(gp.x + gear, gp.y + gear),
                      hov ? IM_COL32(160, 18, 22, 220)
                          : IM_COL32(12, 12, 16, 170),
                      gear * 0.16f);
    dl->AddRect(gp, ImVec2(gp.x + gear, gp.y + gear),
                IM_COL32(227, 30, 36, 230), gear * 0.16f, 0, 2.0f);
    if (panel_open) {
        const float r = gear * 0.19f;
        dl->AddLine(ImVec2(gc.x - r, gc.y - r), ImVec2(gc.x + r, gc.y + r),
                    IM_COL32(255, 255, 255, 255), gear * 0.06f);
        dl->AddLine(ImVec2(gc.x + r, gc.y - r), ImVec2(gc.x - r, gc.y + r),
                    IM_COL32(255, 255, 255, 255), gear * 0.06f);
    } else {
        // gear: 8 teeth + ring + hub
        for (int i = 0; i < 8; i++) {
            const float a = i * 0.785398f;
            const ImVec2 d(std::cos(a), std::sin(a));
            dl->AddLine(ImVec2(gc.x + d.x * gear * 0.19f,
                               gc.y + d.y * gear * 0.19f),
                        ImVec2(gc.x + d.x * gear * 0.29f,
                               gc.y + d.y * gear * 0.29f),
                        IM_COL32(255, 255, 255, 255), gear * 0.09f);
        }
        dl->AddCircle(gc, gear * 0.20f, IM_COL32(255, 255, 255, 255), 32,
                      gear * 0.07f);
        dl->AddCircleFilled(gc, gear * 0.075f, IM_COL32(227, 30, 36, 255));
    }
    const float label_px = gear * 0.21f;
    const float label_w =
        ImGui::CalcTextSize(label).x * label_px / ImGui::GetFontSize();
    dl->AddText(ImGui::GetFont(), label_px,
                ImVec2(gc.x - label_w * 0.5f, gp.y + gear * 0.70f),
                IM_COL32(255, 255, 255, 255), label);
    ImGui::End();
    ImGui::PopStyleVar();
    return clicked;
}

}  // namespace game
