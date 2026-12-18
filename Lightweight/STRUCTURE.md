# Project structure

Lightweight keeps the same behaviour while organising the code around **few, well-labelled files** instead of hundreds of tiny ones.

```
src/
  pch.h / pch.cpp                precompiled header (force-included, see below)
  DllMain.cpp                    entry point
  Core/                          startup / shutdown
  Hooks/HookList.cpp             EVERY game hook, in 9 themed sections
  Utils/
    Signatures/SignatureList.inl EVERY byte-pattern signature (one line each)
    Signatures/Signatures.h/.cpp loader for the list above
    Hooks/ Memory/ NetVars/ ...  low-level helpers
  SDK/
    Definitions.h                the whole game SDK (classes, interfaces, utilities) in one header
    Definitions.cpp              implementations for those classes
    Valve.cpp                    ported Valve library code (MD5, CRC, bitbuf, CUtlBuffer, ...)
    Steam/                       vendor Steamworks headers (untouched)
    SDK.h  Vars.h  Globals.h     the umbrella include, config variables, globals
    Helpers/                     small game-facing helpers (draw, traces, entity cache, ...)
  Features/                      aimbot, visuals, tickbase, menu, ...
    CommandManager/              picks the command number (crit seed, pill spin, ...) - see below
include/                         third-party code (ImGui, MinHook, FreeType)
```

## Where do I add...
| I want to... | Do this |
|---|---|
| a new signature | add one line to `Utils/Signatures/SignatureList.inl`: `SIG(Name, "client.dll", "48 89 ? ...")`, use it as `S::Name()` |
| a new hook | add a `MAKE_HOOK(...)` to the matching section of `Hooks/HookList.cpp` (plus its signature above) |
| a game class / netvar | find its banner in `SDK/Definitions.h` (the table of contents at the top has line numbers) |
| a new feature | create `Features/<Name>/<Name>.h/.cpp`, add both to the `.vcxproj` |

## Why one big header / one hook file?
* **Build speed**: the compiler used to re-read the SDK (~2 MB of headers) in every one of ~70 files. `pch.h` makes it read it once.
* **Navigation**: every former file is a banner section (`//  Main/CBaseEntity.h`), so Ctrl+F finds it just as fast as a file name.
* **No behaviour change**: `Definitions.h` was produced by flattening the headers in the exact order the preprocessor used to visit them, and the hook bodies are unchanged.

## Precompiled header rules
`pch.h` is force-included by the project (no `#include "pch.h"` needed in `.cpp` files). It holds the third-party headers from `include/` (ImGui, MinHook - we never edit them) plus `SDK.h`. Keep it to things nearly every file needs **and** that rarely change. Files that need to control include order (`NetVars.cpp`, `DllMain.cpp`, ...) and the third-party sources are marked *PrecompiledHeader = NotUsing* in the `.vcxproj`.

## Known gotchas
* `pch.h` include order matters: `TextEditor.h` uses `std::min`/`std::max` unparenthesised, so it must come before anything that pulls in `<windows.h>` (which defines `min`/`max` macros).* `<Windows.h>` defines `GetProp` as a macro, which renames `RecvTable::GetProp`. `NetVars.cpp` pulls Windows in first and `#undef`s it before the SDK header - keep that order if you touch it.

## Command manager
A usercmd's command number decides its crit roll and its projectile random stream, so several features want to steer it.
`Features/CommandManager` lets each one register a *constraint* (priority + "does this number work for me?") and returns the
number that satisfies the most important ones; when not everything fits, the lowest-priority consumer gives way.
Current consumers: crits (`CritHack`) and *No pill rotation* (`NoSpreadProjectile`, a Grenade Launcher pill launches without spin).
To add one: `F::CommandManager.Add(priority, fnAllows, &ctx)` before `Resolve()` - see `CCritHack::PickCommand`.
