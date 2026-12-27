#include "Backtrack.h"

#include "../PacketManip/FakeLag/FakeLag.h"
#include "../Ticks/Ticks.h"
#include "../Resolver/Resolver.h"
#include "../Players/PlayerUtils.h"
#include "../AntiCheatCompatibility/AntiCheatCompatibility.h"

#define MAX_LAG_RECORDS 66

void CBacktrack::Reset()
{
	m_mRecords.clear();
	m_dSequences.clear();
	m_iLastInSequence = m_nLastInSequenceNr = 0;
	m_flFakeLatency = 0.f;
	m_bCollectedInterp = false;
}

float CBacktrack::GetReal(int iFlow, bool bNoFake)
{
	auto pNetChan = I::EngineClient->GetNetChannelInfo();
	if (!pNetChan)
		return 0.f;

	if (iFlow != MAX_FLOWS)
		return pNetChan->GetLatency(iFlow) - (bNoFake && iFlow == FLOW_INCOMING ? GetFakeLatency() : 0.f);
	return pNetChan->GetLatency(FLOW_INCOMING) + pNetChan->GetLatency(FLOW_OUTGOING) - (bNoFake ? GetFakeLatency() : 0.f);
}

int CBacktrack::GetAnticipatedChoke(int iMethod)
{
	int iAnticipatedChoke = 0;
	if (F::Ticks.CanChoke() && G::PrimaryWeaponType != EWeaponType::HITSCAN && Vars::Aimbot::General::AimType.Value == Vars::Aimbot::General::AimTypeEnum::Silent)
		iAnticipatedChoke = 1;
	if (F::FakeLag.m_iGoal && !Vars::Fakelag::UnchokeOnAttack.Value && F::Ticks.m_iShiftedTicks == F::Ticks.m_iShiftedGoal && !F::Ticks.m_bDoubletap && !F::Ticks.m_bSpeedhack)
		iAnticipatedChoke = F::FakeLag.m_iGoal - I::ClientState->chokedcommands;
	return iAnticipatedChoke;
}

float CBacktrack::GetLerp()
{
	static auto cl_interp_ratio = H::ConVars.FindVar("cl_interp_ratio");
	static auto sv_client_min_interp_ratio = H::ConVars.FindVar("sv_client_min_interp_ratio");
	static auto sv_client_max_interp_ratio = H::ConVars.FindVar("sv_client_max_interp_ratio");
	static auto cl_updaterate = H::ConVars.FindVar("cl_updaterate");
	static auto cl_interp = H::ConVars.FindVar("cl_interp");
	if (!cl_interp_ratio || !sv_client_min_interp_ratio || !sv_client_max_interp_ratio || !cl_updaterate || !cl_interp)
		return 0.f;

	const float flMinRatio = std::max(1.f, sv_client_min_interp_ratio->GetFloat());
	const float flRatio = std::max(flMinRatio, std::min(cl_interp_ratio->GetFloat(), sv_client_max_interp_ratio->GetFloat()));
	const float flLerp = std::min(flRatio / cl_updaterate->GetFloat(), 1.f);
	return std::max(std::min(cl_interp->GetFloat(), 1.f), flLerp);
}

void CBacktrack::UpdateInterp()
{
	auto pLocal = H::Entities.GetLocal();
	const bool bRefresh = !I::EngineClient->IsInGame() || !pLocal || pLocal->m_iTeamNum() <= 1 || I::GlobalVars->maxClients == 1;
	if (m_bCollectedInterp && !bRefresh)
		return;

	const float flLerp = GetLerp();
	if (m_flInterpTime == flLerp)
		return;

	m_flInterpTime = flLerp;
	m_iInterpTicks = TIME_TO_TICKS(flLerp);
	m_bCollectedInterp = true;
}

bool CBacktrack::CanBacktrack()
{
	return !F::AntiCheatCompatibility.Active();
}

bool CBacktrack::UseHistory()
{
	return CanBacktrack() && Vars::Backtrack::PositionAdjust.Value & Vars::Backtrack::PositionAdjustEnum::History;
}

