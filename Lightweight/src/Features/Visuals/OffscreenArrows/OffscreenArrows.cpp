#include "OffscreenArrows.h"

#include "../Groups/Groups.h"
#include "../../ImGui/Render.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>

namespace
{
	constexpr float ARC_PI = 3.14159265358979323846f;
	constexpr float ARC_TWO_PI = ARC_PI * 2.f;
	constexpr float ARC_STACK_GAP = 1.5f;
	constexpr float ARC_EDGE_PADDING = 1.f;

	struct ArcCandidate_t
	{
		Color_t m_tColor = {};
		int m_iEntityIndex = -1;
		const CBaseEntity* m_pEntity = nullptr;
		std::uint64_t m_uStableOrder = 0;
		float m_flPreviousRadius = 0.f;
		bool m_bWasStacked = false;
		float m_flAngle = 0.f;
		float m_flHalfAngle = 0.f;
		float m_flBaseRadius = 0.f;
		float m_flRadius = 0.f;
		float m_flMinRadius = 0.f;
		float m_flMaxRadius = 0.f;
		float m_flThickness = 1.f;
	};

	float MaxAbsTrig(float flStart, float flEnd, bool bCosine)
	{
		const auto fnTrig = bCosine ? cosf : sinf;
		float flMaximum = std::max(fabsf(fnTrig(flStart)), fabsf(fnTrig(flEnd)));
		const float flCriticalOffset = bCosine ? 0.f : ARC_PI * 0.5f;
		const float flCriticalIndex = ceilf((flStart - flCriticalOffset) / ARC_PI);
		const float flCriticalAngle = flCriticalOffset + flCriticalIndex * ARC_PI;
		if (flCriticalAngle >= flStart && flCriticalAngle <= flEnd)
			flMaximum = 1.f;
		return flMaximum;
	}

	float GetMaxSafeRadius(float flCenterX, float flCenterY, float flScreenW, float flScreenH,
		float flAngle, float flHalfAngle, float flThickness)
	{
		const float flPadding = flThickness * 0.5f + ARC_EDGE_PADDING;
		const float flHorizontalSpace = std::max(0.f, std::min(flCenterX, flScreenW - flCenterX) - flPadding);
		const float flVerticalSpace = std::max(0.f, std::min(flCenterY, flScreenH - flCenterY) - flPadding);
		const float flMaxAbsCos = MaxAbsTrig(flAngle - flHalfAngle, flAngle + flHalfAngle, true);
		const float flMaxAbsSin = MaxAbsTrig(flAngle - flHalfAngle, flAngle + flHalfAngle, false);

		float flSafeRadius = std::numeric_limits<float>::max();
		if (flMaxAbsCos > 0.0001f)
			flSafeRadius = std::min(flSafeRadius, flHorizontalSpace / flMaxAbsCos);
		if (flMaxAbsSin > 0.0001f)
			flSafeRadius = std::min(flSafeRadius, flVerticalSpace / flMaxAbsSin);
		return std::isfinite(flSafeRadius) ? std::max(0.f, flSafeRadius) : 0.f;
	}

	float AngularDistance(float flA, float flB)
	{
		float flDistance = fmodf(fabsf(flA - flB), ARC_TWO_PI);
		if (flDistance > ARC_PI)
			flDistance = ARC_TWO_PI - flDistance;
		return flDistance;
	}

	struct Interval_t
	{
		float m_flMin;
		float m_flMax;
	};

	// Minimum distance between two circular arc centerlines. Overlapping angular
	// spans use radial distance; separated spans use their nearest endpoints.
	float ArcSeparationDistance(const ArcCandidate_t& tA, float flRadiusA, const ArcCandidate_t& tB)
	{
		const float flAngleDistance = AngularDistance(tA.m_flAngle, tB.m_flAngle);
		const float flAngularGap = std::max(0.f, flAngleDistance - tA.m_flHalfAngle - tB.m_flHalfAngle);
		const float flDx = flRadiusA - tB.m_flRadius * cosf(flAngularGap);
		const float flDy = tB.m_flRadius * sinf(flAngularGap);
		return sqrtf(flDx * flDx + flDy * flDy);
	}

