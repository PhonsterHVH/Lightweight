#pragma once
#include "../../../SDK/SDK.h"

class CNoSpreadProjectile
{
private:
	bool ShouldRun(CTFWeaponBase* pWeapon);

public:
	void Run(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CUserCmd* pCmd);

	 
	 
	 
	 
	struct PillSpin_t { bool m_bAngular = false; };

	bool WantsPillSpin(CTFWeaponBase* pWeapon);                                   
	static int PillSpinFor(int iCommandNumber, bool bAngular);                   
	static bool AllowsPillSpin(int iCommandNumber, const void* pContext);        
};

ADD_FEATURE(CNoSpreadProjectile, NoSpreadProjectile);