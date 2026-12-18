// ====================================================================================================
// Definitions.cpp - out-of-line implementations for the SDK classes in Definitions.h
//
// Entity classes, KeyValues, net messages and the interface sanity check.
// ====================================================================================================

#include "SDK.h"
#include "../Core/Core.h"

#include <format>
#include <algorithm>

// ====================================================================================================
//  CBaseAnimating member functions (animation / bone helpers)
//  (was Main/CBaseAnimating.cpp)
// ====================================================================================================

mstudiohitboxset_t* CBaseAnimating::GetHitboxSet()
{
	auto pHDR = GetStudiomodel();
	if (!pHDR)
		return nullptr;

	return pHDR->pHitboxSet(m_nHitboxSet());
}

int CBaseAnimating::GetHitboxGroup(int nHitbox)
{
	auto pSet = GetHitboxSet();
	if (!pSet)
		return -1;
	auto pBox = pSet->pHitbox(nHitbox);
	if (!pBox)
		return -1;

	return pBox->group;
}

int CBaseAnimating::GetNumOfHitboxes()
{
	auto pSet = GetHitboxSet();
	if (!pSet)
		return 0;

	return pSet->numhitboxes;
}

Vec3 CBaseAnimating::GetHitboxOrigin(matrix3x4* aBones, int nHitbox, Vec3 vOffset)
{
	auto pSet = GetHitboxSet();
	if (!pSet || pSet->numhitboxes <= nHitbox)
		return {};
	auto pBox = pSet->pHitbox(nHitbox);
	if (!pBox)
		return {};

	Vec3 vOut; Math::VectorTransform(vOffset, aBones[pBox->bone], vOut);
	return vOut;
}

Vec3 CBaseAnimating::GetHitboxCenter(matrix3x4* aBones, int nHitbox, Vec3 vOffset)
{
	auto pSet = GetHitboxSet();
	if (!pSet || pSet->numhitboxes <= nHitbox)
		return {};
	auto pBox = pSet->pHitbox(nHitbox);
	if (!pBox)
		return {};

	Vec3 vOut; Math::VectorTransform((pBox->bbmin + pBox->bbmax) / 2 + vOffset, aBones[pBox->bone], vOut);
	return vOut;
}

void CBaseAnimating::GetHitboxInfo(matrix3x4* aBones, int nHitbox, Vec3* pCenter, Vec3* pMins, Vec3* pMaxs, matrix3x4* pMatrix, Vec3 vOffset)
{
	auto pSet = GetHitboxSet();
	if (!pSet || pSet->numhitboxes <= nHitbox)
		return;
	auto pBox = pSet->pHitbox(nHitbox);
	if (!pBox)
		return;

	if (pMins)
		*pMins = pBox->bbmin;

	if (pMaxs)
		*pMaxs = pBox->bbmax;

	if (pCenter)
		Math::VectorTransform(vOffset, aBones[pBox->bone], *pCenter);

	if (pMatrix)
		memcpy(*pMatrix, aBones[pBox->bone], sizeof(matrix3x4));
}

// ====================================================================================================
//  CBaseCombatCharacter member functions
//  (was Main/CBaseCombatCharacter.cpp)
// ====================================================================================================

CHandle<CTFWeaponBase>(&CBaseCombatCharacter::m_hMyWeapons())[MAX_WEAPONS]
{
	static int nOffset = U::NetVars.GetNetVar("CBaseCombatCharacter", "m_hMyWeapons");
	return *reinterpret_cast<CHandle<CTFWeaponBase>(*)[MAX_WEAPONS]>(uintptr_t(this) + nOffset);
}

CTFWeaponBase* CBaseCombatCharacter::GetWeaponFromSlot(int nSlot)
{
	if (nSlot < 0 || nSlot >= MAX_WEAPONS)
		return nullptr;
	return m_hMyWeapons()[nSlot].Get();
}

// ====================================================================================================
//  CBaseEntity member functions (the base class of every game entity)
//  (was Main/CBaseEntity.cpp)
// ====================================================================================================

int CBaseEntity::GetIntermediateDataSize()
{
	return std::max(GetPredDescMap()->packed_size, 4);
}

Vec3 CBaseEntity::GetOrigin(float flCompression)
{
	return m_vecOrigin() + Vec3(flCompression / 2 * sign(m_vecOrigin().x), flCompression / 2 * sign(m_vecOrigin().y), flCompression / 2 * sign(m_vecOrigin().z));
}

Vec3 CBaseEntity::GetSize()
{
	return m_vecMaxs() - m_vecMins();
}

Vec3 CBaseEntity::GetOffset()
{
	return m_vecMins() + m_vecMaxs();
}

Vec3 CBaseEntity::GetCenter()
{
	return m_vecOrigin() + GetOffset() / 2;
}

Vec3 CBaseEntity::GetRenderCenter()
{
	Vec3 vMins, vMaxs; GetRenderBounds(vMins, vMaxs);
	return GetRenderOrigin() + (vMaxs - vMins) / 2;
}

studiohdr_t* CBaseEntity::GetStudiomodel()
{
	auto pModel = GetModel();
	if (!pModel)
		return nullptr;

	return I::ModelInfoClient->GetStudiomodel(pModel);
}

int CBaseEntity::IsInValidTeam()
{
	switch (int nTeamNum = m_iTeamNum())
	{
	case TF_TEAM_RED:
	case TF_TEAM_BLUE:
		return nTeamNum;
	}
	return 0;
}

int CBaseEntity::SolidMask()
{
	if (IsPlayer())
	{
		switch (m_iTeamNum())
		{
		case TF_TEAM_RED: return MASK_PLAYERSOLID | CONTENTS_BLUETEAM;
		case TF_TEAM_BLUE: return MASK_PLAYERSOLID | CONTENTS_REDTEAM;
		}
		return MASK_PLAYERSOLID;
	}
	return MASK_SOLID;
}

#pragma region Model hitboxes
// stupid, we shouldn't need to do this

