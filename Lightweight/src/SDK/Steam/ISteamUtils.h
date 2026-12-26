//====== Copyright � 1996-2008, Valve Corporation, All rights reserved. =======
 
 
 
 

#ifndef ISTEAMUTILS_H
#define ISTEAMUTILS_H

#include "Steam_API_Common.h"


 
enum ESteamAPICallFailure
{
	k_ESteamAPICallFailureNone = -1,			 
	k_ESteamAPICallFailureSteamGone = 0,		 
	k_ESteamAPICallFailureNetworkFailure = 1,	 
	 
	 
	k_ESteamAPICallFailureInvalidHandle = 2,	 
	k_ESteamAPICallFailureMismatchedCallback = 3, 
};


 
enum EGamepadTextInputMode
{
	k_EGamepadTextInputModeNormal = 0,
	k_EGamepadTextInputModePassword = 1
};


 
enum EGamepadTextInputLineMode
{
	k_EGamepadTextInputLineModeSingleLine = 0,
	k_EGamepadTextInputLineModeMultipleLines = 1
};

enum EFloatingGamepadTextInputMode
{
	k_EFloatingGamepadTextInputModeModeSingleLine = 0,		 
	k_EFloatingGamepadTextInputModeModeMultipleLines = 1,	 
	k_EFloatingGamepadTextInputModeModeEmail = 2,			 
	k_EFloatingGamepadTextInputModeModeNumeric = 3,			 

};

 
enum ETextFilteringContext
{
	k_ETextFilteringContextUnknown = 0,	 
	k_ETextFilteringContextGameContent = 1,	 
	k_ETextFilteringContextChat = 2,	 
	k_ETextFilteringContextName = 3,	 
};


 
 
 
class ISteamUtils
{
public:
	 
	virtual uint32 GetSecondsSinceAppActive() = 0;
	virtual uint32 GetSecondsSinceComputerActive() = 0;

	 
	virtual EUniverse GetConnectedUniverse() = 0;

	 
	virtual uint32 GetServerRealTime() = 0;

	 
	 
	virtual const char *GetIPCountry() = 0;

	 
	virtual bool GetImageSize( int iImage, uint32 *pnWidth, uint32 *pnHeight ) = 0;

	 
	 
	 
	virtual bool GetImageRGBA( int iImage, uint8 *pubDest, int nDestBufferSize ) = 0;

	 
	STEAM_PRIVATE_API( virtual bool GetCSERIPPort( uint32 *unIP, uint16 *usPort ) = 0; )

	 
	virtual uint8 GetCurrentBatteryPower() = 0;

	 
	virtual uint32 GetAppID() = 0;

	 
	 
	virtual void SetOverlayNotificationPosition( ENotificationPosition eNotificationPosition ) = 0;

	 
	 
	virtual bool IsAPICallCompleted( SteamAPICall_t hSteamAPICall, bool *pbFailed ) = 0;
	virtual ESteamAPICallFailure GetAPICallFailureReason( SteamAPICall_t hSteamAPICall ) = 0;
	virtual bool GetAPICallResult( SteamAPICall_t hSteamAPICall, void *pCallback, int cubCallback, int iCallbackExpected, bool *pbFailed ) = 0;

	 
	STEAM_PRIVATE_API( virtual void RunFrame() = 0; )

	 
	 
	 
	 
	virtual uint32 GetIPCCallCount() = 0;

	 
	 
	 
	 
	virtual void SetWarningMessageHook( SteamAPIWarningMessageHook_t pFunction ) = 0;

	 
	 
	virtual bool IsOverlayEnabled() = 0;

	 
	 
	 
	 
	 
	 
	 
	 
	 
	virtual bool BOverlayNeedsPresent() = 0;

	 
	 
	 
	 
	 
	 
	 
	 
	STEAM_CALL_RESULT( CheckFileSignature_t )
	virtual SteamAPICall_t CheckFileSignature( const char *szFileName ) = 0;

	 
	virtual bool ShowGamepadTextInput( EGamepadTextInputMode eInputMode, EGamepadTextInputLineMode eLineInputMode, const char *pchDescription, uint32 unCharMax, const char *pchExistingText ) = 0;

	 
	virtual uint32 GetEnteredGamepadTextLength() = 0;
	virtual bool GetEnteredGamepadTextInput( char *pchText, uint32 cchText ) = 0;

	 
	virtual const char *GetSteamUILanguage() = 0;

	 
	virtual bool IsSteamRunningInVR() = 0;
	
	 
	virtual void SetOverlayNotificationInset( int nHorizontalInset, int nVerticalInset ) = 0;

	 
	 
	 
	virtual bool IsSteamInBigPictureMode() = 0;

	 
	virtual void StartVRDashboard() = 0;

	 
	virtual bool IsVRHeadsetStreamingEnabled() = 0;

	 
	 
	 
	 
	 
	virtual void SetVRHeadsetStreamingEnabled( bool bEnabled ) = 0;

	 
	virtual bool IsSteamChinaLauncher() = 0;

	 
	 
	 
	 
	 
	 
