// SignatureList.inl
//
// The ONE place every game-function signature lives.
//
// A signature is a byte pattern ("?" = wildcard byte) that is searched for inside a game module at
// load time, so the cheat keeps finding a function even when the game updates and addresses move.
// Wildcards cover bytes that change between builds (relative offsets, stack sizes, ...).
//
//   SIG(Name, "module.dll", "pattern")               - address of the first pattern match
//   SIG_OFS(Name, "module.dll", "pattern", offset)   - same, then add a byte offset (e.g. to skip to a call target)
//
// Use it from code as  S::Name()  /  S::Name.Call<Ret>(args...)  /  S::Name.As<Fn>().
// This file is an X-macro list: Signatures.h turns it into declarations, Signatures.cpp into the
// definitions and the load-time scan. To add a signature, add ONE line here - nothing else.
// Lines starting with "// SIG" are patterns that are currently unused but kept for reference.

#ifndef SIG_OFS
	#error Define SIG_OFS(name, dll, pattern, offset) before including SignatureList.inl
#endif
#define SIG(name, dll, pattern) SIG_OFS(name, dll, pattern, 0x0)

// ====================================================================================================
// client.dll  -  game client: entities, prediction, rendering, HUD, weapons
// ====================================================================================================

// CAttributeManager
SIG(CAttributeManager_AttribHookInt,          "client.dll", "4C 8B DC 49 89 5B ? 49 89 6B ? 49 89 73 ? 57 41 54 41 55 41 56 41 57 48 83 EC ? 48 8B 3D ? ? ? ? 4C 8D 35")
SIG(CAttributeManager_AttribHookValue_Float,  "client.dll", "4C 8B DC 49 89 5B ? 49 89 6B ? 56 57 41 54 41 56 41 57 48 83 EC ? 48 8B 3D ? ? ? ? 4C 8D 35")

// CBaseAnimating
SIG(CBaseAnimating_FrameAdvance,                 "client.dll", "48 89 5C 24 ? 48 89 6C 24 ? 57 48 81 EC ? ? ? ? 44 0F 29 54 24")
SIG(CBaseAnimating_GetBonePosition,              "client.dll", "48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 57 48 83 EC ? 8B DA 49 8B F1")
SIG(CBaseAnimating_InternalDrawModel,            "client.dll", "48 8B C4 55 56 48 8D 6C 24 ? 48 81 EC ? ? ? ? 44 8B 81")
SIG(CBaseAnimating_Interpolate,                  "client.dll", "48 8B C4 48 89 70 ? F3 0F 11 48")
SIG(CBaseAnimating_MaintainSequenceTransitions,  "client.dll", "4C 89 4C 24 ? 41 56")
SIG(CBaseAnimating_SequenceDuration,             "client.dll", "48 89 5C 24 ? 57 48 83 EC ? 80 B9 ? ? ? ? ? 48 8B D9 8B B9")
SIG(CBaseAnimating_SetSequence,                  "client.dll", "40 53 48 83 EC ? 48 8B D9 39 91 ? ? ? ? 74 ? 89 91")
SIG(CBaseAnimating_SetupBones,                   "client.dll", "48 8B C4 44 89 40 ? 48 89 50 ? 55 53")

// CBaseCombatWeapon
// SIG(CBaseCombatWeapon_CalcOverrideModelIndex_ShouldDrawLocalPlayer_Call,  "client.dll", "84 C0 75 ? B8 ? ? ? ? 48 8B 5C 24")
SIG(CBaseCombatWeapon_ShouldDraw,                                         "client.dll", "48 89 5C 24 ? 57 48 83 EC ? 83 B9 ? ? ? ? ? 48 8B D9 74 ? 8B 81")

// CBaseEntity
SIG(CBaseEntity_CreateShadow,         "client.dll", "48 89 5C 24 ? 57 48 83 EC ? 48 8B 41 ? 48 8B F9 48 83 C1 ? FF 90")
SIG(CBaseEntity_EmitSound,            "client.dll", "48 89 5C 24 ? 55 56 57 41 54 41 55 41 56 41 57 48 8D 6C 24 ? 48 81 EC ? ? ? ? 48 8B 3D")
SIG(CBaseEntity_EstimateAbsVelocity,  "client.dll", "48 89 5C 24 ? 57 48 83 EC ? 48 8B FA 48 8B D9 E8 ? ? ? ? 48 3B D8")
SIG(CBaseEntity_InvalidateBoneCache,  "client.dll", "8B 05 ? ? ? ? FF C8 C7 81")
SIG(CBaseEntity_ResetLatched,         "client.dll", "40 56 48 83 EC ? 48 8B 01 48 8B F1 FF 90 ? ? ? ? 84 C0 75")
SIG(CBaseEntity_SetAbsAngles,         "client.dll", "48 89 5C 24 ? 57 48 81 EC ? ? ? ? 48 8B FA 48 8B D9 E8 ? ? ? ? F3 0F 10 07 0F 2E 83")
SIG(CBaseEntity_SetAbsOrigin,         "client.dll", "48 89 5C 24 ? 57 48 83 EC ? 48 8B FA 48 8B D9 E8 ? ? ? ? F3 0F 10 07 0F 2E 83 38 03 00 00")
SIG(CBaseEntity_SetAbsVelocity,       "client.dll", "48 89 5C 24 ? 57 48 83 EC ? F3 0F 10 02 48 8B DA 0F 2E 81")
SIG(CBaseEntity_WorldSpaceCenter,     "client.dll", "48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC ? 48 8D 99 ? ? ? ? E8")

// CBasePlayer
SIG(CBasePlayer_BuildFirstPersonMeathookTransformations_ShouldDrawThisPlayer_Call,  "client.dll", "84 C0 0F 84 ? ? ? ? 48 8B 94 24 ? ? ? ? 48 8B CE")
SIG(CBasePlayer_CalcObserverView,                                                   "client.dll", "48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 57 48 83 EC ? 48 8B 01 49 8B F9 49 8B F0")
SIG(CBasePlayer_CalcView,                                                           "client.dll", "40 57 48 83 EC ? 44 8B 91")
SIG(CBasePlayer_CalcViewModelView,                                                  "client.dll", "48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 57 48 83 EC ? 49 8B F0 48 8B EA 48 8B F9 33 DB")
SIG(CBasePlayer_EyePosition,                                                        "client.dll", "48 89 5C 24 ? 57 48 83 EC ? 44 8B 81 ? ? ? ? 48 8B FA")
SIG(CBasePlayer_GetAmmoCount,                                                       "client.dll", "48 89 5C 24 ? 57 48 83 EC ? 48 63 DA 48 8B F9 83 FB")
SIG(CBasePlayer_ItemPostFrame,                                                      "client.dll", "48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC ? 48 8B 39 48 8B F1 FF 97")
SIG(CBasePlayer_PostDataUpdate_SetAbsVelocity_Call,                                 "client.dll", "0F 28 74 24 ? 8B D6")
SIG(CBasePlayer_ShouldDrawLocalPlayer,                                              "client.dll", "48 83 EC ? 48 8B 0D ? ? ? ? 48 85 C9 74 ? 48 8B 01 FF 50 ? 84 C0 74 ? 8B 05")
SIG(CBasePlayer_ShouldDrawThisPlayer,                                               "client.dll", "48 83 EC ? E8 ? ? ? ? 84 C0 74 ? 48 8B 0D ? ? ? ? 48 85 C9")

// CBaseViewModel
SIG(CBaseViewModel_CalcViewModelView,    "client.dll", "48 89 74 24 ? 55 41 56 41 57 48 8D AC 24")
SIG(CBaseViewModel_DrawModel,            "client.dll", "40 53 55 56 48 83 EC ? 80 B9")
// CBaseViewModel_Interpolate is not present in the verified current client.dll signatures.
SIG(CBaseViewModel_ShouldFlipViewModel,  "client.dll", "40 57 48 83 EC ? 8B 91 ? ? ? ? 85 D2")

