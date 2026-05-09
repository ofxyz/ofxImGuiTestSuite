#include "ofxImGuiTestSuite.h"

#if !defined(OFX_IMGUI_ENABLE_TEST_ENGINE)
// Linker will also fail without imgui hooks; message for easier diagnosis.
#error ofxImGuiTestSuite requires OFX_IMGUI_ENABLE_TEST_ENGINE (and imgui_te_imconfig included from ofxImGui imconfig.h). See addons/ofxImGuiTestSuite/README.md
#endif

#include "imgui_te_engine.h"
#include "imgui_te_ui.h"

void ofxImGuiTestSuite::setup() {
    if (engine_) {
        return;
    }
    engine_ = ImGuiTestEngine_CreateContext();
    ImGuiTestEngineIO& io = ImGuiTestEngine_GetIO(engine_);
    io.ConfigVerboseLevel = ImGuiTestVerboseLevel_Info;
    io.ConfigVerboseLevelOnError = ImGuiTestVerboseLevel_Debug;

    ImGuiTestEngine_Start(engine_, ImGui::GetCurrentContext());
    ImGuiTestEngine_InstallDefaultCrashHandler();
}

void ofxImGuiTestSuite::shutdown() {
    if (!engine_) {
        return;
    }
    ImGuiTestEngine_Stop(engine_);
    ImGuiTestEngine_DestroyContext(engine_);
    engine_ = nullptr;
}

void ofxImGuiTestSuite::postSwap() {
    if (!engine_) {
        return;
    }
    ImGuiTestEngine_PostSwap(engine_);
}

void ofxImGuiTestSuite::showUi() {
    if (!engine_) {
        return;
    }
    ImGuiTestEngine_ShowTestEngineWindows(engine_, &showTestUi_);
}
