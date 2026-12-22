# SA-MP 0.3.7-R3-1, rebuilt

The SA-MP client (`samp.dll`) rebuilt in C++ from the original binary, plus the tools that were made along the way.

| Folder | What is there |
|---|---|
| [samp-re/](samp-re/README.md) | the rebuilt client: our own `samp.dll`, and `samp-re.asi`, which replaces the original's functions one by one. **Start here** |
| [samp-mcp/](samp-mcp/README.md) | a plugin that lets scripts and AI assistants drive the running game, used for testing |
| `tools/` | Python scripts for studying the original and checking the rebuilt code |
| `tools/difftest/` | tests that run the original and our code on the same data and compare the results |
| `docs/` | working notes, in Russian and Ukrainian: how the work is done, its history and what is left |
| `analysis/` | what is known about the original: every function (`inventory.csv`), modules, RPC table, addresses (`samp_addresses.h`), raw dumps in `dumps/` |
| `decomp/` | Ghidra's pseudo-C, split into modules |
| `export/` | the raw Ghidra export that `decomp/` is made from |
| `ghidra/` | names, types and scripts for the Ghidra project |

These are needed locally but aren't in the repository: `bin/samp.dll` (the original DLL), `ghidra/project/`, `analysis/db.pkl`
(made by `tools/build_db.py`) and `testserver/`.

## What the tools do

Run them from the repository root, for example `python -P tools/show_function.py -d 1000B270`.

| Script | What it does |
|---|---|
| `verify_all.sh` | builds samp-re, updates Ghidra and runs all the main checks |
| `check_*.py` | the separate checks, described in the [samp-re README](samp-re/README.md#checks) |
| `show_function.py`, `disasm_*.py` | show a function as pseudo-C or disassembly |
| `list_*.py`, `dump_*.py`, `liveness.py` | list functions, callers, RPCs, strings, vtables and what isn't rebuilt yet |
| `gen_*.py` | generate C++ from the disassembly |
| `build_db.py` | builds `analysis/db.pkl`: `python -P tools/build_db.py bin/samp.dll analysis/db.pkl` |
| `sync_symbols.py`, `split_modules.py` | copy names from the sources to Ghidra, split the export into `decomp/` and count progress |
| `try_game.sh` | starts the game on the local test server and reads the log. **It closes any running `gta_sa.exe` first** |
