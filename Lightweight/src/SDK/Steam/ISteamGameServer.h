//====== Copyright (c) 1996-2008, Valve Corporation, All rights reserved. =======
 
 
 
 

#ifndef ISTEAMGAMESERVER_H
#define ISTEAMGAMESERVER_H
#ifdef _WIN32
#pragma once
#endif

#include "Steam_API_Common.h"

 
 
 
class ISteamGameServer
{
public:

 
 
 
 

	 
	STEAM_PRIVATE_API( virtual bool InitGameServer( uint32 unIP, uint16 usGamePort, uint16 usQueryPort, uint32 unFlags, AppId_t nGameAppId, const char *pchVersionString ) = 0; )

	 
	 
	virtual void SetProduct( const char *pszProduct ) = 0;

	 
	 
	virtual void SetGameDescription( const char *pszGameDescription ) = 0;

	 
	 
	 
	 
	virtual void SetModDir( const char *pszModDir ) = 0;

	 
	virtual void SetDedicatedServer( bool bDedicated ) = 0;

 
 
 

	 
	 
	 
	 
	 
	 
	virtual void LogOn( const char *pszToken ) = 0;

	 
	 
	 
	 
	virtual void LogOnAnonymous() = 0;

	 
	virtual void LogOff() = 0;
	
	 
	virtual bool BLoggedOn() = 0;
	virtual bool BSecure() = 0; 
	virtual CSteamID GetSteamID() = 0;

	 
	 
	virtual bool WasRestartRequested() = 0;

 
 
 

	 
	virtual void SetMaxPlayerCount( int cPlayersMax ) = 0;

	 
	virtual void SetBotPlayerCount( int cBotplayers ) = 0;

	 
	 
	 
	virtual void SetServerName( const char *pszServerName ) = 0;

	 
	 
	 
	virtual void SetMapName( const char *pszMapName ) = 0;

	 
	virtual void SetPasswordProtected( bool bPasswordProtected ) = 0;

	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	virtual void SetSpectatorPort( uint16 unSpectatorPort ) = 0;

	 
	 
	 
	virtual void SetSpectatorServerName( const char *pszSpectatorServerName ) = 0;

	 
	virtual void ClearAllKeyValues() = 0;
	
	 
	virtual void SetKeyValue( const char *pKey, const char *pValue ) = 0;

	 
	 
	 
	 
	virtual void SetGameTags( const char *pchGameTags ) = 0;

	 
	 
	 
	 
	virtual void SetGameData( const char *pchGameData ) = 0;

	 
	virtual void SetRegion( const char *pszRegion ) = 0;

	 
	 
	 
	 
	 
	 
	 
	 
	virtual void SetAdvertiseServerActive( bool bActive ) = 0;

 
 
 

	 
	 
	 
	 
	virtual HAuthTicket GetAuthSessionTicket( void *pTicket, int cbMaxTicket, uint32 *pcbTicket, const SteamNetworkingIdentity *pSnid ) = 0;

	 
	 
	virtual EBeginAuthSessionResult BeginAuthSession( const void *pAuthTicket, int cbAuthTicket, CSteamID steamID ) = 0;

	 
	virtual void EndAuthSession( CSteamID steamID ) = 0;

	 
	virtual void CancelAuthTicket( HAuthTicket hAuthTicket ) = 0;

	 
	 
	virtual EUserHasLicenseForAppResult UserHasLicenseForApp( CSteamID steamID, AppId_t appID ) = 0;

	 
	 
	virtual bool RequestUserGroupStatus( CSteamID steamIDUser, CSteamID steamIDGroup ) = 0;


	 
	 
	virtual void GetGameplayStats( ) = 0;
	STEAM_CALL_RESULT( GSReputation_t )
	virtual SteamAPICall_t GetServerReputation() = 0;

	 
	 
	 
	virtual SteamIPAddress_t GetPublicIP() = 0;

 
 
 

	 
	 
	 
	 
	 
	
	 
	 
	virtual bool HandleIncomingPacket( const void *pData, int cbData, uint32 srcIP, uint16 srcPort ) = 0;

	 
	 
	 
	 