// CCollisionProperty
SIG(CCollisionProperty_CalcNearestPoint,    "client.dll", "48 89 5C 24 ? 57 48 83 EC ? 49 8B D8 48 8B F9 4C 8D 44 24")
SIG(CCollisionProperty_SetCollisionBounds,  "client.dll", "48 89 5C 24 ? 48 89 6C 24 ? 56 57 41 56 48 81 EC ? ? ? ? F3 0F 10 0A")

// CDamageAccountPanel
SIG(CDamageAccountPanel_DisplayDamageFeedback_IsPlayerClass_Call,     "client.dll", "84 C0 0F 84 ? ? ? ? 48 8B 06 48 8B CE FF 90 ? ? ? ? 49 8B 16")
SIG(CDamageAccountPanel_DisplayDamageFeedback_WorldSpaceCenter_Call,  "client.dll", "F3 0F 10 0B F3 0F 10 53 ? F3 0F 10 43 ? F3 0F 10 18")

// CHLTVCamera
SIG(CHLTVCamera_CalcView,          "client.dll", "48 89 5C 24 ? 48 89 74 24 ? 57 41 56 41 57 48 83 EC ? 80 79 ? ? 4D 8B F9")
SIG(CHLTVCamera_GetMode,           "client.dll", "40 53 48 83 EC ? 48 8B D9 8B 49 ? 85 C9 7E ? E8 ? ? ? ? 48 85 C0 74 ? 48 8B 10 48 8B C8 48 83 C4 ? 5B 48 FF A2 ? ? ? ? 8B 43")
SIG(CHLTVCamera_GetPrimaryTarget,  "client.dll", "40 53 48 83 EC ? 48 8B D9 8B 49 ? 85 C9 7E ? E8 ? ? ? ? 48 85 C0 74 ? 48 8B 10 48 8B C8 48 83 C4 ? 5B 48 FF A2 ? ? ? ? 8B 53")

// CNetGraphPanel
SIG(CNetGraphPanel_DrawTextFields_GetClientInterpAmount_Call1,  "client.dll", "48 8B 05 ? ? ? ? 4C 8D 05 ? ? ? ? F3 44 0F 10 0D")
SIG(CNetGraphPanel_DrawTextFields_GetClientInterpAmount_Call2,  "client.dll", "48 8B 05 ? ? ? ? F3 0F 10 48 ? F3 0F 5E C1")

// COPRenderSprites
SIG(COPRenderSprites_Render,                       "client.dll", "48 89 54 24 ? 55 53 57 41 55 41 56")
SIG(COPRenderSprites_RenderSpriteCard,             "client.dll", "48 8B C4 48 89 58 ? 57 41 54")
SIG(COPRenderSprites_RenderTwoSequenceSpriteCard,  "client.dll", "48 8B C4 48 89 58 ? 48 89 68 ? 56 57 41 54 41 56 41 57 48 81 EC ? ? ? ? F3 0F 10 1D")

// CParticleProperty
SIG(CParticleProperty_AddControlPoint_Pointer,  "client.dll", "48 89 5C 24 ? 48 89 6C 24 ? 56 57 41 55 41 56 41 57 48 83 EC ? 4C 8B BC 24")
SIG(CParticleProperty_Create_Name,              "client.dll", "48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 48 89 7C 24 ? 41 56 48 83 EC ? 48 8B 59 ? 49 8B F1")
SIG(CParticleProperty_Create_Point,             "client.dll", "44 89 4C 24 ? 44 89 44 24 ? 53")

// CPlayerResource
SIG(CPlayerResource_GetPlayerName,  "client.dll", "48 89 5C 24 ? 56 48 83 EC ? 48 63 F2")
SIG(CPlayerResource_IsFakePlayer,   "client.dll", "48 89 5C 24 ? 57 48 81 EC ? ? ? ? 48 8B 01 48 8B F9 48 63 DA")

// CPrediction
SIG(CPrediction_RestoreEntityToPredictedFrame,  "client.dll", "40 55 48 83 EC ? 8B EA")
SIG(CPrediction_RunSimulation,                  "client.dll", "48 83 EC 38 4C 8B 44")

// CSniperDot
SIG(CSniperDot_GetRenderingPositions,                   "client.dll", "48 89 5C 24 ? 48 89 74 24 ? 55 57 41 57 48 8D 6C 24")
SIG(CSniperDot_GetRenderingPositions_EyeAngles_Call,    "client.dll", "48 8D 54 24 ? 48 8D 4C 24 ? F2 0F 10 00 F2 0F 11 44 24 ? 8B 40 ? 89 44 24 ? E8 ? ? ? ? 49 8B 07")
SIG(CSniperDot_GetRenderingPositions_EyePosition_Call,  "client.dll", "8B 08 89 0F 8B 48 ? 89 4F ? 49 8B CF")

// CTFClientScoreBoardDialog
SIG(CTFClientScoreBoardDialog_OnCommand,                                               "client.dll", "48 89 5C 24 ? 57 48 81 EC ? ? ? ? 48 8B DA 48 8B F9 48 8B CB 48 8D 15 ? ? ? ? E8 ? ? ? ? 48 85 C0 74 ? 48 8B 0D")
SIG(CTFClientScoreBoardDialog_OnScoreBoardMouseRightRelease_AddMenuItem_CallProfile,   "client.dll", "48 8B 0D ? ? ? ? 4C 8D 85 ? ? ? ? 48 8D 95 ? ? ? ? 48 8B 01 FF 90 ? ? ? ? 44 8B 85")
SIG(CTFClientScoreBoardDialog_OnScoreBoardMouseRightRelease_AddMenuItem_CallSpectate,  "client.dll", "45 84 ED 4C 8B AC 24 ? ? ? ? 0F 85")
SIG(CTFClientScoreBoardDialog_OnScoreBoardMouseRightRelease_IsFakePlayer_Call,         "client.dll", "48 8B 0D ? ? ? ? 41 8B D6 48 81 C1 ? ? ? ? 44 0F B6 E8")
SIG(CTFClientScoreBoardDialog_UpdatePlayerAvatar,                                      "client.dll", "4D 85 C0 0F 84 ? ? ? ? 53 41 54 41 57")
SIG(CTFClientScoreBoardDialog_UpdatePlayerList_IsPlayerDominated_Call,                 "client.dll", "84 C0 74 ? 45 84 FF 74")
SIG(CTFClientScoreBoardDialog_UpdatePlayerList_Jump,                                   "client.dll", "8B E8 E8 ? ? ? ? 3B C7")
SIG(CTFClientScoreBoardDialog_UpdatePlayerList_SetInt_Call,                            "client.dll", "48 8B 05 ? ? ? ? 83 78 ? ? 0F 84 ? ? ? ? 48 8B 0D ? ? ? ? 8B D7")
SIG(CTFClientScoreBoardDialog_UpdatePlayerList_SetItemFgColor_Call,                    "client.dll", "49 8B 04 24 8B D5 C7 44 24")

// CTFFreezePanel
SIG(CTFFreezePanel_FireGameEvent,  "client.dll", "40 55 53 56 57 48 8D AC 24 ? ? ? ? 48 81 EC ? ? ? ? 48 8B 02")
SIG(CTFFreezePanel_ShouldDraw,     "client.dll", "48 81 C1 ? ? ? ? 48 8B 01 48 FF A0 ? ? ? ? CC CC CC CC CC CC CC CC CC CC CC CC CC CC CC 40 55")

// CTFGCClientSystem
SIG(CTFGCClientSystem_GetParty,             "client.dll", "48 83 EC ? 48 8B 89 ? ? ? ? 48 85 C9 74 ? BA ? ? ? ? E8 ? ? ? ? 48 85 C0 74 ? 8B 48 ? 85 C9 74 ? 48 8B 40 ? FF C9")
SIG(CTFGCClientSystem_PingThink,            "client.dll", "40 55 41 54 41 55 48 8D AC 24")
SIG(CTFGCClientSystem_UpdateAssignedLobby,  "client.dll", "40 55 53 41 54 41 56 41 57 48 8B EC")

