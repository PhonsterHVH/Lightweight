//====== Copyright 1996-2013, Valve Corporation, All rights reserved. =======
 
 
 
 

#ifndef ISTEAMHTMLSURFACE_H
#define ISTEAMHTMLSURFACE_H
#ifdef _WIN32
#pragma once
#endif

#include "Steam_API_Common.h"

typedef uint32 HHTMLBrowser;
const uint32 INVALID_HTMLBROWSER = 0;

 
 
 
class ISteamHTMLSurface
{
public:
	virtual ~ISteamHTMLSurface() {}

	 
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;

	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	STEAM_CALL_RESULT( HTML_BrowserReady_t )
	virtual SteamAPICall_t CreateBrowser( const char *pchUserAgent, const char *pchUserCSS ) = 0;

	 
	virtual void RemoveBrowser( HHTMLBrowser unBrowserHandle ) = 0;

	 
	virtual void LoadURL( HHTMLBrowser unBrowserHandle, const char *pchURL, const char *pchPostData ) = 0;

	 
	virtual void SetSize( HHTMLBrowser unBrowserHandle, uint32 unWidth, uint32 unHeight ) = 0;

	 
	virtual void StopLoad( HHTMLBrowser unBrowserHandle ) = 0;
	 
	virtual void Reload( HHTMLBrowser unBrowserHandle ) = 0;
	 
	virtual void GoBack( HHTMLBrowser unBrowserHandle ) = 0;
	 
	virtual void GoForward( HHTMLBrowser unBrowserHandle ) = 0;

	 
	virtual void AddHeader( HHTMLBrowser unBrowserHandle, const char *pchKey, const char *pchValue ) = 0;
	 
	virtual void ExecuteJavascript( HHTMLBrowser unBrowserHandle, const char *pchScript ) = 0;

	enum EHTMLMouseButton
	{
		eHTMLMouseButton_Left = 0,
		eHTMLMouseButton_Right = 1,
		eHTMLMouseButton_Middle = 2,
	};

	 
	virtual void MouseUp( HHTMLBrowser unBrowserHandle, EHTMLMouseButton eMouseButton ) = 0;
	virtual void MouseDown( HHTMLBrowser unBrowserHandle, EHTMLMouseButton eMouseButton ) = 0;
	virtual void MouseDoubleClick( HHTMLBrowser unBrowserHandle, EHTMLMouseButton eMouseButton ) = 0;
	 
	virtual void MouseMove( HHTMLBrowser unBrowserHandle, int x, int y ) = 0;
	 
	virtual void MouseWheel( HHTMLBrowser unBrowserHandle, int32 nDelta ) = 0;

	enum EMouseCursor
	{
		dc_user = 0,
		dc_none,
		dc_arrow,
		dc_ibeam,
		dc_hourglass,
		dc_waitarrow,
		dc_crosshair,
		dc_up,
		dc_sizenw,
		dc_sizese,
		dc_sizene,
		dc_sizesw,
		dc_sizew,
		dc_sizee,
		dc_sizen,
		dc_sizes,
		dc_sizewe,
		dc_sizens,
		dc_sizeall,
		dc_no,
		dc_hand,
		dc_blank,  
		dc_middle_pan,
		dc_north_pan,
		dc_north_east_pan,
		dc_east_pan,
		dc_south_east_pan,
		dc_south_pan,
		dc_south_west_pan,
		dc_west_pan,
		dc_north_west_pan,
		dc_alias,
		dc_cell,
		dc_colresize,
		dc_copycur,
		dc_verticaltext,
		dc_rowresize,
		dc_zoomin,
		dc_zoomout,
		dc_help,
		dc_custom,

		dc_last,  
	};

	enum EHTMLKeyModifiers
	{
		k_eHTMLKeyModifier_None = 0,
		k_eHTMLKeyModifier_AltDown = 1 << 0,
		k_eHTMLKeyModifier_CtrlDown = 1 << 1,
		k_eHTMLKeyModifier_ShiftDown = 1 << 2,
	};

	 
	 
