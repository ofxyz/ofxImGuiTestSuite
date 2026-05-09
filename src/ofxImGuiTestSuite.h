#pragma once

#include "imgui.h"

struct ImGuiTestEngine;

/// Thin helper around ocornut/imgui_test_engine.
/// Call setup() after ImGui::CreateContext + backend init; postSwap() once per frame after presenting UI.
/// Build with PROJECT_CFLAGS += -DOFX_IMGUI_ENABLE_TEST_ENGINE (see addon README).
class ofxImGuiTestSuite {
public:
    void setup();
    /// Call before ImGui::DestroyContext() / app teardown.
    void shutdown();

    /// After swap / end of frame (see ImGuiTestEngine_PostSwap).
    void postSwap();

    /// Optional: browse/run tests from Dear ImGui Test Engine UI (call after ImGui::NewFrame()).
    void showUi();

    ImGuiTestEngine* getEngine() const { return engine_; }

private:
    ImGuiTestEngine* engine_ = nullptr;
    bool showTestUi_ = true;
};
