#include "AntiAim.h"

#include "../PacketManip.h"
#include "../../Ticks/Ticks.h"
#include "../../Players/PlayerUtils.h"
#include "../../Misc/Misc.h"
#include "../../Aimbot/AutoRocketJump/AutoRocketJump.h"
#include "../../AntiCheatCompatibility/AntiCheatCompatibility.h"

bool CAntiAim::AntiAimOn()
{
	return Vars::AntiAim::Enabled.Value
		&& (Vars::AntiAim::PitchReal.Value
		|| Vars::AntiAim::PitchFake.Value
		|| Vars::AntiAim::YawReal.Value
		|| Vars::AntiAim::YawFake.Value
		|| Vars::AntiAim::RealYawBase.Value
		|| Vars::AntiAim::FakeYawBase.Value
		|| Vars::AntiAim::RealYawOffset.Value
		|| Vars::AntiAim::FakeYawOffset.Value);
}

bool CAntiAim::YawOn()
{
	return Vars::AntiAim::Enabled.Value
		&& (Vars::AntiAim::YawReal.Value
		|| Vars::AntiAim::YawFake.Value
		|| Vars::AntiAim::RealYawBase.Value
		|| Vars::AntiAim::FakeYawBase.Value
		|| Vars::AntiAim::RealYawOffset.Value
		|| Vars::AntiAim::FakeYawOffset.Value);
}

 
bool CAntiAim::ThreatActive(CTFPlayer* pLocal)
{
	const int iMode = Vars::AntiAim::Threat.Value;
	if (!iMode)
		return true;

	const bool bCheaters = iMode == Vars::AntiAim::ThreatEnum::Cheaters || iMode == Vars::AntiAim::ThreatEnum::CheatersVisible;
	const bool bVisible = iMode == Vars::AntiAim::ThreatEnum::AnyVisible || iMode == Vars::AntiAim::ThreatEnum::CheatersVisible;
	if (F::HeadshotThreat.Get(pLocal, bCheaters, bVisible))
		m_iThreatUntil = I::GlobalVars->tickcount + TIME_TO_TICKS(1.f);
	return I::GlobalVars->tickcount < m_iThreatUntil;
}

bool CAntiAim::ShouldRun(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CUserCmd* pCmd)
{
	if (!pLocal->IsAlive() || pLocal->IsAGhost() || pLocal->IsTaunting() || pLocal->m_MoveType() != MOVETYPE_WALK || pLocal->InCond(TF_COND_HALLOWEEN_KART)
		|| G::Attacking == 1 || F::AutoRocketJump.IsRunning() || F::Ticks.m_bDoubletap  
		|| pWeapon && pWeapon->m_iItemDefinitionIndex() == Soldier_m_TheBeggarsBazooka && pCmd->buttons & IN_ATTACK && !(G::LastUserCmd->buttons & IN_ATTACK))
		return false;

	if (pLocal->InCond(TF_COND_SHIELD_CHARGE) || pCmd->buttons & IN_ATTACK2 && pLocal->m_bShieldEquipped() && pLocal->m_flChargeMeter() == 100.f)
		return false;

	return ThreatActive(pLocal);
}

 
 
void CAntiAim::FakeShotAngles(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CUserCmd* pCmd)
{
	if (!Vars::AntiAim::HidePitchOnShot.Value || G::Attacking != 1 || G::PrimaryWeaponType != EWeaponType::HITSCAN || pLocal->m_MoveType() != MOVETYPE_WALK)
		return;

	if (!Vars::AntiAim::PitchFake.Value && Vars::AntiAim::PitchReal.Value != Vars::AntiAim::PitchRealEnum::Auto)  
		return;

	switch (pWeapon ? pWeapon->GetWeaponID() : 0)
	{
	case TF_WEAPON_MEDIGUN:
	case TF_WEAPON_LASER_POINTER:
		return;
	}

	G::SilentAngles = true;
	const float flSign = Vars::AntiAim::PitchReal.Value == Vars::AntiAim::PitchRealEnum::Auto
		? (GetBestPitch(pLocal, pWeapon) > 0.f ? 1.f : -1.f)
		: (vFakeAngles.x < 0 ? -1.f : 1.f);
	pCmd->viewangles.x += 1080.f * flSign;
}

 

 
 