// CTFGrapplingHook
SIG(CTFGrapplingHook_ItemPostFrame,        "client.dll", "40 53 57 48 83 EC ? 48 8B D9 E8 ? ? ? ? 48 8B F8 48 85 C0 0F 84 ? ? ? ? 8B 88")
SIG(CTFGrapplingHook_ItemPostFrame_Fired,  "client.dll", "40 38 35 ? ? ? ? 75 ? 48 8B 03")
SIG(CTFGrapplingHook_PrimaryAttack,        "client.dll", "48 89 5C 24 ? 48 89 7C 24 ? 55 48 8D 6C 24 ? 48 81 EC ? ? ? ? 48 8B D9 E8 ? ? ? ? 8B 93")

// CTFInput
SIG(CTFInput_ApplyMouse,              "client.dll", "48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 57 48 83 EC ? 0F 29 74 24 ? 49 8B E8")
SIG(CTFInput_ApplyMouse_InCond_Call,  "client.dll", "84 C0 0F 84 ? ? ? ? F3 0F 10 A3")
SIG(CTFInput_CAM_CapYaw,              "client.dll", "40 53 48 83 EC ? 0F 29 74 24 ? 0F 28 F1")

// CTFPartyClient
SIG(CTFPartyClient_BInQueueForMatchGroup,    "client.dll", "48 89 5C 24 ? 57 48 83 EC ? 48 8B F9 8B DA 8B CA E8 ? ? ? ? 84 C0")
SIG(CTFPartyClient_LoadSavedCasualCriteria,  "client.dll", "48 83 79 ? ? C6 81 ? ? ? ? ? 74 ? 80 79 ? ? 74 ? C6 81 ? ? ? ? ? 48 8B 15 ? ? ? ? 48 81 C1 ? ? ? ?")
SIG(CTFPartyClient_RequestQueueForMatch,     "client.dll", "40 55 56 48 81 EC ? ? ? ? 48 63 F2")
SIG(CTFPartyClient_SendPartyChat,            "client.dll", "48 89 5C 24 ? 48 89 6C 24 ? 57 48 83 EC ? 48 C7 C3")

// CTFPlayer
SIG(CTFPlayer_AvoidPlayers,                    "client.dll", "48 89 54 24 ? 55 41 56")
SIG(CTFPlayer_BRenderAsZombie,                 "client.dll", "48 89 5C 24 ? 57 48 83 EC ? 48 8B D9 B9 ? ? ? ? E8 ? ? ? ? 84 C0")
SIG(CTFPlayer_BuildTransformations,            "client.dll", "48 8B C4 48 89 58 ? 48 89 68 ? 57 41 54")
SIG(CTFPlayer_CreateMove_InCondKart_Call,      "client.dll", "84 C0 74 ? 4C 8B C3")
SIG(CTFPlayer_CreateMove_InCondTaunt_Call,     "client.dll", "84 C0 75 ? BA ? ? ? ? 48 8D 8E ? ? ? ? E8 ? ? ? ? 84 C0 75 ? 45 32 FF")
SIG(CTFPlayer_DoAnimationEvent,                "client.dll", "48 89 6C 24 ? 48 89 74 24 ? 57 48 83 EC ? 41 8B E8 8B FA")
SIG(CTFPlayer_EyeAngles,                       "client.dll", "40 53 48 83 EC ? 48 8B D9 E8 ? ? ? ? 84 C0 74 ? 83 3D")
SIG(CTFPlayer_FireBullet,                      "client.dll", "48 89 74 24 ? 55 57 41 55 41 56 41 57 48 8D AC 24 ? ? ? ? 48 81 EC ? ? ? ? F3 41 0F 10 58")
SIG(CTFPlayer_FireEvent_AttribHookValue_Call,  "client.dll", "8B F8 83 BE")
SIG(CTFPlayer_FireEvent_IsHolidayActive_Call,  "client.dll", "84 C0 74 ? 45 33 C9 C6 44 24 ? ? 4C 8B C6")
SIG(CTFPlayer_GetEffectiveInvisibilityLevel,   "client.dll", "40 57 48 83 EC ? 0F 29 7C 24")
SIG(CTFPlayer_GetMaxAmmo,                      "client.dll", "48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC ? 48 63 FA 48 8B F1")
SIG(CTFPlayer_GetMinFOV,                       "client.dll", "F3 0F 10 05 ? ? ? ? C3 CC CC CC CC CC CC CC 48 8B 81 ? ? ? ? 8B D2")
SIG(CTFPlayer_HandleTaunting,                  "client.dll", "48 89 5C 24 ? 57 48 83 EC ? 48 8B D9 E8 ? ? ? ? 48 8B F8 48 85 C0 74 ? 48 8B 00 48 8B CF FF 90 ? ? ? ? 84 C0 75 ? 33 FF 80 BB")
SIG(CTFPlayer_InSameDisguisedTeam,             "client.dll", "48 89 5C 24 ? 57 48 83 EC ? 48 8B DA 48 8B F9 48 85 D2 75 ? 32 C0")
SIG(CTFPlayer_IsPlayerClass,                   "client.dll", "48 81 C1 ? ? ? ? 75 ? 32 C0")
SIG(CTFPlayer_IsPlayerOnSteamFriendsList,      "client.dll", "40 57 48 81 EC ? ? ? ? 48 8B FA E8")
SIG(CTFPlayer_ShouldDraw,                      "client.dll", "48 89 74 24 ? 57 48 83 EC ? 48 8D 71")
SIG(CTFPlayer_ShouldDraw_InCond_Call,          "client.dll", "84 C0 74 ? 32 C0 48 8B 74 24")
SIG(CTFPlayer_UpdateClientSideAnimation,       "client.dll", "48 89 5C 24 ? 57 48 83 EC ? 48 8B D9 E8 ? ? ? ? 48 8B F8 48 85 C0 74 ? 48 8B 00 48 8B CF FF 90 ? ? ? ? 84 C0 75 ? 33 FF 48 3B DF")
SIG(CTFPlayer_UpdateWearables,                 "client.dll", "40 53 48 83 EC ? 48 8B D9 E8 ? ? ? ? 48 8B 03 48 8B CB FF 90 ? ? ? ? 4C 8D 0D ? ? ? ? C7 44 24 ? ? ? ? ? 48 8B C8 4C 8D 05 ? ? ? ? 33 D2 E8 ? ? ? ? 48 85 C0")

// CTFPlayerInventory
SIG(CTFPlayerInventory_GetMaxItemCount,                "client.dll", "40 53 48 83 EC ? 48 8B 89 ? ? ? ? BB")
SIG(CTFPlayerInventory_VerifyChangedLoadoutsAreValid,  "client.dll", "41 56 48 83 EC ? 48 8B 05 ? ? ? ? 48 8D 54 24")

// CTFPlayerShared
SIG(CTFPlayerShared_CalculateChargeCap,        "client.dll", "48 83 EC ? 4C 8B 81 ? ? ? ? 48 8D 15")
SIG(CTFPlayerShared_InCond,                    "client.dll", "48 89 5C 24 ? 57 48 83 EC ? 8B DA 48 8B F9 83 FA ? 7D")
SIG(CTFPlayerShared_IsCritBoosted,             "client.dll", "48 89 5C 24 ? 57 48 83 EC ? 48 8B D9 0F 29 7C 24")
SIG(CTFPlayerShared_IsPlayerDominated,         "client.dll", "48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC ? 48 63 F2 48 8B D9 E8")
SIG(CTFPlayerShared_ShouldSuppressPrediction,  "client.dll", "8B 81 ? ? ? ? 0F BA E0")
SIG(CTFPlayerShared_UpdateCritBoostEffect,     "client.dll", "48 8B C4 48 89 58 ? 48 89 70 ? 48 89 78 ? 41 56 48 81 EC ? ? ? ? 0F 29 78 ? 48 8B F1")

