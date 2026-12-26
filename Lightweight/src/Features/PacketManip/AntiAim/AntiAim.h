#pragma once
#include "../../../SDK/SDK.h"

class CAntiAim
{
private:
	void FakeShotAngles(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CUserCmd* pCmd);
	float GetYaw(CTFPlayer* pLocal, CUserCmd* pCmd, bool bFake, float flPitch);
	float GetPitch(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, float flCurPitch);
	float GetBestPitch(CTFPlayer* pLocal, CTFWeaponBase* pWeapon);
	bool GetTarget(CTFPlayer* pLocal, int iType, float& flYaw, Vec3* pPos = nullptr);
	bool GetFreestandYaw(CTFPlayer* pLocal, float flPitch, float& flOut);
	bool ThreatActive(CTFPlayer* pLocal);
	void MinWalk(CTFPlayer* pLocal, CUserCmd* pCmd);

	int m_iThreatUntil = 0;
	bool m_bDynamic = false;
	int m_iNextDynamic = 0;

public:
	bool AntiAimOn();
	bool YawOn();
	bool ShouldRun(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CUserCmd* pCmd);
	void Run(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CUserCmd* pCmd, bool bSendPacket);
	void Draw(CTFPlayer* pLocal);

	inline int AntiAimTicks() { return 2; }

	Vec2 vFakeAngles = {};
	Vec2 vRealAngles = {};
	std::vector<std::pair<Vec3, Vec3>> vEdgeTrace = {};
};

ADD_FEATURE(CAntiAim, AntiAim);