bool CAntiAim::GetTarget(CTFPlayer* pLocal, int iType, float& flYaw, Vec3* pPos)
{
	flYaw = G::OriginalCmd.viewangles.y;

	CTFPlayer* pBest = nullptr;
	float flBestDist = FLT_MAX;
	for (auto pEntity : H::Entities.GetGroup(EntityEnum::PlayerEnemy))
	{
		auto pPlayer = pEntity->As<CTFPlayer>();
		if (!pPlayer->IsAlive() || pPlayer->IsDormant() || pPlayer->IsAGhost() || pPlayer->IsTaunting()
			|| pPlayer->InCond(TF_COND_PHASE) || pPlayer->InCond(TF_COND_STEALTHED) || F::PlayerUtils.IsIgnored(pPlayer->entindex()))
			continue;

		auto pWeapon = pPlayer->m_hActiveWeapon()->As<CTFWeaponBase>();
		if (!pWeapon || SDK::GetWeaponType(pWeapon) != EWeaponType::HITSCAN)  
			continue;
		if (iType == 2 && !pPlayer->InCond(TF_COND_ZOOMED))
			continue;

		const float flDist = pLocal->m_vecOrigin().DistTo(pPlayer->m_vecOrigin());
		if (flDist < flBestDist)
			flBestDist = flDist, pBest = pPlayer;
	}
	if (!pBest)
		return false;

	if (pPos)
		*pPos = pBest->GetShootPos();
	if (iType)
	{
		auto pNetChan = I::EngineClient->GetNetChannelInfo();
		const float flPing = (pNetChan ? pNetChan->GetLatency(FLOW_OUTGOING) + pNetChan->GetLatency(FLOW_INCOMING) : 0.f) + TICK_INTERVAL;

		const Vec3 vEye = pBest->GetShootPos();
		CGameTrace trace = {};
		CTraceFilterWorldAndPropsOnly filter = {};
		SDK::Trace(vEye, vEye + pBest->m_vecVelocity() * flPing, MASK_SHOT, &filter, &trace);
		flYaw = Math::CalcAngle(pLocal->GetShootPos(), trace.endpos).y;
	}
	return true;
}

struct FreestandSample_t
{
	Vec3 m_vPosition;
	float m_flWeight;
};

static float GetFreestandHitboxWeight(int iHitbox)
{
	switch (iHitbox)
	{
	case HITBOX_HEAD: return 5.f;
	case HITBOX_PELVIS: return 2.5f;
	case HITBOX_SPINE0:
	case HITBOX_SPINE1:
	case HITBOX_SPINE2:
	case HITBOX_SPINE3: return 2.f;
	case HITBOX_LEFT_UPPERARM:
	case HITBOX_LEFT_FOREARM:
	case HITBOX_RIGHT_UPPERARM:
	case HITBOX_RIGHT_FOREARM: return 0.85f;
	case HITBOX_LEFT_HAND:
	case HITBOX_RIGHT_HAND:
	case HITBOX_LEFT_FOOT:
	case HITBOX_RIGHT_FOOT: return 0.6f;
	case HITBOX_LEFT_THIGH:
	case HITBOX_RIGHT_THIGH: return 1.f;
	case HITBOX_LEFT_CALF:
	case HITBOX_RIGHT_CALF: return 0.8f;
	default: return 0.5f;
	}
}

