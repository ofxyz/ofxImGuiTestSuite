# ofxImGuiTestSuite

OpenFrameworks addon wrapping **[Dear ImGui Test Engine](https://github.com/ocornut/imgui_test_engine)** (`imgui_test_engine`) so you can register **`IM_REGISTER_TEST`** GUI automation against apps built with **ofxImGui**.

## Requirements

- **ofxImGui** with a Dear ImGui version matching the **imgui_test_engine** checkout (same minor/patch family as upstream expects — check [Setting Up](https://github.com/ocornut/imgui_test_engine/wiki/Setting-Up)).
- Your **imgui_impl** backend must feed input through ImGui 1.87+ style **`io.AddKeyEvent()` / `io.AddMouse…()`** APIs (current ofxImGui backends generally do).

## 1. Vendor `imgui_test_engine`

From your **`openFrameworks/addons`** folder:

```bash
git submodule add https://github.com/ocornut/imgui_test_engine.git ofxImGuiTestSuite/libs/imgui_test_engine
cd ofxImGuiTestSuite/libs/imgui_test_engine
git fetch --tags
# Pick a tag/commit compatible with your ofxImGui ImGui version (see libs/imgui/src/imgui.h → IMGUI_VERSION).
# git checkout v1.91.X   # example only — verify against imgui_test_engine releases/docs
```

If you do not use submodules, extract the repo into **`libs/imgui_test_engine/`** so **`imgui_te_imconfig.h`** exists at  
`addons/ofxImGuiTestSuite/libs/imgui_test_engine/imgui_te_imconfig.h`.

## 2. Enable hooks in Dear ImGui (whole project)

The test engine hooks live **inside Dear ImGui’s compilation units**. Enable them by defining **`OFX_IMGUI_ENABLE_TEST_ENGINE`** for **every** translation unit that builds ImGui — including **`ofxImGui`**.

**Makefile / Project Generator:** in your app’s **`config.make`** (next to **`Makefile`**):

```make
PROJECT_CFLAGS += -DOFX_IMGUI_ENABLE_TEST_ENGINE
```

**Visual Studio:** *Project Properties → C/C++ → Preprocessor → Preprocessor Definitions* → add **`OFX_IMGUI_ENABLE_TEST_ENGINE`** to **all** configurations/platforms that compile **ofxImGui** and your app (often easiest via a shared `.props` or the PG-generated include chain).

This picks up the optional block at the bottom of **`addons/ofxImGui/src/imconfig.h`**.

## 3. Depend on this addon

Add **`ofxImGuiTestSuite`** after **`ofxImGui`** in **`addons.make`**. Example:

```
ofxImGui
ofxImGuiTestSuite
```

## 4. Runtime wiring (minimal)

After ImGui context exists and **before** your main loop runs steady-state UI:

```cpp
#include "ofxImGuiTestSuite.h"

ofxImGuiTestSuite imguiTests;

void ofApp::setup() {
    // … ofxImGui / ofxBapp init, ImGui::CreateContext already happened …
    imguiTests.setup();  // creates engine, Start(), crash handler
}

void ofApp::exit() {
    imguiTests.shutdown();  // before destroying ImGui context if you manage it manually
}

void ofApp::draw() {
    // … your whole frame including ImGui::Render() …
    imguiTests.postSwap();  // after GPU presents / end of GUI frame — see wiki “PostSwap”
}
```

Optional: call **`imguiTests.showUi()`** from **`draw`** (after **`ImGui::NewFrame()`**) to open the stock Test Engine tooling windows.

Register tests with **`IM_REGISTER_TEST`** from your `.cpp` files (see upstream wiki). For **`IMGUI_TEST_ENGINE_ENABLE_STD_FUNCTION`** and lambdas as **`TestFunc`**, enable the matching imconfig define (see **`imgui_te_imconfig.h`**) **before** including it — extend the guarded block in **`imconfig.h`** if needed.

## First-run capture / ffmpeg

Upstream can compile **screen capture** paths that reference **ffmpeg**. If linking fails, set **`IMGUI_TEST_ENGINE_ENABLE_CAPTURE`** to **`0`** in the optional **`imconfig`** section **before** **`#include "imgui_te_imconfig.h"`** (same pattern as **`IMGUI_TEST_ENGINE_ENABLE_COROUTINE_STDTHREAD_IMPL`** in **`ofxImGui/src/imconfig.h`**).

## References

- [imgui_test_engine — Setting Up](https://github.com/ocornut/imgui_test_engine/wiki/Setting-Up)  
- [imgui_test_engine — Overview](https://github.com/ocornut/imgui_test_engine/wiki/Overview)
