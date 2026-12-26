//====== Copyright ©, Valve Corporation, All rights reserved. =======
 
 
 
 

#ifndef ISTEAMGAMECOORDINATOR
#define ISTEAMGAMECOORDINATOR
#ifdef _WIN32
#pragma once
#endif

#include "Steam_API_Common.h"


 
enum EGCResults
{
	k_EGCResultOK = 0,
	k_EGCResultNoMessage = 1,			 
	k_EGCResultBufferTooSmall = 2,		 
	k_EGCResultNotLoggedOn = 3,			 
	k_EGCResultInvalidMessage = 4,		 
};


 
 
 
 
class ISteamGameCoordinator
{
public:

	 
	virtual EGCResults SendMessage( uint32 unMsgType, const void *pubData, uint32 cubData ) = 0;

	 
	virtual bool IsMessageAvailable( uint32 *pcubMsgSize ) = 0; 

	 
	 
	 
	 
	virtual EGCResults RetrieveMessage( uint32 *punMsgType, void *pubDest, uint32 cubDest, uint32 *pcubMsgSize ) = 0; 

};
#define STEAMGAMECOORDINATOR_INTERFACE_VERSION "SteamGameCoordinator001"

 
#if defined( VALVE_CALLBACK_PACK_SMALL )
#pragma pack( push, 4 )
#elif defined( VALVE_CALLBACK_PACK_LARGE )
#pragma pack( push, 8 )
#else
#error Steam_API_Common.h should define VALVE_CALLBACK_PACK_xxx
#endif 

 
struct GCMessageAvailable_t
{
	enum { k_iCallback = k_iSteamGameCoordinatorCallbacks + 1 };
	uint32 m_nMessageSize;
};

 
struct GCMessageFailed_t
{
	enum { k_iCallback = k_iSteamGameCoordinatorCallbacks + 2 };
};

#pragma pack( pop )

#endif  