static bool GetHitboxSamplesForYaw(CTFPlayer* pLocal, float flYaw, float flPitch, std::array<FreestandSample_t, 40>& aSamples, int& nSamples)
{
	nSamples = 0;
	auto pAnimState = pLocal->m_PlayerAnimState();
	if (!pAnimState)
		return false;

	const float flOldFrameTime = I::GlobalVars->frametime;
	const int nOldSequence = pLocal->m_nSequence();
	const float flOldCycle = pLocal->m_flCycle();
	const auto aOldPoseParams = pLocal->m_flPoseParameter();
	char aOldAnimState[sizeof(CTFPlayerAnimState)];
	memcpy(aOldAnimState, pAnimState, sizeof(CTFPlayerAnimState));

	I::GlobalVars->frametime = 0.f;
	pAnimState->Update(pAnimState->m_flCurrentFeetYaw = Math::NormalizeAngle(flYaw), std::clamp(flPitch, -89.f, 89.f));
	pLocal->InvalidateBoneCache();

	static matrix3x4 aBones[MAXSTUDIOBONES];
	const bool bBonesSetup = pLocal->SetupBones(aBones, MAXSTUDIOBONES, BONE_USED_BY_ANYTHING, I::GlobalVars->curtime);
	if (bBonesSetup)
	{
		auto pHitboxSet = pLocal->GetHitboxSet();
		if (pHitboxSet)
		{
			const int nHitboxes = std::min(pHitboxSet->numhitboxes, static_cast<int>(HITBOX_MAX));
			for (int i = 0; i < nHitboxes; i++)
			{
				auto pHitbox = pHitboxSet->pHitbox(i);
				if (!pHitbox || pHitbox->bone < 0 || pHitbox->bone >= MAXSTUDIOBONES)
					continue;

				const Vec3 vMins = pHitbox->bbmin;
				const Vec3 vMaxs = pHitbox->bbmax;
				const Vec3 vCenter = (vMins + vMaxs) * 0.5f;
				const float flWeight = GetFreestandHitboxWeight(i);
				const matrix3x4& matBone = aBones[pHitbox->bone];

				auto AddSample = [&](const Vec3& vLocal, float flSampleWeight)
					{
						if (nSamples < static_cast<int>(aSamples.size()))
							aSamples[nSamples++] = { Math::VectorTransform(vLocal, matBone), flSampleWeight };
					};

				if (i == HITBOX_HEAD)
				{
					const float flSampleWeight = flWeight / 7.f;
					AddSample(vCenter, flSampleWeight);
					AddSample({ vMins.x, vCenter.y, vCenter.z }, flSampleWeight);
					AddSample({ vMaxs.x, vCenter.y, vCenter.z }, flSampleWeight);
					AddSample({ vCenter.x, vMins.y, vCenter.z }, flSampleWeight);
					AddSample({ vCenter.x, vMaxs.y, vCenter.z }, flSampleWeight);
					AddSample({ vCenter.x, vCenter.y, vMins.z }, flSampleWeight);
					AddSample({ vCenter.x, vCenter.y, vMaxs.z }, flSampleWeight);
				}
				else if (i == HITBOX_PELVIS || (i >= HITBOX_SPINE0 && i <= HITBOX_SPINE3))
				{
					const float flSampleWeight = flWeight / 3.f;
					AddSample(vCenter, flSampleWeight);
					AddSample({ vCenter.x, vCenter.y, vMins.z }, flSampleWeight);
					AddSample({ vCenter.x, vCenter.y, vMaxs.z }, flSampleWeight);
				}
				else
					AddSample(vCenter, flWeight);
			}
		}
	}

	I::GlobalVars->frametime = flOldFrameTime;
	pLocal->m_nSequence() = nOldSequence;
	pLocal->m_flCycle() = flOldCycle;
	pLocal->m_flPoseParameter() = aOldPoseParams;
	memcpy(pAnimState, aOldAnimState, sizeof(CTFPlayerAnimState));
	pLocal->InvalidateBoneCache();

	return bBonesSetup && nSamples > 0;
}

