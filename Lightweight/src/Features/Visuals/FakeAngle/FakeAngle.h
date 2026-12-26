#pragma once
#include "../../../SDK/SDK.h"

class CFakeAngle
{
public:
	void Run(CTFPlayer* pLocal);
	void SetupServer(CTFPlayer* pLocal);

	 
	matrix3x4 aBones[MAXSTUDIOBONES];
	bool bBonesSetup = false;
	Vec3 vBonesOrigin = {};

	 
	matrix3x4 aServerBones[MAXSTUDIOBONES];
	bool bServerBonesSetup = false;
	Vec3 vServerBonesOrigin = {};

	bool bDrawChams = false;
};

ADD_FEATURE(CFakeAngle, FakeAngle);
