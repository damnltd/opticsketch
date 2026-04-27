#include "ui/preferences_panel.h"
#include "style/scene_style.h"
#include <algorithm>

namespace opticsketch {

void PreferencesPanel::render(SceneStyle* style) {
    if (!visible) return;

    ImGui::SetNextWindowSize(ImVec2(420, 360), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("Preferences", &visible, ImGuiWindowFlags_None)) {
        ImGui::End();
        return;
    }

    ImGuiIO& io = ImGui::GetIO();

    if (ImGui::CollapsingHeader("Display", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::TextUnformatted("Font Size");
        // FontGlobalScale is a multiplier on the loaded font size (1.0 = native).
        // Allow 0.75..2.0 — anything outside that range tends to look wrong.
        float scale = io.FontGlobalScale;
        if (ImGui::SliderFloat("##fontscale", &scale, 0.75f, 2.0f, "%.2fx")) {
            io.FontGlobalScale = std::clamp(scale, 0.75f, 2.0f);
        }
        ImGui::SameLine();
        if (ImGui::Button("Reset##font")) {
            io.FontGlobalScale = 1.0f;
        }
        ImGui::TextDisabled("Scales every panel including this one. Useful on small screens.");
        ImGui::Spacing();
    }

    if (style && ImGui::CollapsingHeader("Snapping", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::Checkbox("Snap to Grid", &style->snapToGrid);
        ImGui::SameLine();
        ImGui::SetNextItemWidth(120);
        ImGui::DragFloat("Spacing##grid", &style->gridSpacing, 0.5f, 0.5f, 500.0f, "%.1f");

        ImGui::Checkbox("Snap to Element", &style->snapToElement);
        ImGui::SameLine();
        ImGui::SetNextItemWidth(120);
        ImGui::DragFloat("Radius##elem", &style->elementSnapRadius, 0.1f, 0.1f, 50.0f, "%.2f");

        ImGui::Checkbox("Snap to Beam", &style->snapToBeam);
        ImGui::SameLine();
        ImGui::SetNextItemWidth(120);
        ImGui::DragFloat("Radius##beam", &style->beamSnapRadius, 0.1f, 0.1f, 50.0f, "%.2f");

        ImGui::Checkbox("Auto-orient to beam", &style->autoOrientToBeam);
        ImGui::Spacing();
    }

    if (ImGui::CollapsingHeader("Camera")) {
        ImGui::TextUnformatted("Drag the viewport with Ctrl+mouse or Alt+mouse:");
        ImGui::BulletText("Left button: orbit");
        ImGui::BulletText("Middle button: pan");
        ImGui::BulletText("Right button or scroll wheel: zoom");
        ImGui::Spacing();
        ImGui::TextDisabled("Per-action keyboard shortcuts: Window > Keyboard Shortcuts.");
    }

    ImGui::End();
}

} // namespace opticsketch