int CBaseEntity::GetHitboxToBase(int nHitbox)
{
	switch (H::Entities.GetModel(entindex()))
	{
	case FNV1A::Hash32Const("models/bots/engineer/bot_engineer.mdl"):
		switch (nHitbox)
		{
		case HITBOX_BOT6_HEAD: return HITBOX_HEAD;
		case HITBOX_BOT6_SPINE0: return HITBOX_SPINE0;
		case HITBOX_BOT6_SPINE1: return HITBOX_SPINE1;
		case HITBOX_BOT6_SPINE2: return HITBOX_SPINE2;
		case HITBOX_BOT6_SPINE3: return HITBOX_SPINE3;
		case HITBOX_BOT6_LEFT_UPPERARM: return HITBOX_LEFT_UPPERARM;
		case HITBOX_BOT6_LEFT_FOREARM: return HITBOX_LEFT_FOREARM;
		case HITBOX_BOT6_LEFT_HAND: return HITBOX_LEFT_HAND;
		case HITBOX_BOT6_RIGHT_UPPERARM: return HITBOX_RIGHT_UPPERARM;
		case HITBOX_BOT6_RIGHT_FOREARM: return HITBOX_RIGHT_FOREARM;
		case HITBOX_BOT6_RIGHT_HAND: return HITBOX_RIGHT_HAND;
		case HITBOX_BOT6_LEFT_THIGH: return HITBOX_LEFT_THIGH;
		case HITBOX_BOT6_LEFT_CALF: return HITBOX_LEFT_CALF;
		case HITBOX_BOT6_LEFT_FOOT: return HITBOX_LEFT_FOOT;
		case HITBOX_BOT6_RIGHT_THIGH: return HITBOX_RIGHT_THIGH;
		case HITBOX_BOT6_RIGHT_CALF: return HITBOX_RIGHT_CALF;
		case HITBOX_BOT6_RIGHT_FOOT: return HITBOX_RIGHT_FOOT;
		}
		break;
	case FNV1A::Hash32Const("models/vsh/player/saxton_hale.mdl"):
	case FNV1A::Hash32Const("models/vsh/player/hell_hale.mdl"):
	case FNV1A::Hash32Const("models/vsh/player/santa_hale.mdl"):
		switch (nHitbox)
		{
		case HITBOX_SAXTON_HEAD: return HITBOX_HEAD;
		case HITBOX_SAXTON_NECK:
		case HITBOX_SAXTON_PELVIS: return HITBOX_PELVIS;
		case HITBOX_SAXTON_SPINE0: return HITBOX_SPINE0;
		case HITBOX_SAXTON_SPINE1: return HITBOX_SPINE1;
		case HITBOX_SAXTON_SPINE2: return HITBOX_SPINE2;
		case HITBOX_SAXTON_SPINE3: return HITBOX_SPINE3;
		case HITBOX_SAXTON_LEFT_UPPERARM: return HITBOX_LEFT_UPPERARM;
		case HITBOX_SAXTON_LEFT_FOREARM: return HITBOX_LEFT_FOREARM;
		case HITBOX_SAXTON_LEFT_HAND: return HITBOX_LEFT_HAND;
		case HITBOX_SAXTON_RIGHT_UPPERARM: return HITBOX_RIGHT_UPPERARM;
		case HITBOX_SAXTON_RIGHT_FOREARM: return HITBOX_RIGHT_FOREARM;
		case HITBOX_SAXTON_RIGHT_HAND: return HITBOX_RIGHT_HAND;
		case HITBOX_SAXTON_LEFT_THIGH: return HITBOX_LEFT_THIGH;
		case HITBOX_SAXTON_LEFT_CALF: return HITBOX_LEFT_CALF;
		case HITBOX_SAXTON_LEFT_FOOT: return HITBOX_LEFT_FOOT;
		case HITBOX_SAXTON_RIGHT_THIGH: return HITBOX_RIGHT_THIGH;
		case HITBOX_SAXTON_RIGHT_CALF: return HITBOX_RIGHT_CALF;
		case HITBOX_SAXTON_RIGHT_FOOT: return HITBOX_RIGHT_FOOT;
		}
		break;
	case FNV1A::Hash32Const("models/player/scout_infected.mdl"):
	case FNV1A::Hash32Const("models/player/soldier_infected.mdl"):
	case FNV1A::Hash32Const("models/player/sniper_infected.mdl"):
		switch (nHitbox)
		{
		case HITBOX_ZOMBIE128_HEAD: return HITBOX_HEAD;
		case HITBOX_ZOMBIE128_NECK:
		case HITBOX_ZOMBIE128_PELVIS: return HITBOX_PELVIS;
		case HITBOX_ZOMBIE128_SPINE0: return HITBOX_SPINE0;
		case HITBOX_ZOMBIE128_SPINE1: return HITBOX_SPINE1;
		case HITBOX_ZOMBIE128_SPINE2: return HITBOX_SPINE2;
		case HITBOX_ZOMBIE128_SPINE3: return HITBOX_SPINE3;
		case HITBOX_ZOMBIE128_LEFT_COLLAR:
		case HITBOX_ZOMBIE128_LEFT_UPPERARM: return HITBOX_LEFT_UPPERARM;
		case HITBOX_ZOMBIE128_LEFT_FOREARM: return HITBOX_LEFT_FOREARM;
		case HITBOX_ZOMBIE128_LEFT_HAND: return HITBOX_LEFT_HAND;
		case HITBOX_ZOMBIE128_RIGHT_COLLAR:
		case HITBOX_ZOMBIE128_RIGHT_UPPERARM: return HITBOX_RIGHT_UPPERARM;
		case HITBOX_ZOMBIE128_RIGHT_FOREARM: return HITBOX_RIGHT_FOREARM;
		case HITBOX_ZOMBIE128_RIGHT_HAND: return HITBOX_RIGHT_HAND;
		case HITBOX_ZOMBIE128_LEFT_THIGH: return HITBOX_LEFT_THIGH;
		case HITBOX_ZOMBIE128_LEFT_CALF: return HITBOX_LEFT_CALF;
		case HITBOX_ZOMBIE128_LEFT_FOOT: return HITBOX_LEFT_FOOT;
		case HITBOX_ZOMBIE128_RIGHT_THIGH: return HITBOX_RIGHT_THIGH;
		case HITBOX_ZOMBIE128_RIGHT_CALF: return HITBOX_RIGHT_CALF;
		case HITBOX_ZOMBIE128_RIGHT_FOOT: return HITBOX_RIGHT_FOOT;
		}
		break;
	case FNV1A::Hash32Const("models/player/pyro_infected.mdl"):
		switch (nHitbox)
		{
		case HITBOX_ZOMBIE3_HEAD: return HITBOX_HEAD;
		case HITBOX_ZOMBIE3_SPINE0: return HITBOX_SPINE0;
		case HITBOX_ZOMBIE3_SPINE1: return HITBOX_SPINE1;
		case HITBOX_ZOMBIE3_SPINE2: return HITBOX_SPINE2;
		case HITBOX_ZOMBIE3_SPINE3: return HITBOX_SPINE3;
		case HITBOX_ZOMBIE3_NECK:
		case HITBOX_ZOMBIE3_PELVIS: return HITBOX_PELVIS;
		case HITBOX_ZOMBIE3_LEFT_COLLAR:
		case HITBOX_ZOMBIE3_LEFT_UPPERARM: return HITBOX_LEFT_UPPERARM;
		case HITBOX_ZOMBIE3_LEFT_FOREARM: return HITBOX_LEFT_FOREARM;
		case HITBOX_ZOMBIE3_LEFT_HAND: return HITBOX_LEFT_HAND;
		case HITBOX_ZOMBIE3_RIGHT_COLLAR:
		case HITBOX_ZOMBIE3_RIGHT_UPPERARM: return HITBOX_RIGHT_UPPERARM;
		case HITBOX_ZOMBIE3_RIGHT_FOREARM: return HITBOX_RIGHT_FOREARM;
		case HITBOX_ZOMBIE3_RIGHT_HAND: return HITBOX_RIGHT_HAND;
		case HITBOX_ZOMBIE3_LEFT_THIGH: return HITBOX_LEFT_THIGH;
		case HITBOX_ZOMBIE3_LEFT_CALF: return HITBOX_LEFT_CALF;
		case HITBOX_ZOMBIE3_LEFT_FOOT: return HITBOX_LEFT_FOOT;
		case HITBOX_ZOMBIE3_RIGHT_THIGH: return HITBOX_RIGHT_THIGH;
		case HITBOX_ZOMBIE3_RIGHT_CALF: return HITBOX_RIGHT_CALF;
		case HITBOX_ZOMBIE3_RIGHT_FOOT: return HITBOX_RIGHT_FOOT;
		}
		break;
	case FNV1A::Hash32Const("models/player/demo_infected.mdl"):
		switch (nHitbox)
		{
		case HITBOX_ZOMBIE4_HEAD: return HITBOX_HEAD;
		case HITBOX_ZOMBIE4_NECK:
		case HITBOX_ZOMBIE4_PELVIS: return HITBOX_PELVIS;
		case HITBOX_ZOMBIE4_SPINE0: return HITBOX_SPINE0;
		case HITBOX_ZOMBIE4_SPINE1: return HITBOX_SPINE1;
		case HITBOX_ZOMBIE4_SPINE2: return HITBOX_SPINE2;
		case HITBOX_ZOMBIE4_SPINE3: return HITBOX_SPINE3;
		case HITBOX_ZOMBIE4_LEFT_COLLAR:
		case HITBOX_ZOMBIE4_LEFT_UPPERARM: return HITBOX_LEFT_UPPERARM;
		case HITBOX_ZOMBIE4_LEFT_FOREARM: return HITBOX_LEFT_FOREARM;
		case HITBOX_ZOMBIE4_LEFT_HAND: return HITBOX_LEFT_HAND;
		case HITBOX_ZOMBIE4_RIGHT_COLLAR:
		case HITBOX_ZOMBIE4_RIGHT_UPPERARM: return HITBOX_RIGHT_UPPERARM;
		case HITBOX_ZOMBIE4_RIGHT_FOREARM: return HITBOX_RIGHT_FOREARM;
		case HITBOX_ZOMBIE4_RIGHT_HAND: return HITBOX_RIGHT_HAND;
		case HITBOX_ZOMBIE4_LEFT_THIGH: return HITBOX_LEFT_THIGH;
		case HITBOX_ZOMBIE4_LEFT_CALF: return HITBOX_LEFT_CALF;
		case HITBOX_ZOMBIE4_LEFT_FOOT: return HITBOX_LEFT_FOOT;
		case HITBOX_ZOMBIE4_RIGHT_THIGH: return HITBOX_RIGHT_THIGH;
		case HITBOX_ZOMBIE4_RIGHT_CALF: return HITBOX_RIGHT_CALF;
		case HITBOX_ZOMBIE4_RIGHT_FOOT: return HITBOX_RIGHT_FOOT;
		}
		break;
	case FNV1A::Hash32Const("models/player/heavy_infected.mdl"):
		switch (nHitbox)
		{
		case HITBOX_ZOMBIE5_HEAD: return HITBOX_HEAD;
		case HITBOX_ZOMBIE5_NECK:
		case HITBOX_ZOMBIE5_PELVIS: return HITBOX_PELVIS;
		case HITBOX_ZOMBIE5_SPINE0: return HITBOX_SPINE0;
		case HITBOX_ZOMBIE5_SPINE1: return HITBOX_SPINE1;
		case HITBOX_ZOMBIE5_SPINE2: return HITBOX_SPINE2;
		case HITBOX_ZOMBIE5_SPINE3: return HITBOX_SPINE3;
		case HITBOX_ZOMBIE5_LEFT_COLLAR:
		case HITBOX_ZOMBIE5_LEFT_UPPERARM: return HITBOX_LEFT_UPPERARM;
		case HITBOX_ZOMBIE5_LEFT_FOREARM: return HITBOX_LEFT_FOREARM;
		case HITBOX_ZOMBIE5_LEFT_HAND: return HITBOX_LEFT_HAND;
		case HITBOX_ZOMBIE5_RIGHT_COLLAR:
		case HITBOX_ZOMBIE5_RIGHT_UPPERARM: return HITBOX_RIGHT_UPPERARM;
		case HITBOX_ZOMBIE5_RIGHT_FOREARM: return HITBOX_RIGHT_FOREARM;
		case HITBOX_ZOMBIE5_RIGHT_HAND: return HITBOX_RIGHT_HAND;
		case HITBOX_ZOMBIE5_LEFT_THIGH: return HITBOX_LEFT_THIGH;
		case HITBOX_ZOMBIE5_LEFT_CALF: return HITBOX_LEFT_CALF;
		case HITBOX_ZOMBIE5_LEFT_FOOT: return HITBOX_LEFT_FOOT;
		case HITBOX_ZOMBIE5_RIGHT_THIGH: return HITBOX_RIGHT_THIGH;
		case HITBOX_ZOMBIE5_RIGHT_CALF: return HITBOX_RIGHT_CALF;
		case HITBOX_ZOMBIE5_RIGHT_FOOT: return HITBOX_RIGHT_FOOT;
		}
		break;
	case FNV1A::Hash32Const("models/player/engineer_infected.mdl"):
		switch (nHitbox)
		{
		case HITBOX_ZOMBIE6_HEAD: return HITBOX_HEAD;
		case HITBOX_ZOMBIE6_NECK:
		case HITBOX_ZOMBIE6_PELVIS: return HITBOX_PELVIS;
		case HITBOX_ZOMBIE6_SPINE0: return HITBOX_SPINE0;
		case HITBOX_ZOMBIE6_SPINE1: return HITBOX_SPINE1;
		case HITBOX_ZOMBIE6_SPINE2: return HITBOX_SPINE2;
		case HITBOX_ZOMBIE6_SPINE3: return HITBOX_SPINE3;
		case HITBOX_ZOMBIE6_LEFT_COLLAR:
		case HITBOX_ZOMBIE6_LEFT_UPPERARM: return HITBOX_LEFT_UPPERARM;
		case HITBOX_ZOMBIE6_LEFT_FOREARM: return HITBOX_LEFT_FOREARM;
		case HITBOX_ZOMBIE6_LEFT_HAND: return HITBOX_LEFT_HAND;
		case HITBOX_ZOMBIE6_RIGHT_COLLAR:
		case HITBOX_ZOMBIE6_RIGHT_UPPERARM: return HITBOX_RIGHT_UPPERARM;
		case HITBOX_ZOMBIE6_RIGHT_FOREARM: return HITBOX_RIGHT_FOREARM;
		case HITBOX_ZOMBIE6_RIGHT_HAND: return HITBOX_RIGHT_HAND;
		case HITBOX_ZOMBIE6_LEFT_THIGH: return HITBOX_LEFT_THIGH;
		case HITBOX_ZOMBIE6_LEFT_CALF: return HITBOX_LEFT_CALF;
		case HITBOX_ZOMBIE6_LEFT_FOOT: return HITBOX_LEFT_FOOT;
		case HITBOX_ZOMBIE6_RIGHT_THIGH: return HITBOX_RIGHT_THIGH;
		case HITBOX_ZOMBIE6_RIGHT_CALF: return HITBOX_RIGHT_CALF;
		case HITBOX_ZOMBIE6_RIGHT_FOOT: return HITBOX_RIGHT_FOOT;
		}
		break;
	case FNV1A::Hash32Const("models/player/medic_infected.mdl"):
		switch (nHitbox)
		{
		case HITBOX_ZOMBIE7_HEAD: return HITBOX_HEAD;
		case HITBOX_ZOMBIE7_NECK:
		case HITBOX_ZOMBIE7_PELVIS: return HITBOX_PELVIS;
		case HITBOX_ZOMBIE7_SPINE0: return HITBOX_SPINE0;
		case HITBOX_ZOMBIE7_SPINE1: return HITBOX_SPINE1;
		case HITBOX_ZOMBIE7_SPINE2: return HITBOX_SPINE2;
		case HITBOX_ZOMBIE7_SPINE3: return HITBOX_SPINE3;
		case HITBOX_ZOMBIE7_LEFT_COLLAR:
		case HITBOX_ZOMBIE7_LEFT_UPPERARM: return HITBOX_LEFT_UPPERARM;
		case HITBOX_ZOMBIE7_LEFT_FOREARM: return HITBOX_LEFT_FOREARM;
		case HITBOX_ZOMBIE7_LEFT_HAND: return HITBOX_LEFT_HAND;
		case HITBOX_ZOMBIE7_RIGHT_COLLAR:
		case HITBOX_ZOMBIE7_RIGHT_UPPERARM: return HITBOX_RIGHT_UPPERARM;
		case HITBOX_ZOMBIE7_RIGHT_FOREARM: return HITBOX_RIGHT_FOREARM;
		case HITBOX_ZOMBIE7_RIGHT_HAND: return HITBOX_RIGHT_HAND;
		case HITBOX_ZOMBIE7_LEFT_THIGH: return HITBOX_LEFT_THIGH;
		case HITBOX_ZOMBIE7_LEFT_CALF: return HITBOX_LEFT_CALF;
		case HITBOX_ZOMBIE7_LEFT_FOOT: return HITBOX_LEFT_FOOT;
		case HITBOX_ZOMBIE7_RIGHT_THIGH: return HITBOX_RIGHT_THIGH;
		case HITBOX_ZOMBIE7_RIGHT_CALF: return HITBOX_RIGHT_CALF;
		case HITBOX_ZOMBIE7_RIGHT_FOOT: return HITBOX_RIGHT_FOOT;
		}
		break;
	case FNV1A::Hash32Const("models/player/spy_infected.mdl"):
		switch (nHitbox)
		{
		case HITBOX_ZOMBIE9_HEAD: return HITBOX_HEAD;
		case HITBOX_ZOMBIE9_NECK:
		case HITBOX_ZOMBIE9_PELVIS: return HITBOX_PELVIS;
		case HITBOX_ZOMBIE9_SPINE0: return HITBOX_SPINE0;
		case HITBOX_ZOMBIE9_SPINE1: return HITBOX_SPINE1;
		case HITBOX_ZOMBIE9_SPINE2: return HITBOX_SPINE2;
		case HITBOX_ZOMBIE9_SPINE3: return HITBOX_SPINE3;
		case HITBOX_ZOMBIE9_LEFT_COLLAR:
		case HITBOX_ZOMBIE9_LEFT_UPPERARM: return HITBOX_LEFT_UPPERARM;
		case HITBOX_ZOMBIE9_LEFT_FOREARM: return HITBOX_LEFT_FOREARM;
		case HITBOX_ZOMBIE9_LEFT_HAND: return HITBOX_LEFT_HAND;
		case HITBOX_ZOMBIE9_RIGHT_COLLAR:
		case HITBOX_ZOMBIE9_RIGHT_UPPERARM: return HITBOX_RIGHT_UPPERARM;
		case HITBOX_ZOMBIE9_RIGHT_FOREARM: return HITBOX_RIGHT_FOREARM;
		case HITBOX_ZOMBIE9_RIGHT_HAND: return HITBOX_RIGHT_HAND;
		case HITBOX_ZOMBIE9_LEFT_THIGH: return HITBOX_LEFT_THIGH;
		case HITBOX_ZOMBIE9_LEFT_CALF: return HITBOX_LEFT_CALF;
		case HITBOX_ZOMBIE9_LEFT_FOOT: return HITBOX_LEFT_FOOT;
		case HITBOX_ZOMBIE9_RIGHT_THIGH: return HITBOX_RIGHT_THIGH;
		case HITBOX_ZOMBIE9_RIGHT_CALF: return HITBOX_RIGHT_CALF;
		case HITBOX_ZOMBIE9_RIGHT_FOOT: return HITBOX_RIGHT_FOOT;
		}
		break;
	}
	return nHitbox;
}