	// Solve the collision-distance inequality for the candidate radius. This gives
	// the exact radial range that would overlap the already placed arc.
	bool GetRadialCollisionInterval(const ArcCandidate_t& tCandidate, const ArcCandidate_t& tPlaced, Interval_t& tInterval)
	{
		const float flAngleDistance = AngularDistance(tCandidate.m_flAngle, tPlaced.m_flAngle);
		const float flAngularGap = std::max(0.f, flAngleDistance - tCandidate.m_flHalfAngle - tPlaced.m_flHalfAngle);
		const float flCos = cosf(flAngularGap);
		const float flSin = sinf(flAngularGap);
		const float flClearance = (tCandidate.m_flThickness + tPlaced.m_flThickness) * 0.5f + ARC_STACK_GAP + 0.1f;
		const float flDiscriminant = flClearance * flClearance - tPlaced.m_flRadius * tPlaced.m_flRadius * flSin * flSin;
		if (flDiscriminant < 0.f)
			return false;

		const float flRoot = sqrtf(flDiscriminant);
		tInterval.m_flMin = tPlaced.m_flRadius * flCos - flRoot;
		tInterval.m_flMax = tPlaced.m_flRadius * flCos + flRoot;
		return tInterval.m_flMax >= tCandidate.m_flMinRadius && tInterval.m_flMin <= tCandidate.m_flMaxRadius;
	}

	bool IsRadiusClear(const ArcCandidate_t& tCandidate, float flRadius,
		const std::vector<ArcCandidate_t>& vPlaced, float flExtraClearance = 0.f)
	{
		for (const ArcCandidate_t& tPlaced : vPlaced)
		{
			const float flRequiredClearance = (tCandidate.m_flThickness + tPlaced.m_flThickness) * 0.5f
				+ ARC_STACK_GAP + 0.1f + flExtraClearance;
			if (ArcSeparationDistance(tCandidate, flRadius, tPlaced) < flRequiredClearance)
				return false;
		}
		return true;
	}

