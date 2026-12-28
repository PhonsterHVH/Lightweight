#include "AimbotHitscan.h"

#include "../Aimbot.h"
#include "../../Ticks/Ticks.h"
#include "../../Resolver/Resolver.h"
#include "../../Players/PlayerUtils.h"
#include "../../Simulation/MovementSimulation/MovementSimulation.h"
#include "../../Visuals/Visuals.h"

#define RAYTRACE_MASK 0x4200400B

enum ERaytraceFlags
{
	RT_IGNORE = 1 << 0,
	RT_BODY_AIM = 1 << 1,
	RT_BODY_AIM_AMBY = 1 << 2
};

class CTraceFilterRaytrace : public ITraceFilter
{
public:
	int m_iTeam = 0;

	bool ShouldHitEntity(IHandleEntity* pHandleEntity, int nContentsMask) override
	{
		auto pEntity = reinterpret_cast<CBaseEntity*>(pHandleEntity);
		if (!pEntity || pEntity->IsProjectile() || pEntity->entindex() == I::EngineClient->GetLocalPlayer())
			return false;

		switch (pEntity->GetClassID())
		{
		case ETFClassID::CBaseAnimating:
		case ETFClassID::CFuncAreaPortalWindow:
		case ETFClassID::CFuncRespawnRoomVisualizer:
		case ETFClassID::CFuncRespawnRoom:
		case ETFClassID::CTFMedigunShield:
		case ETFClassID::CTFAmmoPack:
		case ETFClassID::CTFDroppedWeapon:
		case ETFClassID::CTFRagdoll:
		case ETFClassID::CTFReviveMarker:
		case ETFClassID::CPasstimeBall:
		case ETFClassID::CTFTauntProp:
		case ETFClassID::CCaptureFlag:
		case ETFClassID::CTFProjectile_BallOfFire:
		case ETFClassID::CTFRobotDestruction_Robot:
		case ETFClassID::CSniperDot:
		case ETFClassID::CLaserDot:
			return false;
		case ETFClassID::CTFPlayer:
			return true;
		case ETFClassID::CObjectSentrygun:
		case ETFClassID::CObjectDispenser:
		case ETFClassID::CObjectTeleporter:
			return pEntity->m_iTeamNum() != m_iTeam;
		}
		return true;
	}
	TraceType_t GetTraceType() const override { return TRACE_EVERYTHING; }
};

static inline trace_t TraceBullet(CTFPlayer* pLocal, const Vec3& vStart, const Vec3& vEnd)
{
	CTraceFilterRaytrace tFilter; tFilter.m_iTeam = pLocal->m_iTeamNum();
	Ray_t tRay; tRay.Init(vStart, vEnd);
	trace_t tTrace = {};
	I::EngineTrace->TraceRay(tRay, RAYTRACE_MASK, &tFilter, &tTrace);
	return tTrace;
}

static inline bool IsVisible(const trace_t& tTrace, const CBaseEntity* pEntity)
{
	return tTrace.fraction >= 1.f || tTrace.m_pEnt == pEntity;
}

static inline bool IsSniperRifle(CTFWeaponBase* pWeapon)
{
	switch (pWeapon->GetWeaponID())
	{
	case TF_WEAPON_SNIPERRIFLE:
	case TF_WEAPON_SNIPERRIFLE_DECAP:
	case TF_WEAPON_SNIPERRIFLE_CLASSIC: return true;
	}
	return false;
}

static inline bool IsAmbassador(CTFWeaponBase* pWeapon)
{
	return pWeapon->GetWeaponID() == TF_WEAPON_REVOLVER && SDK::AttribHookValue(0, "set_weapon_mode", pWeapon) == 1;
}

static inline bool HasModifier(int iModifier)
{
	return Vars::Aimbot::Hitscan::Modifiers.Value & iModifier;
}

static inline float TickBaseTime(CTFPlayer* pLocal)
{
	return TICKS_TO_TIME(pLocal->m_nTickBase());
}

static inline bool IsSilent()
{
	return Vars::Aimbot::General::AimType.Value == Vars::Aimbot::General::AimTypeEnum::Silent
		|| Vars::Aimbot::General::AimType.Value == Vars::Aimbot::General::AimTypeEnum::Locking;
}

static inline bool IsShiftTick()
{
	return F::Ticks.IsShiftTick();
}

static inline bool IsDoubletapActive(CTFWeaponBase* pWeapon)
{
	return IsShiftTick() || F::Ticks.GetTicks(pWeapon);
}

static inline bool OutsideFov(const Vec3& vPos)
{
	const float flMax = Vars::Aimbot::General::AimFOV.Value;
	return flMax < 180.f && F::AimbotGlobal.GetPixelFOV(vPos) > flMax;
}

static inline const mstudiobbox_t* GetBBox(CBaseEntity* pEntity, int nHitbox)
{
	auto pSet = pEntity->As<CBaseAnimating>()->GetHitboxSet();
	if (!pSet || nHitbox < 0 || nHitbox >= pSet->numhitboxes)
		return nullptr;
	return pSet->pHitbox(nHitbox);
}

static inline void GetHitboxToWorld(const mstudiobbox_t* pBox, const matrix3x4* aBones, matrix3x4& mOut)
{
	if (pBox->angle.IsZero())
	{
		Math::MatrixCopy(aBones[pBox->bone], mOut);
		return;
	}

	matrix3x4 mHitboxRotation;
	Math::AngleMatrix(pBox->angle, mHitboxRotation);
	Math::ConcatTransforms(aBones[pBox->bone], mHitboxRotation, mOut);
}

static inline bool CanZoomHeadshot(CTFPlayer* pLocal)
{
	return pLocal->InCond(TF_COND_ZOOMED) && fabsf(TickBaseTime(pLocal) - pLocal->m_flFOVTime()) >= 0.2f;
}

static const matrix3x4* GetBuildingBones(CBaseEntity* pTarget)
{
	static std::unordered_map<int, std::pair<float, std::array<matrix3x4, MAXSTUDIOBONES>>> mBones = {};
	auto& [flSimTime, aBones] = mBones[pTarget->entindex()];
	if (flSimTime != pTarget->m_flSimulationTime())
	{
		if (!pTarget->SetupBones(aBones.data(), MAXSTUDIOBONES, BONE_USED_BY_ANYTHING, pTarget->m_flSimulationTime()))
			return nullptr;
		flSimTime = pTarget->m_flSimulationTime();
	}
	return aBones.data();
}

static inline int GetHealth(CBaseEntity* pEntity)
{
	if (pEntity->IsPlayer())
		return pEntity->As<CTFPlayer>()->m_iHealth();
	return pEntity->IsBuilding() ? pEntity->As<CBaseObject>()->m_iHealth() : 0;
}

