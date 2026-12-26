//====== Copyright Valve Corporation, All rights reserved. ====================

#ifndef STEAMNETWORKINGFAKEIP_H
#define STEAMNETWORKINGFAKEIP_H
#pragma once

#include "SteamNetworkingTypes.h"
#include "Steam_API_Common.h"

 
 
 
 
 
constexpr int k_cbSteamNetworkingSocketsFakeUDPPortRecommendedMTU = 1200;

 
 
constexpr int k_cbSteamNetworkingSocketsFakeUDPPortMaxMessageSize = 4096;

 
 
 
 
 
 
 

class ISteamNetworkingFakeUDPPort
{
public:
	 
	 
	 
	 
	virtual void DestroyFakeUDPPort() = 0;

	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	virtual EResult SendMessageToFakeIP( const SteamNetworkingIPAddr &remoteAddress, const void *pData, uint32 cbData, int nSendFlags ) = 0;

	 
	 
	 
	 
	 
	 
	virtual int ReceiveMessages( SteamNetworkingMessage_t **ppOutMessages, int nMaxMessages ) = 0;

	 
	 
	 
	 
	 
	 
	 
	 
	virtual void ScheduleCleanup( const SteamNetworkingIPAddr &remoteAddress ) = 0;
};

 
#if defined( VALVE_CALLBACK_PACK_SMALL )
#pragma pack( push, 4 )
#elif defined( VALVE_CALLBACK_PACK_LARGE )
#pragma pack( push, 8 )
#else
#error "Must define VALVE_CALLBACK_PACK_SMALL or VALVE_CALLBACK_PACK_LARGE"
#endif

 
 
 
 
struct SteamNetworkingFakeIPResult_t
{
	enum { k_iCallback = k_iSteamNetworkingSocketsCallbacks + 3 };

	 
	 
	 
	 
	 
	 
	 
	 
	 
	EResult m_eResult;

	 
	 
	 
	 
	SteamNetworkingIdentity m_identity;

	 
	 
	 
	 
	 
	 
	 
	uint32 m_unIP;

	 
	 
	 
	 
	 
	 
	enum { k_nMaxReturnPorts = 8 };
	uint16 m_unPorts[k_nMaxReturnPorts];
};

#pragma pack( pop )

#endif  