	virtual bool InitFilterText( uint32 unFilterOptions = 0 ) = 0;

	 
	 
	 
	 
	 
	 
	 
	virtual int FilterText( ETextFilteringContext eContext, CSteamID sourceSteamID, const char *pchInputMessage, char *pchOutFilteredText, uint32 nByteSizeOutFilteredText ) = 0;

	 
	 
	virtual ESteamIPv6ConnectivityState GetIPv6ConnectivityState( ESteamIPv6ConnectivityProtocol eProtocol ) = 0;

	 
	virtual bool IsSteamRunningOnSteamDeck() = 0;

	 
	 
	virtual bool ShowFloatingGamepadTextInput( EFloatingGamepadTextInputMode eKeyboardMode, int nTextFieldXPosition, int nTextFieldYPosition, int nTextFieldWidth, int nTextFieldHeight ) = 0;

	 
	virtual void SetGameLauncherMode( bool bLauncherMode ) = 0;

	 
	virtual bool DismissFloatingGamepadTextInput() = 0;
};

#define STEAMUTILS_INTERFACE_VERSION "SteamUtils010"

 
inline ISteamUtils *SteamUtils();
STEAM_DEFINE_INTERFACE_ACCESSOR( ISteamUtils *, SteamUtils, SteamInternal_FindOrCreateUserInterface( 0, STEAMUTILS_INTERFACE_VERSION ), "user", STEAMUTILS_INTERFACE_VERSION );

 
inline ISteamUtils *SteamGameServerUtils();
STEAM_DEFINE_INTERFACE_ACCESSOR( ISteamUtils *, SteamGameServerUtils, SteamInternal_FindOrCreateGameServerInterface( 0, STEAMUTILS_INTERFACE_VERSION ), "gameserver", STEAMUTILS_INTERFACE_VERSION );

 
#if defined( VALVE_CALLBACK_PACK_SMALL )
#pragma pack( push, 4 )
#elif defined( VALVE_CALLBACK_PACK_LARGE )
#pragma pack( push, 8 )
#else
#error Steam_API_Common.h should define VALVE_CALLBACK_PACK_xxx
#endif 

 
 
 
struct IPCountry_t
{
	enum { k_iCallback = k_iSteamUtilsCallbacks + 1 };
};


 
 
 
struct LowBatteryPower_t
{
	enum { k_iCallback = k_iSteamUtilsCallbacks + 2 };
	uint8 m_nMinutesBatteryLeft;
};


 
 
 
struct SteamAPICallCompleted_t
{
	enum { k_iCallback = k_iSteamUtilsCallbacks + 3 };
	SteamAPICall_t m_hAsyncCall;
	int m_iCallback;
	uint32 m_cubParam;
};


 
 
 
struct SteamShutdown_t
{
	enum { k_iCallback = k_iSteamUtilsCallbacks + 4 };
};

 
 
 
enum ECheckFileSignature
{
	k_ECheckFileSignatureInvalidSignature = 0,
	k_ECheckFileSignatureValidSignature = 1,
	k_ECheckFileSignatureFileNotFound = 2,
	k_ECheckFileSignatureNoSignaturesFoundForThisApp = 3,
	k_ECheckFileSignatureNoSignaturesFoundForThisFile = 4,
};

 
 
 
struct CheckFileSignature_t
{
	enum { k_iCallback = k_iSteamUtilsCallbacks + 5 };
	ECheckFileSignature m_eCheckFileSignature;
};


 


 
 
 
struct GamepadTextInputDismissed_t
{
	enum { k_iCallback = k_iSteamUtilsCallbacks + 14 };
	bool m_bSubmitted;										 
	uint32 m_unSubmittedText;
	AppId_t m_unAppID;
};

 

STEAM_CALLBACK_BEGIN( AppResumingFromSuspend_t, k_iSteamUtilsCallbacks + 36 )
STEAM_CALLBACK_END(0)

 

 
 
 
struct FloatingGamepadTextInputDismissed_t
{
	enum { k_iCallback = k_iSteamUtilsCallbacks + 38 };
};

 
 
 
struct FilterTextDictionaryChanged_t
{
	enum { k_iCallback = k_iSteamUtilsCallbacks + 39 };
	int m_eLanguage;	 
};

#pragma pack( pop )

#endif  
