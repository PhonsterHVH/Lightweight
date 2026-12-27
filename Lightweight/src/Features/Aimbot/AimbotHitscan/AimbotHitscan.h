#pragma once
#include "../../../SDK/SDK.h"

#include "../AimbotGlobal/AimbotGlobal.h"

class CAimbotHitscan
{
private:
	struct Aim_t
	{
		CBaseEntity* m_pEntity = nullptr;
		TickRecord* m_pRecord = nullptr;
		Vec3 m_vPoint = {};
		int m_nHitbox = -1;
	};

	struct Filter_t : Aim_t
	{
		float m_flBest = 0.f;        
		float m_flCurrent = 0.f;
		bool m_bPriorityOnly = false;
	};

	std::vector<CBaseEntity*> GetCandidates(CTFPlayer* pLocal, CTFWeaponBase* pWeapon);
	bool ShouldTarget(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CBaseEntity* pEntity);
	int GetTargetFlags(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CBaseEntity* pEntity);
	int GetPriorityHitbox(CTFPlayer* pLocal, CTFWeaponBase* pWeapon);

	bool GetOtherPoints(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, int nHitbox, CTFPlayer* pTarget, TickRecord* pRecord, Vec3& vPoint);
	bool GetHitboxPoint(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, int nHitbox, CBaseEntity* pTarget, TickRecord* pRecord, Vec3& vPoint);
	bool GetBuildingPoint(CTFPlayer* pLocal, CBaseEntity* pTarget, Vec3& vPoint);
	bool GetAimPoint(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CBaseEntity* pTarget, TickRecord* pRecord, Vec3& vPoint, int& nHitbox);

	bool HandlePriority(Filter_t& tFilter, CBaseEntity* pEntity);
	bool Store(Filter_t& tFilter, CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CBaseEntity* pEntity, TickRecord* pRecord);
	bool GetTarget(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, Aim_t& tOut);

	bool CanFire(CTFPlayer* pLocal, CTFWeaponBase* pWeapon);
	bool WaitLagFix(CTFPlayer* pTarget);
	TickRecord* PredictRecord(CTFPlayer* pTarget, const std::vector<TickRecord*>& vRecords);
	float GetHitChance(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CBaseEntity* pTarget, const matrix3x4* pBones, const Vec3& vAngle, float flRequired, bool bHeadOnly);
	void PickBestHitbox(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, Aim_t& tTarget);

	std::unordered_map<int, std::pair<int, TickRecord>> m_mPredicted = {};      

	void RunRaytrace(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CUserCmd* pCmd);
	void RunSupport(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CUserCmd* pCmd);    

	CBaseEntity* m_pLockTarget = nullptr;

public:
	void Run(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CUserCmd* pCmd);
};

ADD_FEATURE(CAimbotHitscan, AimbotHitscan);
