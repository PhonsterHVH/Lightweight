# Roadmap / handoff notes

## Done
* Structure: hooks in `Hooks/HookList.cpp`, signatures in `Utils/Signatures/SignatureList.inl`, SDK in `SDK/Definitions.h`, PCH (`pch.h`, includes the `include/` libraries).
* Signatures synced: Unibox (6 patterns), then Issac's fork (8 patterns, newest snapshot, Dec 16).
* **Command manager** with a consumer priority list, **No pill rotation** (Aimbot > General, "No pill rotation"; priority vs crits is in the debug popup).
  Verified: unit-tested resolver + compile comparison against the original (0 new errors). Not yet tested in-game.

## Decided: not porting from Issac's fork
Movesim, doubletap and the bind list stay as they are (only his signatures were taken).

## Remaining ports (scoped, not started)
### Yoru - nospread (`tf2/features/nospread.cpp` ~2000 lines, `.hpp` 185)
* Seed phase tracker (`empty/acquiring/tracking/uncertain`) fed by player-perf records, with candidate seeds + kernel weights,
  drift estimation, a packet-ack ring and a per-seed spread table; exposes `build_seed_scores()` and roll placement
  (`axis_roll`, `free_rolls`, `nearest_free_roll`) for the ragebot.
* Ours: `NoSpreadHitscan` (~225 lines, sync offset average/interval) + `NoSpreadProjectile`.
* Plan: replace the hitscan sync with the tracker, expose seed scores as another `CommandManager` consumer, and let `AimbotHitscan` use the roll helpers.

### Rijin (`cheats/tf2_win64`) - HvH
| Rijin | Lines | Ours | Lines | Notes |
|---|---|---|---|---|
| `features/antiaim.cpp` | 1107 | `PacketManip/AntiAim` | 264 | |
| `features/fakelag.cpp` | 454 | `PacketManip/FakeLag` | 108 | uses anti-backtrack choke, peek fakelag, headshot-threat classes |
| `features/packet_manager.cpp` | 26 | `PacketManip.cpp` | 19 | max choke = 3 while doubletap is charged, else 22; no choking while taunting / not synced |
| `features/lag_compensation.cpp` | - | `Backtrack` | - | smart scaling instead of a manual slider |
| `features/raytrace_aimbot.cpp` + `aimbot_filters.cpp` | 747 + 364 | `AimbotHitscan` | - | |
| `features/resolver.cpp` | 1197 | `Resolver` | - | |
Rijin symbols to map: `double_tap->has_any_charged_ticks()`, `fake_latency->is_synced()`, `lag_compensation->get_data(player)`, `global->current_cmd`.
Fake duck lives outside these files - locate it first.