// CTFRagdoll
SIG(CTFRagdoll_CreateTFRagdoll,                       "client.dll", "48 89 4C 24 ? 55 53 56 57 48 8D AC 24 ? ? ? ? B8 ? ? ? ? E8 ? ? ? ? 48 2B E0 8B 91")
SIG(CTFRagdoll_CreateTFRagdoll_BRenderAsZombie_Call,  "client.dll", "84 C0 74 ? C6 87 ? ? ? ? ? 48 8B 06")

// CTFRatingData
SIG(CTFRatingData_GetRatingData,                         "client.dll", "8B 41 ? 89 02 8B 41 ? 89 42 ? 8B 41 ? 89 42 ? 48 8B C2")
SIG(CTFRatingData_YieldingGetPlayerRatingDataBySteamID,  "client.dll", "48 89 5C 24 ? 57 48 83 EC ? 8B FA 48 8B D9 E8 ? ? ? ? 48 8B C8")

// CTFRocketLauncher
SIG(CTFRocketLauncher_CheckReloadMisfire,  "client.dll", "48 83 EC ? E8 ? ? ? ? 32 C0")
SIG(CTFRocketLauncher_FireProjectile,      "client.dll", "48 89 74 24 ? 57 48 81 EC ? ? ? ? 48 8B FA 48 89 9C 24")

// CTFTeamStatusPlayerPanel
SIG(CTFTeamStatusPlayerPanel_Update_GetTeam_Call,     "client.dll", "8B 9F ? ? ? ? 40 32 F6")
SIG(CTFTeamStatusPlayerPanel_Update_SetBgColor_Call,  "client.dll", "48 8B 8F ? ? ? ? 4C 8B 6C 24 ? 48 85 C9 0F 84 ? ? ? ? 40 38 B7")

// CTFWeaponBase
SIG(CTFWeaponBase_CalcIsAttackCritical,                      "client.dll", "48 89 74 24 ? 57 48 83 EC ? 48 8B F9 E8 ? ? ? ? 48 8B C8 C7 44 24 ? ? ? ? ? 4C 8D 0D ? ? ? ? 33 D2 4C 8D 05 ? ? ? ? E8 ? ? ? ? 48 8B F0 48 85 C0 0F 84 ? ? ? ? 48 8B 10")
SIG(CTFWeaponBase_CanFireRandomCriticalShot,                 "client.dll", "F3 0F 58 0D ? ? ? ? F3 0F 10 81 ? ? ? ? 0F 2F C1 0F 96 C0 C3")
SIG(CTFWeaponBase_GetAppropriateWorldOrViewModel,            "client.dll", "48 89 5C 24 ? 57 48 83 EC ? 48 8B D9 E8 ? ? ? ? 48 8B C8 C7 44 24 ? ? ? ? ? 4C 8D 0D ? ? ? ? 33 D2 4C 8D 05 ? ? ? ? E8 ? ? ? ? 48 8B F8 48 85 C0 74 ? 48 8B CB")
SIG(CTFWeaponBase_GetShootSound,                             "client.dll", "40 55 56 41 56 48 83 EC ? 80 B9")
SIG(CTFWeaponBase_GetSpreadAngles,                           "client.dll", "48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC ? 0F 29 74 24 ? 48 8B DA 48 8B F9 E8 ? ? ? ? 48 8B C8")
SIG(CTFWeaponBase_IncrementAmmo,                             "client.dll", "48 89 5C 24 ? 57 48 83 EC ? 48 8B D9 E8 ? ? ? ? 48 8B C8 C7 44 24 ? ? ? ? ? 4C 8D 0D ? ? ? ? 33 D2 4C 8D 05 ? ? ? ? E8 ? ? ? ? 80 BB")
// SIG(CTFWeaponBase_PostDataUpdate_ShouldDrawThisPlayer_Call,  "client.dll", "84 C0 75 ? 8B BE")
SIG(CTFWeaponBase_UpdateAllViewmodelAddons,                  "client.dll", "48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC ? 48 8B D9 E8 ? ? ? ? 48 8B F8")

// CTFWeaponBaseGun
SIG(CTFWeaponBaseGun_FireBullet_FireBullets_Call,  "client.dll", "0F 28 7C 24 ? 4C 8D 9C 24 ? ? ? ? 49 8B 5B ? 49 8B 6B ? 49 8B 73 ? 41 0F 28 73 ? 49 8B E3")

// CThirdPersonManager
SIG(CThirdPersonManager_GetFinalCameraOffset,  "client.dll", "F2 0F 10 41 ? 8B 41")
SIG(CThirdPersonManager_Update,                "client.dll", "40 53 48 83 EC ? 48 8B 05 ? ? ? ? 48 8B D9 48 85 C0 75 ? 48 8B 0D ? ? ? ? 48 8D 15 ? ? ? ? 48 8B 01 FF 50 ? 48 89 05 ? ? ? ? 48 85 C0 74 ? 48 8B 40 ? 83 78")

// CViewRender
SIG(CViewRender_DrawUnderwaterOverlay,  "client.dll", "4C 8B DC 41 56 48 81 EC ? ? ? ? 4C 8B B1")
SIG(CViewRender_DrawViewModels,         "client.dll", "48 89 5C 24 ? 55 56 57 41 54 41 55 41 56 41 57 48 8D 6C 24 ? 48 81 EC ? ? ? ? 48 8B 05 ? ? ? ? 48 8B FA")
SIG(CViewRender_PerformScreenOverlay,   "client.dll", "4C 8B DC 49 89 5B ? 89 54 24 ? 55 56 57 41 54 41 55 41 56 41 57 48 81 EC")

// CWeaponMedigun
SIG(CWeaponMedigun_ManageChargeEffect,                  "client.dll", "48 89 5C 24 ? 48 89 74 24 ? 57 48 81 EC ? ? ? ? 48 8B F1 E8 ? ? ? ? 48 8B D8")
SIG(CWeaponMedigun_ManageChargeEffect_CreateName_Call,  "client.dll", "48 89 86 ? ? ? ? 48 89 BE ? ? ? ? 48 83 BE")
SIG(CWeaponMedigun_PrimaryAttack,                       "client.dll", "40 53 48 83 EC ? 8B 91 ? ? ? ? 48 8B D9 85 D2 0F 84 ? ? ? ? 48 89 7C 24 ? B8 ? ? ? ? 83 FA ? 74 ? 0F B7 C2 48 8B 3D ? ? ? ? 8B C8 48 83 C7 ? 48 C1 E1 ? 48 03 F9 0F 84 ? ? ? ? C1 EA ? 39 57 ? 0F 85 ? ? ? ? 48 8B 3F 48 85 FF 74")
SIG(CWeaponMedigun_StopChargeEffect,                    "client.dll", "40 53 48 83 EC ? 44 0F B6 C2")
SIG(CWeaponMedigun_UpdateEffects,                       "client.dll", "40 57 48 81 EC ? ? ? ? 8B 91 ? ? ? ? 48 8B F9 85 D2 0F 84 ? ? ? ? 48 89 B4 24")
SIG(CWeaponMedigun_UpdateEffects_CreateName_Call1,      "client.dll", "49 8B CC F3 0F 11 74 24 ? 48 8B D8")
SIG(CWeaponMedigun_UpdateEffects_CreateName_Call2,      "client.dll", "41 8B 14 24 48 8B D8")

// Get
SIG(Get_ParticleSystemIndex,   "client.dll", "40 53 48 83 EC ? 48 8B D9 48 85 C9 74 ? 48 8B 0D ? ? ? ? 48 8B D3 48 8B 01 FF 50 ? 3D")
SIG(Get_SteamNetworkingUtils,  "client.dll", "40 53 48 83 EC ? 48 8B D9 48 8D 15 ? ? ? ? 33 C9 FF 15 ? ? ? ? 33 C9")
SIG(Get_TFPartyClient,         "client.dll", "48 8B 05 ? ? ? ? C3 CC CC CC CC CC CC CC CC 48 89 5C 24 ? 48 89 74 24 ? 48 89 7C 24 ? 41 56")