bool CAntiAim::GetFreestandYaw(CTFPlayer* pLocal, float flPitch, float& flOut)
{
	Vec3 vTarget;
	float flFaceYaw;
	if (!GetTarget(pLocal, 1, flFaceYaw, &vTarget))
		return false;
	constexpr std::array<float, 6> aCandidateOffsets = { -90.f, 90.f, -45.f, 45.f, -135.f, 135.f };

	CTraceFilterWorldAndPropsOnly filter = {};
	filter.pSkip = pLocal;

	float flBestScore = FLT_MAX;
	float flWorstScore = -FLT_MAX;
	float flBestYaw = 0.f;
	bool bHasBest = false;
	std::array<std::pair<Vec3, Vec3>, 40> aBestTraces = {};
	int nBestTraces = 0;

	for (float flOffset : aCandidateOffsets)
	{
		const float flCandidateYaw = Math::NormalizeAngle(flFaceYaw + flOffset);
		std::array<FreestandSample_t, 40> aSamples = {};
		int nSamples = 0;
		if (!GetHitboxSamplesForYaw(pLocal, flCandidateYaw, flPitch, aSamples, nSamples))
			continue;

		float flVisibleWeight = 0.f;
		float flTotalWeight = 0.f;
		std::array<std::pair<Vec3, Vec3>, 40> aCandidateTraces = {};
		int nCandidateTraces = 0;

		for (int i = 0; i < nSamples; i++)
		{
			const auto& sample = aSamples[i];
			CGameTrace trace = {};
			SDK::Trace(vTarget, sample.m_vPosition, MASK_SHOT, &filter, &trace);

			flTotalWeight += sample.m_flWeight;
			if (!trace.startsolid && trace.fraction > 0.99f)
				flVisibleWeight += sample.m_flWeight;

			if (Vars::AntiAim::AntiAimLines.Value && nCandidateTraces < static_cast<int>(aCandidateTraces.size()))
				aCandidateTraces[nCandidateTraces++] = { vTarget, trace.endpos };
		}

		if (flTotalWeight <= 0.f)
			continue;

		const float flScore = flVisibleWeight / flTotalWeight;
		flWorstScore = std::max(flWorstScore, flScore);
		if (!bHasBest || flScore < flBestScore)
		{
			bHasBest = true;
			flBestScore = flScore;
			flBestYaw = flCandidateYaw;
			nBestTraces = nCandidateTraces;
			if (nBestTraces)
				std::copy_n(aCandidateTraces.begin(), nBestTraces, aBestTraces.begin());
		}
	}

	if (!bHasBest || flWorstScore - flBestScore < 0.025f)
		return false;

	flOut = flBestYaw;
	if (Vars::AntiAim::AntiAimLines.Value)
		vEdgeTrace.insert(vEdgeTrace.end(), aBestTraces.begin(), aBestTraces.begin() + nBestTraces);
	return true;
}

 

float CAntiAim::GetYaw(CTFPlayer* pLocal, CUserCmd* pCmd, bool bFake, float flPitch)
{
	const int iMode = bFake ? Vars::AntiAim::YawFake.Value : Vars::AntiAim::YawReal.Value;
	const int iBase = bFake ? Vars::AntiAim::FakeYawBase.Value : Vars::AntiAim::RealYawBase.Value;
	const float flOffset = bFake ? Vars::AntiAim::FakeYawOffset.Value : Vars::AntiAim::RealYawOffset.Value;
	const float flValue = bFake ? Vars::AntiAim::FakeYawValue.Value : Vars::AntiAim::RealYawValue.Value;

	float flBase = G::OriginalCmd.viewangles.y;
	GetTarget(pLocal, iBase, flBase);  

	float flYaw;
	switch (iMode)
	{
	case Vars::AntiAim::YawEnum::Freestand:
	{
		flYaw = flBase + flOffset;
		float flFreestand;
		if (GetFreestandYaw(pLocal, flPitch, flFreestand))
			flYaw = flFreestand;
		break;
	}
	case Vars::AntiAim::YawEnum::Spin: flYaw = fmod(I::GlobalVars->tickcount * Vars::AntiAim::SpinSpeed.Value + 180.f, 360.f) - 180.f; break;
	case Vars::AntiAim::YawEnum::Dynamic: flYaw = flBase + (m_bDynamic ? flValue : flOffset); break;
	default: flYaw = flBase + flOffset; break;
	}

	return Math::NormalizeAngle(flYaw);
}

 

 
 
 
 
 
 
 
float CAntiAim::GetBestPitch(CTFPlayer* pLocal, CTFWeaponBase* pWeapon)
{
	if (!pWeapon)
		return 91.f;

	const int iSlot = pWeapon->GetSlot();
	switch (pLocal->m_iClass())
	{
	case TF_CLASS_HEAVY:
	case TF_CLASS_SOLDIER: return iSlot == 0 ? -91.f : 91.f;
	case TF_CLASS_SCOUT:
	case TF_CLASS_PYRO:
	case TF_CLASS_DEMOMAN:
	case TF_CLASS_SPY:
	case TF_CLASS_ENGINEER: return 91.f;
	case TF_CLASS_MEDIC: return iSlot == 0 || iSlot >= 2 ? 91.f : (pLocal->m_vecVelocity().Length2D() <= 25.f ? -91.f : 91.f);
	case TF_CLASS_SNIPER: return -91.f;
	}
	return -91.f;
}

