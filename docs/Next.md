# Next.md — продовження в новому чаті

Скопіюй цей файл (або скажи «прочитай D:\samp.dll\docs\Next.md») у нову сесію.

---

Ти продовжуєш реверс `samp.dll` (SA-MP 0.3.7-R3-1) у C++23/MSVC-хуки `samp-re.asi`. Робоча тека: `D:\samp.dll`.
Відповідай **українською**, коротко. Користувач керує короткими командами («Далі», «Продовжуй»).

## 0. Спершу прочитай
1. `D:\samp.dll\docs\HANDOFF.md` повністю: мета, конвеєр перевірки, пастки, кроки 1–10 фази бібліотек.
2. `D:\samp.dll\docs\NEXT_PROMPT.md`: робочий цикл на кожну функцію.
3. Пам'ять: `C:\Users\the_16bit\.claude\projects\D--samp-dll\memory\` (MEMORY.md та файли).

## 1. Правила користувача (обов'язкові)
- **Гру не запускати** (`tools/try_game.sh`) без прямої команди користувача. Статична перевірка дозволена завжди.
- **Не комітити й не пушити** без прохання. У комітах і PR **не** додавати `Co-Authored-By: Claude` / «Generated with Claude Code».
- Жодних згадок сторонніх тестових серверів (раніше використаного RP-проєкту) у репозиторії.
- Мертвий код (без викликів) не відновлювати.
- Зупиняти лише ті процеси, які запустив сам.

## 2. Стан на 2026-12-18
- Репозиторій: `D:\samp.dll` (git, гілка main), публічний https://github.com/ts03-coder/samp-re.
  - На remote один коміт (історію переписано 2026-12-23).
  - **Уся робота над RakNet після нього не закомічена**, `git status` показує ~35 змінених і нових файлів.
- Власний код samp вичерпано: 1985 з 2286. Цей лічильник рахує лише власний код і на бібліотеках не змінюється.
- Фаза бібліотек, готово (у грі ставиться **3025 хуків**):

  | Файл | Що |
  |---|---|
  | `core/Msvc71String.cpp` | std::string MSVC 7.1 |
  | `raknet/BitStream.cpp` | BitStream повністю |
  | `archive/Sha1.cpp` | SHA1 |
  | `raknet/CheckSum.cpp`, `raknet/HuffmanEncodingTree.cpp` | контрольна сума, дерево Хаффмана |
  | `raknet/GetTime.cpp`, `raknet/InternalPacketPool.cpp`, `core/CompilerHelpers.cpp` | таймер, пул пакетів, vector ctor iterator |
  | `raknet/RakNetTypes.cpp` | PlayerID / NetworkID (11) |
  | `raknet/RakClient.cpp` | весь RakClient (88) |
  | `raknet/RakPeer.h` | розкладка RakPeer 0xDDE і RemoteSystemStruct 0xC69 |
  | `raknet/RakPeerSettings.cpp` | фабрика, пакети, прості методи RakPeer 0x10037170–0x100385A0 (46) |
  | `raknet/DataStructures.h` + `raknet/RakPeerInternals.cpp` | шаблони List/Queue/SingleProducerConsumer та службові методи 0x10038690–0x10039360 (43) |
  | `raknet/RakPeerSend.cpp`, `RakPeerConnection.cpp`, `RakPeer.cpp` | решта RakPeer 0x10039FE0–0x10042400 (72): RPC, бан-лист, ctor/dtor, Connect, Receive, ProcessNetworkPacket, RunUpdateCycle, Initialize |
  | `raknet/RSACrypt.h` + `raknet/RSACrypt.cpp` | RSA: шаблони big:: і RSACrypt<u256> (34), диф-тест `tools/difftest/rsacrypt_test.cpp` |
  | `raknet/BigTypes.cpp` | довга арифметика RSA u128/u256/u512 (24) |
  | `raknet/Rand.cpp` | RakSleep, MT19937 (5), диф-тест `tools/difftest/rand_test.cpp` |
  | `raknet/ReliabilityLayer.h` + `raknet/ReliabilityLayerBasics.cpp` | розкладка RL 0x702, прості методи й шаблони полів (38) |
  | `raknet/ReliabilityLayerLists.cpp` | RangeList, OrderedList, SplitPacketChannel, LinkedList, IsDataWaiting (65) |
  | `raknet/ReliabilityLayerBPlusTree.cpp` | BPlusTree resendList, MemoryPool, RangeList::Deserialize (34); диф-тест частин 1–3 `tools/difftest/rlayer_test.cpp` |
  | `raknet/ReliabilityLayer.cpp` | сам ReliabilityLayer: Send, прийом, Update, GenerateDatagram, розбиття пакетів (18); диф-тест усього класу `tools/difftest/rlayer_sim_test.cpp` |
  | `raknet/DataBlockEncryptor.h` + `.cpp` | шифрування датаграм, XTEA (9), диф-тест `tools/difftest/encryptor_test.cpp` |
  | `raknet/RPCMap`, `raknet/CSHA1`, `raknet/SocketLayer`, `raknet/StringCompressor` | таблиця RPC (6), SHA-1 (8), сокети + SimpleMutex (11), StringCompressor/StringTable (42); диф-тест `tools/difftest/netlib_test.cpp` |
  | `raknet/TTMath`, `raknet/AuthKey` | ttmath UInt<100> і винятки (50), AuthKey/GPCI (4); диф-тест `tools/difftest/ttmath_test.cpp` |
  | `raknet/RakNetStatistics` | operator+= і StatisticsToString (2); диф-тест `tools/difftest/rakstats_test.cpp` |

