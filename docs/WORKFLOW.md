# Рабочий процесс реконструкции samp.dll

## Что где лежит

| Путь | Назначение |
|---|---|
| `bin/samp.dll` | рабочая копия оригинала (0.3.7-R3-1, SHA-256 `2f67bbeb…0bed58`) |
| `docs/REPORT.md`, `analysis/rpc_table.md`, `analysis/samp_addresses.h` | результаты первичного анализа |
| `ghidra/project/samp.gpr` | **Ghidra-проект**: автоанализ + наши имена/классы/сигнатуры. Открывать через `ghidraRun.bat` |
| `ghidra/symbols.csv` | имена функций и данных (адрес;имя;func/data;комментарий): единый источник имён |
| `ghidra/types/samp_types.h` | C-типы для Ghidra (`Packet`, `RPCParameters`, раскладка `CNetGame`…) |
| `ghidra/scripts/` | `ApplySymbols.java`, `ApplyTypes.java`, `ExportAll.java` |
| `export/functions.jsonl` | экспорт всех 5162 функций: псевдо-C, сигнатуры, callers/callees, строки |
| `export/vtables.txt` | таблицы указателей на функции в `.rdata` (кандидаты в vtables) |
| `analysis/modules.csv` | разбиение `.text` на модули/исходники (границы приблизительные, уточняй) |
| `decomp/` | псевдо-C по модулям + `INDEX.md` с прогрессом |
| `analysis/inventory.csv` | все функции: модуль, тип (own/lib/crt), размер, статус (`todo`/`reversed`/`library`) |
| `samp-re/` | **проект на C++23**: hybrid `.asi` с обратимыми хуками; см. `samp-re/README.md` и `docs/ROADMAP.md` |
| `tools/` | `build_db.py` (capstone-база), `samp_db.py` (хелперы запросов), `split_modules.py` (раскладка по модулям), `list_rpcs.py`, `list_string_xrefs.py` |

## Цикл работы

1. Разбираешь функцию в Ghidra (GUI): даёшь имена, типы, поля.
2. Важные имена и типы переносишь в `ghidra/symbols.csv` и `ghidra/types/samp_types.h`, чтобы проект можно было пересоздать с нуля.
3. Реконструируешь функцию в `samp-re/src/...` и регистрируешь хук через `RH_METHOD/RH_FN`.
4. Собираешь, проверяешь в игре с хуком и без.
5. Обновляешь экспорт и прогресс (команды ниже).

## Команды

Переменные окружения (Ghidra и JDK установлены через craft-anything):

```bash
export G="/c/Users/the_16bit/AppData/Roaming/craft-anything/engines/ghidra/ghidra_12.1.4_PUBLIC"
export JAVA_HOME="C:/Users/the_16bit/AppData/Roaming/craft-anything/engines/jdk/jdk-21.0.12.1+1"
```

Пересоздать Ghidra-проект с нуля (≈2 мин):

```bash
"$G/support/analyzeHeadless.bat" D:/samp.dll/ghidra/project samp -import D:/samp.dll/bin/samp.dll -overwrite -scriptPath D:/samp.dll/ghidra/scripts -postScript ApplySymbols.java D:/samp.dll/ghidra/symbols.csv -postScript ApplyTypes.java
```

Переэкспортировать декомпиляцию (≈1 мин; Ghidra GUI с этим проектом должна быть закрыта):

```bash
"$G/support/analyzeHeadless.bat" D:/samp.dll/ghidra/project samp -process samp.dll -noanalysis -scriptPath D:/samp.dll/ghidra/scripts -postScript ExportAll.java D:/samp.dll/export
```

Разложить по модулям и пересчитать прогресс:

```bash
python -P tools/split_modules.py
```

Показать функцию (псевдо-C, с `-d` ещё и дизассемблер):

```bash
python -P tools/show_function.py -d 1000B270
```

Синхронизировать имена из кода samp-re в `ghidra/symbols.csv` (затем ApplySymbols):

```bash
python -P tools/sync_symbols.py
```

Проверить соглашения о вызове всех хуков (после сборки):

```bash
python -P tools/check_abi.py
```

Проверить полноту вызовов всех хуков (нужны analysis/db.pkl, export и свежий symbols.csv):

```bash
python -P tools/check_callees.py
```

Найти живые (достижимые из DllMain/экспортов/vtable с конструктором) и ещё не реконструированные функции
(`--dead` — мёртвые блоки, `--max 100C6000` — без CRT и библиотек в хвосте):

```bash
python -P tools/liveness.py --max 100C6000
```

Собрать samp-re:

```bash
cmake --preset win32 -S samp-re && cmake --build samp-re/build --config RelWithDebInfo
```

