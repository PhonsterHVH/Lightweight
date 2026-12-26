#pragma once
#include "../Macros/Macros.h"
#include <cstdint>

 
 
class CSignature
{
private:
	uintptr_t m_dwVal = 0x0;         
	const char* m_sDLLName;          
	const char* m_sSignature;        
	int8_t m_nOffset;                
	const char* m_sName;             

public:
	 
	constexpr CSignature(const char* sDLLName, const char* sSignature, int8_t nOffset, const char* sName)
		: m_sDLLName(sDLLName), m_sSignature(sSignature), m_nOffset(nOffset), m_sName(sName) {}

	 
	bool Initialize();

	 
	inline uintptr_t operator()() const
	{
		return m_dwVal;
	}

	 
	template <typename T>
	inline T As() const
	{
		return reinterpret_cast<T>(m_dwVal);
	}

	 
	template <typename T, typename... Args>
	inline T Call(Args... args) const
	{
		return reinterpret_cast<T(__fastcall*)(Args...)>(m_dwVal)(args...);
	}
};

 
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
	 
	bool Initialize();
};

ADD_FEATURE_CUSTOM(CSignatures, Signatures, U);

 
 
#define SIGNATURE(name, type, sig, ...) inline type name() \
{ \
	return S::sig##_##name.Call<type>(##__VA_ARGS__); \
}

#define SIGNATURE_ARGS(name, type, sig, args, ...) inline type name##args \
{ \
	return S::sig##_##name.Call<type>(##__VA_ARGS__); \
}
