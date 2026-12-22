# samp-re

The SA-MP 0.3.7-R3-1 client (`samp.dll`) rebuilt in modern C++ (C++23, MSVC) from the original binary. It behaves like the original,
speaks the same protocol and keeps the original's bugs: nothing is fixed or added on purpose.

The same sources build in two ways:

| Target | Output | What it is |
|---|---|---|
| `samp-re` | `samp-re.asi` | A plugin that loads next to the original `samp.dll` and replaces its functions with ours, one hook per function. Any hook can be turned off, which makes it easy to compare with the original |
| `samp` | `samp.dll` | Our own `samp.dll`. The original isn't needed while the game runs |

## Status

As of 2026-12-22:

- 1986 of the 2287 functions SA-MP itself consists of are rebuilt. The rest is dead code and one-instruction stubs.
- The library code that samp.dll really uses is rebuilt too: RakNet, DXUT, ttmath and Detours 1.5.
- The plugin installs 3026 hooks, and all of them pass the checks described [below](#checks).
- Our own `samp.dll` works in the game: connecting, spawning, chat, all dialog styles, the scoreboard, textdraws, vehicles, objects, menus
  and a clean exit. Not tested yet: long sessions, servers other than a local one, and audio streams.

## Building

You need MSVC (VS 2026, toolset 14.51) and CMake 3.25 or newer. It only builds for Win32, because structure layouts are x86. Our own
`samp.dll` also needs Python with `pefile`, and the original DLL at `../bin/samp.dll`. The original isn't in the repository.

Configure once. `SAMP_RE_GAME_DIR` is optional: with it, every build copies `samp-re.asi` to the game folder.

```powershell
cmake --preset win32 -DSAMP_RE_GAME_DIR="D:/Games/GTA_San_Andreas"
```

Build the plugin:

```powershell
cmake --build --preset release
```

Build our own `samp.dll`:

```powershell
cmake --build build --config RelWithDebInfo --target samp
```

Everything ends up in `build/RelWithDebInfo/`.

## Running

**As a plugin.** Put `samp-re.asi` and `samp-re.ini` next to `gta_sa.exe`. You need an ASI loader and the original `samp.dll` 0.3.7-R3-1.
The plugin checks the build (entry point RVA `0xCC4D0`, TimeDateStamp `0x5C0B4243`) before it hooks anything. The log is `samp-re.log`.

To turn off a single function, set its line in `samp-re.ini` to 0, for example `CChat::Draw=0`. To turn off a whole group, use
`disable=CPlayerPed::,CGame::`.

**As our own DLL.** To try it without changing any game files, use the launcher:

```powershell
.\build\RelWithDebInfo\samp-launch.exe .\build\RelWithDebInfo\samp.dll D:\Games\GTA_San_Andreas Nick 127.0.0.1 7777
```

Or back up the original `samp.dll` in the game folder, put ours in its place and start `samp.exe` as usual. Don't use `samp-re.asi`
together with this DLL.

## How it works

Rewriting 0.9 MB of code in one go can't be tested, so the work was done one function at a time. The plugin puts a `jmp` at the start of
every rebuilt function, and everything else keeps running from the original. That way each new function could be checked right away.

Our own `samp.dll` keeps the original's address layout, so `samp::Thiscall`, `samp::Cdecl` and `samp::Var` work the same in both builds.
None of the original's code is in it. Only the data tables (`.rdata` and `.data`: strings, vtables, constants, initial values) are taken
from `bin/samp.dll` during the build, by `standalone/mkimage.py`.

## Where things are

| Path | What is there |
|---|---|
| `src/core/` | `Base.h` (address translation, calling the original, `VALIDATE_*`, `PAD`), hooks, version check, log, crash report, the original's heap (`OrigCrt.h`), MSVC 7.1 strings (`Msvc71String.h`), config |
| `src/net/` | `CNetGame`, `CLocalPlayer*`, receiving sync (`CNetGameSync.cpp`), protocol structures (`SyncData.h`), the HTTP client |
| `src/net/rpc/` | all RPC handlers: `NetRPC.cpp` (core) and `ScriptRPCPlayer/World/Objects.cpp` (script) |
| `src/net/pools/` | players, remote players, vehicles, and the simple pools: gang zones, 3D text labels, actors, menus, pickups, objects, textdraws |
| `src/main/` | `DllMain`, startup (`SampInit.cpp`), the main loop and the watchdog (`SampMain.cpp`) |
| `src/game/` | everything that talks to GTA: `CGame*`, `CCamera`, `CEntity`, `CPlayerPed*`, `CVehicle*`, `CObject*`, `CTextDraw`. A big class is split into files by topic, for example `CPlayerPedWeapons.cpp` |
| `src/game/hooks/` | samp's own hooks inside `gta_sa.exe`, grouped by topic. `HookInstallers.cpp` puts them in place, `GtaPatches.cpp` patches GTA's memory |
| `src/game/util/` | helpers: script opcodes and tasks, TXDs and GTA pools, model info, vector math, RenderWare |
| `src/gui/` | chat, input and client commands, dialogs, scoreboard, kill list, network statistics, fonts, object editor, name tags, the D3D9 device proxy, the window procedure |
| `src/audio/` | `CAudioStream` |
| `src/archive/` | the `samp.saa` archive and the kernel32 hooks that show its files to the game |
| `src/raknet/` | SA-MP's version of RakNet 2.x, plus the auth key and GPCI |
| `src/dxut/` | SA-MP's version of DXUT: controls, dialogs, edit boxes, IME |
| `src/detours/` | Detours 1.5 |
| `src/Globals.h` | addresses of the singletons, send rates, command line options |
| `standalone/` | what only our own `samp.dll` needs: the data area, jumps to our functions, resources, the launcher |

Comments use two marks: `[v]` means confirmed by the code, `[~]` means a guess that still needs checking.

## Rebuilding a function

1. Find it in `../decomp/<module>.c` (Ghidra's pseudo-C) and in `../inventory.csv`. For a quick look, use
   `python -P ../tools/show_function.py -d ADDR` (pseudo-C and disassembly) or `python -P ../tools/disasm_function.py ADDR` (short disassembly with call names).
2. Compare it with the disassembly. Ghidra often loses which object a method is called on (`ecx`) and the argument order in long calls.
   Only the stack tells you that.
3. Rewrite it so that it does exactly the same, oddities included: bounds checks, missing `nullptr` checks, getters called twice. Add fields
   with `VALIDATE_OFFSET` and fill unknown gaps with `PAD`. Call methods you don't know by address, with a comment:
   `samp::Thiscall<void>(0x10xxxxxx, obj, ...)`.
4. Register the hook: `RH_METHOD("Class::Fn", 0x10xxxxxx, &Class::Fn)`, or `RH_FN(...)` for a free function.
5. Build it and run the checks.
6. Try it in the game with the hook on and off (`samp-re.ini`, `[hooks]`, `Class::Fn=0`).

[WORKFLOW.md](../docs/WORKFLOW.md) has the commands for updating Ghidra, and [ROADMAP.md](../docs/ROADMAP.md) has the history of the work.
Both are in Russian.

## Checks

Run these from the repository root. `sh tools/verify_all.sh` (from Git Bash) runs the first four together with a build and the Ghidra update.
Set `GHIDRA_HOME` and `JAVA_HOME` to your own installs first.

| Command | What it checks |
|---|---|
| `python -P tools/check_abi.py` | each function cleans the stack (`ret N`) like the original, a 5-byte `jmp` fits, no address is hooked twice |
| `python -P tools/check_callees.py` | everything the original function calls is called by ours too. Run `tools/sync_symbols.py` first |
| `python -P tools/check_raw_addr.py` | samp.dll addresses that are used without `samp::VA` |
| `python -P tools/check_void_returns.py` | functions declared `void` whose result the original uses |
| `python -P tools/check_standalone.py` | every address our own `samp.dll` can reach leads to our code |
| `tools/difftest/*.cpp` | run the original and our version on the same random data and compare the results (RakNet, RSA, DXUT, ttmath, Detours). The build command is at the top of each file |
| `python samp-mcp/test/test_mcp.py` | the [samp-mcp](../samp-mcp/README.md) plugin, which lets you drive the game from scripts |

## Pitfalls

- **Heap.** If the original may free some memory (pools, settings, objects), allocate it with `samp::crt::New/Delete/Calloc/Free`
  (`core/OrigCrt.h`). Our CRT uses a different heap.
- **`std::string`.** The original's objects contain MSVC 7.1 strings (0x1C bytes) with a different layout. Use `msvc71::string`, not `std::string`.
- **Global state.** Read and write the original's counters, timers and send rates with `samp::Var<T>(addr)`. Don't keep your own copies,
  because other code uses the same variables.
- **x87 precision.** The original calculates on x87 with a 53-bit mantissa, we use SSE. If a function returns a value in ST0 that is then
  multiplied and truncated (`_ftol`), take it as a `double`, or the result can be off by one. If the original stored a value as a `float`
  on the way (`fstp dword`), do the same.
- **Vectors by value.** Some methods take a `VECTOR` by value (12 bytes on the stack). Pass the structure, not a pointer:
  `samp::Thiscall<void>(0x1009E600, ped, vec)`.
- **Calls on `nullptr`.** If the original calls a method on an object that may be null, use `samp::Thiscall(addr, ptr, ...)`. A normal C++
  method call would be undefined behaviour.
- **Short functions.** A hook takes 5 bytes. If the next function starts sooner, there is no room for it. For example, the handler of
  RPC 125 is a single `ret`.
- **Constructors and destructors** are hooked through normal methods (`Construct`/`Destruct`), because C++ doesn't let you take the address
  of a constructor.
- **SEH.** Where the original wraps a call in `__try/__except` with filter 0x10060270 (for example, `CPlayerPool::Process`), do the same.
  Such a function can't contain objects with destructors.
- **The watchdog** (`core/Watchdog.h`) is called the same way as in the original. It applies the `gta_sa.exe` patches again, and its
  `_exit` is never reached.
