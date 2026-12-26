//====== Copyright © 1996-2010, Valve Corporation, All rights reserved. =======
 
 
 
 
 

#ifndef ISTEAMPS3OVERLAYRENDERER_H
#define ISTEAMPS3OVERLAYRENDERER_H
#ifdef _WIN32
#pragma once
#endif

#include "cell/pad.h"

 
 
 
enum EOverlayGradientDirection
{
	k_EOverlayGradientHorizontal = 1,
	k_EOverlayGradientVertical = 2,
	k_EOverlayGradientNone = 3,
};

 
#define STEAM_COLOR_RED( color ) \
	(int)(((color)>>16)&0xff)

#define STEAM_COLOR_GREEN( color ) \
	(int)(((color)>>8)&0xff)

#define STEAM_COLOR_BLUE( color ) \
	(int)((color)&0xff)

#define STEAM_COLOR_ALPHA( color ) \
	(int)(((color)>>24)&0xff)


 
 
 
class ISteamPS3OverlayRenderHost
{
public:

	 

	 
	virtual void DrawTexturedRect(int x0, int y0, int x1, int y1, float u0, float v0, float u1, float v1, int32 iTextureID, DWORD colorStart, DWORD colorEnd, EOverlayGradientDirection eDirection) = 0;

	 
	virtual void LoadOrUpdateTexture(int32 iTextureID, bool bIsFullTexture, int x0, int y0, uint32 uWidth, uint32 uHeight, int32 iBytes, char* pData) = 0;

	 
	virtual void DeleteTexture(int32 iTextureID) = 0;

	 
	virtual void DeleteAllTextures() = 0;
};


 
 
 
class ISteamPS3OverlayRender
{
public:

	 
	virtual bool BHostInitialize(uint32 unScreenWidth, uint32 unScreenHeight, uint32 unRefreshRate, ISteamPS3OverlayRenderHost* pRenderHost, void* CellFontLib) = 0;

	 
	virtual void Render() = 0;

	 
	 
	 
	 
	 
	virtual bool BHandleCellPadData(const CellPadData& padData) = 0;

	 
	 
	 
	 
	virtual bool BResetInputState() = 0;
};


#endif  