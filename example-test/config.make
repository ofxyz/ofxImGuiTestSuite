# ofxImGuiTestSuite requires this flag across every translation unit that
# compiles Dear ImGui (including ofxImGui itself). It activates the test
# engine hooks inside imgui.cpp, imgui_draw.cpp, etc.
PROJECT_CFLAGS += -DOFX_IMGUI_ENABLE_TEST_ENGINE
