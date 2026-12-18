// HookList.cpp
//
// Every game-function hook of the cheat in ONE file, grouped by what it touches.
//
// How a hook works:
//   MAKE_HOOK(Name, address, ReturnType, args...)   defines Hooks::Name::Func (our replacement) and registers it.
//       "address" is either a signature (S::Name(), see Utils/Signatures/SignatureList.inl) or a
//       virtual-table slot (U::Memory.GetVirtual(interface, index)).
//   CALL_ORIGINAL(args...)    runs the real game function (the trampoline MinHook created).
//   DEBUG_RETURN(...)         debug builds only: lets a hook be toggled off in the menu to compare behaviour.
//   _ReturnAddress()          "who called the game function?" - used to change behaviour for ONE call site
//                             only (compare with an S::..._Call() signature) without affecting the rest of the game.
//
// Convention: a hook that only needs "if (feature off) return CALL_ORIGINAL(...)" is kept as small as possible;
// per-hook helpers (structs, statics) sit right above the hook that uses them.
// To add a hook: put it in the matching section below and add its signature to SignatureList.inl.

// Game SDK (interfaces, entity classes, helpers)
#include "../SDK/SDK.h"
#include "../SDK/Definitions.h"

// Cheat features the hooks call into
#include "../Features/Aimbot/Aimbot.h"
#include "../Features/Aimbot/AutoHeal/AutoHeal.h"
#include "../Features/AntiCheatCompatibility/AntiCheatCompatibility.h"
#include "../Features/Backtrack/Backtrack.h"
#include "../Features/Binds/Binds.h"
#include "../Features/CheatDetection/CheatDetection.h"
#include "../Features/Commands/Commands.h"
#include "../Features/CritHack/CritHack.h"
#include "../Features/Debug/Debug.h"
#include "../Features/EnginePrediction/EnginePrediction.h"
#include "../Features/ImGui/Menu/Menu.h"
#include "../Features/ImGui/Render.h"
#include "../Features/Misc/AutoQueue/AutoQueue.h"
#include "../Features/Misc/AutoVote/AutoVote.h"
#include "../Features/Misc/Misc.h"
#include "../Features/NetworkFix/NetworkFix.h"
#include "../Features/NoSpread/NoSpread.h"
#include "../Features/NoSpread/NoSpreadHitscan/NoSpreadHitscan.h"
#include "../Features/Output/Output.h"
#include "../Features/PacketManip/AntiAim/AntiAim.h"
#include "../Features/PacketManip/PacketManip.h"
#include "../Features/Players/PlayerCore.h"
#include "../Features/Players/PlayerUtils.h"
#include "../Features/Resolver/Resolver.h"
#include "../Features/Simulation/MovementSimulation/MovementSimulation.h"
#include "../Features/Simulation/ProjectileSimulation/ProjectileSimulation.h"
#include "../Features/Spectate/Spectate.h"
#include "../Features/Ticks/Ticks.h"
#include "../Features/Visuals/CameraWindow/CameraWindow.h"
#include "../Features/Visuals/Chams/Chams.h"
#include "../Features/Visuals/ESP/ESP.h"
#include "../Features/Visuals/FakeAngle/FakeAngle.h"
#include "../Features/Visuals/Glow/Glow.h"
#include "../Features/Visuals/Groups/Groups.h"
#include "../Features/Visuals/Materials/Materials.h"
#include "../Features/Visuals/OffscreenArrows/OffscreenArrows.h"
#include "../Features/Visuals/PlayerConditions/PlayerConditions.h"
#include "../Features/Visuals/SpectatorList/SpectatorList.h"
#include "../Features/Visuals/Visuals.h"
#include "../Features/World/World.h"

// Core
#include "../Core/Core.h"

// Third party
#include <boost/algorithm/string/split.hpp>
#include <boost/algorithm/string/classification.hpp>

// ====================================================================================================
// 1. FRAME LOOP & LEVEL LIFECYCLE
// Entry points: the per-tick loop, per-command callback, frame stages and map load/unload.
// ====================================================================================================

// Engine's per-frame client tick (builds & sends usercmds). Our main entry: runs binds, network fix and the
// tickbase / doubletap logic around the original.
MAKE_HOOK(CL_Move, S::CL_Move(), void,
	float accumulated_extra_samples, bool bFinalTick)
{
	DEBUG_RETURN(CL_Move, accumulated_extra_samples, bFinalTick);

	if (G::Unload)
		return CALL_ORIGINAL(accumulated_extra_samples, bFinalTick);

	F::NetworkFix.FixInputDelay(bFinalTick);
	F::Backtrack.m_iTickCount = I::GlobalVars->tickcount + 1;
	if (!Vars::Misc::Game::NetworkFix.Value && !SDK::IsLoopback())
		F::Backtrack.m_iTickCount--;

	F::Binds.Run();
	H::ConVars.Modify(Vars::Misc::Exploits::UnlockCVars.Value);
	F::Backtrack.SendLerp();
	F::Misc.PingReducer();

	F::Ticks.Move(accumulated_extra_samples, bFinalTick);

	F::PlayerCore.Run();
	F::AutoQueue.Run();
	F::Visuals.Tick();
	F::Output.Move();
}


static no_inline void UpdateInfo(CTFPlayer* pLocal, CTFWeaponBase* pWeapon, CUserCmd* pCmd)
{
	G::PSilentAngles = G::SilentAngles = G::Attacking = G::Throwing = false;
	G::LastUserCmd = G::CurrentUserCmd ? G::CurrentUserCmd : pCmd;
	G::CurrentUserCmd = pCmd;
	G::OriginalCmd = *pCmd;

	if (!pWeapon)
		return;

	SDK::CanAttack(pLocal, pWeapon, pCmd, G::CanPrimaryAttack, G::CanSecondaryAttack, G::Reloading);
	G::Attacking = SDK::IsAttacking(pLocal, pWeapon, pCmd);
	G::PrimaryWeaponType = SDK::GetWeaponType(pWeapon, &G::SecondaryWeaponType);
	G::CanHeadshot = pWeapon->CanHeadshot() || pWeapon->AmbassadorCanHeadshot(TICKS_TO_TIME(pLocal->m_nTickBase()));
}

// Called once per usercmd. After the game fills the cmd we run every feature (aimbot, movement, antiaim...)
// and decide bSendPacket.
MAKE_HOOK(CHLClient_CreateMove, U::Memory.GetVirtual(I::Client, 21), void,
	void* rcx, int sequence_number, float input_sample_frametime, bool active)
{
	DEBUG_RETURN(CHLClient_CreateMove, rcx, sequence_number, input_sample_frametime, active);

	CALL_ORIGINAL(rcx, sequence_number, input_sample_frametime, active);

	auto pLocal = H::Entities.GetLocal();
	auto pWeapon = H::Entities.GetWeapon();
	if (!pLocal)
		return;

	bool* pSendPacket = reinterpret_cast<bool*>(uintptr_t(_AddressOfReturnAddress()) + 0x20);
	CUserCmd* pCmd = &I::Input->m_pCommands[sequence_number % MULTIPLAYER_BACKUP];

	I::Prediction->Update(I::ClientState->m_nDeltaTick, I::ClientState->m_nDeltaTick > 0, I::ClientState->last_command_ack, I::ClientState->lastoutgoingcommand + I::ClientState->chokedcommands);

	UpdateInfo(pLocal, pWeapon, pCmd);
		F::Spectate.CreateMove(pCmd);
		F::Backtrack.CreateMove(pCmd);
		F::Misc.RunPre(pLocal, pCmd);
	F::Ticks.Start(pLocal, pCmd);
		F::Aimbot.Run(pLocal, pWeapon, pCmd);
	F::Ticks.End(pLocal, pCmd);
		F::CritHack.Run(pLocal, pWeapon, pCmd);
		F::NoSpread.Run(pLocal, pWeapon, pCmd);
		F::Misc.RunPost(pLocal, pCmd);
		F::PacketManip.Run(pLocal, pWeapon, pCmd, pSendPacket);
		F::Ticks.CreateMove(pLocal, pWeapon, pCmd, pSendPacket);
		F::AntiAim.Run(pLocal, pWeapon, pCmd, *pSendPacket);
		F::AntiCheatCompatibility.CreateMove(pCmd, pSendPacket);
		F::Visuals.CreateMove(pLocal, pWeapon);
		F::Visuals.LocalAnimations(pLocal, pWeapon, pCmd, *pSendPacket);
	F::EnginePrediction.End(pLocal, pCmd);
		F::Resolver.CreateMove();
		F::NoSpreadHitscan.AskForPlayerPerf();
	G::Choking = !*pSendPacket, G::LastUserCmd = pCmd;
}


// Called at each stage of a client frame (net update start/end, render start...). Used to refresh entities
// and run per-frame features at the right moment.
MAKE_HOOK(CHLClient_FrameStageNotify, U::Memory.GetVirtual(I::Client, 35), void,
	void* rcx, ClientFrameStage_t curStage)
{
	DEBUG_RETURN(CHLClient_FrameStageNotify, rcx, curStage);

	if (G::Unload)
		return CALL_ORIGINAL(rcx, curStage);

	CALL_ORIGINAL(rcx, curStage);

	switch (curStage)
	{
	case FRAME_NET_UPDATE_START:
	{
		auto pLocal = H::Entities.GetLocal();
		F::Spectate.NetUpdateStart(pLocal);

		H::Entities.Clear();
		break;
	}
	case FRAME_NET_UPDATE_END:
	{
		H::Entities.Store();
		F::PlayerUtils.Store();

		F::Backtrack.Store();
		F::MoveSim.Store();
		F::CritHack.Store();
		F::Aimbot.Store();

		auto pLocal = H::Entities.GetLocal();
		F::Groups.Store(pLocal);
		F::ESP.Store(pLocal);
		F::Chams.Store(pLocal);
		F::Glow.Store(pLocal);
		F::OffscreenArrows.Store();
		F::Visuals.Store();

		F::CheatDetection.Run();
		F::Spectate.NetUpdateEnd(pLocal);

		F::Visuals.Modulate();
		F::Visuals.DrawHitboxes(1);
		break;
	}
	case FRAME_RENDER_START:
		for (auto& tBind : F::Binds.m_vBinds)
		{	// don't drop inputs for binds
			if (tBind.m_iType != BindEnum::Key)
				continue;

			auto& tKey = tBind.m_tKeyStorage;

			bool bOldIsDown = tKey.m_bIsDown;
			bool bOldIsPressed = tKey.m_bIsPressed;
			bool bOldIsDouble = tKey.m_bIsDouble;
			bool bOldIsReleased = tKey.m_bIsReleased;

			U::KeyHandler.StoreKey(tBind.m_iKey, &tKey);

			tKey.m_bIsDown = tKey.m_bIsDown || bOldIsDown;
			tKey.m_bIsPressed = tKey.m_bIsPressed || bOldIsPressed;
			tKey.m_bIsDouble = tKey.m_bIsDouble || bOldIsDouble;
			tKey.m_bIsReleased = tKey.m_bIsReleased || bOldIsReleased;
		}
	}
}


// Map is unloading: clear cached entities and reset prediction/spectate state before the game frees them.
MAKE_HOOK(CHLClient_LevelShutdown, U::Memory.GetVirtual(I::Client, 7), void,
	void* rcx)
{
	DEBUG_RETURN(CHLClient_LevelShutdown, rcx);

	H::Entities.Clear(true);
	F::EnginePrediction.Unload();
	F::Spectate.Reset();

	CALL_ORIGINAL(rcx);
}


// Map finished loading: reload materials/textures and reset per-map feature state (backtrack, ticks...).
MAKE_HOOK(CViewRender_LevelInit, U::Memory.GetVirtual(I::ViewRender, 1), void,
	void* rcx)
{
	DEBUG_RETURN(CViewRender_LevelInit, rcx);

	F::Materials.ReloadMaterials();
	F::Visuals.OverrideWorldTextures();

	F::Backtrack.Reset();
	F::Ticks.Reset();
	F::NoSpreadHitscan.Reset();
	F::CheatDetection.Reset();
	F::Resolver.Reset();
	F::Spectate.Reset();

	CALL_ORIGINAL(rcx);
}


// Engine is quitting to desktop: flag the cheat to unload cleanly first.
MAKE_HOOK(HostState_Shutdown, S::HostState_Shutdown(), void,
	)
{
	DEBUG_RETURN(HostState_Shutdown);

	U::Core.m_bUnload = true;
	CALL_ORIGINAL();
}

// Engine is restarting: same as shutdown, flag the cheat to unload.
MAKE_HOOK(HostState_Restart, S::HostState_Restart(), void,
	)
{
	DEBUG_RETURN(HostState_Restart);

	U::Core.m_bUnload = true;
	CALL_ORIGINAL();
}


// Engine loads the map model: cache brushes/planes/entities needed by the world visuals.
MAKE_HOOK(CModelLoader_Map_LoadModel, S::CModelLoader_Map_LoadModel(), void,
	void* rcx, model_t* mod)
{
	DEBUG_RETURN(CModelLoader_Map_LoadModel, rcx, mod);

	CALL_ORIGINAL(rcx, mod);

	F::World.CacheBoxBrushes();
	F::World.CachePlaneBrushes();
	F::World.CacheEntities();
}

// Renderer level init: cache static props once the map's props exist.
MAKE_HOOK(R_LevelInit, S::R_LevelInit(), void,
	)
{
	DEBUG_RETURN(R_LevelInit);

	CALL_ORIGINAL();

	F::World.CacheProps();
}

// Collision map is freed: drop our map caches so nothing points at freed memory.
MAKE_HOOK(CM_FreeMap, S::CM_FreeMap(), void,
	)
{
	DEBUG_RETURN(CM_FreeMap);

	CALL_ORIGINAL();

	F::World.Uncache();
}


//#include "../Features/Debug/Debug.h"

enum cmd_source_t
{
	src_client,
	src_command
};

// Every console command passes through here; lets us intercept / filter commands before the engine runs
// them.
MAKE_HOOK(Cbuf_ExecuteCommand, S::Cbuf_ExecuteCommand(), void,
	CCommand& args, cmd_source_t source)
{
    DEBUG_RETURN(Cbuf_ExecuteCommand, args, source);

	//F::Debug.AddText(args.GetCommandString(), I::GlobalVars->curtime + 1.f);

	if (args.ArgC())
	{
        const char* sCommand = args[0];
		std::deque<const char*> vArgs;
		for (int i = 1; i < args.ArgC(); i++)
			vArgs.push_back(args[i]);

        if (F::Commands.Run(sCommand, vArgs))
            return;
	}

    CALL_ORIGINAL(args, source);
}


//#define DEBUG_VISUALS
#ifdef DEBUG_VISUALS
#endif

// Server->client user messages. Feeds votes to Output/AutoVote, medic calls to AutoHeal and TextMsg lines
// to NoSpread's player-perf parser.
MAKE_HOOK(CHLClient_DispatchUserMessage, U::Memory.GetVirtual(I::Client, 36), bool,
	void* rcx, UserMessageType type, bf_read& msgData)
{
	DEBUG_RETURN(CHLClient_DispatchUserMessage, rcx, type, msgData);

	auto bufData = reinterpret_cast<const char*>(msgData.m_pData);
	msgData.SetAssertOnOverflow(false);
	msgData.Seek(0);

	switch (type)
	{
	case VoteStart:
		F::Output.UserMessage(msgData);
		F::AutoVote.UserMessage(msgData);

		break;
	case VoiceSubtitle:
	{
		int iEntityID = msgData.ReadByte();
		int iVoiceMenu = msgData.ReadByte();
		int iCommandID = msgData.ReadByte();
		if (iVoiceMenu == 1 && iCommandID == 6)
			F::AutoHeal.m_mMedicCallers[iEntityID];

		break;
	}
	case TextMsg:
	{
		char rawMsg[256]; msgData.ReadString(rawMsg, sizeof(rawMsg), true);
		msgData.Seek(0);
		std::string sMsg = rawMsg;
		if (!sMsg.empty())
		{
			sMsg.erase(sMsg.begin());

			if (F::NoSpreadHitscan.ParsePlayerPerf(sMsg))
				return true;

#ifdef DEBUG_VISUALS
			if (sMsg.find("[Box] ") == 0)
			{
				try
				{
					sMsg.replace(0, strlen("[Box] "), "");
					std::vector<std::string> vValues = {};
					boost::split(vValues, sMsg, boost::is_any_of(" "));
					if (vValues.size() != 17)
						return true;

					Vec3 vOrigin = { std::stof(vValues[0]), std::stof(vValues[1]), std::stof(vValues[2]) };
					Vec3 vMins = { std::stof(vValues[3]), std::stof(vValues[4]), std::stof(vValues[5]) };
					Vec3 vMaxs = { std::stof(vValues[6]), std::stof(vValues[7]), std::stof(vValues[8]) };
					Vec3 vAngles = { std::stof(vValues[9]), std::stof(vValues[10]), std::stof(vValues[11]) };
					Color_t tColor = { byte(std::stoi(vValues[12])), byte(std::stoi(vValues[13])), byte(std::stoi(vValues[14])), byte(255 - std::stoi(vValues[15])) };
					float flDuration = std::stof(vValues[16]);

					G::BoxStorage.emplace_back(vOrigin, vMins, vMaxs, vAngles, I::GlobalVars->curtime + flDuration, tColor, Color_t(0, 0, 0, 0), true);
				}
				catch (...) {}

				return true;
			}
			if (sMsg.find("[Line] ") == 0)
			{
				try
				{
					sMsg.replace(0, strlen("[Line] "), "");
					std::vector<std::string> vValues = {};
					boost::split(vValues, sMsg, boost::is_any_of(" "));
					if (vValues.size() != 11)
						return true;

					Vec3 vStart = { std::stof(vValues[0]), std::stof(vValues[1]), std::stof(vValues[2]) };
					Vec3 vEnd = { std::stof(vValues[3]), std::stof(vValues[4]), std::stof(vValues[5]) };
					Color_t tColor = { byte(std::stoi(vValues[6])), byte(std::stoi(vValues[7])), byte(std::stoi(vValues[8])), byte(255 - std::stoi(vValues[9])) };
					float flDuration = std::stof(vValues[10]);

					G::LineStorage.emplace_back(std::pair<Vec3, Vec3>(vStart, vEnd), I::GlobalVars->curtime + flDuration, tColor, true);
				}
				catch (...) {}

				return true;
			}
#endif

			if (Vars::Misc::Automation::AntiAutobalance.Value
				&& FNV1A::Hash32(sMsg.c_str()) == FNV1A::Hash32Const("#TF_Autobalance_TeamChangePending") && !I::EngineClient->IsPlayingDemo())
				I::EngineClient->ClientCmd_Unrestricted("retry");
		}
		break;
	}
	case VGUIMenu:
		if (Vars::Visuals::Removals::MOTD.Value && bufData
			&& FNV1A::Hash32(bufData) == FNV1A::Hash32Const("info"))
		{
			I::EngineClient->ClientCmd_Unrestricted("closedwelcomemenu");
			return true;
		}
		break;
	case ForcePlayerViewAngles:
		return Vars::Visuals::Removals::AngleForcing.Value ? true : CALL_ORIGINAL(rcx, type, msgData);
	case SpawnFlyingBird:
	case PlayerGodRayEffect:
	case PlayerTauntSoundLoopStart:
	case PlayerTauntSoundLoopEnd:
		return Vars::Visuals::Removals::Taunts.Value ? true : CALL_ORIGINAL(rcx, type, msgData);
	case Shake:
	case Fade:
	case Rumble:
		return Vars::Visuals::Removals::ScreenEffects.Value ? true : CALL_ORIGINAL(rcx, type, msgData);
	}

	msgData.Seek(0);
	return CALL_ORIGINAL(rcx, type, msgData);
}


// ====================================================================================================
// 2. INPUT, PREDICTION & WEAPON LOGIC
// Usercmd handling, client prediction, crits and weapon behaviour.
// ====================================================================================================

// Returns the usercmd for a sequence number. Replaced with a direct array lookup so we always get the exact
// command we edited (no verified-cmd indirection).
MAKE_HOOK(CInput_GetUserCmd, U::Memory.GetVirtual(I::Input, 8), CUserCmd*,
	void* rcx, int sequence_number)
{
	DEBUG_RETURN(CInput_GetUserCmd, rcx, sequence_number);

	return &I::Input->m_pCommands[sequence_number % MULTIPLAYER_BACKUP];
}


// Normally re-checks a cmd's CRC. Emptied: our edited commands never need validating.
MAKE_HOOK(CInput_ValidateUserCmd, S::CInput_ValidateUserCmd(), void,
	void* rcx, CUserCmd* usercmd, int sequence_number)
{
	DEBUG_RETURN(CInput_ValidateUserCmd, rcx, usercmd, sequence_number);
}


// Applies mouse movement to the view angles. Removes the turn-rate cap while holding a shield charge when
// ShieldTurnRate is on.
MAKE_HOOK(CTFInput_ApplyMouse, S::CTFInput_ApplyMouse(), void,
	void* rcx, QAngle& viewangles, CUserCmd* cmd, float mouse_x, float mouse_y)
{
	DEBUG_RETURN(CTFInput_ApplyMouse, rcx, viewangles, cmd, mouse_x, mouse_y);

	// we should maybe predict the shield cond for better accuracy

	CALL_ORIGINAL(rcx, viewangles, cmd, mouse_x, mouse_y);

	if (!Vars::Misc::Movement::ShieldTurnRate.Value)
		return;

	auto pLocal = H::Entities.GetLocal();
	auto pCmd = G::CurrentUserCmd;
	if (!pLocal || !pCmd || !pLocal->InCond(TF_COND_SHIELD_CHARGE))
		return;

	float flOriginalFrame = I::GlobalVars->frametime;
	I::GlobalVars->frametime = TICK_INTERVAL;
	float flCap = S::CTFPlayerShared_CalculateChargeCap.Call<float>(pLocal->m_Shared()) * 2.5f;
	I::GlobalVars->frametime = flOriginalFrame;

	float flOldYaw = pCmd->viewangles.y;
	float& flNewYaw = viewangles.y;
	float flDiff = abs(flOldYaw) - abs(flNewYaw);
	if (flDiff > flCap)
	{
		if (flNewYaw > flOldYaw)
			flNewYaw = flOldYaw + flCap;
		else
			flNewYaw = flOldYaw - flCap;
	}
}

// Caps yaw while charging with a shield. Skipped when ShieldTurnRate is on so you can turn freely.
MAKE_HOOK(CTFInput_CAM_CapYaw, S::CTFInput_CAM_CapYaw(), float,
	void* rcx, float fVal)
{
	DEBUG_RETURN(CTFInput_CAM_CapYaw, rcx, fVal);

	if (!Vars::Misc::Movement::ShieldTurnRate.Value)
		return CALL_ORIGINAL(rcx, fVal);

	return fVal;
}


// Remembers a shifted command so prediction can compensate for the skipped ticks.
struct TickbaseFix_t
{
	CUserCmd* m_pCmd;
	int m_iLastOutgoingCommand;
	int m_iTickbaseShift;
};
static std::vector<TickbaseFix_t> s_vTickbaseFixes = {};

// Client prediction runs a command here. We record tickbase corrections for shifted (doubletap/warp) ticks
// so prediction stays in sync.
MAKE_HOOK(CPrediction_RunSimulation, S::CPrediction_RunSimulation(), void,
	void* rcx, int current_command, float curtime, CUserCmd* cmd, CTFPlayer* localPlayer)
{
	DEBUG_RETURN(CPrediction_RunSimulation, rcx, current_command, curtime, cmd, localPlayer);

	if (F::Ticks.m_bShifting && F::Ticks.m_iShiftedTicks + 1 == F::Ticks.m_iShiftStart)
	{
		s_vTickbaseFixes.emplace_back(G::CurrentUserCmd, I::ClientState->lastoutgoingcommand, F::Ticks.m_iShiftStart - F::Ticks.m_iShiftedGoal);
		F::Ticks.m_bShifting = false;
	}

	for (auto it = s_vTickbaseFixes.begin(); it != s_vTickbaseFixes.end();)
	{
		if (it->m_iLastOutgoingCommand < I::ClientState->last_command_ack)
		{
			it = s_vTickbaseFixes.erase(it);
			continue;
		}
		if (cmd == it->m_pCmd)
		{
			localPlayer->m_nTickBase() -= it->m_iTickbaseShift;
			break;
		}
		++it;
	}

	F::EnginePrediction.AdjustPlayers(localPlayer);
	CALL_ORIGINAL(rcx, current_command, curtime, cmd, localPlayer);
	F::EnginePrediction.RestorePlayers();
}


// Game sometimes disables prediction for certain conds. Always false so prediction stays on.
MAKE_HOOK(CTFPlayerShared_ShouldSuppressPrediction, S::CTFPlayerShared_ShouldSuppressPrediction(), bool,
	void* rcx)
{
	DEBUG_RETURN(CTFPlayerShared_ShouldSuppressPrediction, rcx);

	return false;
}


// Pushes the player away from teammates when overlapping. Skipped when NoPush is on.
MAKE_HOOK(CTFPlayer_AvoidPlayers, S::CTFPlayer_AvoidPlayers(), void,
	void* rcx, CUserCmd* pCmd)
{
	DEBUG_RETURN(CTFPlayer_AvoidPlayers, rcx, pCmd);

	if (Vars::Misc::Movement::NoPush.Value)
		return;

	CALL_ORIGINAL(rcx, pCmd);
}


struct animevent_t
{
	int				event;
	const char*		options;
	float			cycle;
	float			eventtime;
	int				type;
	CBaseAnimating* pSource;
};

typedef enum
{
	AE_INVALID = -1,
	AE_EMPTY,
	AE_NPC_LEFTFOOT,
	AE_NPC_RIGHTFOOT,
	AE_NPC_BODYDROP_LIGHT,
	AE_NPC_BODYDROP_HEAVY,
	AE_NPC_SWISHSOUND,
	AE_NPC_180TURN,
	AE_NPC_ITEM_PICKUP,
	AE_NPC_WEAPON_DROP,
	AE_NPC_WEAPON_SET_SEQUENCE_NAME,
	AE_NPC_WEAPON_SET_SEQUENCE_NUMBER,
	AE_NPC_WEAPON_SET_ACTIVITY,
	AE_NPC_HOLSTER,
	AE_NPC_DRAW,
	AE_NPC_WEAPON_FIRE,
	AE_CL_PLAYSOUND,
	AE_SV_PLAYSOUND,
	AE_CL_STOPSOUND,
	AE_START_SCRIPTED_EFFECT,
	AE_STOP_SCRIPTED_EFFECT,
	AE_CLIENT_EFFECT_ATTACH,
	AE_MUZZLEFLASH,
	AE_NPC_MUZZLEFLASH,
	AE_THUMPER_THUMP,
	AE_AMMOCRATE_PICKUP_AMMO,
	AE_NPC_RAGDOLL,
	AE_NPC_ADDGESTURE,
	AE_NPC_RESTARTGESTURE,
	AE_NPC_ATTACK_BROADCAST,
	AE_NPC_HURT_INTERACTION_PARTNER,
	AE_NPC_SET_INTERACTION_CANTDIE,
	AE_SV_DUSTTRAIL,
	AE_CL_CREATE_PARTICLE_EFFECT,
	AE_RAGDOLL,
	AE_CL_ENABLE_BODYGROUP,
	AE_CL_DISABLE_BODYGROUP,
	AE_CL_BODYGROUP_SET_VALUE,
	AE_CL_BODYGROUP_SET_VALUE_CMODEL_WPN,
	AE_WPN_PRIMARYATTACK,
	AE_WPN_INCREMENTAMMO,
	AE_WPN_HIDE,
	AE_WPN_UNHIDE,
	AE_WPN_PLAYWPNSOUND,
	AE_RD_ROBOT_POP_PANELS_OFF,
	AE_TAUNT_ENABLE_MOVE,
	AE_TAUNT_DISABLE_MOVE,
	AE_CL_REMOVE_PARTICLE_EFFECT,
	LAST_SHARED_ANIMEVENT,
} Animevent;

