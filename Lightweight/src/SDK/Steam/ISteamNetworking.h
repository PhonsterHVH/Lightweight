//====== Copyright © 1996-2008, Valve Corporation, All rights reserved. =======
 
 
 
 

#ifndef ISTEAMNETWORKING
#define ISTEAMNETWORKING
#ifdef _WIN32
#pragma once
#endif

#include "Steam_API_Common.h"

 
 
enum EP2PSessionError
{
	k_EP2PSessionErrorNone = 0,
	k_EP2PSessionErrorNoRightsToApp = 2,			 
	k_EP2PSessionErrorTimeout = 4,					 
													 
													 

	 
	 
	k_EP2PSessionErrorNotRunningApp_DELETED = 1,
	k_EP2PSessionErrorDestinationNotLoggedIn_DELETED = 3,

	k_EP2PSessionErrorMax = 5
};

 
 
enum EP2PSend
{
	 
	 
	 
	k_EP2PSendUnreliable = 0,

	 
	 
	 
	k_EP2PSendUnreliableNoDelay = 1,

	 
	 
	k_EP2PSendReliable = 2,

	 
	 
	 
	 
	 
	k_EP2PSendReliableWithBuffering = 3,

};


 
 
#if defined( VALVE_CALLBACK_PACK_SMALL )
#pragma pack( push, 4 )
#elif defined( VALVE_CALLBACK_PACK_LARGE )
#pragma pack( push, 8 )
#else
#error Steam_API_Common.h should define VALVE_CALLBACK_PACK_xxx
#endif 
struct P2PSessionState_t
{
	uint8 m_bConnectionActive;		 
	uint8 m_bConnecting;			 
	uint8 m_eP2PSessionError;		 
	uint8 m_bUsingRelay;			 
	int32 m_nBytesQueuedForSend;
	int32 m_nPacketsQueuedForSend;
	uint32 m_nRemoteIP;				 
	uint16 m_nRemotePort;			 
};
#pragma pack( pop )


 
typedef uint32 SNetSocket_t;		 
typedef uint32 SNetListenSocket_t;	 

 
enum ESNetSocketState
{
	k_ESNetSocketStateInvalid = 0,						

	 
	k_ESNetSocketStateConnected = 1,				
	
	 
	k_ESNetSocketStateInitiated = 10,				 

	 
	k_ESNetSocketStateLocalCandidatesFound = 11,	 
	k_ESNetSocketStateReceivedRemoteCandidates = 12, 

	 
	k_ESNetSocketStateChallengeHandshake = 15,		 

	 
	k_ESNetSocketStateDisconnecting = 21,			 
	k_ESNetSocketStateLocalDisconnect = 22,			 
	k_ESNetSocketStateTimeoutDuringConnect = 23,	 
	k_ESNetSocketStateRemoteEndDisconnected = 24,	 
	k_ESNetSocketStateConnectionBroken = 25,		 

};

 
enum ESNetSocketConnectionType
{
	k_ESNetSocketConnectionTypeNotConnected = 0,
	k_ESNetSocketConnectionTypeUDP = 1,
	k_ESNetSocketConnectionTypeUDPRelay = 2,
};


 
 
 
 
 
 
 
 
class ISteamNetworking
{
public:
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 

	 
	 
	 
	 
	 
	 
	 
	 
	 
	virtual bool SendP2PPacket( CSteamID steamIDRemote, const void *pubData, uint32 cubData, EP2PSend eP2PSendType, int nChannel = 0 ) = 0;

	 
	virtual bool IsP2PPacketAvailable( uint32 *pcubMsgSize, int nChannel = 0 ) = 0;

	 
	 
	 
	 
	virtual bool ReadP2PPacket( void *pubDest, uint32 cubDest, uint32 *pcubMsgSize, CSteamID *psteamIDRemote, int nChannel = 0 ) = 0;

	 
	 
	 
	 
	 
	 
	virtual bool AcceptP2PSessionWithUser( CSteamID steamIDRemote ) = 0;

	 
	 
	virtual bool CloseP2PSessionWithUser( CSteamID steamIDRemote ) = 0;

	 
	 
	 
	virtual bool CloseP2PChannelWithUser( CSteamID steamIDRemote, int nChannel ) = 0;

	 
	 
	 
	virtual bool GetP2PSessionState( CSteamID steamIDRemote, P2PSessionState_t *pConnectionState ) = 0;

	 
	 
	 
	 
	 
	 
	 
	 
	 
	virtual bool AllowP2PPacketRelay( bool bAllow ) = 0;


	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 


	 
	 
	 
	 
	 
	 
	 
	 
