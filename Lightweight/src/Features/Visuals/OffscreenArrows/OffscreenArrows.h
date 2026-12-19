#pragma once
#include "../../../SDK/SDK.h"

#include <cstdint>
#include <mutex>
#include <unordered_map>
#include <vector>

struct ArrowCache_t
{
	Color_t m_tColor = {};
	int m_iCenterDistance = 0;
	int m_iArcLength = 12;
	int m_iThickness = 9;
	float m_flMaxDistance = 0.f;
};

// Plain screen-space data only. This snapshot is the only off-screen-arrow
// state consumed by the D3D9 Present hook; it contains no engine entity pointers.
struct OffscreenArcStackHistory_t
{
	std::uint64_t m_uStableOrder = 0;
	float m_flRadius = 0.f;
	bool m_bStacked = false;
	int m_iMissingFrames = 0;
};

struct OffscreenArcRender_t
{
	Color_t m_tColor = {};
	float m_flAngle = 0.f;
	float m_flHalfAngle = 0.f;
	float m_flRadius = 0.f;
	float m_flThickness = 1.f;
};

class COffscreenArrows
{
private:
	std::unordered_map<CBaseEntity*, ArrowCache_t> m_mCache = {};
	std::mutex m_mCacheMutex;	
	std::mutex m_mPrepareMutex;
	std::mutex m_mRenderMutex;
	std::unordered_map<const CBaseEntity*, OffscreenArcStackHistory_t> m_mStackHistory;
	std::uint64_t m_uNextStackOrder = 0;
	std::vector<OffscreenArcRender_t> m_vRenderArcs;

public:
	void Store();
	void Prepare(CTFPlayer* pLocal);
	void Reset();
	void Draw();
};

ADD_FEATURE(COffscreenArrows, OffscreenArrows);