#include "FakeLag.h"

#include "../PacketManip.h"
#include "../../Ticks/Ticks.h"
#include "../../Aimbot/AutoRocketJump/AutoRocketJump.h"

constexpr int MOVE_BUTTONS = IN_JUMP | IN_FORWARD | IN_BACK | IN_MOVERIGHT | IN_MOVELEFT;

static inline bool WorldVisible(const Vec3& vFrom, const Vec3& vTo)
{
	CGameTrace trace = {};
	CTraceFilterWorldAndPropsOnly filter = {};
	SDK::Trace(vFrom, vTo, MASK_SHOT, &filter, &trace);
	return trace.fraction > 0.99f;
}

static inline bool ValidEnemy(CBaseEntity* pEntity)
{
	auto pPlayer = pEntity->As<CTFPlayer>();
	return pPlayer->IsAlive() && !pPlayer->IsDormant() && !pPlayer->IsAGhost();
}

/* ---- base conditions ---- */

// Rijin: can_fakelag. Lightweight's DT stays as is, so "no fakelag while charged / shifting" is CTicks' own rule.
bool CFakeLag::CanFakelag(CTFPlayer* pLocal)
{
	if (!pLocal->IsAlive() || pLocal->IsAGhost() || pLocal->IsTaunting() || pLocal->InCond(TF_COND_HALLOWEEN_KART))
		return false;

	return F::Ticks.CanChoke(false, F::Ticks.m_iMaxShift)
		&& F::Ticks.m_iShiftedGoal == F::Ticks.m_iShiftedTicks && !F::Ticks.m_bRecharge;
}

bool CFakeLag::IsAllowed(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CUserCmd* pCmd)
{
	if (!pLocal->IsAlive() || pLocal->IsAGhost())
		return false;

	if (m_bPreservingBlast)
	{
		G::PSilentAngles = true; // prevent unchoking while grounded
		return true;
	}

	if (!(Vars::Fakelag::Fakelag.Value || m_bUnducking)
		|| !F::Ticks.CanChoke(false, F::Ticks.m_iMaxShift)
		|| F::Ticks.m_iShiftedGoal != F::Ticks.m_iShiftedTicks || F::Ticks.m_bRecharge)
		return false;

	if (G::Attacking == 1 && Vars::Fakelag::UnchokeOnAttack.Value || F::AutoRocketJump.IsRunning()
		|| Vars::Fakelag::Options.Value & Vars::Fakelag::OptionsEnum::NotAirborne && !pLocal->m_hGroundEntity()
		|| pWeapon && pWeapon->m_iItemDefinitionIndex() == Soldier_m_TheBeggarsBazooka && pCmd->buttons & IN_ATTACK && !(G::LastUserCmd->buttons & IN_ATTACK)) // try to prevent issues
		return false;

	if (m_bUnducking)
		return true;

	if (pLocal->IsTaunting() || pLocal->InCond(TF_COND_HALLOWEEN_KART))
		return false;

	// Rijin's "movement" method: only while a movement key is held (original or current cmd)
	if (Vars::Fakelag::Options.Value & Vars::Fakelag::OptionsEnum::OnlyMoving && !((G::OriginalCmd.buttons | pCmd->buttons) & MOVE_BUTTONS))
		return false;

	if (Vars::Fakelag::Threat.Value)
	{
		const int iMode = Vars::Fakelag::Threat.Value;
		const bool bCheaters = iMode == Vars::Fakelag::ThreatEnum::Cheaters || iMode == Vars::Fakelag::ThreatEnum::CheatersVisible;
		const bool bVisible = iMode == Vars::Fakelag::ThreatEnum::AnyVisible || iMode == Vars::Fakelag::ThreatEnum::CheatersVisible;
		if (!F::HeadshotThreat.Get(pLocal, bCheaters, bVisible))
			return false;
	}

	return I::ClientState->chokedcommands < m_iGoal;
}

// Rijin: ticks_to_break_lc. Moving: enough ticks to travel past the lag compensation teleport distance (64u), plus a
// random amount on top. Standing: the max. Never above the user's max ticks.
int CFakeLag::TicksToBreakLC(CTFPlayer* pLocal)
{
	const int iMax = std::min(Vars::Fakelag::PlainTicks.Value, F::PacketManager.GetMaxChokeTicks());

	const float flSpeed = pLocal->m_vecVelocity().Length2D();
	const bool bMoving = flSpeed > 0.1f;
	int iTicks = bMoving
		? std::clamp(static_cast<int>(64.f / TICK_INTERVAL / flSpeed + 0.5f), 0, TIME_TO_TICKS(1.f))
		: iMax;
	if (bMoving)
		iTicks += SDK::StdRandomInt(1, std::max(F::PacketManager.GetMaxChokeTicks() - iTicks, 2));

	return std::min(iTicks, iMax);
}