	float FindStackRadius(const ArcCandidate_t& tCandidate, const std::vector<ArcCandidate_t>& vPlaced)
	{
		std::vector<Interval_t> vBlocked;
		vBlocked.reserve(vPlaced.size());

		for (const ArcCandidate_t& tPlaced : vPlaced)
		{
			Interval_t tInterval = {};
			if (GetRadialCollisionInterval(tCandidate, tPlaced, tInterval))
				vBlocked.push_back(tInterval);
		}

		if (vBlocked.empty())
			return tCandidate.m_flBaseRadius;

		std::sort(vBlocked.begin(), vBlocked.end(), [](const Interval_t& a, const Interval_t& b)
			{ return a.m_flMin < b.m_flMin; });

		std::vector<Interval_t> vMerged;
		vMerged.reserve(vBlocked.size());
		for (const Interval_t& tInterval : vBlocked)
		{
			if (vMerged.empty() || tInterval.m_flMin > vMerged.back().m_flMax)
				vMerged.push_back(tInterval);
			else
				vMerged.back().m_flMax = std::max(vMerged.back().m_flMax, tInterval.m_flMax);
		}

		// Prefer moving outward from the natural radius. The previous nearest-gap
		// solver could alternate between inner and outer gaps as tiny inputs changed,
		// which made an entity jump to the opposite side of the stack.
		float flCursor = tCandidate.m_flMinRadius;
		for (const Interval_t& tInterval : vMerged)
		{
			const float flGapMax = std::min(tInterval.m_flMin, tCandidate.m_flMaxRadius);
			if (flCursor <= flGapMax)
			{
				const float flRadius = std::clamp(tCandidate.m_flBaseRadius, flCursor, flGapMax);
				if (flRadius >= tCandidate.m_flBaseRadius - 0.01f)
					return flRadius;
			}

			flCursor = std::max(flCursor, tInterval.m_flMax);
			if (flCursor > tCandidate.m_flMaxRadius)
				break;
		}
		if (flCursor <= tCandidate.m_flMaxRadius)
			return std::max(tCandidate.m_flBaseRadius, flCursor);

		// No outward space remains. Use the nearest safe inward gap as a fallback.
		flCursor = tCandidate.m_flMinRadius;
		float flBestInwardRadius = -std::numeric_limits<float>::max();
		for (const Interval_t& tInterval : vMerged)
		{
			const float flGapMax = std::min(tInterval.m_flMin, tCandidate.m_flMaxRadius);
			if (flCursor <= flGapMax && flCursor <= tCandidate.m_flBaseRadius)
				flBestInwardRadius = std::max(flBestInwardRadius, std::min(tCandidate.m_flBaseRadius, flGapMax));
			flCursor = std::max(flCursor, tInterval.m_flMax);
			if (flCursor > tCandidate.m_flMaxRadius)
				break;
		}
		if (flCursor <= tCandidate.m_flMaxRadius && flCursor <= tCandidate.m_flBaseRadius)
			flBestInwardRadius = std::max(flBestInwardRadius, flCursor);
		if (flBestInwardRadius >= tCandidate.m_flMinRadius)
			return flBestInwardRadius;

		// If the available radial space is completely saturated, stay inside the
		// screen and choose the radius with the least remaining overlap.
		std::vector<float> vFallbackRadii = { tCandidate.m_flMinRadius, tCandidate.m_flMaxRadius, tCandidate.m_flBaseRadius };
		for (const Interval_t& tInterval : vBlocked)
		{
			vFallbackRadii.push_back(std::clamp(tInterval.m_flMin, tCandidate.m_flMinRadius, tCandidate.m_flMaxRadius));
			vFallbackRadii.push_back(std::clamp(tInterval.m_flMax, tCandidate.m_flMinRadius, tCandidate.m_flMaxRadius));
		}

		const auto fnScoreRadius = [&](float flRadius)
		{
			float flScore = std::numeric_limits<float>::max();
			for (const ArcCandidate_t& tPlaced : vPlaced)
			{
				const float flClearance = (tCandidate.m_flThickness + tPlaced.m_flThickness) * 0.5f + ARC_STACK_GAP + 0.1f;
				flScore = std::min(flScore, ArcSeparationDistance(tCandidate, flRadius, tPlaced) - flClearance);
			}
			return flScore;
		};

		float flBestRadius = tCandidate.m_flBaseRadius;
		float flBestScore = -std::numeric_limits<float>::max();
		for (const float flRadius : vFallbackRadii)
		{
			const float flScore = fnScoreRadius(flRadius);
			const float flDistance = fabsf(flRadius - tCandidate.m_flBaseRadius);
			const float flBestBaseDistance = fabsf(flBestRadius - tCandidate.m_flBaseRadius);
			if (flScore > flBestScore || (flScore == flBestScore && flDistance < flBestBaseDistance))
			{
				flBestScore = flScore;
				flBestRadius = flRadius;
			}
		}

		// In a fully saturated stack there may be no collision-free lane. Keep the
		// old lane when its clearance is nearly as good, rather than hopping between
		// equally bad fallback radii as the inputs fluctuate by sub-pixel amounts.
		if (tCandidate.m_bWasStacked && std::isfinite(tCandidate.m_flPreviousRadius)
			&& tCandidate.m_flPreviousRadius >= tCandidate.m_flMinRadius
			&& tCandidate.m_flPreviousRadius <= tCandidate.m_flMaxRadius
			&& fnScoreRadius(tCandidate.m_flPreviousRadius) >= flBestScore - 1.f)
			return tCandidate.m_flPreviousRadius;

		return flBestRadius;
	}