int CBaseEntity::GetBaseToHitbox(int nHitbox)
{
	switch (H::Entities.GetModel(entindex()))
	{
	case FNV1A::Hash32Const("models/bots/engineer/bot_engineer.mdl"):
		switch (nHitbox)
		{
		case HITBOX_HEAD: return HITBOX_BOT6_HEAD;
		case HITBOX_PELVIS:
		case HITBOX_SPINE0: return HITBOX_BOT6_SPINE0;
		case HITBOX_SPINE1: return HITBOX_BOT6_SPINE1;
		case HITBOX_SPINE2: return HITBOX_BOT6_SPINE2;
		case HITBOX_SPINE3: return HITBOX_BOT6_SPINE3;
		case HITBOX_LEFT_UPPERARM: return HITBOX_BOT6_LEFT_UPPERARM;
		case HITBOX_LEFT_FOREARM: return HITBOX_BOT6_LEFT_FOREARM;
		case HITBOX_LEFT_HAND: return HITBOX_BOT6_LEFT_HAND;
		case HITBOX_RIGHT_UPPERARM: return HITBOX_BOT6_RIGHT_UPPERARM;
		case HITBOX_RIGHT_FOREARM: return HITBOX_BOT6_RIGHT_FOREARM;
		case HITBOX_RIGHT_HAND: return HITBOX_BOT6_RIGHT_HAND;
		case HITBOX_LEFT_THIGH: return HITBOX_BOT6_LEFT_THIGH;
		case HITBOX_LEFT_CALF: return HITBOX_BOT6_LEFT_CALF;
		case HITBOX_LEFT_FOOT: return HITBOX_BOT6_LEFT_FOOT;
		case HITBOX_RIGHT_THIGH: return HITBOX_BOT6_RIGHT_THIGH;
		case HITBOX_RIGHT_CALF: return HITBOX_BOT6_RIGHT_CALF;
		case HITBOX_RIGHT_FOOT: return HITBOX_BOT6_RIGHT_FOOT;
		}
		break;
	case FNV1A::Hash32Const("models/vsh/player/saxton_hale.mdl"):
	case FNV1A::Hash32Const("models/vsh/player/hell_hale.mdl"):
	case FNV1A::Hash32Const("models/vsh/player/santa_hale.mdl"):
		switch (nHitbox)
		{
		case HITBOX_HEAD: return HITBOX_SAXTON_HEAD;
		case HITBOX_PELVIS: return HITBOX_SAXTON_PELVIS;
		case HITBOX_SPINE0: return HITBOX_SAXTON_SPINE0;
		case HITBOX_SPINE1: return HITBOX_SAXTON_SPINE1;
		case HITBOX_SPINE2: return HITBOX_SAXTON_SPINE2;
		case HITBOX_SPINE3: return HITBOX_SAXTON_SPINE3;
		case HITBOX_LEFT_UPPERARM: return HITBOX_SAXTON_LEFT_UPPERARM;
		case HITBOX_LEFT_FOREARM: return HITBOX_SAXTON_LEFT_FOREARM;
		case HITBOX_LEFT_HAND: return HITBOX_SAXTON_LEFT_HAND;
		case HITBOX_RIGHT_UPPERARM: return HITBOX_SAXTON_RIGHT_UPPERARM;
		case HITBOX_RIGHT_FOREARM: return HITBOX_SAXTON_RIGHT_FOREARM;
		case HITBOX_RIGHT_HAND: return HITBOX_SAXTON_RIGHT_HAND;
		case HITBOX_LEFT_THIGH: return HITBOX_SAXTON_LEFT_THIGH;
		case HITBOX_LEFT_CALF: return HITBOX_SAXTON_LEFT_CALF;
		case HITBOX_LEFT_FOOT: return HITBOX_SAXTON_LEFT_FOOT;
		case HITBOX_RIGHT_THIGH: return HITBOX_SAXTON_RIGHT_THIGH;
		case HITBOX_RIGHT_CALF: return HITBOX_SAXTON_RIGHT_CALF;
		case HITBOX_RIGHT_FOOT: return HITBOX_SAXTON_RIGHT_FOOT;
		}
		break;
	case FNV1A::Hash32Const("models/player/scout_infected.mdl"):
	case FNV1A::Hash32Const("models/player/soldier_infected.mdl"):
	case FNV1A::Hash32Const("models/player/sniper_infected.mdl"):
		switch (nHitbox)
		{
		case HITBOX_HEAD: return HITBOX_ZOMBIE128_HEAD;
		case HITBOX_PELVIS: return HITBOX_ZOMBIE128_PELVIS;
		case HITBOX_SPINE0: return HITBOX_ZOMBIE128_SPINE0;
		case HITBOX_SPINE1: return HITBOX_ZOMBIE128_SPINE1;
		case HITBOX_SPINE2: return HITBOX_ZOMBIE128_SPINE2;
		case HITBOX_SPINE3: return HITBOX_ZOMBIE128_SPINE3;
		case HITBOX_LEFT_UPPERARM: return HITBOX_ZOMBIE128_LEFT_UPPERARM;
		case HITBOX_LEFT_FOREARM: return HITBOX_ZOMBIE128_LEFT_FOREARM;
		case HITBOX_LEFT_HAND: return HITBOX_ZOMBIE128_LEFT_HAND;
		case HITBOX_RIGHT_UPPERARM: return HITBOX_ZOMBIE128_RIGHT_UPPERARM;
		case HITBOX_RIGHT_FOREARM: return HITBOX_ZOMBIE128_RIGHT_FOREARM;
		case HITBOX_RIGHT_HAND: return HITBOX_ZOMBIE128_RIGHT_HAND;
		case HITBOX_LEFT_THIGH: return HITBOX_ZOMBIE128_LEFT_THIGH;
		case HITBOX_LEFT_CALF: return HITBOX_ZOMBIE128_LEFT_CALF;
		case HITBOX_LEFT_FOOT: return HITBOX_ZOMBIE128_LEFT_FOOT;
		case HITBOX_RIGHT_THIGH: return HITBOX_ZOMBIE128_RIGHT_THIGH;
		case HITBOX_RIGHT_CALF: return HITBOX_ZOMBIE128_RIGHT_CALF;
		case HITBOX_RIGHT_FOOT: return HITBOX_ZOMBIE128_RIGHT_FOOT;
		}
		break;
	case FNV1A::Hash32Const("models/player/pyro_infected.mdl"):
		switch (nHitbox)
		{
		case HITBOX_HEAD: return HITBOX_ZOMBIE3_HEAD;
		case HITBOX_PELVIS: return HITBOX_ZOMBIE3_PELVIS;
		case HITBOX_SPINE0: return HITBOX_ZOMBIE3_SPINE0;
		case HITBOX_SPINE1: return HITBOX_ZOMBIE3_SPINE1;
		case HITBOX_SPINE2: return HITBOX_ZOMBIE3_SPINE2;
		case HITBOX_SPINE3: return HITBOX_ZOMBIE3_SPINE3;
		case HITBOX_LEFT_UPPERARM: return HITBOX_ZOMBIE3_LEFT_UPPERARM;
		case HITBOX_LEFT_FOREARM: return HITBOX_ZOMBIE3_LEFT_FOREARM;
		case HITBOX_LEFT_HAND: return HITBOX_ZOMBIE3_LEFT_HAND;
		case HITBOX_RIGHT_UPPERARM: return HITBOX_ZOMBIE3_RIGHT_UPPERARM;
		case HITBOX_RIGHT_FOREARM: return HITBOX_ZOMBIE3_RIGHT_FOREARM;
		case HITBOX_RIGHT_HAND: return HITBOX_ZOMBIE3_RIGHT_HAND;
		case HITBOX_LEFT_THIGH: return HITBOX_ZOMBIE3_LEFT_THIGH;
		case HITBOX_LEFT_CALF: return HITBOX_ZOMBIE3_LEFT_CALF;
		case HITBOX_LEFT_FOOT: return HITBOX_ZOMBIE3_LEFT_FOOT;
		case HITBOX_RIGHT_THIGH: return HITBOX_ZOMBIE3_RIGHT_THIGH;
		case HITBOX_RIGHT_CALF: return HITBOX_ZOMBIE3_RIGHT_CALF;
		case HITBOX_RIGHT_FOOT: return HITBOX_ZOMBIE3_RIGHT_FOOT;
		}
		break;
	case FNV1A::Hash32Const("models/player/demo_infected.mdl"):
		switch (nHitbox)
		{
		case HITBOX_HEAD: return HITBOX_ZOMBIE4_HEAD;
		case HITBOX_PELVIS: return HITBOX_ZOMBIE4_PELVIS;
		case HITBOX_SPINE0: return HITBOX_ZOMBIE4_SPINE0;
		case HITBOX_SPINE1: return HITBOX_ZOMBIE4_SPINE1;
		case HITBOX_SPINE2: return HITBOX_ZOMBIE4_SPINE2;
		case HITBOX_SPINE3: return HITBOX_ZOMBIE4_SPINE3;
		case HITBOX_LEFT_UPPERARM: return HITBOX_ZOMBIE4_LEFT_UPPERARM;
		case HITBOX_LEFT_FOREARM: return HITBOX_ZOMBIE4_LEFT_FOREARM;
		case HITBOX_LEFT_HAND: return HITBOX_ZOMBIE4_LEFT_HAND;
		case HITBOX_RIGHT_UPPERARM: return HITBOX_ZOMBIE4_RIGHT_UPPERARM;
		case HITBOX_RIGHT_FOREARM: return HITBOX_ZOMBIE4_RIGHT_FOREARM;
		case HITBOX_RIGHT_HAND: return HITBOX_ZOMBIE4_RIGHT_HAND;
		case HITBOX_LEFT_THIGH: return HITBOX_ZOMBIE4_LEFT_THIGH;
		case HITBOX_LEFT_CALF: return HITBOX_ZOMBIE4_LEFT_CALF;
		case HITBOX_LEFT_FOOT: return HITBOX_ZOMBIE4_LEFT_FOOT;
		case HITBOX_RIGHT_THIGH: return HITBOX_ZOMBIE4_RIGHT_THIGH;
		case HITBOX_RIGHT_CALF: return HITBOX_ZOMBIE4_RIGHT_CALF;
		case HITBOX_RIGHT_FOOT: return HITBOX_ZOMBIE4_RIGHT_FOOT;
		}
		break;
	case FNV1A::Hash32Const("models/player/heavy_infected.mdl"):
		switch (nHitbox)
		{
		case HITBOX_HEAD: return HITBOX_ZOMBIE5_HEAD;
		case HITBOX_PELVIS: return HITBOX_ZOMBIE5_PELVIS;
		case HITBOX_SPINE0: return HITBOX_ZOMBIE5_SPINE0;
		case HITBOX_SPINE1: return HITBOX_ZOMBIE5_SPINE1;
		case HITBOX_SPINE2: return HITBOX_ZOMBIE5_SPINE2;
		case HITBOX_SPINE3: return HITBOX_ZOMBIE5_SPINE3;
		case HITBOX_LEFT_UPPERARM: return HITBOX_ZOMBIE5_LEFT_UPPERARM;
		case HITBOX_LEFT_FOREARM: return HITBOX_ZOMBIE5_LEFT_FOREARM;
		case HITBOX_LEFT_HAND: return HITBOX_ZOMBIE5_LEFT_HAND;
		case HITBOX_RIGHT_UPPERARM: return HITBOX_ZOMBIE5_RIGHT_UPPERARM;
		case HITBOX_RIGHT_FOREARM: return HITBOX_ZOMBIE5_RIGHT_FOREARM;
		case HITBOX_RIGHT_HAND: return HITBOX_ZOMBIE5_RIGHT_HAND;
		case HITBOX_LEFT_THIGH: return HITBOX_ZOMBIE5_LEFT_THIGH;
		case HITBOX_LEFT_CALF: return HITBOX_ZOMBIE5_LEFT_CALF;
		case HITBOX_LEFT_FOOT: return HITBOX_ZOMBIE5_LEFT_FOOT;
		case HITBOX_RIGHT_THIGH: return HITBOX_ZOMBIE5_RIGHT_THIGH;
		case HITBOX_RIGHT_CALF: return HITBOX_ZOMBIE5_RIGHT_CALF;
		case HITBOX_RIGHT_FOOT: return HITBOX_ZOMBIE5_RIGHT_FOOT;
		}
		break;
	case FNV1A::Hash32Const("models/player/engineer_infected.mdl"):
		switch (nHitbox)
		{
		case HITBOX_HEAD: return HITBOX_ZOMBIE6_HEAD;
		case HITBOX_PELVIS: return HITBOX_ZOMBIE6_PELVIS;
		case HITBOX_SPINE0: return HITBOX_ZOMBIE6_SPINE0;
		case HITBOX_SPINE1: return HITBOX_ZOMBIE6_SPINE1;
		case HITBOX_SPINE2: return HITBOX_ZOMBIE6_SPINE2;
		case HITBOX_SPINE3: return HITBOX_ZOMBIE6_SPINE3;
		case HITBOX_LEFT_UPPERARM: return HITBOX_ZOMBIE6_LEFT_UPPERARM;
		case HITBOX_LEFT_FOREARM: return HITBOX_ZOMBIE6_LEFT_FOREARM;
		case HITBOX_LEFT_HAND: return HITBOX_ZOMBIE6_LEFT_HAND;
		case HITBOX_RIGHT_UPPERARM: return HITBOX_ZOMBIE6_RIGHT_UPPERARM;
		case HITBOX_RIGHT_FOREARM: return HITBOX_ZOMBIE6_RIGHT_FOREARM;
		case HITBOX_RIGHT_HAND: return HITBOX_ZOMBIE6_RIGHT_HAND;
		case HITBOX_LEFT_THIGH: return HITBOX_ZOMBIE6_LEFT_THIGH;
		case HITBOX_LEFT_CALF: return HITBOX_ZOMBIE6_LEFT_CALF;
		case HITBOX_LEFT_FOOT: return HITBOX_ZOMBIE6_LEFT_FOOT;
		case HITBOX_RIGHT_THIGH: return HITBOX_ZOMBIE6_RIGHT_THIGH;
		case HITBOX_RIGHT_CALF: return HITBOX_ZOMBIE6_RIGHT_CALF;
		case HITBOX_RIGHT_FOOT: return HITBOX_ZOMBIE6_RIGHT_FOOT;
		}
		break;
	case FNV1A::Hash32Const("models/player/medic_infected.mdl"):
		switch (nHitbox)
		{
		case HITBOX_HEAD: return HITBOX_ZOMBIE7_HEAD;
		case HITBOX_PELVIS: return HITBOX_ZOMBIE7_PELVIS;
		case HITBOX_SPINE0: return HITBOX_ZOMBIE7_SPINE0;
		case HITBOX_SPINE1: return HITBOX_ZOMBIE7_SPINE1;
		case HITBOX_SPINE2: return HITBOX_ZOMBIE7_SPINE2;
		case HITBOX_SPINE3: return HITBOX_ZOMBIE7_SPINE3;
		case HITBOX_LEFT_UPPERARM: return HITBOX_ZOMBIE7_LEFT_UPPERARM;
		case HITBOX_LEFT_FOREARM: return HITBOX_ZOMBIE7_LEFT_FOREARM;
		case HITBOX_LEFT_HAND: return HITBOX_ZOMBIE7_LEFT_HAND;
		case HITBOX_RIGHT_UPPERARM: return HITBOX_ZOMBIE7_RIGHT_UPPERARM;
		case HITBOX_RIGHT_FOREARM: return HITBOX_ZOMBIE7_RIGHT_FOREARM;
		case HITBOX_RIGHT_HAND: return HITBOX_ZOMBIE7_RIGHT_HAND;
		case HITBOX_LEFT_THIGH: return HITBOX_ZOMBIE7_LEFT_THIGH;
		case HITBOX_LEFT_CALF: return HITBOX_ZOMBIE7_LEFT_CALF;
		case HITBOX_LEFT_FOOT: return HITBOX_ZOMBIE7_LEFT_FOOT;
		case HITBOX_RIGHT_THIGH: return HITBOX_ZOMBIE7_RIGHT_THIGH;
		case HITBOX_RIGHT_CALF: return HITBOX_ZOMBIE7_RIGHT_CALF;
		case HITBOX_RIGHT_FOOT: return HITBOX_ZOMBIE7_RIGHT_FOOT;
		}
		break;
	case FNV1A::Hash32Const("models/player/spy_infected.mdl"):
		switch (nHitbox)
		{
		case HITBOX_HEAD: return HITBOX_ZOMBIE9_HEAD;
		case HITBOX_PELVIS: return HITBOX_ZOMBIE9_PELVIS;
		case HITBOX_SPINE0: return HITBOX_ZOMBIE9_SPINE0;
		case HITBOX_SPINE1: return HITBOX_ZOMBIE9_SPINE1;
		case HITBOX_SPINE2: return HITBOX_ZOMBIE9_SPINE2;
		case HITBOX_SPINE3: return HITBOX_ZOMBIE9_SPINE3;
		case HITBOX_LEFT_UPPERARM: return HITBOX_ZOMBIE9_LEFT_UPPERARM;
		case HITBOX_LEFT_FOREARM: return HITBOX_ZOMBIE9_LEFT_FOREARM;
		case HITBOX_LEFT_HAND: return HITBOX_ZOMBIE9_LEFT_HAND;
		case HITBOX_RIGHT_UPPERARM: return HITBOX_ZOMBIE9_RIGHT_UPPERARM;
		case HITBOX_RIGHT_FOREARM: return HITBOX_ZOMBIE9_RIGHT_FOREARM;
		case HITBOX_RIGHT_HAND: return HITBOX_ZOMBIE9_RIGHT_HAND;
		case HITBOX_LEFT_THIGH: return HITBOX_ZOMBIE9_LEFT_THIGH;
		case HITBOX_LEFT_CALF: return HITBOX_ZOMBIE9_LEFT_CALF;
		case HITBOX_LEFT_FOOT: return HITBOX_ZOMBIE9_LEFT_FOOT;
		case HITBOX_RIGHT_THIGH: return HITBOX_ZOMBIE9_RIGHT_THIGH;
		case HITBOX_RIGHT_CALF: return HITBOX_ZOMBIE9_RIGHT_CALF;
		case HITBOX_RIGHT_FOOT: return HITBOX_ZOMBIE9_RIGHT_FOOT;
		}
		break;
	}
	return nHitbox;
}
#pragma endregion

