#include "FallDamage.h"

namespace
{
	constexpr float AIR_SPEED_CAP = 30.f;
	constexpr int AIR_DUCK_LIMIT = 2;
	constexpr float MAX_SAFE_FALL_SPEED = 650.f;
	constexpr float MAX_SIM_TIME = 5.f;

	inline Vec3 HullMax(const FallPhysics_t& tPhysics, bool bDucked)
	{
		return bDucked ? tPhysics.m_vDuckHullMax : tPhysics.m_vHullMax;
	}

	inline void Trace(const FallPhysics_t& tPhysics, const Vec3& vStart, const Vec3& vEnd, const Vec3& vMins, const Vec3& vMaxs, CGameTrace& trace)
	{
		CTraceFilterWorldAndPropsOnly filter = {};
		filter.pSkip = tPhysics.m_pLocal;
		SDK::TraceHull(vStart, vEnd, vMins, vMaxs, tPhysics.m_pLocal->SolidMask(), &filter, &trace);
	}

	inline Vec3 ClipVelocity(const Vec3& vVelocity, const Vec3& vNormal)
	{
		Vec3 vOut = vVelocity - vNormal * vVelocity.Dot(vNormal);
		float flAdjust = vOut.Dot(vNormal);
		if (flAdjust < 0.f)
			vOut -= vNormal * flAdjust;
		return vOut;
	}

	inline void TryPlayerMove(const FallPhysics_t& tPhysics, FallState_t& tState)
	{
		constexpr int MAX_BUMPS = 4;
		constexpr int MAX_CLIP_PLANES = 5;

		const Vec3 vMins = tPhysics.m_vHullMin;
		const Vec3 vMaxs = HullMax(tPhysics, tState.m_bDucked);
		const Vec3 vPrimal = tState.m_vVelocity;
		Vec3 vPlanes[MAX_CLIP_PLANES] = {};
		int iPlanes = 0;
		Vec3 vOriginal = tState.m_vVelocity;
		float flTimeLeft = TICK_INTERVAL;
		float flAllFraction = 0.f;

		for (int iBump = 0; iBump < MAX_BUMPS; iBump++)
		{
			if (tState.m_vVelocity.Length() == 0.f)
				break;

			CGameTrace trace = {};
			Trace(tPhysics, tState.m_vOrigin, tState.m_vOrigin + tState.m_vVelocity * flTimeLeft, vMins, vMaxs, trace);
			flAllFraction += trace.fraction;

			if (trace.allsolid)
			{
				tState.m_vVelocity = {};
				return;
			}
			if (trace.fraction > 0.f)
			{
				tState.m_vOrigin = trace.endpos;
				vOriginal = tState.m_vVelocity;
				iPlanes = 0;
			}
			if (trace.fraction == 1.f)
				break;

			flTimeLeft -= flTimeLeft * trace.fraction;

			if (iPlanes >= MAX_CLIP_PLANES)
			{
				tState.m_vVelocity = {};
				break;
			}
			vPlanes[iPlanes++] = trace.plane.normal;

			if (iPlanes == 1)
			{
				tState.m_vVelocity = ClipVelocity(vOriginal, vPlanes[0]);
				vOriginal = tState.m_vVelocity;
				continue;
			}

			int iSlid = 0;
			for (; iSlid < iPlanes; iSlid++)
			{
				tState.m_vVelocity = ClipVelocity(vOriginal, vPlanes[iSlid]);
				int iAgainst = 0;
				for (; iAgainst < iPlanes; iAgainst++)
				{
					if (iAgainst != iSlid && tState.m_vVelocity.Dot(vPlanes[iAgainst]) < 0.f)
						break;
				}
				if (iAgainst == iPlanes)
					break;
			}

			if (iSlid == iPlanes)
			{
				if (iPlanes != 2)
				{
					tState.m_vVelocity = {};
					break;
				}
				Vec3 vCrease = vPlanes[0].Cross(vPlanes[1]).Normalized();
				tState.m_vVelocity = vCrease * vCrease.Dot(tState.m_vVelocity);
			}

			if (tState.m_vVelocity.Dot(vPrimal) <= 0.f)
			{
				tState.m_vVelocity = {};
				break;
			}
		}

		if (flAllFraction == 0.f)
			tState.m_vVelocity = {};
	}

