# samp-re

The SA-MP 0.3.7-R3-1 client (`samp.dll`) rebuilt in C++23. It behaves like the original, speaks the same network protocol and keeps
the original's bugs: nothing is fixed or added on purpose.

The same sources build in two ways:

| Target | Output | What it is |
|---|---|---|
| `samp-re` | `samp-re.asi` | A plugin that loads next to the original `samp.dll` and replaces its functions with the rebuilt ones. Each function can be turned off separately |
| `samp` | `samp.dll` | A standalone `samp.dll`. The original isn't needed while the game runs |

## Status

- 1986 of the 2287 functions SA-MP itself consists of are rebuilt. The rest is dead code and one-instruction stubs.
- The library code the client uses is rebuilt too: RakNet, DXUT, ttmath and Detours.
- The standalone `samp.dll` works in the game: connecting, spawning, chat, dialogs, the scoreboard, textdraws, vehicles, objects and menus.
- Not tested yet: long sessions, servers other than a local one, and audio streams.

## Building

You need Windows, Visual Studio 2026 with the C++ tools, and CMake 4.2 or newer. Only Win32 (x86) builds are supported.

```powershell
cd samp-re
cmake --preset win32
cmake --build --preset release
```

This builds the plugin. To build the standalone `samp.dll` and its launcher:

```powershell
cmake --build build --config RelWithDebInfo --target samp
```

Nothing from the original is needed to build either of them.

Everything ends up in `samp-re/build/RelWithDebInfo/`.

These builds don't write any log. For a log in `samp-re.log`, make a Debug build: `cmake --build --preset debug` for the plugin, or
`cmake --build build --config Debug --target samp` for the standalone `samp.dll`. The files go to `samp-re/build/Debug/`.

## Running

You need GTA San Andreas with SA-MP 0.3.7-R3-1 installed.

**Plugin.** Copy `samp-re.asi` and `samp-re.ini` next to `gta_sa.exe`. An ASI loader is required. To turn off a function, set its line in
`samp-re.ini` to 0, for example `CChat::Draw=0`.

**Standalone.** Back up the original `samp.dll` in the game folder, put the new one in its place and start `samp.exe` as usual. Or use
the launcher, which doesn't change any game files:

```powershell
.\samp-launch.exe .\samp.dll "C:\Games\GTA San Andreas" Nick 127.0.0.1 7777
```

Don't use the plugin and the standalone `samp.dll` together.

## Source layout

| Path (in `samp-re/`) | What is there |
|---|---|
| `src/main/` | startup and the main loop |
| `src/net/` | the network game, the local player, sync, RPC handlers, pools |
| `src/game/` | everything that talks to GTA: players, vehicles, objects, camera, hooks and patches |
| `src/gui/` | chat, dialogs, scoreboard, name tags, object editor and the rest of the interface |
| `src/core/` | hooks, config, log, crash report and shared helpers |
| `src/archive/`, `src/audio/` | the `samp.saa` archive, audio streams |
| `src/raknet/`, `src/dxut/`, `src/detours/` | the libraries the original was built with |
| `standalone/` | what only the standalone `samp.dll` needs, and the launcher |
| `standalone/data/` | the data tables: strings, constants, virtual tables, animation names and so on |

The hexadecimal addresses in the comments are the functions' addresses in the original `samp.dll`, with the base at `0x10000000`.

Many functions are called through those addresses, so that hooks set by other plugins and the switches in `samp-re.ini` keep working. Such
a call looks like any other: `X()` in a class goes through the address and `XImpl()` is the code behind it. Free functions have a wrapper
with the same name in the nested namespace `orig`.

## License

The work done for this project is under the [MIT License](LICENSE). It can't give you any rights to what belongs to others: SA-MP, its
data tables and the libraries it was built with (RakNet, DXUT, ttmath, Detours) remain the property of their authors.

## Disclaimer

This is an unofficial project. It isn't affiliated with the SA-MP team or Rockstar Games.