// Per-frame weapon logic (fire / reload). Only intervenes for reloading rocket launchers & the Cow Mangler
// (Beggar's has its own check); everything else passes straight through.
MAKE_HOOK(CBasePlayer_ItemPostFrame, S::CBasePlayer_ItemPostFrame(), void,
	void* rcx)
{
	DEBUG_RETURN(CBasePlayer_ItemPostFrame, rcx);

	auto pLocal = reinterpret_cast<CTFPlayer*>(rcx);
	auto pWeapon = H::Entities.GetWeapon();
	if (!pWeapon)
		return CALL_ORIGINAL(rcx);

	switch (pWeapon->GetWeaponID())
	{
	case TF_WEAPON_ROCKETLAUNCHER:
	case TF_WEAPON_ROCKETLAUNCHER_DIRECTHIT:
	case TF_WEAPON_PARTICLE_CANNON:
		if (!pWeapon->IsInReload())
			return CALL_ORIGINAL(rcx);
		break;
	default:
		return CALL_ORIGINAL(rcx);
	}

	if (pWeapon->m_iItemDefinitionIndex() == Soldier_m_TheBeggarsBazooka)
	{
		if (I::GlobalVars->curtime < pLocal->m_flNextAttack())
			return CALL_ORIGINAL(rcx);
	}
	else
	{
		// not perfect but seems to work fine enough for casual use
		auto pViewmodel = pLocal->m_hViewModel()->As<CBaseAnimating>();
		if (!pViewmodel)
			return CALL_ORIGINAL(rcx);

		auto pStudio = pViewmodel->m_pStudioHdr();
		if (!pStudio)
			return CALL_ORIGINAL(rcx);

		float flReloadTime = pViewmodel->SequenceDuration();
		float flReloadSpeed = 1.f / pViewmodel->m_flPlaybackRate();

		float flLastCycle = (I::GlobalVars->curtime - pWeapon->m_flReloadPriorNextFire() - TICK_INTERVAL) / (flReloadTime * flReloadSpeed);
		float flCurrCycle = (I::GlobalVars->curtime - pWeapon->m_flReloadPriorNextFire()) / (flReloadTime * flReloadSpeed);

		animevent_t event; int index = 0;
		index = S::GetAnimationEvent.Call<int>(pStudio, pViewmodel->m_nSequence(), &event, flLastCycle, flCurrCycle, index);
		if (!index || event.event != AE_WPN_INCREMENTAMMO)
			return CALL_ORIGINAL(rcx);
	}

	CALL_ORIGINAL(rcx);
	pWeapon->IncrementAmmo();
	pWeapon->m_bReloadedThroughAnimEvent() = true;
}


static bool s_bOriginalFired = false;

// Grappling hook frame logic. Temporarily clears its 'fired' flag, which otherwise breaks prediction for
// this weapon.
MAKE_HOOK(CTFGrapplingHook_ItemPostFrame, S::CTFGrapplingHook_ItemPostFrame(), void,
	void* rcx)
{
	static bool& bFired = *reinterpret_cast<bool*>(U::Memory.RelToAbs(S::CTFGrapplingHook_ItemPostFrame_Fired()));
	s_bOriginalFired = bFired;
	bFired = false; // this var breaks prediction for this weapon pretty hard otherwise
	CALL_ORIGINAL(rcx);
}

// Grappling hook fire. Marks the shot as not first-time-predicted so the deny sound isn't spammed.
MAKE_HOOK(CTFGrapplingHook_PrimaryAttack, S::CTFGrapplingHook_PrimaryAttack(), void,
	void* rcx)
{
	bool bOriginalFirstTimePredicted = I::Prediction->m_bFirstTimePredicted;
	I::Prediction->m_bFirstTimePredicted = !s_bOriginalFired; // don't spam deny sound
	CALL_ORIGINAL(rcx);
	I::Prediction->m_bFirstTimePredicted = bOriginalFirstTimePredicted;
}


// Saved position/hull of a player, used to put them back after the temporary lag-compensation move.
struct Restore_t
{
	Vec3 m_vOrigin;
	Vec3 m_vMins;
	Vec3 m_vMaxs;
};

// Medigun heal attack. Does 'pseudo lag compensation' for the client: temporarily moves other players back
// to where the usercmd saw them, runs the heal trace, then restores them.
MAKE_HOOK(CWeaponMedigun_PrimaryAttack, S::CWeaponMedigun_PrimaryAttack(), void,
	void* rcx)
{
	DEBUG_RETURN(CWeaponMedigun_PrimaryAttack, rcx);

	auto pWeapon = reinterpret_cast<CWeaponMedigun*>(rcx);
	auto pOwner = pWeapon->m_hOwner()->As<CTFPlayer>();
	if (!pOwner || !pOwner->m_pCurrentCommand())
		return CALL_ORIGINAL(rcx);

	// do pseudo lagcomp for the client
	std::unordered_map<CBaseEntity*, Restore_t> mRestore = {};

	auto pCmd = pOwner->m_pCurrentCommand();
	float flTargetTime = TICKS_TO_TIME(pCmd->tick_count - TIME_TO_TICKS(F::Backtrack.GetFakeInterp()));
	for (auto pEntity : H::Entities.GetGroup(EntityEnum::PlayerTeam))
	{
		auto pPlayer = pEntity->As<CTFPlayer>();
		if (pPlayer == pOwner || !pPlayer->IsAlive() || pPlayer->IsAGhost())
			continue;

		std::vector<TickRecord*> vRecords = {};
		if (!F::Backtrack.GetRecords(pEntity, vRecords))
			continue;
		vRecords = F::Backtrack.GetValidRecords(vRecords);
		if (!vRecords.size())
			continue;

		for (auto pRecord : vRecords)
		{
			if (pRecord->m_flSimTime <= flTargetTime)
			{
				mRestore[pEntity] = { pEntity->GetAbsOrigin(), pEntity->m_vecMins(), pEntity->m_vecMaxs() };
				pEntity->SetAbsOrigin(pRecord->m_vOrigin);
				pEntity->m_vecMins() = pRecord->m_vMins;
				pEntity->m_vecMaxs() = pRecord->m_vMaxs;
				break;
			}
		}
	}

	CALL_ORIGINAL(rcx);

	for (auto& [pEntity, tRestore] : mRestore)
	{
		pEntity->SetAbsOrigin(tRestore.m_vOrigin);
		pEntity->m_vecMins() = tRestore.m_vMins;
		pEntity->m_vecMaxs() = tRestore.m_vMaxs;
	}
	mRestore.clear();
}


// Rocket launcher overload check; tracks the 'can_overload' attribute so we know when a misfire can happen.
MAKE_HOOK(CTFRocketLauncher_CheckReloadMisfire, S::CTFRocketLauncher_CheckReloadMisfire(), bool,
	void* rcx)
{
	DEBUG_RETURN(CTFRocketLauncher_CheckReloadMisfire, rcx);

	auto pWeapon = reinterpret_cast<CTFWeaponBase*>(rcx);
	if (!SDK::AttribHookValue(0, "can_overload", pWeapon))
		return false;

	auto pOwner = pWeapon->m_hOwner()->As<CTFPlayer>();
	int iClip1 = pWeapon->m_iClip1();
	if (pWeapon->m_bRemoveable()) // just using this var since it's in the datamap and doesn't seem to be used on the client
	{
		if (iClip1 > 0)
		{
			pWeapon->CalcIsAttackCritical();
			return true;
		}
		else
			pWeapon->m_bRemoveable() = false;
	}
	else if (iClip1 >= pWeapon->GetMaxClip1() || iClip1 > 0 && pOwner && pOwner->GetAmmoCount(pWeapon->m_iPrimaryAmmoType()) == 0)
	{
		pWeapon->CalcIsAttackCritical();
		pWeapon->m_bRemoveable() = true;
		return true;
	}

	return false;
}

// Rocket fire. Marks the launcher as non-removable for this shot (used for overload tracking).
MAKE_HOOK(CTFRocketLauncher_FireProjectile, S::CTFRocketLauncher_FireProjectile(), CBaseEntity*,
	void* rcx, CTFPlayer* pPlayer)
{
	DEBUG_RETURN(CTFRocketLauncher_FireProjectile, rcx, pPlayer);

	auto pWeapon = reinterpret_cast<CTFWeaponBase*>(rcx);
	pWeapon->m_bRemoveable() = false;
	return CALL_ORIGINAL(rcx, pPlayer);
}

// more accurate way to track this? either way doesn't matter too much
/*

MAKE_HOOK(CTFBat_Wood_LaunchBall, S::CTFBat_Wood_LaunchBall(), void,
	void* rcx)
{
	DEBUG_RETURN(CTFBat_Wood_LaunchBall, rcx);

	auto pWeapon = reinterpret_cast<CTFWeaponBase*>(rcx);
	pWeapon->CalcIsAttackCritical();

	return CALL_ORIGINAL(rcx);
}
*/


static int s_iCurrentSeed = -1;

// Rolls whether the next attack is a crit. Forces primary weapon mode, saves the seed on first prediction,
// and on re-prediction restores the crit counters afterwards (fixes minigun / flamethrower crit sounds).
MAKE_HOOK(CTFWeaponBase_CalcIsAttackCritical, S::CTFWeaponBase_CalcIsAttackCritical(), void,
	void* rcx)
{
	DEBUG_RETURN(CTFWeaponBase_CalcIsAttackCritical, rcx);

	auto pWeapon = reinterpret_cast<CTFWeaponBase*>(rcx);

	const auto nPreviousWeaponMode = pWeapon->m_iWeaponMode();
	pWeapon->m_iWeaponMode() = TF_WEAPON_PRIMARY_MODE;
	if (I::Prediction->m_bFirstTimePredicted)
	{
		CALL_ORIGINAL(rcx);
		s_iCurrentSeed = pWeapon->m_iCurrentSeed();
	}
	else // fixes minigun and flamethrower buggy crit sounds for the most part
	{
		float flOldCritTokenBucket = pWeapon->m_flCritTokenBucket();
		int nOldCritChecks = pWeapon->m_nCritChecks();
		int nOldCritSeedRequests = pWeapon->m_nCritSeedRequests();
		float flOldLastRapidFireCritCheckTime = pWeapon->m_flLastRapidFireCritCheckTime();
		float flOldCritTime = pWeapon->m_flCritTime();
		CALL_ORIGINAL(rcx);
		pWeapon->m_flCritTokenBucket() = flOldCritTokenBucket;
		pWeapon->m_nCritChecks() = nOldCritChecks;
		pWeapon->m_nCritSeedRequests() = nOldCritSeedRequests;
		pWeapon->m_flLastRapidFireCritCheckTime() = flOldLastRapidFireCritCheckTime;
		pWeapon->m_flCritTime() = flOldCritTime;
		pWeapon->m_iCurrentSeed() = s_iCurrentSeed; // make sure seed stays changed
	}
	pWeapon->m_iWeaponMode() = nPreviousWeaponMode;
}


// Gate for random crits. The server tracks 'observed crit chance' but the client doesn't, so we compute it
// from CritHack data to stay in sync with the server.
MAKE_HOOK(CTFWeaponBase_CanFireRandomCriticalShot, S::CTFWeaponBase_CanFireRandomCriticalShot(), bool,
	void* rcx, float flCritChance)
{	// not present on the client so it will always be a crit behind otherwise
	DEBUG_RETURN(CTFWeaponBase_CanFireRandomCriticalShot, rcx, flCritChance);

	int nRandomRangedCritDamage = F::CritHack.GetCritDamage();
	int nTotalDamage = F::CritHack.GetRangedDamage();
	if (!nTotalDamage)
		return true;

	auto pWeapon = reinterpret_cast<CTFWeaponBase*>(rcx);
	float flNormalizedDamage = nRandomRangedCritDamage / TF_DAMAGE_CRIT_MULTIPLIER;
	pWeapon->m_flObservedCritChance() = flNormalizedDamage / (flNormalizedDamage + (nTotalDamage - nRandomRangedCritDamage));

	return CALL_ORIGINAL(rcx, flCritChance);
}


// Picks the weapon fire sound. Swaps in the giant-robot (MvM) sounds when GiantWeaponSounds is on.
MAKE_HOOK(CTFWeaponBase_GetShootSound, S::CTFWeaponBase_GetShootSound(), const char*,
	void* rcx, int iIndex)
{
	DEBUG_RETURN(CTFWeaponBase_GetShootSound, rcx, iIndex);

	if (Vars::Misc::Sound::GiantWeaponSounds.Value)
	{
		auto pWeapon = H::Entities.GetWeapon();
		if (rcx == pWeapon)
		{	// credits: KGB
			int nOldTeam = pWeapon->m_iTeamNum();
			pWeapon->m_iTeamNum() = TF_TEAM_COUNT;
			auto sReturn = CALL_ORIGINAL(rcx, iIndex);
			pWeapon->m_iTeamNum() = nOldTeam;

			switch (FNV1A::Hash32(sReturn))
			{
			case FNV1A::Hash32Const("Weapon_FlameThrower.Fire"): return "MVM.GiantPyro_FlameStart";
			case FNV1A::Hash32Const("Weapon_FlameThrower.FireLoop"): return "MVM.GiantPyro_FlameLoop";
			case FNV1A::Hash32Const("Weapon_GrenadeLauncher.Single"): return "MVM.GiantDemoman_Grenadeshoot";
			}

			return sReturn;
		}
	}

	return CALL_ORIGINAL(rcx, iIndex);
}


// Crit-boost query. Only at the glow-color proxy call site: returns true when CritHack wants the crit glow
// effect forced on the local player.
MAKE_HOOK(CTFPlayerShared_IsCritBoosted, S::CTFPlayerShared_IsCritBoosted(), bool,
	void* rcx)
{
	DEBUG_RETURN(CTFPlayerShared_IsCritBoosted, rcx);

	const auto dwRetAddr = uintptr_t(_ReturnAddress());
	const auto dwDesired = S::CProxyModelGlowColor_OnBind_IsCritBoosted_Call();

	if (dwRetAddr != dwDesired)
		return CALL_ORIGINAL(rcx);

	auto pLocal = H::Entities.GetLocal();
	if (!pLocal || pLocal->m_Shared() != rcx || !F::CritHack.ShouldForceEffects(pLocal))
		return CALL_ORIGINAL(rcx);

	return true;
}


// Local player fires hitscan bullets: draws our custom bullet/crit tracers.
MAKE_HOOK(CTFPlayer_FireBullet, S::CTFPlayer_FireBullet(), void,
	void* rcx, CBaseCombatWeapon* pWeapon, const FireBulletsInfo_t& info, bool bDoEffects, int nDamageType, int nCustomDamageType)
{
	DEBUG_RETURN(CTFPlayer_FireBullet, rcx, pWeapon, info, nDamageType, nDamageType, nCustomDamageType);

	auto pLocal = reinterpret_cast<CTFPlayer*>(rcx);
	if (pLocal != H::Entities.GetLocal() || !pWeapon)
		return CALL_ORIGINAL(rcx, pWeapon, info, bDoEffects, nDamageType, nCustomDamageType);

	auto& sString = nDamageType & DMG_CRITICAL ? Vars::Visuals::Effects::CritTracer.Value : Vars::Visuals::Effects::BulletTracer.Value;
	auto uHash = FNV1A::Hash32(sString.c_str());
	if (uHash == FNV1A::Hash32Const("Default"))
		return CALL_ORIGINAL(rcx, pWeapon, info, bDoEffects, nDamageType, nCustomDamageType);
	else if (uHash == FNV1A::Hash32Const("None"))
		return;

	const Vec3 vStart = info.m_vecSrc;
	const Vec3 vEnd = vStart + info.m_vecDirShooting * info.m_flDistance;
	CGameTrace trace = {};
	CTraceFilterHitscan filter = {};
	filter.pSkip = pLocal;
	SDK::Trace(vStart, vEnd, MASK_SHOT | CONTENTS_GRATE, &filter, &trace);

	int iIndex = I::EngineClient->GetLocalPlayer();
	int iTeam = pLocal->m_iTeamNum();
	int iAttachment = pWeapon->LookupAttachment("muzzle");
	pWeapon->GetAttachment(iAttachment, trace.startpos);

	switch (uHash)
	{
	case FNV1A::Hash32Const("Big nasty"):
		H::Particles.ParticleTracer(iTeam == TF_TEAM_RED ? "bullet_bignasty_tracer01_blue" : "bullet_bignasty_tracer01_red", trace.startpos, trace.endpos, iIndex, iAttachment, true);
		break;
	case FNV1A::Hash32Const("Distortion trail"):
		H::Particles.ParticleTracer("tfc_sniper_distortion_trail", trace.startpos, trace.endpos, iIndex, iAttachment, true);
		break;
	case FNV1A::Hash32Const("Machina"):
		H::Particles.ParticleTracer(iTeam == TF_TEAM_RED ? "dxhr_sniper_rail_red" : "dxhr_sniper_rail_blue", trace.startpos, trace.endpos, iIndex, iAttachment, true);
		break;
	case FNV1A::Hash32Const("Sniper rail"):
		H::Particles.ParticleTracer("dxhr_sniper_rail", trace.startpos, trace.endpos, iIndex, iAttachment, true);
		break;
	case FNV1A::Hash32Const("Short circuit"):
		H::Particles.ParticleTracer(iTeam == TF_TEAM_RED ? "dxhr_lightningball_hit_zap_red" : "dxhr_lightningball_hit_zap_blue", trace.startpos, trace.endpos, iIndex, iAttachment, true);
		break;
	case FNV1A::Hash32Const("C.A.P.P.E.R"):
		H::Particles.ParticleTracer(iTeam == TF_TEAM_RED ? "bullet_tracer_raygun_red" : "bullet_tracer_raygun_blue", trace.startpos, trace.endpos, iIndex, iAttachment, true);
		break;
	case FNV1A::Hash32Const("Merasmus ZAP"):
		H::Particles.ParticleTracer("merasmus_zap", trace.startpos, trace.endpos, iIndex, iAttachment, true);
		break;
	case FNV1A::Hash32Const("Merasmus ZAP 2"):
		H::Particles.ParticleTracer("merasmus_zap_beam02", trace.startpos, trace.endpos, iIndex, iAttachment, true);
		break;
	case FNV1A::Hash32Const("Black ink"):
		H::Particles.ParticleTracer("merasmus_zap_beam01", trace.startpos, trace.endpos, iIndex, iAttachment, true);
		break;
	case FNV1A::Hash32Const("Line"):
	case FNV1A::Hash32Const("Line ignore Z"):
	{
		float flTime = I::GlobalVars->curtime + Vars::Visuals::Line::DrawDuration.Value;
		for (auto& tLine : G::LineStorage)
		{
			if (flTime != tLine.m_flTime)
			{
				G::LineStorage.clear();
				break;
			}
		}

		if (uHash == FNV1A::Hash32Const("Line"))
			G::LineStorage.emplace_back(std::pair<Vec3, Vec3>(trace.startpos, trace.endpos), flTime, Vars::Colors::Line.Value, true);
		else
			G::LineStorage.emplace_back(std::pair<Vec3, Vec3>(trace.startpos, trace.endpos), flTime, Vars::Colors::LineIgnoreZ.Value);
			
		break;
	}
	case FNV1A::Hash32Const("Beam"):
	{
		BeamInfo_t beamInfo;
		beamInfo.m_nType = 0;
		beamInfo.m_pszModelName = !Vars::Visuals::Beams::Model.Value.empty() ? Vars::Visuals::Beams::Model.Value.c_str() : "sprites/physbeam.vmt";
		beamInfo.m_nModelIndex = -1; // will be set by CreateBeamPoints if its -1
		beamInfo.m_flHaloScale = 0.0f;
		beamInfo.m_flLife = Vars::Visuals::Beams::Life.Value;
		beamInfo.m_flWidth = Vars::Visuals::Beams::Width.Value;
		beamInfo.m_flEndWidth = Vars::Visuals::Beams::EndWidth.Value;
		beamInfo.m_flFadeLength = Vars::Visuals::Beams::FadeLength.Value;
		beamInfo.m_flAmplitude = Vars::Visuals::Beams::Amplitude.Value;
		beamInfo.m_flBrightness = Vars::Visuals::Beams::Brightness.Value;
		beamInfo.m_flSpeed = Vars::Visuals::Beams::Speed.Value;
		beamInfo.m_nStartFrame = 0;
		beamInfo.m_flFrameRate = 0;
		beamInfo.m_flRed = Vars::Visuals::Beams::Color.Value.r;
		beamInfo.m_flGreen = Vars::Visuals::Beams::Color.Value.g;
		beamInfo.m_flBlue = Vars::Visuals::Beams::Color.Value.b;
		beamInfo.m_nSegments = Vars::Visuals::Beams::Segments.Value;
		beamInfo.m_bRenderable = true;
		beamInfo.m_nFlags = Vars::Visuals::Beams::Flags.Value;
		beamInfo.m_vecStart = trace.startpos;
		beamInfo.m_vecEnd = trace.endpos;

		if (auto pBeam = I::ViewRenderBeams->CreateBeamPoints(beamInfo))
			I::ViewRenderBeams->DrawBeam(pBeam);
			
		break;
	}
	default:
		H::Particles.ParticleTracer(sString.c_str(), trace.startpos, trace.endpos, iIndex, iAttachment, true);
	}
}


// Client-side bullet effect call. Feeds the NoSpread seed into it and reports other players' shots to
// Backtrack.
MAKE_HOOK(FX_FireBullets, S::FX_FireBullets(), void,
	CTFWeaponBase* pWpn, int iPlayer, const Vec3& vecOrigin, const Vec3& vecAngles, int iWeapon, int iMode, int iSeed, float flSpread, float flDamage, bool bCritical)
{
	DEBUG_RETURN(FX_FireBullets, pWpn, iPlayer, vecOrigin, vecAngles, iWeapon, iMode, iSeed, flSpread, flDamage, bCritical);

	const auto dwRetAddr = uintptr_t(_ReturnAddress());
	const auto dwDesired = S::CTFWeaponBaseGun_FireBullet_FireBullets_Call();

	if (iPlayer != I::EngineClient->GetLocalPlayer())
		F::Backtrack.ReportShot(iPlayer);
	else if (Vars::Aimbot::General::NoSpread.Value && dwRetAddr == dwDesired)
		iSeed = F::NoSpreadHitscan.m_iSeed;

	return CALL_ORIGINAL(pWpn, iPlayer, vecOrigin, vecAngles, iWeapon, iMode, iSeed, flSpread, flDamage, bCritical);
}

#ifdef SEEDPRED_DEBUG
// (Debug) Server-side FX_FireBullets: prints the seed the server really used so seed prediction can be
// verified.
MAKE_HOOK(FX_FireBullets_Server, S::FX_FireBullets_Server(), void,
	CTFWeaponBase* pWpn, int iPlayer, const Vec3& vecOrigin, const Vec3& vecAngles, int iWeapon, int iMode, int iSeed, float flSpread, float flDamage, bool bCritical)
{
	DEBUG_RETURN(FX_FireBullets_Server, pWpn, iPlayer, vecOrigin, vecAngles, iWeapon, iMode, iSeed, flSpread, flDamage, bCritical);

	if (Vars::Aimbot::General::NoSpread.Value)
		SDK::Output("FX_FireBullets", std::format("{}", iSeed).c_str(), { 0, 255, 0 });
	return CALL_ORIGINAL(pWpn, iPlayer, vecOrigin, vecAngles, iWeapon, iMode, iSeed, flSpread, flDamage, bCritical);
}

// (Debug) Server processes incoming usercmds: used to compare client vs server seed/attack state.
MAKE_HOOK(CBasePlayer_ProcessUsercmds, S::CBasePlayer_ProcessUsercmds(), void,
	void* rcx, CUserCmd* cmds, int numcmds, int totalcmds, int dropped_packets, bool paused)
{
	DEBUG_RETURN(CBasePlayer_ProcessUsercmds, rcx, cmds, numcmds, totalcmds, dropped_packets, paused);

	bool bInAttack = false;
	for (int i = totalcmds - 1; i >= 0; i--)
	{
		CUserCmd* pCmd = &cmds[totalcmds - 1 - i];
		if (pCmd && pCmd->buttons & IN_ATTACK)
			bInAttack = true;
	}
	if (bInAttack)
	{
		double dFloatTime = SDK::PlatFloatTime();
		float flTime = float(SDK::PlatFloatTime() * 1000.0);
		int iSeed = *reinterpret_cast<int*>((char*)&flTime) & 255;
		SDK::Output("ProcessUsercmds", std::format("{}: {}", dFloatTime, iSeed).c_str(), { 0, 255, 0, 100 });
	}

	return CALL_ORIGINAL(rcx, cmds, numcmds, totalcmds, dropped_packets, paused);
}
#endif


static inline int ColorToInt(Color_t col)
{
    return col.r << 16 | col.g << 8 | col.b;
}

// Reads integer item attributes. Overrides the 'halloween_footstep_type' attribute for the SpellFootsteps
// visual.
MAKE_HOOK(CAttributeManager_AttribHookInt, S::CAttributeManager_AttribHookInt(), int,
	int value, const char* name, void* econent, void* buffer, bool isGlobalConstString)
{
	DEBUG_RETURN(CAttributeManager_AttribHookInt, value, name, econent, buffer, isGlobalConstString);

	const auto dwRetAddr = uintptr_t(_ReturnAddress());
	const auto dwDesired = S::CTFPlayer_FireEvent_AttribHookValue_Call();

	if (dwRetAddr == dwDesired && Vars::Visuals::Effects::SpellFootsteps.Value
		&& econent == H::Entities.GetLocal() && FNV1A::Hash32(name) == FNV1A::Hash32Const("halloween_footstep_type"))
	{
		switch (Vars::Visuals::Effects::SpellFootsteps.Value)
		{
		case Vars::Visuals::Effects::SpellFootstepsEnum::Color: return ColorToInt(Vars::Colors::SpellFootstep.Value);
		case Vars::Visuals::Effects::SpellFootstepsEnum::Team: return 1;
		case Vars::Visuals::Effects::SpellFootstepsEnum::Halloween: return 2;
		}
	}

	return CALL_ORIGINAL(value, name, econent, buffer, isGlobalConstString);
}


