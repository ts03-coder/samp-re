# Декомпиляция samp.dll 0.3.7-R3-1 по модулям

Сгенерировано `tools/split_modules.py` из экспорта Ghidra. Это сырой псевдо-C, а не компилируемый код:
используй как справочник при реконструкции в `samp-re/`.

| Модуль | Тип | Функций | Байт кода | Реконструировано |
|---|---|---:|---:|---:|
| [core/Util](core/Util.c) | own | 39 | 4719 | 39 |
| [net/HttpClient](net/HttpClient.c) | own | 11 | 2598 | 11 |
| [net/LocalPlayer](net/LocalPlayer.c) | own | 53 | 17745 | 53 |
| [net/MenuPool](net/MenuPool.c) | own | 8 | 1192 | 8 |
| [net/NetGame](net/NetGame.c) | own | 60 | 11948 | 48 |
| [net/Downloader](net/Downloader.c) | own | 62 | 8752 | 0 |
| [net/NetRPC](net/NetRPC.c) | own | 70 | 18134 | 66 |
| [net/Unknown_12B00](net/Unknown_12B00.c) | own | 60 | 14545 | 57 |
| [net/ScriptRPC](net/ScriptRPC.c) | own | 110 | 28147 | 109 |
| [net/VehiclePool](net/VehiclePool.c) | own | 33 | 3681 | 32 |
| [lib/RakNet](lib/RakNet.c) | lib | 1329 | 188081 | 596 |
| [lib/ttmath](lib/ttmath.c) | lib | 85 | 19515 | 43 |
| [core/Exception](core/Exception.c) | own | 16 | 2766 | 16 |
| [gui/NetStats](gui/NetStats.c) | own | 15 | 4585 | 15 |
| [core/Unknown_61B00](core/Unknown_61B00.c) | own | 123 | 13231 | 119 |
| [core/Config](core/Config.c) | own | 7 | 1115 | 7 |
| [audio/AudioStream](audio/AudioStream.c) | own | 8 | 1732 | 8 |
| [gui/ChatBubble](gui/ChatBubble.c) | own | 14 | 2213 | 14 |
| [gui/Chat](gui/Chat.c) | own | 12 | 3161 | 12 |
| [gui/Commands](gui/Commands.c) | own | 26 | 3512 | 26 |
| [gui/Input](gui/Input.c) | own | 17 | 1861 | 17 |
| [gui/DeathWindow](gui/DeathWindow.c) | own | 23 | 3531 | 20 |
| [gui/SpawnScreen](gui/SpawnScreen.c) | own | 14 | 2780 | 14 |
| [gui/Fonts](gui/Fonts.c) | own | 2 | 558 | 2 |
| [gui/KeyHelp](gui/KeyHelp.c) | own | 17 | 4282 | 14 |
| [gui/Unknown_6C550](gui/Unknown_6C550.c) | own | 15 | 3200 | 15 |
| [gui/Unknown_6D240](gui/Unknown_6D240.c) | own | 19 | 3006 | 13 |
| [gui/Scoreboard](gui/Scoreboard.c) | own | 6 | 2539 | 6 |
| [gui/Dialog](gui/Dialog.c) | own | 18 | 5020 | 18 |
| [gui/Unknown_70190](gui/Unknown_70190.c) | own | 7 | 1474 | 6 |
| [gui/HelpDialog](gui/HelpDialog.c) | own | 3 | 794 | 3 |
| [gui/SrvNetStats](gui/SrvNetStats.c) | own | 9 | 760 | 8 |
| [gui/Unknown_70F70](gui/Unknown_70F70.c) | own | 11 | 1132 | 11 |
| [gui/ObjectEdit](gui/ObjectEdit.c) | own | 182 | 12321 | 182 |
| [core/Screenshot](core/Screenshot.c) | own | 3 | 2406 | 3 |
| [lib/DXUT](lib/DXUT.c) | lib-modified | 777 | 116499 | 321 |
| [game/Debug](game/Debug.c) | own | 158 | 13277 | 153 |
| [game/Game](game/Game.c) | own | 1034 | 132608 | 829 |
| [main](main.c) | own | 36 | 8151 | 32 |
| [crt](crt.c) | crt | 1254 | 97072 | 32 |

Своих функций SA-MP: 2287, реконструировано: 1986.