// ====================================================================================================
//  CBaseObject member functions (engineer buildings)
//  (was Main/CBaseObject.cpp)
// ====================================================================================================

bool CBaseObject::IsDisabled()
{
	return m_bDisabled() || m_bHasSapper();
}



int CObjectSentrygun::MaxAmmoShells()
{
	if (m_iUpgradeLevel() == 1 || m_bMiniBuilding())
		return 150;
	else
		return 200;
}

void CObjectSentrygun::GetAmmoCount(int& iShells, int& iMaxShells, int& iRockets, int& iMaxRockets)
{
	const bool bIsMini = m_bMiniBuilding();

	iShells = m_iAmmoShells();
	iMaxShells = MaxAmmoShells();
	iRockets = bIsMini ? 0 : m_iAmmoRockets();
	iMaxRockets = (bIsMini || m_iUpgradeLevel() < 3) ? 0 : 20;
}

// ====================================================================================================
//  CBasePlayer member functions
//  (was Main/CBasePlayer.cpp)
// ====================================================================================================

bool CBasePlayer::IsAlive()
{
	return m_lifeState() == LIFE_ALIVE;
}

Vec3 CBasePlayer::GetShootPos()
{
	return m_vecOrigin() + m_vecViewOffset();
}

Vec3 CBasePlayer::GetEyePosition()
{
	return GetAbsOrigin() + m_vecViewOffset();
}

bool CBasePlayer::OnSolid()
{
	return m_hGroundEntity() || IsOnGround();
}

bool CBasePlayer::IsSwimming()
{
	return m_nWaterLevel() > 1;
}

bool CBasePlayer::IsUnderwater()
{
	return m_nWaterLevel() > 2;
}

// ====================================================================================================
//  CBaseProjectile member functions
//  (was Main/CBaseProjectile.cpp)
// ====================================================================================================

bool CTFProjectile_Arrow::CanHeadshot()
{
	return m_iProjectileType() == TF_PROJECTILE_ARROW || m_iProjectileType() == TF_PROJECTILE_FESTIVE_ARROW;
}

bool CTFGrenadePipebombProjectile::HasStickyEffects()
{
	return m_iType() == TF_GL_MODE_REMOTE_DETONATE || m_iType() == TF_GL_MODE_REMOTE_DETONATE_PRACTICE;
}

// ====================================================================================================
//  CTFPlayer member functions (the TF2 player class)
//  (was Main/CTFPlayer.cpp)
// ====================================================================================================

Vec3 CTFPlayer::GetEyeAngles()
{
	return { m_angEyeAnglesX(), m_angEyeAnglesY(), 0.f };
}

Vec3 CTFPlayer::GetViewOffset(bool bScale)
{
	Vec3 vOffset = GetOffset() / 2;

	if (!IsPlayer())
		return vOffset;

	if (IsDucking())
		vOffset = { 0.f, 0.f, 45.f };
	else switch (m_iClass())
		{
		case TF_CLASS_SCOUT: vOffset = { 0.f, 0.f, 65.f }; break;
		case TF_CLASS_SOLDIER: vOffset = { 0.f, 0.f, 68.f }; break;
		case TF_CLASS_PYRO: vOffset = { 0.f, 0.f, 68.f }; break;
		case TF_CLASS_DEMOMAN: vOffset = { 0.f, 0.f, 68.f }; break;
		case TF_CLASS_HEAVY: vOffset = { 0.f, 0.f, 75.f }; break;
		case TF_CLASS_ENGINEER: vOffset = { 0.f, 0.f, 68.f }; break;
		case TF_CLASS_MEDIC: vOffset = { 0.f, 0.f, 75.f }; break;
		case TF_CLASS_SNIPER: vOffset = { 0.f, 0.f, 75.f }; break;
		case TF_CLASS_SPY: vOffset = { 0.f, 0.f, 75.f }; break;
		default: vOffset = m_vecViewOffset().z ? m_vecViewOffset() : Vec3(0.f, 0.f, 72.f);
		}

	return bScale ? vOffset * m_flModelScale() : vOffset;
}

bool CTFPlayer::InCond(ETFCond eCond)
{
	switch (eCond / 32)
	{
	case 0: return m_nPlayerCond() & (1 << eCond) || _condition_bits() & (1 << eCond);
	case 1: return m_nPlayerCondEx() & (1 << (eCond - 32));
	case 2: return m_nPlayerCondEx2() & (1 << (eCond - 64));
	case 3: return m_nPlayerCondEx3() & (1 << (eCond - 96));
	case 4: return m_nPlayerCondEx4() & (1 << (eCond - 128));
	}
	return false;
}

void CTFPlayer::AddCond(ETFCond eCond)
{
	switch (eCond / 32)
	{
	case 0: m_nPlayerCond() |= (1 << eCond), _condition_bits() |= (1 << eCond); break;
	case 1: m_nPlayerCondEx() |= (1 << (eCond - 32)); break;
	case 2: m_nPlayerCondEx2() |= (1 << (eCond - 64)); break;
	case 3: m_nPlayerCondEx3() |= (1 << (eCond - 96)); break;
	case 4: m_nPlayerCondEx4() |= (1 << (eCond - 128)); break;
	}
}

void CTFPlayer::RemoveCond(ETFCond eCond)
{
	switch (eCond / 32)
	{
	case 0: m_nPlayerCond() &= ~(1 << eCond), _condition_bits() &= ~(1 << eCond); break;
	case 1: m_nPlayerCondEx() &= ~(1 << (eCond - 32)); break;
	case 2: m_nPlayerCondEx2() &= ~(1 << (eCond - 64)); break;
	case 3: m_nPlayerCondEx3() &= ~(1 << (eCond - 96)); break;
	case 4: m_nPlayerCondEx4() &= ~(1 << (eCond - 128)); break;
	}
}

bool CTFPlayer::IsAGhost()
{
	return InCond(TF_COND_HALLOWEEN_GHOST_MODE);
};
bool CTFPlayer::IsTaunting()
{
	return InCond(TF_COND_TAUNTING);
};

bool CTFPlayer::IsInvisible(float flValue)
{
	if (InCond(TF_COND_BURNING)
		|| InCond(TF_COND_BURNING_PYRO)
		|| InCond(TF_COND_MAD_MILK)
		|| InCond(TF_COND_URINE))
		return false;

	float flInvis = GetEffectiveInvisibilityLevel();
	return flInvis && flInvis >= 1.f;
}

bool CTFPlayer::IsInvulnerable()
{
	return InCond(TF_COND_INVULNERABLE)
		|| InCond(TF_COND_INVULNERABLE_CARD_EFFECT)
		|| InCond(TF_COND_INVULNERABLE_HIDE_UNLESS_DAMAGED)
		|| InCond(TF_COND_INVULNERABLE_USER_BUFF)
		|| InCond(TF_COND_PHASE);
}

bool CTFPlayer::IsUbered()
{
	return InCond(TF_COND_INVULNERABLE)
		|| InCond(TF_COND_INVULNERABLE_CARD_EFFECT)
		|| InCond(TF_COND_INVULNERABLE_HIDE_UNLESS_DAMAGED)
		|| InCond(TF_COND_INVULNERABLE_USER_BUFF);
}

bool CTFPlayer::IsCritBoosted()
{
	if (InCond(TF_COND_CRITBOOSTED)
		|| InCond(TF_COND_CRITBOOSTED_PUMPKIN)
		|| InCond(TF_COND_CRITBOOSTED_USER_BUFF)
		|| InCond(TF_COND_CRITBOOSTED_FIRST_BLOOD)
		|| InCond(TF_COND_CRITBOOSTED_BONUS_TIME)
		|| InCond(TF_COND_CRITBOOSTED_CTF_CAPTURE)
		|| InCond(TF_COND_CRITBOOSTED_ON_KILL)
		|| InCond(TF_COND_CRITBOOSTED_CARD_EFFECT)
		|| InCond(TF_COND_CRITBOOSTED_RUNE_TEMP))
		return true;

	if (auto pWeapon = m_hActiveWeapon()->As<CTFWeaponBase>())
	{
		if (auto pWeaponInfo = pWeapon->m_pWeaponInfo())
		{
			if (InCond(TF_COND_CRITBOOSTED_RAGE_BUFF) && pWeaponInfo->m_iWeaponType == TF_WPN_TYPE_PRIMARY)
				return true;
		}
	}

	return false;
}

bool CTFPlayer::IsMiniCritBoosted()
{
	return InCond(TF_COND_OFFENSEBUFF)
		|| InCond(TF_COND_ENERGY_BUFF)
		|| InCond(TF_COND_NOHEALINGDAMAGEBUFF)
		/*|| InCond(TF_COND_CRITBOOSTED_DEMO_CHARGE)*/;
}

bool CTFPlayer::IsMarked()
{
	return InCond(TF_COND_URINE)
		|| InCond(TF_COND_MARKEDFORDEATH)
		|| InCond(TF_COND_MARKEDFORDEATH_SILENT)
		|| InCond(TF_COND_PASSTIME_PENALTY_DEBUFF);
}

bool CTFPlayer::CanAttack(bool bCloak, bool bLocal)
{
	if (!IsAlive() || IsAGhost() || IsTaunting() || m_bViewingCYOAPDA()
		|| InCond(TF_COND_PHASE) || InCond(TF_COND_HALLOWEEN_KART) || InCond(TF_COND_STUNNED) && m_iStunFlags() & (TF_STUN_CONTROLS | TF_STUN_LOSER_STATE))
		return false;

	if (bCloak)
	{
		if (bLocal
			? (m_flStealthNoAttackExpire() > TICKS_TO_TIME(m_nTickBase()) && !InCond(TF_COND_STEALTHED_USER_BUFF)) || InCond(TF_COND_STEALTHED)
			: m_flInvisibility() && (InCond(TF_COND_STEALTHED) || !InCond(TF_COND_STEALTHED_USER_BUFF) && !InCond(TF_COND_STEALTHED_USER_BUFF_FADING)))
		{
			auto pWeapon = m_hActiveWeapon()->As<CTFWeaponBase>();
			if (!pWeapon || pWeapon->GetWeaponID() != TF_WEAPON_GRAPPLINGHOOK)
				return false;
		}

		if (m_bFeignDeathReady())
			return false;
	}

	auto pGameRules = I::TFGameRules();
	if (pGameRules)
	{
		switch (pGameRules->m_iRoundState())
		{
		case GR_STATE_TEAM_WIN:
			if (m_iTeamNum() != pGameRules->m_iWinningTeam())
				return false;
			break;
		case GR_STATE_BETWEEN_RNDS:
			if (m_fFlags() & FL_FROZEN)
				return false;
			break;
		case GR_STATE_GAME_OVER:
			if (m_fFlags() & FL_FROZEN || m_iTeamNum() != pGameRules->m_iWinningTeam())
				return false;
			break;
		}
	}

	if (SDK::AttribHookValue(0, "no_attack", this))
		return false;

	return true;
}

float CTFPlayer::GetCritMult()
{
	return Math::RemapVal(m_iCritMult(), 0.f, 255.f, 1.f, 4.f);
}

// ====================================================================================================
//  CTFWeaponBase member functions (weapon queries, names, icons)
//  (was Main/CTFWeaponBase.cpp)
// ====================================================================================================

bool CTFWeaponBase::HasPrimaryAmmoForShot()
{
	if (IsEnergyWeapon())
		return m_flEnergy() > 0.f;

	int iClip = m_iClip1();
	auto pOwner = m_hOwnerEntity().Get();
	return (iClip == WEAPON_NOCLIP && pOwner ? pOwner->As<CTFPlayer>()->GetAmmoCount(m_iPrimaryAmmoType()) : iClip) >= GetAmmoPerShot();
}

bool CTFWeaponBase::CanPrimaryAttack()
{
	auto pOwner = m_hOwnerEntity()->As<CTFPlayer>();
	if (!pOwner)
		return false;

	float flCurTime = TICKS_TO_TIME(pOwner->m_nTickBase());
	return m_flNextPrimaryAttack() <= flCurTime && pOwner->m_flNextAttack() <= flCurTime;
}

bool CTFWeaponBase::CanSecondaryAttack()
{
	auto pOwner = m_hOwnerEntity()->As<CTFPlayer>();
	if (!pOwner)
		return false;

	float flCurTime = TICKS_TO_TIME(pOwner->m_nTickBase());
	return m_flNextSecondaryAttack() <= flCurTime && pOwner->m_flNextAttack() <= flCurTime;
}

bool CTFWeaponBase::CanFireCriticalShot(bool bIsHeadshot)
{
	auto pOwner = m_hOwnerEntity()->As<CTFPlayer>();
	if (!pOwner)
		return false;

	int& iFOV = pOwner->m_iFOV(), nFovBackup = iFOV;
	iFOV = 70;
	bool bReturn = U::Memory.CallVirtual<428, bool>(this, bIsHeadshot, nullptr);
	iFOV = nFovBackup;
	return bReturn;
}

bool CTFWeaponBase::CanHeadshot()
{
	return GetDamageType() & DMG_USE_HITLOCATIONS && CanFireCriticalShot(true);
}

bool CTFWeaponBase::AmbassadorCanHeadshot(float flCurTime)
{
	if (GetClassID() == ETFClassID::CTFRevolver && SDK::AttribHookValue(0, "set_weapon_mode", this) == 1)
		return flCurTime - m_flLastFireTime() > 1.f;
	return false;
}

bool CTFWeaponBase::IsInReload()
{
	return m_bInReload() || m_iReloadMode() != 0;
}

//#define WEAPONDATA_USES_WEAPONMODE // would probably just be better to have a mode override