	bool BuildArcCandidate(const Vec3& vFromPos, const Vec3& vToPos, Color_t tColor,
		int iEntityIndex, int iCenterDistance, int iArcLength, int iThickness, float flMaxDistance,
		float flScreenW, float flScreenH, ArcCandidate_t& tCandidate)
	{
		const float flDistance = vFromPos.DistTo(vToPos);
		if (!std::isfinite(flDistance))
			return false;

		flMaxDistance = std::isfinite(flMaxDistance) ? std::clamp(flMaxDistance, 0.f, 5000.f) : 0.f;
		tColor.a *= Math::RemapVal(flDistance, flMaxDistance, flMaxDistance * 0.9f, 0.f, 1.f);
		if (!tColor.a)
			return false;

		const float flCenterX = flScreenW * 0.5f;
		const float flCenterY = flScreenH * 0.5f;
		Vec3 vScreen;
		if (SDK::W2S(vToPos, vScreen, true))
		{
			const float flMin = std::min(flCenterX, flCenterY);
			const float flMax = std::max(flCenterX, flCenterY);
			const float flScreenDistance = sqrtf(powf(vScreen.x - flCenterX, 2.f) + powf(vScreen.y - flCenterY, 2.f));
			if (!std::isfinite(flScreenDistance))
				return false;
			tColor.a *= std::clamp((flScreenDistance - flMin) / (flMin != flMax ? flMax - flMin : 1.f), 0.f, 1.f);
			if (!tColor.a)
				return false;
		}
		if (!std::isfinite(vScreen.x) || !std::isfinite(vScreen.y))
			return false;

		// Preserve the original target direction and Center Distance placement.
		const Vec3 vAngle = Math::VectorAngles({ flCenterX - vScreen.x, flCenterY - vScreen.y, 0.f });
		const float flDirection = Math::Deg2Rad(vAngle.y);
		const float flCos = cosf(flDirection);
		const float flSin = sinf(flDirection);
		const float flOffset = -static_cast<float>(std::clamp(iCenterDistance, 0, 1000));
		const float flScale = std::max(0.f, H::Draw.Scale(25));
		const float flBoundX = std::max(0.f, flCenterX - flScale);
		const float flBoundY = std::max(0.f, flCenterY - flScale);

		float flOffsetX = flOffset * flCos;
		float flOffsetY = flOffset * flSin;
		float flPlacementScale = 1.f;
		if (fabsf(flOffsetX) > 0.0001f)
			flPlacementScale = std::min(flPlacementScale, flBoundX / fabsf(flOffsetX));
		if (fabsf(flOffsetY) > 0.0001f)
			flPlacementScale = std::min(flPlacementScale, flBoundY / fabsf(flOffsetY));
		flPlacementScale = std::clamp(flPlacementScale, 0.f, 1.f);
		flOffsetX *= flPlacementScale;
		flOffsetY *= flPlacementScale;

		const int iSafeArcLength = std::clamp(iArcLength, 1, 90);
		const float flHalfAngle = static_cast<float>(iSafeArcLength) * (ARC_PI / 360.f);
		const float flArcCenter = (fabsf(flOffsetX) > 0.0001f || fabsf(flOffsetY) > 0.0001f)
			? atan2f(flOffsetY, flOffsetX)
			: atan2f(-flSin, -flCos);
		const float flSafeThickness = static_cast<float>(std::clamp(iThickness, 1, 20));
		const float flMinRadius = flSafeThickness * 0.5f + 1.f;
		const float flMaxRadius = std::max(flMinRadius, GetMaxSafeRadius(flCenterX, flCenterY, flScreenW, flScreenH,
			flArcCenter, flHalfAngle, flSafeThickness));
		const float flBaseRadius = std::clamp(sqrtf(flOffsetX * flOffsetX + flOffsetY * flOffsetY), flMinRadius, flMaxRadius);

		tCandidate.m_tColor = tColor;
		tCandidate.m_iEntityIndex = iEntityIndex;
		tCandidate.m_flAngle = flArcCenter;
		tCandidate.m_flHalfAngle = flHalfAngle;
		tCandidate.m_flBaseRadius = flBaseRadius;
		tCandidate.m_flRadius = flBaseRadius;
		tCandidate.m_flMinRadius = flMinRadius;
		tCandidate.m_flMaxRadius = flMaxRadius;
		tCandidate.m_flThickness = flSafeThickness;
		return true;
	}

	void DrawArc(const OffscreenArcRender_t& tArc, float flCenterX, float flCenterY, ImDrawList* pDrawList)
	{
		const float flArcRadians = tArc.m_flHalfAngle * 2.f;
		const int nSegments = std::clamp(static_cast<int>(ceilf(flArcRadians * tArc.m_flRadius / 3.f)), 4, 96);
		pDrawList->PathArcTo(ImVec2(flCenterX, flCenterY), tArc.m_flRadius,
			tArc.m_flAngle - tArc.m_flHalfAngle,
			tArc.m_flAngle + tArc.m_flHalfAngle, nSegments);
		pDrawList->PathStroke(IM_COL32(tArc.m_tColor.r, tArc.m_tColor.g, tArc.m_tColor.b, tArc.m_tColor.a),
			ImDrawFlags_None, tArc.m_flThickness);
	}
}

void COffscreenArrows::Store()
{
	std::lock_guard<std::mutex> tLock(m_mCacheMutex);
	m_mCache.clear();
	if (!F::Groups.GroupsActive())
		return;

	for (auto& [pEntity, pGroup] : F::Groups.GetGroup(false))
	{
		if (!pEntity || !pGroup || !pGroup->m_bOffscreenArrows
			|| pEntity->entindex() == I::EngineClient->GetLocalPlayer())
			continue;

		ArrowCache_t& tCache = m_mCache[pEntity];
		tCache.m_tColor = F::Groups.GetColor(pEntity, pGroup);
		tCache.m_iCenterDistance = pGroup->m_iOffscreenArrowsCenterDistance;
		tCache.m_iArcLength = pGroup->m_iOffscreenArrowsArcLength;
		tCache.m_iThickness = pGroup->m_iOffscreenArrowsThickness;
		tCache.m_flMaxDistance = pGroup->m_flOffscreenArrowsMaxDistance;
	}
}