// KeyValues
SIG(KeyValues_FindKey,  "client.dll", "48 8B C4 53 55 56 48 81 EC ? ? ? ? 41 0F B6 E8")
SIG(KeyValues_SetInt,   "client.dll", "40 53 48 83 EC ? 41 8B D8 41 B0")

// Free functions / one-offs
SIG(CAchievementMgr_CheckAchievementsEnabled,                                                  "client.dll", "40 53 48 83 EC ? 48 8B 05 ? ? ? ? 48 8B D9 48 8B 48 ? 48 85 C9 0F 84")
SIG(CAvatarImagePanel_SetPlayer,                                                               "client.dll", "48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC ? 48 8B F9 33 F6 48 8B 89 ? ? ? ? 48 8B DA")
SIG(CAvatarImage_SetAvatarSteamID,                                                             "client.dll", "48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC ? 66 C7 41")
SIG(CBaseHudChatLine_InsertAndColorizeText,                                                    "client.dll", "44 89 44 24 ? 55 53 56 57 41 55 41 56 41 57 48 8B EC 48 83 EC ? 48 8B F1 45 33 F6 48 8B 89 ? ? ? ?")
SIG(CCasualCriteriaHelper_CCasualCriteriaHelper,                                               "client.dll", "48 89 5C 24 ? 56 57 41 57 48 83 EC ? 0F 57 C0")
SIG(CClientScoreBoardDialog_NeedsUpdate,                                                       "client.dll", "48 8B 05 ? ? ? ? F3 0F 10 40 ? 0F 2F 41 ? 0F 97 C0")
SIG(CEconItemView_GetItemName,                                                                 "client.dll", "40 53 48 83 EC ? 48 8B D9 C6 81 ? ? ? ? ? E8 ? ? ? ? 48 8B 8B")
SIG(CEntitySphereQuery,                                                                        "client.dll", "40 53 48 83 EC ? 48 8B D9 C7 44 24 ? ? ? ? ? 33 C9")
SIG(CEquipSlotItemSelectionPanel_UpdateModelPanelsForSelection_GetItemInLoadoutForClass_Call,  "client.dll", "48 85 C0 74 ? 48 8D 48 ? 48 8B 40 ? FF 50 ? 44 0B A0")
SIG(CGCClientSharedObjectCache_FindTypeCache,                                                  "client.dll", "48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC ? 0F B7 59 ? BE")
SIG(CHudBaseDeathNotice_GetIcon,                                                               "client.dll", "40 53 48 81 EC ? ? ? ? 48 8B DA")
SIG(CHudCrosshair_GetDrawPosition,                                                             "client.dll", "48 8B C4 55 53 56 41 54 41 55")
SIG(CHudInspectPanel_UserCmd_InspectTarget_BIsFriendOrPartyMember_Call,                        "client.dll", "84 C0 75 ? 48 8B 0D ? ? ? ? 48 8D 15 ? ? ? ? 48 8B 01 FF 50 ? E9")
SIG(CHudScope_ShouldDraw_InCond_Call,                                                          "client.dll", "84 C0 74 ? 48 8B CB E8 ? ? ? ? 48 85 C0 74 ? 48 8B CB E8 ? ? ? ? 48 8B C8 48 8B 10 FF 92 ? ? ? ? 83 F8 ? 0F 94 C0")
SIG(CHudVote_MsgFunc_VoteStart_ReadString_Call,                                                "client.dll", "8B 4B ? 8B C1 44 8B 5B ? 41 2B C3 83 F8 ? 7D ? 89 4B ? 48 8B CB E8 ? ? ? ? 41 8B C6")
SIG(CInput_ValidateUserCmd,                                                                    "client.dll", "48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC ? 48 8B F9 41 8B D8")
SIG(CInventoryManager_ShowItemsPickedUp,                                                       "client.dll", "44 88 4C 24 ? 44 88 44 24 ? 53 41 56")
SIG(CMatchInviteNotification_OnTick,                                                           "client.dll", "40 53 48 83 EC ? 48 8B D9 E8 ? ? ? ? F7 83")
SIG(CPredictionCopy_TransferData,                                                              "client.dll", "48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 48 89 7C 24 ? 41 56 48 83 EC ? 8B 3D")
SIG(CProxyModelGlowColor_OnBind_IsCritBoosted_Call,                                            "client.dll", "48 8B CF 84 C0 74 ? BA")
SIG(CRendering3dView_EnableWorldFog,                                                           "client.dll", "40 53 48 83 EC ? 48 8B 0D ? ? ? ? 48 89 74 24")
SIG(CSkyboxView_Enable3dSkyboxFog,                                                             "client.dll", "40 57 48 83 EC ? E8 ? ? ? ? 48 8B F8 48 85 C0 0F 84 ? ? ? ? 48 8B 0D")
SIG(CSoundEmitterSystem_EmitSound,                                                             "client.dll", "48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 41 56 48 81 EC ? ? ? ? 49 8B D9")
SIG(CTE_DispatchEffect,                                                                        "client.dll", "48 89 5C 24 ? 57 48 83 EC ? 48 8B D9 48 8B FA 48 8D 4C 24")
SIG(CTFBadgePanel_SetupBadge,                                                                  "client.dll", "48 85 D2 0F 84 ? ? ? ? 48 89 5C 24 ? 48 89 7C 24 ? 4C 89 74 24")
SIG(CTFBat_Wood_LaunchBall,                                                                    "client.dll", "40 53 48 83 EC ? 48 8B D9 E8 ? ? ? ? 48 85 C0 74 ? 48 8B CB 48 83 C4 ? 5B E9 ? ? ? ? 48 83 C4 ? 5B C3 CC CC CC CC CC CC CC CC CC CC 48 89 5C 24")
SIG(CTFGameRules_GetCurrentMatchGroup,                                                         "client.dll", "40 53 48 83 EC ? 48 8B D9 E8 ? ? ? ? 48 8B C8 33 D2 E8 ? ? ? ? 84 C0 74 ? 8B 83 ? ? ? ? 48 83 C4")
SIG(CTFGroupMatchCriteriaProto_DefaultInstance,                                                "client.dll", "48 8B 05 ? ? ? ? 48 8B 50 ? 48 8D 4C 24 ? E8 ? ? ? ? 44 8B 44 24")
SIG(CTFHudMannVsMachineScoreboard_UpdatePlayerAvatar,                                          "client.dll", "4D 85 C0 0F 84 ? ? ? ? 55 41 57 48 81 EC ? ? ? ? 48 8B 05 ? ? ? ? 4D 8B F8 48 8B E9 48 83 78 ? ? 0F 84 ? ? ? ? 48 83 78 ? ? 0F 84 ? ? ? ? 48 8B 0D ? ? ? ? 4C 8D 44 24 ? 48 8B 01 FF 50 ? 84 C0 0F 84 ? ? ? ? 83 7C 24 ? ? 0F 84 ? ? ? ? 48 89 9C 24 ? ? ? ? 48 89 B4 24 ? ? ? ? 48 89 BC 24 ? ? ? ? 4C 89 A4 24 ? ? ? ? 4C 89 B4 24 ? ? ? ? E8 ? ? ? ? 8B 4C 24 ? 48 8D B5 ? ? ? ? 0F B7 7E ? 41 BC ? ? ? ? 88 84 24 ? ? ? ? 8B 84 24 ? ? ? ? 25 ? ? ? ? 89 8C 24 ? ? ? ? 0D ? ? ? ? 89 84 24 ? ? ? ? 48 8B 9C 24 ? ? ? ? 48 89 5C 24 ? 66 41 3B FC 74 ? 66 66 0F 1F 84 00 ? ? ? ? 48 8B 56 ? 0F B7 C7 48 83 C2 ? 48 8D 0C 80 4C 8D 34 8D ? ? ? ? 49 03 D6 48 8D 4C 24 ? FF 16 84 C0 74 ? 66 41 3B FC 74 ? 48 8B 7E ? 41 0F B7 3C 3E EB ? 48 8B 4E ? 48 8D 54 24 ? 48 83 C1 ? 49 03 CE FF 16 84 C0 74 ? 66 41 3B FC 74 ? 48 8B 7E ? 42 0F B7 7C 37 ? 66 41 3B FC 75 ? 66 41 3B FC 75 ? B9 ? ? ? ? E8 ? ? ? ? 48 85 C0 74 ? 48 8B C8 E8 ? ? ? ? 48 8B F8 EB ? 33 FF 45 33 C0 48 8B D3 48 8B CF E8 ? ? ? ? BA ? ? ? ? 48 8B CF 44 8B C2 E8 ? ? ? ? C6 47")
SIG(CTFHudMatchStatus_UpdatePlayerAvatar,                                                      "client.dll", "4D 85 C0 0F 84 ? ? ? ? 55 41 57 48 81 EC ? ? ? ? 48 8B 05 ? ? ? ? 4D 8B F8 48 8B E9 48 83 78 ? ? 0F 84 ? ? ? ? 48 83 78 ? ? 0F 84 ? ? ? ? 48 8B 0D ? ? ? ? 4C 8D 44 24 ? 48 8B 01 FF 50 ? 84 C0 0F 84 ? ? ? ? 83 7C 24 ? ? 0F 84 ? ? ? ? 48 89 9C 24 ? ? ? ? 48 89 B4 24 ? ? ? ? 48 89 BC 24 ? ? ? ? 4C 89 A4 24 ? ? ? ? 4C 89 B4 24 ? ? ? ? E8 ? ? ? ? 8B 4C 24 ? 48 8D B5 ? ? ? ? 0F B7 7E ? 41 BC ? ? ? ? 88 84 24 ? ? ? ? 8B 84 24 ? ? ? ? 25 ? ? ? ? 89 8C 24 ? ? ? ? 0D ? ? ? ? 89 84 24 ? ? ? ? 48 8B 9C 24 ? ? ? ? 48 89 5C 24 ? 66 41 3B FC 74 ? 66 66 0F 1F 84 00 ? ? ? ? 48 8B 56 ? 0F B7 C7 48 83 C2 ? 48 8D 0C 80 4C 8D 34 8D ? ? ? ? 49 03 D6 48 8D 4C 24 ? FF 16 84 C0 74 ? 66 41 3B FC 74 ? 48 8B 7E ? 41 0F B7 3C 3E EB ? 48 8B 4E ? 48 8D 54 24 ? 48 83 C1 ? 49 03 CE FF 16 84 C0 74 ? 66 41 3B FC 74 ? 48 8B 7E ? 42 0F B7 7C 37 ? 66 41 3B FC 75 ? 66 41 3B FC 75 ? B9 ? ? ? ? E8 ? ? ? ? 48 85 C0 74 ? 48 8B C8 E8 ? ? ? ? 48 8B F8 EB ? 33 FF 45 33 C0 48 8B D3 48 8B CF E8 ? ? ? ? BA ? ? ? ? 48 8B CF 44 8B C2 E8 ? ? ? ? 48 8B 8D")
SIG(CTFInventoryManager_GetItemInLoadoutForClass,                                              "client.dll", "48 8B C4 48 89 58 ? 48 89 68 ? 48 89 70 ? 57 48 83 EC ? 81 60")
SIG(CTFMatchSummary_UpdatePlayerAvatar,                                                        "client.dll", "40 55 41 57 48 83 EC ? 48 8B E9 4D 8B F8")
SIG(CTFParty_SpewDebug,                                                                        "client.dll", "4C 8B DC 41 56 48 81 EC ? ? ? ? 8B 05")
SIG(CTFPlayerPanel_GetTeam,                                                                    "client.dll", "8B 91 ? ? ? ? 83 FA ? 74 ? 48 8B 05")
SIG(CTFTeamStatus_OnTick,                                                                      "client.dll", "48 89 5C 24 ? 57 48 83 EC ? 48 8B 01 48 8B F9 FF 90 ? ? ? ? 48 8B CF 0F B6 D8")
SIG(CTFWearable_ShouldDraw_InCond_Call,                                                        "client.dll", "84 C0 0F 85 ? ? ? ? 41 BF")
SIG(ClientModeTFNormal_BIsFriendOrPartyMember,                                                 "client.dll", "48 89 5C 24 ? 57 48 81 EC ? ? ? ? 48 85 D2 0F 84")
SIG(DoEnginePostProcessing,                                                                    "client.dll", "48 8B C4 44 89 48 ? 44 89 40 ? 89 50 ? 89 48")
SIG(FX_FireBullets,                                                                            "client.dll", "48 89 5C 24 ? 48 89 74 24 ? 4C 89 4C 24 ? 55")
SIG(GenerateEquipRegionConflictMask,                                                           "client.dll", "48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 48 89 7C 24 ? 41 56 48 83 EC ? 33 FF 41 8B E8")
SIG(GetClientInterpAmount,                                                                     "client.dll", "40 53 48 83 EC ? 8B 05 ? ? ? ? A8 ? 75 ? 48 8B 0D ? ? ? ? 48 8D 15")
SIG(GetMatchGroupDescription,                                                                  "client.dll", "48 63 01 85 C0 78")
SIG(GetPlayerNameForSteamID_GetFriendPersonaName_Call,                                         "client.dll", "41 B9 ? ? ? ? 44 8B C3 48 8B C8")
SIG(IHasGenericMeter_GetMeterMultiplier,                                                       "client.dll", "F3 0F 10 81 ? ? ? ? C3 CC CC CC CC CC CC CC 48 85 D2")
SIG(IProgressionDesc_GetLevelByNumber,                                                         "client.dll", "83 EA ? 4C 8B C1")
SIG(MainViewOrigin,                                                                            "client.dll", "48 8D 05 ? ? ? ? C3 CC CC CC CC CC CC CC CC 48 8D 05 ? ? ? ? C3 CC CC CC CC CC CC CC CC 48 8D 05 ? ? ? ? C3 CC CC CC CC CC CC CC CC 48 8D 05 ? ? ? ? C3 CC CC CC CC CC CC CC CC 48 8D 05 ? ? ? ? C3 CC CC CC CC CC CC CC CC 48 83 EC ? 0F 29 34 24")
SIG(NotificationQueue_Add,                                                                     "client.dll", "48 89 5C 24 ? 57 48 83 EC ? 48 8B F9 48 8B 0D ? ? ? ? 48 8B 01 FF 90 ? ? ? ? 84 C0 75")
SIG(RandomSeed,                                                                                "client.dll", "0F B6 1D ? ? ? ? 89 9D")
SIG(RecvProxy_SimulationTime,                                                                  "client.dll", "48 89 5C 24 ? 57 48 83 EC ? 8B 59 ? 48 8B FA 48 8B 42 ? 48 8D 4A ? FF 50 ? 4C 8B 0D ? ? ? ? 99 41 F7 79 ? 41 8B 49 ? 44 8B C1 44 2B C2 41 8B C0 99 41 F7 79 ? 8D 41 ? 44 2B C2 44 03 C3 44 3B C0 7D ? 41 2B C0 41 81 C0 ? ? ? ? FF C8 25 ? ? ? ? 44 03 C0 8D 41 ? 44 3B C0 7E ? 41 8B C8 2B C8 B8 ? ? ? ? FF C9 81 E1 ? ? ? ? 2B C1 44 03 C0 48 8B 5C 24 ? 66 41 0F 6E C0 0F 5B C0 F3 41 0F 59 41 ? F3 0F 11 87 ? ? ? ? 48 83 C4 ? 5F C3 CC CC CC CC CC 48 89 5C 24")
SIG(SectionedListPanel_SetItemFgColor,                                                         "client.dll", "40 53 48 83 EC ? 48 8B D9 3B 91 ? ? ? ? 73 ? 3B 91 ? ? ? ? 7F ? 48 8B 89 ? ? ? ? 48 89 7C 24 ? 8B FA 48 03 FF 39 54 F9 ? 75 ? 39 54 F9 ? 75 ? 48 8B 0C F9 41 8B D0 48 8B 01 FF 90 ? ? ? ? 48 8B 83 ? ? ? ? B2 ? 48 8B 0C F8 48 8B 01 FF 90 ? ? ? ? 48 8B 83 ? ? ? ? 45 33 C0")
SIG(TFGameRules,                                                                               "client.dll", "48 8B 0D ? ? ? ? 4C 8B C3 48 8B D7 48 8B 01 FF 90 ? ? ? ? 84 C0")
SIG(TF_IsHolidayActive,                                                                        "client.dll", "48 83 EC ? 48 8B 05 ? ? ? ? 44 8B C9")
SIG(TeamFortress_CalculateMaxSpeed,                                                            "client.dll", "40 53 41 56 41 57 48 81 EC ? ? ? ? 48 83 3D")
SIG(UTIL_ParticleTracer,                                                                       "client.dll", "48 89 5C 24 ? 48 89 74 24 ? 48 89 7C 24 ? 4C 89 74 24 ? 55 48 8D 6C 24 ? 48 81 EC ? ? ? ? 49 63 F1")
SIG(VGuiMenuBuilder_AddMenuItem,                                                               "client.dll", "48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 57 48 83 EC ? 48 8B EA 49 8B F9 48 8B 51 ? 49 8B F0 48 8B D9 48 85 D2 74 ? 49 8B C9 E8 ? ? ? ? 85 C0 74 ? 48 8B 0B 48 8B 01 FF 90 ? ? ? ? 48 8B 0B 4C 8B C6 4C 8B 4B ? 48 8B D5 48 89 7B ? 48 C7 44 24 ? ? ? ? ? 48 8B 01 FF 90 ? ? ? ? 48 8B 13 3B 82 ? ? ? ? 73 ? 3B 82 ? ? ? ? 7F ? 48 8B 92 ? ? ? ? 8B C8 48 03 C9 39 44 CA ? 75 ? 39 44 CA ? 75 ? 48 8B 04 CA EB ? 33 C0 48 8B 5C 24 ? 48 8B 6C 24 ? 48 8B 74 24 ? 48 83 C4 ? 5F C3 CC CC CC CC 48 89 5C 24")
SIG(bf_read_ReadString,                                                                        "client.dll", "48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 48 89 7C 24 ? 41 56 40 32 FF")
SIG(vgui_Panel_SetBgColor,                                                                     "client.dll", "89 91 ? ? ? ? C3 CC CC CC CC CC CC CC CC CC 48 8B 41")