float CTFWeaponBase::GetDamage(bool bAttribHookValue)
{
	if (auto pWeaponInfo = m_pWeaponInfo())
	{
		if (!bAttribHookValue)
#ifdef WEAPONDATA_USES_WEAPONMODE
			return pWeaponInfo->GetWeaponData(m_iWeaponMode()).m_nDamage;
		return SDK::AttribHookValue(pWeaponInfo->GetWeaponData(m_iWeaponMode()).m_nDamage, "mult_dmg", this);
#else
			return pWeaponInfo->GetWeaponData(TF_WEAPON_PRIMARY_MODE).m_nDamage;
		return SDK::AttribHookValue(pWeaponInfo->GetWeaponData(TF_WEAPON_PRIMARY_MODE).m_nDamage, "mult_dmg", this);
#endif
	}
	return 0.f;
}

float CTFWeaponBase::GetFireRate(bool bAttribHookValue)
{
	if (auto pWeaponInfo = m_pWeaponInfo())
	{
		if (!bAttribHookValue)
#ifdef WEAPONDATA_USES_WEAPONMODE
			return pWeaponInfo->GetWeaponData(m_iWeaponMode()).m_flTimeFireDelay;
		return SDK::AttribHookValue(pWeaponInfo->GetWeaponData(m_iWeaponMode()).m_flTimeFireDelay, "mult_postfiredelay", this);
#else
			return pWeaponInfo->GetWeaponData(TF_WEAPON_PRIMARY_MODE).m_flTimeFireDelay;
		return SDK::AttribHookValue(pWeaponInfo->GetWeaponData(TF_WEAPON_PRIMARY_MODE).m_flTimeFireDelay, "mult_postfiredelay", this);
#endif
	}
	return 0.315f;
}

int CTFWeaponBase::GetBulletsPerShot(bool bAttribHookValue)
{
	if (auto pWeaponInfo = m_pWeaponInfo())
	{
		if (!bAttribHookValue)
#ifdef WEAPONDATA_USES_WEAPONMODE
			return pWeaponInfo->GetWeaponData(m_iWeaponMode()).m_nBulletsPerShot;
		return SDK::AttribHookValue(pWeaponInfo->GetWeaponData(m_iWeaponMode()).m_nBulletsPerShot, "mult_bullets_per_shot", this);
#else
			return pWeaponInfo->GetWeaponData(TF_WEAPON_PRIMARY_MODE).m_nBulletsPerShot;
		return SDK::AttribHookValue(pWeaponInfo->GetWeaponData(TF_WEAPON_PRIMARY_MODE).m_nBulletsPerShot, "mult_bullets_per_shot", this);
#endif
	}
	return 1;
}

int CTFWeaponBase::GetAmmoPerShot(bool bAttribHookValue)
{
	if (auto pWeaponInfo = m_pWeaponInfo())
	{
		if (!bAttribHookValue)
#ifdef WEAPONDATA_USES_WEAPONMODE
			return pWeaponInfo->GetWeaponData(m_iWeaponMode()).m_iAmmoPerShot;
		int iAmmoPerShot = SDK::AttribHookValue(0, "mod_ammo_per_shot", this);
		return iAmmoPerShot > 0 ? iAmmoPerShot : pWeaponInfo->GetWeaponData(m_iWeaponMode()).m_iAmmoPerShot;
#else
			return pWeaponInfo->GetWeaponData(TF_WEAPON_PRIMARY_MODE).m_iAmmoPerShot;
		int iAmmoPerShot = SDK::AttribHookValue(0, "mod_ammo_per_shot", this);
		return iAmmoPerShot > 0 ? iAmmoPerShot : pWeaponInfo->GetWeaponData(TF_WEAPON_PRIMARY_MODE).m_iAmmoPerShot;
#endif
	}
	return 1;
}

bool CTFWeaponBase::IsRapidFire()
{
	if (auto pWeaponInfo = m_pWeaponInfo())
#ifdef WEAPONDATA_USES_WEAPONMODE
		return pWeaponInfo->GetWeaponData(m_iWeaponMode()).m_bUseRapidFireCrits;
#else
		return pWeaponInfo->GetWeaponData(TF_WEAPON_PRIMARY_MODE).m_bUseRapidFireCrits;
#endif
	return false;
}

float CTFWeaponBase::GetSmackDelay()
{
	if (auto pWeaponInfo = m_pWeaponInfo())
#ifdef WEAPONDATA_USES_WEAPONMODE
		return pWeaponInfo->GetWeaponData(m_iWeaponMode()).m_flSmackDelay;
#else
		return pWeaponInfo->GetWeaponData(TF_WEAPON_PRIMARY_MODE).m_flSmackDelay;
#endif
	return 0.2f;
}

float CTFWeaponBase::GetRange()
{
	if (auto pWeaponInfo = m_pWeaponInfo())
#ifdef WEAPONDATA_USES_WEAPONMODE
		return pWeaponInfo->GetWeaponData(m_iWeaponMode()).m_flRange;
#else
		return pWeaponInfo->GetWeaponData(TF_WEAPON_PRIMARY_MODE).m_flRange;
#endif
	return 8192.f;
}

const wchar_t* CTFWeaponBase::GetWeaponName()
{
	auto pAttributeManager = U::Memory.CallVirtual<1, void*>(uintptr_t(this) + 3096);
	auto pCurItemData = reinterpret_cast<void*>(uintptr_t(pAttributeManager) + 144);
	return S::CEconItemView_GetItemName.Call<const wchar_t*>(pCurItemData);
}

