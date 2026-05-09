#include "ofApp.h"

// Forward declaration — defined in tests.cpp
void RegisterTests(ImGuiTestEngine* e, AppState* state);

//--------------------------------------------------------------
void ofApp::setup()
{
    ofSetEscapeQuitsApp(false);
    ofSetWindowTitle("ofxImGuiTestSuite — example-test");

    gui.setup(nullptr, true, ImGuiConfigFlags_DockingEnable, true);

    // Start the test engine *after* ImGui::CreateContext (done inside gui.setup).
    testSuite.setup();

    RegisterTests(testSuite.getEngine(), &state);
}

//--------------------------------------------------------------
void ofApp::exit()
{
    // Shut down before ofxImGui destroys the ImGui context.
    testSuite.shutdown();
}

//--------------------------------------------------------------
void ofApp::update()
{
}

//--------------------------------------------------------------
void ofApp::draw()
{
    ofClear(30, 30, 35);

    gui.begin();
    {
        ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport(),
                                     ImGuiDockNodeFlags_PassthruCentralNode);
        drawMenuBar();
        if (state.showControls) drawControlsWindow();
        if (state.showAbout)    drawAboutWindow();

        // Show the test engine UI (test list, log, etc.)
        testSuite.showUi();
    }
    gui.end();

    // Must be called once per frame after the swap/present.
    testSuite.postSwap();
}

//--------------------------------------------------------------
void ofApp::drawMenuBar()
{
    if (!ImGui::BeginMainMenuBar()) return;

    if (ImGui::BeginMenu("File")) {
        ImGui::MenuItem("Open");
        ImGui::MenuItem("Save");
        ImGui::Separator();
        if (ImGui::MenuItem("Quit")) ofExit();
        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("View")) {
        ImGui::MenuItem("Controls", nullptr, &state.showControls);
        ImGui::MenuItem("About",    nullptr, &state.showAbout);
        ImGui::EndMenu();
    }

    ImGui::EndMainMenuBar();
}

//--------------------------------------------------------------
void ofApp::drawControlsWindow()
{
    ImGui::SetNextWindowSize(ImVec2(360, 280), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImVec2(40, 40),   ImGuiCond_FirstUseEver);

    if (!ImGui::Begin("Controls", &state.showControls)) {
        ImGui::End();
        return;
    }

    ImGui::Text("Counter: %d", state.counter);
    ImGui::Spacing();

    if (ImGui::Button("Increment")) state.counter++;
    ImGui::SameLine();
    if (ImGui::Button("Reset"))     state.counter = 0;

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    ImGui::Checkbox("Enable feature", &state.featureOn);

    ImGui::Spacing();
    ImGui::InputText("Input", state.inputBuf, IM_ARRAYSIZE(state.inputBuf));

    ImGui::End();
}

//--------------------------------------------------------------
void ofApp::drawAboutWindow()
{
    ImGui::SetNextWindowSize(ImVec2(300, 120), ImGuiCond_FirstUseEver);

    if (!ImGui::Begin("About", &state.showAbout)) {
        ImGui::End();
        return;
    }

    ImGui::TextWrapped("ofxImGuiTestSuite example-test");
    ImGui::TextWrapped("Dear ImGui Test Engine — automation demo for OpenFrameworks.");

    ImGui::End();
}