// Asks 'is player in condition X?'. We lie only for specific call sites (found by return address): hide
// scope/disguise visuals, allow taunt movement, kart control.
MAKE_HOOK(CTFPlayerShared_InCond, S::CTFPlayerShared_InCond(), bool,
	void* rcx, ETFCond nCond)
{
	DEBUG_RETURN(CTFPlayerShared_InCond, rcx, nCond);

	const auto dwRetAddr = uintptr_t(_ReturnAddress());
	const auto dwZoomPlayer = S::CTFPlayer_ShouldDraw_InCond_Call();
	const auto dwZoomWearable = S::CTFWearable_ShouldDraw_InCond_Call();
	const auto dwZoomHudScope = S::CHudScope_ShouldDraw_InCond_Call();
	const auto dwTaunt = S::CTFPlayer_CreateMove_InCondTaunt_Call();
	const auto dwKart1 = S::CTFPlayer_CreateMove_InCondKart_Call();
	const auto dwKart2 = S::CTFInput_ApplyMouse_InCond_Call();

	auto pLocal = H::Entities.GetLocal();
	auto pShared = pLocal ? pLocal->m_Shared() : nullptr;

	switch (nCond)
	{
	case TF_COND_ZOOMED:
		if (dwRetAddr == dwZoomPlayer || dwRetAddr == dwZoomWearable || dwRetAddr == dwZoomHudScope && Vars::Visuals::Removals::Scope.Value)
			return false;
		break;
	case TF_COND_DISGUISED:
		if (Vars::Visuals::Removals::Disguises.Value && pShared != rcx)
			return false;
		break;
	case TF_COND_TAUNTING:
		if (dwRetAddr == dwTaunt && Vars::Misc::Automation::TauntControl.Value)
			return false;
		if (Vars::Visuals::Removals::Taunts.Value && pShared != rcx)
			return false;
		break;
	case TF_COND_HALLOWEEN_KART:
		if ((dwRetAddr == dwKart1 || dwRetAddr == dwKart2) && Vars::Misc::Automation::KartControl.Value)
			return false;
		break;
	case TF_COND_FREEZE_INPUT:
		if (!CALL_ORIGINAL(rcx, TF_COND_HALLOWEEN_KART) || Vars::Misc::Automation::KartControl.Value)
			return false;
	}

	return CALL_ORIGINAL(rcx, nCond);
}


// Class check. At the damage-number panel it returns false so hitsounds play regardless of class
// (HitsoundAlways).
MAKE_HOOK(CTFPlayer_IsPlayerClass, S::CTFPlayer_IsPlayerClass(), bool,
	void* rcx, int iClass)
{
	DEBUG_RETURN(CTFPlayer_IsPlayerClass, rcx, iClass);

	const auto dwRetAddr = uintptr_t(_ReturnAddress());
	static const auto dwDesired = S::CDamageAccountPanel_DisplayDamageFeedback_IsPlayerClass_Call();

	if (dwRetAddr == dwDesired && Vars::Misc::Sound::HitsoundAlways.Value)
		return false;

	return CALL_ORIGINAL(rcx, iClass);
}


enum EHoliday
{
	kHoliday_None = 0,
	kHoliday_TFBirthday,
	kHoliday_Halloween,
	kHoliday_Christmas,
	kHoliday_CommunityUpdate,
	kHoliday_EOTL,
	kHoliday_Valentines,
	kHoliday_MeetThePyro,
	kHoliday_FullMoon,
	kHoliday_HalloweenOrFullMoon,
	kHoliday_HalloweenOrFullMoonOrValentines,
	kHoliday_AprilFools,
	kHolidayCount,
};

// Holiday check. Forced true at the footstep-effect call so spell footsteps work outside Halloween.
MAKE_HOOK(TF_IsHolidayActive, S::TF_IsHolidayActive(), bool,
	int eHoliday)
{
	DEBUG_RETURN(TF_IsHolidayActive, eHoliday);

	const auto dwRetAddr = uintptr_t(_ReturnAddress());
	const auto dwDesired = S::CTFPlayer_FireEvent_IsHolidayActive_Call();

	if (dwRetAddr == dwDesired)
		return true;
	
	return CALL_ORIGINAL(eHoliday);
}


// Minimum FOV the game allows. Returning 0 removes the limit so custom FOV isn't clamped.
MAKE_HOOK(CTFPlayer_GetMinFOV, S::CTFPlayer_GetMinFOV(), float,
	/*void* rcx*/)
{
	DEBUG_RETURN(CTFPlayer_GetMinFOV, /*rcx*/);

	return 0.f;
}


// ====================================================================================================
// 3. NETWORKING & LAG COMPENSATION
// Packet send/receive, interpolation, entity velocity/simtime fixes used by Backtrack and prediction.
// ====================================================================================================

// Sends the outgoing packet. For normal sends we add Backtrack's fake ping first and restore the real
// values right after.
MAKE_HOOK(CNetChannel_SendDatagram, S::CNetChannel_SendDatagram(), int,
	CNetChannel* pNetChan, bf_write* datagram)
{
	DEBUG_RETURN(CNetChannel_SendDatagram, pNetChan, datagram);

	if (datagram)
		return CALL_ORIGINAL(pNetChan, datagram);

	F::Backtrack.AdjustPing(pNetChan);
	const int iReturn = CALL_ORIGINAL(pNetChan, datagram);
	F::Backtrack.RestorePing(pNetChan);
	return iReturn;
}


// Every net message passes through here. We edit outgoing cvars (cl_interp, cl_cmdrate, ...) so the server
// sees the values we want.
MAKE_HOOK(CNetChannel_SendNetMsg, S::CNetChannel_SendNetMsg(), bool,
	CNetChannel* pNetChan, INetMessage& msg, bool bForceReliable, bool bVoice)
{
	DEBUG_RETURN(CNetChannel_SendNetMsg, pNetChan, msg, bForceReliable, bVoice);

	switch (msg.GetType())
	{
	case net_SetConVar:
	{
		auto pMsg = reinterpret_cast<NET_SetConVar*>(&msg);
		for (int i = 0; i < pMsg->m_ConVars.Count(); i++)
		{
			NET_SetConVar::CVar_t* localCvar = &pMsg->m_ConVars[i];

			// intercept and change any vars we want to control
			switch (FNV1A::Hash32(localCvar->Name))
			{
			case FNV1A::Hash32Const("cl_interp"):
				if (F::Backtrack.m_flSentInterp != -1.f)
					strncpy_s(localCvar->Value, std::to_string(F::Backtrack.m_flSentInterp).c_str(), MAX_OSPATH);
				if (F::AntiCheatCompatibility.Active())
				{ try {
					float flValue = std::stof(localCvar->Value);
					strncpy_s(localCvar->Value, std::to_string(std::min(flValue, 0.1f)).c_str(), MAX_OSPATH);
				} catch (...) {}; }
				break;
			case FNV1A::Hash32Const("cl_cmdrate"):
				if (F::Misc.m_iWishCmdrate != -1)
					strncpy_s(localCvar->Value, std::to_string(F::Misc.m_iWishCmdrate).c_str(), MAX_OSPATH);
				if (F::AntiCheatCompatibility.Active())
				{ try {
					int iValue = std::stof(localCvar->Value);
					strncpy_s(localCvar->Value, std::to_string(std::max(iValue, 10)).c_str(), MAX_OSPATH);
				} catch (...) {}; }
				break;
			case FNV1A::Hash32Const("cl_updaterate"):
				if (F::Misc.m_iWishUpdaterate != -1)
					strncpy_s(localCvar->Value, std::to_string(F::Misc.m_iWishUpdaterate).c_str(), MAX_OSPATH);
				break;
			case FNV1A::Hash32Const("cl_interp_ratio"):
			case FNV1A::Hash32Const("cl_interpolate"):
				strncpy_s(localCvar->Value, "1", MAX_OSPATH);
			}

			if (Vars::Debug::Logging.Value)
			{
				switch (FNV1A::Hash32(localCvar->Name))
				{
				case FNV1A::Hash32Const("cl_interp"):
				case FNV1A::Hash32Const("cl_interp_ratio"):
				case FNV1A::Hash32Const("cl_interpolate"):
				case FNV1A::Hash32Const("cl_cmdrate"):
				case FNV1A::Hash32Const("cl_updaterate"):
					SDK::Output("SendNetMsg", std::format("{}: {}", localCvar->Name, localCvar->Value).c_str(), { 100, 0, 255 });
				}
			}
		}
		break;
	}
	case clc_RespondCvarValue:
	{
		F::AntiCheatCompatibility.RespondCvarValue(msg);
		break;
	}
	case clc_Move:
	{
		const auto pMsg = reinterpret_cast<CLC_Move*>(&msg);

		{
			int nLastOutGoingCommand = I::ClientState->lastoutgoingcommand;
			int nChokedCommands = I::ClientState->chokedcommands;
			int nNextCommandNr = nLastOutGoingCommand + nChokedCommands + 1;

			byte data[4000];
			pMsg->m_DataOut.StartWriting(data, sizeof(data));
			int nCommands = 1 + nChokedCommands;
			pMsg->m_nNewCommands = std::clamp(nCommands, 0, MAX_NEW_COMMANDS);
			int nExtraCommands = nCommands - pMsg->m_nNewCommands;
			pMsg->m_nBackupCommands = std::clamp(nExtraCommands, 2, MAX_BACKUP_COMMANDS);

			bool bOk = true;
			int nNumCmds = pMsg->m_nNewCommands + pMsg->m_nBackupCommands;
			for (int nFrom = -1, nTo = nNextCommandNr - nNumCmds + 1; nTo <= nNextCommandNr; nTo++)
			{
				const bool bIsNewCmd = nTo >= nNextCommandNr - pMsg->m_nNewCommands + 1;
				bOk = bOk && I::Client->WriteUsercmdDeltaToBuffer(&pMsg->m_DataOut, nFrom, nTo, bIsNewCmd);
				nFrom = nTo;
			}

			if (bOk)
			{
				if (nExtraCommands > 0)
					pNetChan->m_nChokedPackets -= nExtraCommands;

				CALL_ORIGINAL(pNetChan, reinterpret_cast<INetMessage&>(*pMsg), bForceReliable, bVoice);
			}
		}

		if (!F::Ticks.m_bSpeedhack)
		{
			const int iAllowedNewCommands = std::max(F::Ticks.m_iMaxUsrCmdProcessTicks - F::Ticks.m_iShiftedTicks, 0);
			const int iCmdCount = pMsg->m_nNewCommands + pMsg->m_nBackupCommands - 3;
			if (iCmdCount > iAllowedNewCommands)
			{
				SDK::Output("CLC_Move", std::format("{} sent ({} | {}), max was {}.", iCmdCount + 3, pMsg->m_nNewCommands, pMsg->m_nBackupCommands, iAllowedNewCommands).c_str(), { 255, 0, 0, 255 });
				F::Ticks.m_iDeficit = iCmdCount - iAllowedNewCommands;
			}
		}

		return true;
	}
	case clc_VoiceData:
		// stop lag with voice chat
		bVoice = true;
		break;
	}

	return CALL_ORIGINAL(pNetChan, msg, bForceReliable, bVoice);
}


// Reads incoming packets each frame. NetworkFix decides when it's safe to read them.
MAKE_HOOK(CL_ReadPackets, S::CL_ReadPackets(), void,
	bool bFinalTick)
{
	DEBUG_RETURN(CL_ReadPackets, bFinalTick);

	if (F::NetworkFix.ShouldReadPackets())
		CALL_ORIGINAL(bFinalTick);
}


// Snapshot of one weapon's crit counters, restored after a full entity update.
struct CriticalStorage_t
{
	float m_flCritTokenBucket;
	int m_nCritChecks;
	int m_nCritSeedRequests;
};

// Applies a full entity update from the server. Full updates wipe the weapons' crit bookkeeping, so we save
// it before and restore it after.
MAKE_HOOK(CL_ProcessPacketEntities, S::CL_ProcessPacketEntities(), bool,
	SVC_PacketEntities* entmsg)
{
	DEBUG_RETURN(CL_ProcessPacketEntities, entmsg);

	if (entmsg->m_bIsDelta || I::EngineClient->IsPlayingDemo()) // we won't need to restore
		return CALL_ORIGINAL(entmsg);

	auto pLocal = H::Entities.GetLocal();
	if (!pLocal || !pLocal->m_hMyWeapons())
	{
		SDK::Output("ProcessPacketEntities", "Failed to restore weapon crit data! (1)", { 255, 100, 100 });
		return CALL_ORIGINAL(entmsg);
	}

	std::unordered_map<int, CriticalStorage_t> mCriticalStorage = {};

	for (int i = 0; i < MAX_WEAPONS; i++)
	{
		auto pWeapon = pLocal->GetWeaponFromSlot(i);
		if (!pWeapon)
			continue;

		mCriticalStorage[i].m_flCritTokenBucket = pWeapon->m_flCritTokenBucket();
		mCriticalStorage[i].m_nCritChecks = pWeapon->m_nCritChecks();
		mCriticalStorage[i].m_nCritSeedRequests = pWeapon->m_nCritSeedRequests();

		if (Vars::Debug::Logging.Value) I::CVar->ConsolePrintf("\n");
		SDK::Output("ProcessPacketEntities", std::format("{} ({:#x}): mCriticalStorage[i].m_flCritTokenBucket = {}", i, uintptr_t(pWeapon), pWeapon->m_flCritTokenBucket()).c_str(), { 100, 150, 255 }, Vars::Debug::Logging.Value);
		SDK::Output("ProcessPacketEntities", std::format("{} ({:#x}): mCriticalStorage[i].m_nCritChecks = {}", i, uintptr_t(pWeapon), pWeapon->m_nCritChecks()).c_str(), { 100, 150, 255 }, Vars::Debug::Logging.Value);
		SDK::Output("ProcessPacketEntities", std::format("{} ({:#x}): mCriticalStorage[i].m_nCritSeedRequests = {}", i, uintptr_t(pWeapon), pWeapon->m_nCritSeedRequests()).c_str(), { 100, 150, 255 }, Vars::Debug::Logging.Value);
	}

	bool bReturn = CALL_ORIGINAL(entmsg);

	pLocal = H::Entities.GetLocal();
	if (!pLocal || !pLocal->m_hMyWeapons())
	{
		SDK::Output("ProcessPacketEntities", "Failed to restore weapon crit data! (2)", { 255, 100, 100 });
		return bReturn;
	}

	for (auto& [iSlot, tStorage] : mCriticalStorage)
	{
		auto pWeapon = pLocal->GetWeaponFromSlot(iSlot);
		if (!pWeapon)
			break;

		pWeapon->m_flCritTokenBucket() = tStorage.m_flCritTokenBucket;
		pWeapon->m_nCritChecks() = tStorage.m_nCritChecks;
		pWeapon->m_nCritSeedRequests() = tStorage.m_nCritSeedRequests;

		if (Vars::Debug::Logging.Value) I::CVar->ConsolePrintf("\n");
		SDK::Output("ProcessPacketEntities", std::format("{} ({:#x}): pWeapon->m_flCritTokenBucket() = {}", iSlot, uintptr_t(pWeapon), pWeapon->m_flCritTokenBucket()).c_str(), { 100, 255, 150 }, Vars::Debug::Logging.Value);
		SDK::Output("ProcessPacketEntities", std::format("{} ({:#x}): pWeapon->m_nCritChecks() = {}", iSlot, uintptr_t(pWeapon), pWeapon->m_nCritChecks()).c_str(), { 100, 255, 150 }, Vars::Debug::Logging.Value);
		SDK::Output("ProcessPacketEntities", std::format("{} ({:#x}): pWeapon->m_nCritSeedRequests() = {}", iSlot, uintptr_t(pWeapon), pWeapon->m_nCritSeedRequests()).c_str(), { 100, 255, 150 }, Vars::Debug::Logging.Value);
	}

	return bReturn;
}


// Interp amount the client uses. Stores the real value in G::Lerp, returns 0 so the engine doesn't apply it
// itself.
MAKE_HOOK(CClientState_GetClientInterpAmount, S::CClientState_GetClientInterpAmount(), float,
	CClientState* rcx)
{
	DEBUG_RETURN(CClientState_GetClientInterpAmount, rcx);

	G::Lerp = CALL_ORIGINAL(rcx);
	return 0.f;
}


// Global interp getter. Returns 0 (when lerp/interp removal is on) except for UI calls (net graph) that
// should show the real value.
MAKE_HOOK(GetClientInterpAmount, S::GetClientInterpAmount(), float,
	)
{
	DEBUG_RETURN(GetClientInterpAmount);

	if (!Vars::Visuals::Removals::Lerp.Value && !Vars::Visuals::Removals::Interpolation.Value)
		return CALL_ORIGINAL();

	const auto dwRetAddr = uintptr_t(_ReturnAddress());
	const auto dwUndesired1 = S::CNetGraphPanel_DrawTextFields_GetClientInterpAmount_Call1();
	const auto dwUndesired2 = S::CNetGraphPanel_DrawTextFields_GetClientInterpAmount_Call2();

	if (dwRetAddr != dwUndesired1 && dwRetAddr != dwUndesired2)
		return 0.f;

	return CALL_ORIGINAL();
}


// Server forces our view angles (teleports, spawn). Ignored when AngleForcing removal is on.
MAKE_HOOK(CClientState_ProcessFixAngle, S::CClientState_ProcessFixAngle(), bool,
	CClientState* rcx, SVC_FixAngle* msg)
{
	DEBUG_RETURN(CClientState_ProcessFixAngle, rcx, msg);

	if (Vars::Visuals::Removals::AngleForcing.Value)
		return false;

	if (F::Spectate.HasTarget())
		F::Spectate.m_vOldView = msg->m_Angle;

	return CALL_ORIGINAL(rcx, msg);
}


static inline int GetNetworkBase(int nTick, int nEntity)
{
	int nEntityMod = nEntity % I::GlobalVars->nTimestampRandomizeWindow;
	int nBaseTick = I::GlobalVars->nTimestampNetworkingBase * int((nTick - nEntityMod) / I::GlobalVars->nTimestampNetworkingBase);
	return nBaseTick;
}

// Receives an entity's simulation time. Fixes the invalid value sent every ~100 ticks while a player chokes
// packets.
MAKE_HOOK(RecvProxy_SimulationTime, S::RecvProxy_SimulationTime(), void,
	const CRecvProxyData* pData, void* pStruct, void* pOut)
{
	DEBUG_RETURN(RecvProxy_SimulationTime, pData, pStruct, pOut);

	auto pEntity = reinterpret_cast<CBaseEntity*>(pStruct);
	if (!pEntity || !pEntity->IsPlayer() || pEntity->entindex() == I::EngineClient->GetLocalPlayer())
		return CALL_ORIGINAL(pData, pStruct, pOut);

	if (!pData->m_Value.m_Int) // fix setting invalid simtime every 100 ticks if choking
		return;

	int addt = pData->m_Value.m_Int;
	int t = GetNetworkBase(I::GlobalVars->tickcount, pEntity->entindex());
	t += addt;

	while (t < I::GlobalVars->tickcount - 127)
		t += 256;
	while (t > I::GlobalVars->tickcount + 127)
		t -= 256;

	pEntity->m_flSimulationTime() = TICKS_TO_TIME(t);
}


// Derives velocity on ONE axis from how far the origin moved between two server updates (with gravity
// correction on Z).
class AxisSet
{
public:
	float m_flOldAxisValue = 0.f;
	float m_flOldSimulationTime = 0.f;
	float m_flNewAxisValue = 0.f;
	float m_flNewSimulationTime = 0.f;

public:
	float Get(bool bZ = false) const
	{
		int iDeltaTicks = TIME_TO_TICKS(m_flNewSimulationTime - m_flOldSimulationTime);
		float flGravityCorrection = 0.f;
		if (bZ)
		{
			float flDeltaTicks = float(iDeltaTicks) + 0.5f; // ?
			flGravityCorrection = (powf(flDeltaTicks, 2.f) - flDeltaTicks) / 2.f * SDK::GetGravity() * powf(TICK_INTERVAL, 2);
		}
		float flDeltaValue = m_flNewAxisValue - m_flOldAxisValue;
		float flTickVelocity = flDeltaValue + (flDeltaValue ? PLAYER_ORIGIN_COMPRESSION / 2 * sign(m_flNewAxisValue) : 0.f) - flGravityCorrection;
		return flTickVelocity / TICKS_TO_TIME(iDeltaTicks);
	}
};

// Bundles the three AxisSets (X/Y/Z) of one player.
class AxisInfo
{
public:
	AxisSet x = {}, y = {}, z = {};

public:
	AxisSet& operator[](int i)
	{
		return ((AxisSet*)this)[i];
	}

	AxisSet operator[](int i) const
	{
		return ((AxisSet*)this)[i];
	}

	Vec3 Get(bool bGrounded = false) const
	{
		return { x.Get(), y.Get(), z.Get(!bGrounded) };
	}

	float Get(int i) const
	{
		return ((AxisSet*)this)[i].Get(i == 2);
	}
};

// Sets an entity's velocity during PostDataUpdate. For other players, velocity is recomputed from origin
// changes (AxisInfo below) because the networked value is unreliable.
MAKE_HOOK(CBaseEntity_SetAbsVelocity, S::CBaseEntity_SetAbsVelocity(), void,
	void* rcx, const Vec3& vecAbsVelocity)
{
	DEBUG_RETURN(CBaseEntity_SetAbsVelocity, rcx, vecAbsVelocity);

	const auto dwRetAddr = uintptr_t(_ReturnAddress());
	const auto dwDesired = S::CBasePlayer_PostDataUpdate_SetAbsVelocity_Call();

	if (dwRetAddr != dwDesired)
		return CALL_ORIGINAL(rcx, vecAbsVelocity);
	
	const auto pPlayer = reinterpret_cast<CTFPlayer*>(rcx);
	if (pPlayer->IsDormant())
		return CALL_ORIGINAL(rcx, vecAbsVelocity);

	auto pRecords = H::Entities.GetOrigins(pPlayer->entindex());
	if (!pRecords || pRecords->empty())
		return CALL_ORIGINAL(rcx, vecAbsVelocity);

	auto& tOldRecord = pRecords->front();
	auto tNewRecord = VelFixRecord(pPlayer->m_vecOrigin() + Vec3(0, 0, pPlayer->GetSize().z), pPlayer->m_flSimulationTime());

	int iDeltaTicks = TIME_TO_TICKS(tNewRecord.m_flSimulationTime - tOldRecord.m_flSimulationTime);
	float flDeltaTime = TICKS_TO_TIME(iDeltaTicks);
	if (iDeltaTicks <= 0)
		return;

	static auto sv_lagcompensation_teleport_dist = H::ConVars.FindVar("sv_lagcompensation_teleport_dist");
	float flDist = powf(sv_lagcompensation_teleport_dist->GetFloat(), 2.f) * iDeltaTicks;
	if ((tNewRecord.m_vecOrigin - tOldRecord.m_vecOrigin).Length2DSqr() >= flDist)
		return pRecords->clear();

	bool bGrounded = pPlayer->IsOnGround();

	AxisInfo tAxisInfo = {};
	for (int i = 0; i < 3; i++)
	{
		tAxisInfo[i].m_flOldAxisValue = tOldRecord.m_vecOrigin[i];
		tAxisInfo[i].m_flNewAxisValue = tNewRecord.m_vecOrigin[i];
		tAxisInfo[i].m_flOldSimulationTime = tOldRecord.m_flSimulationTime;
		tAxisInfo[i].m_flNewSimulationTime = tNewRecord.m_flSimulationTime;

		if (i == 2 && bGrounded)
			break;

		float flOldPos1 = tOldRecord.m_vecOrigin[i], flOldPos2 = flOldPos1 + PLAYER_ORIGIN_COMPRESSION * sign(flOldPos1);
		float flNewPos1 = tNewRecord.m_vecOrigin[i], flNewPos2 = flNewPos1 + PLAYER_ORIGIN_COMPRESSION * sign(flNewPos1);
		if (!flOldPos1) flOldPos1 = -PLAYER_ORIGIN_COMPRESSION, flOldPos2 = PLAYER_ORIGIN_COMPRESSION;
		if (!flNewPos1) flNewPos1 = -PLAYER_ORIGIN_COMPRESSION, flNewPos2 = PLAYER_ORIGIN_COMPRESSION;

		FloatRange_t flVelocityRange;
		{
			std::deque<float> vDeltas = { flNewPos1 - flOldPos1, flNewPos2 - flOldPos1, flNewPos1 - flOldPos2, flNewPos2 - flOldPos2 };
			std::sort(vDeltas.begin(), vDeltas.end(), std::less<float>());
			flVelocityRange = { vDeltas.front() / flDeltaTime, vDeltas.back() / flDeltaTime };
		}

		for (auto& tRecord : *pRecords)
		{
			if (tAxisInfo[i].m_flOldSimulationTime <= tRecord.m_flSimulationTime)
				continue;

			float flRewind = -ROUND_TO_TICKS(tNewRecord.m_flSimulationTime - tRecord.m_flSimulationTime);
			FloatRange_t flPositionRange = { tAxisInfo[i].m_flNewAxisValue + flVelocityRange.Max * flRewind, tAxisInfo[i].m_flNewAxisValue + flVelocityRange.Min * flRewind };
			if (i == 2)
			{
				float flGravityCorrection = SDK::GetGravity() * powf(flRewind + TICK_INTERVAL / 2, 2.f) / 2;
				flPositionRange.Min -= flGravityCorrection, flPositionRange.Max -= flGravityCorrection;
			}
			if (flPositionRange.Min > tRecord.m_vecOrigin[i] || tRecord.m_vecOrigin[i] > flPositionRange.Max)
				break;

			tAxisInfo[i].m_flOldAxisValue = tRecord.m_vecOrigin[i];
			tAxisInfo[i].m_flOldSimulationTime = tRecord.m_flSimulationTime;
		}
	}

	H::Entities.SetAvgVelocity(pPlayer->entindex(), tAxisInfo.Get(bGrounded));
	CALL_ORIGINAL(rcx, (tNewRecord.m_vecOrigin - tOldRecord.m_vecOrigin) / flDeltaTime);
}


// Estimates an entity's velocity from its movement history. Local player uses its real velocity instead.
MAKE_HOOK(CBaseEntity_EstimateAbsVelocity, S::CBaseEntity_EstimateAbsVelocity(), void,
	void* rcx, Vector& vel)
{
	DEBUG_RETURN(CBaseEntity_EstimateAbsVelocity, rcx, vel);

	auto pPlayer = reinterpret_cast<CTFPlayer*>(rcx);
	if (!pPlayer->IsPlayer())
		return CALL_ORIGINAL(rcx, vel);

	if (pPlayer->entindex() == I::EngineClient->GetLocalPlayer())
	{
		vel = pPlayer->m_vecVelocity();
		return;
	}

	if (!Vars::Visuals::Removals::Interpolation.Value)
	{
		CALL_ORIGINAL(rcx, vel);
		vel.z = pPlayer->m_vecVelocity().z;
	}
	else
		vel = pPlayer->m_vecVelocity();

	if (pPlayer->IsOnGround() && vel.Length2DSqr() < 2.f)
	{
		bool bMinwalk;
		if (F::Resolver.GetAngles(pPlayer, nullptr, nullptr, &bMinwalk) && bMinwalk)
			vel = { 1, 1 };
	}
}


