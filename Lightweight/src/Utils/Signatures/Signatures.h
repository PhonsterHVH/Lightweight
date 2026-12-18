#pragma once
#include "../Macros/Macros.h"
#include <cstdint>

// A single game-function signature: a byte pattern that is looked up inside a game module and
// resolved to an address once at load time. The pattern table itself lives in SignatureList.inl.
class CSignature
{
private:
	uintptr_t m_dwVal = 0x0;        // resolved address (0 until Initialize() succeeds)
	const char* m_sDLLName;         // module to scan, e.g. "client.dll"
	const char* m_sSignature;       // IDA-style pattern, "?" is a wildcard byte
	int8_t m_nOffset;               // bytes added to the match (e.g. to jump to a call target)
	const char* m_sName;            // human-readable name, used in the failure message

public:
	// constexpr => every signature is constant-initialized at compile time (no startup code, no registry)
	constexpr CSignature(const char* sDLLName, const char* sSignature, int8_t nOffset, const char* sName)
		: m_sDLLName(sDLLName), m_sSignature(sSignature), m_nOffset(nOffset), m_sName(sName) {}

	// Scans the module for the pattern. Returns false (and records a failure message) if it is not found.
	bool Initialize();

	// S::Name() -> raw address
	inline uintptr_t operator()() const
	{
		return m_dwVal;
	}

	// S::Name.As<Fn>() -> address cast to any pointer type
	template <typename T>
	inline T As() const
	{
		return reinterpret_cast<T>(m_dwVal);
	}

	// S::Name.Call<Ret>(args...) -> call the game function directly (x64 __fastcall)
	template <typename T, typename... Args>
	inline T Call(Args... args) const
	{
		return reinterpret_cast<T(__fastcall*)(Args...)>(m_dwVal)(args...);
	}
};

// Declare every signature from SignatureList.inl as  S::Name  (defined once in Signatures.cpp).
namespace S
{
#define SIG_OFS(name, dll, pattern, offset) extern CSignature name;
#include "SignatureList.inl"
}

class CSignatures
{
private:
	bool m_bFailed = false;

public:
	// Resolves every signature. Keeps going after a failure so ALL broken patterns are reported at once.
	bool Initialize();
};

ADD_FEATURE_CUSTOM(CSignatures, Signatures, U);

// Helpers that wrap a signature in a normal-looking function, e.g.
//   SIGNATURE(GetFoo, int, CBaseEntity_GetFoo, this)   ->   int GetFoo() { return S::CBaseEntity_GetFoo.Call<int>(this); }
#define SIGNATURE(name, type, sig, ...) inline type name() \
{ \
	return S::sig##_##name.Call<type>(##__VA_ARGS__); \
}

#define SIGNATURE_ARGS(name, type, sig, args, ...) inline type name##args \
{ \
	return S::sig##_##name.Call<type>(##__VA_ARGS__); \
}
