#include "FakeAngle.h"

#include "../../PacketManip/AntiAim/AntiAim.h"
#include "../../Ticks/Ticks.h"
#include "../Groups/Groups.h"

 
 
 
 
 
 
static void SetAngle(CTFPlayer* pLocal, CTFPlayerAnimState* pAnimState, const Vec2& vAngle)
{
	if (pLocal->IsTaunting() && pLocal->m_bAllowMoveDuringTaunt())
		pLocal->m_flTauntYaw() = vAngle.y;
	pAnimState->Update(pAnimState->m_flCurrentFeetYaw =   vAngle.y, vAngle.x);
}

void CFakeAngle::Run(CTFPlayer* pLocal)
{
	if (!pLocal || !pLocal->IsAlive() || pLocal->IsAGhost()
		|| !F::AntiAim.AntiAimOn() && (!Vars::Fakelag::Fakelag.Value || F::Ticks.m_iShiftedTicks == F::Ticks.m_iMaxShift))
	{
		bBonesSetup = false;
		return;
	}

	Group_t* pGroup = nullptr;
	const bool bChams = F::Groups.GetGroup(TargetsEnum::FakeAngle, pGroup) && (pGroup->m_tChams(true) || pGroup->m_tGlow());
	if (!bChams && !(Vars::Visuals::Hitbox::LocalHitboxes.Value & (Vars::Visuals::Hitbox::LocalHitboxesEnum::FakeHead | Vars::Visuals::Hitbox::LocalHitboxesEnum::FakeBody)))
	{
		bBonesSetup = false;
		return;
	}

	auto pAnimState = pLocal->m_PlayerAnimState();
	if (!pAnimState)
		return;

	float flOldFrameTime = I::GlobalVars->frametime;
	int nOldSequence = pLocal->m_nSequence();
	float flOldCycle = pLocal->m_flCycle();
	auto pOldPoseParams = pLocal->m_flPoseParameter();
	char pOldAnimState[sizeof(CTFPlayerAnimState)];
	memcpy(pOldAnimState, pAnimState, sizeof(CTFPlayerAnimState));

	I::GlobalVars->frametime = 0.f;
	SetAngle(pLocal, pAnimState, { std::clamp(F::AntiAim.vFakeAngles.x, -89.f, 89.f), F::AntiAim.vFakeAngles.y });
	pLocal->InvalidateBoneCache();
	bBonesSetup = pLocal->SetupBones(aBones, MAXSTUDIOBONES, BONE_USED_BY_ANYTHING, I::GlobalVars->curtime);
	vBonesOrigin = pLocal->GetAbsOrigin();

	I::GlobalVars->frametime = flOldFrameTime;
	pLocal->m_nSequence() = nOldSequence;
	pLocal->m_flCycle() = flOldCycle;
	pLocal->m_flPoseParameter() = pOldPoseParams;
	memcpy(pAnimState, pOldAnimState, sizeof(CTFPlayerAnimState));
}

void CFakeAngle::SetupServer(CTFPlayer* pLocal)
{
	bServerBonesSetup = false;
	if (!pLocal || !pLocal->IsAlive() || pLocal->IsAGhost()
		|| !(Vars::Visuals::Hitbox::LocalHitboxes.Value & (Vars::Visuals::Hitbox::LocalHitboxesEnum::RealHead | Vars::Visuals::Hitbox::LocalHitboxesEnum::RealBody)))
		return;

	auto pAnimState = pLocal->m_PlayerAnimState();
	if (!pAnimState)
		return;

	float flOldFrameTime = I::GlobalVars->frametime;
	int nOldSequence = pLocal->m_nSequence();
	float flOldCycle = pLocal->m_flCycle();
	auto pOldPoseParams = pLocal->m_flPoseParameter();
	char pOldAnimState[sizeof(CTFPlayerAnimState)];
	memcpy(pOldAnimState, pAnimState, sizeof(CTFPlayerAnimState));

	I::GlobalVars->frametime = 0.f;
	SetAngle(pLocal, pAnimState, { std::clamp(F::AntiAim.vRealAngles.x, -89.f, 89.f), F::AntiAim.vRealAngles.y });
	pLocal->InvalidateBoneCache();
	bServerBonesSetup = pLocal->SetupBones(aServerBones, MAXSTUDIOBONES, BONE_USED_BY_ANYTHING, I::GlobalVars->curtime);
	vServerBonesOrigin = pLocal->GetAbsOrigin();

	I::GlobalVars->frametime = flOldFrameTime;
	pLocal->m_nSequence() = nOldSequence;
	pLocal->m_flCycle() = flOldCycle;
	pLocal->m_flPoseParameter() = pOldPoseParams;
	memcpy(pAnimState, pOldAnimState, sizeof(CTFPlayerAnimState));
}
