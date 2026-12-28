#pragma once
#include "../../SDK/SDK.h"
#include "FakeLag/FakeLag.h"
#include "AntiAim/AntiAim.h"

 
 
 
 
 
 
 
class CPacketManager
{
	bool* m_pSendPacket = nullptr;
	bool m_bForceNext = false, m_bForceNow = false, m_bLocked = false;

public:
	void Begin(bool* pSendPacket);
	void End();
	void Reset();

	bool SetChoke(bool bChoke);  
	void Lock(bool bLocked) { m_bLocked = bLocked; }
	bool Locked() const { return m_bLocked; }
	void ForceSend(bool bNextTick);
	bool ForcedSend() const { return m_bForceNow; }
	bool Choking() const { return m_pSendPacket && !m_bForceNow && !*m_pSendPacket; }
	int GetMaxChokeTicks() const;
	bool AllowChoking(bool bPredicted = false) const;
};

 
 
 
 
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
