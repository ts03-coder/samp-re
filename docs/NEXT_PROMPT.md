# Промт для наступного агента

Скопіюй усе нижче лінії в нову сесію.

---

Ти продовжуєш реверс `samp.dll` (SA-MP 0.3.7-R3-1) у C++23/MSVC-хуки `samp-re.asi`. Робоча тека: `D:\samp.dll`.
Відповідай українською, коротко.

**Спершу прочитай повністю `D:\samp.dll\docs\HANDOFF.md`.** Там мета, конвеєр перевірки, тест у грі та пастки. Це обов'язкові правила.
Взірці стилю: `samp-re/src/game/hooks/GtaPatches.cpp`, `samp-re/src/game/PlayerContext.cpp`.

## Завдання
Блоки `0x100A70E0–0x100A7520` і `0x100C4600–0x100C5EA0` уже зроблено. Візьми наступні живі з `python -P tools/list_unrebuilt.py`,
власний код samp вичерпано (див. HANDOFF §2): у list_unrebuilt лишились лише бібліотеки, однобайтові ret і jmp-переходники. Фаза заміни бібліотек почалась: std::string, BitStream (повністю), SHA1, CheckSum, HuffmanEncodingTree, GetTime, InternalPacketPool, RakNetTypes, RakClient і весь RakPeer (RakPeerSettings–5.cpp, шаблони DataStructures.h), BigTypes, RSACrypt, Rand, весь ReliabilityLayer (частини 1–4), DataBlockEncryptor, RPCMap, CSHA1, SocketLayer, StringCompressor, ttmath, AuthKey/GPCI і RakNetStatistics готові (HANDOFF §2, журнал §7). Живий код RakNet вичерпано. DXUT ч.1–6 (прості елементи GUI 78; діалог, малювання, менеджер ресурсів 64; ListBox 15; CUniBuffer і EditBox 45; IMEEditBox 52; DXUTState, таймер, кеш, пошук файлів 63) готові. DXUT закрито, Detours 1.5 (30) теж; CRT не відновлюємо. Далі — перевірка в грі з дозволу користувача і решта 0x10032xxx–0x10037920 (список: `python -P tools/list_unrebuilt.py --lib`), потім DXUT/CRT. Старий опис блоку — для прикладу формату:
- `0x100A70E0`, `0x100A7170`, `0x100A71F0`, `0x100A72A0`, `0x100A7340`, `0x100A7430`, `0x100A7500`;
- сусідні `game::GetModelInfo`, `CloneAtomicModelInfo`, `LoadModelTxd` і `LoadCustomObjectModel` уже готові, подивись, у якому вони файлі, і додай нові туди ж;
- спершу перевір, чи функція жива: `python -P tools/list_unrebuilt.py`. Мертві не відновлюй, а перелічи в коментарі на початку файлу.
Якщо блок закрито і все перевірено, бери далі зі списку `list_unrebuilt.py`: `0x100C4600`, `0x100C5D30–0x100C5EA0`, потім решту.
Мертвий код не відновлюй.

## Робочий цикл на кожну функцію
1. `python -P tools/disasm_range.py <start> <end>`: дизасм з іменами й рядками. `tools/disasm_raw.py` дає точний дизасм, `tools/list_functions.py` — список функцій із розмірами, `tools/disasm_gta.py` — дизасм gta_sa.exe.
2. Прочитай asm повністю. Визнач конвенцію виклику (`ret N`, хто чистить стек), що лежить в ecx, порядок аргументів, і чи використовується повне значення eax на виході.
3. Пиши 1:1:
   - ті самі виклики в тому самому порядку, ті самі умови;
   - **без** зайвих перевірок на null;
   - **без** макросів, які генерують тіла функцій;
   - інші функції samp викликай через `samp::Cdecl/Stdcall/Thiscall<R>(0xADDR, …)` з коментарем-іменем.
4. Глобальні змінні samp читай і пиши тільки через `G<T>(0x10……)`, тобто через `samp::VA`. Адреси GTA пишуться як є.
   **Ніколи** не пиши сирі адреси samp у naked asm: передай значення в C++-тіло.
5. Для інсталяторів патчів є генератори:
   - `tools/gen_patches.py`: «VirtualProtect → запис → відновлення захисту»;
   - `tools/gen_unprotect.py`: «VirtualProtect без відновлення».
   Розгалуження US/EU (`0x1026E870`) оформлюй вручну.
6. Зареєструй хук через `RH_FN` або `RH_METHOD` у функції `Inject*()` свого файлу. Для нового файлу додай виклик у `samp-re/src/dllmain.cpp`.
   Додай `ім'я=1` у `samp-re/samp-re.ini` і скопіюй ini у `D:/Games/GTA_San_Andreas/`.

## Перевірка (усе з HANDOFF §4, жоден крок не пропускати)
Одна команда: `SCRATCHPAD=<твій scratchpad> sh tools/verify_all.sh`. Вона має завершитися з `exit 0`, а зведення наприкінці
встав у журнал без змін. Окремі кроки (build → sync → Ghidra → check_abi → check_callees → check_raw_addr →
check_void_returns → split) запускай вручну тільки для діагностики, якщо скрипт впав.

Очікування:
- `mismatches: 0`, `duplicates: 0`;
- 0 missing callees;
- `check_raw_addr` **рівно 46**. Якщо більше — прибери нові збіги або переконайся, що вони хибні й переписані;
- з `check_void_returns` нічого нового поза відомим списком.

Тест у грі: `sh tools/try_game.sh "" 60` → **GTA ALIVE / JOINED SERVER / N/N installed / 0 overwritten**.
- Якщо гра не зайшла, спершу запусти `"*"` (усі хуки вимкнено). Якщо й так не заходить, це середовище: пауза у фоні або мертвий сервер, а не баг.
- Сервер open.mp перезапускай, тільки якщо він мертвий.
- Зупиняй лише процеси, які запустив сам.

## Після успіху
Онови:
- `docs/HANDOFF.md`: прогрес «N з M», кількість хуків, розділ «Що робити далі», таблицю файлів;
- `samp-re/README.md` (рядок «Состояние»);
- `docs/ROADMAP.md` (рядок 127, ✅-запис).
Тимчасові файли клади тільки в scratchpad, у корені проєкту нічого не залишай.

## Звіт мені в кінці (обов'язково, щоб наступна перевірка була швидкою)
Наприкінці допиши в `docs/HANDOFF.md` розділ `## 7. Журнал останньої сесії`. Познач у ньому:
- таблицю «адреса → ім'я → файл → конвенція (cdecl/stdcall/thiscall/naked, ret N)»;
- які функції визнано мертвими і чому (нема xref або тільки з мертвого коду);
- місця, де ти **не впевнений**: здогадки щодо імен, неочевидні гілки, float-константи (вказуй бітове значення, як `0x3EAAAA9F`), порядок аргументів;
- точні результати перевірок: числа з `check_abi`, `check_callees`, `check_raw_addr`, `split`, а також рядок `hooks: N/N installed` і `0 overwritten` з `D:\Games\GTA_San_Andreas\samp-re.log`;
- що не вдалося або пропущено.

Не пиши «все перевірено», якщо якийсь крок не запускався. Так і напиши: «не запускав X».