bool CBacktrack::WantsNoInterp(CBaseEntity* pEntity)
{
	if (!pEntity)
		return false;

	if (Vars::Visuals::Removals::Interpolation.Value)
		return true;

	if (pEntity->entindex() == I::EngineClient->GetLocalPlayer())
		return F::Ticks.m_bRecharge || F::Ticks.m_bShifting;

	if (!CanBacktrack())
		return false;

	if (!pEntity->IsPlayer())
		return pEntity->IsProjectile();

	auto pPlayer = pEntity->As<CTFPlayer>();
	auto pLocal = H::Entities.GetLocal();
	if (!pLocal || pPlayer->m_iTeamNum() == pLocal->m_iTeamNum())
		return false;

	if (TIME_TO_TICKS(fabsf(pPlayer->m_flOldSimulationTime() - pPlayer->m_flSimulationTime())) >= 6)  
		return true;

	return F::PlayerUtils.HasTag(pPlayer->entindex(), F::PlayerUtils.TagToIndex(CHEATER_TAG))
		|| F::Resolver.GetAngles(pPlayer) || fabsf(pPlayer->m_angEyeAnglesX()) >= 90.f;
}

void CBacktrack::PreCreateMove()
{
	UpdateInterp();
	m_iPushEntity = -1;
	m_iPushTick = 0;
}

void CBacktrack::SetTickCount(CBaseEntity* pEntity, float flSimTime, bool bBacktrack)
{
	if (!pEntity)
		return;

	if (!WantsNoInterp(pEntity) && !bBacktrack && pEntity->entindex() <= I::GlobalVars->maxClients)
		return;

	m_iPushEntity = pEntity->entindex();
	m_iPushTick = TIME_TO_TICKS(flSimTime) + m_iInterpTicks;
}

void CBacktrack::PostCreateMove(CUserCmd* pCmd)
{
	if (m_iPushEntity != -1 && m_iPushTick > 0)
		pCmd->tick_count = m_iPushTick;

	m_iPushEntity = -1;
	m_iPushTick = 0;
}

float CBacktrack::GetTimeDelta(const TickRecord& tRecord, float flTimeMod)
{
	auto pNetChan = I::EngineClient->GetNetChannelInfo();
	if (!pNetChan)
		return std::numeric_limits<float>::max();

	const float flIn = pNetChan->GetLatency(FLOW_INCOMING);
	const float flOut = pNetChan->GetLatency(FLOW_OUTGOING);
	static auto sv_maxunlag = H::ConVars.FindVar("sv_maxunlag");
	const float flCorrect = std::clamp(flOut + flIn + TICKS_TO_TIME(TIME_TO_TICKS(GetLerp())), 0.f, sv_maxunlag ? sv_maxunlag->GetFloat() : 1.f) + flTimeMod;
	const int iServerTick = I::ClientState->m_ClockDriftMgr.m_nServerTick + 1 + std::max(TIME_TO_TICKS(flOut), 0);

	return fabsf(flCorrect - (TICKS_TO_TIME(iServerTick) - tRecord.m_flSimTime));
}

bool CBacktrack::IsValidRecord(const TickRecord& tRecord, float flTimeMod)
{
	return !tRecord.m_bInvalid && GetTimeDelta(tRecord, flTimeMod) < 0.2f - TICK_INTERVAL;
}

bool CBacktrack::GetRecords(CBaseEntity* pEntity, std::vector<TickRecord*>& vReturn)
{
	auto it = m_mRecords.find(pEntity);
	if (it == m_mRecords.end())
		return false;

	vReturn.reserve(it->second.size());
	for (auto& tRecord : it->second)   
		vReturn.push_back(&tRecord);
	return true;
}

std::vector<TickRecord*> CBacktrack::GetValidRecords(std::vector<TickRecord*>& vRecords, CTFPlayer* pLocal, bool bDistance, float flTimeMod)
{
	std::vector<TickRecord*> vReturn = {};
	const bool bHistory = UseHistory();
	for (auto pRecord : vRecords)
	{
		if (!IsValidRecord(*pRecord, flTimeMod))
			continue;

		vReturn.push_back(pRecord);
		if (!bHistory)
			break;
	}

	if (bDistance && pLocal)
		std::stable_sort(vReturn.begin(), vReturn.end(), [&](const TickRecord* a, const TickRecord* b)
		{
			return pLocal->m_vecOrigin().DistToSqr(a->m_vOrigin) < pLocal->m_vecOrigin().DistToSqr(b->m_vOrigin);
		});

	return vReturn;
}

matrix3x4* CBacktrack::GetBones(CBaseEntity* pEntity)
{
	auto it = m_mRecords.find(pEntity);
	if (it == m_mRecords.end() || it->second.empty())
		return nullptr;
	return it->second.front().m_aBones;
}