// Run all engine/entity access on the original VGUI paint path, where the
// entity cache and world-to-screen matrix are updated. Publish only POD arcs.
void COffscreenArrows::Prepare(CTFPlayer* pLocal)
{
	std::lock_guard<std::mutex> tPrepareLock(m_mPrepareMutex);
	std::vector<ArcCandidate_t> vCandidates;
	if (pLocal)
	{
		const float flScreenW = static_cast<float>(H::Draw.m_nScreenW);
		const float flScreenH = static_cast<float>(H::Draw.m_nScreenH);
		if (flScreenW >= 2.f && flScreenH >= 2.f)
		{
			const Vec3 vLocalPos = pLocal->GetEyePosition();
			std::lock_guard<std::mutex> tCacheLock(m_mCacheMutex);
			vCandidates.reserve(m_mCache.size());
			for (auto& [pEntity, tCache] : m_mCache)
			{
				if (!pEntity)
					continue;

				ArcCandidate_t tCandidate;
				if (BuildArcCandidate(vLocalPos, pEntity->GetCenter(), tCache.m_tColor, pEntity->entindex(),
					tCache.m_iCenterDistance, tCache.m_iArcLength, tCache.m_iThickness,
					tCache.m_flMaxDistance, flScreenW, flScreenH, tCandidate))
				{
					tCandidate.m_pEntity = pEntity;
					vCandidates.push_back(tCandidate);
				}
			}
		}
	}

	// Mark currently visible entities before aging history. This preserves their
	// lane identity even when they return on the last frame of the grace period.
	for (const ArcCandidate_t& tCandidate : vCandidates)
	{
		auto itHistory = m_mStackHistory.find(tCandidate.m_pEntity);
		if (itHistory != m_mStackHistory.end())
			itHistory->second.m_iMissingFrames = -1;
	}

	// Age entries even when the current frame has no valid candidates. Keeping a
	// short grace period preserves lane identity through one-frame projection or
	// alpha interruptions without retaining stale entity identities forever.
	for (auto it = m_mStackHistory.begin(); it != m_mStackHistory.end();)
	{
		if (it->second.m_iMissingFrames < 0)
			it->second.m_iMissingFrames = 0;
		else if (++it->second.m_iMissingFrames > 4)
			it = m_mStackHistory.erase(it);
		else
			++it;
	}

	std::vector<OffscreenArcRender_t> vRenderArcs;
	if (!vCandidates.empty())
	{
		// Keep each entity's stack priority for its entire visible lifetime.
		// Geometry may move slightly every frame, but an entity must not swap
		// places with a neighbour just because two sort keys cross by a fraction.
		std::sort(vCandidates.begin(), vCandidates.end(), [](const ArcCandidate_t& a, const ArcCandidate_t& b)
			{
				if (a.m_flBaseRadius != b.m_flBaseRadius)
					return a.m_flBaseRadius < b.m_flBaseRadius;
				if (a.m_flAngle != b.m_flAngle)
					return a.m_flAngle < b.m_flAngle;
				return a.m_iEntityIndex < b.m_iEntityIndex;
			});

		// Give new entities a deterministic initial order, then retain that order
		// instead of re-sorting established entities from their noisy live values.
		for (ArcCandidate_t& tCandidate : vCandidates)
		{
			auto [it, bInserted] = m_mStackHistory.try_emplace(tCandidate.m_pEntity);
			if (bInserted)
				it->second.m_uStableOrder = ++m_uNextStackOrder;
			it->second.m_iMissingFrames = 0;
			tCandidate.m_uStableOrder = it->second.m_uStableOrder;
			tCandidate.m_flPreviousRadius = it->second.m_flRadius;
			tCandidate.m_bWasStacked = it->second.m_bStacked;
		}

		std::sort(vCandidates.begin(), vCandidates.end(), [](const ArcCandidate_t& a, const ArcCandidate_t& b)
			{ return a.m_uStableOrder < b.m_uStableOrder; });

		std::vector<ArcCandidate_t> vPlaced;
		vPlaced.reserve(vCandidates.size());
		for (ArcCandidate_t& tCandidate : vCandidates)
		{
			// A previously stacked arc keeps its lane while that lane remains safe.
			// It only returns to its natural radius after clearing the neighbours by
			// an extra margin, preventing one-frame overlap/no-overlap oscillation.
			constexpr float flReleaseHysteresis = 2.5f;
			const bool bBaseRadiusClear = IsRadiusClear(tCandidate, tCandidate.m_flBaseRadius, vPlaced);
			if (tCandidate.m_bWasStacked
				&& IsRadiusClear(tCandidate, tCandidate.m_flBaseRadius, vPlaced, flReleaseHysteresis))
			{
				tCandidate.m_flRadius = tCandidate.m_flBaseRadius;
			}
			else if (tCandidate.m_bWasStacked
				&& std::isfinite(tCandidate.m_flPreviousRadius)
				&& tCandidate.m_flPreviousRadius >= tCandidate.m_flMinRadius
				&& tCandidate.m_flPreviousRadius <= tCandidate.m_flMaxRadius
				&& IsRadiusClear(tCandidate, tCandidate.m_flPreviousRadius, vPlaced))
			{
				tCandidate.m_flRadius = tCandidate.m_flPreviousRadius;
			}
			else if (bBaseRadiusClear)
			{
				tCandidate.m_flRadius = tCandidate.m_flBaseRadius;
			}
			else
			{
				tCandidate.m_flRadius = FindStackRadius(tCandidate, vPlaced);
			}

			// Save the lane decision before publishing this frame. The key is used only
			// as identity; no entity pointer reaches the Present/render snapshot.
			auto itHistory = m_mStackHistory.find(tCandidate.m_pEntity);
			if (itHistory != m_mStackHistory.end())
			{
				itHistory->second.m_flRadius = tCandidate.m_flRadius;
				itHistory->second.m_bStacked = !bBaseRadiusClear
					|| fabsf(tCandidate.m_flRadius - tCandidate.m_flBaseRadius) > 0.75f;
			}
			vPlaced.push_back(tCandidate);
		}

		vRenderArcs.reserve(vPlaced.size());
		for (const ArcCandidate_t& tCandidate : vPlaced)
		{
			vRenderArcs.push_back({
				tCandidate.m_tColor,
				tCandidate.m_flAngle,
				tCandidate.m_flHalfAngle,
				tCandidate.m_flRadius,
				tCandidate.m_flThickness
			});
		}
	}

	// Publish the completed frame atomically with respect to the Present reader.
	std::lock_guard<std::mutex> tRenderLock(m_mRenderMutex);
	m_vRenderArcs.swap(vRenderArcs);
}

