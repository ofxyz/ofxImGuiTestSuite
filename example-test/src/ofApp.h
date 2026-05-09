#pragma once

#include "ofMain.h"
#include "ofxImGui.h"
#include "ofxImGuiTestSuite.h"

// Shared state driven by GuiFunc and verified by TestFunc.
struct AppState {
    int  counter      = 0;
    bool featureOn    = false;
    bool showControls = true;
    bool showAbout    = false;
    char inputBuf[128] = "Hello, OF!";
};

class ofApp : public ofBaseApp {
public:
    void setup() override;
    void exit()  override;
    void update() override;
    void draw()  override;

    // Exposed so tests.cpp can register tests against it.
    AppState            state;

private:
    ofxImGui::Gui       gui;
    ofxImGuiTestSuite   testSuite;

    void drawMenuBar();
    void drawControlsWindow();
    void drawAboutWindow();
};