float CAntiAim::GetPitch(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, float flCurPitch)
{
	if (Vars::AntiAim::PitchReal.Value == Vars::AntiAim::PitchRealEnum::Auto)
		return GetBestPitch(pLocal, pWeapon);

	float flRealPitch = 0.f, flFakePitch = 0.f;
	static bool bJitter = false;
	static bool bHasJitterTick = false;
	static int iLastJitterTick = 0;
	const int iTick = I::GlobalVars->tickcount;
	if (!I::ClientState->chokedcommands && (!bHasJitterTick || iLastJitterTick != iTick))
	{
		bJitter = !bJitter;
		iLastJitterTick = iTick;
		bHasJitterTick = true;
	}
	const float flJitter = bJitter ? 1.f : -1.f;

	switch (Vars::AntiAim::PitchReal.Value)
	{
	case Vars::AntiAim::PitchRealEnum::Up: flRealPitch = -89.f; break;
	case Vars::AntiAim::PitchRealEnum::Down: flRealPitch = 89.f; break;
	case Vars::AntiAim::PitchRealEnum::Zero: flRealPitch = 0.f; break;
	case Vars::AntiAim::PitchRealEnum::Jitter: flRealPitch = -89.f * flJitter; break;
	case Vars::AntiAim::PitchRealEnum::ReverseJitter: flRealPitch = 89.f * flJitter; break;
	}

	switch (Vars::AntiAim::PitchFake.Value)
	{
	case Vars::AntiAim::PitchFakeEnum::Up: flFakePitch = -89.f; break;
	case Vars::AntiAim::PitchFakeEnum::Down: flFakePitch = 89.f; break;
	case Vars::AntiAim::PitchFakeEnum::Jitter: flFakePitch = -89.f * flJitter; break;
	case Vars::AntiAim::PitchFakeEnum::ReverseJitter: flFakePitch = 89.f * flJitter; break;
	}

	if (Vars::AntiAim::PitchReal.Value && Vars::AntiAim::PitchFake.Value)
		return flRealPitch + (flFakePitch > 0.f ? 360 : -360);
	else if (Vars::AntiAim::PitchReal.Value)
		return flRealPitch;
	else if (Vars::AntiAim::PitchFake.Value)
		return flFakePitch;
	return flCurPitch;
}

 

void CAntiAim::MinWalk(CTFPlayer* pLocal, CUserCmd* pCmd)
{
	if (!Vars::AntiAim::MinWalk.Value || !YawOn() || !pLocal->m_hGroundEntity() || pLocal->InCond(TF_COND_HALLOWEEN_KART))
		return;

	if (!pCmd->forwardmove && !pCmd->sidemove && pLocal->m_vecVelocity().Length2D() < 2.f)
	{
		static bool bVar = true;
		float flMove = (pLocal->IsDucking() ? 3 : 1) * ((bVar = !bVar) ? 1 : -1);
		Vec3 vDir = { flMove, flMove, 0 };

		Vec3 vMove = Math::RotatePoint(vDir, {}, { 0, -pCmd->viewangles.y, 0 });
		pCmd->forwardmove = vMove.x * (fmodf(fabsf(pCmd->viewangles.x), 180.f) > 90.f ? -1 : 1);
		pCmd->sidemove = -vMove.y;

		pLocal->m_vecVelocity() = { 1, 1 };  
	}
}

