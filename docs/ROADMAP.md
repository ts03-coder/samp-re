# Дорожная карта пересборки samp.dll на современном C++

## Состав оригинала (по `analysis/modules.csv`)

| Часть | Диапазон | Что делать |
|---|---|---|
| Свой код SA-MP (net, gui, game, main) | 0x10001000–0x1001F100, 0x1005F900–0x10075750, 0x1009C000–0x100C64F8 | Реконструировать функция за функцией через hybrid-хуки |
| RakNet 2.x (модифицированный) | 0x1001F100–0x10057F00 | **Не переписывать.** Взять исходники RakNet 2.x и довести до совместимости с 0.3.7 (см. ниже) |
| ttmath | 0x10057F00–0x1005F900 | Header-only библиотека (BSD), подключить как есть |
| DXUT + DXUTgui (модифицированный) | 0x10075750–0x1009C000 | DXUT для D3D9 из DirectX SDK (June 2010) + правки SA-MP либо перенос GUI на Dear ImGui |
| CRT MSVC 7.1 | 0x100C64F8–конец | Заменяется современным CRT автоматически; в гибриде вызывается по адресам (общая куча) |
| Detours 1.5 | 0x100DE810–0x100E0543 | ✅ Живая часть реконструирована (`src/detours/`) |
| d3dx9_25.dll, BASS.dll | импорт | BASS оставить (API тот же). D3DX9: `d3dx9_43` из DX SDK June 2010 или замена на DirectXTex/DirectXMath |

## Этапы

### Этап 0: карта (готово)
- Ghidra-проект `ghidra/project/samp.gpr`, в нём применены 244 имени.
- Декомпиляция всех функций по модулям: `decomp/`, инвентарь `analysis/inventory.csv`.
- Синглтоны, RPC (141), пакеты, команды, vtable RakClient: `docs/REPORT.md`, `analysis/rpc_table.md`, `analysis/samp_addresses.h`.

### Этап 1: hybrid-каркас (готово)
`samp-re.asi`: обратимые хуки, проверка версии, `VALIDATE_*`, вызов оригинала. Уже реконструированы
`CNetGame::UpdateConnecting`, `CNetGame::UpdateNetwork`, `RegisterCommands`.

### Этап 2: ядро сети (в работе)
Порядок выбран так, чтобы каждая функция сразу проверялась подключением к серверу:
1. ✅ `CNetGame`: ctor/dtor, `Process`, `UpdateNetwork`, `UpdatePlayers`, обработчики пакетов 12/32/33/34
   (включая сборку RPC ClientJoin), `ShutdownForRestart`, создание и пересоздание всех 9 пулов, иконки карты.
   Полная раскладка класса.
   ✅ Все 8 обработчиков входящей синхронизации (200, 203, 206–211).
2. ✅ Все RPC-хендлеры (140 из 141, `src/net/rpc/`; RPC 125 — пустой `ret`). Неизвестные методы вызываются
   по адресу (`samp::Thiscall(0x...)`): это готовый список API для реконструкции пулов, `CRemotePlayer`,
   `CVehicle`, `CObject`, `CActor`, меню и текстдравов. Порядок аргументов в длинных вызовах (до 10 значений)
   сверен со стеком по дизассемблеру.
3. ✅ `CLocalPlayer`: вся отправка синхронизации и структуры протокола 0.3.7 (`net/SyncData.h`).
   ✅ `CLocalPlayer::Process` 0x10007270: смерть и респавн, особые действия, выбор ветки и частоты отправки.
   ✅ Спавн, смерть, выбор класса (14 функций, включая ctor `CLocalPlayer`).
   ✅ Остальное (`CLocalPlayerState.cpp`): наблюдатель, сёрфинг, цель камеры, повреждения машины, уведомления
   о посадке/высадке и уроне, интерьер, границы мира, unoccupied sync. `CLocalPlayer` готов целиком.
4. ✅ Пулы: `CPlayerPool` (+ `CPlayerInfo`), `CVehiclePool` (очередь ожидания моделей, уничтожение, unoccupied sync),
   `CObjectPool`, `CPickupPool`, `CTextDrawPool`, `CLabelPool`, `CGangZonePool`, `CActorPool`, `CMenuPool`. Полные раскладки.