- Останній `verify_all`: 0 розбіжностей, 0 дублікатів, 0 проблем з викликами, raw 46, void 0.
- Перевірено в грі 2026-12-18: заходить на сервер, `hooks: 2381/2381 installed`, 0 overwritten. Rand, ReliabilityLayer*, InternalPacketPool::GetPointer, DataBlockEncryptor, RPCMap, CSHA1, SocketLayer, StringCompressor, TTMath, AuthKey, RakNetStatistics, 2 методи RakClient, 2 std::string і DXUT, Detours (644) у грі ще не перевірялись.
  Тест у грі — тільки коли користувач скаже. omp-server (`testserver/Server/omp-server.exe`) запускай, лише якщо він не живий.
- Журнал останньої сесії — HANDOFF §7.

## 3. Наступне завдання: перевірка в грі
DXUT закрито повністю: частини 1–6 (78 + 64 + 15 + 45 + 52 + 63 хуки, `src/dxut/`) готові — HANDOFF §2 кроки 20–25, там же список того, що лишилося. Живі функції DXUT дає
`tools/list_unrebuilt.py --lib` з діапазоном own=[(0x75750,0x9C000)]; методи з vtable CheckBox/RadioButton/ComboBox — мертві.
CRT розібрано (HANDOFF крок 26): сам CRT не відновлюємо, стороння там лише Detours 1.5 — 30 хуків, `src/detours/`.
Перевірено в грі 2026-12-22: 3025/3025 хуків, 0 overwritten; подробиці й рідкісне зависання CdStream самої GTA — у docs/HANDOFF.md. Інструмент — `samp-mcp/` (README там же).

Самостійна `samp.dll` без оригіналу працює в грі (HANDOFF крок 27: збирання, запуск, що не перевірено).
Диф-тести: `tools/difftest/dxutgui_test.cpp`, `tools/difftest/dxutdialog_test.cpp`, `tools/difftest/dxutlistbox_test.cpp`, `tools/difftest/dxuteditbox_test.cpp`, `tools/difftest/dxutime_test.cpp`, `tools/difftest/dxutstate_test.cpp`, `tools/difftest/detours_test.cpp` (команди збирання — на початку файлів).
Живий код RakNet (0x1001F000–0x1005F900) закрито повністю, HANDOFF §2 кроки 1–19. Що `tools/list_unrebuilt.py --lib` ще показує —
мертве або порожнє (причини в кроках 18 і 19).
- RakPeer звертається до ReliabilityLayer через `samp::Thiscall` за адресами (RakPeer.cpp, анонімний namespace) —
  тепер можна замінити на прямі виклики.