static float GetChargeDamage(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CBaseEntity* pTarget, bool bHeadshot)
{
	const bool bCrit = pLocal->IsCritBoosted();
	if (!pLocal->InCond(TF_COND_ZOOMED) || !CanZoomHeadshot(pLocal))
		return 50.f * (bCrit ? 3.f : 1.f);

	const float flCharge = pWeapon->As<CTFSniperRifle>()->m_flChargedDamage();
	const float flMod = bHeadshot || bCrit ? 3.f : 1.f;
	float flDamage = std::clamp(flCharge * flMod, 50.f * flMod, 450.f);
	if (flCharge >= 150.f)
		flDamage = SDK::AttribHookValue(flDamage, "sniper_full_charge_damage_bonus", pWeapon);

	if (!pTarget || !pTarget->IsPlayer())
		return flDamage;
	auto pPlayer = pTarget->As<CTFPlayer>();

	flDamage = SDK::AttribHookValue(flDamage, bHeadshot ? "headshot_damage_modify" : "bodyshot_damage_modify", pWeapon);
	flDamage = SDK::AttribHookValue(flDamage, "mult_dmgtaken", pPlayer);
	flDamage = SDK::AttribHookValue(flDamage, "mult_dmgtaken_from_bullets", pPlayer);
	if (!bHeadshot)
	{
		if (pLocal->InCond(TF_COND_OFFENSEBUFF) || pPlayer->InCond(TF_COND_URINE) || pPlayer->InCond(TF_COND_MARKEDFORDEATH) || pPlayer->InCond(TF_COND_ENERGY_BUFF))
			flDamage *= 1.35f;
	}
	else
		flDamage = SDK::AttribHookValue(flDamage, "mult_dmgtaken_from_crit", pPlayer);

	if (pPlayer->InCond(TF_COND_STEALTHED))
		flDamage *= 0.8f;
	if (pPlayer->InCond(TF_COND_MEDIGUN_SMALL_BULLET_RESIST))
		flDamage *= 0.9f;
	else if (pPlayer->InCond(TF_COND_MEDIGUN_UBER_BULLET_RESIST))
		flDamage *= 0.25f;

	if (auto pTargetWeapon = pPlayer->m_hActiveWeapon()->As<CTFWeaponBase>())
	{
		const int iIndex = pTargetWeapon->m_iItemDefinitionIndex();
		if (iIndex == 331)    
			flDamage *= 0.6f;
		if ((iIndex == 312 || iIndex == 41)    
			&& pPlayer->m_iHealth() * 2 < pPlayer->GetMaxHealth() && pPlayer->InCond(TF_COND_AIMING))
			flDamage *= 0.8f;
		if (!bHeadshot && pPlayer->InCond(TF_COND_DEFENSEBUFF))
			flDamage *= 0.65f;
	}

	return flDamage;
}

static float GetDamageAt(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, const Vec3& vFrom, const Vec3& vTo)
{
	auto pInfo = pWeapon->m_pWeaponInfo();
	if (!pInfo)
		return 0.f;

	float flDamage = SDK::AttribHookValue(float(pInfo->m_WeaponData[0].m_nDamage), "mult_dmg", pWeapon);
	if (pLocal->InCond(TF_COND_DISGUISED))
		flDamage = SDK::AttribHookValue(flDamage, "mult_dmg_disguised", pWeapon);

	const float flRandom = flDamage * 0.5f;
	const float flCenter = std::clamp(1.f - std::max(1.f, vFrom.DistTo(vTo)) / 512.f / 2.f, 0.f, 1.f);
	const float flRange = std::max(0.f, flCenter - 0.1f) + 0.1f;
	const float flSpline = flRange * flRange * (3.f - 2.f * flRange);
	return roundf(flDamage - flRandom + 2.f * flRandom * flSpline);
}

bool CAimbotHitscan::ShouldTarget(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CBaseEntity* pEntity)
{
	if (F::AimbotGlobal.ShouldIgnore(pEntity, pLocal, pWeapon))
		return false;

	if (pEntity->IsPlayer())
	{
		auto pPlayer = pEntity->As<CTFPlayer>();
		if (!SDK::FriendlyFire() && pPlayer->m_iTeamNum() == pLocal->m_iTeamNum())
			return false;
		if (pPlayer->IsInvulnerable() || pPlayer->InCond(TF_COND_PHASE))
			return false;
		if (HasModifier(Vars::Aimbot::Hitscan::ModifiersEnum::CheatersOnly) && !F::PlayerUtils.HasTag(pPlayer->entindex(), F::PlayerUtils.TagToIndex(CHEATER_TAG)))
			return false;
		if (HasModifier(Vars::Aimbot::Hitscan::ModifiersEnum::IgnoreHealedBots) && pPlayer->m_nNumHealers() > 0)
		{
			auto pGameRules = I::TFGameRules();
			player_info_t tInfo = {};
			if (pGameRules && pGameRules->m_bPlayingMannVsMachine() && I::EngineClient->GetPlayerInfo(pPlayer->entindex(), &tInfo) && tInfo.fakeplayer)
				return false;
		}
		return true;
	}

	if (pEntity->m_iTeamNum() == pLocal->m_iTeamNum())
		return false;
	if (pEntity->IsBuilding())
		return pEntity->As<CBaseObject>()->m_iHealth() > 0;
	if (pEntity->GetClassID() == ETFClassID::CTFGrenadePipebombProjectile)
		return pEntity->As<CTFGrenadePipebombProjectile>()->m_bTouched() && !IsSniperRifle(pWeapon);
	return true;
}

int CAimbotHitscan::GetTargetFlags(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CBaseEntity* pEntity)
{
	const bool bRifle = IsSniperRifle(pWeapon);
	int iFlags = 0;

	if (pEntity->IsPlayer())
	{
		auto pPlayer = pEntity->As<CTFPlayer>();
		const bool bBulletCharge = pPlayer->InCond(TF_COND_MEDIGUN_UBER_BULLET_RESIST);
		if (HasModifier(Vars::Aimbot::Hitscan::ModifiersEnum::IgnoreVaccinator) && bRifle && bBulletCharge)
			iFlags |= RT_IGNORE;

		if (auto pTargetWeapon = pPlayer->m_hActiveWeapon()->As<CTFWeaponBase>();
			pTargetWeapon && pTargetWeapon->GetWeaponID() == TF_WEAPON_MEDIGUN && SDK::AttribHookValue(0, "set_charge_type", pTargetWeapon) == 3)
		{
			auto pHealed = pTargetWeapon->As<CWeaponMedigun>()->m_hHealingTarget().Get();
			if (pHealed && pHealed->IsPlayer() && pHealed->As<CTFPlayer>()->m_iClass() != TF_CLASS_MEDIC
				&& pPlayer->m_iHealth() > 20 && pWeapon->GetWeaponID() == TF_WEAPON_MINIGUN && bBulletCharge)
				iFlags |= RT_IGNORE;
		}

		if (Vars::Aimbot::Hitscan::ForceBodyAim.Value)
			iFlags |= RT_BODY_AIM;

		if (HasModifier(Vars::Aimbot::Hitscan::ModifiersEnum::BodyaimIfCritImmune) && bRifle
			&& (pPlayer->InCond(TF_COND_DEFENSEBUFF_HIGH) || pPlayer->InCond(TF_COND_DEFENSEBUFF) || bBulletCharge))
			iFlags |= RT_BODY_AIM;

		if (bRifle && !pLocal->InCond(TF_COND_ZOOMED))
		{
			const float flCharge = pWeapon->As<CTFSniperRifle>()->m_flChargedDamage();
			if (flCharge <= 0.f && !(pWeapon->GetWeaponID() == TF_WEAPON_SNIPERRIFLE_CLASSIC && flCharge >= 150.f))
				iFlags |= RT_BODY_AIM;
		}

		if ((HasModifier(Vars::Aimbot::Hitscan::ModifiersEnum::AmbyBodyaimIfLethal) || Vars::Aimbot::Hitscan::PriorityHitbox.Value == Vars::Aimbot::Hitscan::PriorityHitboxEnum::Best) && IsAmbassador(pWeapon)
			&& (pLocal->IsCritBoosted() || int(GetDamageAt(pLocal, pWeapon, pLocal->GetShootPos(), pPlayer->GetCenter())) >= pPlayer->m_iHealth()))
			iFlags |= RT_BODY_AIM | RT_BODY_AIM_AMBY;
	}

	const bool bBest = Vars::Aimbot::Hitscan::PriorityHitbox.Value == Vars::Aimbot::Hitscan::PriorityHitboxEnum::Best;
	if (bRifle && (!pEntity->IsPlayer() || bBest || HasModifier(Vars::Aimbot::Hitscan::ModifiersEnum::BodyaimIfLethal))
		&& GetChargeDamage(pLocal, pWeapon, pEntity, false) >= GetHealth(pEntity))
		iFlags |= RT_BODY_AIM;

	return iFlags;
}