// ====================================================================================================
// engine.dll  -  Source engine: networking, tick loop, sound, KeyValues, tracing
// ====================================================================================================

// CClientState
SIG(CClientState_GetClientInterpAmount,  "engine.dll", "48 83 EC ? 48 8B 0D ? ? ? ? 48 85 C9 75")
SIG(CClientState_ProcessFixAngle,        "engine.dll", "40 53 48 83 EC ? F3 0F 10 42")

// CDispCollTree
SIG(CDispCollTree_EdgeCrossAxis_0,        "engine.dll", "48 83 EC ? B8 ? ? ? ? 4C 8B D1 66 44 3B C0 75 ? B0 ? 48 83 C4 ? C3 48 8B 89 ? ? ? ? F3 0F 10 0D ? ? ? ? 0F 29 74 24 ? 0F 29 7C 24 ? 41 0F B7 C0 66 45 85 C0 79 ? 25 ? ? ? ? 48 8D 04 40 F3 0F 10 3C 81")
SIG(CDispCollTree_SweepAABBTriIntersect,  "engine.dll", "48 8B C4 48 89 70 ? 48 89 78 ? 55 41 56 41 57 48 8D 68")

// CL
SIG(CL_CheckForPureServerWhitelist,  "engine.dll", "40 56 48 83 EC ? 83 3D ? ? ? ? ? 48 8B F1 0F 8E")
SIG(CL_Move,                         "engine.dll", "40 55 53 48 8D AC 24 ? ? ? ? B8 ? ? ? ? E8 ? ? ? ? 48 2B E0 83 3D")
SIG(CL_ProcessPacketEntities,        "engine.dll", "48 89 7C 24 ? 4C 89 64 24 ? 55 41 56 41 57 48 8D AC 24 ? ? ? ? B8 ? ? ? ? E8 ? ? ? ? 48 2B E0 4C 8B F9")
SIG(CL_ReadPackets,                  "engine.dll", "4C 8B DC 49 89 5B ? 55 56 57 41 54 41 55 41 56 41 57 48 83 EC ? 48 8B 05")