- Чисті функції перевіряй диференційним тестом (див. §4, `tools/difftest/rsacrypt_test.cpp` — приклад з seedMT для випадковості).

## 4. Прийоми, напрацьовані в цій фазі
- Хуки методів: `RH_METHOD("Ім'я", 0xADDR, &raknet::Клас::Метод)`, **завжди з повним простором імен**.
  Структура з хукнутими методами не повинна бути в анонімному namespace.
- RakNet зібраний з `#pragma pack(1)`. Вкладені BitStream у packed-структурах тримай як `uint8_t[0x111]` + `reinterpret_cast`, бо наш `BitStream` має sizeof 0x114.
- Методи інтерфейсу RakClient мають `this` = об'єкт + 0xDDE (клас `RakClientIface`). Thunk'и `sub ecx,0xDDE; jmp` хукаються окремо.
- Шаблони: інстанцирування хукаються через псевдонім `using X = Tmpl<Arg>;` і `&raknet::X::Метод`.
  `check_abi` сам перетворює псевдонім на декороване ім'я (функція `mangle_arg`).
- `check_callees` текстовий: виклик має бути видно в тілі як `Ім'я(`. Функцію, передану як аргумент, пиши як `&ns::Ім'я`.
  Він зараховує `a == b` як виклик `operator==`. Thunk, якого немає в експорті Ghidra, додавай у `OSIZE.setdefault` в `check_abi.py` (або `size.setdefault` у `check_callees.py`).
- **Диференційний тест** для чистих функцій: `tools/difftest/bigtypes_test.cpp`. Код з алокаціями теж тестується: `tools/difftest/rlayer_test.cpp`
  підміняє входи CRT образу (New/Delete/malloc/free/realloc) на свої. Тестуй так усі контейнери: verify_all не бачить помилок у логіці даних.
  - 32-бітний exe вантажить `bin/samp.dll` через `LoadLibraryEx(..., DONT_RESOLVE_DLL_REFERENCES)` і порівнює оригінал з реконструкцією.
  - Збирати з PowerShell. Двома рядками нижче йде команда; перед нею обов'язково задати змінну `$d` — теку з тестом.
  - Збірка:
  ```
  $env:PATH="C:\Program Files (x86)\Microsoft Visual Studio\Installer;$env:PATH"
  cmd /c "`"C:\Program Files\Microsoft Visual Studio\18\Insiders\VC\Auxiliary\Build\vcvarsall.bat`" x86 >nul && cd /d $d && cl /nologo /std:c++latest /O2 /EHsc /I D:\samp.dll\samp-re\src test.cpp /Fe:test.exe"
  ```
- Допоміжні скрипти:
  - `python -P tools/disasm_range.py <start> <end>` — дизасм;
  - `python -P tools/list_callers.py <hex…>` — хто викликає;
  - `python tools/dump_vtable.py <vtable> <n>` — вивантаження vtable з `bin/samp.dll`.

## 5. Цикл на кожен блок
1. Дизасм, розбір, зіставлення з вихідним кодом RakNet 2.x.
2. Код у `samp-re/src/raknet/*.cpp`, `Inject*Hooks()` і виклик у `src/dllmain.cpp`.
3. Збірка: `cd samp-re && cmake --build --preset release`. Asi копіюється в гру автоматично.
4. Записи `Ім'я=1` у `samp-re/samp-re.ini`, потім `cp samp-re.ini /d/Games/GTA_San_Andreas/samp-re.ini`.
5. `SCRATCHPAD=<scratchpad> sh tools/verify_all.sh`: очікується 0/0/0, raw 46, void 0.
6. Оновити docs/HANDOFF.md (новий «Крок N» і рядок таблиці), docs/NEXT_PROMPT.md, `docs/ROADMAP.md`, пам'ять і цей docs/Next.md.