int CAimbotHitscan::GetPriorityHitbox(CTFPlayer* pLocal, CTFWeaponBase* pWeapon)
{
	int nHitbox = Vars::Aimbot::Hitscan::PriorityHitbox.Value;         

	if (Vars::Aimbot::Hitscan::DoubletapHitbox.Value && IsDoubletapActive(pWeapon))
		nHitbox = Vars::Aimbot::Hitscan::DoubletapHitbox.Value;    

	if (nHitbox == Vars::Aimbot::Hitscan::PriorityHitboxEnum::Best)
		return IsSniperRifle(pWeapon) || IsAmbassador(pWeapon) ? HITBOX_HEAD : HITBOX_PELVIS;

	if (nHitbox == HITBOX_HEAD && !IsSniperRifle(pWeapon) && !IsAmbassador(pWeapon))
		return HITBOX_PELVIS;

	return nHitbox;
}

//my multipoint works by prefering the most centered ones, the slider controls how many candidates we have as well as how like far from center these candidates are
//we have a max of 26 candidates because we go for edges 12, faces 6 and corners 8.
//goofy shit
bool CAimbotHitscan::GetOtherPoints(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, int nHitbox, CTFPlayer* pTarget, TickRecord* pRecord, Vec3& vPoint)
{
	const float flPointScale = Vars::Aimbot::Hitscan::PointScale.Value;
	if (flPointScale <= 0.f || nHitbox != GetPriorityHitbox(pLocal, pWeapon) || IsDoubletapActive(pWeapon))
		return false;

	auto pBox = GetBBox(pTarget, nHitbox);
	if (!pBox || !pRecord)
		return false;

	const float flNormalized = std::clamp(flPointScale, 1.f, 100.f) / 100.f;
	const float flOffsetScale = std::clamp(flNormalized - 0.05f, 0.01f, 0.95f);
	const int nPointCount = 8 + 2 * static_cast<int>(std::lround(flNormalized * 9.f));

	const float flModelScale = pTarget->m_flModelScale();
	const Vec3 vMins = pBox->bbmin * flModelScale;
	const Vec3 vMaxs = pBox->bbmax * flModelScale;
	const Vec3 vCenter = (vMins + vMaxs) * 0.5f;
	const Vec3 vHalfSize = (vMaxs - vMins) * 0.5f;

	static constexpr std::array<std::array<int, 3>, 26> aDirections = {{
		{{-1, -1, -1}}, {{-1,  1, -1}}, {{ 1,  1, -1}}, {{ 1, -1, -1}},
		{{ 1,  1,  1}}, {{-1,  1,  1}}, {{-1, -1,  1}}, {{ 1, -1,  1}},
		{{ 0, -1, -1}}, {{ 0,  1,  1}}, {{ 0,  1, -1}}, {{ 0, -1,  1}},
		{{-1,  0, -1}}, {{ 1,  0,  1}}, {{ 1,  0, -1}}, {{-1,  0,  1}},
		{{-1, -1,  0}}, {{ 1,  1,  0}}, {{-1,  1,  0}}, {{ 1, -1,  0}},
		{{-1,  0,  0}}, {{ 1,  0,  0}}, {{ 0, -1,  0}},
		{{ 0,  1,  0}}, {{ 0,  0, -1}}, {{ 0,  0,  1}}
	}};

	struct Candidate_t
	{
		Vec3 m_vPoint;
		float m_flDistanceSqr;
		int m_iIndex;
	};

	std::array<Candidate_t, 26> aCandidates = {};
	matrix3x4 mHitboxToWorld;
	GetHitboxToWorld(pBox, pRecord->m_aBones, mHitboxToWorld);

	for (int i = 0; i < nPointCount; ++i)
	{
		const auto& vDirection = aDirections[i];
		const Vec3 vLocal = vCenter + Vec3(
			vHalfSize.x * static_cast<float>(vDirection[0]),
			vHalfSize.y * static_cast<float>(vDirection[1]),
			vHalfSize.z * static_cast<float>(vDirection[2])) * flOffsetScale;

		aCandidates[i].m_vPoint = Math::VectorTransform(vLocal, mHitboxToWorld);
		aCandidates[i].m_flDistanceSqr = (vLocal - vCenter).LengthSqr();
		aCandidates[i].m_iIndex = i;
	}

	std::sort(aCandidates.begin(), aCandidates.begin() + nPointCount,
		[](const Candidate_t& a, const Candidate_t& b)
		{
			if (a.m_flDistanceSqr == b.m_flDistanceSqr)
				return a.m_iIndex < b.m_iIndex;
			return a.m_flDistanceSqr < b.m_flDistanceSqr;
		});

	const Vec3 vShootPos = pLocal->GetShootPos();
	for (int i = 0; i < nPointCount; ++i)
	{
		const Vec3& vCandidate = aCandidates[i].m_vPoint;
		if (!IsVisible(TraceBullet(pLocal, vShootPos, vCandidate), pTarget))
			continue;

		vPoint = vCandidate;
		return true;
	}

	return false;
}

bool CAimbotHitscan::GetBuildingPoint(CTFPlayer* pLocal, CBaseEntity* pTarget, Vec3& vPoint)
{
	const matrix3x4* aBones = GetBuildingBones(pTarget);
	if (!aBones)
		return false;

	auto pSet = pTarget->As<CBaseAnimating>()->GetHitboxSet();
	if (!pSet)
		return false;

	const bool bSentry = pTarget->IsSentrygun();
	const bool bDoubletap = IsDoubletapActive(H::Entities.GetWeapon());
	const Vec3 vShootPos = pLocal->GetShootPos();
	for (int i = bSentry ? 1 : 0; i < pSet->numhitboxes; i++)
	{
		auto pBox = pSet->pHitbox(i);
		if (!pBox)
			continue;

		Math::VectorTransform((pBox->bbmin + pBox->bbmax) * 0.5f, aBones[pBox->bone], vPoint);
		if (OutsideFov(vPoint))
			continue;

		if (IsVisible(TraceBullet(pLocal, vShootPos, vPoint), pTarget))
			return true;

		if (bDoubletap && (bSentry ? i == 1 : i == 0))
			return false;
	}
	return false;
}

bool CAimbotHitscan::GetHitboxPoint(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, int nHitbox, CBaseEntity* pTarget, TickRecord* pRecord, Vec3& vPoint)
{
	if (pTarget->IsPlayer())
	{
		auto pBox = GetBBox(pTarget, nHitbox);
		if (!pRecord || !pBox)
			return false;
		const float flModelScale = pTarget->As<CTFPlayer>()->m_flModelScale();
		matrix3x4 mHitboxToWorld;
		GetHitboxToWorld(pBox, pRecord->m_aBones, mHitboxToWorld);
		Math::VectorTransform((pBox->bbmin + pBox->bbmax) * (0.5f * flModelScale), mHitboxToWorld, vPoint);
	}
	else if (pTarget->IsBuilding())
		return GetBuildingPoint(pLocal, pTarget, vPoint);
	else
		vPoint = pTarget->GetCenter();

	if (OutsideFov(vPoint))
		return false;

	const Vec3 vShootPos = pLocal->GetShootPos();
	trace_t tTrace = TraceBullet(pLocal, vShootPos, vPoint);
	if (!IsVisible(tTrace, pTarget))
		return pTarget->IsPlayer() && GetOtherPoints(pLocal, pWeapon, nHitbox, pTarget->As<CTFPlayer>(), pRecord, vPoint);

	if (nHitbox == HITBOX_HEAD && pTarget->IsPlayer() && tTrace.hitbox != HITBOX_HEAD && tTrace.hitgroup != 0)
	{
		const Vec3 vOriginal = vPoint;
		for (int i = 0; i < 64 && tTrace.hitbox != HITBOX_HEAD && tTrace.m_pEnt == pTarget; i++)
		{
			vPoint.z += 1.f;
			tTrace = TraceBullet(pLocal, vShootPos, vPoint);
			if (tTrace.hitgroup <= 0 || !IsVisible(tTrace, pTarget))
			{
				vPoint = vOriginal;
				break;
			}
		}
	}

	return true;
}

