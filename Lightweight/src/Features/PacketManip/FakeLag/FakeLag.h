#pragma once
#include "../../../SDK/SDK.h"

class CFakeLag
{
private:
	bool IsAllowed(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CUserCmd* pCmd);
	void Prediction(CTFPlayer* pLocal, CUserCmd* pCmd);
	void PreserveBlastJump(CTFPlayer* pLocal);
	void Unduck(CTFPlayer* pLocal, CUserCmd* pCmd);

	// Rijin features
	bool CanFakelag(CTFPlayer* pLocal);
	int TicksToBreakLC(CTFPlayer* pLocal);
	void RecordOrigin(CTFPlayer* pLocal);
	void AntiBacktrack(CTFPlayer* pLocal);
	void PeekFakelag(CTFPlayer* pLocal);
	void DesyncAnimations(CTFPlayer* pLocal);
	void ResetSpecials();

	Vec3 m_vLastPosition = {};
	bool m_bPreservingBlast = false;
	bool m_bUnducking = false;

	// origins we actually sent to the server (what other clients can backtrack to)
	struct SentOrigin_t { Vec3 m_vOrigin; int m_iTick; };
	SentOrigin_t m_aSent[16] = {};
	int m_iSentHead = 0, m_iSentCount = 0;

	bool m_bSeen[MAX_PLAYERS + 1] = {}; // enemy saw us through backtrack only
	bool m_bAntiBTChoke = false;
	bool m_bPeekChoke = false, m_bPeekStarted = false;
	bool m_bDesyncActive = false;
	int m_iLastSequence = -1;
	bool m_bSpecial = false; // a special feature owns the packet this tick
	int m_iAntiBTCooldown = 0, m_iPeekCooldown = 0; // tick until which the feature may not start again

public:
	void Run(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CUserCmd* pCmd, bool* pSendPacket);

	int m_iGoal = 0;
};

ADD_FEATURE(CFakeLag, FakeLag);
