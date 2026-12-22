# HANDOFF: продовження реконструкції samp.dll (для іншої моделі)

> Прочитай цей файл повністю, перш ніж щось робити. Потім прочитай `docs/WORKFLOW.md`, `samp-re/README.md`
> і `docs/ROADMAP.md`. Стан на **2026-12-14**.

## 0. Спілкування з користувачем
- Користувач пише українською або російською. **Відповідай українською.**
- Команди короткі: «Далі», «Продовжуй блок», «Давай». Це означає: зроби наступну частину повністю
  (код → збірка → усі перевірки → тест у грі → оновлення документів) і коротко звітуй.
- Звіт у кінці: що відновлено (по-людськи, без асемблера), результати перевірок, лічильник «N з M», що далі.

## 1. Мета проєкту
Оригінальний `samp.dll` (SA-MP 0.3.7-R3-1, робоча копія — `bin/samp.dll`, у репозиторій не входить) реконструюється в C++23/MSVC.
Підхід гібридний: `samp-re.asi` ставить jmp-хуки на функції оригінального samp.dll і замінює їх по одній.
Кожна функція має бути **1:1 з оригіналом**: та сама поведінка, ті самі виклики, той самий ABI, а дивацтва оригіналу
збережені й прокоментовані.

**Поточна ціль користувача:** відновити ВЕСЬ власний код samp так, щоб лишилося тільки замінити RakNet, DXUT і std
(ttmath, CRT) вихідним кодом бібліотек.

**Прогрес:** 1986 з 2287 функцій (split_modules.py). Є самостійна `samp.dll` без оригіналу (крок 27). Гібрид ставить 3026 хуків (3025 із них стояли в грі 2026-12-22, без game::StartupThread; до того 2381 — 2026-12-18; Rand і ReliabilityLayer*, DataBlockEncryptor, 0x1005xxxx, RakNetStatistics, DXUT, Detours — ні), перезаписаних 0.

## 2. Що робити далі (по порядку)
1. ~~Частина G `0x100A4EF0–0x100A5779`~~ — готово (`LineOfSightHooks.cpp`, 13, перевірено в грі 2026-12-14). Наступний файл — `HookInstallers.cpp`.
   - `0x100A51E0` уже захуканий в іншому файлі, не дублюй його (check_abi покаже `duplicates`).
   - Перша функція `0x100A4EF0` перевіряє `0x10118970 == 2`, `0x1015151C`, `0x10151520` і vtable `0x863C40`.
   - Якщо діапазон великий, діли його на частини G, H… (по 10–20 функцій на файл).