	virtual void KeyDown( HHTMLBrowser unBrowserHandle, uint32 nNativeKeyCode, EHTMLKeyModifiers eHTMLKeyModifiers, bool bIsSystemKey = false ) = 0;
	virtual void KeyUp( HHTMLBrowser unBrowserHandle, uint32 nNativeKeyCode, EHTMLKeyModifiers eHTMLKeyModifiers ) = 0;
	 
	virtual void KeyChar( HHTMLBrowser unBrowserHandle, uint32 cUnicodeChar, EHTMLKeyModifiers eHTMLKeyModifiers ) = 0;

	 
	virtual void SetHorizontalScroll( HHTMLBrowser unBrowserHandle, uint32 nAbsolutePixelScroll ) = 0;
	virtual void SetVerticalScroll( HHTMLBrowser unBrowserHandle, uint32 nAbsolutePixelScroll ) = 0;

	 
	virtual void SetKeyFocus( HHTMLBrowser unBrowserHandle, bool bHasKeyFocus ) = 0;

	 
	virtual void ViewSource( HHTMLBrowser unBrowserHandle ) = 0;
	 
	virtual void CopyToClipboard( HHTMLBrowser unBrowserHandle ) = 0;
	 
	virtual void PasteFromClipboard( HHTMLBrowser unBrowserHandle ) = 0;

	 
	virtual void Find( HHTMLBrowser unBrowserHandle, const char *pchSearchStr, bool bCurrentlyInFind, bool bReverse ) = 0;
	 
	virtual void StopFind( HHTMLBrowser unBrowserHandle ) = 0;

	 
	virtual void GetLinkAtPosition(  HHTMLBrowser unBrowserHandle, int x, int y ) = 0;

	 
	virtual void SetCookie( const char *pchHostname, const char *pchKey, const char *pchValue, const char *pchPath = "/", RTime32 nExpires = 0, bool bSecure = false, bool bHTTPOnly = false ) = 0;

	 
	virtual void SetPageScaleFactor( HHTMLBrowser unBrowserHandle, float flZoom, int nPointX, int nPointY ) = 0;

	 
	 
	 
	 
	virtual void SetBackgroundMode( HHTMLBrowser unBrowserHandle, bool bBackgroundMode ) = 0;

	 
	 
	virtual void SetDPIScalingFactor( HHTMLBrowser unBrowserHandle, float flDPIScaling ) = 0;

	 
	virtual void OpenDeveloperTools( HHTMLBrowser unBrowserHandle ) = 0;

	 
	 
	 
	 

	 
	 
	 
	 
	virtual void AllowStartRequest( HHTMLBrowser unBrowserHandle, bool bAllowed ) = 0;

	 
	 
	virtual void JSDialogResponse( HHTMLBrowser unBrowserHandle, bool bResult ) = 0;

	 
	virtual void FileLoadDialogResponse( HHTMLBrowser unBrowserHandle, const char **pchSelectedFiles ) = 0;
};

