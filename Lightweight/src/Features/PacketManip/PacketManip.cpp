#include "PacketManip.h"

#include "../Visuals/FakeAngle/FakeAngle.h"
#include "../Ticks/Ticks.h"
#include "../Players/PlayerUtils.h"

/* ---- packet manager (new) ---- */

void CPacketManager::Begin(bool* pSendPacket)
{
	m_pSendPacket = pSendPacket;
	m_bLocked = false;
	m_bForceNow = m_bForceNext;
	m_bForceNext = false;
}

void CPacketManager::End()
{
	if (m_bForceNow && m_pSendPacket)
		*m_pSendPacket = true;
	m_bForceNow = m_bLocked = false;
	m_pSendPacket = nullptr;
}

void CPacketManager::Reset()
{
	m_pSendPacket = nullptr;
	m_bForceNext = m_bForceNow = m_bLocked = false;
}

int CPacketManager::GetMaxChokeTicks() const
{
	// Rijin caps this at 3 while DT is charged. Lightweight's DT stays as is, so use its own
	// budget: what is left of sv_maxusrcmdprocessticks after the stored charge (see CTicks::CanChoke).
	return std::clamp(F::Ticks.m_iMaxUsrCmdProcessTicks - F::Ticks.m_iShiftedTicks, 1, 22);
}

bool CPacketManager::AllowChoking(bool bPredicted) const
{
	auto pLocal = H::Entities.GetLocal();
	if (!pLocal || !pLocal->IsAlive() || pLocal->IsAGhost() || pLocal->IsTaunting())
		return false;

	return I::ClientState->chokedcommands + (bPredicted ? 1 : 0) < GetMaxChokeTicks();
}

bool CPacketManager::SetChoke(bool bChoke)
{
	if (!m_pSendPacket)
		return false;
	if (m_bLocked)
		return *m_pSendPacket;

	return *m_pSendPacket = !(!m_bForceNow && bChoke && AllowChoking(bChoke));
}

void CPacketManager::ForceSend(bool bNextTick)
{
	if (m_bLocked)
		return;

	if (bNextTick)
		m_bForceNext = true;
	else
	{
		m_bForceNow = true;
		if (m_pSendPacket)
			*m_pSendPacket = true;
	}
}

/* ---- headshot threat (new) ---- */

static inline bool WorldVisible(const Vec3& vFrom, const Vec3& vTo)
{
	CGameTrace trace = {};
	CTraceFilterWorldAndPropsOnly filter = {};
	SDK::Trace(vFrom, vTo, MASK_SHOT, &filter, &trace);
	return trace.fraction > 0.99f;
}

static inline Vec3 WorldPoint(const Vec3& vFrom, float flYaw, float flLen)
{
	Vec3 vForward; Math::AngleVectors({ 0.f, flYaw, 0.f }, &vForward);
	CGameTrace trace = {};
	CTraceFilterWorldAndPropsOnly filter = {};
	SDK::Trace(vFrom, vFrom + vForward * flLen, MASK_SHOT, &filter, &trace);
	return trace.endpos;
}

void CHeadshotThreat::Update(CTFPlayer* pLocal)
{
	if (m_iTick == I::GlobalVars->tickcount)
		return;
	m_iTick = I::GlobalVars->tickcount;
	m_iCount = 0;
	m_bVisDone = false;

	if (!pLocal || !pLocal->IsAlive() || pLocal->IsAGhost())
		return;

	for (auto pEntity : H::Entities.GetGroup(EntityEnum::PlayerEnemy))
	{
		auto pPlayer = pEntity->As<CTFPlayer>();
		if (!pPlayer->IsAlive() || pPlayer->IsDormant() || pPlayer->IsAGhost() || pPlayer->IsTaunting() || pPlayer->InCond(TF_COND_PHASE) || pPlayer->IsInvulnerable())
			continue;

		auto pWeapon = pPlayer->m_hActiveWeapon()->As<CTFWeaponBase>();
		if (!pWeapon)
			continue;

		bool bHeadshotWeapon = false;
		switch (pWeapon->GetWeaponID())
		{
		case TF_WEAPON_SNIPERRIFLE:
		case TF_WEAPON_SNIPERRIFLE_CLASSIC:
		case TF_WEAPON_SNIPERRIFLE_DECAP:
			bHeadshotWeapon = true; break;
		case TF_WEAPON_REVOLVER:
			bHeadshotWeapon = pWeapon->AmbassadorCanHeadshot(TICKS_TO_TIME(pPlayer->m_nTickBase())); break;
		}
		if (!bHeadshotWeapon || m_iCount >= MAX_PLAYERS)
			continue;

		m_aThreats[m_iCount++] = { pPlayer, F::PlayerUtils.HasTag(pPlayer->entindex(), F::PlayerUtils.TagToIndex(CHEATER_TAG)), false };
	}
}

