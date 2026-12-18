#include "Interfaces.h"
#include "../Memory/Memory.h"
#include "../../Core/Core.h"
#include "../../SDK/Definitions.h"
#include <TlHelp32.h>
#include <string>
#include <cctype>
#include <cstdint>
#include <format>
#include <boost/algorithm/string/split.hpp>
#include <boost/algorithm/string/classification.hpp>

#pragma warning (disable: 4172)

InterfaceInit_t::InterfaceInit_t(void** pPtr, const char* sDLL, const char* sName, int8_t nType, int8_t nOffset, int8_t nDereferenceCount, bool bNullCheck)
{
	m_pPtr = pPtr;
	m_sDLL = sDLL;
	m_sName = sName;
	m_nType = nType;
	m_nOffset = nOffset;
	m_nDereferenceCount = nDereferenceCount;
	m_bNullCheck = bNullCheck;

	U::Interfaces.AddInterface(this);
}

namespace
{
	// A pointer returned by an interface/signature lookup must refer to a committed,
	// readable region before the initializer attempts to dereference it.
	bool IsReadableAddress(uintptr_t uAddress, size_t iSize)
	{
		if (!uAddress || !iSize || uAddress > UINTPTR_MAX - (iSize - 1))
			return false;

		MEMORY_BASIC_INFORMATION tInfo{};
		if (!VirtualQuery(reinterpret_cast<const void*>(uAddress), &tInfo, sizeof(tInfo)))
			return false;

		if (tInfo.State != MEM_COMMIT || (tInfo.Protect & (PAGE_GUARD | PAGE_NOACCESS)))
			return false;

		const DWORD dwProtection = tInfo.Protect & 0xFF;
		switch (dwProtection)
		{
		case PAGE_READONLY:
		case PAGE_READWRITE:
		case PAGE_WRITECOPY:
		case PAGE_EXECUTE_READ:
		case PAGE_EXECUTE_READWRITE:
		case PAGE_EXECUTE_WRITECOPY:
			break;
		default:
			return false;
		}

		const uintptr_t uRegionBase = reinterpret_cast<uintptr_t>(tInfo.BaseAddress);
		if (uAddress < uRegionBase || iSize > tInfo.RegionSize || uAddress - uRegionBase > tInfo.RegionSize - iSize)
			return false;

		return true;
	}

	std::vector<std::string> SplitModuleList(const char* sModules)
	{
		std::vector<std::string> vModules;
		if (!sModules)
			return vModules;

		const char* pCurrent = sModules;
		while (*pCurrent)
		{
			while (*pCurrent == ',' || std::isspace(static_cast<unsigned char>(*pCurrent)))
				++pCurrent;

			const char* pBegin = pCurrent;
			while (*pCurrent && *pCurrent != ',' && !std::isspace(static_cast<unsigned char>(*pCurrent)))
				++pCurrent;

			if (pCurrent != pBegin)
				vModules.emplace_back(pBegin, pCurrent);
		}

		return vModules;
	}

	void AppendInterfaceFailure(const char* sModule, const InterfaceInit_t& tInterface, const char* sReason)
	{
		U::Core.AppendFailText(std::format(
			"CInterfaces::Initialize() failed to initialize:\n  {}\n  {}\n  {}",
			sModule ? sModule : "<module unavailable>",
			tInterface.m_sName ? tInterface.m_sName : "<unnamed interface>",
			sReason).c_str());
	}
}

bool CInterfaces::Initialize()
{
	m_bFailed = false;

	for (InterfaceInit_t* pInterface : m_vInterfaces)
	{
		if (!pInterface || !pInterface->m_pPtr || !pInterface->m_sDLL || !pInterface->m_sName)
		{
			m_bFailed = true;
			U::Core.AppendFailText("CInterfaces::Initialize() encountered an invalid interface registration.");
			continue;
		}

		InterfaceInit_t& Interface = *pInterface;
		*Interface.m_pPtr = nullptr;

		const auto vModules = SplitModuleList(Interface.m_sDLL);
		const char* sModule = nullptr;
		for (const std::string& sName : vModules)
		{
			if (GetModuleHandleA(sName.c_str()))
			{
				sModule = sName.c_str();
				break;
			}
		}

		if (!sModule)
		{
			std::string sModuleList;
			for (const std::string& sName : vModules)
			{
				if (!sModuleList.empty())
					sModuleList += ", ";
				sModuleList += sName;
			}

			AppendInterfaceFailure(nullptr, Interface, sModuleList.empty() ? "no module name was provided" : sModuleList.c_str());
			m_bFailed = true;
			continue;
		}

		switch (Interface.m_nType)
		{
		case 0:
			*Interface.m_pPtr = U::Memory.FindInterface(sModule, Interface.m_sName);
			break;

		case 1:
			*Interface.m_pPtr = U::Memory.GetModuleExport<void*>(sModule, Interface.m_sName);
			break;

		case 2:
		{
			const uintptr_t uMatch = U::Memory.FindSignature(sModule, Interface.m_sName);
			if (!uMatch || !IsReadableAddress(uMatch + 3, sizeof(int32_t)))
			{
				AppendInterfaceFailure(sModule, Interface, "signature not found or relative operand unreadable");
				m_bFailed = true;
				continue;
			}

			uintptr_t uResolved = U::Memory.RelToAbs(uMatch);
			if (Interface.m_nOffset < 0)
				uResolved -= static_cast<uintptr_t>(-static_cast<int>(Interface.m_nOffset));
			else
				uResolved += static_cast<uintptr_t>(Interface.m_nOffset);

			*Interface.m_pPtr = reinterpret_cast<void*>(uResolved);
			break;
		}

		default:
			AppendInterfaceFailure(sModule, Interface, "unsupported interface lookup type");
			m_bFailed = true;
			continue;
		}

		if (!*Interface.m_pPtr)
		{
			if (Interface.m_bNullCheck)
			{
				AppendInterfaceFailure(sModule, Interface, "lookup returned null");
				m_bFailed = true;
			}
			continue;
		}

		bool bDereferenceFailed = false;
		for (int n = 0; n < Interface.m_nDereferenceCount; ++n)
		{
			const uintptr_t uCurrent = reinterpret_cast<uintptr_t>(*Interface.m_pPtr);
			if (!IsReadableAddress(uCurrent, sizeof(void*)))
			{
				AppendInterfaceFailure(sModule, Interface, std::format("invalid pointer before dereference {}", n + 1).c_str());
				m_bFailed = true;
				bDereferenceFailed = true;
				break;
			}

			*Interface.m_pPtr = *reinterpret_cast<void**>(uCurrent);
		}

		if (bDereferenceFailed)
			continue;

		if (Interface.m_bNullCheck && !*Interface.m_pPtr)
		{
			AppendInterfaceFailure(sModule, Interface, "dereference produced null");
			m_bFailed = true;
		}
	}

	// Do not run dependent Steam/null-interface initialization when a required
	// interface failed above; those routines dereference I::SteamClient and others.
	if (m_bFailed)
		return false;

	m_bFailed = !H::Interfaces.Initialize(); // initialize any null interfaces
	return !m_bFailed;
}