## Текущее состояние (2026-11-16, помощники RenderWare)
- 1464 из 1959 функций; аудиопоток — `samp-re/src/audio/CAudioStream.cpp`; надписи/бабблы — `samp-re/src/gui/Labels.cpp`; игровой слой завершён. `CConfig` — `samp-re/src/core/CConfig.cpp`. InitSamp и DllMain — `samp-re/src/main/SampInit.cpp`. Watchdog, командная строка, главный цикл, шрифты — `samp-re/src/main/SampMain.cpp`. Огонь по своим, ручной двигатель, папки пользователя — `samp-re/src/game/GameMisc.cpp`. Целостность пулов и отладочный режим/скрипт — `samp-re/src/game/DebugMode.cpp`. `CActorPed` — `samp-re/src/game/CActorPed.cpp`, контекст игроков — `PlayerContext.cpp`. Живые остатки игрового слоя (CFont, цвета, пады, `CMenu`, GetModelInfo) — `samp-re/src/game/FontMenuPad.cpp`. `CVehicle` — `samp-re/src/game/CVehicle.cpp` … `CVehicleCreate.cpp`. Помощники 0x100B4FA0–0x100B5FF0 — `samp-re/src/game/util/GameUtils.cpp`. Математика 0x100B4020–0x100B4F50 — `samp-re/src/game/util/VectorMath.cpp`. Помощники 0x100B3590–0x100B4010 — `samp-re/src/game/util/ModelInfo.cpp`. Помощники 0x100B2FF0–0x100B3570 — `samp-re/src/game/util/TxdAndPools.cpp`. `CTextDraw` — `samp-re/src/game/CTextDraw.cpp`. Помощники RenderWare — `samp-re/src/game/util/RwHelpers.cpp`, ScriptCommand и задачи — `ScriptAndTasks.cpp`.
- `CPlayerPed` целиком (0x100AB1C0–0x100B0A60) — `samp-re/src/game/CPlayerPed{,2,3,4,5,6}.cpp`.
- Фильтр `__except` оригинала 0x10060270 — stdcall; все `__except` идут через `core/SehFilter.h` (лог в samp-re.log).
- `check_abi.py`: хвостовой `jmp` оригинала в другую функцию сверяется по её `ret`; хвостовой `jmp` у нас
  засчитывается как tail-call. `tools/conv_decl.py` превращает inline-обёртки заголовка в объявления.
- Ghidra headless: `JAVA_HOME=C:/Users/the_16bit/AppData/Roaming/craft-anything/engines/jdk/jdk-21.0.12.1+1`.

## Текущее состояние (2026-11-13, CInput и команды)
- 445 функций. `CInput` (строка ввода, история, разбор команд) и все клиентские команды — `samp-re/src/gui/CInput.cpp`.

## Состояние после CChat
- 405 функций. `CChat` перенесён целиком (`samp-re/src/gui/CChat.cpp`). `check_abi.py` теперь понимает вложенные
  namespace (`dx::CDXUTScrollBar::Fn`) и функции из анонимного namespace.

## Состояние после сетевого модуля
- 383 функции. Добавлены шифрование пакетов, регистрация RPC (`tools/gen_rpc_tables.py` → `samp-re/src/net/rpc/RpcTables.inc`),
  ClientCheck-ответ и мелочи (`samp-re/src/net/RakNetGlue.cpp`). `CDownloader` — мёртвый код в этой сборке.
- Сборка сама копирует `samp-re.asi` в `D:\Games\GTA_San_Andreas` (`SAMP_RE_GAME_DIR` задан в кэше CMake).

## Состояние после CLocalPlayer
- 371 функция реконструирована: добавлены 26 функций `CLocalPlayer` (`samp-re/src/net/CLocalPlayerState.cpp`)
  и `CObjectPool::GetAt`. Первая проверка в игре (вход на сервер с 344 хуками) прошла без ошибок;
  тестовая папка `D:\Games\GTA_San_Andreas` требует полный `gta_sa.exe` (14 МБ), compact-версия под gta-reversed не подходит.

## Состояние после CRemotePlayer
- 344 функции реконструировано. `CRemotePlayer` перенесён целиком (кроме двух функций без вызовов): `Process` и приём
  синхронизации лежат в `samp-re/src/net/pools/CRemotePlayer.cpp`. Плавающая арифметика повторяет x87 (53 бита):
  промежуточные значения в `double`, там где оригинал сохранял во `float` — во `float`.