// Resets interpolation history. Skipped for the local player so our own interpolation state isn't wiped.
MAKE_HOOK(CBaseEntity_ResetLatched, S::CBaseEntity_ResetLatched(), void,
	void* rcx)
{
	DEBUG_RETURN(CBaseEntity_ResetLatched, rcx);

	if (rcx == H::Entities.GetLocal())
		return;

	CALL_ORIGINAL(rcx);
}


// Interpolates animation between server updates. Skipped while recharging or when Interpolation removal is
// on.
MAKE_HOOK(CBaseAnimating_Interpolate, S::CBaseAnimating_Interpolate(), bool,
	void* rcx, float currentTime)
{
	DEBUG_RETURN(CBaseAnimating_Interpolate, rcx, currentTime);

	if (rcx == H::Entities.GetLocal() ? F::Ticks.m_bRecharge : Vars::Visuals::Removals::Interpolation.Value)
		return true;

	// fixes weird stupid flickering with the resolver, but completely disables interpolation
	// if anyone knows of a better solution let me know. doesn't seem to cause nonvisual issues so i'm leaving this commented out for now
	//if (F::Resolver.GetAngles(reinterpret_cast<CTFPlayer*>(rcx)))
	//	return true;

	return CALL_ORIGINAL(rcx, currentTime);
}


// The viewmodel-specific interpolation hook is disabled: no verified current client.dll signature.

// sv_pure file check. Skipped when PureBypass is on so custom files stay loaded.
MAKE_HOOK(CL_CheckForPureServerWhitelist, S::CL_CheckForPureServerWhitelist(), void,
	void **pFilesToReload)
{
	DEBUG_RETURN(CL_CheckForPureServerWhitelist, pFilesToReload);

	if (Vars::Misc::Exploits::PureBypass.Value)
		return;

	CALL_ORIGINAL(pFilesToReload);
}


// Engine prints datatable warnings to the console. Swallowed (empty) to avoid console spam.
MAKE_HOOK(DataTable_Warning, S::DataTable_Warning(), void,
	const char* pInMessage, ...)
{
	// dont send datatable warnings
}


// Reads a string from a net message. At the vote-start handler we read the target and add player-tag info
// to the vote text.
MAKE_HOOK(bf_read_ReadString, S::bf_read_ReadString(), bool,
	void* rcx, char* pStr, int maxLen, bool bLine, int* pOutNumChars)
{
	DEBUG_RETURN(bf_read_ReadString, rcx, pStr, maxLen, bLine, pOutNumChars);

	const auto dwRetAddr = uintptr_t(_ReturnAddress());
	const auto dwDesired = S::CHudVote_MsgFunc_VoteStart_ReadString_Call();

	bool bReturn = CALL_ORIGINAL(rcx, pStr, maxLen, bLine, pOutNumChars);

	if (dwRetAddr == dwDesired)
	{
		auto pMsg = reinterpret_cast<bf_read*>(rcx);
		const int iOriginalBit = pMsg->m_iCurBit;
		const int iTarget = pMsg->ReadByte() >> 1;
		pMsg->Seek(iOriginalBit);

		if (!iTarget)
			return bReturn;

		int iType; const char* sName = F::PlayerUtils.GetPlayerName(iTarget, nullptr, &iType);
		if (iType == NameTypeEnum::None)
			return bReturn;

		int iChar = 0;
		while (1)
		{
			char val = sName[iChar];
			if (val == 0)
				break;
			else if (bLine && val == '\n')
				break;

			if (iChar < (maxLen - 1))
			{
				pStr[iChar] = val;
				++iChar;
			}
		}
		pStr[iChar] = 0;
		if (pOutNumChars)
			*pOutNumChars = iChar;
	}

	return bReturn;
}


// ====================================================================================================
// 4. ANIMATION & BONES
// Bone setup, animation updates and ragdolls (feeds hitboxes, backtrack and resolver).
// ====================================================================================================

// Builds an entity's bone matrices (expensive). Optimized: skips redundant rebuilds unless Backtrack needs
// exact bones.
MAKE_HOOK(CBaseAnimating_SetupBones, S::CBaseAnimating_SetupBones(), bool,
	void* rcx, matrix3x4* pBoneToWorldOut, int nMaxBones, int boneMask, float currentTime)
{
	DEBUG_RETURN(CBaseAnimating_SetupBones, rcx, pBoneToWorldOut, nMaxBones, boneMask, currentTime);

	if (!Vars::Misc::Game::SetupBonesOptimization.Value || F::Backtrack.IsSettingUpBones())
		return CALL_ORIGINAL(rcx, pBoneToWorldOut, nMaxBones, boneMask, currentTime);

	auto pAnimating = reinterpret_cast<CBaseEntity*>(uintptr_t(rcx) - 8);
	if (!pAnimating)
		return CALL_ORIGINAL(rcx, pBoneToWorldOut, nMaxBones, boneMask, currentTime);

	auto pOwner = pAnimating->GetRootMoveParent();
	auto pEntity = pOwner ? pOwner : pAnimating;
	if (!pEntity->IsPlayer() || pEntity->entindex() == I::EngineClient->GetLocalPlayer())
		return CALL_ORIGINAL(rcx, pBoneToWorldOut, nMaxBones, boneMask, currentTime);

	if (pBoneToWorldOut)
	{
		auto& aBones = pEntity->As<CBaseAnimating>()->m_CachedBoneData();
		if (nMaxBones >= aBones.Count())
			memcpy(pBoneToWorldOut, aBones.Base(), sizeof(matrix3x4) * aBones.Count());
		else
			return false;
	}

	return true;
}


// Changes the playing animation. Resets the cycle on non-looping changes (the server does this, the client
// doesn't).
MAKE_HOOK(CBaseAnimating_SetSequence, S::CBaseAnimating_SetSequence(), void,
	void* rcx, int nSequence)
{
	DEBUG_RETURN(CBaseAnimating_SetSequence, rcx, nSequence);

	auto pEntity = reinterpret_cast<CBaseAnimating*>(rcx);
	if (pEntity->m_nSequence() != nSequence && !pEntity->m_bSequenceLoops())
		pEntity->m_flCycle() = 0.f; // set on the server but not client

	CALL_ORIGINAL(rcx, nSequence);
}


// Blends between animation sequences. Emptied so animations snap instead of blending, keeping bones
// deterministic.
MAKE_HOOK(CBaseAnimating_MaintainSequenceTransitions, S::CBaseAnimating_MaintainSequenceTransitions(), void,
	void* rcx, void* boneSetup, float flCycle, Vec3 pos[], Vector4D q[])
{
	DEBUG_RETURN(CBaseAnimating_MaintainSequenceTransitions, rcx, boneSetup, flCycle, pos, q);
}


// Final bone transforms. Temporarily clears the ducking flag so crouched players use standing bones
// (consistent hitboxes).
MAKE_HOOK(CTFPlayer_BuildTransformations, S::CTFPlayer_BuildTransformations(), void,
	void* rcx, CStudioHdr* hdr, Vector* pos, Quaternion q[], const matrix3x4& cameraTransform, int boneMask, void* boneComputed)
{
	DEBUG_RETURN(CTFPlayer_BuildTransformations, rcx, hdr, pos, q, cameraTransform, boneMask, boneComputed);

	auto pPlayer = reinterpret_cast<CTFPlayer*>(rcx);
	auto iOriginal = pPlayer->m_fFlags();
	pPlayer->m_fFlags() &= ~FL_DUCKING;

	CALL_ORIGINAL(rcx, hdr, pos, q, cameraTransform, boneMask, boneComputed);

	pPlayer->m_fFlags() = iOriginal;
}


// Advances a player's animation each frame. Only allowed when we control it (resolver / manual update), so
// animations don't update twice.
MAKE_HOOK(CTFPlayer_UpdateClientSideAnimation, S::CTFPlayer_UpdateClientSideAnimation(), void,
	void* rcx)
{
	DEBUG_RETURN(CTFPlayer_UpdateClientSideAnimation, rcx);

	auto pPlayer = reinterpret_cast<CTFPlayer*>(rcx);
	if ((!Vars::Visuals::Removals::Interpolation.Value && !F::Resolver.GetAngles(pPlayer) || G::UpdatingAnims)
		&& (pPlayer->entindex() != I::EngineClient->GetLocalPlayer() || I::EngineClient->IsPlayingDemo()))
		CALL_ORIGINAL(rcx);
}


// Triggers animation events (jump, fire...). Only the local player's are processed.
MAKE_HOOK(CTFPlayer_DoAnimationEvent, S::CTFPlayer_DoAnimationEvent(), void,
	void* rcx, PlayerAnimEvent_t event, int nData)
{
	DEBUG_RETURN(CTFPlayer_DoAnimationEvent, rcx, event, nData);

	auto pPlayer = reinterpret_cast<CTFPlayer*>(rcx);
	if (pPlayer->entindex() != I::EngineClient->GetLocalPlayer())
		return;

	CALL_ORIGINAL(rcx, event, nData);
}


// Spawns a death ragdoll. Skipped when ragdolls are removed; otherwise customised by RagdollEffects.
MAKE_HOOK(CTFRagdoll_CreateTFRagdoll, S::CTFRagdoll_CreateTFRagdoll(), void,
	void* rcx)
{
	DEBUG_RETURN(CTFRagdoll_CreateTFRagdoll, rcx);

	if (Vars::Visuals::Removals::Ragdolls.Value)
		return;

	if (!Vars::Visuals::Effects::RagdollEffects.Value)
		return CALL_ORIGINAL(rcx);

	auto pRagdoll = reinterpret_cast<CTFRagdoll*>(rcx);
	pRagdoll->m_bGib() = false;
	pRagdoll->m_bBurning() = Vars::Visuals::Effects::RagdollEffects.Value & Vars::Visuals::Effects::RagdollEffectsEnum::Burning;
	pRagdoll->m_bElectrocuted() = Vars::Visuals::Effects::RagdollEffects.Value & Vars::Visuals::Effects::RagdollEffectsEnum::Electrocuted;
	pRagdoll->m_bBecomeAsh() = Vars::Visuals::Effects::RagdollEffects.Value & Vars::Visuals::Effects::RagdollEffectsEnum::Ash;
	pRagdoll->m_bDissolving() = Vars::Visuals::Effects::RagdollEffects.Value & Vars::Visuals::Effects::RagdollEffectsEnum::Dissolve;
	pRagdoll->m_bGoldRagdoll() = Vars::Visuals::Effects::RagdollEffects.Value & Vars::Visuals::Effects::RagdollEffectsEnum::Gold;
	pRagdoll->m_bIceRagdoll() = Vars::Visuals::Effects::RagdollEffects.Value & Vars::Visuals::Effects::RagdollEffectsEnum::Ice;

	/*
	pRagdoll->m_vecForce() *= Vars::Visuals::Ragdolls::Force.Value;
	pRagdoll->m_vecForce().x *= Vars::Visuals::Ragdolls::ForceHorizontal.Value;
	pRagdoll->m_vecForce().y *= Vars::Visuals::Ragdolls::ForceHorizontal.Value;
	pRagdoll->m_vecForce().z *= Vars::Visuals::Ragdolls::ForceVertical.Value;
	*/

	CALL_ORIGINAL(rcx);
}


// Asks whether to render a player as a zombie skeleton. Forced true at ragdoll creation when Gibs removal
// is on.
MAKE_HOOK(CTFPlayer_BRenderAsZombie, S::CTFPlayer_BRenderAsZombie(), bool,
	void* rcx, bool bWeaponsCheck)
{
	DEBUG_RETURN(CTFPlayer_BRenderAsZombie, rcx, bWeaponsCheck);

	const auto dwRetAddr = uintptr_t(_ReturnAddress());
	const auto dwDesired = S::CTFRagdoll_CreateTFRagdoll_BRenderAsZombie_Call();

	if (dwRetAddr == dwDesired && Vars::Visuals::Removals::Gibs.Value)
		return true;

	return CALL_ORIGINAL(rcx, bWeaponsCheck);
}


// ====================================================================================================
// 5. CAMERA, VIEW & SPECTATING
// View calculation, viewmodel, crosshair and spectator camera.
// ====================================================================================================

// Last chance to edit the camera. After the game sets it, we apply custom FOV and thirdperson.
MAKE_HOOK(CClientModeShared_OverrideView, U::Memory.GetVirtual(I::ClientModeShared, 16), void,
	void* rcx, CViewSetup* pView)
{
	DEBUG_RETURN(CClientModeShared_OverrideView, rcx, pView);

	CALL_ORIGINAL(rcx, pView);

	if (auto pLocal = H::Entities.GetLocal(); pLocal && pView)
	{
		F::Visuals.FOV(pLocal, pView);
		F::Visuals.ThirdPerson(pLocal, pView);
	}
}


// Calculates the player camera. Zeroes view punch while it runs when ViewPunch removal / spectating needs
// it.
MAKE_HOOK(CBasePlayer_CalcView, S::CBasePlayer_CalcView(), void,
	void* rcx, Vector& eyeOrigin, QAngle& eyeAngles, float& zNear, float& zFar, float& fov)
{
	DEBUG_RETURN(CBasePlayer_CalcView, rcx, eyeOrigin, eyeAngles, zNear, zFar, fov);

	if (!Vars::Visuals::Removals::ViewPunch.Value && !F::Spectate.HasTarget())
		return CALL_ORIGINAL(rcx, eyeOrigin, eyeAngles, zNear, zFar, fov);

	auto pPlayer = reinterpret_cast<CBasePlayer*>(rcx);

	Vec3 vOriginalPunch = pPlayer->m_vecPunchAngle();
	pPlayer->m_vecPunchAngle() = {};
	CALL_ORIGINAL(rcx, eyeOrigin, eyeAngles, zNear, zFar, fov);
	pPlayer->m_vecPunchAngle() = vOriginalPunch;
}

// Taunt camera handling. While spectating we stop it forcing thirdperson.
MAKE_HOOK(CTFPlayer_HandleTaunting, S::CTFPlayer_HandleTaunting(), void,
	void* rcx)
{
	DEBUG_RETURN(CTFPlayer_HandleTaunting, rcx);

	if (!F::Spectate.HasTarget())
		return CALL_ORIGINAL(rcx);

	I::ThirdPersonManager->m_bOverrideThirdPerson = false;
}

// Thirdperson camera offset. Spectating uses it without the up-offset.
MAKE_HOOK(CThirdPersonManager_GetFinalCameraOffset, S::CThirdPersonManager_GetFinalCameraOffset(), Vector,
	void* rcx)
{
	DEBUG_RETURN(CThirdPersonManager_GetFinalCameraOffset, rcx);

	if (!F::Spectate.HasTarget())
		return CALL_ORIGINAL(rcx);

	float flOriginalUpOffset = I::ThirdPersonManager->m_flUpOffset;
	I::ThirdPersonManager->m_flUpOffset = 0.f;
	Vec3 vReturn = CALL_ORIGINAL(rcx);
	I::ThirdPersonManager->m_flUpOffset = flOriginalUpOffset;
	return vReturn;
}


// Camera while observing someone. Adjusts the view offset for our spectate feature.
MAKE_HOOK(CBasePlayer_CalcObserverView, S::CBasePlayer_CalcObserverView(), void,
	void* rcx, Vector& eyeOrigin, QAngle& eyeAngles, float& fov)
{
	DEBUG_RETURN(CBasePlayer_CalcObserverView, rcx, eyeOrigin, eyeAngles, fov);

	if (!F::Spectate.HasTarget())
		return CALL_ORIGINAL(rcx, eyeOrigin, eyeAngles, fov);

	auto pPlayer = reinterpret_cast<CBasePlayer*>(rcx);
	auto pTarget = pPlayer->m_hObserverTarget()->As<CTFPlayer>();
	if (!pTarget || !pTarget->IsPlayer())
		return CALL_ORIGINAL(rcx, eyeOrigin, eyeAngles, fov);

	Vec3 vOldOffset = pPlayer->m_vecViewOffset();
	pPlayer->m_vecViewOffset() = pTarget->GetViewOffset();
	CALL_ORIGINAL(rcx, eyeOrigin, eyeAngles, fov);
	pPlayer->m_vecViewOffset() = vOldOffset;
}


// SourceTV/HLTV camera. Forces first/third person to match our thirdperson setting while following a
// target.
MAKE_HOOK(CHLTVCamera_CalcView, S::CHLTVCamera_CalcView(), void,
	void* rcx, Vector& origin, QAngle& angles, float& fov)
{
	DEBUG_RETURN(CHLTVCamera_CalcView, rcx, origin, angles, fov);

	auto pHLTVCamera = reinterpret_cast<CHLTVCamera*>(rcx);

	if (F::Spectate.HasTarget())
		pHLTVCamera->m_nCameraMode = Vars::Visuals::Thirdperson::Enabled.Value ? OBS_MODE_THIRDPERSON : OBS_MODE_FIRSTPERSON;

	auto pEntity = I::ClientEntityList->GetClientEntity(pHLTVCamera->m_iTraget1)->As<CTFPlayer>();
	if (!pEntity)
		return CALL_ORIGINAL(rcx, origin, angles, fov);

	auto pGameRules = I::TFGameRules();
	auto pViewVectors = pGameRules ? pGameRules->GetViewVectors() : nullptr;
	if (!pViewVectors)
		return CALL_ORIGINAL(rcx, origin, angles, fov);

	Vec3 vOriginalOffset = pViewVectors->m_vView;
	pViewVectors->m_vView = pEntity->GetViewOffset(pHLTVCamera->m_iCameraMan <= 0);
	CALL_ORIGINAL(rcx, origin, angles, fov);
	pViewVectors->m_vView = vOriginalOffset;
}

// Which player the HLTV camera follows. Redirected to our chosen spectate target.
MAKE_HOOK(CHLTVCamera_GetPrimaryTarget, S::CHLTVCamera_GetPrimaryTarget(), CBaseEntity*,
	void* rcx)
{
	DEBUG_RETURN(CHLTVCamera_GetPrimaryTarget, rcx);

	auto pHLTVCamera = reinterpret_cast<CHLTVCamera*>(rcx);

	if (F::Spectate.HasTarget())
		pHLTVCamera->m_iTraget1 = I::EngineClient->GetPlayerForUserID(F::Spectate.GetTarget()), F::Spectate.Reset();

	return CALL_ORIGINAL(rcx);
}

// HLTV camera mode. Returns first/third person to match our settings.
MAKE_HOOK(CHLTVCamera_GetMode, S::CHLTVCamera_GetMode(), int,
	void* rcx)
{
	DEBUG_RETURN(CHLTVCamera_GetMode, rcx);

	auto pHLTVCamera = reinterpret_cast<CHLTVCamera*>(rcx);

	if (F::Spectate.HasTarget())
		pHLTVCamera->m_nCameraMode = Vars::Visuals::Thirdperson::Enabled.Value ? OBS_MODE_THIRDPERSON : OBS_MODE_FIRSTPERSON;

	return CALL_ORIGINAL(rcx);
}


// Positions the viewmodel. Applies our offsets/angles and viewmodel-aim.
MAKE_HOOK(CBaseViewModel_CalcViewModelView, S::CBaseViewModel_CalcViewModelView(), void,
	void* rcx, CBasePlayer* owner, /*const*/ Vector& eyePosition, /*const*/ QAngle& eyeAngles)
{
	DEBUG_RETURN(CBaseViewModel_CalcViewModelView, rcx, owner, eyePosition, eyeAngles);

	Vec3 vOffset = { Vars::Visuals::Viewmodel::OffsetX.Value, Vars::Visuals::Viewmodel::OffsetY.Value, Vars::Visuals::Viewmodel::OffsetZ.Value };
	Vec3 vAngles = { Vars::Visuals::Viewmodel::Pitch.Value, Vars::Visuals::Viewmodel::Yaw.Value, Vars::Visuals::Viewmodel::Roll.Value };
	if (!Vars::Visuals::Viewmodel::ViewmodelAim.Value && vOffset.IsZero() && vAngles.IsZero() || SDK::CleanScreenshot())
		return CALL_ORIGINAL(rcx, owner, eyePosition, eyeAngles);

	bool bFlip = G::FlipViewmodels;

	if (Vars::Visuals::Viewmodel::ViewmodelAim.Value)
	{
		if (auto pLocal = H::Entities.GetLocal(); pLocal && pLocal->IsAlive() && G::AimPoint.m_iTickCount)
		{
			Vec3 vDiff = I::EngineClient->GetViewAngles() - Math::CalcAngle(eyePosition, G::AimPoint.m_vOrigin);
			if (bFlip)
				vDiff.y *= -1;
			eyeAngles = I::EngineClient->GetViewAngles() - vDiff;
		}
	}

	if (!vOffset.IsZero())
	{
		Vec3 vForward, vRight, vUp; Math::AngleVectors(eyeAngles, &vForward, &vRight, &vUp);
		eyePosition += vForward * vOffset.y;
		eyePosition += vRight * vOffset.x * (bFlip ? -1 : 1);
		eyePosition += vUp * vOffset.z;
	}
	if (vAngles.x)
		eyeAngles.x += vAngles.x;
	if (vAngles.y)
		eyeAngles.y += vAngles.y * (bFlip ? -1 : 1);
	if (vAngles.z)
		eyeAngles.z += vAngles.z * (bFlip ? -1 : 1);

	CALL_ORIGINAL(rcx, owner, eyePosition, eyeAngles);
}

// Player-level viewmodel calc; restores eye origin/angles so the viewmodel code can't modify our camera.
MAKE_HOOK(CBasePlayer_CalcViewModelView, S::CBasePlayer_CalcViewModelView(), void,
	void* rcx, /*const*/ Vector& eyeOrigin, /*const*/ QAngle& eyeAngles)
{
	DEBUG_RETURN(CBasePlayer_CalcViewModelView, rcx, eyeOrigin, eyeAngles);

	Vector vOldEyeOrigin = eyeOrigin, vOldEyeAngles = eyeAngles;
	CALL_ORIGINAL(rcx, eyeOrigin, eyeAngles);
	eyeOrigin = vOldEyeOrigin, eyeAngles = vOldEyeAngles;
}


// Whether the viewmodel is mirrored (lefty). We record the answer in G::FlipViewmodels.
MAKE_HOOK(CBaseViewModel_ShouldFlipViewModel, S::CBaseViewModel_ShouldFlipViewModel(), bool,
	void* rcx)
{
	DEBUG_RETURN(CBaseViewModel_ShouldFlipViewModel, rcx);

	return G::FlipViewmodels = CALL_ORIGINAL(rcx);
}


// Whether the viewmodel is drawn. Forced on while zoomed so it stays visible with zoom FOV.
MAKE_HOOK(CClientModeShared_ShouldDrawViewModel, U::Memory.GetVirtual(I::ClientModeShared, 24), bool,
	void* rcx)
{
	DEBUG_RETURN(CClientModeShared_ShouldDrawViewModel, rcx);

	if (Vars::Visuals::UI::ZoomFieldOfView.Value)
	{
		auto pLocal = H::Entities.GetLocal();
		if (pLocal && pLocal->InCond(TF_COND_ZOOMED))
			return true;
	}

	return CALL_ORIGINAL(rcx);
}


// Screen position of the crosshair. Moved to the aim point (viewmodel aim) or thirdperson hit point.
MAKE_HOOK(CHudCrosshair_GetDrawPosition, S::CHudCrosshair_GetDrawPosition(), void,
	float* pX, float* pY, bool* pbBehindCamera, Vec3 angleCrosshairOffset)
{
	DEBUG_RETURN(CHudCrosshair_GetDrawPosition, pX, pY, pbBehindCamera, angleCrosshairOffset);

	if (!Vars::Visuals::Viewmodel::CrosshairAim.Value && !Vars::Visuals::Thirdperson::Crosshair.Value || SDK::CleanScreenshot())
		return CALL_ORIGINAL(pX, pY, pbBehindCamera, angleCrosshairOffset);

	auto pLocal = H::Entities.GetLocal();
	if (!pLocal)
		return CALL_ORIGINAL(pX, pY, pbBehindCamera, angleCrosshairOffset);

	bool bSet = false;

	if (Vars::Visuals::Viewmodel::CrosshairAim.Value && pLocal->IsAlive() && G::AimPoint.m_iTickCount)
	{
		Vec3 vScreen;
		if (SDK::W2S(G::AimPoint.m_vOrigin, vScreen))
		{
			if (pX) *pX = vScreen.x;
			if (pY) *pY = vScreen.y;
			if (pbBehindCamera) *pbBehindCamera = false;
			bSet = true;
		}
	}

	if (Vars::Visuals::Thirdperson::Crosshair.Value && !bSet && I::Input->CAM_IsThirdPerson())
	{
		Vec3 vAngles = I::EngineClient->GetViewAngles();
		Vec3 vForward; Math::AngleVectors(vAngles, &vForward);

		Vec3 vStartPos = pLocal->GetEyePosition();
		Vec3 vEndPos = vStartPos + vForward * 8192;

		CGameTrace trace = {};
		CTraceFilterHitscan filter = {};
		filter.pSkip = pLocal;
		SDK::Trace(vStartPos, vEndPos, MASK_SHOT, &filter, &trace);

		Vec3 vScreen;
		if (SDK::W2S(trace.endpos, vScreen))
		{
			if (pX) *pX = vScreen.x;
			if (pY) *pY = vScreen.y;
			if (pbBehindCamera) *pbBehindCamera = false;
			bSet = true;
		}
	}

	if (!bSet)
		CALL_ORIGINAL(pX, pY, pbBehindCamera, angleCrosshairOffset);
}


// Screen aspect ratio. Returns our custom ratio when set.
MAKE_HOOK(CEngineClient_GetScreenAspectRatio, U::Memory.GetVirtual(I::EngineClient, 95), float,
	void* rcx)
{
	if (Vars::Visuals::UI::AspectRatio.Value)
		return Vars::Visuals::UI::AspectRatio.Value;

	return CALL_ORIGINAL(rcx);
}


// Engine thirdperson update. Emptied: we control the thirdperson camera ourselves.
MAKE_HOOK(CThirdPersonManager_Update, S::CThirdPersonManager_Update(), void,
	void* rcx)
{
	DEBUG_RETURN(CThirdPersonManager_Update, rcx);
}


// Team check used for HUD/overlays. True while spectating so the HUD treats the target as friendly.
MAKE_HOOK(CTFPlayer_InSameDisguisedTeam, S::CTFPlayer_InSameDisguisedTeam(), bool,
	void* rcx, CBaseEntity* pEnt)
{
	DEBUG_RETURN(CTFPlayer_InSameDisguisedTeam, rcx, pEnt);

	if (F::Spectate.HasTarget())
		return true;

	return CALL_ORIGINAL(rcx, pEnt);
}

