# Обратная разработка samp.dll

Файл: оригинальный `samp.dll` SA-MP 0.3.7-R3-1 (копия для работы: `bin/samp.dll`, в репозиторий не входит)
SHA-256: `2f67bbeb54b9c82d16977cd0a16b8dee7a254ffb2c020e39508af7e2760bed58`, 1 204 224 байт.

## 1. Идентификация

| Параметр | Значение |
|---|---|
| Версия | **SA-MP 0.3.7-R3-1** (FileVersion 0.3.7.2, строки `0.3.7-R3`) |
| Признак сборки | EntryPoint RVA `0xCC4D0` (именно он отличает R3-1 от R3/R4/R5/DL) |
| Дата сборки | TimeDateStamp `0x5C0B4243` = 2018-12-08 04:02:11 UTC |
| Компилятор | MSVC 7.1 (VS .NET 2003), x86, ImageBase `0x10000000`, ASLR/DEP нет |
| PDB | `c:\sampcvs\main\saco\Release\samp.pdb` (внутреннее имя проекта — *saco*, SA client) |
| Защита | **Нет.** Не упакован, не обфусцирован: энтропия `.text` 6.57, нормальная таблица импорта, TLS нет |

Модификаций в самой DLL не найдено: версия и строки ванильные.
Побайтно с эталонным R3-1 не сверялось, потому что эталона нет под рукой.

### Секции
| Секция | VA | VSize | Энтропия | Комментарий |
|---|---|---|---|---|
| .text | 0x001000 | 0x0E3CA4 | 6.57 | код, ~341k инструкций, ~3.9k функций (по call-целям) |
| .rdata | 0x0E5000 | 0x018FFE | 6.09 | строки, ID RPC, vtables, IAT |
| .data | 0x0FE000 | 0x1722AC | 5.15 | 0x1B000 на диске, остальное BSS (пулы, синглтоны) |
| .rsrc | 0x271000 | 0x6B0 | — | только VERSIONINFO |
| .reloc | 0x272000 | 0xB9C6 | — | релокации |

### Импорт (ключевое)
`d3dx9_25.dll` (рендер: шрифты, спрайты, текстуры, скриншоты), `WSOCK32` (RakNet поверх UDP + HTTP-клиент),
`BASS.dll` (аудиопотоки `PlayAudioStream`, 3D-звук), `PSAPI` (`/mem`), `ADVAPI32` (реестр `Software\SAMP`).
Экспортов нет: DLL подгружается лаунчером/`gta_sa.exe` и стартует из `DllMain`.

## 2. Архитектура

```
DllMain (EP 0x100CC4D0)
  └─ хук игрового цикла GTA → InitSamp 0x100C5020
        ├─ CConfig       → [0x1026E8C4]   (%s\sa-mp.cfg)
        ├─ D3D device    → [0x1026E888]
        ├─ CFonts        → [0x1026E8E4]
        ├─ CChat         → [0x1026E8C8]   (%s\chatlog.txt, timestamp, pagesize, fontsize)
        ├─ CInput        → [0x1026E8CC]   + RegisterCommands 0x100689A0
        ├─ CDeathWindow, CScoreboard, CDialog, CSpawnScreen, CNetStats, CChatBubble,
        │  CObjectEdit/Selection, ... (всего ~22 синглтона в 0x1026E888..0x1026E8F4)
        └─ CNetGame      → [0x1026E8DC]   ctor 0x1000B5F0
              ├─ RakClient (+0x2C), RegisterCoreRPCs / RegisterScriptRPCs
              └─ Process 0x1000B270 → UpdateNetwork 0x1000AF20 → обработчики пакетов
```

Полная карта адресов: [analysis/samp_addresses.h](../analysis/samp_addresses.h).

## 3. Сеть

### 3.1 CNetGame
- `+0x2C` `RakClientInterface*`, `+0x30` хост (char[]), `+0x235` порт, `+0x3CD` состояние
  (1 ожидание, 2 подключение, 5 в игре), `+0x3D1` время последней попытки.
- `TryConnect` (0x100085D0): раз в 3000 мс (`cmp eax, 0xBB8`) печатает «Connecting to %s:%d...»
  и вызывает `RakClient->Connect` (vtable +0x04).

### 3.2 Диспетчер пакетов (`UpdateNetwork`, 0x1000AF20)
Цикл `Receive()` (vtable +0x20) / `DeallocatePacket()` (+0x24). Если первый байт равен `0x28`
(ID_TIMESTAMP), ID берётся из байта 5. Дальше идёт switch по таблице `0x1000B0D4`/`0x1000B088`:

