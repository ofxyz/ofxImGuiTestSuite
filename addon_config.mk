# ofxImGuiTestSuite — Dear ImGui Test Engine (https://github.com/ocornut/imgui_test_engine)
# After vendoring libs/imgui_test_engine, GNU Make / PG will compile these sources.

meta:
	ADDON_NAME = ofxImGuiTestSuite
	ADDON_DESCRIPTION = Dear ImGui Test Engine wrapper for OpenFrameworks + ofxImGui
	ADDON_TAGS = "gui" "testing"
	ADDON_URL = https://github.com/ocornut/imgui_test_engine

common:
	ADDON_DEPENDENCIES = ofxImGui

	ADDON_INCLUDES = src
	ADDON_INCLUDES += libs/imgui_test_engine/imgui_test_engine

	# Sources from upstream imgui_test_engine
	ADDON_CPP_SOURCES += libs/imgui_test_engine/imgui_test_engine/imgui_capture_tool.cpp
	ADDON_CPP_SOURCES += libs/imgui_test_engine/imgui_test_engine/imgui_te_context.cpp
	ADDON_CPP_SOURCES += libs/imgui_test_engine/imgui_test_engine/imgui_te_coroutine.cpp
	ADDON_CPP_SOURCES += libs/imgui_test_engine/imgui_test_engine/imgui_te_engine.cpp
	ADDON_CPP_SOURCES += libs/imgui_test_engine/imgui_test_engine/imgui_te_exporters.cpp
	ADDON_CPP_SOURCES += libs/imgui_test_engine/imgui_test_engine/imgui_te_perftool.cpp
	ADDON_CPP_SOURCES += libs/imgui_test_engine/imgui_test_engine/imgui_te_ui.cpp
	ADDON_CPP_SOURCES += libs/imgui_test_engine/imgui_test_engine/imgui_te_utils.cpp

	# Exclude upstream dirs that are not part of the engine library
	ADDON_SOURCES_EXCLUDE += libs/imgui_test_engine/app_minimal/%
	ADDON_SOURCES_EXCLUDE += libs/imgui_test_engine/imgui_test_suite/%
	ADDON_SOURCES_EXCLUDE += libs/imgui_test_engine/shared/%
	ADDON_SOURCES_EXCLUDE += libs/imgui_test_engine/build_scripts/%
	ADDON_SOURCES_EXCLUDE += %.md