#define STEAMHTMLSURFACE_INTERFACE_VERSION "STEAMHTMLSURFACE_INTERFACE_VERSION_005"

 
inline ISteamHTMLSurface *SteamHTMLSurface();
STEAM_DEFINE_USER_INTERFACE_ACCESSOR( ISteamHTMLSurface *, SteamHTMLSurface, STEAMHTMLSURFACE_INTERFACE_VERSION );

 
#if defined( VALVE_CALLBACK_PACK_SMALL )
#pragma pack( push, 4 )
#elif defined( VALVE_CALLBACK_PACK_LARGE )
#pragma pack( push, 8 )
#else
#error Steam_API_Common.h should define VALVE_CALLBACK_PACK_xxx
#endif 


 
 
 
STEAM_CALLBACK_BEGIN( HTML_BrowserReady_t, k_iSteamHTMLSurfaceCallbacks + 1 )
STEAM_CALLBACK_MEMBER( 0, HHTMLBrowser, unBrowserHandle )  
STEAM_CALLBACK_END(1)


 
 
 
STEAM_CALLBACK_BEGIN(HTML_NeedsPaint_t, k_iSteamHTMLSurfaceCallbacks + 2)
STEAM_CALLBACK_MEMBER(0, HHTMLBrowser, unBrowserHandle)  
STEAM_CALLBACK_MEMBER(1, const char *, pBGRA )  
STEAM_CALLBACK_MEMBER(2, uint32, unWide)  
STEAM_CALLBACK_MEMBER(3, uint32, unTall)  
STEAM_CALLBACK_MEMBER(4, uint32, unUpdateX)  
STEAM_CALLBACK_MEMBER(5, uint32, unUpdateY)  
STEAM_CALLBACK_MEMBER(6, uint32, unUpdateWide)  
STEAM_CALLBACK_MEMBER(7, uint32, unUpdateTall)  
STEAM_CALLBACK_MEMBER(8, uint32, unScrollX)  
STEAM_CALLBACK_MEMBER(9, uint32, unScrollY)  
STEAM_CALLBACK_MEMBER(10, float, flPageScale)  
STEAM_CALLBACK_MEMBER(11, uint32, unPageSerial)  
STEAM_CALLBACK_END(12)


 
 
 
 