/* ---- special features: each owns the packet while it is active ---- */

void CFakeLag::ResetSpecials()
{
	m_bAntiBTChoke = m_bPeekChoke = m_bPeekStarted = m_bDesyncActive = false;
	memset(m_bSeen, 0, sizeof(m_bSeen));
}

void CFakeLag::RecordOrigin(CTFPlayer* pLocal)
{
	// a command with 0 choked commands means the previous packet was sent: our current origin is what the server has
	if (I::ClientState->chokedcommands || !pLocal->IsAlive())
		return;

	m_iSentHead = (m_iSentHead + 1) % 16;
	m_aSent[m_iSentHead] = { pLocal->m_vecOrigin(), I::GlobalVars->tickcount };
	m_iSentCount = std::min(m_iSentCount + 1, 16);
}

// Rijin: anti_backtrack. If an enemy can only see us through a backtracked position, choke until we have moved past
// the lag compensation teleport distance so those records stop being usable.
void CFakeLag::AntiBacktrack(CTFPlayer* pLocal)
{
	if (!(Vars::Fakelag::Options.Value & Vars::Fakelag::OptionsEnum::AntiBacktrack) || m_iSentCount < 2)
		return;

	const auto& tNewest = m_aSent[m_iSentHead];

	if (m_bAntiBTChoke)
	{
		memset(m_bSeen, 0, sizeof(m_bSeen));
		const bool bChoking = I::ClientState->chokedcommands + 1 < F::PacketManager.GetMaxChokeTicks();
		F::PacketManager.SetChoke(bChoking);
		m_bSpecial = true;

		// the server only sees our origin when we send: once the next packet would land more than the lag compensation
		// teleport distance (64u) from the last one, the old records are unusable and there is no point choking further
		const float flMoved = (pLocal->m_vecOrigin() - tNewest.m_vOrigin).Length2DSqr();
		if (flMoved > 4096.f * 1.21f || !bChoking)
		{
			F::PacketManager.SetChoke(false);
			F::PacketManager.ForceSend(false);
			m_bAntiBTChoke = false;
			m_iAntiBTCooldown = I::GlobalVars->tickcount + TIME_TO_TICKS(0.5f); // always leave a window to actually send
		}
		return;
	}

	// choking is only worth it if we can cover the teleport distance within the choke limit; standing or crawling
	// would just freeze us for 21 ticks without breaking anything
	if (I::GlobalVars->tickcount < m_iAntiBTCooldown
		|| pLocal->m_vecVelocity().Length2D() * TICK_INTERVAL * (F::PacketManager.GetMaxChokeTicks() - 1) < 64.f)
		return;

	// oldest origin still inside the ~200ms backtrack window
	const int iOldestTick = I::GlobalVars->tickcount - TIME_TO_TICKS(0.2f);
	Vec3 vFurthest = tNewest.m_vOrigin;
	for (int i = 0; i < m_iSentCount; i++)
	{
		const auto& tRecord = m_aSent[(m_iSentHead + 16 - i) % 16];
		if (tRecord.m_iTick < iOldestTick)
			break;
		vFurthest = tRecord.m_vOrigin;
	}

	const Vec3 vShoot = pLocal->GetShootPos();
	for (auto pEntity : H::Entities.GetGroup(EntityEnum::PlayerEnemy))
	{
		const int iIndex = pEntity->entindex();
		if (iIndex > MAX_PLAYERS)
			continue;

		auto pEnemy = pEntity->As<CTFPlayer>();
		auto pWeapon = pEnemy->m_hActiveWeapon()->As<CTFWeaponBase>();
		const EWeaponType eType = ValidEnemy(pEnemy) && pWeapon ? SDK::GetWeaponType(pWeapon) : EWeaponType::UNKNOWN;
		if (eType != EWeaponType::HITSCAN && eType != EWeaponType::MELEE) // projectiles, flamethrower, medigun... aren't lag compensated
		{
			m_bSeen[iIndex] = false;
			continue;
		}

		const Vec3 vEnemyShoot = pEnemy->GetShootPos();
		if (eType == EWeaponType::MELEE)
		{
			// cheaper than walking their records: heading our way and inside swing range*4 of where we were or are
			const float flRange = pWeapon->GetSwingRange() * 4.f;
			const Vec3 vEnemyOrigin = pEnemy->m_vecOrigin();
			const Vec3 vVelocity = pEnemy->m_vecVelocity();
			const bool bApproaching = vVelocity.Dot(tNewest.m_vOrigin - vEnemyOrigin) > 0.f || vVelocity.Dot(vFurthest - vEnemyOrigin) > 0.f;
			if (bApproaching && (vEnemyOrigin.DistTo(vFurthest) <= flRange || vEnemyOrigin.DistTo(tNewest.m_vOrigin) <= flRange)
				&& WorldVisible(vShoot, pEnemy->GetCenter()))
				m_bSeen[iIndex] = true;
		}
		else
		{
			const bool bPast = WorldVisible(vFurthest + Vec3(0.f, 0.f, 45.f), vEnemyShoot);
			const bool bNow = WorldVisible(vShoot, vEnemyShoot);
			if (bPast || bNow)
			{
				m_bSeen[iIndex] = true;
				if (bNow)
					continue; // they see us for real, nothing to break
			}
		}

		if (m_bSeen[iIndex]) // saw us, no longer does
		{
			m_bAntiBTChoke = true;
			break;
		}
	}
}