	virtual SNetListenSocket_t CreateListenSocket( int nVirtualP2PPort, SteamIPAddress_t nIP, uint16 nPort, bool bAllowUseOfPacketRelay ) = 0;

	 
	 
	 
	 
	virtual SNetSocket_t CreateP2PConnectionSocket( CSteamID steamIDTarget, int nVirtualPort, int nTimeoutSec, bool bAllowUseOfPacketRelay ) = 0;
	virtual SNetSocket_t CreateConnectionSocket( SteamIPAddress_t nIP, uint16 nPort, int nTimeoutSec ) = 0;

	 
	 
	 
	virtual bool DestroySocket( SNetSocket_t hSocket, bool bNotifyRemoteEnd ) = 0;
	 
	virtual bool DestroyListenSocket( SNetListenSocket_t hSocket, bool bNotifyRemoteEnd ) = 0;

	 
	 
	 
	 
	 
	virtual bool SendDataOnSocket( SNetSocket_t hSocket, void *pubData, uint32 cubData, bool bReliable ) = 0;

	 
	 
	 
	virtual bool IsDataAvailableOnSocket( SNetSocket_t hSocket, uint32 *pcubMsgSize ) = 0; 

	 
	 
	 
	 
	virtual bool RetrieveDataFromSocket( SNetSocket_t hSocket, void *pubDest, uint32 cubDest, uint32 *pcubMsgSize ) = 0; 

	 
	 
	 
	 
	virtual bool IsDataAvailable( SNetListenSocket_t hListenSocket, uint32 *pcubMsgSize, SNetSocket_t *phSocket ) = 0;

	 
	 
	 
	 
	 
	 
	virtual bool RetrieveData( SNetListenSocket_t hListenSocket, void *pubDest, uint32 cubDest, uint32 *pcubMsgSize, SNetSocket_t *phSocket ) = 0;

	 
	virtual bool GetSocketInfo( SNetSocket_t hSocket, CSteamID *pSteamIDRemote, int *peSocketStatus, SteamIPAddress_t *punIPRemote, uint16 *punPortRemote ) = 0;

	 
	 
	virtual bool GetListenSocketInfo( SNetListenSocket_t hListenSocket, SteamIPAddress_t *pnIP, uint16 *pnPort ) = 0;

	 
	virtual ESNetSocketConnectionType GetSocketConnectionType( SNetSocket_t hSocket ) = 0;

	 
	virtual int GetMaxPacketSize( SNetSocket_t hSocket ) = 0;
};
#define STEAMNETWORKING_INTERFACE_VERSION "SteamNetworking006"

 
inline ISteamNetworking *SteamNetworking();
STEAM_DEFINE_USER_INTERFACE_ACCESSOR( ISteamNetworking *, SteamNetworking, STEAMNETWORKING_INTERFACE_VERSION );

 
inline ISteamNetworking *SteamGameServerNetworking();
STEAM_DEFINE_GAMESERVER_INTERFACE_ACCESSOR( ISteamNetworking *, SteamGameServerNetworking, STEAMNETWORKING_INTERFACE_VERSION );

 
#if defined( VALVE_CALLBACK_PACK_SMALL )
#pragma pack( push, 4 )
#elif defined( VALVE_CALLBACK_PACK_LARGE )
#pragma pack( push, 8 )
#else
#error Steam_API_Common.h should define VALVE_CALLBACK_PACK_xxx
#endif 

 
 
struct P2PSessionRequest_t
{ 
	enum { k_iCallback = k_iSteamNetworkingCallbacks + 2 };
	CSteamID m_steamIDRemote;			 
};


 
 
 
struct P2PSessionConnectFail_t
{ 
	enum { k_iCallback = k_iSteamNetworkingCallbacks + 3 };
	CSteamID m_steamIDRemote;			 
	uint8 m_eP2PSessionError;			 
};


 
 
struct SocketStatusCallback_t
{ 
	enum { k_iCallback = k_iSteamNetworkingCallbacks + 1 };
	SNetSocket_t m_hSocket;				 
	SNetListenSocket_t m_hListenSocket;	 
	CSteamID m_steamIDRemote;			 
	int m_eSNetSocketState;				 
};

#pragma pack( pop )

#endif  