void CAntiAim::Run(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CUserCmd* pCmd, bool bSendPacket)
{
	G::AntiAim = AntiAimOn() && ShouldRun(pLocal, pWeapon, pCmd);

	int iAntiBackstab = F::Misc.AntiBackstab(pLocal, pCmd, bSendPacket);
	if (!iAntiBackstab)
		FakeShotAngles(pLocal, pWeapon, pCmd);

	if (!G::AntiAim)
	{
		vRealAngles = { pCmd->viewangles.x, pCmd->viewangles.y };
		vFakeAngles = { pCmd->viewangles.x, pCmd->viewangles.y };
		return;
	}

	vEdgeTrace.clear();

	 
	if (I::GlobalVars->tickcount >= m_iNextDynamic)
	{
		m_bDynamic = !m_bDynamic;
		m_iNextDynamic = I::GlobalVars->tickcount + std::max(TIME_TO_TICKS(Vars::AntiAim::DynamicRate.Value / 1000.f), 1);
	}

	 
	 
	 
	for (bool bFake : { false, true })
	{
		Vec2& vAngles = bFake ? vFakeAngles : vRealAngles;
		vAngles.x = iAntiBackstab != 2 ? GetPitch(pLocal, pWeapon, pCmd->viewangles.x) : pCmd->viewangles.x;
		if (iAntiBackstab)
			vAngles.y = pCmd->viewangles.y;
		else
			vAngles.y = GetYaw(pLocal, pCmd, bFake, vAngles.x);
	}

	Vec2 vAngles = bSendPacket ? vFakeAngles : vRealAngles;
	if (F::AntiCheatCompatibility.Active())
		Math::ClampAngles(vAngles);
	SDK::FixMovement(pCmd, vAngles);
	pCmd->viewangles.x = vAngles.x;
	pCmd->viewangles.y = vAngles.y;

	MinWalk(pLocal, pCmd);
}

void CAntiAim::Draw(CTFPlayer* pLocal)
{
	if (!pLocal->IsAlive() || pLocal->IsAGhost() || !I::Input->CAM_IsThirdPerson() || !AntiAimOn())
		return;

	if (Vars::AntiAim::AntiAimLines.Value)
	{
		const Vec3 vEye = pLocal->GetShootPos();

		Vec3 vRealForward, vFakeForward;
		Math::AngleVectors({ std::clamp(vRealAngles.x, -89.f, 89.f), vRealAngles.y, 0.f }, &vRealForward);
		Math::AngleVectors({ std::clamp(vFakeAngles.x, -89.f, 89.f), vFakeAngles.y, 0.f }, &vFakeForward);

		Vec3 vScreen1, vScreen2;
		if (SDK::W2S(vEye, vScreen1))
		{
			if (SDK::W2S(vEye + vRealForward * 50.f, vScreen2))
				H::Draw.Line(vScreen1.x, vScreen1.y, vScreen2.x, vScreen2.y, { 0, 255, 0, 255 });
			if (SDK::W2S(vEye + vFakeForward * 50.f, vScreen2))
				H::Draw.Line(vScreen1.x, vScreen1.y, vScreen2.x, vScreen2.y, { 255, 0, 0, 255 });
		}

		for (auto& vPair : vEdgeTrace)
		{
			if (SDK::W2S(vPair.first, vScreen1) && SDK::W2S(vPair.second, vScreen2))
				H::Draw.Line(vScreen1.x, vScreen1.y, vScreen2.x, vScreen2.y, { 255, 255, 255, 255 });
		}
	}
}