bool CAimbotHitscan::GetAimPoint(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CBaseEntity* pTarget, TickRecord* pRecord, Vec3& vPoint, int& nHitbox)
{
	int nPriority = GetPriorityHitbox(pLocal, pWeapon);
	const int iFlags = GetTargetFlags(pLocal, pWeapon, pTarget);
	if (iFlags & RT_IGNORE)
		return false;

	const bool bRifle = IsSniperRifle(pWeapon);
	bool bIgnoreChargeTest = false;
	if (iFlags & RT_BODY_AIM)
		nPriority = HITBOX_PELVIS, bIgnoreChargeTest = true;

	if (!pTarget->IsPlayer())
	{
		if (!GetHitboxPoint(pLocal, pWeapon, -1, pTarget, nullptr, vPoint))
			return false;
		nHitbox = -1;
		return true;
	}

	if (nPriority == HITBOX_HEAD && HasModifier(Vars::Aimbot::Hitscan::ModifiersEnum::AmbyWaitForSpread) && !(iFlags & RT_BODY_AIM_AMBY)
		&& IsAmbassador(pWeapon) && pWeapon->GetWeaponSpread() > 0.f)
		return false;

	const bool bDoubletap = IsDoubletapActive(pWeapon);
	for (int i = -1; i < 4; i++)
	{
		if (i == nPriority || i >= 0 && !(Vars::Aimbot::Hitscan::Hitboxes.Value & (1 << i)))
			continue;

		const int nTarget = i == -1 ? nPriority : i;
		if (nTarget != nPriority && bDoubletap)
			return false;

		if (bRifle && (!bIgnoreChargeTest || nTarget != nPriority) && pWeapon->As<CTFSniperRifle>()->m_flChargedDamage() < 150.f)
		{
			const float flDamage = GetChargeDamage(pLocal, pWeapon, pTarget, nTarget == HITBOX_HEAD);
			const int iHealth = GetHealth(pTarget);
			if (HasModifier(Vars::Aimbot::Hitscan::ModifiersEnum::WaitForCharge) && flDamage < iHealth)
				continue;

			if (HasModifier(Vars::Aimbot::Hitscan::ModifiersEnum::WaitForHeadshot) && flDamage < iHealth
				&& !(nTarget == HITBOX_HEAD && CanZoomHeadshot(pLocal)))
				continue;
		}

		if (GetHitboxPoint(pLocal, pWeapon, nTarget, pTarget, pRecord, vPoint))
		{
			nHitbox = nTarget;
			return true;
		}
	}

	if (Vars::Aimbot::Hitscan::Hitboxes.Value & Vars::Aimbot::Hitscan::HitboxesEnum::Limbs)
	{
		auto pSet = pTarget->As<CBaseAnimating>()->GetHitboxSet();
		if (!pSet)
			return false;

		for (int i = 0; i < pSet->numhitboxes; ++i)
		{
			const int nBaseHitbox = pTarget->GetHitboxToBase(i);
			if (nBaseHitbox < HITBOX_LEFT_UPPERARM || nBaseHitbox > HITBOX_RIGHT_FOOT)
				continue;

			if (GetHitboxPoint(pLocal, pWeapon, i, pTarget, pRecord, vPoint))
			{
				nHitbox = i;
				return true;
			}
		}
	}

	return false;
}

bool CAimbotHitscan::HandlePriority(Filter_t& tFilter, CBaseEntity* pEntity)
{
	auto pBest = tFilter.m_pEntity;
	if (!pBest || pBest == pEntity || !pBest->IsPlayer() || !pEntity->IsPlayer())
		return true;

	auto GetRank = [](CBaseEntity* p)
	{
		return F::PlayerUtils.IsPrioritized(p->entindex()) ? F::PlayerUtils.GetPriority(p->entindex()) : 0;
	};
	const int iBest = GetRank(pBest), iCurrent = GetRank(pEntity);

	if (tFilter.m_bPriorityOnly && !iCurrent)
		return false;
	if (!iBest && !iCurrent)
		return true;
	if (iBest > iCurrent)
		return false;

	tFilter.m_pEntity = nullptr;
	tFilter.m_bPriorityOnly = true;
	return true;
}

bool CAimbotHitscan::Store(Filter_t& tFilter, CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CBaseEntity* pEntity, TickRecord* pRecord)
{
	Vec3 vPoint; int nHitbox = -1;
	if (!GetAimPoint(pLocal, pWeapon, pEntity, pRecord, vPoint, nHitbox) || !HandlePriority(tFilter, pEntity))
		return false;

	if (Vars::Aimbot::General::TargetSelection.Value == Vars::Aimbot::General::TargetSelectionEnum::Distance)
		tFilter.m_flBest = tFilter.m_flCurrent;
	else
	{
		const float flFov = F::AimbotGlobal.GetPixelFOV(vPoint);
		if (tFilter.m_pEntity && flFov > tFilter.m_flBest)
			return false;
		tFilter.m_flBest = flFov;
	}

	tFilter.m_pEntity = pEntity;
	tFilter.m_pRecord = pRecord;
	tFilter.m_vPoint = vPoint;
	tFilter.m_nHitbox = nHitbox;
	return true;
}

std::vector<CBaseEntity*> CAimbotHitscan::GetCandidates(CTFPlayer* pLocal, CTFWeaponBase* pWeapon)
{
	struct Candidate_t { CBaseEntity* m_pEntity; int m_iPriority; float m_flSort; };
	std::vector<Candidate_t> vCandidates = {};

	const Vec3 vShootPos = pLocal->GetShootPos();
	const bool bDistance = Vars::Aimbot::General::TargetSelection.Value != Vars::Aimbot::General::TargetSelectionEnum::FOV;
	const int iTarget = Vars::Aimbot::General::Target.Value;

	auto AddGroup = [&](auto eGroup)
	{
		for (auto pEntity : H::Entities.GetGroup(eGroup))
		{
			if (!ShouldTarget(pLocal, pWeapon, pEntity))
				continue;

			vCandidates.push_back({ pEntity, pEntity->IsPlayer() ? F::AimbotGlobal.GetPriority(pEntity->entindex()) : 0,
				bDistance ? vShootPos.DistTo(pEntity->m_vecOrigin()) : F::AimbotGlobal.GetPixelFOV(pEntity->GetCenter()) });
		}
	};

	if (iTarget & Vars::Aimbot::General::TargetEnum::Players)
		AddGroup(SDK::FriendlyFire() ? EntityEnum::PlayerAll : EntityEnum::PlayerEnemy);
	if (iTarget & Vars::Aimbot::General::TargetEnum::Building)
		AddGroup(EntityEnum::BuildingEnemy);
	if (iTarget & Vars::Aimbot::General::TargetEnum::Stickies)
		AddGroup(EntityEnum::WorldProjectile);
	if (iTarget & Vars::Aimbot::General::TargetEnum::NPCs)
		AddGroup(EntityEnum::WorldNPC);
	if (iTarget & Vars::Aimbot::General::TargetEnum::Bombs)
		AddGroup(EntityEnum::WorldBomb);

	std::stable_sort(vCandidates.begin(), vCandidates.end(), [](const Candidate_t& a, const Candidate_t& b)
	{
		return a.m_iPriority != b.m_iPriority ? a.m_iPriority > b.m_iPriority : a.m_flSort < b.m_flSort;
	});
	const int iMaxTargets = F::AimbotGlobal.GetMaxTargets(Vars::Aimbot::General::MaxTargets.Value);
	if (int(vCandidates.size()) > iMaxTargets)
		vCandidates.resize(iMaxTargets);

	std::vector<CBaseEntity*> vReturn = {};
	for (auto& tCandidate : vCandidates)
		vReturn.push_back(tCandidate.m_pEntity);
	return vReturn;
}