| ID | Обработка |
|---:|---|
| 12 | AUTH_KEY → 0x10009D90 (challenge/response ключа клиента) |
| 29 | «The server didn't respond. Retrying..» |
| 31 | «The server is full. Retrying...» |
| 32 | разрыв от сервера → 0x10008A70 |
| 33 | потеря соединения → 0x1000A990 |
| 34 | соединение принято → 0x1000AA20 (отправка ClientJoin) |
| 35 | «Failed to initialize encryption.» |
| 36 | «You are banned from this server.» |
| 37 | «Wrong server password.» + Disconnect |
| 200 / 203 / 206 / 207 | Vehicle / Aim / Bullet / Player sync других игроков |
| 208 / 209 / 210 / 211 | Markers / Unoccupied / Trailer / Passenger sync |

### 3.3 Исходящая синхронизация (CLocalPlayer)
Функции собирают BitStream с ID и шлют через `RakClient->Send` (vtable +0x18):
OnFoot 0xCF, InCar 0xC8, Passenger 0xD3, Aim 0xCB, Bullet 0xCE, Unoccupied 0xD1,
Trailer 0xD2, Spectator 0xD4, Weapons 0xCC (204), Stats 0xCD (205) (адреса в заголовке).
`/rcon` шлёт пакет 0xC9.

### 3.4 RPC
141 входящий RPC. ID хранятся как `int` в `.rdata`, регистрация идёт через
`RegisterAsRemoteProcedureCall` (vtable +0x58):
- `0x10012100`: 46 core RPC (InitGame, ServerJoin/Quit, ClientMessage, Chat, ShowDialog, World*Add/Remove, ...)
- `0x1001D9E0`: 95 script RPC (SetPlayer*, объекты, текстдравы, гангзоны, камера, актёры, ...)

Полная таблица ID → имя → хендлер: [analysis/rpc_table.md](../analysis/rpc_table.md). Имена проверены по коду
в 13 точках (ShowDialog→CDialog, ClientMessage→CChat, InitGame→«Connected to», ChatBubble→CChatBubble,
UpdateScoresPingsIPs→CScoreboard, DeathMessage→CDeathWindow, SetPlayerSkin, ToggleWidescreen,
ShowTextDraw, ConnectionRejected, Select/EditObject и др.). Все проверенные совпали
с общеизвестной нумерацией 0.3.7. Для 10 ID имя не установлено.

## 4. Клиентские команды (CInput::AddCommand 0x10069000)

| Команда | Хендлер | | Команда | Хендлер |
|---|---|---|---|---|
| quit / q | 0x10068270 | | headmove | 0x100681F0 |
| save | 0x10068290 | | hudscalefix | 0x10068100 |
| rs | 0x10068410 | | audiomsg | 0x10068020 |
| rcon | 0x100688C0 | | logurls | 0x10068090 |
| mem | 0x10068140 | | ctd | 0x10067E70 |
| fpslimit | 0x10068160 | | dl | 0x100688B0 |
| pagesize | 0x10067E80 | | interior | 0x10068860 |
| fontsize | 0x10067F00 | | cmpstat | 0x10068280 |
| nametagstatus | 0x10067FB0 | | togobjlight | 0x10068890 |
| timestamp | 0x10067FC0 | | testdw | 0x10067D90 |

Отладочные команды разработчиков: `vsel`, `v`/`vehicle`, `player_skin`, `set_weather`, `set_time`.
Скорее всего, в онлайне они заблокированы проверкой режима.

## 5. Прочее
- Встроенный HTTP-клиент (`CHttpClient`, User-Agent `SAMP/0.2.0`) нужен для загрузки моделей (`%s/0x%X.dff`) и `logurls`.
- Скриншоты: `\screens\sa-mp-%03i.png` через `D3DXSaveSurfaceToFileA`.
- В .rdata есть следы RakNet-консоли (`RakNetTransport`, `SetPassword`...), это остатки статически слинкованного RakNet 2.x.
- Строки `Pooper333`/`PooperPooperPooper0001` в CChat используются как тест для замера ширины шрифта.

## 6. Артефакты в `D:\samp.dll`
| Файл | Содержимое |
|---|---|
| `docs/REPORT.md` | этот отчёт |
| `analysis/samp_addresses.h` | адреса синглтонов, функций, смещения полей, vtable RakClient |
| `analysis/rpc_table.md` / `analysis/rpc_table.txt` | 141 RPC: ID, имя, хендлер |
| `analysis/dumps/string_xrefs.txt` | 850 строк → функции, которые на них ссылаются |
| `analysis/dumps/strings.txt` | все ASCII/UTF-16 строки с файловыми смещениями |
| `analysis/dumps/pe_info.txt` | заголовки PE, секции, импорт, отладочная информация |
| `tools/` | скрипты (pefile + capstone): `build_db.py` строит базу, `samp_db.py` — хелперы для запросов, `list_rpcs.py`, `list_string_xrefs.py` |

## 7. Ограничения
Анализ полностью статический. Имена функций выведены по строкам, синглтонам и поведению,
символов нет. Пометка `[~]` в заголовке значит «вероятно». Для углублённой работы
(структуры CPlayerPool/CVehiclePool, CLocalPlayer, CGame) удобнее загрузить DLL в IDA/Ghidra
и импортировать адреса из `analysis/samp_addresses.h`.
