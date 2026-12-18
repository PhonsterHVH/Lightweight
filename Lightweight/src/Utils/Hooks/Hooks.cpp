#include "Hooks.h"

#include "../../Core/Core.h"

#include <ranges>

// Runs at static-init time for every MAKE_HOOK: just records the hook so Initialize() can find it later.
CHook::CHook(const std::string& sName, void* pInitFunc)
{
	m_pInitFunc = pInitFunc;
	U::Hooks.m_mHooks[sName] = this;
}

bool CHooks::Initialize()
{
	MH_Initialize();

	WndProc::Initialize();

	// Create (but do not yet enable) every hook; each Init() resolves its address and builds the trampoline.
	for (auto& pHook : m_mHooks | std::views::values)
		reinterpret_cast<void(__cdecl*)()>(pHook->m_pInitFunc)();

	// Enable all hooks at once so the game never runs half-hooked.
	m_bFailed = MH_EnableHook(MH_ALL_HOOKS) != MH_OK;
	if (m_bFailed)
		U::Core.AppendFailText("MinHook failed to enable all hooks!");
	return !m_bFailed;
}

bool CHooks::Unload()
{
	m_bFailed = MH_Uninitialize() != MH_OK;
	if (m_bFailed)
		U::Core.AppendFailText("MinHook failed to unload all hooks!");
	WndProc::Unload();
	return !m_bFailed;
}