bool CAimbotHitscan::GetTarget(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, Aim_t& tOut)
{
	Filter_t tFilter = {};
	const Vec3 vShootPos = pLocal->GetShootPos();
	const bool bRifle = IsSniperRifle(pWeapon);
	const bool bHistory = F::Backtrack.UseHistory();
	const bool bByDistance = Vars::Aimbot::General::TargetSelection.Value == Vars::Aimbot::General::TargetSelectionEnum::Distance;
	auto pInfo = pWeapon->m_pWeaponInfo();
	const float flMaxRange = pInfo ? pInfo->m_WeaponData[0].m_flRange : 0.f;

	auto Handle = [&](const Vec3& vOrigin)
	{
		tFilter.m_flCurrent = pLocal->m_vecOrigin().DistTo(vOrigin);
		if (bByDistance && tFilter.m_pEntity && tFilter.m_flCurrent >= tFilter.m_flBest)
			return false;
		return flMaxRange <= 0.f || tFilter.m_flCurrent <= flMaxRange;
	};

	for (auto pEntity : GetCandidates(pLocal, pWeapon))
	{
		if (m_pLockTarget && m_pLockTarget != pEntity)
			continue;

		if (!pEntity->IsPlayer())
		{
			if (Handle(pEntity->m_vecOrigin()))
				Store(tFilter, pLocal, pWeapon, pEntity, nullptr);
			continue;
		}

		auto pPlayer = pEntity->As<CTFPlayer>();
		std::vector<TickRecord*> vRecords = {};
		if (!F::Backtrack.GetRecords(pEntity, vRecords))
			continue;

		TickRecord* pPredicted = PredictRecord(pPlayer, vRecords);
		if (pPredicted)
			vRecords = { pPredicted };

		const bool bResolved = bRifle && (F::Resolver.GetAngles(pPlayer) || fabsf(pPlayer->m_angEyeAnglesX()) >= 90.f);
		const float flViewFov = bRifle
			? Math::CalcFov(pPlayer->GetEyeAngles(), Math::CalcAngle(pPlayer->GetShootPos(), vShootPos)) : 0.f;
		const bool bLookingAtUs = bResolved && flViewFov < 10.f;

		float flClosest = -1.f;
		bool bLast = false;
		for (int i = 0; i < int(vRecords.size()) && !bLast; i++)
		{
			auto pRecord = vRecords[i];
			if (pRecord != pPredicted && !F::Backtrack.IsValidRecord(*pRecord))
				continue;
			bLast = !bHistory;         

			if (!Handle(pRecord->m_vOrigin))
				continue;

			if (!bRifle)
			{
				const float flDist = vShootPos.DistTo(pRecord->m_vOrigin + (pRecord->m_vMins + pRecord->m_vMaxs) * 0.5f);
				if (flClosest > 0.f && flDist >= flClosest)
					continue;
				if (Store(tFilter, pLocal, pWeapon, pEntity, pRecord))
					flClosest = flDist;
				continue;
			}

			if (bResolved)
			{
				if (!bLookingAtUs && (i > 0 || !bHistory))
					break;
			}
			else if (flClosest > 0.f && flViewFov >= flClosest)
				break;              

			if (Store(tFilter, pLocal, pWeapon, pEntity, pRecord))
				flClosest = flViewFov;
		}
	}

	tOut = tFilter;
	return tOut.m_pEntity;
}

bool CAimbotHitscan::CanFire(CTFPlayer* pLocal, CTFWeaponBase* pWeapon)
{
	if (F::Ticks.m_bRecharge)
		return false;
	if (IsShiftTick())
		return true;
	if (pWeapon->GetWeaponID() == TF_WEAPON_MINIGUN && pWeapon->As<CTFMinigun>()->m_iWeaponState() <= AC_STATE_STARTFIRING)
		return false;
	if (SDK::AttribHookValue(0, "sniper_only_fire_zoomed", pWeapon) && !pLocal->InCond(TF_COND_ZOOMED))
		return false;
	if (!pWeapon->HasPrimaryAmmoForShot())
		return false;
	if (pWeapon->IsInReload())
		return true;
	return pWeapon->m_flNextPrimaryAttack() <= TickBaseTime(pLocal);
}

bool CAimbotHitscan::WaitLagFix(CTFPlayer* pTarget)
{
	if (!(Vars::Backtrack::PositionAdjust.Value & Vars::Backtrack::PositionAdjustEnum::AccurateUnlag) || IsShiftTick())
		return false;

	std::vector<TickRecord*> vRecords = {};
	auto pNetChan = I::EngineClient->GetNetChannelInfo();
	if (!pNetChan || !F::Backtrack.GetRecords(pTarget, vRecords) || vRecords.size() < 2)
		return false;

	const int iLatencyTicks = TIME_TO_TICKS(pNetChan->GetLatency(FLOW_OUTGOING));
	if (iLatencyTicks >= TIME_TO_TICKS(0.2f) && !vRecords[1]->m_bInvalid)
		return false;

	const float flSpeed = pTarget->m_vecVelocity().Length2D();
	if (flSpeed < 0.1f)
		return false;

	const int iTicksToBreak = std::clamp(int(64.f / TICK_INTERVAL / flSpeed + 0.5f), 0, TIME_TO_TICKS(1.f));
	const int iUpdateDelta = std::clamp(I::ClientState->m_ClockDriftMgr.m_nServerTick - vRecords[0]->m_iServerTick, 0, TIME_TO_TICKS(1.f)) + iLatencyTicks;
	return iUpdateDelta > iTicksToBreak;
}

#define SEEDS 256
#define MAX_PELLETS 64

static const std::array<std::pair<float, float>, SEEDS + MAX_PELLETS>& GetSpreadTable()
{
	static const auto aTable = []()
	{
		std::array<std::pair<float, float>, SEEDS + MAX_PELLETS> aReturn = {};
		for (int i = 0; i < int(aReturn.size()); i++)
		{
			SDK::RandomSeed(i);
			const float x = SDK::RandomFloat(-0.5f, 0.5f) + SDK::RandomFloat(-0.5f, 0.5f);
			const float y = SDK::RandomFloat(-0.5f, 0.5f) + SDK::RandomFloat(-0.5f, 0.5f);
			aReturn[i] = { x, y };
		}
		return aReturn;
	}();
	return aTable;
}

static const std::pair<float, float> s_aFixedSpread[] = {
	{ 0.f, 0.f }, { 1.f, 0.f }, { -1.f, 0.f }, { 0.f, -1.f }, { 0.f, 1.f },
	{ 0.85f, -0.85f }, { 0.85f, 0.85f }, { -0.85f, -0.85f }, { -0.85f, 0.85f }, { 0.f, 0.f }
};

struct HitBox_t
{
	const matrix3x4* m_pBone;
	Vec3 m_vMins, m_vMaxs;
	int m_iIndex;
};

static inline float RayBox(const Vec3& vStart, const Vec3& vDir, const HitBox_t& tBox)
{
	const matrix3x4& m = *tBox.m_pBone;
	const Vec3 vRelative = { vStart.x - m[0][3], vStart.y - m[1][3], vStart.z - m[2][3] };
	float flEnter = 0.f, flExit = std::numeric_limits<float>::max();
	for (int i = 0; i < 3; i++)
	{
		const float flOrigin = m[0][i] * vRelative.x + m[1][i] * vRelative.y + m[2][i] * vRelative.z;
		const float flDir = m[0][i] * vDir.x + m[1][i] * vDir.y + m[2][i] * vDir.z;
		const float flMin = i == 0 ? tBox.m_vMins.x : i == 1 ? tBox.m_vMins.y : tBox.m_vMins.z;
		const float flMax = i == 0 ? tBox.m_vMaxs.x : i == 1 ? tBox.m_vMaxs.y : tBox.m_vMaxs.z;
		if (fabsf(flDir) < 1e-8f)
		{
			if (flOrigin < flMin || flOrigin > flMax)
				return -1.f;
			continue;
		}

		float flNear = (flMin - flOrigin) / flDir, flFar = (flMax - flOrigin) / flDir;
		if (flNear > flFar)
			std::swap(flNear, flFar);
		flEnter = std::max(flEnter, flNear), flExit = std::min(flExit, flFar);
		if (flEnter > flExit)
			return -1.f;
	}
	return flEnter;
}