// Killcam freeze-frame panel. Hidden while spectating.
MAKE_HOOK(CTFFreezePanel_ShouldDraw, S::CTFFreezePanel_ShouldDraw(), bool,
	void* rcx)
{
	DEBUG_RETURN(CTFFreezePanel_ShouldDraw, rcx);

	if (F::Spectate.HasTarget())
		return false;

	return CALL_ORIGINAL(rcx);
}

// Freeze panel events. Ignored while spectating.
MAKE_HOOK(CTFFreezePanel_FireGameEvent, S::CTFFreezePanel_FireGameEvent(), void,
	void* rcx, IGameEvent* event)
{
	DEBUG_RETURN(CTFFreezePanel_FireGameEvent, rcx, event);

	if (F::Spectate.HasTarget())
		return;

	CALL_ORIGINAL(rcx, event);
}


// Whether a player model draws. While spectating, the target is drawn as if first person.
MAKE_HOOK(CTFPlayer_ShouldDraw, S::CTFPlayer_ShouldDraw(), bool,
	void* rcx)
{
	DEBUG_RETURN(CTFPlayer_ShouldDraw, rcx);

	if (F::Spectate.HasTarget() && !I::EngineClient->IsHLTV())
	{
		auto pLocal = H::Entities.GetLocal();
		auto pTarget = I::ClientEntityList->GetClientEntity(I::EngineClient->GetPlayerForUserID(F::Spectate.GetTarget()))->As<CTFPlayer>();
		if (pLocal && pLocal->IsAlive() && rcx == pLocal->GetClientRenderable())
			return true;
		else if (pTarget && pTarget->IsAlive() && rcx == pTarget->GetClientRenderable())
			return Vars::Visuals::Thirdperson::Enabled.Value;
	}

	return CALL_ORIGINAL(rcx);
}

// Whether the local player's model draws in first person; not forced at the meathook call site.
MAKE_HOOK(CBasePlayer_ShouldDrawThisPlayer, S::CBasePlayer_ShouldDrawThisPlayer(), bool,
	void* rcx)
{
	DEBUG_RETURN(CBasePlayer_ShouldDrawThisPlayer, rcx);

	const auto dwRetAddr = uintptr_t(_ReturnAddress());
	//const auto dwDesired = S::CTFWeaponBase_PostDataUpdate_ShouldDrawThisPlayer_Call();
	const auto dwUndesired = S::CBasePlayer_BuildFirstPersonMeathookTransformations_ShouldDrawThisPlayer_Call();

	//if (dwRetAddr == dwDesired)
	//	return false; // breaks thirdperson jigglebones?

	if (F::Spectate.HasTarget() && !I::EngineClient->IsHLTV())
	{
		if (dwRetAddr == dwUndesired)
			return false;

		auto pLocal = H::Entities.GetLocal();
		auto pTarget = I::ClientEntityList->GetClientEntity(I::EngineClient->GetPlayerForUserID(F::Spectate.GetTarget()))->As<CTFPlayer>();
		if (pLocal && pLocal->IsAlive() && rcx == pLocal)
			return true;
		else if (pTarget && pTarget->IsAlive() && rcx == pTarget)
			return Vars::Visuals::Thirdperson::Enabled.Value;
	}

	return CALL_ORIGINAL(rcx);
}

// Draw-local-player check (thirdperson). Body currently disabled; kept as reference.
MAKE_HOOK(CBasePlayer_ShouldDrawLocalPlayer, S::CBasePlayer_ShouldDrawLocalPlayer(), bool,
	/*void* rcx*/)
{
	DEBUG_RETURN(CBasePlayer_ShouldDrawThisPlayer, /*rcx*/);

	//const auto dwRetAddr = uintptr_t(_ReturnAddress());
	//const auto dwDesired = S::CBaseCombatWeapon_CalcOverrideModelIndex_ShouldDrawLocalPlayer_Call();

	//if (dwRetAddr == dwDesired)
	//	return false;

	if (F::Spectate.HasTarget() && !I::EngineClient->IsHLTV())
	{
		auto pLocal = H::Entities.GetLocal();
		if (pLocal && pLocal->IsAlive())
			return true;
	}

	return CALL_ORIGINAL(/*rcx*/);
}

// Whether a weapon model draws. Spectated weapon is drawn normally in first person.
MAKE_HOOK(CBaseCombatWeapon_ShouldDraw, S::CBaseCombatWeapon_ShouldDraw(), bool,
	void* rcx)
{
	DEBUG_RETURN(CBaseCombatWeapon_ShouldDraw, rcx);

	if (F::Spectate.HasTarget() && !I::EngineClient->IsHLTV())
	{
		auto pWeapon = H::Entities.GetWeapon();
		if (pWeapon && rcx == pWeapon->GetClientRenderable())
			return true;
	}

	return CALL_ORIGINAL(rcx);
}


static Vec3 s_vEyePosition;
static Vec3 s_vEyeAngles;

// Sniper laser dot start/end. Sets eye position/angles for the dot of other players so it renders from
// where they aim.
MAKE_HOOK(CSniperDot_GetRenderingPositions, S::CSniperDot_GetRenderingPositions(), bool,
	void* rcx, CTFPlayer* pPlayer, Vec3& vecAttachment, Vec3& vecEndPos, float& flSize)
{
	DEBUG_RETURN(CSniperDot_GetRenderingPositions, rcx, pPlayer, vecAttachment, vecEndPos, flSize);

	if (pPlayer && pPlayer->entindex() != I::EngineClient->GetLocalPlayer())
	{
		auto pDot = reinterpret_cast<CSniperDot*>(rcx);

		s_vEyePosition = pPlayer->m_vecOrigin() + pPlayer->GetViewOffset();
		s_vEyeAngles = Math::VectorAngles(pDot->GetAbsOrigin() - s_vEyePosition);
	}

	return CALL_ORIGINAL(rcx, pPlayer, vecAttachment, vecEndPos, flSize);
}

// Eye position getter. At the sniper-dot call site it returns the value saved above.
MAKE_HOOK(CBasePlayer_EyePosition, S::CBasePlayer_EyePosition(), Vec3*,
	void* rcx, void* rdx)
{
	DEBUG_RETURN(CBasePlayer_EyePosition, rcx, rdx);

	const auto dwRetAddr = uintptr_t(_ReturnAddress());
	const auto dwDesired = S::CSniperDot_GetRenderingPositions_EyePosition_Call();

	if (dwRetAddr == dwDesired)
		return &s_vEyePosition;

	return CALL_ORIGINAL(rcx, rdx);
}

// Eye angles getter. At the sniper-dot call site it returns the value saved above.
MAKE_HOOK(CTFPlayer_EyeAngles, S::CTFPlayer_EyeAngles(), Vec3*,
	void* rcx)
{
	DEBUG_RETURN(CTFPlayer_EyeAngles, rcx);

	const auto dwRetAddr = uintptr_t(_ReturnAddress());
	const auto dwDesired = S::CSniperDot_GetRenderingPositions_EyeAngles_Call();

	if (dwRetAddr == dwDesired)
		return &s_vEyeAngles;

	return CALL_ORIGINAL(rcx);
}


// Entity center. Damage numbers use the camera origin so they draw through walls.
MAKE_HOOK(CBaseEntity_WorldSpaceCenter, S::CBaseEntity_WorldSpaceCenter(), const Vec3&,
	void* rcx)
{
	DEBUG_RETURN(CBaseEntity_WorldSpaceCenter, rcx);

	const auto dwRetAddr = uintptr_t(_ReturnAddress());
	const auto dwDesired = S::CDamageAccountPanel_DisplayDamageFeedback_WorldSpaceCenter_Call();

	if (dwRetAddr == dwDesired && Vars::Visuals::Effects::DrawDamageNumbersThroughWalls.Value)
		return S::MainViewOrigin.Call<const Vec3&>();

	return CALL_ORIGINAL(rcx);
}


// ====================================================================================================
// 6. WORLD RENDERING & EFFECTS
// Fog, skybox, props, models, particles, materials, post-processing and trace collision fixes.
// ====================================================================================================

// Enables map fog. Applies our fog color/distance modulation.
MAKE_HOOK(CRendering3dView_EnableWorldFog, S::CRendering3dView_EnableWorldFog(), void,
	)
{
	DEBUG_RETURN(CRendering3dView_EnableWorldFog);

	if (!(Vars::Visuals::World::Modulations.Value & Vars::Visuals::World::ModulationsEnum::Fog) || SDK::CleanScreenshot())
		return CALL_ORIGINAL();

	CALL_ORIGINAL();
	if (auto pRenderContext = I::MaterialSystem->GetRenderContext())
	{
		if (Vars::Colors::FogModulation.Value.a)
		{
			pRenderContext->FogColor3ub(Vars::Colors::FogModulation.Value.r, Vars::Colors::FogModulation.Value.g, Vars::Colors::FogModulation.Value.b);

			float flRatio = 255.f / Vars::Colors::FogModulation.Value.a;
			float flStart, flEnd; pRenderContext->GetFogDistances(&flStart, &flEnd, nullptr);
			pRenderContext->FogStart(flStart * flRatio);
			pRenderContext->FogEnd(flEnd * flRatio);
		}
		else
			pRenderContext->FogMode(MATERIAL_FOG_NONE);
	}
}


// Fog for the 3D skybox. Same custom fog as the world.
MAKE_HOOK(CSkyboxView_Enable3dSkyboxFog, S::CSkyboxView_Enable3dSkyboxFog(), void,
	void* rcx)
{
	DEBUG_RETURN(CSkyboxView_Enable3dSkyboxFog, rcx);

	if (!(Vars::Visuals::World::Modulations.Value & Vars::Visuals::World::ModulationsEnum::Fog) || SDK::CleanScreenshot())
		return CALL_ORIGINAL(rcx);

	CALL_ORIGINAL(rcx);
	if (auto pRenderContext = I::MaterialSystem->GetRenderContext())
	{
		if (Vars::Colors::FogModulation.Value.a)
		{
			pRenderContext->FogColor3ub(Vars::Colors::FogModulation.Value.r, Vars::Colors::FogModulation.Value.g, Vars::Colors::FogModulation.Value.b);

			float flRatio = 255.f / Vars::Colors::FogModulation.Value.a;
			float flStart, flEnd; pRenderContext->GetFogDistances(&flStart, &flEnd, nullptr);
			pRenderContext->FogStart(flStart * flRatio);
			pRenderContext->FogEnd(flEnd * flRatio);
		}
		else
			pRenderContext->FogMode(MATERIAL_FOG_NONE);
	}
}


// Draws the skybox. Temporarily swaps sv_skyname to our chosen skybox.
MAKE_HOOK(R_DrawSkyBox, S::R_DrawSkyBox(), void,
	float zFar, int nDrawFlags)
{
	DEBUG_RETURN(R_DrawSkyBox, zFar, nDrawFlags);

	if (FNV1A::Hash32(Vars::Visuals::World::SkyboxChanger.Value.c_str()) == FNV1A::Hash32Const("Off") || SDK::CleanScreenshot())
		return CALL_ORIGINAL(zFar, nDrawFlags);

	static auto sv_skyname = H::ConVars.FindVar("sv_skyname");
	std::string sOriginal = sv_skyname->GetString();
	sv_skyname->SetValue(Vars::Visuals::World::SkyboxChanger.Value.c_str());
	CALL_ORIGINAL(zFar, nDrawFlags);
	sv_skyname->SetValue(sOriginal.c_str());
}


// Distance fade of static props. Forces full opacity (NoPropFade).
MAKE_HOOK(CStaticPropMgr_ComputePropOpacity, S::CStaticPropMgr_ComputePropOpacity(), void,
	void* rcx, CStaticProp* pProp)
{
	DEBUG_RETURN(CStaticPropMgr_ComputePropOpacity, rcx, pProp);

	if (Vars::Visuals::World::NoPropFade.Value && pProp)
	{
		pProp->m_Alpha = 255;
		return;
	}

	CALL_ORIGINAL(rcx, pProp);
}


// True while the engine draws static props, so color hooks only touch props.
static bool s_bDrawingProps = false;

// Draws all static props. Sets a flag so the color hooks below only affect props.
MAKE_HOOK(CStaticPropMgr_DrawStaticProps, S::CStaticPropMgr_DrawStaticProps(), void,
	void* rcx, IClientRenderable** pProps, int count, bool bShadowDepth, bool drawVCollideWireframe)
{
	DEBUG_RETURN(CStaticPropMgr_DrawStaticProps, rcx, pProps, count, bShadowDepth, drawVCollideWireframe);

	s_bDrawingProps = true;
	CALL_ORIGINAL(rcx, pProps, count, bShadowDepth, drawVCollideWireframe);
	s_bDrawingProps = false;
}

// Sets model color. While drawing props we substitute our prop color.
MAKE_HOOK(CStudioRender_SetColorModulation, U::Memory.GetVirtual(I::StudioRender, 27), void,
	void* rcx, const float* pColor)
{
	DEBUG_RETURN(CStudioRender_SetColorModulation, rcx, pColor);

	if (!s_bDrawingProps || !(Vars::Visuals::World::Modulations.Value & Vars::Visuals::World::ModulationsEnum::Prop) || SDK::CleanScreenshot())
		return CALL_ORIGINAL(rcx, pColor);

	float flColor[3] = {
		Vars::Colors::PropModulation.Value.r / 255.f,
		Vars::Colors::PropModulation.Value.g / 255.f,
		Vars::Colors::PropModulation.Value.b / 255.f
	};
	CALL_ORIGINAL(rcx, flColor);
}

// Sets model alpha. While drawing props we scale by our prop alpha.
MAKE_HOOK(CStudioRender_SetAlphaModulation, U::Memory.GetVirtual(I::StudioRender, 28), void,
	void* rcx, float flAlpha)
{
	DEBUG_RETURN(CStudioRender_SetAlphaModulation, rcx, flAlpha);

	if (!s_bDrawingProps || !(Vars::Visuals::World::Modulations.Value & Vars::Visuals::World::ModulationsEnum::Prop) || SDK::CleanScreenshot())
		return CALL_ORIGINAL(rcx, flAlpha);

	CALL_ORIGINAL(rcx, Vars::Colors::PropModulation.Value.a / 255.f * flAlpha);
}


// Draws one static prop. Fades props near the player (NearPropFade).
MAKE_HOOK(CStudioRender_DrawModelStaticProp, U::Memory.GetVirtual(I::StudioRender, 30), void,
	void* rcx, const DrawModelState_t& pState, const matrix3x4& modelToWorld, int flags)
{
	DEBUG_RETURN(CStudioRender_DrawModelStaticProp, rcx, pState, modelToWorld, flags);

	if (Vars::Visuals::World::NearPropFade.Value)
	{
		if (auto pLocal = H::Entities.GetLocal())
		{
			Vec3 vOrigin = { modelToWorld[0][3], modelToWorld[1][3], modelToWorld[2][3] };

			const float flDistance = pLocal->m_vecOrigin().DistTo(vOrigin);

			float flAlpha = 1.f;
			if (flDistance < 300.0f)
				flAlpha = Math::RemapVal(flDistance, 150.0f, 300.0f, 0.15f, 1.f);
			I::StudioRender->SetAlphaModulation(flAlpha);
		}
	}

	CALL_ORIGINAL(rcx, pState, modelToWorld, flags);
}


// True while the viewmodel is being drawn (glow/chams context).
static bool s_bDrawingViewmodel = false;

// Every model draw goes here. Chams replaces materials; the original draw is skipped when chams already
// rendered it.
MAKE_HOOK(IVModelRender_DrawModelExecute, U::Memory.GetVirtual(I::ModelRender, 19), void,
	void* rcx, const DrawModelState_t& pState, const ModelRenderInfo_t& pInfo, matrix3x4* pBoneToWorld)
{
	DEBUG_RETURN(IVModelRender_DrawModelExecute, rcx, pState, pInfo, pBoneToWorld);

	if (I::EngineVGui->IsGameUIVisible() || SDK::CleanScreenshot()
		|| F::CameraWindow.m_bDrawing || !F::Materials.m_bLoaded || G::Unload)
		return CALL_ORIGINAL(rcx, pState, pInfo, pBoneToWorld);

	if (F::Chams.m_bRendering)
		return F::Chams.RenderHandler(pState, pInfo, pBoneToWorld);
	if (F::Glow.m_bRendering)
		return F::Glow.RenderHandler(pState, pInfo, pBoneToWorld);

	if (F::Chams.m_mEntities.contains(pInfo.entity_index))
		return;

	auto pEntity = I::ClientEntityList->GetClientEntity(pInfo.entity_index)->As<CBaseEntity>();
	if (pEntity && pEntity->IsWearableVM() /*pEntity->IsViewmodel()*/)
	{
		F::Glow.RenderViewmodel(pState, pInfo, pBoneToWorld);
		if (F::Chams.RenderViewmodel(pState, pInfo, pBoneToWorld))
			return;
	}

	CALL_ORIGINAL(rcx, pState, pInfo, pBoneToWorld);
}

// Inner model draw. While drawing the viewmodel we run viewmodel glow around it.
MAKE_HOOK(CBaseAnimating_InternalDrawModel, S::CBaseAnimating_InternalDrawModel(), int,
	void* rcx, int flags)
{
	DEBUG_RETURN(CBaseAnimating_InternalDrawModel, rcx, flags);

	if (!s_bDrawingViewmodel /*|| !(flags & STUDIO_RENDER)*/)
		return CALL_ORIGINAL(rcx, flags);

	int iReturn;
	F::Glow.RenderViewmodel(rcx, flags);
	if (F::Chams.RenderViewmodel(rcx, flags, &iReturn))
		return iReturn;

	return CALL_ORIGINAL(rcx, 1);
}

// Viewmodel draw. Flags 'drawing viewmodel' so the hooks above and viewmodel chams know the context.
MAKE_HOOK(CBaseViewModel_DrawModel, S::CBaseViewModel_DrawModel(), int,
	void* rcx, int flags)
{
	DEBUG_RETURN(CBaseAnimating_DrawModel, rcx, flags);

	if (s_bDrawingViewmodel || I::EngineVGui->IsGameUIVisible() || SDK::CleanScreenshot()
		|| F::CameraWindow.m_bDrawing || !F::Materials.m_bLoaded || G::Unload)
		return CALL_ORIGINAL(rcx, flags);

	s_bDrawingViewmodel = true;
	int iReturn = CALL_ORIGINAL(rcx, flags);
	s_bDrawingViewmodel = false;
	return iReturn;
}


// Game forces a material on a model. Blocked while our chams/glow render so they aren't overwritten.
MAKE_HOOK(IVModelRender_ForcedMaterialOverride, U::Memory.GetVirtual(I::ModelRender, 1), void,
	IVModelRender* rcx, IMaterial* mat, OverrideType_t type)
{
	DEBUG_RETURN(IVModelRender_ForcedMaterialOverride, rcx, mat, type);

	if (F::Chams.m_bRendering || F::Glow.m_bRendering)
		return;

	CALL_ORIGINAL(rcx, mat, type);
}


// After world render: draws projectile trace, effects and glow (first pass).
MAKE_HOOK(CClientModeShared_DoPostScreenSpaceEffects, U::Memory.GetVirtual(I::ClientModeShared, 39), bool,
	void* rcx, const CViewSetup* pSetup)
{
	DEBUG_RETURN(CClientModeShared_DoPostScreenSpaceEffects, rcx, pSetup);

	if (SDK::CleanScreenshot() || G::Unload)
		return CALL_ORIGINAL(rcx, pSetup);
	
	F::Visuals.ProjectileTrace(H::Entities.GetLocal(), H::Entities.GetWeapon());
	if (F::CameraWindow.m_bDrawing)
		return CALL_ORIGINAL(rcx, pSetup);

	F::Visuals.DrawEffects();
	if (I::EngineVGui->IsGameUIVisible() || !F::Materials.m_bLoaded)
		return CALL_ORIGINAL(rcx, pSetup);

	F::Chams.RenderMain();
	F::Glow.RenderFirst();
	return CALL_ORIGINAL(rcx, pSetup);
}

// Draws viewmodels. Hidden when spectating, then glow second pass runs.
MAKE_HOOK(CViewRender_DrawViewModels, S::CViewRender_DrawViewModels(), void,
	void* rcx, const CViewSetup& viewRender, bool drawViewmodel)
{
	DEBUG_RETURN(CViewRender_DrawViewModels, rcx, viewRender, drawViewmodel);

	CALL_ORIGINAL(rcx, viewRender, F::Spectate.HasTarget() && !I::EngineClient->IsHLTV() ? false : drawViewmodel);
	if (SDK::CleanScreenshot() || F::CameraWindow.m_bDrawing || I::EngineVGui->IsGameUIVisible() || !F::Materials.m_bLoaded)
		return;

	F::Glow.RenderSecond();
}


// Bloom / color correction. Skipped when PostProcessing removal is on.
MAKE_HOOK(DoEnginePostProcessing, S::DoEnginePostProcessing(), void,
	int x, int y, int w, int h, bool bFlashlightIsOn, bool bPostVGui)
{
	DEBUG_RETURN(DoEnginePostProcessing, x, y, w, h, bFlashlightIsOn, bPostVGui);

	if (!Vars::Visuals::Removals::PostProcessing.Value || SDK::CleanScreenshot())
		CALL_ORIGINAL(x, y, w, h, bFlashlightIsOn, bPostVGui);
}


// Renders a full view. After the game, we render the camera window (picture-in-picture) from the same view.
MAKE_HOOK(CViewRender_RenderView, U::Memory.GetVirtual(I::ViewRender, 6), void,
	void* rcx, const CViewSetup& view, ClearFlags_t nClearFlags, RenderViewInfo_t whatToDraw)
{
	DEBUG_RETURN(CViewRender_RenderView, rcx, view, nClearFlags, whatToDraw);

	CALL_ORIGINAL(rcx, view, nClearFlags, whatToDraw);
	if (SDK::CleanScreenshot() || G::Unload)
		return;

	F::CameraWindow.RenderView(rcx, view);
}


// Water overlay. Skipped when ScreenOverlays removal is on.
MAKE_HOOK(CViewRender_DrawUnderwaterOverlay, S::CViewRender_DrawUnderwaterOverlay(), void,
	void* rcx)
{
	DEBUG_RETURN(CViewRender_DrawUnderwaterOverlay, rcx);

	if (!Vars::Visuals::Removals::ScreenOverlays.Value || SDK::CleanScreenshot())
		CALL_ORIGINAL(rcx);
}


// Screen overlays (e.g. fire, blood). Skipped when ScreenOverlays removal is on.
MAKE_HOOK(CViewRender_PerformScreenOverlay, S::CViewRender_PerformScreenOverlay(), void,
	void* rcx, int x, int y, int w, int h)
{
	DEBUG_RETURN(CViewRender_PerformScreenOverlay, rcx, x, y, w, h);

	if (!Vars::Visuals::Removals::ScreenOverlays.Value || SDK::CleanScreenshot())
		CALL_ORIGINAL(rcx, x, y, w, h);
}


class CSheet;
typedef __m128 fltx4;

class CParticleSystemDefinition
{
public:
	byte pad0[12]; // ?
	int m_nInitialParticles;
	int m_nPerParticleUpdatedAttributeMask;
	int m_nPerParticleInitializedAttributeMask;
	int m_nInitialAttributeReadMask;
	int m_nAttributeReadMask;
	uint64 m_nControlPointReadMask;
	Vector m_BoundingBoxMin;
	Vector m_BoundingBoxMax;
	char m_pszMaterialName[MAX_PATH];
};

class CParticleCollection
{
public:
    CUtlReference<CSheet> m_Sheet;
	fltx4 m_fl4CurTime;
	int m_nPaddedActiveParticles;
    float m_flCurTime;
    int m_nActiveParticles;
    float m_flDt;
    float m_flPreviousDt;
    float m_flNextSleepTime;
	CUtlReference<CParticleSystemDefinition> m_pDef;
};

struct SpriteRenderInfo_t
{
    size_t m_nXYZStride{};
    fltx4* m_pXYZ{};
    size_t m_nRotStride{};
    fltx4* m_pRot{};
    size_t m_nYawStride{};
    fltx4* m_pYaw{};
    size_t m_nRGBStride{};
    fltx4* m_pRGB{};
    size_t m_nCreationTimeStride{};
    fltx4* m_pCreationTimeStamp{};
    size_t m_nSequenceStride{};
    fltx4* m_pSequenceNumber{};
    size_t m_nSequence1Stride{};
    fltx4* m_pSequence1Number{};
    float m_flAgeScale{};
    float m_flAgeScale2{};
    void* m_pSheet{};
    int m_nVertexOffset{};
    CParticleCollection* m_pParticles{};
};

struct ParticleRenderData_t
{
    float m_flSortKey;
    int   m_nIndex;
    float m_flRadius;
    uint8 m_nAlpha;
    uint8 m_nAlphaPad[3];
};

// Particle sprite renderer. Draws selected icons (e.g. medic/buff icons) through walls.
MAKE_HOOK(COPRenderSprites_Render, S::COPRenderSprites_Render(), void,
    void* rcx, IMatRenderContext* pRenderContext, CParticleCollection* pParticles, void* pContext)
{
    DEBUG_RETURN(COPRenderSprites_Render, rcx, pRenderContext, pParticles, pContext);

    if (!Vars::Visuals::Effects::DrawIconsThroughWalls.Value || SDK::CleanScreenshot())
        return CALL_ORIGINAL(rcx, pRenderContext, pParticles, pContext);

    bool bValid = false;
    switch (FNV1A::Hash32(pParticles->m_pDef->m_pszMaterialName))
    {
    // blue icons
    case FNV1A::Hash32Const("effects\\defense_buff_bullet_blue.vmt"):
    case FNV1A::Hash32Const("effects\\defense_buff_explosion_blue.vmt"):
    case FNV1A::Hash32Const("effects\\defense_buff_fire_blue.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_agility_icon_blue.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_haste_icon_blue.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_king_icon_blue.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_knockout_icon_blue.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_plague_icon_blue.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_precision_icon_blue.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_reflect_icon_blue.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_resist_icon_blue.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_strength_icon_blue.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_supernova_icon_blue.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_thorns_icon_blue.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_vampire_icon_blue.vmt"):
    {
        auto pLocal = H::Entities.GetLocal();
        bValid = !pLocal || pLocal->m_iTeamNum() != TF_TEAM_BLUE;
        break;
    }
    // red icons
    case FNV1A::Hash32Const("effects\\defense_buff_bullet_red.vmt"):
    case FNV1A::Hash32Const("effects\\defense_buff_explosion_red.vmt"):
    case FNV1A::Hash32Const("effects\\defense_buff_fire_red.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_agility_icon_red.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_haste_icon_red.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_king_icon_red.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_knockout_icon_red.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_plague_icon_red.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_precision_icon_red.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_reflect_icon_red.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_regen_icon_blue.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_regen_icon_red.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_resist_icon_red.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_strength_icon_red.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_supernova_icon_red.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_thorns_icon_red.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_vampire_icon_red.vmt"):
    {
        auto pLocal = H::Entities.GetLocal();
        bValid = !pLocal || pLocal->m_iTeamNum() != TF_TEAM_RED;
        break;
    }
    // global icons
    /*
    case FNV1A::Hash32Const("effects\\powerup_agility_icon.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_haste_icon.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_king_icon.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_knockout_icon.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_pestilence_icon.vmt"): // is this even used?
    case FNV1A::Hash32Const("effects\\powerup_plague_icon.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_precision_icon.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_reflect_icon.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_regen_icon.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_resist_icon.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_strength_icon.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_supernova_icon.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_thorns_icon.vmt"):
    case FNV1A::Hash32Const("effects\\powerup_vampire_icon.vmt"):
    */
    case FNV1A::Hash32Const("effects\\particle_nemesis_blue.vmt"):
    case FNV1A::Hash32Const("effects\\particle_nemesis_red.vmt"):
    case FNV1A::Hash32Const("effects\\particle_nemesis_burst.vmt"):
    case FNV1A::Hash32Const("effects\\duel_blue.vmt"):
    case FNV1A::Hash32Const("effects\\duel_red.vmt"):
    case FNV1A::Hash32Const("effects\\duel_burst.vmt"):
    case FNV1A::Hash32Const("effects\\crit.vmt"):
    case FNV1A::Hash32Const("effects\\yikes.vmt"):
        bValid = true;
    }
    if (!bValid)
        return CALL_ORIGINAL(rcx, pRenderContext, pParticles, pContext);

    pRenderContext->DepthRange(0.f, 0.2f);
    CALL_ORIGINAL(rcx, pRenderContext, pParticles, pContext);
    pRenderContext->DepthRange(0.f, 1.f);
}