STEAM_CALLBACK_BEGIN(HTML_StartRequest_t, k_iSteamHTMLSurfaceCallbacks + 3)
STEAM_CALLBACK_MEMBER(0, HHTMLBrowser, unBrowserHandle)  
STEAM_CALLBACK_MEMBER(1, const char *, pchURL)  
STEAM_CALLBACK_MEMBER(2, const char *, pchTarget)  
STEAM_CALLBACK_MEMBER(3, const char *, pchPostData )  
STEAM_CALLBACK_MEMBER(4, bool, bIsRedirect)  
STEAM_CALLBACK_END(5)


 
 
 
STEAM_CALLBACK_BEGIN(HTML_CloseBrowser_t, k_iSteamHTMLSurfaceCallbacks + 4)
STEAM_CALLBACK_MEMBER(0, HHTMLBrowser, unBrowserHandle)  
STEAM_CALLBACK_END(1)


 
 
 
STEAM_CALLBACK_BEGIN( HTML_URLChanged_t, k_iSteamHTMLSurfaceCallbacks + 5 )
STEAM_CALLBACK_MEMBER( 0, HHTMLBrowser, unBrowserHandle )  
STEAM_CALLBACK_MEMBER( 1, const char *, pchURL )  
STEAM_CALLBACK_MEMBER( 2, const char *, pchPostData )  
STEAM_CALLBACK_MEMBER( 3, bool, bIsRedirect )  
STEAM_CALLBACK_MEMBER( 4, const char *, pchPageTitle )  
STEAM_CALLBACK_MEMBER( 5, bool, bNewNavigation )  
STEAM_CALLBACK_END(6)


 
 
 
STEAM_CALLBACK_BEGIN( HTML_FinishedRequest_t, k_iSteamHTMLSurfaceCallbacks + 6 )
STEAM_CALLBACK_MEMBER( 0, HHTMLBrowser, unBrowserHandle )  
STEAM_CALLBACK_MEMBER( 1, const char *, pchURL )  
STEAM_CALLBACK_MEMBER( 2, const char *, pchPageTitle )  
STEAM_CALLBACK_END(3)


 
 
 
STEAM_CALLBACK_BEGIN( HTML_OpenLinkInNewTab_t, k_iSteamHTMLSurfaceCallbacks + 7 )
STEAM_CALLBACK_MEMBER( 0, HHTMLBrowser, unBrowserHandle )  
STEAM_CALLBACK_MEMBER( 1, const char *, pchURL )  
STEAM_CALLBACK_END(2)


 
 
 
STEAM_CALLBACK_BEGIN( HTML_ChangedTitle_t, k_iSteamHTMLSurfaceCallbacks + 8 )
STEAM_CALLBACK_MEMBER( 0, HHTMLBrowser, unBrowserHandle )  
STEAM_CALLBACK_MEMBER( 1, const char *, pchTitle )  
STEAM_CALLBACK_END(2)


 
 
 
STEAM_CALLBACK_BEGIN( HTML_SearchResults_t, k_iSteamHTMLSurfaceCallbacks + 9 )
STEAM_CALLBACK_MEMBER( 0, HHTMLBrowser, unBrowserHandle )  
STEAM_CALLBACK_MEMBER( 1, uint32, unResults )  
STEAM_CALLBACK_MEMBER( 2, uint32, unCurrentMatch )  
STEAM_CALLBACK_END(3)


 
 
 
STEAM_CALLBACK_BEGIN( HTML_CanGoBackAndForward_t, k_iSteamHTMLSurfaceCallbacks + 10 )
STEAM_CALLBACK_MEMBER( 0, HHTMLBrowser, unBrowserHandle )  
STEAM_CALLBACK_MEMBER( 1, bool, bCanGoBack )  
STEAM_CALLBACK_MEMBER( 2, bool, bCanGoForward )  
STEAM_CALLBACK_END(3)


 
 
 
STEAM_CALLBACK_BEGIN( HTML_HorizontalScroll_t, k_iSteamHTMLSurfaceCallbacks + 11 )
STEAM_CALLBACK_MEMBER( 0, HHTMLBrowser, unBrowserHandle )  
STEAM_CALLBACK_MEMBER( 1, uint32, unScrollMax )  
STEAM_CALLBACK_MEMBER( 2, uint32, unScrollCurrent )  
STEAM_CALLBACK_MEMBER( 3, float, flPageScale )  
STEAM_CALLBACK_MEMBER( 4, bool , bVisible )  
STEAM_CALLBACK_MEMBER( 5, uint32, unPageSize )  
STEAM_CALLBACK_END(6)


 
 
 
STEAM_CALLBACK_BEGIN( HTML_VerticalScroll_t, k_iSteamHTMLSurfaceCallbacks + 12 )
STEAM_CALLBACK_MEMBER( 0, HHTMLBrowser, unBrowserHandle )  
STEAM_CALLBACK_MEMBER( 1, uint32, unScrollMax )  
STEAM_CALLBACK_MEMBER( 2, uint32, unScrollCurrent )  
STEAM_CALLBACK_MEMBER( 3, float, flPageScale )  
STEAM_CALLBACK_MEMBER( 4, bool, bVisible )  
STEAM_CALLBACK_MEMBER( 5, uint32, unPageSize )  
STEAM_CALLBACK_END(6)


 
 
 
STEAM_CALLBACK_BEGIN( HTML_LinkAtPosition_t, k_iSteamHTMLSurfaceCallbacks + 13 )
STEAM_CALLBACK_MEMBER( 0, HHTMLBrowser, unBrowserHandle )  
STEAM_CALLBACK_MEMBER( 1, uint32, x )  
STEAM_CALLBACK_MEMBER( 2, uint32, y )  
STEAM_CALLBACK_MEMBER( 3, const char *, pchURL )  
STEAM_CALLBACK_MEMBER( 4, bool, bInput )  
STEAM_CALLBACK_MEMBER( 5, bool, bLiveLink )  
STEAM_CALLBACK_END(6)



 
 
 
 
STEAM_CALLBACK_BEGIN( HTML_JSAlert_t, k_iSteamHTMLSurfaceCallbacks + 14 )
STEAM_CALLBACK_MEMBER( 0, HHTMLBrowser, unBrowserHandle )  
STEAM_CALLBACK_MEMBER( 1, const char *, pchMessage )  
STEAM_CALLBACK_END(2)


 
 
 
 