	inline bool TouchesGround(const FallPhysics_t& tPhysics, const FallState_t& tState, float& flGround)
	{
		const Vec3 vMins = tPhysics.m_vHullMin;
		const Vec3 vMaxs = HullMax(tPhysics, tState.m_bDucked);
		const Vec3 vEnd = { tState.m_vOrigin.x, tState.m_vOrigin.y, tState.m_vOrigin.z - 2.f };

		CGameTrace trace = {};
		Trace(tPhysics, tState.m_vOrigin, vEnd, vMins, vMaxs, trace);
		if (trace.fraction == 1.f)
			return false;

		flGround = trace.endpos.z;
		if (trace.plane.normal.z >= 0.7f)
			return true;

		const Vec3 vQuadMins[4] = { vMins, { 0.f, 0.f, vMins.z }, { vMins.x, 0.f, vMins.z }, { 0.f, vMins.y, vMins.z } };
		const Vec3 vQuadMaxs[4] = { { 0.f, 0.f, vMaxs.z }, vMaxs, { 0.f, vMaxs.y, vMaxs.z }, { vMaxs.x, 0.f, vMaxs.z } };
		for (int i = 0; i < 4; i++)
		{
			Trace(tPhysics, tState.m_vOrigin, vEnd, vQuadMins[i], vQuadMaxs[i], trace);
			if (trace.m_pEnt && trace.plane.normal.z >= 0.7f)
				return true;
		}
		return false;
	}

	inline bool CanUnduck(const FallPhysics_t& tPhysics, const FallState_t& tState)
	{
		const Vec3 vUnducked = { tState.m_vOrigin.x, tState.m_vOrigin.y, tState.m_vOrigin.z - tPhysics.m_flLift };
		CGameTrace trace = {};
		Trace(tPhysics, tState.m_vOrigin, vUnducked, tPhysics.m_vHullMin, HullMax(tPhysics, false), trace);
		return !trace.startsolid && trace.fraction == 1.f;
	}

	inline bool UnduckLands(const FallPhysics_t& tPhysics, const FallState_t& tState)
	{
		if (!tState.m_bDucked || !CanUnduck(tPhysics, tState))
			return false;

		FallState_t tUnducked = tState;
		tUnducked.m_vOrigin.z -= tPhysics.m_flLift;
		tUnducked.m_bDucked = false;
		float flGround = 0.f;
		return TouchesGround(tPhysics, tUnducked, flGround);
	}

	inline FallOutcomeEnum Landing(float flFall)
	{
		return flFall > MAX_SAFE_FALL_SPEED ? FallOutcomeEnum::Hurt : FallOutcomeEnum::Landed;
	}

	inline FallOutcomeEnum Step(const FallPhysics_t& tPhysics, FallState_t& tState, bool bDuck, const Vec3& vWish, float& flGround)
	{
		static auto sv_airaccelerate = H::ConVars.FindVar("sv_airaccelerate");

		const float flFall = -tState.m_vVelocity.z;
		const bool bPressed = bDuck && tState.m_iAirDucks < AIR_DUCK_LIMIT;

		if (bPressed && !tState.m_bDucked)
		{
			tState.m_vOrigin.z += tPhysics.m_flLift;
			tState.m_bDucked = true;
		}
		else if (!bPressed && tState.m_bDucked)
		{
			if (tState.m_bHeld)
				tState.m_iAirDucks++;
			if (CanUnduck(tPhysics, tState))
			{
				tState.m_vOrigin.z -= tPhysics.m_flLift;
				tState.m_bDucked = false;
				if (TouchesGround(tPhysics, tState, flGround))
					return Landing(flFall);
			}
		}
		tState.m_bHeld = bPressed;

		tState.m_vVelocity.z -= tPhysics.m_flHalfGravity;

		Vec3 vWishDir = vWish;
		const float flWishSpeed = std::min(vWishDir.Normalize(), tPhysics.m_flMaxSpeed);
		const float flAdd = std::min(flWishSpeed, AIR_SPEED_CAP) - tState.m_vVelocity.Dot(vWishDir);
		if (flAdd > 0.f)
			tState.m_vVelocity += vWishDir * std::min(sv_airaccelerate->GetFloat() * flWishSpeed * TICK_INTERVAL, flAdd);

		TryPlayerMove(tPhysics, tState);

		if (tState.m_vVelocity.z <= 250.f && TouchesGround(tPhysics, tState, flGround))
			return Landing(flFall);

		tState.m_vVelocity.z -= tPhysics.m_flHalfGravity;

		if (-tState.m_vVelocity.z < flFall && -tState.m_vVelocity.z <= MAX_SAFE_FALL_SPEED)
			return FallOutcomeEnum::Saved;
		return FallOutcomeEnum::Open;
	}

	inline JumpbugVerdictEnum PredictJumpbug(const FallPhysics_t& tPhysics, FallState_t tState)
	{
		const int iLimit = TIME_TO_TICKS(MAX_SIM_TIME);
		for (int i = 0; i < iLimit; i++)
		{
			if (UnduckLands(tPhysics, tState))
				return JumpbugVerdictEnum::Works;

			float flGround = 0.f;
			FallOutcomeEnum eOutcome = Step(tPhysics, tState, true, tPhysics.m_vWish, flGround);
			if (eOutcome == FallOutcomeEnum::Hurt)
				return JumpbugVerdictEnum::Fails;
			if (eOutcome != FallOutcomeEnum::Open)
				return JumpbugVerdictEnum::None;
		}
		return JumpbugVerdictEnum::None;
	}
}