void CHeadshotThreat::UpdateVis(CTFPlayer* pLocal)
{
	m_bVisDone = true;

	// Rijin's 10 candidate head positions: eye, eye+16 and four 64u probes around the view yaw at both heights.
	// Built lazily, only if a threat is far enough to need a real check.
	Vec3 vPositions[10];
	bool bBuilt = false;

	for (int i = 0; i < m_iCount; i++)
	{
		auto& tThreat = m_aThreats[i];
		auto pPlayer = tThreat.m_pPlayer;

		if (pLocal->m_vecOrigin().DistTo(pPlayer->m_vecOrigin()) <= 400.f)
		{
			tThreat.m_bSeen = true;
			continue;
		}

		if (!bBuilt)
		{
			bBuilt = true;
			const Vec3 vShoot = pLocal->GetShootPos(), vHigh = vShoot + Vec3(0.f, 0.f, 16.f);
			const float flYaw = G::OriginalCmd.viewangles.y;
			vPositions[0] = vShoot, vPositions[1] = vHigh;
			constexpr float flOffsets[4] = { 90.f, -90.f, 180.f, 0.f };
			for (int j = 0; j < 4; j++)
			{
				vPositions[2 + j] = WorldPoint(vShoot, flYaw + flOffsets[j], 64.f);
				vPositions[6 + j] = WorldPoint(vHigh, flYaw + flOffsets[j], 64.f);
			}
		}

		const Vec3 vEye = pPlayer->GetShootPos(), vCenter = pPlayer->GetCenter();
		bool& bSeen = tThreat.m_bSeen = false;
		for (auto& vPos : vPositions)
			if (WorldVisible(vPos, vEye) || WorldVisible(vPos, vCenter)) { bSeen = true; break; }
		if (bSeen)
			continue;

		// 64u ring around their eye in 45 degree steps, traced once and tested against every position
		for (float flAng = -180.f; flAng < 180.f && !bSeen; flAng += 45.f)
		{
			const Vec3 vPoint = WorldPoint(vEye, flAng, 64.f);
			for (auto& vPos : vPositions)
				if (WorldVisible(vPos, vPoint)) { bSeen = true; break; }
		}
	}
}

int CHeadshotThreat::Get(CTFPlayer* pLocal, bool bCheatersOnly, bool bVisCheck)
{
	Update(pLocal);
	if (!m_iCount)
		return 0;
	if (bVisCheck && !m_bVisDone)
		UpdateVis(pLocal);

	int iCount = 0;
	for (int i = 0; i < m_iCount; i++)
	{
		auto& tThreat = m_aThreats[i];
		if ((!bCheatersOnly || tThreat.m_bCheater) && (!bVisCheck || tThreat.m_bSeen))
			iCount++;
	}
	return iCount;
}

/* ---- run (stock, unchanged) ---- */

static inline bool AntiAimCheck(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CUserCmd* pCmd)
{
	return F::AntiAim.YawOn() && F::AntiAim.ShouldRun(pLocal, pWeapon, pCmd) && !F::Ticks.m_bRecharge
		&& I::ClientState->chokedcommands < F::AntiAim.AntiAimTicks();
}

void CPacketManip::Run(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CUserCmd* pCmd, bool* pSendPacket)
{
	F::FakeAngle.bDrawChams = Vars::Fakelag::Fakelag.Value || F::AntiAim.AntiAimOn();

	*pSendPacket = true;
	F::FakeLag.Run(pLocal, pWeapon, pCmd, pSendPacket);
	if (AntiAimCheck(pLocal, pWeapon, pCmd))
		*pSendPacket = false;
}