STEAM_CALLBACK_BEGIN( HTML_JSConfirm_t, k_iSteamHTMLSurfaceCallbacks + 15 )
STEAM_CALLBACK_MEMBER( 0, HHTMLBrowser, unBrowserHandle )  
STEAM_CALLBACK_MEMBER( 1, const char *, pchMessage )  
STEAM_CALLBACK_END(2)


 
 
 
 
STEAM_CALLBACK_BEGIN( HTML_FileOpenDialog_t, k_iSteamHTMLSurfaceCallbacks + 16 )
STEAM_CALLBACK_MEMBER( 0, HHTMLBrowser, unBrowserHandle )  
STEAM_CALLBACK_MEMBER( 1, const char *, pchTitle )  
STEAM_CALLBACK_MEMBER( 2, const char *, pchInitialFile )  
STEAM_CALLBACK_END(3)


 
 
 
 
 
 
 
 
 
STEAM_CALLBACK_BEGIN( HTML_NewWindow_t, k_iSteamHTMLSurfaceCallbacks + 21 )
STEAM_CALLBACK_MEMBER( 0, HHTMLBrowser, unBrowserHandle )  
STEAM_CALLBACK_MEMBER( 1, const char *, pchURL )  
STEAM_CALLBACK_MEMBER( 2, uint32, unX )  
STEAM_CALLBACK_MEMBER( 3, uint32, unY )  
STEAM_CALLBACK_MEMBER( 4, uint32, unWide )  
STEAM_CALLBACK_MEMBER( 5, uint32, unTall )  
STEAM_CALLBACK_MEMBER( 6, HHTMLBrowser, unNewWindow_BrowserHandle_IGNORE )
STEAM_CALLBACK_END(7)


 
 
 
STEAM_CALLBACK_BEGIN( HTML_SetCursor_t, k_iSteamHTMLSurfaceCallbacks + 22 )
STEAM_CALLBACK_MEMBER( 0, HHTMLBrowser, unBrowserHandle )  
STEAM_CALLBACK_MEMBER( 1, uint32, eMouseCursor )  
STEAM_CALLBACK_END(2)


 
 
 
STEAM_CALLBACK_BEGIN( HTML_StatusText_t, k_iSteamHTMLSurfaceCallbacks + 23 )
STEAM_CALLBACK_MEMBER( 0, HHTMLBrowser, unBrowserHandle )  
STEAM_CALLBACK_MEMBER( 1, const char *, pchMsg )  
STEAM_CALLBACK_END(2)


 
 
 
STEAM_CALLBACK_BEGIN( HTML_ShowToolTip_t, k_iSteamHTMLSurfaceCallbacks + 24 )
STEAM_CALLBACK_MEMBER( 0, HHTMLBrowser, unBrowserHandle )  
STEAM_CALLBACK_MEMBER( 1, const char *, pchMsg )  
STEAM_CALLBACK_END(2)


 
 
 
STEAM_CALLBACK_BEGIN( HTML_UpdateToolTip_t, k_iSteamHTMLSurfaceCallbacks + 25 )
STEAM_CALLBACK_MEMBER( 0, HHTMLBrowser, unBrowserHandle )  
STEAM_CALLBACK_MEMBER( 1, const char *, pchMsg )  
STEAM_CALLBACK_END(2)


 
 
 
STEAM_CALLBACK_BEGIN( HTML_HideToolTip_t, k_iSteamHTMLSurfaceCallbacks + 26 )
STEAM_CALLBACK_MEMBER( 0, HHTMLBrowser, unBrowserHandle )  
STEAM_CALLBACK_END(1)


 
 
 
STEAM_CALLBACK_BEGIN( HTML_BrowserRestarted_t, k_iSteamHTMLSurfaceCallbacks + 27 )
STEAM_CALLBACK_MEMBER( 0, HHTMLBrowser, unBrowserHandle )  
STEAM_CALLBACK_MEMBER( 1, HHTMLBrowser, unOldBrowserHandle )  
STEAM_CALLBACK_END(2)


#pragma pack( pop )


#endif  
