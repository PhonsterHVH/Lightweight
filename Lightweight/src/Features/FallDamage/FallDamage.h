#pragma once
#include "../../SDK/SDK.h"

enum class FallOutcomeEnum : unsigned char
{
	Open,
	Saved,
	Landed,
	Hurt
};

enum class JumpbugVerdictEnum : unsigned char
{
	None,
	Works,
	Fails
};

struct FallState_t
{
	Vec3 m_vOrigin = {};
	Vec3 m_vVelocity = {};
	bool m_bDucked = false;
	bool m_bHeld = false;
	int m_iAirDucks = 0;
};

struct FallPhysics_t
{
	CTFPlayer* m_pLocal = nullptr;
	Vec3 m_vWish = {};
	Vec3 m_vHullMin = {};
	Vec3 m_vHullMax = {};
	Vec3 m_vDuckHullMax = {};
	float m_flLift = 0.f;
	float m_flHalfGravity = 0.f;
	float m_flMaxSpeed = 0.f;
};

class CFallDamage
{
private:
	bool Jumpbug(const FallPhysics_t& tPhysics, const FallState_t& tState, CUserCmd* pCmd) const;

	JumpbugVerdictEnum m_eVerdict = JumpbugVerdictEnum::None;

public:
	void Run(CTFPlayer* pLocal, CUserCmd* pCmd);
	void Draw(CTFPlayer* pLocal);
};

ADD_FEATURE(CFallDamage, FallDamage)
