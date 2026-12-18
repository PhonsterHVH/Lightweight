#pragma once
#include "../../SDK/SDK.h"

// ====================================================================================================
// Command manager - decides WHICH command number a usercmd is sent with.
//
// A command number is more than a label: the game derives the crit roll and the projectile random stream
// (spread, pill jitter, pill SPIN) from it. Several features therefore want to "steer" it:
//     crit hack   - wants a number whose seed rolls a crit (or safely skips one)
//     pill spin   - wants a number whose seed launches the pill without rotation
// Each feature registers a CONSTRAINT (a priority + a "does this number work for me?" test). The manager scans
// forward from the current number and returns the one that satisfies the most important constraints, so that
// when everything cannot be satisfied at once the LOWEST priority consumer is the one that gives way.
//
// To add a consumer: register a constraint every tick it is relevant (Clear() -> Add() -> Resolve()).
// ====================================================================================================

using CommandAllowsFn = bool(*)(int iCommandNumber, const void* pContext);

namespace CommandPriorityEnum
{
	enum CommandPriorityEnum
	{
		PillSpinLow = 10,	// pill spin gives way to crits
		Crit = 20,
		PillSpinHigh = 30	// crits give way to pill spin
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

	// pContext must stay alive until Resolve() returns (usually a local of the caller).
	void Add(int iPriority, CommandAllowsFn fAllows, const void* pContext);

	// Scans [iBase, iBase + iAttempts) and returns the command number that satisfies the most important
	// constraints (ties -> the earliest number, i.e. the smallest delay). Returns 0 if not even the most
	// important constraint can be satisfied. piSatisfied (optional) receives how many constraints were met.
	int Resolve(int iBase, int iAttempts, int* piSatisfied = nullptr) const;
};

ADD_FEATURE(CCommandManager, CommandManager);
