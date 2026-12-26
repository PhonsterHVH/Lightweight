//====== Copyright © 1996-2008, Valve Corporation, All rights reserved. =======
 
 
 
 

#ifndef ISTEAMAPPLIST_H
#define ISTEAMAPPLIST_H
#ifdef _WIN32
#pragma once
#endif

#include "Steam_API_Common.h"

 
 
 
 
 
 
class ISteamAppList
{
public:
	virtual uint32 GetNumInstalledApps() = 0;
	virtual uint32 GetInstalledApps(AppId_t* pvecAppID, uint32 unMaxAppIDs) = 0;

	virtual int  GetAppName(AppId_t nAppID, STEAM_OUT_STRING() char* pchName, int cchNameMax) = 0;  
	virtual int  GetAppInstallDir(AppId_t nAppID, char* pchDirectory, int cchNameMax) = 0;  

	virtual int GetAppBuildId(AppId_t nAppID) = 0;  
};

#define STEAMAPPLIST_INTERFACE_VERSION "STEAMAPPLIST_INTERFACE_VERSION001"

 
inline ISteamAppList* SteamAppList();
STEAM_DEFINE_USER_INTERFACE_ACCESSOR(ISteamAppList*, SteamAppList, STEAMAPPLIST_INTERFACE_VERSION);

 
#if defined( VALVE_CALLBACK_PACK_SMALL )
#pragma pack( push, 4 )
#elif defined( VALVE_CALLBACK_PACK_LARGE )
#pragma pack( push, 8 )
#else
#error Steam_API_Common.h should define VALVE_CALLBACK_PACK_xxx
#endif 


 
 
 
STEAM_CALLBACK_BEGIN(SteamAppInstalled_t, k_iSteamAppListCallbacks + 1)
STEAM_CALLBACK_MEMBER(0, AppId_t, m_nAppID)			 
STEAM_CALLBACK_MEMBER(1, int, m_iInstallFolderIndex)  
STEAM_CALLBACK_END(2)


 
 
 
STEAM_CALLBACK_BEGIN(SteamAppUninstalled_t, k_iSteamAppListCallbacks + 2)
STEAM_CALLBACK_MEMBER(0, AppId_t, m_nAppID)			 
STEAM_CALLBACK_MEMBER(1, int, m_iInstallFolderIndex)  
STEAM_CALLBACK_END(2)


#pragma pack( pop )
#endif  