// Per-sprite draw. Applies our particle color modulation.
MAKE_HOOK(COPRenderSprites_RenderSpriteCard, S::COPRenderSprites_RenderSpriteCard(), void,
    void* rcx, void* meshBuilder, void* pCtx, SpriteRenderInfo_t& info, int hParticle, ParticleRenderData_t* pSortList, void* pCamera)
{
    DEBUG_RETURN(COPRenderSprites_RenderSpriteCard, rcx, meshBuilder, pCtx, info, hParticle, pSortList, pCamera);

    if (!(Vars::Visuals::World::Modulations.Value & Vars::Visuals::World::ModulationsEnum::Particle) || SDK::CleanScreenshot())
        return CALL_ORIGINAL(rcx, meshBuilder, pCtx, info, hParticle, pSortList, pCamera);

    info.m_pRGB[((hParticle / 4) * info.m_nRGBStride) + 0].m128_f32[hParticle & 0x3] = Vars::Colors::ParticleModulation.Value.r / 255.f; // red
    info.m_pRGB[((hParticle / 4) * info.m_nRGBStride) + 1].m128_f32[hParticle & 0x3] = Vars::Colors::ParticleModulation.Value.g / 255.f; // green
    info.m_pRGB[((hParticle / 4) * info.m_nRGBStride) + 2].m128_f32[hParticle & 0x3] = Vars::Colors::ParticleModulation.Value.b / 255.f; // blue
    if (Vars::Colors::ParticleModulation.Value.a != 255)
        pSortList->m_nAlpha = Vars::Colors::ParticleModulation.Value.a;
    CALL_ORIGINAL(rcx, meshBuilder, pCtx, info, hParticle, pSortList, pCamera);
}

// Two-sequence sprite draw. Same particle color modulation.
MAKE_HOOK(COPRenderSprites_RenderTwoSequenceSpriteCard, S::COPRenderSprites_RenderTwoSequenceSpriteCard(), void,
    void* rcx, void* meshBuilder, void* pCtx, SpriteRenderInfo_t& info, int hParticle, ParticleRenderData_t* pSortList, void* pCamera)
{
    DEBUG_RETURN(COPRenderSprites_RenderTwoSequenceSpriteCard, rcx, meshBuilder, pCtx, info, hParticle, pSortList, pCamera);

    if (!(Vars::Visuals::World::Modulations.Value &Vars::Visuals::World::ModulationsEnum::Particle) || SDK::CleanScreenshot())
        return CALL_ORIGINAL(rcx, meshBuilder, pCtx, info, hParticle, pSortList, pCamera);

    info.m_pRGB[((hParticle / 4) * info.m_nRGBStride) + 0].m128_f32[hParticle & 0x3] = Vars::Colors::ParticleModulation.Value.r / 255.f; // red
    info.m_pRGB[((hParticle / 4) * info.m_nRGBStride) + 1].m128_f32[hParticle & 0x3] = Vars::Colors::ParticleModulation.Value.g / 255.f; // green
    info.m_pRGB[((hParticle / 4) * info.m_nRGBStride) + 2].m128_f32[hParticle & 0x3] = Vars::Colors::ParticleModulation.Value.b / 255.f; // blue
    if (Vars::Colors::ParticleModulation.Value.a != 255)
        pSortList->m_nAlpha = Vars::Colors::ParticleModulation.Value.a;
    CALL_ORIGINAL(rcx, meshBuilder, pCtx, info, hParticle, pSortList, pCamera);
}


// Creates a named particle effect. Intercepts the local medigun's beam/charge effects (identified by call
// site) so they can be replaced.
MAKE_HOOK(CParticleProperty_Create_Name, S::CParticleProperty_Create_Name(), void*,
	void* rcx, const char* pszParticleName, ParticleAttachment_t iAttachType, const char* pszAttachmentName)
{
    DEBUG_RETURN(CParticleProperty_Create_Name, rcx, pszParticleName, iAttachType, pszAttachmentName);

    const auto dwRetAddr = uintptr_t(_ReturnAddress());
    const auto dwUpdateEffects1 = S::CWeaponMedigun_UpdateEffects_CreateName_Call1();
    const auto dwUpdateEffects2 = S::CWeaponMedigun_UpdateEffects_CreateName_Call2();
    const auto dwManageChargeEffect = S::CWeaponMedigun_ManageChargeEffect_CreateName_Call();

    bool bUpdateEffects = dwRetAddr == dwUpdateEffects1 || dwRetAddr == dwUpdateEffects2, bManageChargeEffect = dwRetAddr == dwManageChargeEffect;
    if (bUpdateEffects || bManageChargeEffect)
    {
        auto pLocal = H::Entities.GetLocal();
        if (!pLocal)
            return CALL_ORIGINAL(rcx, pszParticleName, iAttachType, pszAttachmentName);

        /* // probably not needed
        auto pWeapon = pLocal->GetWeaponFromSlot(SLOT_SECONDARY);
        if (!pWeapon || pWeapon->GetWeaponID() != TF_WEAPON_MEDIGUN)
            return CALL_ORIGINAL(rcx, pszParticleName, iAttachType, pszAttachmentName);
        */

        auto pModel = pLocal->GetRenderedWeaponModel();
        if (!pModel || rcx != pModel->m_Particles())
            return CALL_ORIGINAL(rcx, pszParticleName, iAttachType, pszAttachmentName);

        bool bBlue = pLocal->m_iTeamNum() == TF_TEAM_BLUE;
        if (bUpdateEffects)
        {
            switch (FNV1A::Hash32(Vars::Visuals::Effects::MedigunBeam.Value.c_str()))
            {
            case FNV1A::Hash32Const("Default"): break;
            case FNV1A::Hash32Const("None"): return nullptr;
            case FNV1A::Hash32Const("Uber"): pszParticleName = bBlue ? "medicgun_beam_blue_invun" : "medicgun_beam_red_invun"; break;
            case FNV1A::Hash32Const("Dispenser"): pszParticleName = bBlue ? "dispenser_heal_blue" : "dispenser_heal_red"; break;
            case FNV1A::Hash32Const("Passtime"): pszParticleName = "passtime_beam"; break;
            case FNV1A::Hash32Const("Bombonomicon"): pszParticleName = "bombonomicon_spell_trail"; break;
            case FNV1A::Hash32Const("White"): pszParticleName = "medicgun_beam_machinery_stage3"; break;
            case FNV1A::Hash32Const("Orange"): pszParticleName = "medicgun_beam_red_trail_stage3"; break;
            default: pszParticleName = Vars::Visuals::Effects::MedigunBeam.Value.c_str();
            }
        }
        else if (bManageChargeEffect)
        {
            switch (FNV1A::Hash32(Vars::Visuals::Effects::MedigunCharge.Value.c_str()))
            {
            case FNV1A::Hash32Const("Default"): break;
            case FNV1A::Hash32Const("None"): return nullptr;
            case FNV1A::Hash32Const("Electrocuted"): pszParticleName = bBlue ? "electrocuted_blue" : "electrocuted_red"; break;
            case FNV1A::Hash32Const("Halloween"): pszParticleName = "ghost_pumpkin"; break;
            case FNV1A::Hash32Const("Fireball"): pszParticleName = bBlue ? "spell_fireball_small_trail_blue" : "spell_fireball_small_trail_red"; break;
            case FNV1A::Hash32Const("Teleport"): pszParticleName = bBlue ? "spell_teleport_blue" : "spell_teleport_red"; break;
            case FNV1A::Hash32Const("Burning"): pszParticleName = "superrare_burning1"; break;
            case FNV1A::Hash32Const("Scorching"): pszParticleName = "superrare_burning2"; break;
            case FNV1A::Hash32Const("Purple energy"): pszParticleName = "superrare_purpleenergy"; break;
            case FNV1A::Hash32Const("Green energy"): pszParticleName = "superrare_greenenergy"; break;
            case FNV1A::Hash32Const("Nebula"): pszParticleName = "unusual_invasion_nebula"; break;
            case FNV1A::Hash32Const("Purple stars"): pszParticleName = "unusual_star_purple_parent"; break;
            case FNV1A::Hash32Const("Green stars"): pszParticleName = "unusual_star_green_parent"; break;
            case FNV1A::Hash32Const("Sunbeams"): pszParticleName = "superrare_beams1"; break;
            case FNV1A::Hash32Const("Spellbound"): pszParticleName = "unusual_spellbook_circle_purple"; break;
            case FNV1A::Hash32Const("Purple sparks"): pszParticleName = "unusual_robot_orbiting_sparks2"; break;
            case FNV1A::Hash32Const("Yellow sparks"): pszParticleName = "unusual_robot_orbiting_sparks"; break;
            case FNV1A::Hash32Const("Green zap"): pszParticleName = "unusual_zap_green"; break;
            case FNV1A::Hash32Const("Yellow zap"): pszParticleName = "unusual_zap_yellow"; break;
            case FNV1A::Hash32Const("Plasma"): pszParticleName = "superrare_plasma1"; break;
            case FNV1A::Hash32Const("Frostbite"): pszParticleName = "unusual_eotl_frostbite"; break;
            case FNV1A::Hash32Const("Time warp"): pszParticleName = bBlue ? "unusual_robot_time_warp2" : "unusual_robot_time_warp"; break;
            case FNV1A::Hash32Const("Purple souls"): pszParticleName = "unusual_souls_purple_parent"; break;
            case FNV1A::Hash32Const("Green souls"): pszParticleName = "unusual_souls_green_parent"; break;
            case FNV1A::Hash32Const("Bubbles"): pszParticleName = "unusual_bubbles"; break;
            case FNV1A::Hash32Const("Hearts"): pszParticleName = "unusual_hearts_bubbling"; break;
            default: pszParticleName = Vars::Visuals::Effects::MedigunCharge.Value.c_str();
            }
        }
    }

	return CALL_ORIGINAL(rcx, pszParticleName, iAttachType, pszAttachmentName);
}

// Creates a particle effect at an attachment point. Drops kart sparks during re-prediction and swaps
// projectile trails when ProjectileTrail is set.
MAKE_HOOK(CParticleProperty_Create_Point, S::CParticleProperty_Create_Point(), void*,
	void* rcx, const char* pszParticleName, ParticleAttachment_t iAttachType, int iAttachmentPoint, Vector vecOriginOffset)
{
    DEBUG_RETURN(CParticleProperty_Create_Point, rcx, pszParticleName, iAttachType, iAttachmentPoint, vecOriginOffset);

    if (pszParticleName)
    {
        switch (FNV1A::Hash32(pszParticleName))
        {
        case FNV1A::Hash32Const("kart_impact_sparks"):
            if (I::Prediction->InPrediction() && !I::Prediction->m_bFirstTimePredicted)
                return nullptr;
        }
    }

    if (FNV1A::Hash32(Vars::Visuals::Effects::ProjectileTrail.Value.c_str()) != FNV1A::Hash32Const("Default") && pszParticleName)
    {
        switch (FNV1A::Hash32(pszParticleName))
        {
        // any trails we want to replace
        case FNV1A::Hash32Const("peejar_trail_blu"):
        case FNV1A::Hash32Const("peejar_trail_red"):
        case FNV1A::Hash32Const("peejar_trail_blu_glow"):
        case FNV1A::Hash32Const("peejar_trail_red_glow"):
        case FNV1A::Hash32Const("stunballtrail_blue"):
        case FNV1A::Hash32Const("stunballtrail_red"):
        case FNV1A::Hash32Const("rockettrail"):
        case FNV1A::Hash32Const("rockettrail_airstrike"):
        case FNV1A::Hash32Const("drg_cow_rockettrail_normal_blue"):
        case FNV1A::Hash32Const("drg_cow_rockettrail_normal"):
        case FNV1A::Hash32Const("drg_cow_rockettrail_charged_blue"):
        case FNV1A::Hash32Const("drg_cow_rockettrail_charged"):
        case FNV1A::Hash32Const("rockettrail_RocketJumper"):
        case FNV1A::Hash32Const("rockettrail_underwater"):
        case FNV1A::Hash32Const("halloween_rockettrail"):
        case FNV1A::Hash32Const("eyeboss_projectile"):
        case FNV1A::Hash32Const("drg_bison_projectile"):
        case FNV1A::Hash32Const("flaregun_trail_blue"):
        case FNV1A::Hash32Const("flaregun_trail_red"):
        case FNV1A::Hash32Const("scorchshot_trail_blue"):
        case FNV1A::Hash32Const("scorchshot_trail_red"):
        case FNV1A::Hash32Const("drg_manmelter_projectile"):
        case FNV1A::Hash32Const("pipebombtrail_blue"):
        case FNV1A::Hash32Const("pipebombtrail_red"):
        case FNV1A::Hash32Const("stickybombtrail_blue"):
        case FNV1A::Hash32Const("stickybombtrail_red"):
        case FNV1A::Hash32Const("healshot_trail_blue"):
        case FNV1A::Hash32Const("healshot_trail_red"):
        case FNV1A::Hash32Const("flaming_arrow"):
        case FNV1A::Hash32Const("spell_fireball_small_trail_blue"):
        case FNV1A::Hash32Const("spell_fireball_small_trail_red"):
        {
            auto pLocal = H::Entities.GetLocal();
            if (!pLocal)
                return CALL_ORIGINAL(rcx, pszParticleName, iAttachType, iAttachmentPoint, vecOriginOffset);

            bool bValid = false;
            for (auto pEntity : H::Entities.GetGroup(EntityEnum::WorldProjectile))
            {
                auto pOwner = F::ProjSim.GetEntities(pEntity).second;
                if (bValid = pLocal == pOwner && rcx == pEntity->m_Particles())
                    break;
            }
            if (!bValid)
                return CALL_ORIGINAL(rcx, pszParticleName, iAttachType, iAttachmentPoint, vecOriginOffset);

            bool bBlue = pLocal->m_iTeamNum() == TF_TEAM_BLUE;
            switch (FNV1A::Hash32(Vars::Visuals::Effects::ProjectileTrail.Value.c_str()))
            {
            case FNV1A::Hash32Const("None"): return nullptr;
            case FNV1A::Hash32Const("Rocket"): pszParticleName = "rockettrail"; break;
            case FNV1A::Hash32Const("Critical"): pszParticleName = bBlue ? "critical_rocket_blue" : "critical_rocket_red"; break;
            case FNV1A::Hash32Const("Energy"): pszParticleName = bBlue ? "drg_cow_rockettrail_normal_blue" : "drg_cow_rockettrail_normal"; break;
            case FNV1A::Hash32Const("Charged"): pszParticleName = bBlue ? "drg_cow_rockettrail_charged_blue" : "drg_cow_rockettrail_charged"; break;
            case FNV1A::Hash32Const("Ray"): pszParticleName = "drg_manmelter_projectile"; break;
            case FNV1A::Hash32Const("Fireball"): pszParticleName = bBlue ? "spell_fireball_small_trail_blue" : "spell_fireball_small_trail_red"; break;
            case FNV1A::Hash32Const("Teleport"): pszParticleName = bBlue ? "spell_teleport_blue" : "spell_teleport_red"; break;
            case FNV1A::Hash32Const("Fire"): pszParticleName = "flamethrower"; break;
            case FNV1A::Hash32Const("Flame"): pszParticleName = "flying_flaming_arrow"; break;
            case FNV1A::Hash32Const("Sparks"): pszParticleName = bBlue ? "critical_rocket_bluesparks" : "critical_rocket_redsparks"; break;
            case FNV1A::Hash32Const("Flare"): pszParticleName = bBlue ? "flaregun_trail_blue" : "flaregun_trail_red"; break;
            case FNV1A::Hash32Const("Trail"): pszParticleName = bBlue ? "stickybombtrail_blue" : "stickybombtrail_red"; break;
            case FNV1A::Hash32Const("Health"): pszParticleName = bBlue ? "healshot_trail_blue" : "healshot_trail_red"; break;
            case FNV1A::Hash32Const("Smoke"): pszParticleName = "rockettrail_airstrike_line"; break;
            case FNV1A::Hash32Const("Bubbles"): pszParticleName = bBlue ? "pyrovision_scorchshot_trail_blue" : "pyrovision_scorchshot_trail_red"; break;
            case FNV1A::Hash32Const("Halloween"): pszParticleName = "halloween_rockettrail"; break;
            case FNV1A::Hash32Const("Monoculus"): pszParticleName = "eyeboss_projectile"; break;
            case FNV1A::Hash32Const("Sparkles"): pszParticleName = bBlue ? "burningplayer_rainbow_blue" : "burningplayer_rainbow_red"; break;
            case FNV1A::Hash32Const("Rainbow"): pszParticleName = "flamethrower_rainbow"; break;
            default: pszParticleName = Vars::Visuals::Effects::ProjectileTrail.Value.c_str();
            }
            break;
        }
        /*
        // any additional trails
        case FNV1A::Hash32Const("stunballtrail_blue_crit"):
        case FNV1A::Hash32Const("stunballtrail_red_crit"):
        case FNV1A::Hash32Const("critical_rocket_blue"):
        case FNV1A::Hash32Const("critical_rocket_red"):
        case FNV1A::Hash32Const("critical_rocket_bluesparks"):
        case FNV1A::Hash32Const("critical_rocket_redsparks"):
        case FNV1A::Hash32Const("flaregun_trail_crit_blue"):
        case FNV1A::Hash32Const("flaregun_trail_crit_red"):
        case FNV1A::Hash32Const("critical_pipe_blue"):
        case FNV1A::Hash32Const("critical_pipe_red"):
        case FNV1A::Hash32Const("critical_grenade_blue"):
        case FNV1A::Hash32Const("critical_grenade_red"):
        */
        case FNV1A::Hash32Const("rockettrail_airstrike_line"): return nullptr;
        }
    }

	return CALL_ORIGINAL(rcx, pszParticleName, iAttachType, iAttachmentPoint, vecOriginOffset);
}

// Attaches a particle control point to an entity. Null effect pointer crashes, so it's guarded.
MAKE_HOOK(CParticleProperty_AddControlPoint_Pointer, S::CParticleProperty_AddControlPoint_Pointer(), void,
    void* rcx, void* pEffect, int iPoint, CBaseEntity* pEntity, ParticleAttachment_t iAttachType, const char* pszAttachmentName, Vector vecOriginOffset)
{
    DEBUG_RETURN(CParticleProperty_AddControlPoint_Pointer, rcx, pEffect, iPoint, pEntity, iAttachType, pszAttachmentName, vecOriginOffset);

    if (!pEffect)
        return; // crash fix

    CALL_ORIGINAL(rcx, pEffect, iPoint, pEntity, iAttachType, pszAttachmentName, vecOriginOffset);
}


// Frees a material. Skipped for materials we created so they aren't unloaded.
MAKE_HOOK(CMaterial_Uncache, S::CMaterial_Uncache(), void,
	IMaterial* rcx, bool bPreserveVars)
{
	DEBUG_RETURN(CMaterial_Uncache, rcx, bPreserveVars);

	if (F::Materials.m_mMatList.contains(rcx))
		return;

	CALL_ORIGINAL(rcx, bPreserveVars);
}


// Looks up textures. Returns our flat/custom texture when WorldTexture is set.
MAKE_HOOK(IMaterialSystem_FindTexture, U::Memory.GetVirtual(I::MaterialSystem, 79), ITexture*,
	void* rcx, char const* pTextureName, const char* pTextureGroupName, bool complain, int nAdditionalCreationFlags)
{
	DEBUG_RETURN(IMaterialSystem_FindTexture, rcx, pTextureName, pTextureGroupName, complain, nAdditionalCreationFlags);

	auto pReturn = CALL_ORIGINAL(rcx, pTextureName, pTextureGroupName, complain, nAdditionalCreationFlags);

	auto uHash = FNV1A::Hash32(Vars::Visuals::World::WorldTexture.Value.c_str());
	if (uHash == FNV1A::Hash32Const("Flat"))
	{
		auto fOverrideTexture = [&]()
		{
			if (!pReturn || pReturn->IsTranslucent() || !pTextureName || !pTextureGroupName)
				return;

			std::string_view sName = pTextureName;
			std::string_view sGroup = pTextureGroupName;
			if (!sGroup.starts_with(TEXTURE_GROUP_WORLD))
				return;

			Vec3 vColor; pReturn->GetLowResColorSample(0.5f, 0.5f, &vColor.x);
			Color_t tColor = { byte(vColor.x * 255), byte(vColor.y * 255), byte(vColor.z * 255), 255 };
			pReturn = I::MaterialSystem->CreateTextureFromBits(1, 1, 1, IMAGE_FORMAT_RGBA8888, 4, &tColor.r);
		};
		fOverrideTexture();
	}

	return pReturn;
}


#define DISPCOLL_DIST_EPSILON 0.03125f

// Trace contents mask remembered between the displacement-trace hooks.
static int s_iMask = 0;
// Original triangle normal saved while it is temporarily flipped.
static std::optional<Vec3> s_vOriginal = {};
// Triangle whose normal we flipped (restored in EdgeCrossAxis).
static CDispCollTri* s_pTri = nullptr;

// Trace through displacement (terrain). Remembers the trace mask for the hooks below.
MAKE_HOOK(CM_TraceToDispTree_True, S::CM_TraceToDispTree_True(), float,
	TraceInfo_t* pTraceInfo, CDispCollTree* pDispTree, float startFrac, float endFrac)
{
	DEBUG_RETURN(CM_TraceToDispTree_True, pTraceInfo, pDispTree, startFrac, endFrac);

	s_iMask = pTraceInfo->m_contents;

	return CALL_ORIGINAL(pTraceInfo, pDispTree, startFrac, endFrac);
}

// Same as above for the non-'true' path.
MAKE_HOOK(CM_TraceToDispTree_False, S::CM_TraceToDispTree_False(), float,
	TraceInfo_t* pTraceInfo, CDispCollTree* pDispTree, float startFrac, float endFrac)
{
	DEBUG_RETURN(CM_TraceToDispTree_False, pTraceInfo, pDispTree, startFrac, endFrac);

	s_iMask = pTraceInfo->m_contents;

	return CALL_ORIGINAL(pTraceInfo, pDispTree, startFrac, endFrac);
}

// Ray vs. triangle test. Makes displacement triangles two-sided so traces behave as the server's.
MAKE_HOOK(IntersectRayWithTriangle, S::IntersectRayWithTriangle(), float,
	const Ray_t& ray, const Vector& v1, const Vector& v2, const Vector& v3, bool oneSided)
{
	if (s_iMask & CONTENTS_DISPSOLID)
		oneSided = false;

	return CALL_ORIGINAL(ray, v1, v2, v3, oneSided);
}

// Box sweep vs. displacement triangle. Temporarily flips the triangle normal to fix wrong hit results.
MAKE_HOOK(CDispCollTree_SweepAABBTriIntersect, S::CDispCollTree_SweepAABBTriIntersect(), void,
	void* rcx, const Ray_t& ray, const Vector& rayDir, int iTri, CDispCollTri* pTri, CBaseTrace* pTrace)
{
	DEBUG_RETURN(CDispCollTree_SweepAABBTriIntersect, rcx, ray, rayDir, iTri, pTri, pTrace);

	if (s_iMask & CONTENTS_DISPSOLID && pTri->m_vecNormal.Dot(ray.m_Delta) > DISPCOLL_DIST_EPSILON)
	{
		s_vOriginal = pTri->m_vecNormal, s_pTri = pTri;
		pTri->m_vecNormal = -pTri->m_vecNormal;
	}

	CALL_ORIGINAL(rcx, ray, rayDir, iTri, pTri, pTrace);

	if (s_vOriginal)
		pTri->m_vecNormal = *s_vOriginal, s_vOriginal = std::nullopt;
}

// Displacement edge test. Restores the normal we flipped above.
MAKE_HOOK(CDispCollTree_EdgeCrossAxis_0, S::CDispCollTree_EdgeCrossAxis_0(), void,
	void* rcx, const Ray_t& ray, unsigned short iPlane, CDispCollHelper* pHelper)
{
	DEBUG_RETURN(CDispCollTree_EdgeCrossAxis_0, rcx, ray, iPlane, pHelper);

	if (s_vOriginal)
		s_pTri->m_vecNormal = *s_vOriginal, s_vOriginal = std::nullopt;

	CALL_ORIGINAL(rcx, ray, iPlane, pHelper);
}

#undef DISPCOLL_DIST_EPSILON


// Every trace in the game. Optionally visualizes traces (DEBUG_TRACES).
MAKE_HOOK(IEngineTrace_TraceRay, U::Memory.GetVirtual(I::EngineTrace, 4), void,
	void* rcx, const Ray_t& ray, unsigned int fMask, ITraceFilter* pTraceFilter, trace_t* pTrace)
{
	DEBUG_RETURN(IEngineTrace_TraceRay, rcx, ray, fMask, pTraceFilter, pTrace);

	CALL_ORIGINAL(rcx, ray, fMask, pTraceFilter, pTrace);
#ifdef DEBUG_TRACES
	if (Vars::Debug::VisualizeTraces.Value)
	{
		Vec3 vStart = ray.m_Start + ray.m_StartOffset;
		Vec3 vEnd = Vars::Debug::VisualizeTraceHits.Value ? pTrace->endpos : ray.m_Delta + vStart;
		G::LineStorage.emplace_back(std::pair<Vec3, Vec3>(vStart, vEnd), I::GlobalVars->curtime + 0.015f, Color_t(0, 0, 255), bool(GetAsyncKeyState(VK_MENU) & 0x8000));
		if (!ray.m_IsRay)
		{
			G::BoxStorage.emplace_back(ray.m_Start, -ray.m_Extents, ray.m_Extents, Vec3(), I::GlobalVars->curtime + 0.015f, Color_t(0, 0, 255), Color_t(0, 0, 0, 0), bool(GetAsyncKeyState(VK_MENU) & 0x8000));
			G::BoxStorage.emplace_back(vEnd - ray.m_StartOffset, -ray.m_Extents, ray.m_Extents, Vec3(), I::GlobalVars->curtime + 0.015f, Color_t(0, 0, 255), Color_t(0, 0, 0, 0), bool(GetAsyncKeyState(VK_MENU) & 0x8000));
		}
	}
#endif
}


