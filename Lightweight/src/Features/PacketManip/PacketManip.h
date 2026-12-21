#pragma once
#include "../../SDK/SDK.h"
#include "FakeLag/FakeLag.h"
#include "AntiAim/AntiAim.h"

// Port of Rijin's c_base_packet_manager semantics on top of the pSendPacket pointer
// CreateMove already gives us (Rijin's x64 build needs debug-register breakpoints for this).
// Used by the new fakelag features only - stock Ticks (DT) and AntiAim still write
// *pSendPacket directly, same as before; this never overrides them.
//  - one place decides choke/send for the features that opt in: SetChoke()
//  - Lock() freezes every change, ForceSend(false) = send this command, ForceSend(true) = next one
//  - never choke while dead / taunting, never past the tick budget DT leaves us
class CPacketManager
{
	bool* m_pSendPacket = nullptr;
	bool m_bForceNext = false, m_bForceNow = false, m_bLocked = false;

public:
	void Begin(bool* pSendPacket);
	void End();
	void Reset();

	bool SetChoke(bool bChoke); // returns resulting send state
	void Lock(bool bLocked) { m_bLocked = bLocked; }
	void ForceSend(bool bNextTick);
	bool ForcedSend() const { return m_bForceNow; }
	bool Choking() const { return m_pSendPacket && !m_bForceNow && !*m_pSendPacket; }
	int GetMaxChokeTicks() const;
	bool AllowChoking(bool bPredicted = false) const;
};

// Port of Rijin's utils::get_headshot_threats: enemies holding a headshot weapon (snipers,
// ambassador) and how many of them can see us. Candidates are collected once per tick and
// the expensive visibility part only runs when a caller asks for it. Fully lazy: nothing
// runs unless a feature with the threat gate on calls Get().
class CHeadshotThreat
{
	struct Threat_t { CTFPlayer* m_pPlayer; bool m_bCheater; bool m_bSeen; };
	Threat_t m_aThreats[MAX_PLAYERS] = {};
	int m_iCount = 0, m_iTick = 0;
	bool m_bVisDone = false;

	void Update(CTFPlayer* pLocal);
	void UpdateVis(CTFPlayer* pLocal);

public:
	int Get(CTFPlayer* pLocal, bool bCheatersOnly, bool bVisCheck);
	void Reset() { m_iCount = m_iTick = 0; m_bVisDone = false; }
};

class CPacketManip
{
public:
	void Run(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CUserCmd* pCmd, bool* pSendPacket);
};

ADD_FEATURE(CPacketManager, PacketManager);
ADD_FEATURE(CHeadshotThreat, HeadshotThreat);
ADD_FEATURE(CPacketManip, PacketManip);