void CBacktrack::MakeRecords()
{
	auto pLocal = H::Entities.GetLocal();
	if (!pLocal)
		return;

	const float flOldCurtime = I::GlobalVars->curtime;
	const float flOldFrametime = I::GlobalVars->frametime;
	I::GlobalVars->curtime = TICKS_TO_TIME(pLocal->m_nTickBase());
	I::GlobalVars->frametime = TICK_INTERVAL;

	const int iMaxRecords = std::min(TIME_TO_TICKS(1.f), MAX_LAG_RECORDS);
	for (auto& pEntity : H::Entities.GetGroup(EntityEnum::PlayerAll))
	{
		auto pPlayer = pEntity->As<CTFPlayer>();
		if (pPlayer->entindex() == I::EngineClient->GetLocalPlayer())
			continue;

		if (!pPlayer->IsAlive() || pPlayer->IsAGhost() || pPlayer->IsDormant())
		{
			m_mRecords.erase(pPlayer);
			continue;
		}

		auto& dRecords = m_mRecords[pPlayer];
		if (!dRecords.empty() && TIME_TO_TICKS(pPlayer->m_flSimulationTime()) <= TIME_TO_TICKS(dRecords.front().m_flSimTime))
		{
			if ((pPlayer->m_vecOrigin() - dRecords.front().m_vOrigin).Length2DSqr() > 4096.f)
				std::for_each(dRecords.begin(), dRecords.end(), [](auto& tOld) { tOld.m_bInvalid = true; });
			continue;
		}

		dRecords.emplace_front();
		TickRecord& tRecord = dRecords.front();

		pPlayer->InvalidateBoneCache();
		const Vec3 vOrigin = pPlayer->m_vecOrigin();
		if (!vOrigin.IsZero())
			pPlayer->SetAbsOrigin(vOrigin);
		pPlayer->SetAbsAngles({});

		m_bSettingUpBones = true;
		const bool bSetup = pPlayer->SetupBones(tRecord.m_aBones, MAXSTUDIOBONES, BONE_USED_BY_ANYTHING, 0.f);
		m_bSettingUpBones = false;
		if (!bSetup)
		{
			dRecords.pop_front();
			continue;
		}

		tRecord.m_flSimTime = pPlayer->m_flSimulationTime();
		tRecord.m_vOrigin = vOrigin;
		tRecord.m_vMins = pPlayer->m_vecMins();
		tRecord.m_vMaxs = pPlayer->m_vecMaxs();
		tRecord.m_iServerTick = I::ClientState->m_ClockDriftMgr.m_nServerTick;

		while (int(dRecords.size()) > iMaxRecords)
			dRecords.pop_back();

		const bool bBroke = dRecords.size() > 1 && (dRecords[0].m_vOrigin - dRecords[1].m_vOrigin).Length2DSqr() > 4096.f;
		if (bBroke)
			std::for_each(dRecords.begin() + 1, dRecords.end(), [](auto& tOld) { tOld.m_bInvalid = true; });
		H::Entities.SetLagCompensation(pPlayer->entindex(), bBroke);
	}

	I::GlobalVars->curtime = flOldCurtime;
	I::GlobalVars->frametime = flOldFrametime;
}

void CBacktrack::Store()
{
	UpdateDatagram();
	if (!I::EngineClient->IsInGame())
		return;

	MakeRecords();
}

float CBacktrack::GetWishFake()
{
	const int iWish = Vars::Backtrack::Latency.Value > 0 ? Vars::Backtrack::Latency.Value : Vars::Backtrack::Extended.Value ? 200 : 0;

	static auto sv_maxunlag = H::ConVars.FindVar("sv_maxunlag");
	return std::clamp(iWish / 1000.f, 0.f, sv_maxunlag ? sv_maxunlag->GetFloat() : 1.f);
}

void CBacktrack::UpdateDatagram()
{
	auto pNetChan = reinterpret_cast<CNetChannel*>(I::EngineClient->GetNetChannelInfo());
	if (!pNetChan)
		return;

	if (auto pLocal = H::Entities.GetLocal())
		m_nOldTickBase = pLocal->m_nTickBase();

	if (pNetChan->m_nInSequenceNr > m_iLastInSequence)
	{
		m_iLastInSequence = pNetChan->m_nInSequenceNr;
		m_dSequences.emplace_front(pNetChan->m_nInReliableState, pNetChan->m_nInSequenceNr, I::GlobalVars->realtime);
	}

	if (m_dSequences.size() > 67)
		m_dSequences.pop_back();
}