float CAimbotHitscan::GetHitChance(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CBaseEntity* pTarget, const matrix3x4* pBones, const Vec3& vAngle, float flRequired, bool bHeadOnly)
{
	auto pInfo = pWeapon->m_pWeaponInfo();
	auto pSet = pTarget->As<CBaseAnimating>()->GetHitboxSet();
	const float flSpread = pWeapon->GetWeaponSpread();
	if (!pInfo || !pSet || flSpread <= 0.f)
		return 1.f;

	const int iBase = pInfo->m_WeaponData[0].m_nBulletsPerShot;
	const int iBullets = std::clamp(int(SDK::AttribHookValue(float(iBase), "mult_bullets_per_shot", pWeapon)), 1, MAX_PELLETS);

	static auto tf_use_fixed_weaponspreads = H::ConVars.FindVar("tf_use_fixed_weaponspreads");
	const bool bFixed = iBase > 1 && pWeapon->GetWeaponID() != TF_WEAPON_MINIGUN
		&& ((tf_use_fixed_weaponspreads && tf_use_fixed_weaponspreads->GetInt()) || SDK::AttribHookValue(0, "fixed_shot_pattern", pWeapon));

	const float flSinceShot = TickBaseTime(pLocal) - pWeapon->m_flLastFireTime();
	float flFirstScale = 1.f;
	if (iBullets > 1 ? flSinceShot > 0.25f : flSinceShot > 1.25f)
		flFirstScale = SDK::AttribHookValue(0.f, "mult_spread_scale_first_shot", pWeapon) / 0.5f;

	const float flScale = pTarget->IsPlayer() ? pTarget->As<CTFPlayer>()->m_flModelScale() : 1.f;
	std::array<HitBox_t, 32> aBoxes; int iBoxes = 0;
	std::array<Vec3, 32> aCenters; Vec3 vCenter = {};
	for (int i = 0; i < pSet->numhitboxes && iBoxes < int(aBoxes.size()); i++)
	{
		auto pBox = pSet->pHitbox(i);
		if (!pBox)
			continue;

		aBoxes[iBoxes] = { &pBones[pBox->bone], pBox->bbmin * flScale, pBox->bbmax * flScale, i };
		Math::VectorTransform((pBox->bbmin + pBox->bbmax) * (0.5f * flScale), pBones[pBox->bone], aCenters[iBoxes]);
		vCenter += aCenters[iBoxes];
		iBoxes++;
	}
	if (!iBoxes)
		return 1.f;

	vCenter = vCenter / float(iBoxes);
	float flRadius = 0.f;
	for (int i = 0; i < iBoxes; i++)
		flRadius = std::max(flRadius, vCenter.DistTo(aCenters[i]) + aBoxes[i].m_vMins.DistTo(aBoxes[i].m_vMaxs) * 0.5f);

	const Vec3 vStart = pLocal->GetShootPos();
	const float flRange = pInfo->m_WeaponData[0].m_flRange;
	const Vec3 vToCenter = vCenter - vStart;
	Vec3 vForward, vRight, vUp; Math::AngleVectors(vAngle, &vForward, &vRight, &vUp);

	auto Lands = [&](float x, float y)
	{
		Vec3 vDir = vForward + vRight * (x * flSpread) + vUp * (y * flSpread);
		vDir = vDir / vDir.Length();

		const float flAlong = vToCenter.Dot(vDir);
		if (flAlong < 0.f || vToCenter.Dot(vToCenter) - flAlong * flAlong > flRadius * flRadius)
			return false;

		int iHit = -1; float flNearest = flRange;
		for (int i = 0; i < iBoxes; i++)
		{
			const float flDistance = RayBox(vStart, vDir, aBoxes[i]);
			if (flDistance < 0.f || flDistance > flNearest)
				continue;

			if (!bHeadOnly)
				return true;
			flNearest = flDistance, iHit = aBoxes[i].m_iIndex;
		}
		return iHit == HITBOX_HEAD;
	};

	const int iSeeds = bFixed ? 1 : SEEDS;          
	const int iTotal = iSeeds * iBullets;
	const int iNeeded = flRequired < 0.f ? iTotal + 1 : int(ceilf(flRequired * iTotal));
	const auto& aTable = GetSpreadTable();

	int iHits = 0, iDone = 0;
	for (int iSeed = 0; iSeed < iSeeds; iSeed++)
	{
		for (int i = 0; i < iBullets; i++, iDone++)
		{
			float x, y;
			if (bFixed)
				x = s_aFixedSpread[i % std::size(s_aFixedSpread)].first * 0.5f, y = s_aFixedSpread[i % std::size(s_aFixedSpread)].second * 0.5f;
			else
			{
				const float flMult = i == 0 ? flFirstScale : 1.f;
				x = aTable[iSeed + i].first * flMult, y = aTable[iSeed + i].second * flMult;
			}
			iHits += Lands(x, y);
		}

		if (flRequired >= 0.f && (iHits >= iNeeded || iHits + (iTotal - iDone) < iNeeded))
			break;
	}

	return float(iHits) / float(iTotal);
}

void CAimbotHitscan::PickBestHitbox(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, Aim_t& tTarget)
{
	if (Vars::Aimbot::Hitscan::PriorityHitbox.Value != Vars::Aimbot::Hitscan::PriorityHitboxEnum::Best || Vars::Aimbot::General::NoSpread.Value
		|| !tTarget.m_pRecord || !tTarget.m_pEntity->IsPlayer() || IsSniperRifle(pWeapon) || IsAmbassador(pWeapon) || IsDoubletapActive(pWeapon))
		return;

	const Vec3 vShootPos = pLocal->GetShootPos();
	auto Chance = [&](const Vec3& vPoint)
	{
		return GetHitChance(pLocal, pWeapon, tTarget.m_pEntity, tTarget.m_pRecord->m_aBones, Math::CalcAngle(vShootPos, vPoint), -1.f, false);
	};

	float flBest = Chance(tTarget.m_vPoint);
	for (int nHitbox : { HITBOX_PELVIS, HITBOX_SPINE0, HITBOX_SPINE1 })
	{
		if (flBest >= 0.999f)
			return;

		Vec3 vPoint;
		const int iBit = 1 << nHitbox;       
		if (nHitbox == tTarget.m_nHitbox || !(Vars::Aimbot::Hitscan::Hitboxes.Value & iBit)
			|| !GetHitboxPoint(pLocal, pWeapon, nHitbox, tTarget.m_pEntity, tTarget.m_pRecord, vPoint))
			continue;

		if (const float flChance = Chance(vPoint); flChance > flBest + 0.01f)
			flBest = flChance, tTarget.m_vPoint = vPoint, tTarget.m_nHitbox = nHitbox;
	}
}