	virtual int GetNextOutgoingPacket( void *pOut, int cbMaxOut, uint32 *pNetAdr, uint16 *pPort ) = 0;

 
 
 

	 
	STEAM_CALL_RESULT( AssociateWithClanResult_t )
	virtual SteamAPICall_t AssociateWithClan( CSteamID steamIDClan ) = 0;
	
	 
	STEAM_CALL_RESULT( ComputeNewPlayerCompatibilityResult_t )
	virtual SteamAPICall_t ComputeNewPlayerCompatibility( CSteamID steamIDNewPlayer ) = 0;




	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	virtual bool SendUserConnectAndAuthenticate_DEPRECATED( uint32 unIPClient, const void *pvAuthBlob, uint32 cubAuthBlobSize, CSteamID *pSteamIDUser ) = 0;

	 
	 
	 
	 
	virtual CSteamID CreateUnauthenticatedUserConnection() = 0;

	 
	 
	 
	 
	 
	 
	virtual void SendUserDisconnect_DEPRECATED( CSteamID steamIDUser ) = 0;

	 
	 
	 
	 
	 
	virtual bool BUpdateUserData( CSteamID steamIDUser, const char *pchPlayerName, uint32 uScore ) = 0;

 
 
 

	STEAM_PRIVATE_API(
		virtual void SetMasterServerHeartbeatInterval_DEPRECATED( int iHeartbeatInterval ) = 0;
		virtual void ForceMasterServerHeartbeat_DEPRECATED() = 0;
	)
};

#define STEAMGAMESERVER_INTERFACE_VERSION "SteamGameServer015"

 
inline ISteamGameServer *SteamGameServer();
STEAM_DEFINE_GAMESERVER_INTERFACE_ACCESSOR( ISteamGameServer *, SteamGameServer, STEAMGAMESERVER_INTERFACE_VERSION );

 
#if defined( VALVE_CALLBACK_PACK_SMALL )
#pragma pack( push, 4 )
#elif defined( VALVE_CALLBACK_PACK_LARGE )
#pragma pack( push, 8 )
#else
#error Steam_API_Common.h should define VALVE_CALLBACK_PACK_xxx
#endif 


 
struct GSClientApprove_t
{
	enum { k_iCallback = k_iSteamGameServerCallbacks + 1 };
	CSteamID m_SteamID;			 
	CSteamID m_OwnerSteamID;	 
};


 
struct GSClientDeny_t
{
	enum { k_iCallback = k_iSteamGameServerCallbacks + 2 };
	CSteamID m_SteamID;
	EDenyReason m_eDenyReason;
	char m_rgchOptionalText[128];
};


 
struct GSClientKick_t
{
	enum { k_iCallback = k_iSteamGameServerCallbacks + 3 };
	CSteamID m_SteamID;
	EDenyReason m_eDenyReason;
};

 
 


 
struct GSClientAchievementStatus_t
{
	enum { k_iCallback = k_iSteamGameServerCallbacks + 6 };
	uint64 m_SteamID;
	char m_pchAchievement[128];
	bool m_bUnlocked;
};

 
 
struct GSPolicyResponse_t
{
	enum { k_iCallback = k_iSteamUserCallbacks + 15 };
	uint8 m_bSecure;
};

 
struct GSGameplayStats_t
{
	enum { k_iCallback = k_iSteamGameServerCallbacks + 7 };
	EResult m_eResult;					 
	int32	m_nRank;					 
	uint32	m_unTotalConnects;			 
	uint32	m_unTotalMinutesPlayed;		 
};

 
struct GSClientGroupStatus_t
{
	enum { k_iCallback = k_iSteamGameServerCallbacks + 8 };
	CSteamID m_SteamIDUser;
	CSteamID m_SteamIDGroup;
	bool m_bMember;
	bool m_bOfficer;
};

 
struct GSReputation_t
{
	enum { k_iCallback = k_iSteamGameServerCallbacks + 9 };
	EResult	m_eResult;				 
	uint32	m_unReputationScore;	 
	bool	m_bBanned;				 
									 

	 
	 
	 
	 

	uint32	m_unBannedIP;		 
	uint16	m_usBannedPort;		 
	uint64	m_ulBannedGameID;	 
	uint32	m_unBanExpires;		 
};

 
struct AssociateWithClanResult_t
{
	enum { k_iCallback = k_iSteamGameServerCallbacks + 10 };
	EResult	m_eResult;				 
};

 
struct ComputeNewPlayerCompatibilityResult_t
{
	enum { k_iCallback = k_iSteamGameServerCallbacks + 11 };
	EResult	m_eResult;				 
	int m_cPlayersThatDontLikeCandidate;
	int m_cPlayersThatCandidateDoesntLike;
	int m_cClanPlayersThatDontLikeCandidate;
	CSteamID m_SteamIDCandidate;
};


#pragma pack( pop )

#endif  