#define ReturnTexture(string) { static CHudTexture* pTexture = H::Draw.GetIcon(string); return pTexture; }
CHudTexture* CTFWeaponBase::GetWeaponIcon() // wow this is stupid
{
	switch (m_iItemDefinitionIndex())
	{
	case Scout_m_Scattergun:
	case Scout_m_ScattergunR:
	case Scout_m_FestiveScattergun:
	case Scout_m_SilverBotkillerScattergunMkI:
	case Scout_m_GoldBotkillerScattergunMkI:
	case Scout_m_RustBotkillerScattergunMkI:
	case Scout_m_BloodBotkillerScattergunMkI:
	case Scout_m_CarbonadoBotkillerScattergunMkI:
	case Scout_m_DiamondBotkillerScattergunMkI:
	case Scout_m_SilverBotkillerScattergunMkII:
	case Scout_m_GoldBotkillerScattergunMkII:
	case Scout_m_NightTerror:
	case Scout_m_TartanTorpedo:
	case Scout_m_CountryCrusher:
	case Scout_m_BackcountryBlaster:
	case Scout_m_SpruceDeuce:
	case Scout_m_CurrentEvent:
	case Scout_m_MacabreWeb:
	case Scout_m_Nutcracker:
	case Scout_m_BlueMew:
	case Scout_m_FlowerPower:
	case Scout_m_ShottoHell:
	case Scout_m_CoffinNail:
	case Scout_m_KillerBee:
	case Scout_m_Corsair: ReturnTexture("d_scattergun");
	case Scout_m_ForceANature:
	case Scout_m_FestiveForceANature: ReturnTexture("d_force_a_nature");
	case Scout_m_TheShortstop: ReturnTexture("d_shortstop");
	case Scout_m_TheSodaPopper: ReturnTexture("d_soda_popper");
	case Scout_m_BabyFacesBlaster: ReturnTexture("d_pep_brawlerblaster");
	case Scout_m_TheBackScatter: ReturnTexture("d_back_scatter");
	case Scout_s_ScoutsPistol:
	case Scout_s_PistolR:
	case Engi_s_EngineersPistol:
	case Scout_s_RedRockRoscoe:
	case Scout_s_HickoryHolepuncher:
	case Scout_s_BlackDahlia:
	case Scout_s_MacabreWeb:
	case Scout_s_Nutcracker:
	case Scout_s_BlueMew:
	case Scout_s_ShottoHell:
	case Scout_s_Blitzkrieg:
	case Engi_s_HomemadeHeater:
	case Engi_s_LocalHero:
	case Engi_s_SandstoneSpecial:
	case Engi_s_BrainCandy:
	case Engi_s_DressedToKill: ReturnTexture("d_pistol");
	case Scout_s_BonkAtomicPunch:
	case Scout_s_FestiveBonk: ReturnTexture("d_taunt_scout"); // Bonk has no icon but there is a taunt kill that says bonk so we'll use that
	case Scout_s_Lugermorph:
	case Scout_s_VintageLugermorph: ReturnTexture("d_maxgun");
	case Scout_s_TheWinger: ReturnTexture("d_the_winger");
	case Scout_s_PrettyBoysPocketPistol: ReturnTexture("d_pep_pistol");
	case Scout_s_TheFlyingGuillotine:
	case Scout_s_TheFlyingGuillotineG: ReturnTexture("d_guillotine");
	case Scout_s_TheCAPPER: ReturnTexture("d_the_capper");
	case Scout_t_Bat:
	case Scout_t_BatR:
	case Scout_t_FestiveBat: ReturnTexture("d_bat");
	case Scout_t_TheSandman: ReturnTexture("d_sandman");
	case Scout_t_TheHolyMackerel:
	case Scout_t_FestiveHolyMackerel: ReturnTexture("d_holymackerel");
	case Scout_t_TheCandyCane: ReturnTexture("d_candy_cane");
	case Scout_t_TheBostonBasher: ReturnTexture("d_boston_basher");
	case Scout_t_SunonaStick: ReturnTexture("d_lava_bat");
	case Scout_t_TheFanOWar: ReturnTexture("d_warfan");
	case Scout_t_TheAtomizer: ReturnTexture("d_atomizer");
	case Scout_t_ThreeRuneBlade: ReturnTexture("d_scout_sword");
	case Scout_t_UnarmedCombat: ReturnTexture("d_unarmed_combat");
	case Scout_t_TheWrapAssassin: ReturnTexture("d_wrap_assassin");
	case Scout_t_Batsaber: ReturnTexture("d_batsaber");
	case Soldier_m_RocketLauncher:
	case Soldier_m_RocketLauncherR:
	case Soldier_m_FestiveRocketLauncher:
	case Soldier_m_RocketJumper:
	case Soldier_m_SilverBotkillerRocketLauncherMkI:
	case Soldier_m_GoldBotkillerRocketLauncherMkI:
	case Soldier_m_RustBotkillerRocketLauncherMkI:
	case Soldier_m_BloodBotkillerRocketLauncherMkI:
	case Soldier_m_CarbonadoBotkillerRocketLauncherMkI:
	case Soldier_m_DiamondBotkillerRocketLauncherMkI:
	case Soldier_m_SilverBotkillerRocketLauncherMkII:
	case Soldier_m_GoldBotkillerRocketLauncherMkII:
	case Soldier_m_WoodlandWarrior:
	case Soldier_m_SandCannon:
	case Soldier_m_AmericanPastoral:
	case Soldier_m_SmalltownBringdown:
	case Soldier_m_ShellShocker:
	case Soldier_m_AquaMarine:
	case Soldier_m_Autumn:
	case Soldier_m_BlueMew:
	case Soldier_m_BrainCandy:
	case Soldier_m_CoffinNail: // shared with Soldier_m_CoffinNail
	case Soldier_m_HighRollers:
	case Soldier_m_Warhawk: ReturnTexture("d_tf_projectile_rocket");
	case Soldier_m_TheDirectHit: ReturnTexture("d_rocketlauncher_directhit");
	case Soldier_m_TheBlackBox:
	case Soldier_m_FestiveBlackBox: ReturnTexture("d_blackbox");
	case Soldier_m_TheLibertyLauncher: ReturnTexture("d_liberty_launcher");
	case Soldier_m_TheCowMangler5000: ReturnTexture("d_cow_mangler");
	case Soldier_m_TheOriginal: ReturnTexture("d_quake_rl");
	case Soldier_m_TheBeggarsBazooka: ReturnTexture("d_dumpster_device");
	case Soldier_m_TheAirStrike: ReturnTexture("d_airstrike");
	case Soldier_s_SoldiersShotgun:
	case Soldier_s_ShotgunR:
	case Soldier_s_FestiveShotgun:
	case Pyro_s_PyrosShotgun:
	case Heavy_s_HeavysShotgun:
	case Engi_m_EngineersShotgun:
	case Soldier_s_BackwoodsBoomstick:
	case Soldier_s_RusticRuiner:
	case Soldier_s_CivicDuty:
	case Soldier_s_LightningRod:
	case Soldier_s_Autumn:
	case Soldier_s_FlowerPower:
	case Soldier_s_CoffinNail:
	case Soldier_s_DressedtoKill:
	case Soldier_s_RedBear: ReturnTexture("d_shotgun_soldier");
	case Soldier_s_TheReserveShooter: ReturnTexture("d_reserve_shooter");
	case Soldier_s_TheRighteousBison: ReturnTexture("d_righteous_bison");
	case Soldier_s_PanicAttack: ReturnTexture("d_panic_attack");
	case Soldier_t_Shovel:
	case Soldier_t_ShovelR: ReturnTexture("d_shovel");
	case Soldier_t_TheEqualizer:
	case Soldier_t_TheEscapePlan: ReturnTexture("d_pickaxe");
	case Soldier_t_ThePainTrain: ReturnTexture("d_paintrain");
	case Soldier_t_TheHalfZatoichi: ReturnTexture("d_demokatana");
	case Soldier_t_TheMarketGardener: ReturnTexture("d_market_gardener");
	case Soldier_t_TheDisciplinaryAction: ReturnTexture("d_disciplinary_action");
	case Pyro_m_FlameThrower:
	case Pyro_m_FlameThrowerR:
	case Pyro_m_FestiveFlameThrower:
	case Pyro_m_SilverBotkillerFlameThrowerMkI:
	case Pyro_m_GoldBotkillerFlameThrowerMkI:
	case Pyro_m_RustBotkillerFlameThrowerMkI:
	case Pyro_m_BloodBotkillerFlameThrowerMkI:
	case Pyro_m_CarbonadoBotkillerFlameThrowerMkI:
	case Pyro_m_DiamondBotkillerFlameThrowerMkI:
	case Pyro_m_SilverBotkillerFlameThrowerMkII:
	case Pyro_m_GoldBotkillerFlameThrowerMkII:
	case Pyro_m_ForestFire:
	case Pyro_m_BarnBurner:
	case Pyro_m_BovineBlazemaker:
	case Pyro_m_EarthSkyandFire:
	case Pyro_m_FlashFryer:
	case Pyro_m_TurbineTorcher:
	case Pyro_m_Autumn:
	case Pyro_m_PumpkinPatch:
	case Pyro_m_Nutcracker:
	case Pyro_m_Balloonicorn:
	case Pyro_m_Rainbow:
	case Pyro_m_CoffinNail:
	case Pyro_m_Warhawk: ReturnTexture("d_flamethrower");
	case Pyro_m_TheBackburner:
	case Pyro_m_FestiveBackburner: ReturnTexture("d_backburner");
	case Pyro_m_TheDegreaser: ReturnTexture("d_degreaser");
	case Pyro_m_ThePhlogistinator: ReturnTexture("d_phlogistinator");
	case Pyro_m_TheRainblower: ReturnTexture("d_rainblower");
	case Pyro_m_DragonsFury: ReturnTexture("d_dragons_fury");
	case Pyro_s_TheFlareGun:
	case Pyro_s_FestiveFlareGun: ReturnTexture("d_flaregun");
	case Pyro_s_TheDetonator: ReturnTexture("d_detonator");
	case Pyro_s_TheManmelter: ReturnTexture("d_manmelter");
	case Pyro_s_TheScorchShot: ReturnTexture("d_scorch_shot");
	case Pyro_s_ThermalThruster: ReturnTexture("d_rocketpack");
	case Pyro_t_FireAxe:
	case Pyro_t_FireAxeR: ReturnTexture("d_fireaxe");
	case Pyro_t_TheAxtinguisher:
	case Pyro_t_TheFestiveAxtinguisher: ReturnTexture("d_axtinguisher");
	case Pyro_t_Homewrecker: ReturnTexture("d_sledgehammer");
	case Pyro_t_ThePowerjack: ReturnTexture("d_powerjack");
	case Pyro_t_TheBackScratcher: ReturnTexture("d_back_scratcher");
	case Pyro_t_SharpenedVolcanoFragment: ReturnTexture("d_lava_axe");
	case Pyro_t_ThePostalPummeler: ReturnTexture("d_mailbox");
	case Pyro_t_TheMaul: ReturnTexture("d_the_maul");
	case Pyro_t_TheThirdDegree: ReturnTexture("d_thirddegree");
	case Pyro_t_TheLollichop: ReturnTexture("d_lollichop");
	case Pyro_t_NeonAnnihilator:
	case Pyro_t_NeonAnnihilatorG: ReturnTexture("d_annihilator");
	case Pyro_t_HotHand: ReturnTexture("d_hot_hand");
	case Demoman_m_GrenadeLauncher:
	case Demoman_m_GrenadeLauncherR:
	case Demoman_m_FestiveGrenadeLauncher:
	case Demoman_m_Autumn:
	case Demoman_m_MacabreWeb:
	case Demoman_m_Rainbow:
	case Demoman_m_SweetDreams:
	case Demoman_m_CoffinNail:
	case Demoman_m_TopShelf:
	case Demoman_m_Warhawk:
	case Demoman_m_ButcherBird: ReturnTexture("d_tf_projectile_pipe");
	case Demoman_m_TheLochnLoad: ReturnTexture("d_loch_n_load");
	case Demoman_m_TheLooseCannon: ReturnTexture("d_loose_cannon_explosion");
	case Demoman_m_TheIronBomber: ReturnTexture("d_iron_bomber");
	case Demoman_s_StickybombLauncher:
	case Demoman_s_StickybombLauncherR:
	case Demoman_s_FestiveStickybombLauncher:
	case Demoman_s_StickyJumper:
	case Demoman_s_SilverBotkillerStickybombLauncherMkI:
	case Demoman_s_GoldBotkillerStickybombLauncherMkI:
	case Demoman_s_RustBotkillerStickybombLauncherMkI:
	case Demoman_s_BloodBotkillerStickybombLauncherMkI:
	case Demoman_s_CarbonadoBotkillerStickybombLauncherMkI:
	case Demoman_s_DiamondBotkillerStickybombLauncherMkI:
	case Demoman_s_SilverBotkillerStickybombLauncherMkII:
	case Demoman_s_GoldBotkillerStickybombLauncherMkII:
	case Demoman_s_SuddenFlurry:
	case Demoman_s_CarpetBomber:
	case Demoman_s_BlastedBombardier:
	case Demoman_s_RooftopWrangler:
	case Demoman_s_LiquidAsset:
	case Demoman_s_PinkElephant:
	case Demoman_s_Autumn:
	case Demoman_s_PumpkinPatch:
	case Demoman_s_MacabreWeb:
	case Demoman_s_SweetDreams:
	case Demoman_s_CoffinNail:
	case Demoman_s_DressedtoKill:
	case Demoman_s_Blitzkrieg: ReturnTexture("d_tf_projectile_pipe_remote");
	case Demoman_s_TheScottishResistance: ReturnTexture("d_sticky_resistance");
	case Demoman_s_TheCharginTarge:
	case Demoman_s_FestiveTarge: ReturnTexture("d_demoshield");
	case Demoman_s_TheSplendidScreen: ReturnTexture("d_splendid_screen");
	case Demoman_s_TheTideTurner: ReturnTexture("d_tide_turner");
	case Demoman_s_TheQuickiebombLauncher: ReturnTexture("d_quickiebomb_launcher");
	case Demoman_t_Bottle:
	case Demoman_t_BottleR: ReturnTexture("d_bottle");
	case Demoman_t_TheEyelander:
	case Demoman_t_FestiveEyelander: ReturnTexture("d_sword");
	case Demoman_t_TheScotsmansSkullcutter: ReturnTexture("d_battleaxe");
	case Demoman_t_HorselessHeadlessHorsemannsHeadtaker: ReturnTexture("d_headtaker");
	case Demoman_t_UllapoolCaber: ReturnTexture("d_ullapool_caber_explosion");
	case Demoman_t_TheClaidheamhMor: ReturnTexture("d_claidheamohmor");
	case Demoman_t_ThePersianPersuader: ReturnTexture("d_persian_persuader");
	case Demoman_t_NessiesNineIron: ReturnTexture("d_nessieclub");
	case Demoman_t_TheScottishHandshake: ReturnTexture("d_scotland_shard");
	case Heavy_m_Minigun:
	case Heavy_m_MinigunR:
	case Heavy_m_FestiveMinigun:
	case Heavy_m_SilverBotkillerMinigunMkI:
	case Heavy_m_GoldBotkillerMinigunMkI:
	case Heavy_m_RustBotkillerMinigunMkI:
	case Heavy_m_BloodBotkillerMinigunMkI:
	case Heavy_m_CarbonadoBotkillerMinigunMkI:
	case Heavy_m_DiamondBotkillerMinigunMkI:
	case Heavy_m_SilverBotkillerMinigunMkII:
	case Heavy_m_GoldBotkillerMinigunMkII:
	case Heavy_m_KingoftheJungle:
	case Heavy_m_IronWood:
	case Heavy_m_AntiqueAnnihilator:
	case Heavy_m_WarRoom:
	case Heavy_m_CitizenPain:
	case Heavy_m_BrickHouse:
	case Heavy_m_MacabreWeb:
	case Heavy_m_PumpkinPatch:
	case Heavy_m_Nutcracker:
	case Heavy_m_BrainCandy:
	case Heavy_m_MisterCuddles:
	case Heavy_m_CoffinNail:
	case Heavy_m_DressedtoKill:
	case Heavy_m_TopShelf:
	case Heavy_m_ButcherBird: ReturnTexture("d_minigun");
	case Heavy_m_Natascha: ReturnTexture("d_natascha");
	case Heavy_m_IronCurtain:
	case Heavy_m_Deflector_mvm: ReturnTexture("d_iron_curtain");
	case Heavy_m_TheBrassBeast: ReturnTexture("d_brass_beast");
	case Heavy_m_Tomislav: ReturnTexture("d_tomislav");
	case Heavy_m_TheHuoLongHeater:
	case Heavy_m_TheHuoLongHeaterG: ReturnTexture("d_long_heatmaker");
	case Heavy_s_TheFamilyBusiness: ReturnTexture("d_family_business");
	case Heavy_t_Fists:
	case Heavy_t_FistsR: ReturnTexture("d_fists");
	case Heavy_t_TheKillingGlovesofBoxing: ReturnTexture("d_gloves");
	case Heavy_t_GlovesofRunningUrgently:
	case Heavy_t_FestiveGlovesofRunningUrgently:
	case Heavy_t_GlovesofRunningUrgentlyMvM: ReturnTexture("d_gloves_running_urgently");
	case Heavy_t_WarriorsSpirit: ReturnTexture("d_warrior_spirit");
	case Heavy_t_FistsofSteel: ReturnTexture("d_steel_fists");
	case Heavy_t_TheEvictionNotice: ReturnTexture("d_eviction_notice");
	case Heavy_t_ApocoFists: ReturnTexture("d_apocofists");
	case Heavy_t_TheHolidayPunch: ReturnTexture("d_holiday_punch");
	case Heavy_t_TheBreadBite: ReturnTexture("d_bread_bite");
	case Engi_m_TheFrontierJustice:
	case Engi_m_FestiveFrontierJustice: ReturnTexture("d_frontier_kill");
	case Engi_m_TheWidowmaker: ReturnTexture("d_widowmaker");
	case Engi_m_ThePomson6000: ReturnTexture("d_pomson");
	case Engi_m_TheRescueRanger: ReturnTexture("d_rescue_ranger");
	case Engi_s_TheWrangler:
	case Engi_s_FestiveWrangler: ReturnTexture("d_wrangler_kill");
	case Engi_s_TheShortCircuit: ReturnTexture("d_short_circuit");
	case Engi_s_TheGigarCounter: ReturnTexture("d_giger_counter");
	case Engi_t_Wrench:
	case Engi_t_WrenchR:
	case Engi_t_FestiveWrench:
	case Engi_t_GoldenWrench:
	case Engi_t_SilverBotkillerWrenchMkI:
	case Engi_t_GoldBotkillerWrenchMkI:
	case Engi_t_RustBotkillerWrenchMkI:
	case Engi_t_BloodBotkillerWrenchMkI:
	case Engi_t_CarbonadoBotkillerWrenchMkI:
	case Engi_t_DiamondBotkillerWrenchMkI:
	case Engi_t_SilverBotkillerWrenchMkII:
	case Engi_t_GoldBotkillerWrenchMkII:
	case Engi_t_Nutcracker:
	case Engi_t_Autumn:
	case Engi_t_Boneyard:
	case Engi_t_DressedtoKill:
	case Engi_t_TopShelf:
	case Engi_t_TorquedtoHell:
	case Engi_t_Airwolf: ReturnTexture("d_wrench");
	case Engi_t_TheGunslinger: ReturnTexture("d_robot_arm_kill");
	case Engi_t_TheSouthernHospitality: ReturnTexture("d_southern_comfort_kill");
	case Engi_t_TheJag: ReturnTexture("d_wrench_jag");
	case Engi_t_TheEurekaEffect: ReturnTexture("d_eureka_effect");
	case Medic_m_SyringeGun:
	case Medic_m_SyringeGunR: ReturnTexture("d_syringegun_medic");
	case Medic_m_TheBlutsauger: ReturnTexture("d_blutsauger");
	case Medic_m_CrusadersCrossbow:
	case Medic_m_FestiveCrusadersCrossbow: ReturnTexture("d_crusaders_crossbow");
	case Medic_m_TheOverdose: ReturnTexture("d_proto_syringe");
	case Medic_t_Bonesaw:
	case Medic_t_BonesawR:
	case Medic_t_FestiveBonesaw: ReturnTexture("d_bonesaw");
	case Medic_t_TheUbersaw:
	case Medic_t_FestiveUbersaw: ReturnTexture("d_ubersaw");
	case Medic_t_TheVitaSaw: ReturnTexture("d_battleneedle");
	case Medic_t_Amputator: ReturnTexture("d_amputator");
	case Medic_t_TheSolemnVow: ReturnTexture("d_solemn_vow");
	case Sniper_m_SniperRifle:
	case Sniper_m_SniperRifleR:
	case Sniper_m_FestiveSniperRifle:
	case Sniper_m_TheAWPerHand:
	case Sniper_m_SilverBotkillerSniperRifleMkI:
	case Sniper_m_GoldBotkillerSniperRifleMkI:
	case Sniper_m_RustBotkillerSniperRifleMkI:
	case Sniper_m_BloodBotkillerSniperRifleMkI:
	case Sniper_m_CarbonadoBotkillerSniperRifleMkI:
	case Sniper_m_DiamondBotkillerSniperRifleMkI:
	case Sniper_m_SilverBotkillerSniperRifleMkII:
	case Sniper_m_GoldBotkillerSniperRifleMkII:
	case Sniper_m_NightOwl:
	case Sniper_m_PurpleRange:
	case Sniper_m_LumberFromDownUnder:
	case Sniper_m_ShotintheDark:
	case Sniper_m_Bogtrotter:
	case Sniper_m_Thunderbolt:
	case Sniper_m_PumpkinPatch:
	case Sniper_m_Boneyard:
	case Sniper_m_Wildwood:
	case Sniper_m_Balloonicorn:
	case Sniper_m_Rainbow:
	case Sniper_m_CoffinNail:
	case Sniper_m_DressedtoKill: ReturnTexture("d_headshot");
	case Sniper_m_TheHuntsman:
	case Sniper_m_FestiveHuntsman:
	case Sniper_m_TheFortifiedCompound: ReturnTexture("d_huntsman");
	case Sniper_m_TheSydneySleeper: ReturnTexture("d_sydney_sleeper");
	case Sniper_m_TheBazaarBargain: ReturnTexture("d_bazaar_bargain");
	case Sniper_m_TheMachina: ReturnTexture("d_machina");
	case Sniper_m_TheHitmansHeatmaker: ReturnTexture("d_pro_rifle");
	case Sniper_m_TheClassic: ReturnTexture("d_the_classic");
	case Sniper_m_ShootingStar: ReturnTexture("d_shooting_star");
	case Sniper_s_SMG:
	case Sniper_s_SMGR:
	case Sniper_s_FestiveSMG:
	case Sniper_s_WoodsyWidowmaker:
	case Sniper_s_PlaidPotshotter:
	case Sniper_s_TreadplateTormenter:
	case Sniper_s_TeamSprayer:
	case Sniper_s_LowProfile:
	case Sniper_s_Wildwood:
	case Sniper_s_BlueMew:
	case Sniper_s_HighRollers:
	case Sniper_s_Blitzkrieg: ReturnTexture("d_smg");
	case Sniper_s_TheCleanersCarbine: ReturnTexture("d_pro_smg");
	case Sniper_t_Kukri:
	case Sniper_t_KukriR: ReturnTexture("d_club");
	case Sniper_t_TheTribalmansShiv: ReturnTexture("d_tribalkukri");
	case Sniper_t_TheBushwacka: ReturnTexture("d_bushwacka");
	case Sniper_t_TheShahanshah: ReturnTexture("d_shahanshah");
	case Spy_m_Revolver:
	case Spy_m_RevolverR:
	case Spy_m_FestiveRevolver:
	case Spy_m_PsychedelicSlugger:
	case Spy_m_OldCountry:
	case Spy_m_Mayor:
	case Spy_m_DeadReckoner:
	//case Spy_m_Boneyard: // shared with Spy_t_Boneyard
	case Spy_m_Wildwood:
	case Spy_m_MacabreWeb:
	case Spy_m_FlowerPower:
	case Spy_m_TopShelf:
	//case Spy_m_CoffinNail: // shared with Soldier_m_CoffinNail
	case Spy_m_Blitzkrieg: ReturnTexture("d_revolver");
	case Spy_m_TheAmbassador:
	case Spy_m_FestiveAmbassador: ReturnTexture("d_ambassador");
	case Spy_m_BigKill: ReturnTexture("d_samrevolver");
	case Spy_m_LEtranger: ReturnTexture("d_letranger");
	case Spy_m_TheEnforcer: ReturnTexture("d_enforcer");
	case Spy_m_TheDiamondback: ReturnTexture("d_diamondback");
	case Spy_s_Sapper:
	case Spy_s_SapperR:
	case Spy_s_FestiveSapper: ReturnTexture("d_obj_attachment_sapper");
	case Spy_s_TheRedTapeRecorder:
	case Spy_s_TheRedTapeRecorderG: ReturnTexture("d_recorder");
	case Spy_s_TheApSapG: ReturnTexture("d_psapper");
	case Spy_s_TheSnackAttack: ReturnTexture("d_snack_attack");
	case Spy_t_Knife:
	case Spy_t_KnifeR:
	case Spy_t_FestiveKnife:
	case Spy_t_SilverBotkillerKnifeMkI:
	case Spy_t_GoldBotkillerKnifeMkI:
	case Spy_t_RustBotkillerKnifeMkI:
	case Spy_t_BloodBotkillerKnifeMkI:
	case Spy_t_CarbonadoBotkillerKnifeMkI:
	case Spy_t_DiamondBotkillerKnifeMkI:
	case Spy_t_SilverBotkillerKnifeMkII:
	case Spy_t_GoldBotkillerKnifeMkII:
	case Spy_t_Boneyard:
	case Spy_t_BlueMew:
	case Spy_t_BrainCandy:
	case Spy_t_StabbedtoHell:
	case Spy_t_DressedtoKill:
	case Spy_t_TopShelf:
	case Spy_t_Blitzkrieg:
	case Spy_t_Airwolf: ReturnTexture("d_knife");
	case Spy_t_YourEternalReward: ReturnTexture("d_eternal_reward");
	case Spy_t_ConniversKunai: ReturnTexture("d_kunai");
	case Spy_t_TheBigEarner: ReturnTexture("d_big_earner");
	case Spy_t_TheWangaPrick: ReturnTexture("d_voodoo_pin");
	case Spy_t_TheSharpDresser: ReturnTexture("d_sharp_dresser");
	case Spy_t_TheSpycicle: ReturnTexture("d_spy_cicle");
	case Spy_t_TheBlackRose: ReturnTexture("d_black_rose");
	case Spy_d_DisguiseKitPDA: ReturnTexture("hud_spy_disguise_menu_icon");
	case Misc_t_FryingPan:
	case Misc_t_GoldFryingPan: ReturnTexture("d_fryingpan");
	case Misc_t_TheConscientiousObjector: ReturnTexture("d_nonnonviolent_protest");
	case Misc_t_TheBatOuttaHell: ReturnTexture("d_skull");
	case Misc_t_TheFreedomStaff: ReturnTexture("d_freedom_staff");
	case Misc_t_TheMemoryMaker: ReturnTexture("d_memory_maker");
	case Misc_t_TheHamShank: ReturnTexture("d_ham_shank");
	case Misc_t_TheNecroSmasher: ReturnTexture("d_necro_smasher");
	case Misc_t_TheCrossingGuard: ReturnTexture("d_crossing_guard");
	case Misc_t_PrinnyMachete: ReturnTexture("d_prinny_machete");
	}
	ReturnTexture("d_skull");
}