2. ~~Інсталятори `0x100A5BC0`/`0x100A59D0`/`0x100A68B0`~~ — готово (`HookInstallers.cpp`, частина H, 2026-12-14; перевірено в грі:
   всі 1896 хуків, заходить на сервер, 0 overwritten). Інсталятор згенеровано зі
   скрипта `tools/gen_patches.py` (VirtualProtect-патчі → `WriteCall/WriteJmp/WriteDword`).
   ~~`0x100A9BE0`…`0x100AA620` + `0x100020E0`~~ — готово (`GtaPatches.cpp`, частина I, 9 функцій, перевірено в грі:
   1905 хуків, заходить). Патчі «VirtualProtect без відновлення → записи» генерує `tools/gen_unprotect.py`
   (`Unprotect/Fill/Poke/PatchBytes`; гілки US/EU оформлюй руками). Мертві: 0x100A9C50, 0x100A9CB0, 0x100AA5A0.
   ~~`0x1009C1C0`, `0x1009C7F0`~~ (PlayerContext.cpp) і опкоди `0x10001C10`/`0x10001CC0`/`0x10002070` (GtaPatches) — готово,
   1910 хуків, заходить. ~~`0x100A70E0–0x100A7500`~~ (завантажувач своїх моделей, FontMenuPad.cpp, 7 функцій) — готово, 1917 хуків, заходить.
   ~~`0x100C4600`, `0x100C5B00`, `0x100C5D30–0x100C5EA0`~~ (SampInit.cpp: перехоплювач RwRenderStateSet, thunk точки входу,
   коллбеки діалогів DXUT) — готово, 1925 хуків, заходить. Thunk'и, яких нема в експорті Ghidra, отримують розмір
   у `tools/check_callees.py` (`size.setdefault(...)`), інакше скан заходить у сусідній код.
   ~~`0x100732B0–0x100737BB`~~ — проксі ID3DXFont/ID3DXSprite для кольорових кодів (`gui/FontProxy.cpp`, 34) — готово,
   1959 хуків, заходить, кольоровий текст чату видно на знімку екрана. Мертві: 0x10073320, 0x100737C0–0x10073850.
   Знімок екрана під час тесту: `try_game.sh` у фоні + чекати рядок `has joined` у лозі сервера, потім CopyFromScreen.
   ~~`0x1005FA20–0x10060230`~~ — звіт про аварію (`core/CrashReport.cpp`, 7: фільтр винятків, діалог, регістри, дамп стека,
   модулі, відправка) — готово, 1966 хуків, заходить. Сам діалог у грі не перевірявся (потрібна аварія).
   ~~HTTP-клієнт `0x100022C0–0x10002C20`~~ — `net/CHttpClient.cpp` (11 методів + StrStrI 0x10017190, Base64Encode 0x100174B0,
   CLocalPlayer::GetPlayerPed 0x10002D50) — готово, 1980 хуків, заходить. Відправку звіту по мережі не перевіряли.
   Однобайтові `ret` (0x100179F0, 0x10070B70, 0x10065340) хук не вміщують — пропускати.
   ~~Останні власні~~: CRemotePlayer::UpdateSurfing 0x10014260, CSnapshot::Create{Ped,Vehicle,Object}Snapshot
   0x1006B9D0/BC50/C240 (`gui/Snapshot.cpp`), CMaterialTextGenerator::Generate 0x100701C0 (D3DProxy.cpp),
   конструктор вершини логотипа 0x10070430 — готово, 1986 хуків, заходить. Превью/тексти матеріалів у грі не перевірялись.
   Виправлено баг: CSampLogo.cpp передавав у оригінал адресу 0x10070430 без samp::VA (check_raw_addr такого не ловить —
   адреси, що передаються як дані/вказівники на функції, перевіряти очима).
   **Власний код samp фактично вичерпано.** У list_unrebuilt лишились 27: бібліотеки (BitStream ReadBit/ReadNormQuat/
   ReadVector, std::string erase/_Grow/assign/append/operator+, CSHA1 0x10063xxx), однобайтові ret і jmp-переходники
   (0x10008570 → RakNet::GetTime, 0x10069F40 → CDeathWindow::AddMessage, 0x10072B10 → DrawGizmo).
   Наступна фаза — заміна RakNet/DXUT/std/CRT вихідним кодом.
   **Фаза бібліотек, крок 1 — std::string ✅** (`core/Msvc71String.cpp`, 12 хуків): erase 0x1000AD60, _Copy 0x1000ADE0
   (у Ghidra помилково «_Grow»), _Grow 0x1000B1A0 (мертвий — у викликах вбудований), assign 0x1000B380/0x1000B470,
   insert(off,n,ch) 0x10057BF0, append 0x100617F0/0x100618E0, append(sz) 0x100619F0, operator+= 0x10061A20,
   operator+(string,sz) 0x10061A50, ~string 0x10013B30. Пам'ять — тільки crt::New/Delete samp, _Xran/_Xlen — CRT samp.
   Методи класу в namespace визначати з повною кваліфікацією (`msvc71::string* msvc71::string::f(`) і в RH_METHOD
   писати `&msvc71::string::f` — інакше check_abi/check_callees не знаходять символ/тіло.
   **Крок 2 — BitStream-шаблони ✅** (`raknet/BitStream.cpp`, 4: ctor 0x1001EFF0, ReadBit 0x100080B0, ReadNormQuat
   0x10009310, ReadVector 0x1000A040; поля BitStream тепер справжні, ядро ReadBits/WriteBits ще оригінал).
   **Крок 3 — SHA1 ✅** (`archive/Sha1.cpp`, 10: клас Paul E. Jones 0x10063360–0x10063BB0, vtable 0x100E993C;
   jmp-thunk 0x10063BB0 має явний розмір у check_callees).
   **Крок 4 — ядро BitStream ✅** (`raknet/BitStream.cpp`, ще 24: 0x1001F020–0x1001F9F0 — ctor-и, ReadBits/WriteBits,
   Read/WriteCompressed, AddBitsAndReallocate тощо; буфер лише через samp::crt). Мертві й не хукаються: 0x1001F180,
   0x1001F1C0, 0x1001F260, 0x1001F4D0 PrintBits, 0x1001F5D0, 0x1001F630, 0x1001F660/670, 0x1001F9D0.
   Перевантаження в назвах хуків пиши суфіксом: `BitStream::BitStream(data)` (check_callees його відкидає).
   Живі функції бібліотеки: `python -P tools/list_unrebuilt.py --lib` (RakNet 0x1001F000–0x1005F900). Метод із vtable
   бібліотеки живий, лише якщо на vtable посилається живий код (ctor): так відсіюються CommandParserInterface тощо
   (0x1001FB70–0x10023xxx), лишається ~630. Імен у Ghidra для RakNet немає — впізнавай за кодом RakNet 2.x.
   **Крок 5 — CheckSum + HuffmanEncodingTree ✅** (`raknet/CheckSum.cpp` 2, `raknet/HuffmanEncodingTree.cpp` 20 разом із
   Queue/LinkedList<Node*>, які використовує лише дерево). RakNet у samp.dll зібраний з упаковкою 1 (CheckSum::sum на +6,
   вузол дерева 0x11). Не перевірено в грі (гру без команди користувача не запускати).
   **Крок 6 — GetTime + InternalPacketPool ✅** (`raknet/GetTime.cpp` 2: GetTime/GetTimeNS, частота QPC у 0x10118A64;
   `raknet/InternalPacketPool.cpp` 8: пул на 64 пакети по 0x37 байт і його Queue<InternalPacket*>;
   `core/CompilerHelpers.cpp` 1: `vector constructor iterator` 0x1002C6A0). Не перевірено в грі.
   Інструменти: check_abi знає про функцію 0x1002C6D0, якої немає в експорті Ghidra (`OSIZE.setdefault`);
   check_callees шукає клас реалізації за коротким іменем (без простору імен).
   **Крок 7 — RakNetTypes + RakClient ✅** (`raknet/RakNetTypes.cpp` 11: PlayerID ==/!=/</>/ToString/SetBinaryAddress,
   NetworkID =/==/!=/</> з прапорцем peerToPeerMode 0x10118A9C; `raknet/RakClient.cpp` 88: увесь клас 0x10033910–0x10034AC6 —
   ctor/dtor, Connect, Send, RPC, Receive із перехопленням службових пакетів, пінги, статичні дані, thunk'и інтерфейсу).
   Об'єкт 0x3247 байт (pack 1): RakPeer на +0 (remoteSystemList +0x334, localStaticData +0xB), інтерфейс на +0xDDE,
   пароль +0xDE2, otherClients[32] по 0x11A на +0xEF3, seed/nextSeed/nextSeedUpdate +0x3233, localPlayerIndex +0x323F.
   Методи, що стоять у vtable 0x100E75C8 напряму, мають this = інтерфейс (клас RakClientIface), решта — через thunk
   `sub ecx,0xDDE`. RakPeer поки викликається за адресами. Не перевірено в грі.
   Інструменти: check_callees зараховує `a == b` як виклик operator==; check_abi знає thunk 0x10033AB0.
   Хуки в RH_METHOD писати з повним простором імен (`&raknet::X::Y`), інакше check_abi не знайде символ.
   **Крок 8 — RakPeer, частина 1 ✅** (`raknet/RakPeer.h` — розкладка RakPeer 0xDDE і RemoteSystemStruct 0xC69;
   `raknet/RakPeerSettings.cpp` 46: RakNetworkFactory Get/DestroyRakClientInterface, AllocPacket ×2, компаратор PlayerID,
   RakPeerInterface ctor/dtor, RemoteSystemStruct ctor/dtor і прості методи RakPeer 0x10037CC0–0x100385A0).
   RakPeer: endThreads +4, maximumNumberOfPeers +7, remoteSystemList +0x334, rpcMap +0x801, MTUSize +0xC01, usingSecurity +0xD80;
   RemoteSystemStruct: playerId +1, reliabilityLayer +0xD, staticData +0x73C, connectMode +0xC62 (8 = CONNECTED).
   UNASSIGNED_PLAYER_ID у RakPeer.cpp — своя копія 0x100FE7CC (у RakClient.cpp — 0x100FE778). Не перевірено в грі.
   **Крок 9 — RakPeer, частина 2 ✅** (`raknet/DataStructures.h` — шаблони DataStructures List/Queue/SingleProducerConsumer;
   `raknet/RakPeerInternals.cpp` 40: HandleRPCReplyPacket, GenerateSYNCookieRandomNumber, AllowIncomingConnections, ValidSendTarget,
   перевірка пакета 0x0C, List<char*>/List<PluginInterface*>, SPSC<RequestedConnectionStruct/BufferedCommandStruct/Packet*>,
   Queue<Packet*>). Інстанцирування хукаються через псевдоніми `using X = Tmpl<Arg>;` (`&raknet::X::Method`) —
   check_abi розв'язує їх у декороване ім'я шаблону (`mangle_arg`). Мертві (без викликів) 0x100385F0, 0x10038630,
   0x10038830 і зайві методи List не хукались. BufferedCommandStruct поки непрозорий (0x29 байт). Не перевірено в грі.
   **Крок 10 — BigTypes ✅** (`raknet/BigTypes.cpp` 24: довга арифметика RSA над u128/u256/u512 — порівняння, ±1,
   додавання/віднімання, зсуви, множення; + List<PlayerIDAndIndex> 3 у RakPeerInternals.cpp). У грі RSA не виконується, тому
   перевірено диференційним тестом: 32-бітний exe вантажить samp.dll з DONT_RESOLVE_DLL_REFERENCES і порівнює кожну функцію
   з оригіналом на 20 000 випадкових входів — 0 розбіжностей (харнес: `tools/difftest/bigtypes_test.cpp`, збірка через vcvarsall x86;
   для vswhere додати `C:\Program Files (x86)\Microsoft Visual Studio\Installer` у PATH). Цей прийом годиться для будь-яких
   чистих функцій бібліотек.
   **Крок 11 — решта RakPeer + RSACrypt ✅** (`raknet/RakPeerSend.cpp` 34, `RakPeerConnection.cpp` 22, `RakPeer.cpp` 16 — RPC, бан-лист,
   конструктор/деструктор, Connect/Disconnect, Receive, ProcessNetworkPacket, RunUpdateCycle, Initialize; `raknet/RSACrypt.cpp` 34 +
   `RSACrypt.h`). Діапазон 0x10039FE0–0x10042400 закрито. Перевірено в грі (2381 хук, заходить); RSA — диф-тестом
   `tools/difftest/rsacrypt_test.cpp` (0 розбіжностей). Деталі — §7.
   **Крок 12 — Rand + ReliabilityLayer, частина 1 ✅** (`raknet/Rand.cpp` 5: RakSleep, MT19937 seedMT/reloadMT/randomMT/
   frandomMT; `raknet/ReliabilityLayer.h` — розкладка ReliabilityLayer 0x702, InternalPacket 0x37, DataAndTime 0x5E0;
   `raknet/ReliabilityLayerBasics.cpp` 38: таймаути, пінг, симулятор мережі, SendBitStream, GetBitStreamHeaderLength,
   IsOlderOrderedPacket, InsertPacketIntoResendList, InitializeVariables, AddToOrderingList, FreeMemory/Reset + шаблони
   orderingList/delayList/hasReceivedPacketQueue, CircularLinkedList, Queue<InternalPacket*>::PushAtHead). У DataStructures.h додано
   List::Replace/At, Queue::Compress/ClearAndForceAllocation, CircularLinkedList. check_abi: `uint64_t` → `_K` у mangle_arg,
   розмір List::Replace 0x10043B30 задано вручну (Ghidra склеює з мертвим Size). MT перевірено диф-тестом
   `tools/difftest/rand_test.cpp` (300 сідів × 2000 чисел + несіяний стан, 0 розбіжностей). У грі не перевірено.
   Версія RakNet тут — між 2.x і 3.0: resendList — BPlusTree<u16, InternalPacket*, 32> (MemoryPool сторінок 0x151 байт),
   acknowlegements — RangeList, splitPacketChannelList — OrderedList. Ще не зроблено в 0x10043530–0x10049BB0: компаратор
   SplitPacketChannelComp 0x10043530, BPlusTree/MemoryPool/RangeList/OrderedList (0x10043C20, 0x10044160–0x10046C40),
   великі методи Send 0x100463C0, HandleSocketReceive 0x10048B10, Update 0x100493A0, GenerateDatagram 0x10047930,
   FreeThreadSafeMemory 0x100487E0, GetStatistics 0x10047290, ctor/dtor 0x100486D0/0x10049AB0 тощо.
   **Крок 13 — ReliabilityLayer, частина 2 (контейнери) ✅** (`raknet/ReliabilityLayerLists.cpp` 65): RangeList<u16>
   acknowlegements (+0x1C: Insert зі злиттям діапазонів, Serialize), OrderedList<u16, RangeNode> і List<RangeNode>
   (масив через new[] з cookie та `eh vector constructor/destructor iterator`), OrderedList<u16, SplitPacketChannel*>
   splitPacketChannelList (+0xA4), SplitPacketChannel {lastUpdateTime; OrderedList<u32, InternalPacket*>}, компаратори
   SplitPacketIndexComp/RangeNodeComp/SplitPacketChannelComp, CircularLinkedList Del/Clear/Pop, LinkedList ++,
   IsDataWaiting/AreAcksWaiting/GetResendListDataSize. InternalPacket уточнено: +0x0F orderingIndex, +0x11 splitPacketId (u16),
   +0x13 splitPacketIndex, +0x2F data. Інструменти: check_callees шукає тіло методу псевдоніма шаблону всередині
   `struct Tmpl {` і зараховує виклик методу того ж класу за самим іменем; check_void_returns шукає `void Fn(` лише в
   оголошенні свого класу (зникли старі хибні спрацювання CConfig::AddEntry тощо); check_abi: розміри переходника 0x10046A80.
   Виклики методів полів пишуться через типізоване посилання (`RangeNodeList& list = orderedList;`), щоб check_callees бачив
   клас. У грі не перевірено.
   **Крок 14 — ReliabilityLayer, частина 3 (BPlusTree) ✅** (`raknet/ReliabilityLayerBPlusTree.cpp` 34 + InternalPacketPool::GetPointer
   0x10044CC0): BPlusTree<u16, InternalPacket*, 32> resendList (сторінка ResendPage 0x151, ReturnAction 8 байт, вставка з
   віддачею сусідові, розбиття, видалення з позикою/злиттям), MemoryPool сторінок, Queue/List<ResendPage*>,
   RangeList::Deserialize 0x100475E0. Поле resendList у ReliabilityLayer тепер типізоване (ResendTree).
   **Диф-тест `tools/difftest/rlayer_test.cpp`** покриває контейнери частин 1–3 проти оригіналу: дерево (120 прогонів × 6000 операцій,
   до 2843 елементів, глибина 3), RangeList з Serialize/Deserialize, обидва OrderedList, CircularLinkedList, черги; 0 розбіжностей,
   0 незвільнених блоків. Прийом: у завантаженому образі на входи CRT (New/Delete/malloc/free/realloc) ставиться jmp на CRT
   тесту, тож оригінальний код з алокаціями працює без ініціалізації DLL.
   **Тест знайшов помилку частини 1:** CircularLinkedList::Add для другого елемента ставив `root = position` замість
   `position = root` (зіпсувало б порядок в orderingList). verify_all такого не бачить — код з логікою даних треба диф-тестувати.
   verify_all: чотири перевірки після Ghidra йдуть паралельно, check_void_returns переписано на один прохід (той самий
   результат, 12 с замість ~4 хв); увесь прогін ~2 хв.
   **Крок 15 — ReliabilityLayer, частина 4 (сам клас) ✅** (`raknet/ReliabilityLayer.cpp` 18): ctor/dtor, FreeThreadSafeMemory,
   Send, Receive, GetStatistics, GenerateDatagram, Update (пропускна здатність за гістограмою втрат),
   HandleSocketReceiveFromConnectedPlayer, серіалізація InternalPacket, SplitPacket/InsertIntoSplitPacketList/
   BuildPacketFromSplitPacketList, підтвердження. ReliabilityLayer закрито. Поля _unk0xx у ReliabilityLayer.h названо
   (nextAckTime, histogram*, availableBandwidth, sendPacketCount…), часи — int64_t (порівняння зі знаком).
   **Диф-тест `tools/difftest/rlayer_sim_test.cpp`** (аргументи: seed, кількість прогонів): два вузли на оригінальному й нашому коді
   отримують ті самі команди; втрати, дублі, перестановки, пошкоджені датаграми, шифрування, симулятор мережі, довільний стан
   гістограми. Порівнюються датаграми, виклики плагіна, прийняті дані, стан об'єкта й баланс пам'яті. 520 прогонів —
   0 розбіжностей; 8 навмисних помилок у коді тест зловив усі. У грі не перевірено.
   Особливості оригіналу, збережені як є: Send пропускає priority == 4 (вихід за sendPacketSet[4]); частина пакетів губиться
   (дублікати частин розбитого пакета), однаково в обох. Єдина відмінність: після невдалого читання заголовка оригінал пише в
   reliability неініціалізований байт стека (0x10044F73), ми — 0; пакет одразу йде в пул, поле ніхто не читає.
   **Крок 16 — DataBlockEncryptor ✅** (`raknet/DataBlockEncryptor.h/.cpp` 9; клас CheckSum винесено в `raknet/CheckSum.h`).
   Замість Rijndael — XTEA, 32 раунди, дельта 0x9E3779B9 схована як Var(0x10102220) ^ 0x5E94A3CF, слова ключа — окремі байти key[0..3].
   Особливості оригіналу, збережені як є: SetKey ігнорує ключ (лише прапорець), тож key[] — неініціалізована пам'ять; Decrypt читає
   суму й доповнення з output (працює лише на місці) і не перевіряє доповнення, довше за дані: якщо сума зійшлась, memmove
   отримує від'ємну довжину. Не реконструйовано: ret 0x10024E90 і перехідник 0x10056240.
   Диф-тест `tools/difftest/encryptor_test.cpp`: 200 000 ітерацій, 0 розбіжностей, 8 з 8 навмисних помилок зловлено. У грі не перевірено.
   **Крок 17 — 0x10050EF0–0x100546C0 ✅** (67 хуків): `raknet/RPCMap` 6, `raknet/CSHA1` 8, `raknet/SocketLayer` 11 (разом із
   SimpleMutex), `raknet/StringCompressor` 42 (StringTable, Map<int, HuffmanEncodingTree*>, OrderedList). Імпорти — через IAT samp.dll
   (`Import<T>(iat, ...)` у SocketLayer.cpp). Мертве й статичний ctor/dtor SocketLayer (WSAStartup/WSACleanup) перелічено на початку файлів.
   Особливості оригіналу, збережені як є: CreateBoundSocket ігнорує blockingSocket і не закриває сокет після помилки; повторна
   реєстрація RPC губить старий вузол; StringTable завжди порожня; BitStream губить копію рівно 256 байтів.
   Диф-тест `tools/difftest/netlib_test.cpp` (WinSock у IAT замінено заглушками з журналом): 0 розбіжностей, 13 з 13 навмисних помилок
   зловлено. У грі не перевірено. Імена хуків — без пробілів: Ghidra відкидає їх, і verify_all зупиняється на етапі ghidra.
   **Крок 18 — 0x100550B0–0x1005F860 ✅** (56 хуків, блок 0x1005xxxx закрито): `raknet/TTMath` 50 — ttmath 0.9 UInt<100> (3200 біт,
   множення Карацуби 100→50→25→13/12→7/6→4/3 слова) і винятки std::logic_error/runtime_error, ttmath::RuntimeError; `raknet/AuthKey` 4 —
   GenerateAuthKeyResponse, GenerateGPCI; `core/Msvc71String` +2 (string(const char*), erase(iterator, iterator)).
   GPCI: SHA-1 ключа (рядок gta_sa.exe 0xC9236C), пари бітів у кожному півбайті впорядковано, ×1001 (без CNetGame ×1000), hex.
   Відповідь на AuthKey залежить від файлу 0xBADDEA6B у samp.saa і 20 байтів коду gta_sa.exe з 0x4D3AA0; без педа не пишеться зовсім.
   Мертве: 0x100550B0–0x10056F50 (TCPInterface/TelnetTransport, фабрики без викликачів), Mul1/Mul2/Mul3 і ReferenceError у ttmath.
   `list_unrebuilt.py --lib` і далі показує їх живими: перше — через суміжні vtable, друге — бо 0x1005F6E0 (без викликачів) немає серед
   початків функцій. Диф-тест `tools/difftest/ttmath_test.cpp`: 0 розбіжностей, 13 з 16 навмисних помилок зловлено, решта 3 рівнозначні оригіналу (поріг швидкого множення, tidy короткого рядка, XOR константою 100 разів). У грі не перевірено.
   check_abi розуміє числові аргументи шаблонів, check_void_returns — псевдоніми шаблонів.
   **Крок 19 — лишки 0x10032xxx–0x10037920 ✅** (4 хуки, живий код RakNet вичерпано): `raknet/RakNetStatistics` 2 — operator+= і
   StatisticsToString; RakClient::Get/SetStaticClientData (0x100349A0, 0x10034A00) були написані раніше, але без RH_METHOD.
   Помилки оригіналу, збережені: operator+= додає до acknowlegementsSent не те поле; verbosity 2 друкує 64-бітні числа через %u.
   Не реконструйовано дерево NetworkID (0x10032230–0x10032C80, 14 функцій): створюється до хуків, завжди порожнє; і порожній
   ~DataBlockEncryptor 0x10024E90. `list_unrebuilt.py --lib` їх і далі показує.
   Диф-тест `tools/difftest/rakstats_test.cpp`: 0 розбіжностей (крім молодшого біта денормалізованих double: x87 округлює двічі),
   усі навмисні помилки зловлено. У грі не перевірено.
   **Крок 20 — DXUT, частина 1: прості елементи GUI ✅** (78 хуків, `src/dxut/`): `DXUT.h` (структури, pack 1), `StrSafe` 7,
   `BasicControls` 47 (кольори, елементи, події й фокус діалогу, Control, Static, Button), `SliderAndScrollBar` 24 (Slider, ScrollBar).
   Довідка — DXUT з DirectX SDK June 2010 (Samples/C++/DXUT/Optional), але в samp старіша версія з правками SA-MP: подія 0x102 при
   натисканні кнопки, повзунок після відпускання миші повертається в 0 і може мати свій колір (+0x76/+0x77).
   vtable лишається з образу (об'єкти ставлять її адресу, виклики через VCall). Не відновлено: CheckBox, RadioButton, ComboBox —
   їх ніхто не створює, хоча `list_unrebuilt.py` показує частину їхніх методів через vtable.
   Диф-тест `tools/difftest/dxutgui_test.cpp` (обидві версії на тій самій пам'яті, vtable підмінюється на наші). У грі не перевірено.
   **Крок 21 — DXUT, частина 2: діалог, малювання, ресурси ✅** (64 хуки): `Manager` 31 (CGrowableArray<T> для 8 типів — шаблон у `DXUT.h`,
   хуки через аліаси IntArray/ControlArray/…; CDXUTDialogResourceManager), `Dialog` 25 (створення, Add*, фокус, MsgProc, SetElement),
   `DialogDraw` 8 (OnRender, DrawRect/Sprite/Text, InitDefaultElements з координатами sampgui.png).
   Правки SA-MP: шрифти загортаються в проксі 0x100EA3B8, розмір і накреслення беруться з налаштувань гри, клік або клавіша знову вмикають
   m_bKeyboardInput. Дивина оригіналу: DrawText без шрифту викликає CreateFont з індексом шрифту діалогу, а не кешу.
   Мертве (не відновлено) перелічено на початку файлів. Диф-тест `tools/difftest/dxutdialog_test.cpp`: 0 розбіжностей, 20 з 20 мутацій спіймано
   (ще одна рівносильна оригіналу). Не порівнюється лише сміття зі стека в текстурі елемента Static. У грі не перевірено.
   **Крок 22 — DXUT, частина 3: ListBox ✅** (15 хуків, `ListBox.cpp`; CDXUTListBox 0x158, DXUTListBoxItem 0x29E). Правки SA-MP: до 3
   додаткових колонок (+0x4D/+0x51), колір рядка (+0x299), рядок без підсвічування (+0x29D). Дивини оригіналу: AddItem чистить лише 0x40
   з 0x81 байт колонки; m_bDrag ніхто не вмикає, тож вибір протягуванням не працює. Мертві InsertItem 0x1008A1E0, RemoveItem 0x10088670.
   Записи 0x8A байт (кол. Item8AArray) — це CInputLocale, розкладки клавіатури з IME-коду 0x1008C130 (не список).
   Диф-тест `tools/difftest/dxutlistbox_test.cpp`: 0 розбіжностей; 20 з 20 мутацій спіймано (ще одна рівносильна). У грі не перевірено.
   **Крок 23 — DXUT, частина 4: CUniBuffer і EditBox ✅** (45 хуків: `UniBuffer.cpp` 27, `EditBox.cpp` 18; CUniBuffer 0x13, CDXUTEditBox 0x138).
   Правки SA-MP: ввід ANSI (+0x08 перший байт DBCS), пароль кружечками (+0x12 буфера, +0x126 поля), межа 0x80 символів, Enter на KEYUP,
   каретка не блимає. **Помилка оригіналу, збережена 1:1:** SetCharAnsi 0x1009BA60 (набір при вимкненому Insert, каретка не в кінці) пише
   тимчасовий CUniBuffer у `this + index * 0x13` — псує пам'ять. CopyToClipboard звільняє блок, який уже віддано буферу обміну (як у DXUT).
   Мертві: ClearText 0x10084E40, GetTextCopy 0x100887C0, ParseFloatArray 0x10088E70, CUniBuffer::Clear 0x1009B2F0.
   Диф-тест `tools/difftest/dxuteditbox_test.cpp` (SEED/ROUNDS): 0 розбіжностей; 28 з 28 мутацій спіймано. У грі не перевірено.
   **Крок 24 — DXUT, частина 5: IMEEditBox ✅** (52 хуки: `Ime.cpp` 37 — imm32/version із заглушками, розкладки, GetImeId, рядок читання,
   StaticMsgProc; `IMEEditBox.cpp` 15 — сам клас і малювання; `Ime.h` — усі глобальні змінні й таблиця ImmApi 0x10102C18; CDXUTIMEEditBox 0x194).
   Мертві: PumpMessage 0x10085AB0, SetTextFloatArray 0x1008A9F0. Дивини оригіналу, збережені 1:1: повтор мови обриває перелік розкладок;
   GCS_COMPCLAUSE з помилкою −2 пише перед масивом; без списку кандидатів контекст IME не звільняється.
   **Свідома відмінність:** композиція рівно з 256 знаків в оригіналі псує адресу повернення (wchar_t[0x100] + нуль), у нас буфер на 1 більший.
   Диф-тест `tools/difftest/dxutime_test.cpp`: 0 розбіжностей на 4 seed; 42 з 43 мутацій спіймано (43-тя рівносильна). У грі не перевірено.
   `check_callees.py`: обхід тепер у ширину. Старий залежав від PYTHONHASHSEED і зрідка давав 7 хибних зауважень на ttmath::Mul3Big3.
   **Крок 25 — DXUT, частина 6: ядро ✅, DXUT закрито** (63 хуки: `State.cpp` 41 — DXUTState 0x7BD і завершення роботи; `Misc.cpp` 21 — таймер,
   кеш ресурсів D3DX, пошук файлів SDK; `CDXUTIMEEditBox::IsImeActive` 0x10085CD0 в `Ime.cpp`). Розкладки — `State.h`.
   Діалог налаштувань, перелік пристроїв, DXUTInit/MainLoop мертві: вікно й пристрій від гри. Деструктори статичних об'єктів 0x100E4C20 і
   0x100E4C80 реєструються через atexit оригінального CRT (0x100C9345). Реалізації — в `dxut::core`, решта коду кличе їх за адресами.
   `list_unrebuilt` на DXUT показує лише мертве: методи CheckBox (0x10084870–0x10084A00, 0x1008DFC0–0x1008E000, 0x10090B70) і 0x100861E0
   (CGrowableArray::Remove, потрібен лише мертвому CDXUTListBox::RemoveItem).
   Диф-тест `tools/difftest/dxutstate_test.cpp`: 0 розбіжностей; 37 з 37 мутацій спіймано. У грі не перевірено.
   **Крок 26 — діапазон CRT розібрано, Detours 1.5 ✅** (30 хуків, `src/detours/`). У 0x100C64F8–0x100E4xxx лежать: CRT MSVC 7.1, переходники
   імпорту, розмотувачі SEH — і одна стороння бібліотека, Microsoft Detours 1.5 (0x100DE810–0x100E0543), якою `archive/FileHooks.cpp` ставить
   хуки kernel32. Її живу частину відновлено; дві таблиці опкодів записані іменованими видами команд. Мертве — у коментарі `Detours.cpp`.
   **Сам CRT хуками не перекриваємо**: купа, FILE*, atexit і рядки спільні з оригінальним кодом, тож наш код кличе CRT samp за адресами
   (`core/OrigCrt.h`). У самостійній збірці (крок 27) за цими адресами стоять переходи на CRT нашого компілятора.
   `check_callees` тепер охоплює й діапазон Detours. Диф-тест `tools/difftest/detours_test.cpp`: 262144 комбінації опкод × ModR/M і 30 функцій,
   0 розбіжностей; 40 з 42 мутацій спіймано, 2 рівносильні. У грі не перевірено.
   **Інструмент для тестів у грі — `samp-mcp/`** (README там же): ASI з MCP-сервером на 127.0.0.1:37777, клієнт `samp-mcp/client.py`,
   14 інструментів (стан, чат, діалоги, клавіші, знімки, пам'ять). Перемикання хуків на льоту прибрано: samp-re має лише ванільні функції. Перевірено на стенді без гри, у самій грі — теж.
   Перевірено в грі 2026-12-22 через samp-mcp (4 запуски): `hooks: 3025/3025 installed`, 0 overwritten (15 і 60 с), вихід через /q чистий.
   Працюють вхід, спавн, усі 6 стилів діалогів (клавіатура й миша), чат з історією, Tab, F1, F5, текстдрави, машина, об'єкти, камера, меню, вибух,
   Не кожен із 644 нових хуків при цьому викликався: Detours, IME, гілки помилок лишилися на диф-тестах.
   Один із 4 запусків завис після спавну в самій GTA: CdStreamSync (0x406460 → 0x156CD80) перевіряє лічильник +4 і лише потім ставить +0xD, а CdStreamThread
   (0x40666C) робить навпаки — втрачений семафор. Стек: WorldActorAdd → CActorPed → CGame::LoadRequestedModels (0x038B). Не помилка samp-re. Не виправляти: рішення користувача 2026-12-22 — samp-re має лише ванільну поведінку, без власних виправлень GTA чи samp.
   `tools/try_game.sh` закриває БУДЬ-ЯКУ gta_sa.exe, і гру користувача теж: спершу дивись, чи вона не запущена.
   Фазу бібліотек завершено.
   **Крок 27 — самостійна samp.dll ✅** (`samp-re/standalone/`, ціль CMake `samp`). DLL має розкладку оригіналу: RVA 0x1000–0x271000 — область
   `_samp_image` (дані на своїх місцях, на початках функцій `jmp` на нашу реалізацію, решта коду — int3), далі наш код. Тому `samp::VA/Var/Cdecl`
   працюють без змін, а RVA збігаються з оригіналом. `.rdata`/`.data` бере `mkimage.py` з `bin/samp.dll` під час ЗБИРАННЯ; у роботі оригінал не потрібен.
   Перевірка повноти: `python -X utf8 tools/check_standalone.py` (0 unresolved, 0 overlapping).
   Запуск без заміни файлів гри: `python -X utf8 samp-mcp/client.py start-own 127.0.0.1:7777` (через `samp-launch.exe`).
   У грі 2026-12-22 (2 вдалі запуски, у процесі лише наша samp.dll): вхід, спавн, 6 стилів діалогів, чат з історією, Tab, F1, F5, миша, текстдрави, машина,
   об'єкти, камера, меню, вибух, вихід через /q з кодом 0. Довга гра, чужі сервери й голос/аудіопотоки не перевірялися.
   **Пастка: `bin/samp.dll` — не чистий файл.** У DllMain затерто NOP'ами 3 виклики (13 байтів): Open("samp.saa") 0x100C5A4F, перехоплення файлів
   0x100C5A6C, зняття 0x100C5AD0. Без них гра падає в gta_sa+0x134134. Решта байтів збігається з samp.dll із установки гри (з 2026-12-22 там стоїть наша, стандартна — `samp.dll.orig`; для гібрида повернути її); DllMain відновлено за нею.
   Увага: структура з методом для RH_METHOD не повинна бути в анонімному namespace — check_abi не знайде символ.
   Решта живих: `python -P tools/list_unrebuilt.py`.
3. Решта власного коду:
   - ланцюжок HTTP crash-report: `0x10001CC0–0x10002C20` і `0x1005FA20–0x10060230`;
   - `CMaterialTextGenerator::Generate` `0x100701C0`;
   - CSnapshot `0x1006B9D0`, `0x1006BC50`, `0x1006C240`;
   - `0x100732B0`, `0x100733F0`;
   - CRemotePlayer `0x10014260`, `0x10014990` (ніде не викликаються, але власний код);
   - debug slider panel `0x1026E89C`, якщо щось лишилось.
4. Після цього заміна RakNet, DXUT і std вихідним кодом.

Щоб знайти живі невідновлені функції, використовуй `python -P tools/list_unrebuilt.py`.
Експорт Ghidra пропускає багато функцій, тому `tools/liveness.py` дає заниження.

## 3. Як пишеться одна частина блоку GameHooks
Шаблон — `samp-re/src/game/hooks/DamageHooks.cpp`; скопіюй структуру.

1. Дизасм діапазону:
   - `python -P tools/disasm_raw.py 100a4ef0 100a5780` — точний capstone;
   - `python -P tools/disasm_range.py <start> <end>` — з іменами з `ghidra/symbols.csv` і рядками;
   - `python -P tools/list_functions.py <start> <end>` — список функцій з розмірами;
   - `tools/show_function.py -d ADDR`, `tools/disasm_function.py ADDR`; дизасм GTA — `python -P tools/disasm_gta.py 505a00 30`.
   - Тимчасові файли клади в scratchpad, не в корінь проєкту.
   - **Ghidra псевдо-C губить ecx і порядок аргументів, тож джерело правди — асемблер.**
     Не фільтруй рядки `push` grep-ом.
2. Для кожної функції:
   - Звичайна функція → C++ з тим самим calling convention. Конвенція визначається за `ret N`: `ret N` = stdcall,
     thiscall = ecx + ret N.
   - Хук усередині коду GTA (pushad/popad, jmp назад в адресу GTA) → `__declspec(naked)` стаб + C++ cdecl-тіло:
     - `pushad` → `push` потрібних значень (caller-значення читаються через `[esp+0x20+...]`; якщо пушиш N разів
       той самий слот, зсув повторюється) → `call Body` → `add esp, 4*N` → `popad` → продовження.
     - Повернути результат тіла: `mov [esp+0x1C], eax` перед `popad`, або `test eax,eax` перед `popad`
       (popad не змінює прапорці).
     - `jmp [змінна samp]`, коли треба зберегти регістри: `push eax; mov eax, g_ptr; mov eax,[eax]; xchg eax,[esp]; ret`.
     - Глобали samp з naked-асму: через `void* g_hN_xxxx`, які виставляються `samp::VA(...)` в `InjectGameHooksN()`.
     - Мітку `out` MSVC inline asm не приймає (C2414); назви `fin`.
3. Хелпери: `G<T>(addr)` = `*(T*)samp::VA(addr)`, `F<T>(ptr, off)`. Виклики оригіналів:
   `samp::Cdecl/Stdcall/Thiscall<R>(addr, ...)` з коментарем `// Ім'я`.
   - `samp::VA` переносить тільки адреси з образу samp.dll (`0x10000000..+0x27E000`); адреси GTA проходять як є.
   - **Будь-яка сира адреса samp (0x10xxxxxx) без `samp::VA` — це баг** (samp.dll вантажиться за випадковою базою).
   - Пам'ять, яку звільнить samp, виділяй CRT samp: `core/OrigCrt.h`, `samp::crt::New/Delete/Calloc/Free/Malloc`.
4. Реєстрація: у кінці файлу `void InjectGameHooksN() { RH_FN("gamehooks::Name", 0xADDR, &gamehooks::Name); ... }`
   (для методів `RH_METHOD`). У `samp-re/src/dllmain.cpp` додай оголошення `void InjectGameHooksN(); // game/GameHooksN.cpp`
   після рядка з попереднім GameHooks і виклик `InjectGameHooksN();` після виклику попереднього.
5. Кожен хукнутий метод отримує **унікальне ім'я в межах файлу**: check_callees текстовий і бере перше визначення `Name(`.
   Інші хукнуті функції викликай за адресою. В `__asm` пиши `call ns::Fn   ; 0xADDR`.
   Макроси й обгортки check_callees не бачить, тож тіла розписуй явно.
6. Не оголошуй хук `void`, якщо оригінал повертає eax, а викликачі його перевіряють.
7. **У naked-асмі ніколи не пиши адреси samp напряму** (`[0x1026E8DC]`): або `g_hN_*` через `samp::VA`, або
   передай значення в C++-тіло й пиши глобали там через `G<>`. Не генеруй тіла макросами.
8. Не додавай перевірок на null, яких нема в оригіналі.
9. Хвостовий виклик GTA, який MSVC зробить `jmp`, ламає check_abi; лікується `NoTailCall()` після виклику.

## 4. Конвеєр перевірки (обов'язково після кожної частини)
Працюй у Git Bash з `D:\samp.dll`. Python запускай як `python -P` (pefile і capstone у user site-packages).

**Один крок замість усього списку нижче:** `SCRATCHPAD=<твій scratchpad> sh tools/verify_all.sh`.
Він запускає build → sync → Ghidra → 5 перевірок → split і друкує зведення: mismatches/duplicates 0, missing callees 0,
raw address hits 46, new void-returns 0, «N з M». Виходить з кодом 0 тільки тоді, коли все збігається з очікуваним.
Логи кожного кроку лежать у `$SCRATCHPAD/verify.*`. Рядки `ERROR … bundle event for non-GhidraBundle` — безпечний шум OSGi,
скрипт їх ігнорує. Гру він не запускає. Нижче — те саме вручну, для діагностики:

```bash
cd samp-re && cmake --build --preset release && cd ..      # копіює asi у D:/Games/GTA_San_Andreas
python -P tools/sync_symbols.py
G=/c/Users/the_16bit/AppData/Roaming/craft-anything/engines/ghidra/ghidra_12.1.4_PUBLIC
export JAVA_HOME="C:/Users/the_16bit/AppData/Roaming/craft-anything/engines/jdk/jdk-21.0.12.1+1"
"$G/support/analyzeHeadless.bat" ghidra/project samp -process samp.dll -noanalysis -scriptPath ghidra/scripts \
  -postScript ApplySymbols.java D:/samp.dll/ghidra/symbols.csv -postScript ApplyTypes.java \
  -postScript ExportAll.java D:/samp.dll/export > /tmp/gh.log     # GUI Ghidra має бути закрита
python -P tools/check_abi.py            # очікувано: mismatches 0, duplicates: 0
python -P tools/check_callees.py        # очікувано: 0 missing
python -P tools/check_raw_addr.py        # baseline 46 збігів; нові = баг
python -P tools/check_void_returns.py   # відомі хибні: SetAimZ, GiveWeapon, SetSiren, AddInfoMessageImpl, CMenuPool,
                                        # SetHealth, SetTireDamage, AddEntry, SetModelIndex, UnprotectMemory, LicensePlate::Create
python -P tools/split_modules.py                # лічильник «N з M»
```
- «Missing callee» у щойно доданому блоці часто означає застарілі межі функцій у Ghidra: спершу sync, потім перевір знову.

**Тест у грі:**
1. Тестовий сервер open.mp: `D:\samp.dll\testserver\Server\omp-server.exe` (127.0.0.1:7777).
   Він може померти (exit code 4); тоді перезапусти його фоновою задачею
   `cd /d/samp.dll/testserver/Server && ./omp-server.exe`. Не запускай другу копію, якщо перша жива.
2. `sh tools/try_game.sh "" 60`, у першому аргументі префікси хуків, які вимкнути, через кому.
   Очікувано: **GTA ALIVE / JOINED SERVER / 0 overwritten**.
3. Якщо не заходить на сервер, спершу порівняй з прогоном, де всі хуки вимкнено: `sh tools/try_game.sh "*" 60`.
   Потім бісекція префіксами: `"gamehooks::Foo,gamehooks::Bar"`.
   - GTA, що висить на паузі у фоні, або другий процес gta_sa.exe — це не баг хуків.
   - Скрипт запускає гру через PowerShell і тримає PowerShell живим. Не запускай GTA з фону git-bash:
     гра закриється на завантаженні.
4. Лог: `D:\Games\GTA_San_Andreas\samp-re.log`. Аварії дивись у Windows Event Log (APPCRASH) і `samp-re.map`.

## 5. Після успішної перевірки оновити
- `samp-re/samp-re.ini`: додай `ім'я=1` для кожного нового хука в `[hooks]`, `disable=` лиши порожнім.
  Скопіюй ini у `D:/Games/GTA_San_Andreas/samp-re.ini`.
- `samp-re/README.md`: рядок «**Состояние (дата):** реконструировано N из M».
- `docs/ROADMAP.md`: рядок прогресу блоку (≈ рядок 127): «✅ часть G … (K, game/hooks/LineOfSightHooks.cpp); дальше …».
- Пам'ять Claude: `C:\Users\the_16bit\.claude\projects\D--samp-dll\memory\samp-re-project.md`.

## 6. Важливі факти й пастки
- Ghidra: `C:\Users\the_16bit\AppData\Roaming\craft-anything\engines\ghidra\ghidra_12.1.4_PUBLIC`, проєкт `ghidra/project/samp.gpr`.
  Імена функцій береш з `ghidra/symbols.csv` (`адреса;ім'я;func/data;коментар`), це єдине джерело імен.
- Тестова гра: `D:\Games\GTA_San_Andreas` (чиста GTA + SA-MP, повний 14 МБ HOODLUM gta_sa.exe).
  Тестуй на локальному сервері open.mp (`testserver/`, у репозиторій не входить).
- SEH-фільтр `0x10060270` є stdcall (ret 0xC), використовуй `core/SehFilter.h`.
- Мертвий код R3-1, пропускай: CDownloader `0x1000B7E0–0x1000E000`, парсер DFF/TXD `0x100B82D0–0x100BD040`.
- Python-правки C++ з регексами пиши скриптом через файл, не heredoc: heredoc ламає бекслеші й кирилицю.
- `taskkill //F //IM gta_sa.exe` у тестовому скрипті працює. Окремі `taskkill` у складених командах можуть бути
  відхилені класифікатором; тоді запусти команду окремо.
- Готові файли блоку GameHooks:

| Файл | Діапазон | Кількість |
|---|---|---|
| ContextSwapHooks | 0x100A2210–0x100A2F96 + pad-хелпери 0x100A6B80/6BC0/6C20 | 13 |
| PedHooks | 0x100A2FA0–0x100A36C1 + CNetGame::GetPlayerPool/GetVehiclePool | 16 |
| MiscHooks | 0x100A36D0–0x100A3AB0 | 18 |
| RenderAndAnimHooks | 0x100A3AC0–0x100A4429 + game::IsBuildingRemoved 0x1009C940 | 20 |
| ObjectHooks | 0x100A4430–0x100A49F7 | 14 |
| DamageHooks | 0x100A4A00–0x100A4EE2 + CNetGame::GetObjectPool 0x10002DF0 | 10 |
| LineOfSightHooks | 0x100A4EF0–0x100A5779 | 13 |
| HookInstallers | установщики 0x100A3650–0x100A6B60 + CMenu getters (FontMenuPad) | 10 |
| Msvc71String (core) | std::string MSVC 7.1 (бібліотека) | 14 |
| BitStream (raknet) | RakNet BitStream: ядро + inline-шаблони (бібліотека) | 28 |
| CheckSum, HuffmanEncodingTree (raknet) | RakNet: контрольна сума, дерево Хаффмана (бібліотека) | 22 |
| GetTime, InternalPacketPool (raknet), CompilerHelpers (core) | RakNet: таймер, пул пакетів; хелпер MSVC | 11 |
| RakNetTypes, RakClient (raknet) | RakNet: PlayerID/NetworkID, клієнт поверх RakPeer | 99 |
| RakPeerSettings (raknet) | RakNet: фабрика, пакети, прості методи RakPeer | 46 |
| RakPeerInternals (raknet) | RakNet: службові методи RakPeer + DataStructures | 43 |
| BigTypes (raknet) | RakNet: довга арифметика для RSA | 24 |
| RakPeerSend, RakPeerConnection, RakPeer.cpp (raknet) | RakNet: решта RakPeer 0x10039FE0–0x10042400 | 72 |
| RSACrypt (raknet) | RakNet: RSA (шаблони big:: + RSACrypt<u256>) | 34 |
| Rand (raknet) | RakNet: RakSleep, Mersenne Twister | 5 |
| ReliabilityLayerBasics (raknet) | RakNet: прості методи ReliabilityLayer + шаблони його полів | 38 |
| ReliabilityLayerLists (raknet) | RakNet: RangeList, OrderedList, SplitPacketChannel, LinkedList | 65 |
| ReliabilityLayerBPlusTree (raknet) | RakNet: BPlusTree resendList, MemoryPool сторінок, RangeList::Deserialize | 34 |
| ReliabilityLayer (raknet) | RakNet: ReliabilityLayer — Send, прийом, Update, GenerateDatagram, розбиття пакетів | 18 |
| DataBlockEncryptor (raknet) | RakNet: шифрування датаграм (XTEA) | 9 |
| RPCMap (raknet) | RakNet: таблиця RPC | 6 |
| CSHA1 (raknet) | RakNet: SHA-1 (Reichl) для захищеного з'єднання | 8 |
| SocketLayer (raknet) | RakNet: сокети WinSock, SimpleMutex | 11 |
| StringCompressor (raknet) | RakNet: StringCompressor, StringTable, Map/OrderedList для них | 42 |
| TTMath (raknet) | ttmath UInt<100> для GPCI, винятки STL/ttmath | 50 |
| AuthKey (raknet) | відповідь на ID_AUTH_KEY, GPCI | 4 |
| RakNetStatistics (raknet) | статистика з'єднання: operator+=, текст | 2 |
| dxut/ (StrSafe, BasicControls, SliderAndScrollBar) | DXUT GUI: базові елементи, повзунок, прокрутка | 78 |
| dxut/ (Manager, Dialog, DialogDraw) | DXUT GUI: масиви, менеджер ресурсів, діалог, малювання | 64 |
| dxut/ListBox | DXUT GUI: список із прокруткою | 15 |
| dxut/ (UniBuffer, EditBox) | DXUT GUI: рядок з Uniscribe і поле вводу | 45 |
| Sha1 (archive) | SHA1 Paul E. Jones (бібліотека) | 10 |
| Snapshot (gui) | превью моделей CSnapshot 0x1006B9D0–0x1006C240 | 3 |
| CHttpClient (net) | HTTP-клієнт 0x100022C0–0x10002C20 + утиліти | 14 |
| CrashReport (core) | звіт про аварію 0x1005FA20–0x10060230 | 7 |
| FontProxy | проксі ID3DXFont 0x100EA3B8 / ID3DXSprite 0x100EA6EC, 0x100732B0–0x100737BB | 34 |
| GtaPatches | патчі пам'яті GTA 0x100A9BE0–0x100AB1B8 + опкоди скриптів 0x10001C10–0x100020E0 | 12 |

  `0x100A4B30` (`game::IsTeammateShootingMyVehicle`) захуканий в іншому місці.

## 7. Журнал останньої сесії (2026-12-18): RakPeer від 0x10039FE0 + RSACrypt

Діапазон RakPeer 0x10039FE0–0x10042400 закрито повністю: у `list_unrebuilt.py --lib` з нього нічого не лишилось.
Додано 106 хуків (RakPeerSend 34, RakPeerConnection 22, RakPeer.cpp 16, RSACrypt 34).

| Адреса | Ім'я | Файл | Конвенція |
|---|---|---|---|
| 0x10039FE0–0x1003C620 | 34: RPC(bitStream), Add/Remove/ClearBanList, IsBanned, PingHost, AdvertiseSystem, DeleteCompressionLayer, Attach/DetachPlugin, PushBackPacket, HandleRPCPacket, SendBuffered, ClearBufferedCommands, ClearRequestedConnectionList, AddPacketToProducer, Send(data)/Send(bitStream), GetIndexFromPlayerIDThreaded, GetRemoteSystemFromPlayerID, GetBestClockDifferential, SendImmediate; OrderedList<PlayerID,PlayerIDAndIndex> (7), List<PlayerIDAndIndex> Insert/InsertAt/RemoveAtIndex, List<char*>::RemoveAtIndex, Queue<Packet*>::PushAtHead 0x100390E0 | raknet/RakPeerSend.cpp | thiscall |
| 0x1003D710 | RakPeer::RakPeer | raknet/RakPeerConnection.cpp | thiscall |
| 0x1003D900–0x1003EB80 | IsActive, RPC(data), GetIndexFromPlayerID, Get{Average,Last,Lowest}Ping, Get/SetRemoteStaticData, SetTimeoutTime, GetRPCMap, GetStatistics, SendConnectionRequest, OnConnectionRequest, NotifyAndFlagForDisconnect, AssignPlayerIDToRemoteSystemList, ShiftIncomingTimestamp, RemoteToLocalTime, SecuredConnectionResponse, SendStaticDataInternal, PingInternal, CloseConnectionInternal | raknet/RakPeerConnection.cpp | thiscall |
| 0x1003ED00 | ProcessNetworkPacket | raknet/RakPeer.cpp | stdcall (ret 0x14) |
| 0x1003FE10 / 0x1003FEE0 | RakPeer::Connect / Disconnect | raknet/RakPeer.cpp | thiscall |
| 0x10040150 | RakPeer::ReceiveIgnoreRPC (у Ghidra було «Receive») | raknet/RakPeer.cpp | thiscall |
| 0x100402C0 / 0x100402F0 / 0x10040310 / 0x10040330 | CloseConnection / Ping(target) / SendStaticData / ParseConnectionRequestPacket | raknet/RakPeer.cpp | thiscall |
| 0x10040750 / 0x10042040 | ~RakPeer / scalar deleting destructor | raknet/RakPeer.cpp | thiscall |
| 0x10040890 | RakPeer::Receive (SA-MP: RPC і RPC після ID_TIMESTAMP обробляються тут) | raknet/RakPeer.cpp | thiscall |
| 0x10040910 | SecuredConnectionConfirmation | raknet/RakPeer.cpp | thiscall |
| 0x10040D10 | RunUpdateCycle | raknet/RakPeer.cpp | thiscall |
| 0x10041FC0 | UpdateNetworkLoop (потік) | raknet/RakPeer.cpp | stdcall (ret 4) |
| 0x10042060 / 0x10042300 | Initialize / InitializeSecurity | raknet/RakPeer.cpp | thiscall |
| 0x1003A990, 0x100404B0, 0x10040520, 0x10040580, 0x10042000 | RSACrypt<u256>::reset/encrypt/decrypt/setPrivateKey/generateKeys | raknet/RSACrypt.cpp | thiscall |
| 0x1003AC80–0x10040710 | 29 шаблонів big:: (umultiply/usquare/udivide/umodulo u128–u512, GCD, SubMulMod, rModn, simpleModExp, computeRinverse/NRinverse/ModularInverse, CRTModExp, computePublic/PrivateExponent, RabinMiller, generateStrongPseudoPrime) | raknet/RSACrypt.cpp | cdecl |

Нове в коді: `raknet/RSACrypt.h` (розкладка RSACrypt<u256> 0x131 байт + оголошення примітивів big::, перенесені з BigTypes.cpp);
у `DataStructures.h` Queue::Pop/operator[]/Clear; поле RakPeer +0x5 перейменовано в isMainLoopThreadActive, +0xC2A тепер `big::RSACrypt256`.
Імпорти samp.dll (inet_addr 0x100E5440, CloseHandle 0x100E5260) викликаються через `samp::Stdcall<T>(samp::Var<uintptr_t>(imp), ...)`.
`tools/check_callees.py`: виклик засчитується й тоді, коли реалізацію хука передано як вказівник (`&big::UModulo256` у шаблон).

Мертві (без викликів, не відновлювались): 0x1003E570 і 0x1003E6F0 (викликаються лише з мертвої 0x100428E0), ctor/dtor
RSACrypt 0x1003C520/0x1003C530 (усі місця вбудовують reset), setPublicKey 0x10040450 (вбудований у SecuredConnectionConfirmation).

Невизначеності:
- RSA/захищене підключення у грі не виконується (сервер не вмикає безпеку), тому RSACrypt.cpp перевірено диференційним тестом
  `tools/difftest/rsacrypt_test.cpp` (20 000 випадкових входів на кожну чисту функцію + 30 повних циклів generateKeys/
  setPrivateKey/encrypt/decrypt/reset проти оригіналу з однаковим seedMT) — 0 розбіжностей. Ділення на нуль у оригіналі
  зависає (як і в нас) — тест такі входи не генерує.
- Гілки RunUpdateCycle для ID_SECURED_CONNECTION_*, IP-міграції, Huffman-стиснення входу та бан непідтвердженого відправника
  у грі не спрацьовують; написано за асемблером.
- У ID_CONNECTION_REQUEST_ACCEPTED SA-MP читає 3 поля (адреса, порт, індекс), останні 4 байти пакета не читає — так і лишено.

Перевірки: збірка без помилок і попереджень; `verify_all.sh` exit 0: mismatches 0, duplicates 0, callee problems 0,
missing callees 0, raw address hits 46, new void-returns 0, progress 1985 з 2286 (лічильник власного коду, на бібліотеках
не змінюється). У грі (`try_game.sh "" 60`): GTA ALIVE, JOINED SERVER, `hooks: 2381/2381 installed`, 0 overwritten (15 і 60 с).
Не запускалось: тест на сервері з увімкненою безпекою RakNet, сценарії обриву/таймауту з'єднання.
