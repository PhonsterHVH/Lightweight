#pragma once
#include "../../../SDK/SDK.h"

class CNoSpreadProjectile
{
private:
	bool ShouldRun(CTFWeaponBase* pWeapon);

public:
	void Run(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CUserCmd* pCmd);

	// ---- no pill rotation -------------------------------------------------------------------------
	// A Grenade Launcher pill gets a random spin from the command number's seed. Most seeds spin it hard,
	// a few (|spin| <= 1) launch it essentially still, which keeps the pill's flight/bounce predictable.
	// The command manager (see Features/CommandManager) steers the command number towards such a seed.
	struct PillSpin_t { bool m_bAngular = false; };

	bool WantsPillSpin(CTFWeaponBase* pWeapon);                                  // feature on + weapon spins its pills
	static int PillSpinFor(int iCommandNumber, bool bAngular);                  // the spin this command number would give
	static bool AllowsPillSpin(int iCommandNumber, const void* pContext);       // CommandAllowsFn: spin is (nearly) zero
};

ADD_FEATURE(CNoSpreadProjectile, NoSpreadProjectile);