5. ✅ `CRemotePlayer`: `Process`, все `Store*`, интерполяция (пешком: порог 2/2/1 м, в машине: 8/8 м и 0.5 или 2 м
   по высоте, unoccupied/прицеп: 6/6/3 м), slerp поворота, поезда, особые действия, `Spawn`, сброс состояния.
   Не перенесены 0x10014260 и 0x10014990: на них нет вызовов.

5. ✅ Сеть вокруг RakNet: шифрование, регистрация RPC, ClientCheck. `CDownloader` не нужен: в 0.3.7-R3-1 это
   мёртвый код (создаётся только в неиспользуемой 0x10011B60), как и обработчики 0x1000E860, 0x1000E8F0, 0x10011D60.

### Этап 3: GUI
✅ `CInput` и клиентские команды (40 функций).
✅ `CChat` (22 функции): D3DX вызывается через переходники samp.dll на импорт d3dx9_25, COM — по смещениям vtable (`dx::ComCall`).
✅ `CDialog` (14 функций): все 6 стилей, разбор строк и колонок (`DialogNextColumn/NextLine` — stdcall), RPC 62.
✅ `CScoreboard` (9 функций): табло, сортировка, RPC 23 (ClickPlayer), `CPlayerPool::GetScore/GetPing`.
✅ `CDeathWindow` (11 функций): окно убийств, иконки GTAWEAPON3, шрифт SAMPAUX3 для значков.
✅ `CDownloadWindow` (16 функций): окно загрузки моделей; синглтон 0x1026E8A0 раньше ошибочно считался `CSpawnScreen`.
✅ `CSampLogo` (6 функций): логотип и версия; синглтон 0x1026E8D8 раньше ошибочно считался `CHelpDialog`.
✅ `CNetStats` (окно F5) и ctor `CSrvNetStats` (Draw пустой).
✅ `CFonts` (10 функций): шрифты GUI, вывод текста с тенью.
✅ `CObjectEdit` (24 функции): редактор объектов, RPC 116/117.
✅ `CObjectSelection` (SelectObject, RPC 27) и `CTextDrawSelection` (SelectTextDraw, RPC 83).
Дальше: отладочная панель 0x1026E89C.
`CChat`, `CInput`, `CDialog`, `CScoreboard`, `CDeathWindow`, `CDownloadWindow`, `CSampLogo`, `CNetStats`,
`CObjectEdit/Selection`, `CFonts`. Все они завязаны на DXUT GUI, поэтому до этапа 5 продолжают вызывать оригинальный DXUT.