// physics_debug_entity !picker
// Debug-only: prints drag values of the object under the crosshair (physics_debug_entity).
MAKE_HOOK(CPhysicsObject_OutputDebugInfo, S::CPhysicsObject_OutputDebugInfo(), void,
    void* rcx)
{
    //CALL_ORIGINAL(rcx);

	/*
	auto GetVelocity = reinterpret_cast<void(__fastcall*)(void*, Vec3*, Vec3*)>(*reinterpret_cast<uintptr_t*>(rcx) + 408); // crash...
	Vec3 speed, angSpeed;
	GetVelocity(rcx, &speed, &angSpeed);
	SDK::Output("Velocity", std::format("{}, {}, {} ({})", speed.x, speed.y, speed.z, speed.Length()).c_str());
	SDK::Output("Ang Velocity", std::format("{}, {}, {} ({})", angSpeed.x, angSpeed.y, angSpeed.z, angSpeed.Length()).c_str());
	*/

	SDK::Output("Linear drag", std::format("{:.6f}, {:.6f}, {:.6f} ({})", *reinterpret_cast<float*>(uintptr_t(rcx) + 10i64 * 4), *reinterpret_cast<float*>(uintptr_t(rcx) + 11i64 * 4), *reinterpret_cast<float*>(uintptr_t(rcx) + 12i64 * 4), *reinterpret_cast<float*>(uintptr_t(rcx) + 22i64 * 4)).c_str());
	SDK::Output("Angular drag", std::format("{:.6f}, {:.6f}, {:.6f} ({})", *reinterpret_cast<float*>(uintptr_t(rcx) + 13i64 * 4), *reinterpret_cast<float*>(uintptr_t(rcx) + 14i64 * 4), *reinterpret_cast<float*>(uintptr_t(rcx) + 15i64 * 4), *reinterpret_cast<float*>(uintptr_t(rcx) + 23i64 * 4)).c_str());
}


// ====================================================================================================
// 7. AUDIO
// Sound blocking and DSP.
// ====================================================================================================

class IRecipientFilter
{
public:
	virtual			~IRecipientFilter() {}

	virtual bool	IsReliable(void) const = 0;
	virtual bool	IsInitMessage(void) const = 0;

	virtual int		GetRecipientCount(void) const = 0;
	virtual int		GetRecipientIndex(int slot) const = 0;
};

struct CSoundParameters
{
	CSoundParameters()
	{
		channel = 0; // 0
		volume = 1.0f;  // 1.0f
		pitch = 100; // 100

		pitchlow = 100;
		pitchhigh = 100;

		soundlevel = SNDLVL_NORM; // 75dB
		soundname[0] = 0;
		play_to_owner_only = false;
		count = 0;

		delay_msec = 0;
	}

	int				channel;
	float			volume;
	int				pitch;
	int				pitchlow, pitchhigh;
	soundlevel_t	soundlevel;
	// For weapon sounds...
	bool			play_to_owner_only;
	int				count;
	char 			soundname[128];
	int				delay_msec;
};

struct EmitSound_t
{
	EmitSound_t() :
		m_nChannel(0),
		m_pSoundName(0),
		m_flVolume(1.0f),
		m_SoundLevel(0),
		m_nFlags(0),
		m_nPitch(100),
		m_nSpecialDSP(0),
		m_pOrigin(0),
		m_flSoundTime(0.0f),
		m_pflSoundDuration(0),
		m_bEmitCloseCaption(true),
		m_bWarnOnMissingCloseCaption(false),
		m_bWarnOnDirectWaveReference(false),
		m_nSpeakerEntity(-1),
		m_UtlVecSoundOrigin(),
		m_hSoundScriptHandle(-1)
	{
	}

	EmitSound_t(const CSoundParameters& src);

	int m_nChannel;
	char const* m_pSoundName;
	float m_flVolume;
	int m_SoundLevel;
	int m_nFlags;
	int m_nPitch;
	int m_nSpecialDSP;
	const Vector* m_pOrigin;
	float m_flSoundTime; ///< NOT DURATION, but rather, some absolute time in the future until which this sound should be delayed
	float* m_pflSoundDuration;
	bool m_bEmitCloseCaption;
	bool m_bWarnOnMissingCloseCaption;
	bool m_bWarnOnDirectWaveReference;
	int m_nSpeakerEntity;
	mutable CUtlVector<Vector> m_UtlVecSoundOrigin;  ///< Actual sound origin(s) (can be multiple if sound routed through speaker entity(ies) )
	mutable short m_hSoundScriptHandle;
};

const static std::vector<const char*> s_vFootsteps = { "footstep", "flesh_impact_hard", "body_medium_impact_soft", "ceiling_tile_step", "glass_sheet_step", "rubber_tire_impact_soft", "plastic_box_impact_soft", "plastic_barrel_impact_soft", "cardboard_box_impact_soft", "glass_impact_soft" };
const static std::vector<const char*> s_vNoisemaker = { "items\\halloween", "items\\football_manager", "items\\japan_fundraiser", "items\\samurai\\tf_samurai_noisemaker", "items\\summer", "misc\\happy_birthday_tf", "misc\\jingle_bells" };
const static std::vector<const char*> s_vFryingPan = { "pan_" };
const static std::vector<const char*> s_vWater = { "ambient_mp3\\water\\water_splash", "slosh", "wade" };

static inline bool ShouldBlockSound(const char* pSound)
{
	if (!Vars::Misc::Sound::Block.Value || !pSound)
		return false;

	std::string sSound = pSound;
	std::transform(sSound.begin(), sSound.end(), sSound.begin(), ::tolower);
	auto fCheckSound = [&](const std::vector<const char*>& vSounds, int iFlag = -1)
	{
		if (Vars::Misc::Sound::Block.Value & iFlag)
		{
			for (auto& sNoise : vSounds)
			{
				if (sSound.find(sNoise) != std::string::npos)
					return true;
			}
		}
		return false;
	};

	if (fCheckSound(s_vFootsteps, Vars::Misc::Sound::BlockEnum::Footsteps))
		return true;

	if (fCheckSound(s_vNoisemaker, Vars::Misc::Sound::BlockEnum::Noisemaker))
		return true;

	if (fCheckSound(s_vFryingPan, Vars::Misc::Sound::BlockEnum::FryingPan))
		return true;

	if (fCheckSound(s_vWater, Vars::Misc::Sound::BlockEnum::Water))
		return true;

	return false;
}

// Game-side sound emit. Blocks sounds in our block list.
MAKE_HOOK(CSoundEmitterSystem_EmitSound, S::CSoundEmitterSystem_EmitSound(), void,
	void* rcx, IRecipientFilter& filter, int entindex, const EmitSound_t& ep)
{
	DEBUG_RETURN(CSoundEmitterSystem_EmitSound, rcx, filter, entindex, ep);

	if (ShouldBlockSound(ep.m_pSoundName))
		return;

	return CALL_ORIGINAL(rcx, filter, entindex, ep);
}

/*
MAKE_HOOK(S_StartDynamicSound, S::S_StartDynamicSound(), int,
	StartSoundParams_t& params)
{
	DEBUG_RETURN(S_StartDynamicSound, params);

	H::Entities.ManualNetwork(params);
	if (params.pSfx && ShouldBlockSound(params.pSfx->getname()))
		return 0;

	return CALL_ORIGINAL(params);
}
*/

// Engine-side sound start. Feeds entity networking for sounds and blocks listed sounds.
MAKE_HOOK(S_StartSound, S::S_StartSound(), int,
	StartSoundParams_t& params)
{
	DEBUG_RETURN(S_StartSound, params);

	if (!params.staticsound)
		H::Entities.ManualNetwork(params);
	if (params.pSfx && ShouldBlockSound(params.pSfx->getname()))
		return 0;

	return CALL_ORIGINAL(params);
}

// Entity sound emit. Bumper-car sounds are skipped during re-prediction so they don't play twice.
MAKE_HOOK(CBaseEntity_EmitSound, S::CBaseEntity_EmitSound(), void,
	void* rcx, const char* soundname, float soundtime, float* duration)
{
	DEBUG_RETURN(CBaseEntity_EmitSound, rcx, soundname, soundtime, duration);

	if (soundname)
	{
		switch (FNV1A::Hash32(soundname))
		{
		case FNV1A::Hash32Const("BumperCar.Jump"):
		case FNV1A::Hash32Const("BumperCar.JumpLand"):
		case FNV1A::Hash32Const("BumperCar.Bump"):
		case FNV1A::Hash32Const("BumperCar.BumpHard"):
			if (I::Prediction->InPrediction() && !I::Prediction->m_bFirstTimePredicted)
				return;
		}
	}

	CALL_ORIGINAL(rcx, soundname, soundtime, duration);
}


// Audio DSP (echo/reverb). Skipped when RemoveDSP is on.
MAKE_HOOK(DSP_Process, S::DSP_Process(), void,
	unsigned int idsp, int* pbfront, int* pbrear, int* pbcenter, int sampleCount)
{
	DEBUG_RETURN(DSP_Process, idsp, pbfront, pbrear, pbcenter, sampleCount);

	if (!Vars::Misc::Sound::RemoveDSP.Value)
		CALL_ORIGINAL(idsp, pbfront, pbrear, pbcenter, sampleCount);
}


// ====================================================================================================
// 8. UI, SCOREBOARD & PLAYER LIST
// Direct3D present, VGUI painting, scoreboard recoloring, privacy mode and player names.
// ====================================================================================================

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

// End of every frame. Our ImGui menu/overlays render here.
MAKE_HOOK(Direct3DDevice9_Present, U::Memory.GetVirtual(I::DirectXDevice, 17), HRESULT,
	IDirect3DDevice9* pDevice, const RECT* pSource, const RECT* pDestination, const RGNDATA* pDirtyRegion)
{
	DEBUG_RETURN(Direct3DDevice9_Present, pDevice, pSource, pDestination, pDirtyRegion);

	if (!G::Unload)
		F::Render.Render(pDevice);

	return CALL_ORIGINAL(pDevice, pSource, pDestination, pDirtyRegion);
}

// Device lost (alt-tab, resolution change): release and recreate ImGui GPU objects.
MAKE_HOOK(Direct3DDevice9_Reset, U::Memory.GetVirtual(I::DirectXDevice, 16), HRESULT,
	LPDIRECT3DDEVICE9 pDevice, D3DPRESENT_PARAMETERS* pPresentationParameters)
{
	DEBUG_RETURN(Direct3DDevice9_Reset, pDevice, pPresentationParameters);

	ImGui_ImplDX9_InvalidateDeviceObjects();
	const HRESULT Original = CALL_ORIGINAL(pDevice, pPresentationParameters);
	ImGui_ImplDX9_CreateDeviceObjects();
	return Original;
}

LONG __stdcall WndProc::Func(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if (F::Menu.m_bIsOpen)
	{
		ImGui_ImplWin32_WndProcHandler(hWnd, uMsg, wParam, lParam);

		if ((ImGui::GetIO().WantTextInput || F::Menu.m_bInKeybind) && WM_KEYFIRST <= uMsg && uMsg <= WM_KEYLAST)
		{
			I::InputSystem->ResetInputState();
			return 1;
		}

		if (WM_MOUSEFIRST <= uMsg && uMsg <= WM_MOUSELAST)
			return 1;
	}

	return CallWindowProc(Original, hWnd, uMsg, wParam, lParam);
}

// Game wants to capture the mouse. Released while our menu is open.
MAKE_HOOK(VGuiSurface_LockCursor, U::Memory.GetVirtual(I::MatSystemSurface, 62), void,
	void* rcx)
{
	DEBUG_RETURN(VGuiSurface_LockCursor, rcx);

	if (F::Menu.m_bIsOpen)
		return I::MatSystemSurface->UnlockCursor();

	CALL_ORIGINAL(rcx);
}

// Game sets the mouse cursor icon. Overridden while our menu is open.
MAKE_HOOK(VGuiSurface_SetCursor, U::Memory.GetVirtual(I::MatSystemSurface, 51), void,
	void* rcx, HCursor cursor)
{
	DEBUG_RETURN(VGuiSurface_SetCursor, rcx, cursor);

	if (F::Menu.m_bIsOpen)
	{
		switch (F::Render.Cursor)
		{
		case 0: cursor = 2; break;
		case 1: cursor = 3; break;
		case 2: cursor = 12; break;
		case 3: cursor = 11; break;
		case 4: cursor = 10; break;
		case 5: cursor = 9; break;
		case 6: cursor = 8; break;
		case 7: cursor = 14; break;
		case 8: cursor = 13; break;
		}
	}

	CALL_ORIGINAL(rcx, cursor);
}

void WndProc::Initialize()
{
	hwWindow = SDK::GetTeamFortressWindow();

	Original = reinterpret_cast<WNDPROC>(SetWindowLongPtr(hwWindow, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(Func)));
}

void WndProc::Unload()
{
	SetWindowLongPtr(hwWindow, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(Original));
}


// Paints each VGUI panel. In streamer mode hides sensitive panels.
MAKE_HOOK(IPanel_PaintTraverse, U::Memory.GetVirtual(I::Panel, 41), void,
	void* rcx, VPANEL vguiPanel, bool forceRepaint, bool allowForce)
{
	DEBUG_RETURN(IPanel_PaintTraverse, rcx, vguiPanel, forceRepaint, allowForce);

	if (!Vars::Visuals::UI::StreamerMode.Value)
		return CALL_ORIGINAL(rcx, vguiPanel, forceRepaint, allowForce);

	switch (FNV1A::Hash32(I::Panel->GetName(vguiPanel)))
	{
	case FNV1A::Hash32Const("SteamFriendsList"):
	case FNV1A::Hash32Const("avatar"):
	case FNV1A::Hash32Const("RankPanel"):
	case FNV1A::Hash32Const("ModelContainer"):
	case FNV1A::Hash32Const("ServerLabelNew"):
		return;
	}

	CALL_ORIGINAL(rcx, vguiPanel, forceRepaint, allowForce);
}


// Main VGUI paint. Hands over to our renderer at the UI stage.
MAKE_HOOK(IEngineVGui_Paint, U::Memory.GetVirtual(I::EngineVGui, 14), void,
	void* rcx, int iMode)
{
	DEBUG_RETURN(IEngineVGui_Paint, rcx, iMode);

	if (G::Unload)
		return CALL_ORIGINAL(rcx, iMode);

	if (iMode & PAINT_UIPANELS)
	{
		H::Draw.UpdateKeyStrings();
	}
	else if (iMode & PAINT_INGAMEPANELS)
	{
		if (SDK::CleanScreenshot())
		{
			F::OffscreenArrows.Prepare(nullptr);
		}
		else
		{
			H::Draw.UpdateScreenSize();
			H::Draw.UpdateW2SMatrix();

			H::Draw.Start(true);
			if (auto pLocal = H::Entities.GetLocal())
			{
				F::CameraWindow.Draw();

				F::AntiAim.Draw(pLocal);
				F::Visuals.DrawPickupTimers();
				F::ESP.Draw();
				F::OffscreenArrows.Prepare(pLocal);
				F::Aimbot.Draw(pLocal);

#ifdef DEBUG_VACCINATOR
				F::AutoHeal.Draw(pLocal);
#endif
				F::NoSpreadHitscan.Draw(pLocal);
				F::PlayerConditions.Draw(pLocal);
				F::Backtrack.Draw(pLocal);
				F::SpectatorList.Draw(pLocal);
				F::CritHack.Draw(pLocal);
				F::Ticks.Draw(pLocal);

#ifdef DEBUG_INFO
				F::Debug.Draw(pLocal);
#endif
			}
			else
			{
				F::OffscreenArrows.Prepare(nullptr);
			}
			H::Draw.End();
		}
	}

	CALL_ORIGINAL(rcx, iMode);

}


// Resolution changed: reload fonts and materials sized for the old resolution.
MAKE_HOOK(IMatSystemSurface_OnScreenSizeChanged, U::Memory.GetVirtual(I::MatSystemSurface, 111), void,
	void* rcx, int nOldWidth, int nOldHeight)
{
	DEBUG_RETURN(IMatSystemSurface_OnScreenSizeChanged, rcx, nOldWidth, nOldHeight);

	CALL_ORIGINAL(rcx, nOldWidth, nOldHeight);

	H::Fonts.Reload();
	F::Materials.ReloadMaterials();
}


enum EAvatarSize
{
	k_EAvatarSize32x32 = 0,
	k_EAvatarSize64x64 = 1,
	k_EAvatarSize184x184 = 2,
};

static int s_iScoreboardPlayerIndex;

static inline void SetScoreboardColor(int iIndex, Color_t& tColor)
{
	if (iIndex == I::EngineClient->GetLocalPlayer())
		tColor = Vars::Colors::Local.Value;
	else if (H::Entities.IsFriend(iIndex))
		tColor = F::PlayerUtils.m_vTags[F::PlayerUtils.TagToIndex(FRIEND_TAG)].m_tColor;
	else if (H::Entities.InParty(iIndex))
		tColor = F::PlayerUtils.m_vTags[F::PlayerUtils.TagToIndex(PARTY_TAG)].m_tColor;
	else if (auto pTag = F::PlayerUtils.GetSignificantTag(iIndex))
		tColor = pTag->m_tColor;
	else
		return;

	auto pResource = H::Entities.GetResource();
	if (pResource && !pResource->m_bAlive(iIndex))
		tColor = tColor.Lerp({ 127, 127, 127, tColor.a }, 0.5f);
}

// Loads a Steam avatar. Replaced by a blank one for players in privacy mode.
MAKE_HOOK(CAvatarImage_SetAvatarSteamID, S::CAvatarImage_SetAvatarSteamID(), bool,
	void* rcx, CSteamID steamIDUser, EAvatarSize avatarSize)
{
	DEBUG_RETURN(CAvatarImage_SetAvatarSteamID, rcx, steamIDUser, avatarSize);

	if (!(F::PlayerUtils.GetNameType(steamIDUser.GetAccountID()) & NameTypeEnum::Privacy))
		return CALL_ORIGINAL(rcx, steamIDUser, avatarSize);

	return CALL_ORIGINAL(rcx, CSteamID(), avatarSize);
}

// Avatar panel assignment. Blank for privacy-mode players.
MAKE_HOOK(CAvatarImagePanel_SetPlayer, S::CAvatarImagePanel_SetPlayer(), void,
	void* rcx, CSteamID steamIDForPlayer, EAvatarSize avatarSize)
{
	DEBUG_RETURN(CAvatarImagePanel_SetPlayer, rcx, steamIDForPlayer, avatarSize);

	if (!(F::PlayerUtils.GetNameType(steamIDForPlayer.GetAccountID()) & NameTypeEnum::Privacy))
		return CALL_ORIGINAL(rcx, steamIDForPlayer, avatarSize);

	CALL_ORIGINAL(rcx, CSteamID(), avatarSize);
}

// Scoreboard avatar update. Remembers the row's player index; skipped for privacy-mode players.
MAKE_HOOK(CTFClientScoreBoardDialog_UpdatePlayerAvatar, S::CTFClientScoreBoardDialog_UpdatePlayerAvatar(), void,
	void* rcx, int playerIndex, KeyValues* kv)
{
	DEBUG_RETURN(CTFClientScoreBoardDialog_UpdatePlayerAvatar, rcx, playerIndex, kv);

	s_iScoreboardPlayerIndex = playerIndex;

	if (!(F::PlayerUtils.GetNameType(playerIndex) & NameTypeEnum::Privacy))
		CALL_ORIGINAL(rcx, playerIndex, kv);
}

// Post-match avatar update. Skipped for privacy-mode players.
MAKE_HOOK(CTFMatchSummary_UpdatePlayerAvatar, S::CTFMatchSummary_UpdatePlayerAvatar(), void,
	void* rcx, int playerIndex, KeyValues* kv)
{
	DEBUG_RETURN(CTFMatchSummary_UpdatePlayerAvatar, rcx, playerIndex, kv);

	if (!(F::PlayerUtils.GetNameType(playerIndex) & NameTypeEnum::Privacy))
		CALL_ORIGINAL(rcx, playerIndex, kv);
}

// MvM scoreboard avatar. Skipped for privacy-mode players.
MAKE_HOOK(CTFHudMannVsMachineScoreboard_UpdatePlayerAvatar, S::CTFHudMannVsMachineScoreboard_UpdatePlayerAvatar(), void,
	void* rcx, int playerIndex, KeyValues* kv)
{
	DEBUG_RETURN(CTFHudMannVsMachineScoreboard_UpdatePlayerAvatar, rcx, playerIndex, kv);

	if (!(F::PlayerUtils.GetNameType(playerIndex) & NameTypeEnum::Privacy))
		CALL_ORIGINAL(rcx, playerIndex, kv);
}

// Match status avatar. Skipped for privacy-mode players.
MAKE_HOOK(CTFHudMatchStatus_UpdatePlayerAvatar, S::CTFHudMatchStatus_UpdatePlayerAvatar(), void,
	void* rcx, int playerIndex, KeyValues* kv)
{
	DEBUG_RETURN(CTFHudMatchStatus_UpdatePlayerAvatar, rcx, playerIndex, kv);

	if (!(F::PlayerUtils.GetNameType(playerIndex) & NameTypeEnum::Privacy))
		CALL_ORIGINAL(rcx, playerIndex, kv);
}

// Scoreboard row text color. Recolors by player (friend, cheater, ...).
MAKE_HOOK(SectionedListPanel_SetItemFgColor, S::SectionedListPanel_SetItemFgColor(), void,
	void* rcx, int itemID, Color_t color)
{
	DEBUG_RETURN(SectionedListPanel_SetItemFgColor, rcx, itemID, color);

	const auto dwRetAddr = uintptr_t(_ReturnAddress());
	const auto dwDesired = S::CTFClientScoreBoardDialog_UpdatePlayerList_SetItemFgColor_Call();

	if (dwDesired == dwRetAddr && Vars::Visuals::UI::ScoreboardColors.Value && !SDK::CleanScreenshot())
		SetScoreboardColor(s_iScoreboardPlayerIndex, color);

	CALL_ORIGINAL(rcx, itemID, color);
}


static int s_iTeamPanelPlayerIndex;
static void* s_pTeamStatus;

// Team of a team-status HUD panel. With RevealScoreboard every player is reported as being on our team, so
// their panel is shown; also remembers which player the panel belongs to.
MAKE_HOOK(CTFPlayerPanel_GetTeam, S::CTFPlayerPanel_GetTeam(), int,
	void* rcx)
{
	DEBUG_RETURN(CTFPlayerPanel_GetTeam, rcx);

	const auto dwRetAddr = uintptr_t(_ReturnAddress());
	const auto dwDesired = S::CTFTeamStatusPlayerPanel_Update_GetTeam_Call();

	int iReturn = CALL_ORIGINAL(rcx);

	if (auto pResource = H::Entities.GetResource(); dwRetAddr == dwDesired && pResource)
	{
		s_iTeamPanelPlayerIndex = *reinterpret_cast<int*>(uintptr_t(rcx) + 612);

		int iLocalTeam = pResource->m_iTeam(I::EngineClient->GetLocalPlayer());

		if (Vars::Visuals::UI::RevealScoreboard.Value && !SDK::CleanScreenshot())
			iReturn = iLocalTeam;
		
		if (auto pHealthBar = *reinterpret_cast<void**>(uintptr_t(rcx) + 720);
			pHealthBar && U::Memory.CallVirtual<34, bool>(pHealthBar) != (iReturn == iLocalTeam))
			*reinterpret_cast<int*>(uintptr_t(rcx) + 656) = -1;
	}

	return iReturn;
}

// Panel background color. Recolors team-status panels by player type.
MAKE_HOOK(vgui_Panel_SetBgColor, S::vgui_Panel_SetBgColor(), void,
	void* rcx, Color_t color)
{
	DEBUG_RETURN(CTFPlayerPanel_GetTeam, rcx, color);

	const auto dwRetAddr = uintptr_t(_ReturnAddress());
	const auto dwDesired = S::CTFTeamStatusPlayerPanel_Update_SetBgColor_Call();

	if (dwRetAddr == dwDesired && Vars::Visuals::UI::ScoreboardColors.Value && !SDK::CleanScreenshot())
		SetScoreboardColor(s_iTeamPanelPlayerIndex, color);

	CALL_ORIGINAL(rcx, color);
}

// Team status HUD tick. Remembers the panel for the frame hook below.
MAKE_HOOK(CTFTeamStatus_OnTick, S::CTFTeamStatus_OnTick(), void,
	void* rcx)
{
	DEBUG_RETURN(CTFTeamStatus_OnTick, rcx);

	s_pTeamStatus = rcx;

	CALL_ORIGINAL(rcx);
}

// VGUI frame. Forces the team status panel to refresh when our scoreboard color settings change.
MAKE_HOOK(CVGui_RunFrame, S::CVGui_RunFrame(), void,
	void* rcx)
{
	DEBUG_RETURN(CVGui_RunFrame, rcx);

	if (!s_pTeamStatus)
		return CALL_ORIGINAL(rcx);

	static bool bStaticMod = false;
	const bool bLastMod = bStaticMod;
	const bool bCurrMod = bStaticMod = (Vars::Visuals::UI::RevealScoreboard.Value || Vars::Visuals::UI::ScoreboardColors.Value) && !SDK::CleanScreenshot();

	if (bCurrMod != bLastMod)
		S::CTFTeamStatus_OnTick.Call<void>(s_pTeamStatus);

	CALL_ORIGINAL(rcx);
}


// Domination check while the scoreboard fills in a row. With RevealScoreboard we rewrite the return address
// so the scoreboard always continues into its domination branch.
MAKE_HOOK(CTFPlayerShared_IsPlayerDominated, S::CTFPlayerShared_IsPlayerDominated(), bool,
	void* rcx, int index)
{
	DEBUG_RETURN(CTFPlayerShared_IsPlayerDominated, rcx, index);

	const auto dwRetAddr = uintptr_t(_ReturnAddress());
	const auto dwDesired = S::CTFClientScoreBoardDialog_UpdatePlayerList_IsPlayerDominated_Call();
	const auto dwJump = S::CTFClientScoreBoardDialog_UpdatePlayerList_Jump();

	bool bReturn = CALL_ORIGINAL(rcx, index);

	if (dwRetAddr == dwDesired && Vars::Visuals::UI::RevealScoreboard.Value && !SDK::CleanScreenshot() && !bReturn)
		*static_cast<uintptr_t*>(_AddressOfReturnAddress()) = dwJump;

	return bReturn;
}