void CBacktrack::AdjustPing(CNetChannel* pNetChan)
{
	m_nOldInSequenceNr = pNetChan->m_nInSequenceNr, m_nOldInReliableState = pNetChan->m_nInReliableState;

	const float flFake = GetWishFake();
	if (flFake <= 0.f)
	{	                
		m_nLastInSequenceNr = 0;
		m_flFakeLatency = 0.f;
		return;
	}

	auto fSet = [&]()
	{
		auto pLocal = H::Entities.GetLocal();
		if (!pLocal || !pLocal->m_iClass())
			return 0.f;

		static auto host_timescale = H::ConVars.FindVar("host_timescale");
		float flTimescale = host_timescale->GetFloat();

		static auto sv_maxunlag = H::ConVars.FindVar("sv_maxunlag");
		const float flMaxUnlag = sv_maxunlag ? sv_maxunlag->GetFloat() : 1.f;

		static float flStaticReal = 0.f;
		float flReal = TICKS_TO_TIME(pLocal->m_nTickBase() - m_nOldTickBase);
		flStaticReal += (flReal + 5 * TICK_INTERVAL - flStaticReal) * 0.1f;

		int nInReliableState = pNetChan->m_nInReliableState, nInSequenceNr = pNetChan->m_nInSequenceNr; float flLatency = 0.f;
		for (auto& cSequence : m_dSequences)
		{
			nInReliableState = cSequence.m_nInReliableState;
			nInSequenceNr = cSequence.m_nSequenceNr;
			flLatency = (I::GlobalVars->realtime - cSequence.m_flTime) * flTimescale - TICK_INTERVAL;

			if (flLatency > flFake || m_nLastInSequenceNr >= cSequence.m_nSequenceNr || flLatency > flMaxUnlag - flStaticReal)
				break;
		}
		if (flLatency > 1.f)   
			return 0.f;

		pNetChan->m_nInReliableState = nInReliableState;
		pNetChan->m_nInSequenceNr = nInSequenceNr;
		return flLatency;
	};

	const float flLatency = fSet();
	m_nLastInSequenceNr = pNetChan->m_nInSequenceNr;

	m_flFakeLatency = std::clamp(m_flFakeLatency + (flLatency - m_flFakeLatency) * 0.1f, m_flFakeLatency - TICK_INTERVAL, m_flFakeLatency + TICK_INTERVAL);
	if (!flLatency && m_flFakeLatency < TICK_INTERVAL)
		m_flFakeLatency = 0.f;
}

void CBacktrack::RestorePing(CNetChannel* pNetChan)
{
	pNetChan->m_nInSequenceNr = m_nOldInSequenceNr, pNetChan->m_nInReliableState = m_nOldInReliableState;
}

void CBacktrack::Draw(CTFPlayer* pLocal)
{
	if (!(Vars::Menu::Indicators.Value & Vars::Menu::IndicatorsEnum::Ping) || !pLocal->IsAlive())
		return;

	auto pResource = H::Entities.GetResource();
	auto pNetChan = I::EngineClient->GetNetChannelInfo();
	if (!pResource || !pNetChan)
		return;

	static float flFakeLatency = 0.f;
	{
		static Timer tTimer = {};
		if (tTimer.Run(0.5f))
			flFakeLatency = GetFakeLatency();
	}

	float flFake = std::min(flFakeLatency, 1.f) * 1000;
	float flLatency = std::max(pNetChan->GetLatency(FLOW_INCOMING) + pNetChan->GetLatency(FLOW_OUTGOING) - flFakeLatency, 0.f) * 1000;
	int iLatencyScoreboard = pResource->m_iPing(I::EngineClient->GetLocalPlayer());

	int x = Vars::Menu::PingDisplay.Value.x;
	int y = Vars::Menu::PingDisplay.Value.y + 8;
	const auto& fFont = H::Fonts.GetFont(FONT_INDICATORS);
	const int nTall = fFont.m_nTall + H::Draw.Scale(1);

	EAlign align = ALIGN_TOP;
	if (x <= 100 + H::Draw.Scale(50, Scale_Round))
	{
		x -= H::Draw.Scale(42, Scale_Round);
		align = ALIGN_TOPLEFT;
	}
	else if (x >= H::Draw.m_nScreenW - 100 - H::Draw.Scale(50, Scale_Round))
	{
		x += H::Draw.Scale(42, Scale_Round);
		align = ALIGN_TOPRIGHT;
	}

	std::string sPing = flFake ? std::format("Ping {:.0f} (+ {:.0f}) ms", flLatency, flFake) : std::format("Ping {:.0f} ms", flLatency);
	H::Draw.StringOutlined(fFont, x, y, Vars::Menu::Theme::Active.Value, Vars::Menu::Theme::Background.Value, align, sPing.c_str());
	H::Draw.StringOutlined(fFont, x, y += nTall, Vars::Menu::Theme::Active.Value, Vars::Menu::Theme::Background.Value, align, std::format("Scoreboard {} ms", iLatencyScoreboard).c_str());
}