// Rijin: peek_fakelag. Predict where we will be after latency+4 ticks; if that spot sees an enemy we can't see
// right now, choke until we have seen them (or ran out of ticks), then send.
void CFakeLag::PeekFakelag(CTFPlayer* pLocal)
{
	if (!(Vars::Fakelag::Options.Value & Vars::Fakelag::OptionsEnum::Peek) || m_bAntiBTChoke)
		return;

	if (m_bPeekChoke)
	{
		m_bSpecial = true;
		if (m_bPeekStarted)
		{
			if (I::ClientState->chokedcommands > 0)
				F::PacketManager.ForceSend(false);
			m_bPeekStarted = false;
			return;
		}

		const Vec3 vShoot = pLocal->GetShootPos();
		bool bSeen = false;
		for (auto pEntity : H::Entities.GetGroup(EntityEnum::PlayerEnemy))
			if (ValidEnemy(pEntity) && WorldVisible(vShoot, pEntity->As<CTFPlayer>()->GetShootPos())) { bSeen = true; break; }

		const bool bChoking = I::ClientState->chokedcommands + 1 < F::PacketManager.GetMaxChokeTicks();
		F::PacketManager.SetChoke(bChoking);
		if ((I::ClientState->chokedcommands > 0 || !bSeen) && !bChoking)
		{
			m_bPeekChoke = false;
			m_iPeekCooldown = I::GlobalVars->tickcount + TIME_TO_TICKS(0.5f); // no back to back chokes while sliding along a wall
		}
		return;
	}

	if (I::GlobalVars->tickcount < m_iPeekCooldown)
		return;

	auto pNetChan = I::EngineClient->GetNetChannelInfo();
	const float flDelay = (pNetChan ? pNetChan->GetLatency(FLOW_OUTGOING) + pNetChan->GetLatency(FLOW_INCOMING) : 0.f) + TICKS_TO_TIME(4);

	// linear extrapolation, plus gravity while airborne - cheap and good enough for a few ticks
	Vec3 vPredicted = pLocal->m_vecOrigin() + pLocal->m_vecVelocity() * flDelay;
	if (!pLocal->m_hGroundEntity())
		vPredicted.z -= 0.5f * 800.f * flDelay * flDelay;
	const Vec3 vPredShoot = vPredicted + pLocal->m_vecViewOffset(), vShoot = pLocal->GetShootPos();

	for (auto pEntity : H::Entities.GetGroup(EntityEnum::PlayerEnemy))
	{
		if (!ValidEnemy(pEntity))
			continue;

		const Vec3 vEnemy = pEntity->As<CTFPlayer>()->GetShootPos();
		if (WorldVisible(vPredShoot, vEnemy) && !WorldVisible(vShoot, vEnemy))
		{
			m_bPeekChoke = m_bPeekStarted = true;
			break;
		}
	}
}