int CWeaponMedigun::GetMedigunType()
{
	return SDK::AttribHookValue(0, "set_weapon_mode", this);
}

MedigunChargeTypes CWeaponMedigun::GetChargeType()
{
	int iTmp = SDK::AttribHookValue(MEDIGUN_CHARGE_INVULN, "set_charge_type", this);
	if (GetMedigunType() == MEDIGUN_RESIST)
		iTmp += m_nChargeResistType();

	return MedigunChargeTypes(iTmp);
}

medigun_resist_types_t CWeaponMedigun::GetResistType()
{
	int nCurrentActiveResist = (GetChargeType() - MEDIGUN_CHARGE_BULLET_RESIST);
	nCurrentActiveResist = nCurrentActiveResist % MEDIGUN_NUM_RESISTS;
	return medigun_resist_types_t(nCurrentActiveResist);
}

int CTFPipebombLauncher::GetDetonateType()
{
	return SDK::AttribHookValue(0, "set_detonate_mode", this);
}

int CTFSniperRifle::GetRifleType()
{
	return SDK::AttribHookValue(0, "set_weapon_mode", this);
}

float CTFSniperRifle::GetHeadshotMult(CTFPlayer* pTarget)
{
	auto fGetMainMult = [&]()
	{
		auto pOwner = m_hOwnerEntity()->As<CTFPlayer>();
		if (pOwner && pOwner->IsCritBoosted())
			return 3.f;

		if (GetRifleType() == RIFLE_JARATE)
		{
			if (SDK::AttribHookValue(0, "jarate_duration", this) > 0)
				return 1.36f;

			if (pOwner && pOwner->IsMiniCritBoosted()
				|| pTarget && (pTarget->InCond(TF_COND_URINE) || pTarget->InCond(TF_COND_MARKEDFORDEATH)))
				return 1.36f;

			return 1.f;
		}

		return 3.f;
	};

	float flMult = SDK::AttribHookValue(fGetMainMult(), "mult_dmg", this);
	if (m_flChargedDamage() == 150.f)
		flMult = SDK::AttribHookValue(flMult, "sniper_full_charge_damage_bonus", this);
	return flMult;
}

float CTFSniperRifle::GetBodyshotMult(CTFPlayer* pTarget)
{
	auto fGetMainMult = [&]()
	{
		auto pOwner = m_hOwnerEntity()->As<CTFPlayer>();
		if (pOwner && pOwner->IsCritBoosted())
			return 3.f;

		if (pOwner && pOwner->IsMiniCritBoosted()
			|| pTarget && (pTarget->InCond(TF_COND_URINE) || pTarget->InCond(TF_COND_MARKEDFORDEATH)))
			return 1.36f;

		return 1.f;
	};

	float flMult = SDK::AttribHookValue(fGetMainMult(), "mult_dmg", this);
	flMult = SDK::AttribHookValue(flMult, "bodyshot_damage_modify", this);
	if (m_flChargedDamage() == 150.f)
		flMult = SDK::AttribHookValue(flMult, "sniper_full_charge_damage_bonus", this);
	return flMult;
}

int CTFGrenadeLauncher::GetDetonateType()
{
	return SDK::AttribHookValue(0, "set_detonate_mode", this);
}

int CTFFlareGun::GetFlareGunType()
{
	return SDK::AttribHookValue(0, "set_weapon_mode", this);
}

#undef ReturnTexture

// ====================================================================================================
//  Network message classes (CLC_* / NET_*): ToString and bit (de)serialization
//  (was Main/INetMessage.cpp)
// ====================================================================================================

#define NETMSG_TYPE_BITS 6
#define NUM_NEW_COMMAND_BITS 4
#define NUM_BACKUP_COMMAND_BITS 3

const char* CLC_Move::ToString(void) const { return "CLC_Move"; }

bool CLC_Move::WriteToBuffer(bf_write& buffer)
{
    buffer.WriteUBitLong(GetType(), NETMSG_TYPE_BITS);
    m_nLength = m_DataOut.GetNumBitsWritten();

    buffer.WriteUBitLong(m_nNewCommands, NUM_NEW_COMMAND_BITS);
    buffer.WriteUBitLong(m_nBackupCommands, NUM_BACKUP_COMMAND_BITS);

    buffer.WriteWord(m_nLength);

    return buffer.WriteBits(m_DataOut.GetData(), m_nLength);
}

bool CLC_Move::ReadFromBuffer(bf_read& buffer)
{
    m_nNewCommands = buffer.ReadUBitLong(NUM_NEW_COMMAND_BITS);
    m_nBackupCommands = buffer.ReadUBitLong(NUM_BACKUP_COMMAND_BITS);
    m_nLength = buffer.ReadWord();
    m_DataIn = buffer;
    return buffer.SeekRelative(m_nLength);
}

const char* NET_SetConVar::ToString() const
{
    return std::format("{}: {} cvars, \"{}\"=\"{}\"", GetName(), m_ConVars.Count(), m_ConVars[0].Name, m_ConVars[0].Value).c_str();
}

bool NET_SetConVar::WriteToBuffer(bf_write& buffer)
{
    buffer.WriteUBitLong(GetType(), NETMSG_TYPE_BITS);

    int numvars = m_ConVars.Count();

    buffer.WriteByte(numvars);

    for (int i = 0; i < numvars; i++)
    {
        CVar_t* var = &m_ConVars[i];
        buffer.WriteString(var->Name);
        buffer.WriteString(var->Value);
    }

    return !buffer.IsOverflowed();
}

bool NET_SetConVar::ReadFromBuffer(bf_read& buffer)
{
    int numvars = buffer.ReadByte();

    m_ConVars.RemoveAll();

    for (int i = 0; i < numvars; i++)
    {
        CVar_t var;
        buffer.ReadString(var.Name, sizeof(var.Name));
        buffer.ReadString(var.Value, sizeof(var.Value));
        m_ConVars.AddToTail(var);
    }
    return !buffer.IsOverflowed();
}

bool NET_SignonState::WriteToBuffer(bf_write& buffer)
{
    buffer.WriteUBitLong(GetType(), 6);
    buffer.WriteByte(m_nSignonState);
    buffer.WriteLong(m_nSpawnCount);

    return !buffer.IsOverflowed();
}

bool NET_SignonState::ReadFromBuffer(bf_read& buffer)
{
    /*
    m_nSignonState = buffer.ReadByte();
    m_nSpawnCount = buffer.ReadLong();
    */
    return true;
}

const char* NET_SignonState::ToString(void) const
{
    return std::format("net_SignonState: state {}, count {}", m_nSignonState, m_nSpawnCount).c_str();
}

#define NET_TICK_SCALEUP	100000.0f

bool NET_Tick::WriteToBuffer(bf_write& buffer)
{
    buffer.WriteUBitLong(GetType(), NETMSG_TYPE_BITS);
    buffer.WriteLong(m_nTick);
    buffer.WriteUBitLong(std::clamp((int)(NET_TICK_SCALEUP * m_flHostFrameTime), 0, 65535), 16);
    buffer.WriteUBitLong(std::clamp((int)(NET_TICK_SCALEUP * m_flHostFrameTimeStdDeviation), 0, 65535), 16);
    return !buffer.IsOverflowed();
}

bool NET_Tick::ReadFromBuffer(bf_read& buffer)
{
    m_nTick = buffer.ReadLong();
    m_flHostFrameTime = (float)buffer.ReadUBitLong(16) / NET_TICK_SCALEUP;
    m_flHostFrameTimeStdDeviation = (float)buffer.ReadUBitLong(16) / NET_TICK_SCALEUP;
    return !buffer.IsOverflowed();
}


const char* NET_Tick::ToString(void) const
{
    return std::format("{}: tick {}", GetName(), m_nTick).c_str();
}

const char* CLC_VoiceData::ToString(void) const
{
    return std::format("{}: {} bytes", GetName(), static_cast<int>(m_nLength * 0.125f)).c_str();
}


bool CLC_VoiceData::WriteToBuffer(bf_write& buffer)
{
    buffer.WriteUBitLong(GetType(), NETMSG_TYPE_BITS);
    m_nLength = m_DataOut.GetNumBitsWritten();
    buffer.WriteWord(m_nLength); // length in bits

    return buffer.WriteBits(m_DataOut.GetBasePointer(), m_nLength);
}

bool CLC_VoiceData::ReadFromBuffer(bf_read& buffer)
{
    m_nLength = buffer.ReadWord(); // length in bits
    m_DataIn = buffer;

    return buffer.SeekRelative(m_nLength);
}

bool CLC_BaselineAck::WriteToBuffer(bf_write& buffer)
{
    buffer.WriteUBitLong(GetType(), NETMSG_TYPE_BITS);
    buffer.WriteLong(m_nBaselineTick);
    buffer.WriteUBitLong(m_nBaselineNr, 1);
    return !buffer.IsOverflowed();
}

bool CLC_BaselineAck::ReadFromBuffer(bf_read& buffer)
{

    m_nBaselineTick = buffer.ReadLong();
    m_nBaselineNr = buffer.ReadUBitLong(1);
    return !buffer.IsOverflowed();
}

const char* CLC_BaselineAck::ToString(void) const
{
    return std::format("{}: tick {}", GetName(), m_nBaselineTick).c_str();
}

#undef NETMSG_TYPE_BITS
#undef NUM_NEW_COMMAND_BITS
#undef NUM_BACKUP_COMMAND_BITS
#undef NET_TICK_SCALEUP

// ====================================================================================================
//  KeyValues - Valve's text key/value tree
//  (was Main/KeyValues.cpp)
// ====================================================================================================

#define Q_ARRAYSIZE(A) (sizeof(A)/sizeof((A)[0]))

static int UnicodeToUTF8(const wchar_t* unicode, char* ansi, int ansiBufferSize)
{
	int result = WideCharToMultiByte(CP_UTF8, 0, unicode, -1, ansi, ansiBufferSize, NULL, NULL);
	ansi[ansiBufferSize - 1] = 0;
	return result;
}

static int UTF8ToUnicode(const char* ansi, wchar_t* unicode, int unicodeBufferSizeInBytes)
{
	int chars = MultiByteToWideChar(CP_UTF8, 0, ansi, -1, unicode, unicodeBufferSizeInBytes / sizeof(wchar_t));
	unicode[(unicodeBufferSizeInBytes / sizeof(wchar_t)) - 1] = 0;
	return chars;
}