// Clear all entity identities, stack history, and the published frame when the
// client leaves a level. The Present hook then has no stale arcs to keep drawing.
void COffscreenArrows::Reset()
{
	std::lock_guard<std::mutex> tPrepareLock(m_mPrepareMutex);
	{
		std::lock_guard<std::mutex> tCacheLock(m_mCacheMutex);
		m_mCache.clear();
	}
	m_mStackHistory.clear();
	m_uNextStackOrder = 0;
	{
		std::lock_guard<std::mutex> tRenderLock(m_mRenderMutex);
		m_vRenderArcs.clear();
	}
}

// Called from CRender::Render during an active ImGui frame. This function reads
// only the synchronized screen-space snapshot and never touches engine objects.
void COffscreenArrows::Draw()
{
	std::lock_guard<std::mutex> tLock(m_mRenderMutex);
	if (m_vRenderArcs.empty())
		return;

	ImDrawList* pDrawList = ImGui::GetBackgroundDrawList();
	if (!pDrawList)
		return;

	const ImVec2 vDisplaySize = ImGui::GetIO().DisplaySize;
	if (vDisplaySize.x < 2.f || vDisplaySize.y < 2.f)
		return;

	const ImDrawListFlags uOldFlags = pDrawList->Flags;
	pDrawList->Flags |= ImDrawListFlags_AntiAliasedLines;
	pDrawList->PushClipRect(ImVec2(0.f, 0.f), vDisplaySize, true);
	for (const OffscreenArcRender_t& tArc : m_vRenderArcs)
		DrawArc(tArc, vDisplaySize.x * 0.5f, vDisplaySize.y * 0.5f, pDrawList);
	pDrawList->PopClipRect();
	pDrawList->Flags = uOldFlags;
}
