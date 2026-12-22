# samp-mcp

An ASI plugin that runs an MCP server inside the game, so that Claude can test samp-re on its own: see what is going on, read the
chat, answer dialogs, press keys and take screenshots. It only works with samp.dll 0.3.7-R3-1.

**Use it only for testing on your own server.** It listens on 127.0.0.1 only and rejects requests from browsers, but any program on
this PC can control it. Other servers may treat an extra .asi as cheating, so remove `samp-mcp.asi` from the game folder before you
play normally.

## Building and testing

```powershell
cmake --preset win32 -S samp-mcp
```

```powershell
cmake --build samp-mcp/build --config RelWithDebInfo
```

```powershell
python samp-mcp/test/test_mcp.py
```

The test runs `mcp-host.exe`, a small stand-in for the game: a window with D3D9, fake samp objects and the real samp-re.asi.
Close the game before you run it. The build also copies `samp-mcp/build/RelWithDebInfo/samp-mcp.asi` to the game folder.

## Using it

- **Claude Code:** `.mcp.json` in the repository root already points to `http://127.0.0.1:37777/mcp`. Start the game first. If you
  didn't, reconnect the server with `/mcp`.
- **Command line,** no setup needed: `python samp-mcp/client.py list`, `python samp-mcp/client.py chat_read limit=5`.
- **Starting the game:** `python samp-mcp/client.py start 127.0.0.1:7777`, or `start-own` to run our own samp.dll from
  `samp-re/build`. Keep this process running for as long as the game: if it exits early, GTA closes while loading.
- A second copy of the game takes the next free port (37778…37786). The port is written to `samp-mcp.log` in the game folder.

## Tools

| Tool | What it does |
|---|---|
| `game_status` | samp version, connection, position, health, dialog, fps, whether the main thread responds |
| `wait_for` | waits for samp, connected, class_selection, spawned, dialog or a new chat line |
| `chat_read`, `chat_send` | the chat; `/command` goes to the client's own handler or to the server |
| `dialog_read`, `dialog_respond` | the server dialog: button, list row, text |
| `players`, `spawn` | the player list; spawning from the class selection screen |
| `press_key`, `type_text`, `mouse_click` | sent to the game window only. F1, F5, F10 and GTA's controls are polled, so they need `physical=true`, which works only while the game is in front |
| `screenshot` | the next frame with samp's interface, even if the window is covered |
| `read_memory` | memory at a Ghidra or gta_sa.exe address, with pointer chains. There is no writing, on purpose |
| `log_tail` | the end of samp-re.log, samp-mcp.log or chatlog.txt |

## How it works

- Everything that touches the game runs on its main thread through `WH_GETMESSAGE`. Game and samp code isn't patched, so there are
  no conflicts with samp-re's hooks.
- For a screenshot, `Present` in the device's vtable is replaced for a single frame.
- Structure layouts come from the headers in `samp-re/src`.
