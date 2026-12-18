#include "Signatures.h"

#include "../Memory/Memory.h"
#include "../../Core/Core.h"
#include <format>

// One definition per signature, generated from SignatureList.inl.
namespace S
{
#define SIG_OFS(name, dll, pattern, offset) CSignature name(dll, pattern, offset, #name);
#include "SignatureList.inl"
}

bool CSignature::Initialize()
{
	m_dwVal = U::Memory.FindSignature(m_sDLLName, m_sSignature);
	if (!m_dwVal)
	{
		U::Core.AppendFailText(std::format("CSignature::Initialize() failed to initialize:\n  {}\n  {}\n  {}", m_sName, m_sDLLName, m_sSignature).c_str());
		return false;
	}

	m_dwVal += m_nOffset;
	return true;
}

bool CSignatures::Initialize()
{
	// Expand the list into one Initialize() call per signature (no short-circuit: report every failure).
#define SIG_OFS(name, dll, pattern, offset) if (!S::name.Initialize()) m_bFailed = true;
#include "SignatureList.inl"

	return !m_bFailed;
}
