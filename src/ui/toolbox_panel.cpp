#include "ui/toolbox_panel.h"
#include <cmath>
#include <algorithm>
#include <glm/glm.hpp>

#if __has_include("IconsLucide.h")
#  include "IconsLucide.h"
#  define OPTSK_HAVE_LUCIDE 1
#else
#  define OPTSK_HAVE_LUCIDE 0
#endif

namespace opticsketch {

static const float BUTTON_SIZE = 44.f;

#if OPTSK_HAVE_LUCIDE
#  define TOOL_ICON_SELECT      ICON_LC_MOUSE_POINTER
#  define TOOL_ICON_MOVE        ICON_LC_MOVE
#  define TOOL_ICON_ROTATE      ICON_LC_ROTATE_3D
#  define TOOL_ICON_SCALE       ICON_LC_MAXIMIZE_2
#  define TOOL_ICON_BEAM        ICON_LC_ZAP
#  define TOOL_ICON_ANNOTATION  ICON_LC_TYPE
#  define TOOL_ICON_MEASURE     ICON_LC_RULER
#else
// Lucide unavailable — fall back to single-letter labels so the toolbox is
// still usable. CMake configure normally fetches the font, so this path is
// only hit if the download was offline.
#  define TOOL_ICON_SELECT      "S"
#  define TOOL_ICON_MOVE        "M"
#  define TOOL_ICON_ROTATE      "R"
#  define TOOL_ICON_SCALE       "Sc"
#  define TOOL_ICON_BEAM        "B"
#  define TOOL_ICON_ANNOTATION  "T"
#  define TOOL_ICON_MEASURE     "U"
#endif

ToolboxPanel::ToolboxPanel() {
}

void ToolboxPanel::render() {
    if (!visible) return;

    ImGui::Begin("Toolbox", &visible, ImGuiWindowFlags_None);

    ImGui::Text("Tools");
    ImGui::Separator();
    ImGui::Spacing();

    renderToolButtons();

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    const char* toolName = "";
    const char* toolDesc = "";
    switch (currentTool) {
        case ToolMode::Select: toolName = "Select"; toolDesc = "Click to select objects (Q)"; break;
        case ToolMode::Move:   toolName = "Move";   toolDesc = "Click and drag to move (W)"; break;
        case ToolMode::Rotate: toolName = "Rotate"; toolDesc = "Click and drag to rotate (E)"; break;
        case ToolMode::Scale: toolName = "Scale";  toolDesc = "Click and drag to scale (R)"; break;
        case ToolMode::DrawBeam: toolName = "Draw Beam"; toolDesc = "Click to place beam points (B)"; break;
        case ToolMode::PlaceAnnotation: toolName = "Annotation"; toolDesc = "Click to place text annotation (T)"; break;
        case ToolMode::Measure: toolName = "Measure"; toolDesc = "Click two points to measure distance (M)"; break;
    }
    ImGui::Text("%s", toolName);
    ImGui::TextDisabled("%s", toolDesc);

    // Gizmo space toggle (only relevant for Move/Rotate/Scale)
    if (currentTool == ToolMode::Move || currentTool == ToolMode::Rotate || currentTool == ToolMode::Scale) {
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        const char* spaceLabel = (gizmoSpace == GizmoSpace::World) ? "World" : "Local";
        if (ImGui::Button(spaceLabel, ImVec2(-1, 0))) {
            toggleGizmoSpace();
        }
        ImGui::TextDisabled("Gizmo orientation");
    }

    ImGui::End();
}

void ToolboxPanel::renderToolButtons() {
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(4, 4));
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(4, 4));

    auto drawToolButton = [&](const char* uniqueId, ToolMode mode, const char* glyph, const char* tooltip) {
        bool active = (currentTool == mode);
        if (active) {
            ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyle().Colors[ImGuiCol_ButtonActive]);
        }

        // Use an empty-label button so we can center the glyph ourselves —
        // Button auto-centering depends on font metrics that vary by glyph.
        ImGui::PushID(uniqueId);
        bool clicked = ImGui::Button("", ImVec2(BUTTON_SIZE, BUTTON_SIZE));
        ImGui::PopID();
        if (clicked) {
            currentTool = mode;
        }
        if (active) {
            ImGui::PopStyleColor();
        }
        if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("%s", tooltip);
        }
        ImVec2 bmin = ImGui::GetItemRectMin();
        ImVec2 bmax = ImGui::GetItemRectMax();
        ImVec2 textSize = ImGui::CalcTextSize(glyph);
        ImVec2 textPos(
            bmin.x + (bmax.x - bmin.x - textSize.x) * 0.5f,
            bmin.y + (bmax.y - bmin.y - textSize.y) * 0.5f
        );
        ImGui::GetWindowDrawList()->AddText(textPos, IM_COL32(235, 235, 235, 255), glyph);
    };

    drawToolButton("ToolSelect", ToolMode::Select, TOOL_ICON_SELECT,
                   "Select (Q)\nClick objects in the viewport to select.\nDrag to box-select. Shift toggles selection.");
    ImGui::SameLine();
    drawToolButton("ToolMove", ToolMode::Move, TOOL_ICON_MOVE,
                   "Move (W)\nDrag the gizmo handles to translate the selection.");
    ImGui::SameLine();
    drawToolButton("ToolRotate", ToolMode::Rotate, TOOL_ICON_ROTATE,
                   "Rotate (E)\nDrag the rotation rings to rotate the selection.");
    ImGui::SameLine();
    drawToolButton("ToolScale", ToolMode::Scale, TOOL_ICON_SCALE,
                   "Scale (R)\nDrag the scale handles to resize the selection.");
    ImGui::SameLine();
    drawToolButton("ToolDrawBeam", ToolMode::DrawBeam, TOOL_ICON_BEAM,
                   "Draw Beam (B)\nClick two points to draw a manual beam segment.");
    ImGui::SameLine();
    drawToolButton("ToolAnnotation", ToolMode::PlaceAnnotation, TOOL_ICON_ANNOTATION,
                   "Annotation (T)\nClick in the viewport to place a text annotation.");
    ImGui::SameLine();
    drawToolButton("ToolMeasure", ToolMode::Measure, TOOL_ICON_MEASURE,
                   "Measure (M)\nClick two points to place a dimension line with distance.");

    ImGui::PopStyleVar(2);
}

} // namespace opticsketch