KeyValues::KeyValues(const char* name)
{
	Initialize(name);
}

void KeyValues::Initialize(const char* name)
{
	S::KeyValues_Initialize.Call<KeyValues*>(this, name);
}

bool KeyValues::LoadFromBuffer(char const* resourceName, const char* pBuffer, void* pFileSystem, const char* pPathID)
{
	return S::KeyValues_LoadFromBuffer.Call<bool>(this, resourceName, pBuffer, pFileSystem, pPathID);
}

void* KeyValues::operator new(size_t iAllocSize)
{
	return I::KeyValuesSystem->AllocKeyValuesMemory((int)iAllocSize);
}

void* KeyValues::operator new(size_t iAllocSize, int nBlockUse, const char* pFileName, int nLine)
{
	void* p = I::KeyValuesSystem->AllocKeyValuesMemory((int)iAllocSize);
	return p;
}

void KeyValues::operator delete(void* pMem)
{
	I::KeyValuesSystem->FreeKeyValuesMemory(pMem);
}

void KeyValues::operator delete(void* pMem, int nBlockUse, const char* pFileName, int nLine)
{
	I::KeyValuesSystem->FreeKeyValuesMemory(pMem);
}

KeyValues *KeyValues::FindKey(const char *keyName, bool bCreate)
{
	return S::KeyValues_FindKey.Call<KeyValues*>(this, keyName, bCreate);
}

const char* KeyValues::GetName() const
{
	return S::KeyValues_GetStringForSymbolClassic.Call<const char*>(m_iKeyName);
}

void KeyValues::SetName(const char* setName)
{
	m_iKeyName = S::KeyValues_GetSymbolForStringClassic.Call<int>(setName, true);
}

int KeyValues::GetInt(const char* keyName, int defaultValue)
{
	KeyValues* dat = FindKey(keyName, false);
	if (dat)
	{
		switch (dat->m_iDataType)
		{
		case TYPE_STRING:
			return atoi(dat->m_sValue);
		case TYPE_WSTRING:
			return _wtoi(dat->m_wsValue);
		case TYPE_FLOAT:
			return (int)dat->m_flValue;
		case TYPE_UINT64:
			return 0;
		case TYPE_INT:
		case TYPE_PTR:
		default:
			return dat->m_iValue;
		};
	}
	return defaultValue;
}

uint64_t KeyValues::GetUint64(const char* keyName, uint64_t defaultValue)
{
	KeyValues* dat = FindKey(keyName, false);
	if (dat)
	{
		switch (dat->m_iDataType)
		{
		case TYPE_STRING:
			return (uint64_t)_atoi64(dat->m_sValue);
		case TYPE_WSTRING:
			return _wtoi64(dat->m_wsValue);
		case TYPE_FLOAT:
			return (int)dat->m_flValue;
		case TYPE_UINT64:
			return *((uint64_t*)dat->m_sValue);
		case TYPE_INT:
		case TYPE_PTR:
		default:
			return dat->m_iValue;
		};
	}
	return defaultValue;
}

float KeyValues::GetFloat(const char* keyName, float defaultValue)
{
	KeyValues* dat = FindKey(keyName, false);
	if (dat)
	{
		switch (dat->m_iDataType)
		{
		case TYPE_STRING:
			return (float)atof(dat->m_sValue);
		case TYPE_WSTRING:
			return (float)_wtof(dat->m_wsValue);
		case TYPE_FLOAT:
			return dat->m_flValue;
		case TYPE_INT:
			return (float)dat->m_iValue;
		case TYPE_UINT64:
			return (float)(*((uint64_t*)dat->m_sValue));
		case TYPE_PTR:
		default:
			return 0.0f;
		};
	}
	return defaultValue;
}

const char* KeyValues::GetString(const char* keyName, const char* defaultValue)
{
	KeyValues* dat = FindKey(keyName, false);
	if (dat)
	{
		char buf[64];
		switch (dat->m_iDataType)
		{
		case TYPE_FLOAT:
			snprintf(buf, sizeof(buf), "%f", dat->m_flValue);
			SetString(keyName, buf);
			break;
		case TYPE_PTR:
			snprintf(buf, sizeof(buf), "%lld", (int64_t)(size_t)dat->m_pValue);
			SetString(keyName, buf);
			break;
		case TYPE_INT:
			snprintf(buf, sizeof(buf), "%d", dat->m_iValue);
			SetString(keyName, buf);
			break;
		case TYPE_UINT64:
			snprintf(buf, sizeof(buf), "%lld", *((uint64_t*)(dat->m_sValue)));
			SetString(keyName, buf);
			break;
		case TYPE_WSTRING:
		{
			char wideBuf[512];
			int result = UnicodeToUTF8(dat->m_wsValue, wideBuf, 512);
			if (result)
			{
				SetString(keyName, wideBuf);
			}
			else
			{
				return defaultValue;
			}
			break;
		}
		case TYPE_STRING:
			break;
		default:
			return defaultValue;
		};

		return dat->m_sValue;
	}
	return defaultValue;
}

const wchar_t* KeyValues::GetWString(const char* keyName, const wchar_t* defaultValue)
{
	KeyValues* dat = FindKey(keyName, false);
	if (dat)
	{
		wchar_t wbuf[64];
		switch (dat->m_iDataType)
		{
		case TYPE_FLOAT:
			swprintf(wbuf, Q_ARRAYSIZE(wbuf), L"%f", dat->m_flValue);
			SetWString(keyName, wbuf);
			break;
		case TYPE_PTR:
			swprintf(wbuf, Q_ARRAYSIZE(wbuf), L"%lld", (int64_t)(size_t)dat->m_pValue);
			SetWString(keyName, wbuf);
			break;
		case TYPE_INT:
			swprintf(wbuf, Q_ARRAYSIZE(wbuf), L"%d", dat->m_iValue);
			SetWString(keyName, wbuf);
			break;
		case TYPE_UINT64:
		{
			swprintf(wbuf, Q_ARRAYSIZE(wbuf), L"%lld", *((uint64_t*)(dat->m_sValue)));
			SetWString(keyName, wbuf);
		}
		break;

		case TYPE_WSTRING:
			break;
		case TYPE_STRING:
		{
			const auto bufSize = strlen(dat->m_sValue) + 1;
			wchar_t* pWBuf = new wchar_t[bufSize];
			const int result = UTF8ToUnicode(dat->m_sValue, pWBuf, static_cast<int>(bufSize) * sizeof(wchar_t));
			if (result >= 0)
			{
				SetWString(keyName, pWBuf);
			}
			else
			{
				delete[] pWBuf;
				return defaultValue;
			}
			delete[] pWBuf;
			break;
		}
		default:
			return defaultValue;
		};

		return (const wchar_t*)dat->m_wsValue;
	}
	return defaultValue;
}

void* KeyValues::GetPtr(const char* keyName, void* defaultValue)
{
	KeyValues* dat = FindKey(keyName, false);
	if (dat)
	{
		switch (dat->m_iDataType)
		{
		case TYPE_PTR:
			return dat->m_pValue;

		case TYPE_WSTRING:
		case TYPE_STRING:
		case TYPE_FLOAT:
		case TYPE_INT:
		case TYPE_UINT64:
		default:
			return NULL;
		};
	}
	return defaultValue;
}

bool KeyValues::GetBool(const char* keyName, bool defaultValue /*, bool* optGotDefault*/)
{
	if (FindKey(keyName))
	{
		/*if (optGotDefault)
			(*optGotDefault) = false;*/

		return 0 != GetInt(keyName, 0);
	}

	/*if (optGotDefault)
		(*optGotDefault) = true;*/

	return defaultValue;
}

Color_t KeyValues::GetColor(const char* keyName)
{
	Color_t color{ 0, 0, 0, 0 };
	KeyValues* dat = FindKey(keyName, false);
	if (dat)
	{
		if (dat->m_iDataType == TYPE_COLOR)
		{
			color.r = dat->m_Color[0];
			color.g = dat->m_Color[1];
			color.b = dat->m_Color[2];
			color.a = dat->m_Color[3];
		}
		else if (dat->m_iDataType == TYPE_FLOAT)
		{
			color.r = dat->m_flValue;
		}
		else if (dat->m_iDataType == TYPE_INT)
		{
			color.r = dat->m_iValue;
		}
		else if (dat->m_iDataType == TYPE_STRING)
		{
			float a = 0.0f, b = 0.0f, c = 0.0f, d = 0.0f;
			sscanf_s(dat->m_sValue, "%f %f %f %f", &a, &b, &c, &d);
			color.r = (unsigned char)a;
			color.g = (unsigned char)b;
			color.b = (unsigned char)c;
			color.a = (unsigned char)d;
		}
	}
	return color;
}

bool KeyValues::IsEmpty(const char* keyName)
{
	KeyValues* dat = FindKey(keyName, false);
	if (!dat)
		return true;

	if (dat->m_iDataType == TYPE_NONE && dat->m_pSub == NULL)
		return true;

	return false;
}

void KeyValues::SetWString(const char* keyName, const wchar_t* value)
{
	KeyValues* dat = FindKey(keyName, true);
	if (dat)
	{
		delete[] dat->m_wsValue;
		delete[] dat->m_sValue;
		dat->m_sValue = NULL;

		if (!value)
		{
			value = L"";
		}

		int len = int(wcslen(value));
		dat->m_wsValue = new wchar_t[len + 1];
		memcpy(dat->m_wsValue, value, (len + 1) * sizeof(wchar_t));

		dat->m_iDataType = TYPE_WSTRING;
	}
}

void KeyValues::SetString(const char* keyName, const char* value)
{
	KeyValues* dat = FindKey(keyName, true);

	if (dat)
	{
		if (dat->m_iDataType == TYPE_STRING && dat->m_sValue == value)
		{
			return;
		}

		delete[] dat->m_sValue;
		delete[] dat->m_wsValue;
		dat->m_wsValue = NULL;

		if (!value)
		{
			value = "";
		}

		int len = int(strlen(value));
		dat->m_sValue = new char[len + 1];
		memcpy(dat->m_sValue, value, len + 1);

		dat->m_iDataType = TYPE_STRING;
	}
}

void KeyValues::SetInt(const char* keyName, int value)
{
	KeyValues* dat = FindKey(keyName, true);

	if (dat)
	{
		dat->m_iValue = value;
		dat->m_iDataType = TYPE_INT;
	}
}

void KeyValues::SetUint64(const char* keyName, uint64_t value)
{
	KeyValues* dat = FindKey(keyName, true);

	if (dat)
	{
		delete[] dat->m_sValue;
		delete[] dat->m_wsValue;
		dat->m_wsValue = NULL;

		dat->m_sValue = new char[sizeof(uint64_t)];
		*((uint64_t*)dat->m_sValue) = value;
		dat->m_iDataType = TYPE_UINT64;
	}
}

void KeyValues::SetFloat(const char* keyName, float value)
{
	KeyValues* dat = FindKey(keyName, true);

	if (dat)
	{
		dat->m_flValue = value;
		dat->m_iDataType = TYPE_FLOAT;
	}
}

void KeyValues::SetPtr(const char* keyName, void* value)
{
	KeyValues* dat = FindKey(keyName, true);

	if (dat)
	{
		dat->m_pValue = value;
		dat->m_iDataType = TYPE_PTR;
	}
}

void KeyValues::SetColor(const char* keyName, Color_t value)
{
	KeyValues* dat = FindKey(keyName, true);

	if (dat)
	{
		dat->m_iDataType = TYPE_COLOR;
		dat->m_Color[0] = value.r;
		dat->m_Color[1] = value.g;
		dat->m_Color[2] = value.b;
		dat->m_Color[3] = value.a;
	}
}

void KeyValues::SetBool(const char* keyName, bool value)
{
	SetInt(keyName, value ? 1 : 0);
}

void KeyValues::Clear()
{
	delete m_pSub;
	m_pSub = NULL;
	m_iDataType = TYPE_NONE;
}

void KeyValues::DeleteThis()
{
	delete this;
}

#undef Q_ARRAYSIZE

// ====================================================================================================
//  CNullInterfaces::Initialize - checks that every interface/pointer resolved at startup
//  (was NullInterfaces.cpp)
// ====================================================================================================

#define Validate(x) if (!x) { U::Core.AppendFailText("CNullInterfaces::Initialize() failed to initialize "#x); m_bFailed = true; }
#define ValidateNonLethal(x) if (!x) { const char* sMessage = "CNullInterfaces::Initialize() failed to initialize "#x; MessageBox(nullptr, sMessage, "Warning", MB_OK | MB_ICONERROR); U::Core.AppendFailText(sMessage); }

bool CNullInterfaces::Initialize()
{
	I::TFPartyClient = S::Get_TFPartyClient.Call<CTFPartyClient*>();
	Validate(I::TFPartyClient);

	I::KeyValuesSystem = U::Memory.GetModuleExport<IKeyValuesSystem*(*)()>("vstdlib.dll", "KeyValuesSystem")();
	Validate(I::KeyValuesSystem);

	const HSteamPipe hsNewPipe = I::SteamClient->CreateSteamPipe();
	Validate(hsNewPipe);

	const HSteamPipe hsNewUser = I::SteamClient->ConnectToGlobalUser(hsNewPipe);
	Validate(hsNewUser);

	I::SteamFriends = I::SteamClient->GetISteamFriends(hsNewUser, hsNewPipe, STEAMFRIENDS_INTERFACE_VERSION);
	Validate(I::SteamFriends);

	I::SteamUtils = I::SteamClient->GetISteamUtils(hsNewUser, STEAMUTILS_INTERFACE_VERSION);
	Validate(I::SteamUtils);

	I::SteamApps = I::SteamClient->GetISteamApps(hsNewUser, hsNewPipe, STEAMAPPS_INTERFACE_VERSION);
	ValidateNonLethal(I::SteamApps);

	I::SteamUserStats = I::SteamClient->GetISteamUserStats(hsNewUser, hsNewPipe, STEAMUSERSTATS_INTERFACE_VERSION);
	Validate(I::SteamUserStats);

	I::SteamUser = I::SteamClient->GetISteamUser(hsNewUser, hsNewPipe, STEAMUSER_INTERFACE_VERSION);
	Validate(I::SteamUser);

	S::Get_SteamNetworkingUtils.Call<ISteamNetworkingUtils*>(&I::SteamNetworkingUtils);
	Validate(I::SteamNetworkingUtils);

	return !m_bFailed;
}

#undef Validate
#undef ValidateNonLethal