// CM
SIG(CM_FreeMap,                "engine.dll", "48 8D 0D ? ? ? ? E9 ? ? ? ? CC CC CC CC 48 89 5C 24 ? 57 48 83 EC ? 45 33 C9")
SIG(CM_TraceToDispTree_False,  "engine.dll", "48 8B C4 48 89 58 ? 48 89 70 ? 57 48 83 EC ? F3 0F 10 01")
SIG(CM_TraceToDispTree_True,   "engine.dll", "48 8B C4 48 89 58 ? 48 89 70 ? 57 48 81 EC ? ? ? ? F3 0F 10 01")

// CMapLoadHelper
SIG(CMapLoadHelper,           "engine.dll", "40 53 57 41 56 41 57 48 83 EC ? 48 63 FA 48 8B D9 83 FF 3F")
SIG(CMapLoadHelper_Init,      "engine.dll", "48 89 5C 24 ? 57 48 83 EC ? 8B 05 ? ? ? ? 48 8B DA")
SIG(CMapLoadHelper_Shutdown,  "engine.dll", "48 83 EC ? 8B 05 ? ? ? ? FF C8")

// CNetChannel
SIG(CNetChannel_SendDatagram,  "engine.dll", "40 55 57 41 56 48 8D AC 24")
SIG(CNetChannel_SendNetMsg,    "engine.dll", "48 89 5C 24 ? 48 89 74 24 ? 48 89 7C 24 ? 41 56 48 83 EC ? 48 8B F1 45 0F B6 F1")

// CStaticPropMgr
SIG(CStaticPropMgr_ComputePropOpacity,  "engine.dll", "48 89 5C 24 ? 48 89 7C 24 ? 41 54 41 56 41 57 48 83 EC ? 48 8B 05")
SIG(CStaticPropMgr_DrawStaticProps,     "engine.dll", "4C 8B DC 49 89 5B ? 49 89 6B ? 49 89 73 ? 57 41 54 41 55 41 56 41 57 48 83 EC ? 4C 8B 3D")

// HostState
SIG(HostState_Restart,   "engine.dll", "C7 05 ? ? ? ? ? ? ? ? C3 CC CC CC CC CC 48 83 EC")
SIG(HostState_Shutdown,  "engine.dll", "48 83 EC ? 80 3D ? ? ? ? ? 74 ? 48 8B 0D ? ? ? ? 48 85 C9 74 ? 48 8B 01 FF 50 ? 84 C0")

// KeyValues
SIG(KeyValues_GetStringForSymbolClassic,  "engine.dll", "40 53 48 83 EC ? 8B D9 FF 15")
SIG(KeyValues_GetSymbolForStringClassic,  "engine.dll", "48 89 5C 24 ? 57 48 83 EC ? 0F B6 DA 48 8B F9")
SIG(KeyValues_Initialize,                 "engine.dll", "40 53 48 83 EC ? 48 8B D9 48 8B C2 33 C9 B2 01 80 63 23 FC")
SIG(KeyValues_LoadFromBuffer,             "engine.dll", "4C 89 4C 24 ? 48 89 4C 24 ? 55 56")

// R
SIG(R_DrawSkyBox,  "engine.dll", "48 8B C4 55 53 41 54 41 55")
SIG(R_LevelInit,   "engine.dll", "48 83 EC ? 48 8D 0D ? ? ? ? FF 15 ? ? ? ? 48 8D 0D ? ? ? ? FF 15")

