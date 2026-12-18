#pragma once

// ====================================================================================================
// pch.h - precompiled header
//
// The compiler parses this file ONCE per build (pch.cpp) and every other .cpp reuses the result, instead of
// re-reading the ~2 MB of SDK + standard-library headers 60+ times. It is force-included by the project
// (Project Properties > C/C++ > Advanced > Forced Include File), so .cpp files do NOT need to include it.
//
// Rules of thumb:
//   * Put things here only if almost every file needs them AND they rarely change.
//   * Changing anything this file includes (e.g. editing SDK/Vars.h) rebuilds the PCH + all files - same as before,
//     so keep frequently-edited feature headers OUT of here.
//   * Files that must control include order themselves (NetVars.cpp, DllMain.cpp, ...) and third-party sources
//     are excluded from it in the project file (PrecompiledHeader = NotUsing).
// ====================================================================================================

// Third-party libraries from include/. We never edit these, so precompiling them costs nothing in iteration time.
// ORDER MATTERS: TextEditor.h calls std::min/std::max unparenthesised, and <windows.h> (pulled in by MinHook.h and SDK.h)
// defines min/max macros that break that. Keep every header that is not macro-safe ABOVE the first <windows.h> include.
#include <ImGui/TextEditor.h>
#include <ImGui/imgui.h>
#include <ImGui/imgui_internal.h>
#include <ImGui/imgui_stdlib.h>
#include <ImGui/imgui_impl_win32.h>
#include <ImGui/imgui_impl_dx9.h>
#include <MinHook/MinHook.h>

// Game SDK + utilities. SDK.h already pulls in Windows, D3D9, MinHook and the STL containers the project uses.
#include "SDK/SDK.h"

// Used by several features but not part of SDK.h
#include <functional>