TickRecord* CAimbotHitscan::PredictRecord(CTFPlayer* pTarget, const std::vector<TickRecord*>& vRecords)
{
	if (!(Vars::Backtrack::PositionAdjust.Value & Vars::Backtrack::PositionAdjustEnum::LagPrediction) || !F::Backtrack.CanBacktrack()
		|| IsShiftTick() || vRecords.size() < 3 || (vRecords[0]->m_vOrigin - vRecords[1]->m_vOrigin).Length2DSqr() <= 4096.f)
		return nullptr;

	auto& [iTick, tPredicted] = m_mPredicted[pTarget->entindex()];
	if (iTick == I::GlobalVars->tickcount)
		return &tPredicted;

	int aGaps[4] = {}; const int iGaps = std::min(int(vRecords.size()) - 1, 4);
	for (int i = 0; i < iGaps; i++)
		aGaps[i] = TIME_TO_TICKS(vRecords[i]->m_flSimTime - vRecords[i + 1]->m_flSimTime);
	std::sort(aGaps, aGaps + iGaps);
	const int iCadence = aGaps[iGaps / 2];
	if (iCadence < 1 || aGaps[0] < iCadence - 1 || aGaps[iGaps - 1] > iCadence + 1)
		return nullptr;

	auto pNetChan = I::EngineClient->GetNetChannelInfo();
	if (!pNetChan)
		return nullptr;

	const int iArrival = I::ClientState->m_ClockDriftMgr.m_nServerTick + 1 + TIME_TO_TICKS(pNetChan->GetLatency(FLOW_OUTGOING));
	const int iTicks = std::max(iArrival - vRecords[0]->m_iServerTick, 0) / iCadence * iCadence;
	if (iTicks > TIME_TO_TICKS(1.f))
		return nullptr;

	Vec3 vOrigin = vRecords[0]->m_vOrigin;
	if (iTicks)
	{
		MoveStorage tStorage;
		F::MoveSim.Initialize(pTarget, tStorage, true, true, true, false);
		const bool bFailed = tStorage.m_bFailed;
		for (int i = 0; !bFailed && i < iTicks; i++)
		{
			F::MoveSim.RunTick(tStorage, false);
			vOrigin = tStorage.m_vPredictedOrigin;
		}
		F::MoveSim.Restore(tStorage);
		if (bFailed)
			return nullptr;
	}

	tPredicted = *vRecords[0];
	const Vec3 vDelta = vOrigin - tPredicted.m_vOrigin;
	for (auto& aBone : tPredicted.m_aBones)
		aBone[0][3] += vDelta.x, aBone[1][3] += vDelta.y, aBone[2][3] += vDelta.z;
	tPredicted.m_vOrigin = vOrigin;
	tPredicted.m_flSimTime += TICKS_TO_TIME(iTicks);
	tPredicted.m_bInvalid = false;
	iTick = I::GlobalVars->tickcount;
	return &tPredicted;
}

static void DrawVisuals(CTFPlayer* pLocal, CBaseEntity* pTarget, TickRecord* pRecord, const Vec3& vPoint, const Vec3& vAngle, int nHitbox)
{
	const bool bLine = Vars::Visuals::Line::TracersEnabled.Value;
	const bool bBoxes = Vars::Visuals::Hitbox::BonesEnabled.Value & Vars::Visuals::Hitbox::BonesEnabledEnum::OnShot && pRecord;
	if (!bLine && !bBoxes)
		return;

	G::LineStorage.clear();
	G::BoxStorage.clear();
	G::PathStorage.clear();

	if (bLine)
	{
		const Vec3 vEyePos = pLocal->GetShootPos();
		Vec3 vForward; Math::AngleVectors(vAngle, &vForward);
		const Vec3 vEnd = vEyePos + vForward * vEyePos.DistTo(vPoint);
		if (Vars::Colors::LineIgnoreZ.Value.a)
			G::LineStorage.emplace_back(std::pair<Vec3, Vec3>(vEyePos, vEnd), I::GlobalVars->curtime + Vars::Visuals::Line::DrawDuration.Value, Vars::Colors::LineIgnoreZ.Value);
		if (Vars::Colors::Line.Value.a)
			G::LineStorage.emplace_back(std::pair<Vec3, Vec3>(vEyePos, vEnd), I::GlobalVars->curtime + Vars::Visuals::Line::DrawDuration.Value, Vars::Colors::Line.Value, true);
	}
	if (bBoxes)
	{
		auto vBoxes = F::Visuals.GetHitboxes(pRecord->m_aBones, pTarget->As<CBaseAnimating>(), {}, nHitbox);
		G::BoxStorage.insert(G::BoxStorage.end(), vBoxes.begin(), vBoxes.end());
	}
}

void CAimbotHitscan::RunRaytrace(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CUserCmd* pCmd)
{
	const bool bSilent = IsSilent();
	const bool bMinigun = pWeapon->GetWeaponID() == TF_WEAPON_MINIGUN;
	const bool bRifle = IsSniperRifle(pWeapon);
	const bool bClassic = pWeapon->GetWeaponID() == TF_WEAPON_SNIPERRIFLE_CLASSIC;

	if (bSilent && !bMinigun && !CanFire(pLocal, pWeapon))
		return;

	if (bRifle && !pLocal->InCond(TF_COND_ZOOMED))
	{
		if (HasModifier(Vars::Aimbot::Hitscan::ModifiersEnum::AutoScope) && !bClassic)
		{
			pCmd->buttons |= IN_ATTACK2;
			return;
		}
		if (HasModifier(Vars::Aimbot::Hitscan::ModifiersEnum::ScopedOnly))
			return;
	}

	if (bMinigun && HasModifier(Vars::Aimbot::Hitscan::ModifiersEnum::AutoRev))
		pCmd->buttons |= IN_ATTACK2;

	if (bClassic && pWeapon->As<CTFSniperRifle>()->m_flChargedDamage() > 0.f)
		pCmd->buttons |= IN_ATTACK;

	if (!IsShiftTick())
		m_pLockTarget = nullptr;

	Aim_t tTarget = {};
	if (!GetTarget(pLocal, pWeapon, tTarget))
	{
		m_pLockTarget = nullptr;
		return;
	}

	PickBestHitbox(pLocal, pWeapon, tTarget);

	auto pTarget = tTarget.m_pEntity;
	G::AimTarget = { pTarget->entindex(), I::GlobalVars->tickcount, 0 };
	G::AimPoint = { tTarget.m_vPoint, I::GlobalVars->tickcount, 0 };

	const auto itPredicted = m_mPredicted.find(pTarget->entindex());
	const bool bPredicted = itPredicted != m_mPredicted.end() && tTarget.m_pRecord == &itPredicted->second.second;
	if (!bPredicted && pTarget->IsPlayer() && WaitLagFix(pTarget->As<CTFPlayer>()))
		return;

	const Vec3 vShootPos = pLocal->GetShootPos();
	Vec3 vAngle = Math::CalcAngle(vShootPos, tTarget.m_vPoint);

	const bool bSmooth = Vars::Aimbot::General::AimType.Value == Vars::Aimbot::General::AimTypeEnum::Smooth
		|| Vars::Aimbot::General::AimType.Value == Vars::Aimbot::General::AimTypeEnum::Assistive;

	if (Vars::Aimbot::General::AutoShoot.Value)
		pCmd->buttons |= IN_ATTACK;
	else if ((!bSmooth || bSilent) && !(pCmd->buttons & IN_ATTACK))
		return;

	if (bClassic)
	{
		const float flCharge = pWeapon->As<CTFSniperRifle>()->m_flChargedDamage();
		if (flCharge >= 150.f || flCharge * 0.9f >= GetHealth(pTarget) || flCharge > 0.f && G::OriginalCmd.buttons & IN_ATTACK)
			pCmd->buttons &= ~IN_ATTACK;
		else
		{
			pCmd->buttons &= ~IN_ATTACK2;
			return;
		}
	}

	const float flRequired = Vars::Aimbot::Hitscan::MinHitChance.Value / 100.f;
	if (flRequired > 0.f && !Vars::Aimbot::General::NoSpread.Value && !IsShiftTick() && pCmd->buttons & IN_ATTACK)
	{
		const matrix3x4* pBones = tTarget.m_pRecord ? tTarget.m_pRecord->m_aBones : pTarget->IsBuilding() ? GetBuildingBones(pTarget) : nullptr;
		const bool bHeadOnly = tTarget.m_nHitbox == HITBOX_HEAD && (IsSniperRifle(pWeapon) || IsAmbassador(pWeapon));
		if (pBones && GetHitChance(pLocal, pWeapon, pTarget, pBones, vAngle, flRequired, bHeadOnly) < flRequired)
		{
			pCmd->buttons &= ~IN_ATTACK;
			if (bMinigun)
				pCmd->buttons |= IN_ATTACK2;   
			return;
		}
	}

	if (bSmooth)
		vAngle = I::EngineClient->GetViewAngles().LerpAngle(vAngle, std::clamp(Vars::Aimbot::General::AssistStrength.Value / 100.f, 0.f, 1.f));

	const bool bWillFire = CanFire(pLocal, pWeapon) && pCmd->buttons & IN_ATTACK;
	if (!bMinigun || bWillFire)
	{
		Vec3 vCmdAngle = vAngle - pLocal->m_vecPunchAngle();
		if (Vec3* pHoldAngle = F::Ticks.GetShootAngle())
			vCmdAngle = *pHoldAngle;
		Math::ClampAngles(vCmdAngle);

		if (bSilent)
		{
			SDK::FixMovement(pCmd, vCmdAngle);
			G::SilentAngles = true;
		}
		pCmd->viewangles = vCmdAngle;
	}
	if (!bSilent)
		I::EngineClient->SetViewAngles(vAngle);

	if (pTarget->IsPlayer())
		F::Backtrack.SetTickCount(pTarget, tTarget.m_pRecord ? tTarget.m_pRecord->m_flSimTime : pTarget->m_flSimulationTime(), tTarget.m_pRecord);

	if (IsShiftTick())
		m_pLockTarget = pTarget;

	G::Attacking = SDK::IsAttacking(pLocal, pWeapon, pCmd, true);
	if (G::Attacking == 1)
	{
		G::AimTarget = { pTarget->entindex(), I::GlobalVars->tickcount };
		G::AimPoint = { tTarget.m_vPoint, I::GlobalVars->tickcount };
		if (pTarget->IsPlayer())
			F::Resolver.HitscanRan(pLocal, pTarget->As<CTFPlayer>(), pWeapon, tTarget.m_nHitbox);
		DrawVisuals(pLocal, pTarget, tTarget.m_pRecord, tTarget.m_vPoint, vAngle, tTarget.m_nHitbox);
	}
}

