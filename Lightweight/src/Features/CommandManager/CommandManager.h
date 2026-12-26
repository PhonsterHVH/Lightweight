#pragma once
#include "../../SDK/SDK.h"

 
 
 
 
 
 
 
 
 
 
 
 
 

using CommandAllowsFn = bool(*)(int iCommandNumber, const void* pContext);

namespace CommandPriorityEnum
{
	enum CommandPriorityEnum
	{
		PillSpinLow = 10,	 
		Crit = 20,
		PillSpinHigh = 30	 
	};
}

class CCommandManager
{
private:
	struct Constraint_t
	{
		int m_iPriority = 0;
		CommandAllowsFn m_fAllows = nullptr;
		const void* m_pContext = nullptr;
	};

	static constexpr int MAX_CONSTRAINTS = 8;
	Constraint_t m_aConstraints[MAX_CONSTRAINTS] = {};
	int m_iCount = 0;

public:
	void Clear() { m_iCount = 0; }
	bool Empty() const { return m_iCount == 0; }

	 
	void Add(int iPriority, CommandAllowsFn fAllows, const void* pContext);

	 
	 
	 
	int Resolve(int iBase, int iAttempts, int* piSatisfied = nullptr) const;
};

ADD_FEATURE(CCommandManager, CommandManager);
