#pragma once
#include "../Macros/Macros.h"
#include <windows.h>
#include <MinHook/MinHook.h>
#include <unordered_map>
#include <string>

// One hooked game function. Created automatically by MAKE_HOOK (see HookList.cpp) and registered in U::Hooks.
class CHook
{
public:
	void* m_pOriginal = nullptr;   // trampoline to the REAL game function (filled in by MinHook)
	void* m_pInitFunc = nullptr;   // Hooks::<name>::Init - installs this hook when called

public:
	CHook(const std::string& sName, void* pInitFunc);

	// pSrc = game function to patch, pDst = our replacement
	inline void Create(void* pSrc, void* pDst)
	{
		MH_CreateHook(pSrc, pDst, &m_pOriginal);
	}

	template <typename T>
	inline T As() const
	{
		return reinterpret_cast<T>(m_pOriginal);
	}

	template <typename T, typename... Args>
	inline T Call(Args... args) const
	{
		return reinterpret_cast<T(__fastcall*)(Args...)>(m_pOriginal)(args...);
	}
};

// MAKE_HOOK(name, address, returnType, args...)
//   Declares namespace Hooks::name with: Hook (registry entry), FN (function-pointer type), Func (our replacement),
//   and Init (patches `address` to jump to Func). Written as the head of a function: the body follows the macro.
// The DEBUG_HOOKS variant additionally adds a menu toggle per hook (DEBUG_RETURN uses it).
#ifndef DEBUG_HOOKS
	#define MAKE_HOOK(name, address, type, ...) \
	namespace Hooks \
	{ \
		namespace name \
		{ \
			void Init(); \
			inline CHook Hook(#name, Init); \
			using FN = type(__fastcall*)(__VA_ARGS__); \
			type __fastcall Func(__VA_ARGS__); \
		} \
	} \
	void Hooks::name::Init() { Hook.Create(reinterpret_cast<void*>(address), Func); } \
	type __fastcall Hooks::name::Func(__VA_ARGS__)

	#define DEBUG_RETURN(...)
#else
	#define DEBUG_VAR(name) \
	namespace Vars { \
		namespace Hooks { \
			inline ConfigVar<bool> name = { true, { #name }, "Vars::Hooks::"#name##"_", "Hooks", NOSAVE | DEBUGVAR }; \
		} \
	}

	#define MAKE_HOOK(name, address, type, ...) \
	DEBUG_VAR(name) \
	namespace Hooks \
	{ \
		namespace name \
		{ \
			void Init(); \
			inline CHook Hook(#name, Init); \
			using FN = type(__fastcall*)(__VA_ARGS__); \
			type __fastcall Func(__VA_ARGS__); \
		} \
	} \
	void Hooks::name::Init() { Hook.Create(reinterpret_cast<void*>(address), Func); } \
	type __fastcall Hooks::name::Func(__VA_ARGS__)

	#define DEBUG_RETURN(hook, ...) \
		if (!Vars::Hooks::hook[DEFAULT_BIND]) \
			return CALL_ORIGINAL(__VA_ARGS__);
#endif

// Inside a hook body: calls the original game function with the same arguments.
#define CALL_ORIGINAL Hook.As<FN>()

// Owns every registered hook: installs them all at startup and removes them on unload.
class CHooks
{
private:
	bool m_bFailed = false;

public:
	std::unordered_map<std::string, CHook*> m_mHooks = {};   // filled by CHook constructors before Initialize() runs

public:
	bool Initialize();   // MinHook init -> WndProc subclass -> Init() every hook -> enable all
	bool Unload();       // restore all original bytes + window procedure
};

ADD_FEATURE_CUSTOM(CHooks, Hooks, U);

// Subclassed game window procedure: forwards input to ImGui while the menu is open (defined in HookList.cpp).
namespace WndProc
{
	inline HWND hwWindow;
	inline WNDPROC Original;
	LONG __stdcall Func(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

	void Initialize();
	void Unload();
}