void CAimbotHitscan::RunSupport(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CUserCmd* pCmd)
{
	const bool bMedigun = pWeapon->GetWeaponID() == TF_WEAPON_MEDIGUN;
	if (bMedigun && !Vars::Aimbot::Healing::AutoHeal.Value)
		return;

	CObjectSentrygun* pSentry = nullptr;
	if (!bMedigun)
	{
		for (auto pEntity : H::Entities.GetGroup(EntityEnum::BuildingTeam))
		{
			if (pEntity->IsSentrygun() && pEntity->As<CBaseObject>()->m_hBuilder().GetEntryIndex() == I::EngineClient->GetLocalPlayer())
			{
				pSentry = pEntity->As<CObjectSentrygun>();
				break;
			}
		}
		if (!pSentry)
			return;
	}

	const Vec3 vShootPos = pLocal->GetShootPos();
	const bool bHealFriendsOnly = Vars::Aimbot::Healing::HealPriority.Value == Vars::Aimbot::Healing::HealPriorityEnum::FriendsOnly;

	struct Support_t { CBaseEntity* m_pEntity; int m_iPriority; float m_flSort; };
	std::vector<Support_t> vTargets = {};
	std::vector<CBaseEntity*> vEntities = {};
	for (auto pEntity : H::Entities.GetGroup(bMedigun ? EntityEnum::PlayerTeam : EntityEnum::PlayerEnemy))
		vEntities.push_back(pEntity);
	if (!bMedigun && Vars::Aimbot::General::Target.Value & Vars::Aimbot::General::TargetEnum::Building)
		for (auto pEntity : H::Entities.GetGroup(EntityEnum::BuildingEnemy))
			vEntities.push_back(pEntity);

	for (auto pEntity : vEntities)
	{
		if (F::AimbotGlobal.ShouldIgnore(pEntity, pLocal, pWeapon))
			continue;

		const int iIndex = pEntity->entindex();
		const bool bFriend = H::Entities.IsFriend(iIndex) || H::Entities.InParty(iIndex);
		if (bMedigun && (pEntity == pLocal || pEntity->As<CTFPlayer>()->InCond(TF_COND_STEALTHED) || bHealFriendsOnly && !bFriend))
			continue;

		int iPriority = F::AimbotGlobal.GetPriority(iIndex);
		if (bMedigun)
			iPriority = bFriend && Vars::Aimbot::Healing::HealPriority.Value == Vars::Aimbot::Healing::HealPriorityEnum::PrioritizeFriends;

		const float flFov = F::AimbotGlobal.GetPixelFOV(pEntity->GetCenter());
		const float flMaxFOV = F::AimbotGlobal.GetAimFOV();
		if (flMaxFOV < 180.f && flFov > flMaxFOV)
			continue;
		vTargets.push_back({ pEntity, iPriority, Vars::Aimbot::General::TargetSelection.Value == Vars::Aimbot::General::TargetSelectionEnum::FOV
			? flFov : vShootPos.DistTo(pEntity->m_vecOrigin()) });
	}
	std::stable_sort(vTargets.begin(), vTargets.end(), [](const Support_t& a, const Support_t& b)
	{
		return a.m_iPriority != b.m_iPriority ? a.m_iPriority > b.m_iPriority : a.m_flSort < b.m_flSort;
	});

	for (auto& tTarget : vTargets)
	{
		auto pEntity = tTarget.m_pEntity;
		Vec3 vPos = pEntity->GetCenter();

		if (bMedigun)
		{
			if (pWeapon->As<CWeaponMedigun>()->m_hHealingTarget().Get() == pEntity)
			{
				if (G::LastUserCmd->buttons & IN_ATTACK)
					pCmd->buttons |= IN_ATTACK;
				return;
			}
			if (vShootPos.DistTo(vPos) > pWeapon->GetRange() || !SDK::VisPos(pLocal, pEntity, vShootPos, vPos))
				continue;
		}
		else
		{
			Vec3 vOrigin = pEntity->m_vecOrigin();
			if (pEntity->IsPlayer())
			{
				MoveStorage tMoveStorage;
				F::MoveSim.Initialize(pEntity, tMoveStorage, true, true, true, false);
				if (!tMoveStorage.m_bFailed)
				{
					for (int i = 1 - TIME_TO_TICKS(F::Backtrack.GetReal()); i <= 0; i++)
					{
						F::MoveSim.RunTick(tMoveStorage, false);
						vOrigin = tMoveStorage.m_vPredictedOrigin;
					}
				}
				F::MoveSim.Restore(tMoveStorage);
			}

			vPos = vOrigin + pEntity->GetOffset() / 2;
			if (!SDK::VisPosWorld(nullptr, pEntity, pSentry->m_vecOrigin() + pSentry->GetOffset() / 2 * pSentry->m_flModelScale(), vPos))
				continue;
		}

		Vec3 vAngle = Math::CalcAngle(vShootPos, vPos);
		Math::ClampAngles(vAngle);
		if (Vars::Aimbot::General::AutoShoot.Value)
		{
			if (!bMedigun)
				pCmd->buttons |= IN_ATTACK | IN_ATTACK2;
			else if (!(G::LastUserCmd->buttons & IN_ATTACK))
				pCmd->buttons |= IN_ATTACK;
		}

		G::AimTarget = { pEntity->entindex(), I::GlobalVars->tickcount, 0 };
		G::AimPoint = { vPos, I::GlobalVars->tickcount, 0 };
		if (IsSilent())
		{
			SDK::FixMovement(pCmd, vAngle);
			pCmd->viewangles = vAngle;
			(bMedigun ? G::PSilentAngles : G::SilentAngles) = true;
		}
		else
		{
			pCmd->viewangles = vAngle;
			I::EngineClient->SetViewAngles(vAngle);
		}
		return;
	}
}

void CAimbotHitscan::Run(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CUserCmd* pCmd)
{
	if (F::AimbotGlobal.ShouldHoldAttack(pWeapon))
		pCmd->buttons |= IN_ATTACK;
	if (!Vars::Aimbot::General::AimType.Value)
		return;

	if (pWeapon->GetWeaponID() == TF_WEAPON_MEDIGUN || pWeapon->GetWeaponID() == TF_WEAPON_LASER_POINTER)
		return RunSupport(pLocal, pWeapon, pCmd);

	RunRaytrace(pLocal, pWeapon, pCmd);
}
