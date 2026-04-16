// AGG Examples Launcher — choose and run examples via imgui
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>
#include "raylib.h"
#include "imgui.h"
#include "rlImGui.h"

struct Example {
    const char* name;
    const char* description;
};

static const Example examples[] = {
    {"aa_demo",             "Anti-aliasing demo"},
    {"aa_test",             "Anti-aliasing test with gamma"},
    {"alpha_gradient",      "Alpha gradient with spline control"},
    {"alpha_mask",          "Alpha masking (lion)"},
    {"alpha_mask2",         "Alpha masking variant 2"},
    {"alpha_mask3",         "Alpha masking variant 3"},
    {"bezier_div",          "Bezier curve division analysis"},
    {"blend_color",         "Color blending demo"},
    {"blur",                "Gaussian and stack blur"},
    {"bspline",             "B-spline interpolation"},
    {"circles",             "Scatter plot with circles"},
    {"component_rendering", "Per-component RGB rendering"},
    {"compositing",         "Image compositing modes"},
    {"compositing2",        "Image compositing variant 2"},
    {"conv_contour",        "Contour converter"},
    {"conv_dash_marker",    "Dash patterns with markers"},
    {"conv_stroke",         "Stroke line join/cap styles"},
    {"distortions",         "Image distortions"},
    {"flash_rasterizer",    "Flash SWF rasterizer"},
    {"flash_rasterizer2",   "Flash SWF rasterizer variant 2"},
    {"gamma_correction",    "Gamma correction visualization"},
    {"gamma_ctrl",          "Interactive gamma control"},
    {"gouraud",             "Gouraud shading triangles"},
    {"gouraud_mesh",        "Animated Gouraud mesh"},
    {"gradient_focal",      "Focal gradient"},
    {"gradients",           "Gradient types with color profiles"},
    {"gradients_contour",   "Contour gradient rendering"},
    {"graph_test",          "Graph rendering benchmark"},
    {"idea",                "Rotating text idea demo"},
    {"image1",              "Affine image transforms"},
    {"image_alpha",         "Image with alpha channel"},
    {"image_filters",       "Image resampling filters"},
    {"image_filters2",      "Image filters comparison"},
    {"image_fltr_graph",    "Image filter response graph"},
    {"image_perspective",   "Perspective image transform"},
    {"image_resample",      "Image resampling methods"},
    {"image_transforms",    "Image transform modes"},
    {"line_thickness",      "Line thickness rendering"},
    {"line_patterns",       "Line pattern rendering"},
    {"line_patterns_clip",  "Clipped line patterns"},
    {"lion",                "Classic AGG lion"},
    {"lion_lens",           "Lion with magnifying lens"},
    {"lion_outline",        "Lion outline rendering"},
    {"multi_clip",          "Multi-clip rendering"},
    {"pattern_fill",        "Pattern fill with transforms"},
    {"pattern_perspective", "Perspective pattern fill"},
    {"pattern_resample",    "Pattern resampling"},
    {"perspective",         "Bilinear/perspective transform"},
    {"polymorphic_renderer","Polymorphic pixel format renderer"},
    {"rasterizer_compound", "Compound shape rasterizer"},
    {"rasterizers",         "Rasterizer comparison"},
    {"rasterizers2",        "Outline rasterizer patterns"},
    {"raster_text",         "Embedded raster font text"},
    {"rounded_rect",        "Rounded rectangle with gamma"},
    {"scanline_boolean",    "Scanline boolean operations"},
    {"scanline_boolean2",   "Scanline boolean variant 2"},
    {"simple_blur",         "Simple blur (lion)"},
    {"trans_polar",         "Polar coordinate transform"},
};
static const int num_examples = sizeof(examples) / sizeof(examples[0]);

int main(int argc, char* argv[])
{
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(800, 700, "AGG 2.5 Examples — Launcher");
    SetTargetFPS(60);
    rlImGuiSetup(true);

    char filter[128] = "";
    int selected = -1;

    while(!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground({30, 30, 35, 255});

        rlImGuiBegin();

        ImGui::SetNextWindowPos({0, 0}, ImGuiCond_Always);
        ImGui::SetNextWindowSize({(float)GetScreenWidth(), (float)GetScreenHeight()}, ImGuiCond_Always);
        ImGui::Begin("AGG 2.5 Examples", nullptr,
            ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar);

        ImGui::Text("AGG 2.5 Examples — raylib + imgui");
        ImGui::Separator();
        ImGui::Text("Filter:");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(300);
        ImGui::InputText("##filter", filter, sizeof(filter));
        ImGui::Separator();

        ImGui::BeginChild("list", {0, -40}, true);
        for(int i = 0; i < num_examples; i++)
        {
            if(strlen(filter) > 0)
            {
                std::string name(examples[i].name);
                std::string desc(examples[i].description);
                std::string f(filter);
                std::transform(name.begin(), name.end(), name.begin(), ::tolower);
                std::transform(desc.begin(), desc.end(), desc.begin(), ::tolower);
                std::transform(f.begin(), f.end(), f.begin(), ::tolower);
                if(name.find(f) == std::string::npos && desc.find(f) == std::string::npos)
                    continue;
            }

            char label[256];
            snprintf(label, sizeof(label), "%-25s  %s", examples[i].name, examples[i].description);
            if(ImGui::Selectable(label, selected == i, ImGuiSelectableFlags_AllowDoubleClick))
            {
                selected = i;
                if(ImGui::IsMouseDoubleClicked(0))
                {
                    char cmd[512];
                    snprintf(cmd, sizeof(cmd), "./%s &", examples[i].name);
                    system(cmd);
                }
            }
        }
        ImGui::EndChild();

        if(selected >= 0)
        {
            if(ImGui::Button("Run Selected", {150, 30}))
            {
                char cmd[512];
                snprintf(cmd, sizeof(cmd), "./%s &", examples[selected].name);
                system(cmd);
            }
            ImGui::SameLine();
            ImGui::Text("Double-click to run");
        }

        ImGui::End();
        rlImGuiEnd();
        EndDrawing();
    }

    rlImGuiShutdown();
    CloseWindow();
    return 0;
}