// KeyValues write. When the scoreboard sets the 'nemesis' key we redirect the return the same way as above,
// so domination info is shown for everyone.
MAKE_HOOK(KeyValues_SetInt, S::KeyValues_SetInt(), void,
	void* rcx, const char* keyName, int value)
{
	DEBUG_RETURN(KeyValues_SetInt, rcx, keyName, value);

	const auto dwRetAddr = uintptr_t(_ReturnAddress());
	const auto dwDesired = S::CTFClientScoreBoardDialog_UpdatePlayerList_SetInt_Call();
	const auto dwJump = S::CTFClientScoreBoardDialog_UpdatePlayerList_Jump();

	CALL_ORIGINAL(rcx, keyName, value);

	if (dwRetAddr == dwDesired && Vars::Visuals::UI::RevealScoreboard.Value && !SDK::CleanScreenshot() && keyName && FNV1A::Hash32(keyName) == FNV1A::Hash32Const("nemesis"))
		*static_cast<uintptr_t*>(_AddressOfReturnAddress()) = dwJump;
}

// Scoreboard refresh check. Forces a refresh when our reveal/color settings change.
MAKE_HOOK(CClientScoreBoardDialog_NeedsUpdate, S::CClientScoreBoardDialog_NeedsUpdate(), bool,
	void* rcx)
{
	DEBUG_RETURN(CClientScoreBoardDialog_NeedsUpdate, rcx);

	static bool bStaticMod = false;
	const bool bLastMod = bStaticMod;
	const bool bCurrMod = bStaticMod = (Vars::Visuals::UI::RevealScoreboard.Value || Vars::Visuals::UI::ScoreboardColors.Value) && !SDK::CleanScreenshot();

	if (bCurrMod != bLastMod)
		return true;

	return CALL_ORIGINAL(rcx);
}


static int s_iMenuPlayerIndex;
static uint32_t s_uAccountID;
static const char* s_sPlayerName;

// Bot check. At the right-click menu call site we record the clicked player index.
MAKE_HOOK(CPlayerResource_IsFakePlayer, S::CPlayerResource_IsFakePlayer(), bool,
	void* rcx, int index)
{
	DEBUG_RETURN(CPlayerResource_IsFakePlayer, rcx, index);

	const auto dwRetAddr = uintptr_t(_ReturnAddress());
	const auto dwDesired = S::CTFClientScoreBoardDialog_OnScoreBoardMouseRightRelease_IsFakePlayer_Call();

	if (dwRetAddr == dwDesired && Vars::Visuals::UI::ScoreboardUtility.Value)
		s_iMenuPlayerIndex = index;

	return CALL_ORIGINAL(rcx, index);
}

// Builds scoreboard right-click menu. Adds our utility entries.
MAKE_HOOK(VGuiMenuBuilder_AddMenuItem, S::VGuiMenuBuilder_AddMenuItem(), void*,
	void* rcx, const char* pszButtonText, const char* pszCommand, const char* pszCategoryName)
{
	DEBUG_RETURN(VGuiMenuBuilder_AddMenuItem, rcx, pszButtonText, pszCommand, pszCategoryName);

	const auto dwRetAddr = uintptr_t(_ReturnAddress());
	const auto dwDesired1 = S::CTFClientScoreBoardDialog_OnScoreBoardMouseRightRelease_AddMenuItem_CallProfile();
	const auto dwDesired2 = S::CTFClientScoreBoardDialog_OnScoreBoardMouseRightRelease_AddMenuItem_CallSpectate();

	if (dwRetAddr == dwDesired1 && Vars::Visuals::UI::ScoreboardUtility.Value)
	{
		if (auto pResource = H::Entities.GetResource(); pResource && pResource->m_bValid(s_iMenuPlayerIndex))
		{
			auto pReturn = CALL_ORIGINAL(rcx, pszButtonText, pszCommand, pszCategoryName);

			s_uAccountID = pResource->m_iAccountID(s_iMenuPlayerIndex);
			s_sPlayerName = pResource->GetName(s_iMenuPlayerIndex);

			CALL_ORIGINAL(rcx, "History", "history", "profile");
			CALL_ORIGINAL(rcx, I::EngineClient->GetPlayerForUserID(F::Spectate.GetTarget(true)) == s_iMenuPlayerIndex ? "Unspectate" : "Spectate", "specplayer", "profile");

			CALL_ORIGINAL(rcx, std::format("Tags for {}", s_sPlayerName).c_str(), "listtags", "tags");
			for (auto it = F::PlayerUtils.m_vTags.begin(); it != F::PlayerUtils.m_vTags.end(); it++)
			{
				int iID = std::distance(F::PlayerUtils.m_vTags.begin(), it);
				auto& tTag = *it;
				if (!tTag.m_bAssignable)
					continue;

				bool bHasTag = F::PlayerUtils.HasTag(s_uAccountID, iID);
				CALL_ORIGINAL(rcx, std::format("{} {}", bHasTag ? "Remove" : "Add", tTag.m_sName).c_str(), std::format("modifytag{}", iID).c_str(), "tags");
			}

			return pReturn;
		}
	}

	if (dwRetAddr == dwDesired2 && Vars::Visuals::UI::ScoreboardUtility.Value)
		return nullptr;

	return CALL_ORIGINAL(rcx, pszButtonText, pszCommand, pszCategoryName);
}

// Handles menu clicks. Runs our added commands.
MAKE_HOOK(CTFClientScoreBoardDialog_OnCommand, S::CTFClientScoreBoardDialog_OnCommand(), void,
	void* rcx, const char* command)
{
	DEBUG_RETURN(CTFClientScoreBoardDialog_OnCommand, rcx, command);

	if (!Vars::Visuals::UI::ScoreboardUtility.Value || !command)
		return CALL_ORIGINAL(rcx, command);

	auto uHash = FNV1A::Hash32(command);
	switch (uHash)
	{
	case FNV1A::Hash32Const("history"):
		I::SteamFriends->ActivateGameOverlayToWebPage(std::format("https://steamhistory.net/id/{}", CSteamID(s_uAccountID, k_EUniversePublic, k_EAccountTypeIndividual).ConvertToUint64()).c_str());
		break;
	case FNV1A::Hash32Const("listtags"):
		F::Output.TagsOnJoin(s_sPlayerName, s_uAccountID);
		break;
	case FNV1A::Hash32Const("specplayer"):
		if (auto pResource = H::Entities.GetResource(); pResource && Vars::Visuals::UI::ScoreboardUtility.Value)
		{
			F::Spectate.SetTarget(pResource->m_iUserID(s_iMenuPlayerIndex));
			break;
		}
		[[fallthrough]];
	default:
		if (strstr(command, "modifytag"))
		{
			try
			{
				std::string sTag = command;
				sTag = sTag.replace(0, strlen("modifytag"), "");
				int iID = std::stoi(sTag);
				if (!F::PlayerUtils.HasTag(s_uAccountID, iID))
					F::PlayerUtils.AddTag(s_uAccountID, iID, true, s_sPlayerName);
				else
					F::PlayerUtils.RemoveTag(s_uAccountID, iID, true, s_sPlayerName);
			}
			catch (...) {}
		}
		CALL_ORIGINAL(rcx, command);
	}
}


// Scoreboard level badge. Local/friend/party members are drawn as level 1; for everyone else the real level
// (from H::Entities) is shown.
MAKE_HOOK(CTFBadgePanel_SetupBadge, S::CTFBadgePanel_SetupBadge(), void,
	void* rcx, const IMatchGroupDescription* pMatchDesc, /*const*/ LevelInfo_t& levelInfo, const CSteamID& steamID)
{
	DEBUG_RETURN(CTFBadgePanel_SetupBadge, rcx, pMatchDesc, levelInfo, steamID);

	int nOldLevelNum = levelInfo.m_nLevelNum;

	switch (F::PlayerUtils.GetNameType(steamID.GetAccountID()))
	{	// probably only need to worry about local, friends, a/o party
	case NameTypeEnum::Local:
	case NameTypeEnum::Friend:
	case NameTypeEnum::Party:
		levelInfo.m_nLevelNum = 1;
		CALL_ORIGINAL(rcx, pMatchDesc, levelInfo, steamID);
		break;
	default:
		if (int iLevel = H::Entities.GetLevel(steamID.GetAccountID()); iLevel > 0)
			levelInfo.m_nLevelNum = iLevel;
		CALL_ORIGINAL(rcx, pMatchDesc, levelInfo, steamID);
	}

	levelInfo.m_nLevelNum = nOldLevelNum;
}


// Colors chat lines. Colors player names by their tag.
MAKE_HOOK(CBaseHudChatLine_InsertAndColorizeText, S::CBaseHudChatLine_InsertAndColorizeText(), void,
	void* rcx, wchar_t* buf, int clientIndex)
{
	DEBUG_RETURN(CBaseHudChatLine_InsertAndColorizeText, rcx, buf, clientIndex);

	auto pResource = H::Entities.GetResource();
	if (!pResource || !pResource->IsValid(clientIndex))
		return CALL_ORIGINAL(rcx, buf, clientIndex);

	std::string sMessage = SDK::ConvertWideToUTF8(buf);
	const char* sName = pResource->GetName(clientIndex);
	auto iFind = sMessage.find(sName);

	int iType;
	if (const char* sReplace = F::PlayerUtils.GetPlayerName(clientIndex, nullptr, &iType))
	{
		if (iFind != std::string::npos)
			sMessage = sMessage.replace(std::max(int(iFind) - 1, 0), strlen(sName) + 1, std::format("\x3{}\x1", sReplace));
		sName = sReplace;
	}

	if (Vars::Visuals::UI::ChatTags.Value && !(iType & NameTypeEnum::Privacy))
	{
		std::string sTag, cColor;
		if (Vars::Visuals::UI::ChatTags.Value & Vars::Visuals::UI::ChatTagsEnum::Local && clientIndex == I::EngineClient->GetLocalPlayer())
			sTag = "You", cColor = Vars::Colors::Local.Value.ToHexA();
		else if (Vars::Visuals::UI::ChatTags.Value & Vars::Visuals::UI::ChatTagsEnum::Friends && H::Entities.IsFriend(clientIndex))
			sTag = "Friend", cColor = F::PlayerUtils.m_vTags[F::PlayerUtils.TagToIndex(FRIEND_TAG)].m_tColor.ToHexA();
		else if (Vars::Visuals::UI::ChatTags.Value & Vars::Visuals::UI::ChatTagsEnum::Party && H::Entities.InParty(clientIndex))
			sTag = "Party", cColor = F::PlayerUtils.m_vTags[F::PlayerUtils.TagToIndex(PARTY_TAG)].m_tColor.ToHexA();
		else if (Vars::Visuals::UI::ChatTags.Value & Vars::Visuals::UI::ChatTagsEnum::Assigned)
		{
			if (auto pTag = F::PlayerUtils.GetSignificantTag(clientIndex, 0))
				sTag = pTag->m_sName, cColor = pTag->m_tColor.ToHexA();
		}

		if (!sTag.empty())
		{
			if (iFind != std::string::npos && iType == NameTypeEnum::None)
				sMessage = sMessage.replace(std::max(int(iFind) - 1, 0), strlen(sName) + 1, std::format("\x3{}\x1", sName));
			sMessage.insert(0, std::format("{}[{}] ", cColor, sTag));
		}
	}

	if (Vars::Visuals::UI::StreamerMode.Value)
	{
		std::vector<std::pair<std::string, std::string>> vReplace;
		for (int n = 1; n <= I::EngineClient->GetMaxClients(); n++)
		{
			if (!pResource->m_bValid(n) || !pResource->m_bConnected(n))
				continue;

			int iType; const char* sReplace = F::PlayerUtils.GetPlayerName(n, nullptr, &iType);
			if (!sReplace || !(iType & NameTypeEnum::Privacy))
				continue;

			vReplace.emplace_back(pResource->GetName(n), sReplace);
		}
		for (auto& [sFind, sReplace] : vReplace)
		{
			{
				std::string sReplace2 = sReplace;
				std::transform(sFind.begin(), sFind.end(), sFind.begin(), ::tolower);
				std::transform(sReplace2.begin(), sReplace2.end(), sReplace2.begin(), ::tolower);
				if (FNV1A::Hash32(sFind.c_str()) == FNV1A::Hash32(sReplace2.c_str()))
					continue;
			}

			size_t iPos = 0;
			while (true)
			{
				std::string sMessage2 = sMessage;
				std::transform(sMessage2.begin(), sMessage2.end(), sMessage2.begin(), ::tolower);

				auto iFind = sMessage2.find(sFind, iPos);
				if (iFind == std::string::npos)
					break;

				iPos = iFind + sReplace.length();
				sMessage = sMessage.replace(iFind, sFind.length(), sReplace);
			}
		}
	}

	CALL_ORIGINAL(rcx, const_cast<wchar_t*>(SDK::ConvertUtf8ToWide(sMessage).c_str()), clientIndex);
}


// Player name lookup. Returns custom aliases/tags from PlayerUtils.
MAKE_HOOK(CPlayerResource_GetPlayerName, S::CPlayerResource_GetPlayerName(), const char*,
	void* rcx, int iIndex)
{
	DEBUG_RETURN(CPlayerResource_GetPlayerName, rcx, iIndex);

	return F::PlayerUtils.GetPlayerName(iIndex, CALL_ORIGINAL(rcx, iIndex));
}


// Steam name lookup. Hidden in streamer mode.
MAKE_HOOK(ISteamFriends_GetFriendPersonaName, U::Memory.GetVirtual(I::SteamFriends, 7), const char*,
	void* rcx, CSteamID steamIDFriend)
{
	DEBUG_RETURN(ISteamFriends_GetFriendPersonaName, rcx, steamIDFriend);

	const auto dwRetAddr = uintptr_t(_ReturnAddress());
	const auto dwDesired = S::GetPlayerNameForSteamID_GetFriendPersonaName_Call();

	if (dwRetAddr == dwDesired && Vars::Visuals::UI::StreamerMode.Value)
	{
		switch (F::PlayerUtils.GetNameType(steamIDFriend.GetAccountID()))
		{
		case NameTypeEnum::Local: return LOCAL;
		case NameTypeEnum::Friend: return FRIEND;
		case NameTypeEnum::Party: return PARTY;
		}
	}

	return CALL_ORIGINAL(rcx, steamIDFriend);
}


// Friend check. True for MvM inspect so you can inspect anyone.
MAKE_HOOK(ClientModeTFNormal_BIsFriendOrPartyMember, S::ClientModeTFNormal_BIsFriendOrPartyMember(), bool,
	void* rcx, CBaseEntity* pEntity)
{
	DEBUG_RETURN(ClientModeTFNormal_BIsFriendOrPartyMember, rcx, pEntity);

	const auto dwRetAddr = uintptr_t(_ReturnAddress());
	const auto dwDesired = S::CHudInspectPanel_UserCmd_InspectTarget_BIsFriendOrPartyMember_Call();

	if (dwRetAddr == dwDesired && Vars::Misc::MannVsMachine::AllowInspect.Value)
		return true;

	return CALL_ORIGINAL(rcx, pEntity);
}


// ====================================================================================================
// 9. MATCHMAKING, INVENTORY & MISC
// Queue handling, item/loadout unlocks and small engine toggles.
// ====================================================================================================

#define JOIN_TIME (10.0)
#define FULL_TIME (180.0 - JOIN_TIME)

static std::unordered_map<void*, double> s_mLastAutoJoinTime = {};

// Match-found popup timer. Extends the accept window when ExtendQueue is on.
MAKE_HOOK(CMatchInviteNotification_OnTick, S::CMatchInviteNotification_OnTick(), void,
	void* rcx)
{
	DEBUG_RETURN(CMatchInviteNotification_OnTick, rcx);

	if (Vars::Misc::Queueing::ExtendQueue.Value)
	{
		auto dFloatTime = SDK::PlatFloatTime();
		auto& dAutoJoinTime = *reinterpret_cast<double*>(uintptr_t(rcx) + 648);
		auto& dLastAutoJoinTime = s_mLastAutoJoinTime[rcx];
		double dExtend = dAutoJoinTime != dLastAutoJoinTime ? FULL_TIME : 0.0;
		dLastAutoJoinTime = dAutoJoinTime = std::max(dAutoJoinTime + dExtend, dFloatTime + 1.0);

		for (auto& [pMatchInviteNotification, dLastAutoJoinTime] : s_mLastAutoJoinTime)
		{
			if (dFloatTime > dLastAutoJoinTime)
				s_mLastAutoJoinTime.erase(pMatchInviteNotification);
		}
	}

	CALL_ORIGINAL(rcx);
}

#undef JOIN_TIME
#undef FULL_TIME


// we could maybe use tf_datacenter_ping_interval?

static void PopIdName(SteamNetworkingPOPID popID, char* out)
{
	out[0] = static_cast<char>(popID >> 16);
	out[1] = static_cast<char>(popID >> 8);
	out[2] = static_cast<char>(popID);
	out[3] = static_cast<char>(popID >> 24);
	out[4] = 0;
}

static inline int GetDatacenter(uint32_t uHash)
{
	switch (uHash)
	{
	case FNV1A::Hash32Const("atl"): return Vars::Misc::Queueing::ForceRegionsEnum::ATL;
	case FNV1A::Hash32Const("ord"): return Vars::Misc::Queueing::ForceRegionsEnum::ORD;
	case FNV1A::Hash32Const("dfw"): return Vars::Misc::Queueing::ForceRegionsEnum::DFW;
	case FNV1A::Hash32Const("lax"): return Vars::Misc::Queueing::ForceRegionsEnum::LAX;
	case FNV1A::Hash32Const("sea"):
	case FNV1A::Hash32Const("eat"): return Vars::Misc::Queueing::ForceRegionsEnum::SEA;
	case FNV1A::Hash32Const("iad"): return Vars::Misc::Queueing::ForceRegionsEnum::IAD;
	case FNV1A::Hash32Const("ams"):
	case FNV1A::Hash32Const("ams4"): return Vars::Misc::Queueing::ForceRegionsEnum::AMS;
	case FNV1A::Hash32Const("fsn"): return Vars::Misc::Queueing::ForceRegionsEnum::FSN;
	case FNV1A::Hash32Const("fra"): return Vars::Misc::Queueing::ForceRegionsEnum::FRA;
	case FNV1A::Hash32Const("hel"): return Vars::Misc::Queueing::ForceRegionsEnum::HEL;
	case FNV1A::Hash32Const("lhr"): return Vars::Misc::Queueing::ForceRegionsEnum::LHR;
	case FNV1A::Hash32Const("mad"): return Vars::Misc::Queueing::ForceRegionsEnum::MAD;
	case FNV1A::Hash32Const("par"): return Vars::Misc::Queueing::ForceRegionsEnum::PAR;
	case FNV1A::Hash32Const("sto"):
	case FNV1A::Hash32Const("sto2"): return Vars::Misc::Queueing::ForceRegionsEnum::STO;
	case FNV1A::Hash32Const("vie"): return Vars::Misc::Queueing::ForceRegionsEnum::VIE;
	case FNV1A::Hash32Const("waw"): return Vars::Misc::Queueing::ForceRegionsEnum::WAW;
	case FNV1A::Hash32Const("eze"): return Vars::Misc::Queueing::ForceRegionsEnum::EZE;
	case FNV1A::Hash32Const("lim"): return Vars::Misc::Queueing::ForceRegionsEnum::LIM;
	case FNV1A::Hash32Const("scl"): return Vars::Misc::Queueing::ForceRegionsEnum::SCL;
	case FNV1A::Hash32Const("gru"): return Vars::Misc::Queueing::ForceRegionsEnum::GRU;
	case FNV1A::Hash32Const("maa2"): return Vars::Misc::Queueing::ForceRegionsEnum::MAA;
	case FNV1A::Hash32Const("dxb"): return Vars::Misc::Queueing::ForceRegionsEnum::DXB;
	case FNV1A::Hash32Const("hkg"): return Vars::Misc::Queueing::ForceRegionsEnum::HKG;
	case FNV1A::Hash32Const("bom2"): return Vars::Misc::Queueing::ForceRegionsEnum::BOM;
	case FNV1A::Hash32Const("seo"): return Vars::Misc::Queueing::ForceRegionsEnum::SEO;
	case FNV1A::Hash32Const("sgp"): return Vars::Misc::Queueing::ForceRegionsEnum::SGP;
	case FNV1A::Hash32Const("tyo"): return Vars::Misc::Queueing::ForceRegionsEnum::TYO;
	case FNV1A::Hash32Const("syd"): return Vars::Misc::Queueing::ForceRegionsEnum::SYD;
	case FNV1A::Hash32Const("jnb"): return Vars::Misc::Queueing::ForceRegionsEnum::JNB;
	}
	return 0;
}

// Ping per datacenter. Fakes bad ping for regions you don't want (ForceRegions).
MAKE_HOOK(ISteamNetworkingUtils_GetPingToDataCenter, U::Memory.GetVirtual(I::SteamNetworkingUtils, 8), int,
	void* rcx, SteamNetworkingPOPID popID, SteamNetworkingPOPID* pViaRelayPoP)
{
	DEBUG_RETURN(ISteamNetworkingUtils_GetPingToDataCenter, rcx, popID, pViaRelayPoP);

	int iReturn = CALL_ORIGINAL(rcx, popID, pViaRelayPoP);
	if (!Vars::Misc::Queueing::ForceRegions.Value || iReturn < 0)
		return iReturn;

	char sPopID[5];
	PopIdName(popID, sPopID);
	if (auto uDatacenter = GetDatacenter(FNV1A::Hash32(sPopID)))
		return Vars::Misc::Queueing::ForceRegions.Value & uDatacenter ? 1 : 1000;

	return iReturn;
}

// Queue request. Refreshes data center pings first so region forcing applies.
MAKE_HOOK(CTFPartyClient_RequestQueueForMatch, S::CTFPartyClient_RequestQueueForMatch(), void,
	void* rcx, int eMatchGroup)
{
	DEBUG_RETURN(CTFPartyClient_RequestQueueForMatch, rcx, eMatchGroup);

	I::TFGCClientSystem->SetPendingPingRefresh(true);
	I::TFGCClientSystem->PingThink();

	CALL_ORIGINAL(rcx, eMatchGroup);
}


// Lobby assignment. Clears the non-premium flag for the F2P chat bypass.
MAKE_HOOK(CTFGCClientSystem_UpdateAssignedLobby, S::CTFGCClientSystem_UpdateAssignedLobby(), bool,
	void* rcx)
{
	DEBUG_RETURN(CTFGCClientSystem_UpdateAssignedLobby, rcx);

	bool bReturn = CALL_ORIGINAL(rcx);

	if (rcx && Vars::Misc::Game::F2PChatBypass.Value)
		I::TFGCClientSystem->SetNonPremiumAccount(false);

	return bReturn;
}


// Backpack capacity. Returns 4000 with BackpackExpander.
MAKE_HOOK(CTFPlayerInventory_GetMaxItemCount, S::CTFPlayerInventory_GetMaxItemCount(), int,
	void* rcx)
{
	DEBUG_RETURN(CTFPlayerInventory_GetMaxItemCount, rcx);

	if (Vars::Misc::Exploits::BackpackExpander.Value)
		return 4000;

	return CALL_ORIGINAL(rcx);
}


// Loadout validation. Skipped when EquipRegionUnlock is on.
MAKE_HOOK(CTFPlayerInventory_VerifyChangedLoadoutsAreValid, S::CTFPlayerInventory_VerifyChangedLoadoutsAreValid(), void,
	void* rcx)
{
	DEBUG_RETURN(CTFPlayerInventory_VerifyChangedLoadoutsAreValid, rcx);

	if (!Vars::Misc::Exploits::EquipRegionUnlock.Value)
		CALL_ORIGINAL(rcx);
}

// Equip-region conflicts between cosmetics. Zero means no conflicts.
MAKE_HOOK(GenerateEquipRegionConflictMask, S::GenerateEquipRegionConflictMask(), uint32_t,
	int iClass, int iUpToSlot, int iIgnoreSlot)
{
	DEBUG_RETURN(CTFPlayerInventory_VerifyChangedLoadoutsAreValid, iClass, iUpToSlot, iIgnoreSlot);

	if (Vars::Misc::Exploits::EquipRegionUnlock.Value)
		return 0;

	return CALL_ORIGINAL(iClass, iUpToSlot, iIgnoreSlot);
}

// Loadout item lookup. Returns none at the cosmetic UI call site so conflicts never block equips.
MAKE_HOOK(CTFInventoryManager_GetItemInLoadoutForClass, S::CTFInventoryManager_GetItemInLoadoutForClass(), void*,
	void* rcx, int iClass, int iSlot, CSteamID* pID)
{
	DEBUG_RETURN(CTFPlayerInventory_VerifyChangedLoadoutsAreValid, rcx, iClass, iSlot, pID);

	const auto dwRetAddr = uintptr_t(_ReturnAddress());
	const auto dwDesired = S::CEquipSlotItemSelectionPanel_UpdateModelPanelsForSelection_GetItemInLoadoutForClass_Call();

	if (dwRetAddr == dwDesired && Vars::Misc::Exploits::EquipRegionUnlock.Value)
		return nullptr;

	return CALL_ORIGINAL(rcx, iClass, iSlot, pID);
}


// New-items popup. Auto-accepts drops when AcceptItemDrops is on.
MAKE_HOOK(CInventoryManager_ShowItemsPickedUp, S::CInventoryManager_ShowItemsPickedUp(), bool,
	void* rcx, bool bForce, bool bReturnToGame, bool bNoPanel)
{
	DEBUG_RETURN(CInventoryManager_ShowItemsPickedUp, rcx, bForce, bReturnToGame, bNoPanel);

	if (Vars::Misc::Automation::AcceptItemDrops.Value)
	{
		CALL_ORIGINAL(rcx, true, true, true);
		return false;
	}

	return CALL_ORIGINAL(rcx, bForce, bReturnToGame, bNoPanel);
}


// Adds a notification. Auto-accepts item-drop notifications.
MAKE_HOOK(NotificationQueue_Add, S::NotificationQueue_Add(), int,
	CEconNotification* pNotification)
{
	DEBUG_RETURN(NotificationQueue_Add, pNotification);

	if (Vars::Misc::Automation::AcceptItemDrops.Value && FNV1A::Hash32(pNotification->m_pText) == FNV1A::Hash32Const("TF_HasNewItems"))
	{
		pNotification->Accept();
		pNotification->Trigger();
		pNotification->UpdateTick();
		pNotification->MarkForDeletion();
		return 0;
	}

	return CALL_ORIGINAL(pNotification);
}


// Returns whether achievements are enabled. Disabled during demos.
MAKE_HOOK(CAchievementMgr_CheckAchievementsEnabled, S::CAchievementMgr_CheckAchievementsEnabled(), bool,
	void* rcx)
{
	DEBUG_RETURN(CAchievementMgr_CheckAchievementsEnabled, rcx);

	return !I::EngineClient->IsPlayingDemo();
}

