#pragma once
#include "../../SDK/SDK.h"

struct Sequence_t
{
	int m_nInReliableState;
	int m_nSequenceNr;
	float m_flTime;
};

struct TickRecord
{
	float m_flSimTime = 0.f;
	Vec3 m_vOrigin = {};
	Vec3 m_vMins = {};
	Vec3 m_vMaxs = {};
	bool m_bInvalid = false;         
	int m_iServerTick = 0;
	matrix3x4 m_aBones[MAXSTUDIOBONES];
};

class CBacktrack
{
private:
	void MakeRecords();

	void UpdateDatagram();
	float GetWishFake();

	std::unordered_map<CBaseEntity*, std::deque<TickRecord>> m_mRecords = {};

	std::deque<Sequence_t> m_dSequences;
	int m_iLastInSequence = 0;
	int m_nOldInSequenceNr = 0;
	int m_nOldInReliableState = 0;
	int m_nLastInSequenceNr = 0;
	int m_nOldTickBase = 0;
	float m_flFakeLatency = 0.f;

	int m_iInterpTicks = 0;
	float m_flInterpTime = 0.f;
	bool m_bCollectedInterp = false;
	int m_iPushEntity = -1;
	int m_iPushTick = 0;

	bool m_bSettingUpBones = false;

public:
	void Store();
	void Draw(CTFPlayer* pLocal);
	void Reset();

	bool GetRecords(CBaseEntity* pEntity, std::vector<TickRecord*>& vReturn);
	std::vector<TickRecord*> GetValidRecords(std::vector<TickRecord*>& vRecords, CTFPlayer* pLocal = nullptr, bool bDistance = false, float flTimeMod = 0.f);
	float GetTimeDelta(const TickRecord& tRecord, float flTimeMod = 0.f);
	bool IsValidRecord(const TickRecord& tRecord, float flTimeMod = 0.f);
	bool CanBacktrack();
	bool UseHistory();
	matrix3x4* GetBones(CBaseEntity* pEntity);

	float GetReal(int iFlow = MAX_FLOWS, bool bNoFake = true);
	float GetFakeLatency() { return m_flFakeLatency; }
	int GetAnticipatedChoke(int iMethod = Vars::Aimbot::General::AimType.Value);

	float GetLerp();
	void UpdateInterp();
	bool WantsNoInterp(CBaseEntity* pEntity);
	void PreCreateMove();
	void SetTickCount(CBaseEntity* pEntity, float flSimTime, bool bBacktrack);
	void PostCreateMove(CUserCmd* pCmd);

	void ResolverUpdate(CBaseEntity* pEntity) {}
	void AdjustPing(CNetChannel* netChannel);
	void RestorePing(CNetChannel* netChannel);

	bool IsSettingUpBones() { return m_bSettingUpBones; }

	TickRecord m_tRecord = {};
};

ADD_FEATURE(CBacktrack, Backtrack);