// Rijin: desync_sequences. When our animation sequence changes, send immediately then choke a full batch so the
// new animation state reaches other clients as one update.
void CFakeLag::DesyncAnimations(CTFPlayer* pLocal)
{
	if (!(Vars::Fakelag::Options.Value & Vars::Fakelag::OptionsEnum::DesyncAnimations) || m_bAntiBTChoke || m_bPeekChoke)
		return;

	const int iSequence = pLocal->m_nSequence();
	if (m_iLastSequence == -1)
		m_iLastSequence = iSequence;

	if (!m_bDesyncActive)
	{
		if (iSequence != m_iLastSequence)
		{
			F::PacketManager.ForceSend(false);
			m_bDesyncActive = m_bSpecial = true;
		}
	}
	else
	{
		m_bSpecial = true;
		if (I::ClientState->chokedcommands + 1 < F::PacketManager.GetMaxChokeTicks())
			F::PacketManager.SetChoke(true);
		else
			m_bDesyncActive = false;
	}

	m_iLastSequence = iSequence;
}

/* ---- blastjump / unduck (unchanged) ---- */

void CFakeLag::PreserveBlastJump(CTFPlayer* pLocal)
{
	m_bPreservingBlast = false;

	if (!Vars::Fakelag::RetainBlastJump.Value || Vars::Misc::Movement::AutoRocketJump.Value || Vars::Misc::Movement::AutoCTap.Value
		|| !pLocal->IsAlive() || pLocal->IsAGhost() || Vars::Fakelag::RetainSoldierOnly.Value && pLocal->m_iClass() != TF_CLASS_SOLDIER)
		return;

	static bool bStaticGround = true;
	const bool bLastGround = bStaticGround;
	const bool bCurrGround = bStaticGround = pLocal->m_hGroundEntity();
	if (!pLocal->InCond(TF_COND_BLASTJUMPING) || bLastGround || !bCurrGround)
		return;

	m_bPreservingBlast = true;
}

void CFakeLag::Unduck(CTFPlayer* pLocal, CUserCmd* pCmd)
{
	m_bUnducking = false;

	if (!(Vars::Fakelag::Options.Value & Vars::Fakelag::OptionsEnum::OnUnduck)
		|| !pLocal->IsAlive() || pLocal->IsAGhost())
		return;

	if (!(pLocal->m_hGroundEntity() && pLocal->IsDucking() && !(pCmd->buttons & IN_DUCK)))
		return;

	m_bUnducking = true;
}

void CFakeLag::Prediction(CTFPlayer* pLocal, CUserCmd* pCmd)
{
	PreserveBlastJump(pLocal);
	Unduck(pLocal, pCmd);
}

void CFakeLag::Run(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CUserCmd* pCmd, bool* pSendPacket)
{
	RecordOrigin(pLocal);
	Prediction(pLocal, pCmd);

	// special features run regardless of the fakelag mode; they stay quiet while attacking (unchoke on attack) and
	// while DT/warp needs the ticks
	m_bSpecial = false;
	constexpr int iSpecials = Vars::Fakelag::OptionsEnum::AntiBacktrack | Vars::Fakelag::OptionsEnum::Peek | Vars::Fakelag::OptionsEnum::DesyncAnimations;
	if (Vars::Fakelag::Options.Value & iSpecials)
	{
		if (!CanFakelag(pLocal) || F::AutoRocketJump.IsRunning() || G::Attacking == 1 && Vars::Fakelag::UnchokeOnAttack.Value)
			ResetSpecials();
		else
		{
			AntiBacktrack(pLocal);
			PeekFakelag(pLocal);
			DesyncAnimations(pLocal);
		}
	}
	else if (m_bAntiBTChoke || m_bPeekChoke || m_bDesyncActive)
		ResetSpecials();

	if (m_bSpecial)
	{
		m_iGoal = 0;
		m_vLastPosition = pLocal->m_vecOrigin();
		return;
	}

	if (!m_iGoal)
	{
		switch (Vars::Fakelag::Fakelag.Value)
		{
		case Vars::Fakelag::FakelagEnum::Off: m_iGoal = 0; break;
		case Vars::Fakelag::FakelagEnum::Plain: m_iGoal = Vars::Fakelag::PlainTicks.Value; break;
		case Vars::Fakelag::FakelagEnum::Random: m_iGoal = SDK::StdRandomInt(Vars::Fakelag::RandomTicks.Value.Min, Vars::Fakelag::RandomTicks.Value.Max); break;
		case Vars::Fakelag::FakelagEnum::Adaptive: m_iGoal = TicksToBreakLC(pLocal); break;
		}
	}

	if (!IsAllowed(pLocal, pWeapon, pCmd))
	{
		m_iGoal = 0;
		m_vLastPosition = pLocal->m_vecOrigin();
		return;
	}

	*pSendPacket = false;
}