bool CFallDamage::Jumpbug(const FallPhysics_t& tPhysics, const FallState_t& tState, CUserCmd* pCmd) const
{
	if (UnduckLands(tPhysics, tState))
	{
		pCmd->buttons &= ~IN_DUCK;
		pCmd->buttons |= IN_JUMP;
		return true;
	}

	FallState_t tNext = tState;
	float flGround = 0.f;
	FallOutcomeEnum eOutcome = Step(tPhysics, tNext, true, tPhysics.m_vWish, flGround);
	if (eOutcome != FallOutcomeEnum::Open || !UnduckLands(tPhysics, tNext))
		return false;

	pCmd->buttons |= IN_DUCK;
	pCmd->buttons &= ~IN_JUMP;
	return true;
}

void CFallDamage::Run(CTFPlayer* pLocal, CUserCmd* pCmd)
{
	m_eVerdict = JumpbugVerdictEnum::None;

	const bool bJumpbug = Vars::Misc::Movement::AutoJumpbug.Value;
	const bool bVerdict = Vars::Misc::Movement::JumpbugIndicator.Value;
	if (!bJumpbug && !bVerdict)
		return;

	if (pLocal->m_hGroundEntity() || pLocal->m_MoveType() != MOVETYPE_WALK || pLocal->m_nWaterLevel() != 0
		|| pLocal->InCond(TF_COND_AIR_CURRENT) || pLocal->InCond(TF_COND_SHIELD_CHARGE))
		return;

	if ((pCmd->buttons & IN_JUMP) && !(pLocal->m_nButtons() & IN_JUMP))
		return;

	auto pGameRules = I::TFGameRules();
	auto pViewVectors = pGameRules ? pGameRules->GetViewVectors() : nullptr;
	if (!pViewVectors)
		return;

	const float flGravity = SDK::GetGravity() * (pLocal->m_flGravity() != 0.f ? pLocal->m_flGravity() : 1.f);
	if (flGravity * TICK_INTERVAL - pLocal->m_vecVelocity().z <= MAX_SAFE_FALL_SPEED)
		return;

	const float flScale = pLocal->m_flModelScale();
	FallPhysics_t tPhysics = {};
	tPhysics.m_pLocal = pLocal;
	tPhysics.m_vHullMin = pViewVectors->m_vHullMin * flScale;
	tPhysics.m_vHullMax = pViewVectors->m_vHullMax * flScale;
	tPhysics.m_vDuckHullMax = pViewVectors->m_vDuckHullMax * flScale;
	tPhysics.m_flLift = (pViewVectors->m_vHullMax.z - pViewVectors->m_vDuckHullMax.z) * flScale;
	tPhysics.m_flHalfGravity = flGravity * 0.5f * TICK_INTERVAL;
	tPhysics.m_flMaxSpeed = pLocal->m_flMaxspeed();

	Vec3 vForward, vRight;
	Math::AngleVectors({ 0.f, pCmd->viewangles.y, 0.f }, &vForward, &vRight);
	tPhysics.m_vWish = vForward * pCmd->forwardmove + vRight * pCmd->sidemove;

	FallState_t tState = {};
	tState.m_vOrigin = pLocal->GetAbsOrigin();
	tState.m_vVelocity = pLocal->m_vecVelocity();
	tState.m_bDucked = pLocal->m_fFlags() & FL_DUCKING;
	tState.m_bHeld = pLocal->m_nButtons() & IN_DUCK;
	tState.m_iAirDucks = pLocal->m_nAirDucked();

	if (bVerdict)
		m_eVerdict = PredictJumpbug(tPhysics, tState);

	if (bJumpbug)
		Jumpbug(tPhysics, tState, pCmd);
}

void CFallDamage::Draw(CTFPlayer* pLocal)
{
	if (!Vars::Misc::Movement::JumpbugIndicator.Value || m_eVerdict == JumpbugVerdictEnum::None)
		return;
	if (!pLocal->IsAlive() || pLocal->m_hGroundEntity())
		return;

	const auto& fFont = H::Fonts.GetFont(FONT_INDICATORS);
	const int x = H::Draw.m_nScreenW / 2;
	const int y = H::Draw.m_nScreenH / 2 + H::Draw.Scale(24, Scale_Round);
	if (m_eVerdict == JumpbugVerdictEnum::Works)
		H::Draw.StringOutlined(fFont, x, y, { 126, 196, 107, 255 }, Vars::Menu::Theme::Background.Value, ALIGN_TOP, "JUMP BUG");
	else
		H::Draw.StringOutlined(fFont, x, y, { 239, 75, 72, 255 }, Vars::Menu::Theme::Background.Value, ALIGN_TOP, "NO JUMP BUG");
}