// S
// SIG(S_StartDynamicSound,  "engine.dll", "4C 8B DC 57 48 81 EC")
SIG(S_StartSound,         "engine.dll", "40 57 48 81 EC ? ? ? ? 48 83 79 ? ? 48 8B F9 75 ? 33 C0")

// Free functions / one-offs
SIG(CBaseClientState_SendStringCmd,  "engine.dll", "48 81 EC ? ? ? ? 48 8B 49")
SIG(CModelLoader_Map_LoadModel,      "engine.dll", "48 8B C4 48 89 58 ? 48 89 50 ? 48 89 48 ? 55 56 57 41 54 41 55 41 56 41 57 48 8D A8 ? ? ? ? 48 81 EC ? ? ? ? FF 05")
SIG(Cbuf_ExecuteCommand,             "engine.dll", "48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 57 48 83 EC ? 48 8B 05 ? ? ? ? 48 8D 3D")
SIG(DSP_Process,                     "engine.dll", "48 89 5C 24 ? 55 41 54 41 56 48 83 EC ? 48 63 D9")
SIG(DataTable_Warning,               "engine.dll", "48 89 4C 24 ? 48 89 54 24 ? 4C 89 44 24 ? 4C 89 4C 24 ? B8 ? ? ? ? E8 ? ? ? ? 48 2B E0 4C 8B C1 4C 8D 8C 24 ? ? ? ? 48 8D 4C 24 ? 8D 50")
SIG(InitializeStandardMaterials,     "engine.dll", "48 83 EC ? 80 3D ? ? ? ? ? 0F 85 ? ? ? ? 48 89 5C 24 ? B9 ? ? ? ? 48 89 7C 24 ? C6 05")
SIG(IntersectRayWithTriangle,        "engine.dll", "48 8B C4 48 81 EC ? ? ? ? 80 BC 24")
SIG(RenderBox,                       "engine.dll", "48 83 EC ? 8B 84 24 ? ? ? ? 4D 8B D8")
SIG(RenderLine,                      "engine.dll", "48 89 5C 24 ? 48 89 74 24 ? 44 89 44 24")
SIG(RenderSphere,                    "engine.dll", "48 8B C4 44 89 48 ? F3 0F 11 48")
SIG(RenderTriangle,                  "engine.dll", "48 83 EC ? 41 8B C1 44 88 4C 24")
SIG(RenderWireframeBox,              "engine.dll", "48 89 5C 24 ? 48 89 74 24 ? 48 89 7C 24 ? 55 41 54 41 55 41 56 41 57 48 8D AC 24 ? ? ? ? 48 81 EC ? ? ? ? 49 8B F9")
SIG(RenderWireframeSweptBox,         "engine.dll", "48 8B C4 48 89 58 ? 48 89 50 ? 48 89 48 ? 55 56 57 41 54 41 55 41 56 41 57 48 8D A8 ? ? ? ? 48 81 EC ? ? ? ? 0F 29 70")
SIG(VertexColor,                     "engine.dll", "48 89 05 ? ? ? ? E8 ? ? ? ? 48 8B 7C 24")
SIG(VertexColorIgnoreZ,              "engine.dll", "48 89 05 ? ? ? ? 48 83 C4 ? C3 CC CC CC CC CC CC CC CC CC 48 8B C4")
SIG(Wireframe,                       "engine.dll", "48 89 05 ? ? ? ? E8 ? ? ? ? 48 85 C0 74 ? 48 8D 15 ? ? ? ? 48 8B C8 E8 ? ? ? ? 48 8B F8 EB ? 48 8B FB 41 B8 ? ? ? ? 48 8D 15 ? ? ? ? 48 8B CF E8 ? ? ? ? 41 B8 ? ? ? ? 48 8D 15 ? ? ? ? 48 8B CF E8 ? ? ? ? 41 B8")
SIG(WireframeIgnoreZ,                "engine.dll", "48 89 05 ? ? ? ? E8 ? ? ? ? 48 85 C0 74 ? 48 8D 15 ? ? ? ? 48 8B C8 E8 ? ? ? ? 48 8B F8 EB ? 48 8B FB 41 B8 ? ? ? ? 48 8D 15 ? ? ? ? 48 8B CF E8 ? ? ? ? 41 B8 ? ? ? ? 48 8D 15 ? ? ? ? 48 8B CF E8 ? ? ? ? 48 8B 0D")
SIG(_CMapLoadHelper,                 "engine.dll", "40 53 48 83 EC ? 48 8B D9 48 8B 49 ? 48 85 C9 74 ? E8 ? ? ? ? 48 8B 53")

// ====================================================================================================
// server.dll  -  listen-server code; only reachable when hosting (used for crit / seed-prediction helpers)
// ====================================================================================================

// CBaseAnimating
SIG(CBaseAnimating_DrawServerHitboxes,                 "server.dll", "44 88 44 24 ? 53 48 81 EC")
SIG(CBaseAnimating_DrawServerHitboxes_BoxAngles_Call,  "server.dll", "8B 84 24 ? ? ? ? 49 83 C6")

// Free functions / one-offs
SIG(GetAnimationEvent,        "server.dll", "48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC ? 0F 29 74 24 ? 0F 28 F3 49 8B F0")
SIG(NDebugOverlay_BoxAngles,  "server.dll", "48 83 EC ? 4C 8B D9 48 8B 0D ? ? ? ? 48 85 C9 74 ? 8B 84 24 ? ? ? ? F3 0F 10 84 24 ? ? ? ? 4C 8B 11 F3 0F 11 44 24 ? 89 44 24 ? 8B 84 24 ? ? ? ? 89 44 24 ? 8B 84 24 ? ? ? ? 89 44 24 ? 8B 84 24 ? ? ? ? 89 44 24 ? 4C 89 4C 24")
SIG(UTIL_PlayerByIndex,       "server.dll", "48 83 EC ? 8B D1 85 C9 7E ? 48 8B 05")

// ====================================================================================================
// materialsystem.dll  -  material / texture system
// ====================================================================================================

// Free functions / one-offs
SIG(CMaterial_Uncache,  "materialsystem.dll", "48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 57 48 81 EC ? ? ? ? 48 8B F9")

// ====================================================================================================
// vgui2.dll  -  VGUI panels
// ====================================================================================================

// Free functions / one-offs
SIG(CVGui_RunFrame,  "vgui2.dll", "48 8B C4 53 48 81 EC")

// ====================================================================================================
// vguimatsurface.dll  -  VGUI surface / cursor handling
// ====================================================================================================

// CMatSystemSurface
SIG(CMatSystemSurface_FinishDrawing,  "vguimatsurface.dll", "40 53 48 83 EC ? 33 C9")
SIG(CMatSystemSurface_StartDrawing,   "vguimatsurface.dll", "40 53 56 57 48 83 EC ? 48 8B F9 80 3D")

// ====================================================================================================
// vphysics.dll  -  physics
// ====================================================================================================

// Free functions / one-offs
SIG(CPhysicsObject_OutputDebugInfo,  "vphysics.dll", "48 8B C4 55 53 56 57 41 54 41 55 41 56 41 57 48 8D 68")

// ====================================================================================================
// Debug-only (compiled when SEEDPRED_DEBUG is defined)
// ====================================================================================================
#ifdef SEEDPRED_DEBUG
SIG(CBasePlayer_ProcessUsercmds,  "server.dll", "40 53 55 56 57 41 54 48 83 EC ? 4C 89 6C 24")
SIG(FX_FireBullets_Server,        "server.dll", "48 89 5C 24 ? 4C 89 4C 24 ? 55 56 41 54")
#endif

// ====================================================================================================
// Debug-only (compiled when SERVER_CRIT_DATA is defined)
// ====================================================================================================
#ifdef SERVER_CRIT_DATA
SIG(CTFGameStats_FindPlayerStats,  "server.dll", "4C 8B C1 48 85 D2 75")
#endif

#undef SIG
#undef SIG_OFS