### Этап 4: game-слой
✅ `CEntity` (47 функций, 0x1009E400–0x1009F6D0): game/CEntity.cpp. Не перенесены 0x1009E630 (сглаживание скорости) и 0x1009F0E0 (матрица из углов) — без вызовов; 0x1009F360 (SEH) и 0x1009F730 (свободная).
✅ `CCamera` (15, game/CCamera.cpp) и `CGame` блок 1 (22, 0x1009F850–0x1009FEB6, game/CGame.cpp). Не перенесены переходники `mov eax, GTA; jmp eax` 0x1009F750–0x1009F840 (CFont GTA).
✅ `CGame` блок 2 и `CAudio` (72, game/CGameWorld.cpp).
✅ `CGame` блок 3 (14, game/CGameFrame.cpp): naked-перехватчики GTA и SEH-функции. `CGame` закрыт, кроме 0x100A0870 (таблица имён без вызовов) и переходников `mov eax, адрес; jmp eax`.
✅ `CObject` часть 1 (31, game/CObject.cpp, 0x100A7520–0x100A8880).
✅ `CObject` часть 2 (11, game/CObjectProcess.cpp). `CObject` закрыт; 0x100A9890–0x100A9BE0 — помощники патчей памяти, не `CObject`.
✅ `CPlayerPed` часть 1 (45, game/CPlayerPed.cpp, 0x100AB1C0–0x100ABF00).
✅ `CPlayerPed` часть 2 (33, game/CPlayerPedState.cpp, 0x100ABFC0–0x100ACB50).
✅ `CPlayerPed` часть 3 (34, game/CPlayerPedActions.cpp, 0x100ACBB0–0x100AD9D0).
✅ `CPlayerPed` часть 4 (39, game/CPlayerPedAnim.cpp, 0x100AD9E0–0x100AE990).
✅ `CPlayerPed` часть 5 (15, game/CPlayerPedWeapons.cpp, 0x100AE9F0–0x100AF820).
✅ `CPlayerPed` часть 6 (12, game/CPlayerPedAttachments.cpp, 0x100AFA40–0x100B0A60). `CPlayerPed` закрыт.
✅ Помощники RenderWare (71, game/util/RwHelpers.cpp, 0x100B0B60–0x100B1A40) + `CPlayerPed::ScalarDelete`.
✅ Помощники игрового слоя, часть 1 (39, game/util/ScriptAndTasks.cpp, 0x100B1A80–0x100B2410).
✅ `CTextDraw` (9, game/CTextDraw.cpp, 0x100B2440–0x100B2E50).
✅ Помощники игрового слоя, часть 2 (42, game/util/TxdAndPools.cpp, 0x100B2FF0–0x100B3570).
✅ Помощники игрового слоя, часть 3 (43, game/util/ModelInfo.cpp, 0x100B3590–0x100B4010).
✅ Помощники игрового слоя, часть 4 — математика (44, game/util/VectorMath.cpp, 0x100B4020–0x100B4F50).
✅ Помощники игрового слоя, часть 5 (45, game/util/GameUtils.cpp, 0x100B4FA0–0x100B5FF0).
✅ `CVehicle`, часть 1 (24, game/CVehicle.cpp, 0x100B6030–0x100B6C10: помощники, 2DFX кастомных моделей, первые методы).
✅ `CVehicle`, часть 2 (31, game/CVehicleState.cpp, 0x100B6C40–0x100B7570: сирена, шасси, маркер, шины, повреждения, прицепы).
✅ `CVehicle`, часть 3 (22, game/CVehicleTuning.cpp, 0x100B75C0–0x100B7B00: фары, высадка, тюнинг, номерной знак, наклон байка).
✅ `CVehicle`, часть 4 (6, game/CVehicleCreate.cpp: ctor 0x100B7B30, dtor 0x100B8050, Add/Remove, SetEngineState). `CVehicle` готов.
Регион 0x100B82D0–0x100BD040 (разбор DFF/TXD/коллизий своих моделей) и куча на VirtualAlloc за ним — мёртвый код
R3-1: вызывается только из `CDownloader` (0x1000DCD0, 0x1000C120). Пропущен. Живые функции ищет `tools/liveness.py`.
✅ Живые остатки игрового слоя, часть 1 (36, game/FontMenuPad.cpp: CFont, патчи GTA, цвета игроков, пады, `CMenu`, GetModelInfo).
✅ `CActorPed` (20, game/CActorPed.cpp) и контекст игроков (29, game/PlayerContext.cpp: камера/прицел/навыки по педам,
поиск анимаций, RemoveBuildingForPlayer).
✅ Контроль целостности пулов, отладочный режим «Vehicle Select» и отладочный скрипт (17, game/DebugMode.cpp).
✅ Живые остатки, часть 2 (13, game/GameMisc.cpp: огонь по своим, ручной двигатель/фары, папки пользователя, туман, /quit).
✅ Модуль main, часть 1 (13, main/SampMain.cpp: watchdog, командная строка, главный цикл/хук рендера, шрифты, GUI DXUT).
Исправлено: обёртка `samp::watchdog::Reapply` вызывала stdcall-функцию как cdecl.
✅ InitSamp 0x100C5020 и DllMain 0x100C5950 (main/SampInit.cpp).
✅ 0x100C5EB0 — создание диалогов DXUT (main/SampInit.cpp). Игровой слой (0x1009C000–0x100C6000) реконструирован
целиком, кроме классов исключений std 0x100B93D0 (из исходников).
✅ `CConfig` целиком (19, core/CConfig.cpp: разбор/запись sa-mp.cfg).
✅ `CLabelRenderer`, `CChatBubble`, `CKeyHelp`, `CSnapshot::Init` (11, gui/Labels.cpp). Архив samp.saa и TEA
(0x10063A30–0x10065450) в R3-1 не используется: вызов загрузки архива в DllMain вырезан — пропущен.
✅ `CAudioStream` (8, audio/CAudioStream.cpp: BASS, метаданные ICY/OGG, громкость от расстояния).
✅ `CPlayerTags` (ники, иконка AFK, полоски HP/брони), обходы игроков, скриншот 0x10074EB0 и Present прокси-устройства
0x10075020 — весь GUI за кадр, RPC 119 ClickMap из меню (17, gui/PlayerTags.cpp).
✅ `CLicensePlate` (0x1026E8E8), `CObjectEditPanel` (0x1026E89C, панель "Transform": ползунки X/Y/Z), GetCursorRay,
SaveRenderTarget (20, gui/PlateAndEditPanel.cpp).
✅ Прокси IDirect3DDevice9 (vtable 0x100ED8C8: 113 переходников + Reset/EndScene/SetTransform/SetTexture/
CreateDepthStencilSurface), потеря/восстановление ресурсов 0x100C47D0/0x100C4A30, CScoreboard::Close,
CMaterialTextGenerator ctor/OnLost/OnReset (127, gui/D3DProxy.cpp).
✅ core/Util.cpp (FindPlayerPed, ScmEvent, WordWrap, материалы CreateObject, ExceptionFilter…) и gui/WndProc.cpp
(WndProc 0x10060EE0 — её не было в экспорте Ghidra, клавиши F6–F9/T/Esc, колесо, Alt+Enter, путь скриншота).
Инвентаризация по уточнённым границам: `tools/list_unrebuilt.py` (int3-выравнивание + указатели в данных) — экспорт
Ghidra пропускал функции. Осталось своего (кроме RakNet/ttmath/DXUT/std):
- ✅ CArchiveFS / samp.saa (88, archive/ArchiveFS.cpp): архив открыт и загружен в игре (Open вызывает DllMain;
  в bin/samp.dll вызов затёрт NOP'ами), через него ищутся файлы GTA; подпись CryptoAPI, XTEA, дерево записей;
- ✅ перехваты kernel32 (CreateFileA/ReadFile/GetFileSize/SetFilePointer/CloseHandle/GetFileType, ShowCursor; 18,
  archive/FileHooks.cpp): ставит DllMain (в bin/samp.dll вызов затёрт NOP'ами), файлы архива — виртуальные дескрипторы;
  MD5 0x10062940–0x10063360 — эталон RSA (библиотека);
- блок 0x100A2230–0x100A5780 — хуки samp в коде GTA (ставит 0x100A5BC0 из потока инициализации 0x100C4300 —
  живой; старая liveness его не видела): ✅ часть A 0x100A2210–0x100A2F96 + пады 0x100A6B80/6BC0/6C20 (13,
  game/hooks/ContextSwapHooks.cpp: обработка педа/машины удалённого игрока в его контексте); ✅ часть B 0x100A2FA0–0x100A36C1
  (16, game/hooks/PedHooks.cpp: посадка/высадка, урон педам, выход с задержкой, вставки в код GTA); ✅ часть C
  0x100A36D0–0x100A3AB0 (18, game/hooks/MiscHooks.cpp: туман, CPed::Say, gang zones, пикапы, тексты меню, rand); ✅ часть D
  0x100A3AC0–0x100A4429 + 0x1009C940 (20, game/hooks/RenderAndAnimHooks.cpp: анимации, растр samp, рендер объектов, наручники,
  фары, камера в машине, удалённые игроки, RemoveBuilding); ✅ часть E 0x100A4430–0x100A49F7 (14, game/hooks/ObjectHooks.cpp); ✅ часть F 0x100A4A00–0x100A4EE2 + 0x10002DF0 (10, game/hooks/DamageHooks.cpp); ✅ часть G 0x100A4EF0–0x100A5779 (13, game/hooks/LineOfSightHooks.cpp); ✅ часть H — установщики 0x100A5BC0/0x100A59D0/0x100A68B0, 0x100A5920, 0x100A5780, 0x100A6B60, 0x100A3650 + CMenu::GetItem/GetTitle/GetColumnTitle (10, game/hooks/HookInstallers.cpp; 0x100A57A0/5820/58B0/58D0/58E0/5990 мертвы); ✅ часть I — патчи памяти GTA: версия US/EU 0x100A9E80, перенос пулов model info 0x100AA130/180/1F0/4D0, лимиты 0x100A9D00, ожидание распаковки 0x100A9BE0, главный набор 0x100AA620, опкоды скриптов 0x100020E0 (9, game/hooks/GtaPatches.cpp; 0x100A9C50/9CB0/AA5A0 мертвы); ✅ опкоды скриптов 0x10001C10 (условие «не за рулём»), 0x10002070 + RPC ScriptEvent 0x10001CC0 (game/hooks/GtaPatches.cpp) и InitPlayerContexts 0x1009C1C0 / InitAnimTable 0x1009C7F0 (game/PlayerContext.cpp); ✅ загрузчик своих моделей 0x100A70E0–0x100A7500 (7: перенаправление массива CModelInfo*, клон ped, свои ped-модели, чанк коллизии COL3; game/FontMenuPad.cpp); ✅ main-модуль: перехватчик RwRenderStateSet 0x100C4600, thunk входа 0x100C5B00, коллбэки DXUT-диалогов 0x100C5D30–0x100C5EA0 (8, main/SampInit.cpp); ✅ прокси ID3DXFont/ID3DXSprite для цветовых кодов {RRGGBB} 0x100732B0–0x100737BB (34, gui/FontProxy.cpp); ✅ отчёт об аварии 0x1005FA20–0x10060230 (7, core/CrashReport.cpp); ✅ CHttpClient 0x100022C0–0x10002C20 + StrStrI/Base64 (14, net/CHttpClient.cpp); ✅ UpdateSurfing, CSnapshot (3), MaterialText::Generate — собственный код исчерпан; ✅ std::string MSVC 7.1 (12, core/Msvc71String.cpp); ✅ BitStream: шаблоны + ядро (28, raknet/BitStream.cpp); ✅ SHA1 (10, archive/Sha1.cpp); ✅ CheckSum + HuffmanEncodingTree (22, raknet/); ✅ GetTime + InternalPacketPool + vector ctor iterator (11); ✅ RakNetTypes + RakClient (99, raknet/); ✅ RakPeer часть 1 (46, RakPeerSettings.cpp); ✅ часть 2 + DataStructures (43, RakPeerInternals.cpp, DataStructures.h); ✅ BigTypes (24, дифф-тест против оригинала); ✅ остальной RakPeer 0x10039FE0–0x10042400 (72, RakPeerSend/4/5.cpp: RPC, бан-лист, Connect/Disconnect, Receive, ProcessNetworkPacket, RunUpdateCycle, Initialize); ✅ RSACrypt (34, RSACrypt.cpp, дифф-тест); ✅ Rand (5, дифф-тест) + ReliabilityLayer часть 1 (38, ReliabilityLayerBasics.cpp) и часть 2 — контейнеры (65, ReliabilityLayerLists.cpp), часть 3 — BPlusTree (34, ReliabilityLayerBPlusTree.cpp; дифф-тест difftest/rlayer_test.cpp), часть 4 — Send, приём, Update (18, ReliabilityLayer.cpp; дифф-тест difftest/rlayer_sim_test.cpp); ✅ DataBlockEncryptor (9, XTEA, дифф-тест difftest/encryptor_test.cpp); ✅ RPCMap, CSHA1, SocketLayer, StringCompressor (67, 0x10050EF0–0x100546C0, дифф-тест difftest/netlib_test.cpp); ✅ ttmath UInt<100> и AuthKey/GPCI (56, до 0x1005F860, дифф-тест difftest/ttmath_test.cpp); ✅ RakNetStatistics и статические данные RakClient (4); живой код RakNet исчерпан, ✅ DXUT, части 1–4 (78 + 64 + 15 + 45, src/dxut): Control/Static/Button/Slider/ScrollBar, CDXUTDialog, отрисовка, менеджер ресурсов, CGrowableArray, ListBox, CUniBuffer, EditBox; дальше IMEEditBox и остальной DXUT, CRT, DXUT/CRT;
- 0x100A5BC0 (3312 байт), 0x100AA620 (2976 байт) и их поддеревья, 0x1009C1C0/0x1009C7F0/0x1009C940;
- цепочка отчёта о падении/HTTP 0x10001CC0–0x10002C20, 0x1005FA20–0x10060230 (фильтр SetUnhandledExceptionFilter);
- CMaterialTextGenerator::Generate 0x100701C0, CSnapshot 0x1006B9D0/0x1006BC50/0x1006C240, 0x100732B0/0x100733F0.
SHA1 0x10063360–0x10063BB0 — ✅ archive/Sha1.cpp., затем замена RakNet/DXUT/std исходниками. Классы исключений 0x100B93D0 — std, из исходников.
`CGame`, `CPlayerPed`, `CVehicle`, `CObject`, модели, анимации, камера, патчи памяти GTA (в `main` и `game/Game`).
Типы движка GTA SA бери из `D:\gta-reversed` (те же адреса gta_sa.exe 1.0 US). Объявления совпадают,
поэтому их можно подключить как заголовки.

### Этап 5: библиотеки → standalone
1. **RakNet.** SA-MP использует RakNet 2.x эпохи `PlayerID` (до `SystemAddress`) со своими изменениями:
   - собственная нумерация ID пакетов (см. `raknet/RakClient.h`);
   - шифрование датаграмм XOR-таблицей, зависящей от порта сервера;
   - challenge/response ключа клиента (пакет `ID_AUTH_KEY` = 12, обработчик 0x10009D90);
   - RPC по целочисленным ID (`RegisterAsRemoteProcedureCall(int*, handler)`).
   Источники совместимой реализации: серверная RakNet из open.mp (компонент LegacyNetwork) и открытые
   клиентские реализации протокола 0.3.7. Ориентир для проверки — дизассемблер в диапазоне 0x1001F100–0x10057F00.
2. **DXUT.** Взять `DXUT/Core` и `DXUT/Optional/DXUTgui*` для D3D9 из DirectX SDK June 2010 и перенести правки SA-MP
   (кастомная текстура `sampgui.png`, IME). Сверять с диапазоном 0x10075750–0x1009C000.
   ✅ Весь живой код DXUT реконструирован (`src/dxut/`, части 1–6). Диалог настроек, перечисление устройств и CheckBox/RadioButton/ComboBox мертвы.
3. **ttmath.** Подключить заголовки, нужна только версия, совместимая по поведению с `ttmathuint` (UInt<N>).
4. ✅ Самостоятельная `samp.dll` (`standalone/`, цель `samp`) работает в игре без оригинала, с раскладкой адресов оригинала.
   Осталось по желанию: убрать `samp::Var/Thiscall/Cdecl`, глобалы сделать настоящими
   переменными, `DllMain` должен повторять оригинальный (EP 0x100CC4D0 → инициализация + хук игрового цикла).

## Критерий готовности функции
- Семантика 1:1 с оригиналом (те же поля, побочные эффекты, порядок вызовов).
- Структуры защищены `VALIDATE_SIZE/OFFSET`.
- Поведение в игре с хуком и без него не отличается.
- В `analysis/inventory.csv` у функции статус `reversed` (обновляется `tools/split_modules.py`).

## Важно
SA-MP — проприетарный продукт. Реконструкция для совместимости и обучения — обычная практика (так же
устроены gta-reversed и open.mp), но распространение результата — отдельный юридический вопрос.
Оригинальные бинарники и их декомпиляцию в публичный репозиторий не кладут.
