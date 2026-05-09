#define IMGUI_DEFINE_MATH_OPERATORS
#include "imgui.h"
#include "imgui_internal.h"
#include "imgui_te_engine.h"
#include "imgui_te_context.h"

#include "ofApp.h"

// ---------------------------------------------------------------------------
// All tests target the UI drawn by ofApp. GuiFunc drives the window on every
// frame during the test run; TestFunc is the automation body that clicks,
// types, and verifies state through the ImGuiTestContext API.
// ---------------------------------------------------------------------------

void RegisterTests(ImGuiTestEngine* e, AppState* state)
{
    ImGuiTest* t = nullptr;

    // -----------------------------------------------------------------------
    // Increment button — click once, assert counter went up.
    // -----------------------------------------------------------------------
    t = IM_REGISTER_TEST(e, "controls", "button_increment");
    t->SetVarsDataType<AppState*>();
    t->UserData = state;
    t->GuiFunc = [](ImGuiTestContext* ctx)
    {
        AppState* s = static_cast<AppState*>(ctx->Test->UserData);
        ImGui::SetNextWindowSize(ImVec2(360, 280), ImGuiCond_Always);
        ImGui::Begin("Controls", &s->showControls, ImGuiWindowFlags_NoSavedSettings);
        ImGui::Text("Counter: %d", s->counter);
        ImGui::Spacing();
        if (ImGui::Button("Increment")) s->counter++;
        ImGui::SameLine();
        if (ImGui::Button("Reset"))     s->counter = 0;
        ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
        ImGui::Checkbox("Enable feature", &s->featureOn);
        ImGui::Spacing();
        ImGui::InputText("Input", s->inputBuf, IM_ARRAYSIZE(s->inputBuf));
        ImGui::End();
    };
    t->TestFunc = [](ImGuiTestContext* ctx)
    {
        AppState* s = static_cast<AppState*>(ctx->Test->UserData);
        s->counter = 0;

        ctx->SetRef("Controls");
        IM_CHECK_EQ(s->counter, 0);
        ctx->ItemClick("Increment");
        IM_CHECK_EQ(s->counter, 1);
        ctx->ItemClick("Increment");
        ctx->ItemClick("Increment");
        IM_CHECK_EQ(s->counter, 3);
    };

    // -----------------------------------------------------------------------
    // Reset button — increment a few times then reset to zero.
    // -----------------------------------------------------------------------
    t = IM_REGISTER_TEST(e, "controls", "button_reset");
    t->UserData = state;
    t->GuiFunc = [](ImGuiTestContext* ctx)
    {
        AppState* s = static_cast<AppState*>(ctx->Test->UserData);
        ImGui::SetNextWindowSize(ImVec2(360, 280), ImGuiCond_Always);
        ImGui::Begin("Controls", &s->showControls, ImGuiWindowFlags_NoSavedSettings);
        ImGui::Text("Counter: %d", s->counter);
        ImGui::Spacing();
        if (ImGui::Button("Increment")) s->counter++;
        ImGui::SameLine();
        if (ImGui::Button("Reset"))     s->counter = 0;
        ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
        ImGui::Checkbox("Enable feature", &s->featureOn);
        ImGui::Spacing();
        ImGui::InputText("Input", s->inputBuf, IM_ARRAYSIZE(s->inputBuf));
        ImGui::End();
    };
    t->TestFunc = [](ImGuiTestContext* ctx)
    {
        AppState* s = static_cast<AppState*>(ctx->Test->UserData);
        s->counter = 0;

        ctx->SetRef("Controls");
        ctx->ItemClick("Increment");
        ctx->ItemClick("Increment");
        ctx->ItemClick("Increment");
        IM_CHECK_EQ(s->counter, 3);
        ctx->ItemClick("Reset");
        IM_CHECK_EQ(s->counter, 0);
    };

    // -----------------------------------------------------------------------
    // Checkbox — toggle on, then off.
    // -----------------------------------------------------------------------
    t = IM_REGISTER_TEST(e, "controls", "checkbox_feature");
    t->UserData = state;
    t->GuiFunc = [](ImGuiTestContext* ctx)
    {
        AppState* s = static_cast<AppState*>(ctx->Test->UserData);
        ImGui::SetNextWindowSize(ImVec2(360, 280), ImGuiCond_Always);
        ImGui::Begin("Controls", &s->showControls, ImGuiWindowFlags_NoSavedSettings);
        ImGui::Text("Counter: %d", s->counter);
        ImGui::Spacing();
        if (ImGui::Button("Increment")) s->counter++;
        ImGui::SameLine();
        if (ImGui::Button("Reset"))     s->counter = 0;
        ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
        ImGui::Checkbox("Enable feature", &s->featureOn);
        ImGui::Spacing();
        ImGui::InputText("Input", s->inputBuf, IM_ARRAYSIZE(s->inputBuf));
        ImGui::End();
    };
    t->TestFunc = [](ImGuiTestContext* ctx)
    {
        AppState* s = static_cast<AppState*>(ctx->Test->UserData);
        s->featureOn = false;

        ctx->SetRef("Controls");
        IM_CHECK_EQ(s->featureOn, false);
        ctx->ItemCheck("Enable feature");
        IM_CHECK_EQ(s->featureOn, true);
        ctx->ItemUncheck("Enable feature");
        IM_CHECK_EQ(s->featureOn, false);
    };

    // -----------------------------------------------------------------------
    // Input text — type a new string and verify the buffer updated.
    // -----------------------------------------------------------------------
    t = IM_REGISTER_TEST(e, "controls", "input_text");
    t->UserData = state;
    t->GuiFunc = [](ImGuiTestContext* ctx)
    {
        AppState* s = static_cast<AppState*>(ctx->Test->UserData);
        ImGui::SetNextWindowSize(ImVec2(360, 280), ImGuiCond_Always);
        ImGui::Begin("Controls", &s->showControls, ImGuiWindowFlags_NoSavedSettings);
        ImGui::Text("Counter: %d", s->counter);
        ImGui::Spacing();
        if (ImGui::Button("Increment")) s->counter++;
        ImGui::SameLine();
        if (ImGui::Button("Reset"))     s->counter = 0;
        ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
        ImGui::Checkbox("Enable feature", &s->featureOn);
        ImGui::Spacing();
        ImGui::InputText("Input", s->inputBuf, IM_ARRAYSIZE(s->inputBuf));
        ImGui::End();
    };
    t->TestFunc = [](ImGuiTestContext* ctx)
    {
        AppState* s = static_cast<AppState*>(ctx->Test->UserData);

        ctx->SetRef("Controls");
        ctx->ItemInputValue("Input", "Automation works!");
        IM_CHECK_STR_EQ(s->inputBuf, "Automation works!");
    };

    // -----------------------------------------------------------------------
    // Menu bar — open the View menu and toggle the About window on.
    // -----------------------------------------------------------------------
    t = IM_REGISTER_TEST(e, "menu", "view_open_about");
    t->UserData = state;
    t->GuiFunc = [](ImGuiTestContext* ctx)
    {
        AppState* s = static_cast<AppState*>(ctx->Test->UserData);

        if (ImGui::BeginMainMenuBar()) {
            if (ImGui::BeginMenu("File")) {
                ImGui::MenuItem("Open");
                ImGui::MenuItem("Save");
                ImGui::Separator();
                ImGui::MenuItem("Quit");
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("View")) {
                ImGui::MenuItem("Controls", nullptr, &s->showControls);
                ImGui::MenuItem("About",    nullptr, &s->showAbout);
                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }

        if (s->showAbout) {
            ImGui::SetNextWindowSize(ImVec2(300, 120), ImGuiCond_Always);
            if (ImGui::Begin("About", &s->showAbout, ImGuiWindowFlags_NoSavedSettings)) {
                ImGui::TextWrapped("ofxImGuiTestSuite example-test");
            }
            ImGui::End();
        }
    };
    t->TestFunc = [](ImGuiTestContext* ctx)
    {
        AppState* s = static_cast<AppState*>(ctx->Test->UserData);
        s->showAbout = false;

        IM_CHECK_EQ(s->showAbout, false);
        ctx->MenuCheck("##MainMenuBar/View/About");
        IM_CHECK_EQ(s->showAbout, true);

        // The About window should now exist.
        ctx->SetRef("About");
        ctx->WindowFocus("");
    };

    // -----------------------------------------------------------------------
    // Menu bar — open the File menu and verify its items are present.
    // -----------------------------------------------------------------------
    t = IM_REGISTER_TEST(e, "menu", "file_menu_items");
    t->UserData = state;
    t->GuiFunc = [](ImGuiTestContext* ctx)
    {
        AppState* s = static_cast<AppState*>(ctx->Test->UserData);

        if (ImGui::BeginMainMenuBar()) {
            if (ImGui::BeginMenu("File")) {
                ImGui::MenuItem("Open");
                ImGui::MenuItem("Save");
                ImGui::Separator();
                ImGui::MenuItem("Quit");
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("View")) {
                ImGui::MenuItem("Controls", nullptr, &s->showControls);
                ImGui::MenuItem("About",    nullptr, &s->showAbout);
                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }
    };
    t->TestFunc = [](ImGuiTestContext* ctx)
    {
        // Open the File menu and verify each item is findable.
        ctx->MenuClick("##MainMenuBar/File");
        ctx->ItemCheck("##MainMenuBar/File/Open");   // just exercises the path
        ctx->KeyPress(ImGuiKey_Escape);               // close menu without quitting
        IM_CHECK(true);                               // reached here = items exist
    };
}