## Состояние после пулов и первой части CRemotePlayer
- 324 функции реконструировано. Добавлены все 9 пулов (`samp-re/src/net/pools/`: `SimplePools.cpp`, `CVehiclePool.cpp`,
  `CPlayerPool.cpp`) и первая часть `CRemotePlayer` (`CRemotePlayer.cpp`: ctor/dtor, метки на радаре, посадка/высадка,
  цвет, чат). `Process` и приём синхронизации `CRemotePlayer` (около 20 функций) пока работают из оригинала.
- `check_callees.py` теперь не заходит в следующую функцию (раньше захватывал 8 байт после конца) и засчитывает
  вызов хукнутого ctor/dtor через `Construct`/`Destruct`, если в теле упомянут класс реализации.
- Обёртки над объектами пулов (`CActorPed`, `CObject`, `CMenu`, `CTextDraw`, рисовальщик 3D-текстов): `samp-re/src/game/GameObjects.h`.

## Состояние после всех RPC-хендлеров
- 209 функций реконструировано, из них 140 RPC-хендлеров (все, на которые можно поставить хук). Все проходят `check_abi.py` и `check_callees.py`.
- `tools/disasm_function.py ADDR` — компактный дизассемблер с именами вызовов: нужен, когда псевдо-C теряет порядок аргументов.

## Состояние после первых RPC-хендлеров
- 194 функции реконструировано (из них 125 RPC-хендлеров); все проходят `check_abi.py` и `check_callees.py`.
- `tools/dump_rpc_handlers.py` выгружает RPC-хендлеры (псевдо-C и подготовку `ecx` и аргументов у каждого вызова) для дальнейшей работы.
- `check_abi.py` дополнительно проверяет, что под 5-байтный `jmp` хватает места.

## Состояние после спавна и смерти
- 69 функций реконструировано; все проходят `check_abi.py` (очистка стека) и `check_callees.py` (полнота вызовов).
- Исправлено имя поля: «есть данные спавна» — это `CLocalPlayer+0x17D`, а `+0x143` — «сервер принял класс».
  `NetGameSettings+0x23` — число классов, а не флаг.
- В Ghidra 521 имя, `PLAYER_SPAWN_INFO` и все поля спавна в `CLocalPlayer`.

## Состояние после CLocalPlayer::Process
- 55 функций реконструировано, все проходят `check_abi.py`. `CLocalPlayer::Process` дополнительно сверен
  по списку вызовов: все 75 функций, которые вызывает оригинал, вызываются и в реконструкции.
- `tools/sync_symbols.py` теперь определяет класс/namespace по реальной вложенности скобок
  (раньше путал однострочные классы). В Ghidra 496 имён, раскладка `CLocalPlayer` 0x318.

## Состояние после синхронизации
- 51 функция реконструирована, все проходят `check_abi.py`: ядро и входящая синхронизация `CNetGame` (39),
  отправка синхронизации `CLocalPlayer` (11), `RegisterCommands`.
- Исправлена ошибка первичного анализа: 204 = `ID_WEAPONS_UPDATE`, 205 = `ID_STATS_UPDATE` (было наоборот).
- В Ghidra 442 имени; привязаны раскладки `CLocalPlayer` (0x2F2) и `CVehiclePool` (0x9DD4), типы всех структур синхронизации.

## Состояние после ядра CNetGame
- Реконструировано и подключено хуками: 32 функции (31 в `CNetGame` + `RegisterCommands`), все проходят `check_abi.py`.
- В Ghidra 380 имён; раскладки `CNetGame`, `CPlayerPool`, `CLocalPlayer`, `CRemotePlayer` и `BitStream` привязаны к `this`,
  поэтому декомпиляция показывает поля (`this->pPools->pPlayer->bNotEmpty[i]`).
- Inline-код STL/RakNet и сгенерированные компилятором деструкторы помечены как `library`: своих функций для реконструкции 1816.

## Состояние до ядра CNetGame
- Своих функций SA-MP: 1837 (≈300 КБ кода); библиотечных: RakNet 1263, DXUT 725, ttmath 85, CRT 1252.
- Реконструировано и подключено хуками: 3 функции (`CNetGame::UpdateConnecting`, `CNetGame::UpdateNetwork`, `RegisterCommands`).
- В Ghidra применены 244 имени, 141 сигнатура RPC-хендлеров (`RPCParameters*`) и сигнатуры методов/обработчиков пакетов `CNetGame`.
- Раскладка `CNetGame` в Ghidra пока не привязана к `this` (в декомпиляции видно `this + 0x2c`): следующий шаг для `ApplyTypes`.

Проверить, что хуки с `void` не ломают вызывающий код оригинала, который читает `eax` после вызова (ложные срабатывания — когда следующая инструкция перезаписывает `eax`):

```bash
python -P tools/check_void_returns.py
```
