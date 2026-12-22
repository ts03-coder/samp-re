/*
 * Module: net/NetGame (own)
 * Range: 0x10008000-0x1000B7E0
 * Notes: TryConnect 0x100085D0, UpdateNetwork 0x1000AF20, ctor 0x1000B5F0
 * Functions: 60
 */

/* ---- 100080b0 BitStream::ReadBit  size=89  callers=23  [reversed] ----
 */
/* samp-re: reversed */

undefined4 BitStream::ReadBit(undefined1 *param_1)

{
  byte bVar1;
  uint uVar2;
  int *in_ECX;
  uint uVar3;
  
  uVar2 = in_ECX[2];
  if (*in_ECX < (int)(uVar2 + 1)) {
    return 0;
  }
  uVar3 = uVar2 & 0x80000007;
  if ((int)uVar3 < 0) {
    uVar3 = (uVar3 - 1 | 0xfffffff8) + 1;
  }
  bVar1 = *(byte *)(((int)uVar2 >> 3) + in_ECX[3]);
  in_ECX[2] = uVar2 + 1;
  if (((byte)(0x80 >> ((byte)uVar3 & 0x1f)) & bVar1) != 0) {
    *param_1 = 1;
    return 1;
  }
  *param_1 = 0;
  return 1;
}

/* ---- 10008130 CPickupPool::CPickupPool  size=61  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CPickupPool::CPickupPool(void)

{
  undefined4 *puVar1;
  undefined4 *in_ECX;
  int iVar2;
  
  puVar1 = in_ECX + 0x3c01;
  for (iVar2 = 0x5000; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar1 = 0;
    puVar1 = puVar1 + 1;
  }
  *in_ECX = 0;
  puVar1 = in_ECX + 0x2001;
  iVar2 = 0x1000;
  do {
    puVar1[-0x2000] = 0;
    *puVar1 = 0;
    puVar1[-0x1000] = 0xffffffff;
    puVar1 = puVar1 + 1;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  return;
}

/* ---- 10008180 CNetGame::GetMenuPool  size=9  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::GetMenuPool(CNetGame *this)

{
  return;
}

/* ---- 100081d0 CNetGame::InitPools  size=540  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::InitPools(CNetGame *this)

{
  NetGamePools *pNVar1;
  void *pvVar2;
  CPlayerPoolLayout *pCVar3;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0a98;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  pNVar1 = SampCalloc(1,0x24);
  this->pPools = pNVar1;
  pvVar2 = crt::New(0x1f44);
  local_4 = 0;
  if (pvVar2 == (void *)0x0) {
    pvVar2 = (void *)0x0;
  }
  else {
    pvVar2 = (void *)CObjectPool::CObjectPool();
  }
  local_4 = 0xffffffff;
  this->pPools->pObject = pvVar2;
  pvVar2 = crt::New(0x402);
  local_4 = 1;
  if (pvVar2 == (void *)0x0) {
    pvVar2 = (void *)0x0;
  }
  else {
    pvVar2 = (void *)CMenuPool::CMenuPool();
  }
  local_4 = 0xffffffff;
  this->pPools->pMenu = pvVar2;
  pvVar2 = crt::New(0x10800);
  local_4 = 2;
  if (pvVar2 == (void *)0x0) {
    pvVar2 = (void *)0x0;
  }
  else {
    pvVar2 = (void *)CLabelPool::CLabelPool();
  }
  local_4 = 0xffffffff;
  this->pPools->pLabel = pvVar2;
  pvVar2 = crt::New(0x4800);
  local_4 = 3;
  if (pvVar2 == (void *)0x0) {
    pvVar2 = (void *)0x0;
  }
  else {
    pvVar2 = (void *)CTextDrawPool::CTextDrawPool();
  }
  local_4 = 0xffffffff;
  this->pPools->pTextDraw = pvVar2;
  pvVar2 = crt::New(0x2000);
  local_4 = 4;
  if (pvVar2 == (void *)0x0) {
    pvVar2 = (void *)0x0;
  }
  else {
    pvVar2 = (void *)CGangZonePool::CGangZonePool();
  }
  local_4 = 0xffffffff;
  this->pPools->pGangZone = pvVar2;
  pvVar2 = crt::New(0x2f3e);
  local_4 = 5;
  if (pvVar2 == (void *)0x0) {
    pCVar3 = (CPlayerPoolLayout *)0x0;
  }
  else {
    pCVar3 = (CPlayerPoolLayout *)CPlayerPool::CPlayerPool();
  }
  local_4 = 0xffffffff;
  this->pPools->pPlayer = pCVar3;
  pvVar2 = crt::New(0x17898);
  local_4 = 6;
  if (pvVar2 == (void *)0x0) {
    pvVar2 = (void *)0x0;
  }
  else {
    pvVar2 = (void *)CVehiclePool::CVehiclePool();
  }
  local_4 = 0xffffffff;
  this->pPools->pVehicle = pvVar2;
  pvVar2 = crt::New(0x23004);
  if (pvVar2 == (void *)0x0) {
    pvVar2 = (void *)0x0;
  }
  else {
    pvVar2 = (void *)CPickupPool::CPickupPool();
  }
  this->pPools->pPickup = pvVar2;
  pvVar2 = crt::New(0x4e24);
  local_4 = 7;
  if (pvVar2 != (void *)0x0) {
    pvVar2 = (void *)CActorPool::CActorPool();
    this->pPools->pActor = pvVar2;
    ExceptionList = local_c;
    return;
  }
  this->pPools->pActor = (void *)0x0;
  ExceptionList = local_c;
  return;
}

/* ---- 10008410 CPlayerPool::scalar_deleting_dtor  size=30  callers=0  [library] ----
 */
/* inline/compiler-generated */

void CPlayerPool::scalar_deleting_dtor(byte param_1)

{
  void *in_ECX;
  
  ~CPlayerPool();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10008430 CVehiclePool::scalar_deleting_dtor  size=30  callers=0  [library] ----
 */
/* inline/compiler-generated */

void CVehiclePool::scalar_deleting_dtor(byte param_1)

{
  void *in_ECX;
  
  ~CVehiclePool();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10008450 CActorPool::scalar_deleting_dtor  size=30  callers=0  [library] ----
 */
/* inline/compiler-generated */

void CActorPool::scalar_deleting_dtor(byte param_1)

{
  void *in_ECX;
  
  ~CActorPool();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10008470 CTextDrawPool::scalar_deleting_dtor  size=30  callers=0  [library] ----
 */
/* inline/compiler-generated */

void CTextDrawPool::scalar_deleting_dtor(byte param_1)

{
  void *in_ECX;
  
  ~CTextDrawPool();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10008490 CGangZonePool::scalar_deleting_dtor  size=30  callers=0  [library] ----
 */
/* inline/compiler-generated */

void CGangZonePool::scalar_deleting_dtor(byte param_1)

{
  void *in_ECX;
  
  ~CGangZonePool();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 100084b0 CLabelPool::scalar_deleting_dtor  size=30  callers=0  [library] ----
 */
/* inline/compiler-generated */

void CLabelPool::scalar_deleting_dtor(byte param_1)

{
  void *in_ECX;
  
  ~CLabelPool();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 100084d0 CPickupPool::scalar_deleting_dtor  size=30  callers=0  [library] ----
 */
/* inline/compiler-generated */

void CPickupPool::scalar_deleting_dtor(byte param_1)

{
  void *in_ECX;
  
  ~CPickupPool();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 100084f0 CObjectPool::scalar_deleting_dtor  size=30  callers=0  [library] ----
 */
/* inline/compiler-generated */

void CObjectPool::scalar_deleting_dtor(byte param_1)

{
  void *in_ECX;
  
  ~CObjectPool();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10008510 CMenuPool::scalar_deleting_dtor  size=30  callers=0  [library] ----
 */
/* inline/compiler-generated */

void CMenuPool::scalar_deleting_dtor(byte param_1)

{
  void *in_ECX;
  
  ~CMenuPool();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10008580 CNetGame::ResetWorldBounds  size=69  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::ResetWorldBounds(CNetGame *this)

{
  if (this->pSettings->bManualVehEngine != '\0') {
    game::EnableManualEngineAndLights();
  }
  this->pSettings->fWorldBounds[0] = 20000.0;
  this->pSettings->fWorldBounds[1] = -20000.0;
  this->pSettings->fWorldBounds[2] = 20000.0;
  this->pSettings->fWorldBounds[3] = -20000.0;
  return;
}

/* ---- 100085d0 CNetGame::UpdateConnecting  size=108  callers=1  [reversed] ----
 * strings: 'Connecting to %s:%d...'
 */
/* samp-re: reversed */

void __thiscall CNetGame::UpdateConnecting(CNetGame *this)

{
  DWORD DVar1;
  
  DVar1 = GetTickCount();
  if (3000 < DVar1 - this->lastConnectAttempt) {
    if (g_pChat != 0) {
      CChat::AddInfoMessage(g_pChat,"Connecting to %s:%d...",this->szHostAddress,this->nPort);
    }
    (*this->pRakClient->vtable[1])(this->szHostAddress,(short)this->nPort,0,0,2);
    DVar1 = GetTickCount();
    this->lastConnectAttempt = DVar1;
    this->nGameState = 2;
  }
  return;
}

/* ---- 10008640 CNetGame::ProcessConnectingScene  size=176  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::ProcessConnectingScene(CNetGame *this)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  CGame::FindPlayerPed();
  iVar1 = CPlayerPed::Unk_100AB5E0();
  if (iVar1 == 0) {
    uVar4 = 0x428a3333;
    uVar3 = 0xc4fecce9;
    uVar2 = 0x448da19d;
    CGame::FindPlayerPed(0x448da19d,0xc4fecce9,0x428a3333);
    CEntity::Teleport(uVar2,uVar3,uVar4);
  }
  else {
    uVar4 = 0x42a56bd4;
    uVar3 = 0xc4fe9000;
    uVar2 = 0x4488accd;
    CGame::FindPlayerPed(0x4488accd,0xc4fe9000,0x42a56bd4);
    CPlayerPed::Unk_100ABCE0(uVar2,uVar3,uVar4);
  }
  CCamera::SetPosition(0x4488a000,0xc4fe8000,0x42b40000,0,0,0);
  CCamera::LookAt(0x43c00000,0xc4c2a000,0x41a00000,2);
  CGame::Unk_100A0430(1);
  CGame::Unk_100A1680(0);
  return;
}

/* ---- 100086f0 CNetGame::ProcessModelsLoading  size=188  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::ProcessModelsLoading(CNetGame *this)

{
  int iVar1;
  uint32_t uVar2;
  undefined4 uVar3;
  
  if ((((g_pDownloader != 0) && (this->bModelsLoading == '\0')) &&
      (this->pPools->pPlayer->pLocalPlayer->bIsActive != 0)) &&
     (*(int *)(g_pDownloader + 0x217) != 0)) {
    iVar1 = CDownloader::Unk_1000CB00();
    if (0 < iVar1) {
      this->bModelsLoading = '\x01';
      uVar3 = 0;
      CGame::FindPlayerPed(0);
      CPlayerPed::Unk_100ABF00(uVar3);
      uVar3 = 0;
      CGame::FindPlayerPed(0);
      CEntity::SetUsesCollision(uVar3);
      uVar3 = 0;
      CGame::FindPlayerPed(0);
      CEntity::SetVisible(uVar3);
      CCamera::Unk_1009D030();
    }
  }
  CGame::Unk_100A1680(0);
  if (this->bModelsLoading != '\0') {
    uVar2 = RakNet::GetTime();
    this->modelsLoadingStart = uVar2;
  }
  return;
}

/* ---- 100087b0 CNetGame::UpdatePlayers  size=437  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::UpdatePlayers(CNetGame *this)

{
  char *pcVar1;
  char cVar2;
  int iVar3;
  char *pcVar4;
  undefined4 uVar5;
  void *local_14;
  undefined1 *puStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_100e59d0;
  puStack_10 = &LAB_100c7d04;
  local_14 = ExceptionList;
  ExceptionList = &local_14;
  if (this->bModelsLoading != '\0') {
    ExceptionList = &local_14;
    iVar3 = RakNet::GetTime();
    if (iVar3 - this->modelsLoadingStart < 0x3e9) {
      ExceptionList = local_14;
      return;
    }
    this->bModelsLoading = '\0';
    if (this->pPools->pPlayer->pLocalPlayer->bIsActive != 0) {
      uVar5 = 1;
      CGame::FindPlayerPed(1);
      CPlayerPed::Unk_100ABF00(uVar5);
      uVar5 = 1;
      CGame::FindPlayerPed(1);
      CEntity::SetUsesCollision(uVar5);
      uVar5 = 1;
      CGame::FindPlayerPed(1);
      CEntity::SetVisible(uVar5);
    }
  }
  if (((this->pSettings->bDisableEnterExits != '\0') && (iVar3 = CGame::FindPlayerPed(), iVar3 != 0)
      ) && (iVar3 = CPlayerPed::Unk_100ADAA0(), iVar3 == 0)) {
    pcVar4 = (char *)CPlayerPed::Unk_100ADA50();
    pcVar1 = pcVar4 + 1;
    do {
      cVar2 = *pcVar4;
      pcVar4 = pcVar4 + 1;
    } while (cVar2 != '\0');
    if (pcVar4 != pcVar1) {
      CPlayerPed::Unk_100ADA70(&DAT_100e59c9);
    }
  }
  if (this->pPools->pPlayer != (CPlayerPoolLayout *)0x0) {
    CPlayerPool::Process();
  }
  if ((this->pPools->pVehicle == (void *)0x0) || (g_101189EC < 3)) {
    g_101189EC = g_101189EC + 1;
  }
  else {
    local_8 = 0;
    CVehiclePool::Process();
    g_101189EC = 0;
  }
  if ((this->pPools->pPickup == (void *)0x0) || (g_101189F0 < 6)) {
    g_101189F0 = g_101189F0 + 1;
  }
  else {
    local_8 = 1;
    CPickupPool::Process();
    g_101189F0 = 0;
  }
  if (this->pPools->pMenu == (void *)0x0) {
    ExceptionList = local_14;
    return;
  }
  local_8 = 2;
  CMenuPool::Process();
  ExceptionList = local_14;
  return;
}

/* ---- 10008a70 CNetGame::Packet_DisconnectionNotification  size=58  callers=1  [reversed] ----
 * strings: 'Server closed the connection.'
 */
/* samp-re: reversed */

void __thiscall CNetGame::Packet_DisconnectionNotification(CNetGame *this,Packet *pkt)

{
  CChat::AddInfoMessage(g_pChat,"Server closed the connection.");
  if (g_pAudioStream != 0) {
    CAudioStream::Stop(1);
  }
  (*this->pRakClient->vtable[2])(2000,0);
  return;
}

/* ---- 10008b20 CNetGame::SwitchNametagStatus  size=118  callers=1  [reversed] ----
 * strings: 'NameTag Player Status: ON'; 'nonametagstatus'; 'NameTag Player Status: OFF'; 'nonametagstatus'
 */
/* samp-re: reversed */

void __thiscall CNetGame::SwitchNametagStatus(CNetGame *this)

{
  if (this->bNametagStatus == '\0') {
    CChat::AddDebugMessage(g_pChat,"NameTag Player Status: ON");
    if (g_pConfig != 0) {
      CConfig::SetIntValue("nonametagstatus",0,0);
    }
    this->bNametagStatus = '\x01';
    return;
  }
  CChat::AddDebugMessage(g_pChat,"NameTag Player Status: OFF");
  if (g_pConfig != 0) {
    CConfig::SetIntValue("nonametagstatus",1,0);
  }
  this->bNametagStatus = '\0';
  return;
}

/* ---- 10008ba0 CNetGame::RequestScoresAndPings  size=154  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void __thiscall CNetGame::RequestScoresAndPings(CNetGame *this)

{
  DWORD DVar1;
  undefined1 local_120 [276];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0abb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  DVar1 = GetTickCount();
  if (3000 < DVar1 - _g_101189F8) {
    _g_101189F8 = GetTickCount();
    BitStream::BitStream();
    local_4 = 0;
    if (this->pRakClient != (RakClientInterface *)0x0) {
      (*this->pRakClient->vtable[0x19])(&DAT_100e5b28,local_120,1,8,0,0);
    }
    local_4 = 0xffffffff;
    BitStream::~BitStream();
  }
  ExceptionList = local_c;
  return;
}

/* ---- 10008c40 CNetGame::DisableMapIcon  size=45  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::DisableMapIcon(CNetGame *this,uint8_t id)

{
  if (id < 100) {
    game::ScriptCommand(&DAT_100e5958,this->aMapIcons[id]);
    this->aMapIcons[id] = 0;
  }
  return;
}

/* ---- 10008c70 CNetGame::ResetPlayerPool  size=145  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::ResetPlayerPool(CNetGame *this)

{
  void *pvVar1;
  CPlayerPoolLayout *pCVar2;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0adb;
  local_c = ExceptionList;
  pCVar2 = this->pPools->pPlayer;
  ExceptionList = &local_c;
  if (pCVar2 != (CPlayerPoolLayout *)0x0) {
    ExceptionList = &local_c;
    CPlayerPool::~CPlayerPool();
    crt::Delete(pCVar2);
  }
  pvVar1 = crt::New(0x2f3e);
  local_4 = 0;
  if (pvVar1 != (void *)0x0) {
    pCVar2 = (CPlayerPoolLayout *)CPlayerPool::CPlayerPool();
    this->pPools->pPlayer = pCVar2;
    ExceptionList = local_c;
    return;
  }
  this->pPools->pPlayer = (CPlayerPoolLayout *)0x0;
  ExceptionList = local_c;
  return;
}

/* ---- 10008d10 CNetGame::ResetVehiclePool  size=145  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::ResetVehiclePool(CNetGame *this)

{
  void *pvVar1;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0afb;
  local_c = ExceptionList;
  pvVar1 = this->pPools->pVehicle;
  ExceptionList = &local_c;
  if (pvVar1 != (void *)0x0) {
    ExceptionList = &local_c;
    CVehiclePool::~CVehiclePool();
    crt::Delete(pvVar1);
  }
  pvVar1 = crt::New(0x17898);
  local_4 = 0;
  if (pvVar1 != (void *)0x0) {
    pvVar1 = (void *)CVehiclePool::CVehiclePool();
    this->pPools->pVehicle = pvVar1;
    ExceptionList = local_c;
    return;
  }
  this->pPools->pVehicle = (void *)0x0;
  ExceptionList = local_c;
  return;
}

/* ---- 10008db0 CNetGame::ResetTextDrawPool  size=145  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::ResetTextDrawPool(CNetGame *this)

{
  void *pvVar1;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0b1b;
  local_c = ExceptionList;
  pvVar1 = this->pPools->pTextDraw;
  ExceptionList = &local_c;
  if (pvVar1 != (void *)0x0) {
    ExceptionList = &local_c;
    CTextDrawPool::~CTextDrawPool();
    crt::Delete(pvVar1);
  }
  pvVar1 = crt::New(0x4800);
  local_4 = 0;
  if (pvVar1 != (void *)0x0) {
    pvVar1 = (void *)CTextDrawPool::CTextDrawPool();
    this->pPools->pTextDraw = pvVar1;
    ExceptionList = local_c;
    return;
  }
  this->pPools->pTextDraw = (void *)0x0;
  ExceptionList = local_c;
  return;
}

/* ---- 10008e50 CNetGame::ResetObjectPool  size=145  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::ResetObjectPool(CNetGame *this)

{
  void *pvVar1;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0b3b;
  local_c = ExceptionList;
  pvVar1 = this->pPools->pObject;
  ExceptionList = &local_c;
  if (pvVar1 != (void *)0x0) {
    ExceptionList = &local_c;
    CObjectPool::~CObjectPool();
    crt::Delete(pvVar1);
  }
  pvVar1 = crt::New(0x1f44);
  local_4 = 0;
  if (pvVar1 != (void *)0x0) {
    pvVar1 = (void *)CObjectPool::CObjectPool();
    this->pPools->pObject = pvVar1;
    ExceptionList = local_c;
    return;
  }
  this->pPools->pObject = (void *)0x0;
  ExceptionList = local_c;
  return;
}

/* ---- 10008ef0 CNetGame::ResetGangZonePool  size=145  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::ResetGangZonePool(CNetGame *this)

{
  void *pvVar1;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0b5b;
  local_c = ExceptionList;
  pvVar1 = this->pPools->pGangZone;
  ExceptionList = &local_c;
  if (pvVar1 != (void *)0x0) {
    ExceptionList = &local_c;
    CGangZonePool::~CGangZonePool();
    crt::Delete(pvVar1);
  }
  pvVar1 = crt::New(0x2000);
  local_4 = 0;
  if (pvVar1 != (void *)0x0) {
    pvVar1 = (void *)CGangZonePool::CGangZonePool();
    this->pPools->pGangZone = pvVar1;
    ExceptionList = local_c;
    return;
  }
  this->pPools->pGangZone = (void *)0x0;
  ExceptionList = local_c;
  return;
}

/* ---- 10008f90 CNetGame::ResetPickupPool  size=83  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::ResetPickupPool(CNetGame *this)

{
  void *pvVar1;
  
  pvVar1 = this->pPools->pPickup;
  if (pvVar1 != (void *)0x0) {
    CPickupPool::~CPickupPool();
    crt::Delete(pvVar1);
  }
  pvVar1 = crt::New(0x23004);
  if (pvVar1 != (void *)0x0) {
    pvVar1 = (void *)CPickupPool::CPickupPool();
    this->pPools->pPickup = pvVar1;
    return;
  }
  this->pPools->pPickup = (void *)0x0;
  return;
}

/* ---- 10008ff0 CNetGame::ResetMenuPool  size=142  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::ResetMenuPool(CNetGame *this)

{
  void *pvVar1;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0b7b;
  local_c = ExceptionList;
  pvVar1 = this->pPools->pMenu;
  ExceptionList = &local_c;
  if (pvVar1 != (void *)0x0) {
    ExceptionList = &local_c;
    CMenuPool::~CMenuPool();
    crt::Delete(pvVar1);
  }
  pvVar1 = crt::New(0x402);
  local_4 = 0;
  if (pvVar1 != (void *)0x0) {
    pvVar1 = (void *)CMenuPool::CMenuPool();
    this->pPools->pMenu = pvVar1;
    ExceptionList = local_c;
    return;
  }
  this->pPools->pMenu = (void *)0x0;
  ExceptionList = local_c;
  return;
}

/* ---- 10009080 CNetGame::ResetLabelPool  size=145  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::ResetLabelPool(CNetGame *this)

{
  void *pvVar1;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0b9b;
  local_c = ExceptionList;
  pvVar1 = this->pPools->pLabel;
  ExceptionList = &local_c;
  if (pvVar1 != (void *)0x0) {
    ExceptionList = &local_c;
    CLabelPool::~CLabelPool();
    crt::Delete(pvVar1);
  }
  pvVar1 = crt::New(0x10800);
  local_4 = 0;
  if (pvVar1 != (void *)0x0) {
    pvVar1 = (void *)CLabelPool::CLabelPool();
    this->pPools->pLabel = pvVar1;
    ExceptionList = local_c;
    return;
  }
  this->pPools->pLabel = (void *)0x0;
  ExceptionList = local_c;
  return;
}

/* ---- 10009120 CNetGame::ResetActorPool  size=145  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::ResetActorPool(CNetGame *this)

{
  void *pvVar1;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0bbb;
  local_c = ExceptionList;
  pvVar1 = this->pPools->pActor;
  ExceptionList = &local_c;
  if (pvVar1 != (void *)0x0) {
    ExceptionList = &local_c;
    CActorPool::~CActorPool();
    crt::Delete(pvVar1);
  }
  pvVar1 = crt::New(0x4e24);
  local_4 = 0;
  if (pvVar1 != (void *)0x0) {
    pvVar1 = (void *)CActorPool::CActorPool();
    this->pPools->pActor = pvVar1;
    ExceptionList = local_c;
    return;
  }
  this->pPools->pActor = (void *)0x0;
  ExceptionList = local_c;
  return;
}

/* ---- 10009310 BitStream::ReadNormQuat  size=325  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined1 BitStream::ReadNormQuat(float *param_1,float *param_2,float *param_3,float *param_4)

{
  float fVar1;
  char cVar2;
  char local_10;
  char local_f;
  char local_e;
  char local_d;
  uint local_c;
  ushort local_8 [2];
  ushort local_4 [2];
  
  ReadBit(&local_d);
  ReadBit(&local_10);
  ReadBit(&local_f);
  ReadBit(&local_e);
  ReadBits(&local_c,0x10,1);
  ReadBits(local_8,0x10,1);
  cVar2 = ReadBits(local_4,0x10,1);
  if (cVar2 == '\0') {
    return 0;
  }
  *param_2 = (float)(local_c & 0xffff) * 1.5259022e-05;
  *param_3 = (float)local_8[0] * 1.5259022e-05;
  *param_4 = (float)local_4[0] * 1.5259022e-05;
  if (local_10 != '\0') {
    *param_2 = -*param_2;
  }
  if (local_f != '\0') {
    *param_3 = -*param_3;
  }
  if (local_e != '\0') {
    *param_4 = -*param_4;
  }
  fVar1 = ((1.0 - *param_2 * *param_2) - *param_3 * *param_3) - *param_4 * *param_4;
  if (fVar1 < 0.0) {
    fVar1 = 0.0;
  }
  *param_1 = SQRT(fVar1);
  if (local_d != '\0') {
    *param_1 = -SQRT(fVar1);
    return 1;
  }
  return 1;
}

/* ---- 10009510 CNetGame::~CNetGame  size=441  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::~CNetGame(CNetGame *this)

{
  CPlayerPoolLayout *_Memory;
  void *pvVar1;
  
  (*this->pRakClient->vtable[2])(0,0);
  RakNet::UnregisterCoreRPCs(this->pRakClient);
  RakNet::UnregisterScriptRPCs(this->pRakClient);
  RakNetworkFactory::DestroyRakClientInterface(this->pRakClient);
  _Memory = this->pPools->pPlayer;
  if (_Memory != (CPlayerPoolLayout *)0x0) {
    CPlayerPool::~CPlayerPool();
    crt::Delete(_Memory);
    this->pPools->pPlayer = (CPlayerPoolLayout *)0x0;
  }
  pvVar1 = this->pPools->pVehicle;
  if (pvVar1 != (void *)0x0) {
    CVehiclePool::~CVehiclePool();
    crt::Delete(pvVar1);
    this->pPools->pVehicle = (void *)0x0;
  }
  pvVar1 = this->pPools->pActor;
  if (pvVar1 != (void *)0x0) {
    CActorPool::~CActorPool();
    crt::Delete(pvVar1);
    this->pPools->pActor = (void *)0x0;
  }
  pvVar1 = this->pPools->pTextDraw;
  if (pvVar1 != (void *)0x0) {
    CTextDrawPool::~CTextDrawPool();
    crt::Delete(pvVar1);
    this->pPools->pTextDraw = (void *)0x0;
  }
  pvVar1 = this->pPools->pGangZone;
  if (pvVar1 != (void *)0x0) {
    CGangZonePool::~CGangZonePool();
    crt::Delete(pvVar1);
    this->pPools->pGangZone = (void *)0x0;
  }
  pvVar1 = this->pPools->pLabel;
  if (pvVar1 != (void *)0x0) {
    CLabelPool::~CLabelPool();
    crt::Delete(pvVar1);
    this->pPools->pLabel = (void *)0x0;
  }
  pvVar1 = this->pPools->pPickup;
  if (pvVar1 != (void *)0x0) {
    CPickupPool::~CPickupPool();
    crt::Delete(pvVar1);
    this->pPools->pPickup = (void *)0x0;
  }
  pvVar1 = this->pPools->pObject;
  if (pvVar1 != (void *)0x0) {
    CObjectPool::~CObjectPool();
    crt::Delete(pvVar1);
    this->pPools->pObject = (void *)0x0;
  }
  pvVar1 = this->pPools->pMenu;
  if (pvVar1 != (void *)0x0) {
    CMenuPool::~CMenuPool();
    crt::Delete(pvVar1);
    this->pPools->pMenu = (void *)0x0;
  }
  if (this->pPools != (NetGamePools *)0x0) {
    crt::Delete(this->pPools);
    this->pPools = (NetGamePools *)0x0;
  }
  if (this->pSettings != (NetGameSettings *)0x0) {
    crt::Delete(this->pSettings);
    this->pSettings = (NetGameSettings *)0x0;
  }
  return;
}

/* ---- 100096d0 CNetGame::Packet_UnoccupiedSync  size=245  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::Packet_UnoccupiedSync(CNetGame *this,Packet *pkt)

{
  CPlayerInfo *pCVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined1 local_169;
  ushort local_168 [2];
  undefined4 local_164;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0bdb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_(pkt->data,pkt->length,0);
  local_4 = 0;
  local_169 = 0;
  if (this->nGameState == 5) {
    puVar3 = &local_164;
    for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar3 = 0;
      puVar3 = puVar3 + 1;
    }
    *(undefined2 *)puVar3 = 0;
    *(undefined1 *)((int)puVar3 + 2) = 0;
    BitStream::ReadBits(&local_169,8,1);
    BitStream::ReadBits(local_168,0x10,1);
    BitStream::Read(&local_164,0x43);
    if (((local_168[0] < 0x3ed) &&
        (pCVar1 = this->pPools->pPlayer->pObject[local_168[0]], pCVar1 != (CPlayerInfo *)0x0)) &&
       (pCVar1->pPlayer != (CRemotePlayerLayout *)0x0)) {
      CRemotePlayer::StoreUnoccupiedSyncData(&local_164);
    }
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 100097d0 CNetGame::Packet_BulletSync  size=244  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::Packet_BulletSync(CNetGame *this,Packet *pkt)

{
  CPlayerPoolLayout *pCVar1;
  CPlayerInfo *pCVar2;
  undefined1 local_14d;
  uint local_14c;
  undefined1 local_148 [316];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0bfb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_(pkt->data,pkt->length,0);
  local_4 = 0;
  if (this->nGameState == 5) {
    local_14d = 0;
    local_14c = 0;
    BitStream::ReadBits(&local_14d,8,1);
    BitStream::ReadBits(&local_14c,0x10,1);
    BitStream::Read(local_148,0x28);
    pCVar1 = this->pPools->pPlayer;
    if (((((ushort)local_14c < 0x3ec) && (pCVar1->bNotEmpty[local_14c & 0xffff] != 0)) &&
        (pCVar2 = pCVar1->pObject[local_14c & 0xffff], pCVar2 != (CPlayerInfo *)0x0)) &&
       (pCVar2->pPlayer != (CRemotePlayerLayout *)0x0)) {
      CRemotePlayer::StoreBulletSyncData(local_148);
    }
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 100098d0 CNetGame::Packet_AimSync  size=227  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::Packet_AimSync(CNetGame *this,Packet *pkt)

{
  CPlayerInfo *pCVar1;
  undefined1 local_145;
  ushort local_144 [2];
  undefined1 local_140 [308];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0c1b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_(pkt->data,pkt->length,0);
  local_4 = 0;
  local_145 = 0;
  if (this->nGameState == 5) {
    BitStream::ReadBits(&local_145,8,1);
    BitStream::ReadBits(local_144,0x10,1);
    BitStream::Read(local_140,0x1f);
    if (((local_144[0] < 0x3ed) &&
        (pCVar1 = this->pPools->pPlayer->pObject[local_144[0]], pCVar1 != (CPlayerInfo *)0x0)) &&
       (pCVar1->pPlayer != (CRemotePlayerLayout *)0x0)) {
      CRemotePlayer::StoreAimFullSyncData(local_140);
    }
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 100099c0 CNetGame::Packet_PassengerSync  size=227  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::Packet_PassengerSync(CNetGame *this,Packet *pkt)

{
  CPlayerInfo *pCVar1;
  undefined1 local_13d;
  ushort local_13c [2];
  undefined1 local_138 [300];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0c3b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_(pkt->data,pkt->length,0);
  local_4 = 0;
  local_13d = 0;
  if (this->nGameState == 5) {
    BitStream::ReadBits(&local_13d,8,1);
    BitStream::ReadBits(local_13c,0x10,1);
    BitStream::Read(local_138,0x18);
    if (((local_13c[0] < 0x3ed) &&
        (pCVar1 = this->pPools->pPlayer->pObject[local_13c[0]], pCVar1 != (CPlayerInfo *)0x0)) &&
       (pCVar1->pPlayer != (CRemotePlayerLayout *)0x0)) {
      CRemotePlayer::StorePassengerFullSyncData(local_138);
    }
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10009ab0 CNetGame::Packet_TrailerSync  size=227  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::Packet_TrailerSync(CNetGame *this,Packet *pkt)

{
  CPlayerInfo *pCVar1;
  undefined1 local_15d;
  ushort local_15c [2];
  undefined1 local_158 [332];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0c5b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_(pkt->data,pkt->length,0);
  local_4 = 0;
  if (this->nGameState == 5) {
    local_15d = 0;
    BitStream::ReadBits(&local_15d,8,1);
    BitStream::ReadBits(local_15c,0x10,1);
    BitStream::Read(local_158,0x36);
    if (((local_15c[0] < 0x3ed) &&
        (pCVar1 = this->pPools->pPlayer->pObject[local_15c[0]], pCVar1 != (CPlayerInfo *)0x0)) &&
       (pCVar1->pPlayer != (CRemotePlayerLayout *)0x0)) {
      CRemotePlayer::StoreTrailerFullSyncData(local_158);
    }
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10009ba0 CNetGame::Packet_MarkersSync  size=486  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::Packet_MarkersSync(CNetGame *this,Packet *pkt)

{
  uint uVar1;
  CPlayerPoolLayout *pCVar2;
  uint uVar3;
  char cVar4;
  char local_139;
  ushort local_138 [2];
  int local_134;
  int local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124;
  int local_120;
  uint local_118;
  int local_114;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0c7b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_(pkt->data,pkt->length,0);
  local_4 = 0;
  if (this->nGameState != 5) {
    local_4 = 0xffffffff;
    BitStream::~BitStream();
    ExceptionList = local_c;
    return;
  }
  local_139 = '\0';
  local_134 = 0;
  pCVar2 = this->pPools->pPlayer;
  local_130 = 0;
  BitStream::ReadBits(&local_139,8,1);
  BitStream::ReadBits(&local_134,0x20,1);
  cVar4 = local_139;
  if (local_134 != 0) {
    do {
      BitStream::ReadBits(local_138,0x10,1);
      uVar1 = local_118 + 1;
      if (local_120 < (int)uVar1) {
        if (cVar4 != '\0') goto LAB_10009cc5;
      }
      else {
        uVar3 = local_118 & 0x80000007;
        if ((int)uVar3 < 0) {
          uVar3 = (uVar3 - 1 | 0xfffffff8) + 1;
        }
        if ((*(byte *)(((int)local_118 >> 3) + local_114) & (byte)(0x80 >> ((byte)uVar3 & 0x1f))) ==
            0) {
          cVar4 = '\0';
          local_118 = uVar1;
        }
        else {
          cVar4 = '\x01';
          local_118 = uVar1;
LAB_10009cc5:
          BitStream::ReadBits(&local_128,0x10,1);
          BitStream::ReadBits(&local_12c,0x10,1);
          BitStream::ReadBits(&local_124,0x10,1);
        }
      }
      if ((local_138[0] < 0x3ec) && (pCVar2->bNotEmpty[local_138[0]] != 0)) {
        if (cVar4 == '\0') {
          CRemotePlayer::HideGlobalMarker(0);
        }
        else {
          CRemotePlayer::ShowGlobalMarker(local_128,local_12c,local_124);
        }
      }
      local_130 = local_130 + 1;
    } while (local_130 != local_134);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10009d90 CNetGame::Packet_AuthKey  size=446  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::Packet_AuthKey(CNetGame *this,Packet *pkt)

{
  char cVar1;
  char *pcVar2;
  undefined1 local_444 [6];
  byte local_43e [278];
  undefined1 local_328 [276];
  undefined1 local_214 [260];
  char local_110 [244];
  void *pvStack_1c;
  uint uStack_14;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0ca6;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_(pkt->data,pkt->length,0);
  local_4 = 0;
  local_43e[1] = 0;
  if ((0 < this->nGameState) && (this->nGameState < 7)) {
    local_43e[0] = 0;
    BitStream::ReadBits(local_43e + 1,8,1);
    BitStream::ReadBits(local_43e,8,1);
    BitStream::Read(local_214,local_43e[0]);
    local_214[local_43e[0]] = 0;
    RakNet::GenerateAuthKeyResponse(local_110,local_214);
    pcVar2 = local_110;
    do {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    BitStream::BitStream();
    local_4 = CONCAT31(local_4._1_3_,1);
    local_444[0] = 0xc;
    BitStream::WriteBits(local_444,8,1);
    local_444[0] = (undefined1)((int)pcVar2 - (int)(local_110 + 1));
    BitStream::WriteBits(local_444,8,1);
    BitStream::Write(local_110,(int)pcVar2 - (int)(local_110 + 1) & 0xff);
    (*this->pRakClient->vtable[6])(local_328,0,8,0);
    uStack_14 = uStack_14 & 0xffffff00;
    BitStream::~BitStream();
    uStack_14 = 0xffffffff;
    BitStream::~BitStream();
    ExceptionList = pvStack_1c;
    return;
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10009f50 CNetGame::ResetMapIcons  size=60  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::ResetMapIcons(CNetGame *this)

{
  byte bVar1;
  int *piVar2;
  
  bVar1 = 0;
  piVar2 = this->aMapIcons;
  do {
    if ((*piVar2 != 0) && (bVar1 < 100)) {
      game::ScriptCommand(&DAT_100e5958,*piVar2);
      *piVar2 = 0;
    }
    bVar1 = bVar1 + 1;
    piVar2 = piVar2 + 1;
  } while (bVar1 < 100);
  return;
}

/* ---- 10009f90 CNetGame::SetMapIcon  size=93  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall
CNetGame::SetMapIcon
          (CNetGame *this,uint8_t id,float x,float y,float z,uint8_t type,int color,int style)

{
  int *piVar1;
  int iVar2;
  
  if (id < 100) {
    piVar1 = this->aMapIcons + id;
    if (*piVar1 != 0) {
      game::ScriptCommand(&DAT_100e5958,*piVar1);
      *piVar1 = 0;
    }
    iVar2 = CGame::CreateRadarMarkerIcon(type,x,y,z,color,style);
    *piVar1 = iVar2;
  }
  return;
}

/* ---- 1000a040 BitStream::ReadVector  size=299  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 BitStream::ReadVector(float *param_1,float *param_2,float *param_3)

{
  char cVar1;
  uint local_10;
  float local_c;
  float local_8;
  float local_4;
  
  cVar1 = ReadBits(&local_c,0x20,1);
  if (cVar1 != '\0') {
    if (local_c <= 1e-05) {
      *param_1 = 0.0;
      *param_2 = 0.0;
      *param_3 = 0.0;
      return 1;
    }
    cVar1 = ReadBits(&local_10,0x10,1);
    if (cVar1 != '\0') {
      local_10 = local_10 & 0xffff;
      local_8 = (float)local_10 * 3.0518044e-05 - 1.0;
    }
    cVar1 = ReadBits(&local_10,0x10,1);
    if (cVar1 != '\0') {
      local_10 = local_10 & 0xffff;
      local_4 = (float)local_10 * 3.0518044e-05 - 1.0;
    }
    cVar1 = ReadBits(&local_10,0x10,1);
    if (cVar1 != '\0') {
      *param_1 = local_8;
      *param_2 = local_4;
      *param_3 = (float)(local_10 & 0xffff) * 3.0518044e-05 - 1.0;
      *param_1 = local_c * *param_1;
      *param_2 = local_c * *param_2;
      *param_3 = local_c * *param_3;
      return 1;
    }
  }
  return 0;
}

/* ---- 1000a190 CNetGame::ResetPools  size=65  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::ResetPools(CNetGame *this)

{
  ResetVehiclePool(this);
  ResetActorPool(this);
  ResetTextDrawPool(this);
  ResetGangZonePool(this);
  ResetLabelPool(this);
  ResetMapIcons(this);
  ResetPickupPool(this);
  ResetObjectPool(this);
  ResetMenuPool(this);
  return;
}

/* ---- 1000a1e0 CNetGame::ShutdownForRestart  size=503  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::ShutdownForRestart(CNetGame *this)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  ushort uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  
  uVar4 = 0;
  iVar3 = 0;
  do {
    if (((uVar4 < 0x3ed) &&
        (piVar1 = *(int **)((int)this->pPools->pPlayer->pObject + iVar3), piVar1 != (int *)0x0)) &&
       (iVar2 = *piVar1, iVar2 != 0)) {
      *(undefined1 *)(iVar2 + 0x109) = 0xff;
      CRemotePlayer::ResetAllSyncAttributes();
    }
    uVar4 = uVar4 + 1;
    iVar3 = iVar3 + 4;
  } while (uVar4 < 0x3ec);
  CLocalPlayer::ResetAllSyncAttributes();
  CLocalPlayer::SetSpectating((CLocalPlayer *)this->pPools->pPlayer->pLocalPlayer,0);
  game::MaxLocalWeaponSkills();
  this->nGameState = 0xb;
  CPlayerPool::Unk_10013790();
  CPlayerPool::Process();
  ResetVehiclePool(this);
  ResetActorPool(this);
  ResetTextDrawPool(this);
  ResetGangZonePool(this);
  ResetLabelPool(this);
  ResetMapIcons(this);
  ResetPickupPool(this);
  ResetObjectPool(this);
  ResetMenuPool(this);
  this->pSettings->bDisableEnterExits = '\0';
  this->pSettings->fNameTagsDrawDist = 60.0;
  this->pSettings->nWorldTimeHour = '\f';
  this->pSettings->nWorldTimeMinute = '\0';
  this->pSettings->nWeather = '\x01';
  this->pSettings->bHoldTime = '\x01';
  this->pSettings->bNoNametagsBehindWalls = '\x01';
  this->pSettings->bUseCJWalk = '\0';
  this->pSettings->fGravity = 0.008;
  this->pSettings->nDeadDropMoney = 0;
  *(undefined4 *)(g_pGame + 0x4d) = 0;
  uVar6 = 1;
  *(undefined4 *)(g_pGame + 0x29) = 0;
  uVar5 = 0;
  CGame::FindPlayerPed(0,1);
  CPlayerPed::Unk_100ACAB0(uVar5,uVar6);
  CGame::Unk_100A1990();
  CGame::FindPlayerPed();
  CPlayerPed::Unk_100AF740();
  uVar5 = 0;
  CGame::FindPlayerPed(0);
  CPlayerPed::Unk_100AB520(uVar5);
  CGame::Unk_100A0DF0(0);
  this->pSettings->bZoneNames = '\0';
  game::ResetPlayerColors();
  CGame::SetGravity(this->pSettings->fGravity);
  CGame::Unk_100A0CF0(0);
  CGame::Unk_100A0D30(0);
  CChat::AddDebugMessage(g_pChat,"The server is restarting..");
  return;
}

/* ---- 1000a3e0 CNetGame::Packet_PlayerSync  size=714  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::Packet_PlayerSync(CNetGame *this,Packet *pkt)

{
  uint8_t *puVar1;
  CPlayerInfo *pCVar2;
  byte bVar3;
  int iVar4;
  undefined4 *puVar5;
  char local_172;
  char local_171;
  char local_170;
  byte local_16f [3];
  ushort local_16c [2];
  undefined4 local_168;
  undefined4 local_164;
  undefined1 local_160 [2];
  undefined1 local_15e [12];
  undefined1 local_152 [4];
  undefined1 local_14e [4];
  undefined1 local_14a [4];
  undefined1 local_146 [4];
  char local_142;
  char local_141;
  byte local_140;
  undefined1 local_13f;
  undefined1 local_13e [4];
  undefined1 local_13a [4];
  undefined1 local_136 [4];
  undefined1 local_132 [12];
  undefined2 local_126;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0cbb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_(pkt->data,pkt->length,0);
  local_4 = 0;
  local_16f[1] = 0;
  local_171 = '\0';
  local_170 = '\0';
  if (this->nGameState == 5) {
    puVar1 = pkt->data;
    puVar5 = &local_164;
    for (iVar4 = 0x11; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = 0;
      puVar5 = puVar5 + 1;
    }
    local_168 = 0;
    if (*puVar1 == '(') {
      BitStream::ReadBits(local_16f + 1,8,1);
      BitStream::ReadBits(&local_168,0x20,1);
    }
    BitStream::ReadBits(local_16f + 1,8,1);
    BitStream::ReadBits(local_16c,0x10,1);
    BitStream::ReadBit(&local_172);
    if (local_172 != '\0') {
      BitStream::ReadBits(&local_164,0x10,1);
    }
    BitStream::ReadBit(&local_172);
    if (local_172 != '\0') {
      BitStream::ReadBits((int)&local_164 + 2,0x10,1);
    }
    BitStream::ReadBits(local_160,0x10,1);
    BitStream::Read(local_15e,0xc);
    BitStream::ReadNormQuat(local_152,local_14e,local_14a,local_146);
    BitStream::ReadBits(local_16f + 2,8,1);
    bVar3 = local_16f[2] & 0xf;
    local_16f[2] = local_16f[2] >> 4;
    if (bVar3 == 0xf) {
      local_141 = 'd';
    }
    else if (bVar3 == 0) {
      local_141 = '\0';
    }
    else {
      local_141 = bVar3 * '\a';
    }
    if (local_16f[2] == 0xf) {
      local_142 = 'd';
    }
    else if (local_16f[2] == 0) {
      local_142 = '\0';
    }
    else {
      local_142 = local_16f[2] * '\a';
    }
    local_16f[0] = 0;
    BitStream::ReadBits(local_16f,8,1);
    local_140 = local_140 ^ (local_140 ^ local_16f[0]) & 0x3f;
    BitStream::ReadBits(&local_13f,8,1);
    BitStream::ReadVector(local_13e,local_13a,local_136);
    BitStream::ReadBit(&local_171);
    if (local_171 == '\0') {
      local_126 = 0xffff;
    }
    else {
      BitStream::ReadBits(&local_126,0x10,1);
      BitStream::Read(local_132,0xc);
    }
    BitStream::ReadBit(&local_170);
    if (local_170 == '\0') {
      local_124[0] = 0;
    }
    else {
      BitStream::ReadBits(local_124,0x20,1);
    }
    if (((local_16c[0] < 0x3ed) &&
        (pCVar2 = this->pPools->pPlayer->pObject[local_16c[0]], pCVar2 != (CPlayerInfo *)0x0)) &&
       (pCVar2->pPlayer != (CRemotePlayerLayout *)0x0)) {
      CRemotePlayer::StoreOnFootFullSyncData(&local_164,local_168);
    }
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1000a6b0 CNetGame::Packet_VehicleSync  size=723  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::Packet_VehicleSync(CNetGame *this,Packet *pkt)

{
  uint8_t *puVar1;
  CPlayerInfo *pCVar2;
  byte bVar3;
  int iVar4;
  undefined4 *puVar5;
  char local_174;
  byte local_173 [3];
  ushort local_170 [2];
  ushort local_16c [2];
  undefined4 local_168;
  uint local_164;
  undefined4 local_160;
  undefined1 local_15c [2];
  undefined1 local_15a [2];
  undefined1 local_158 [4];
  undefined1 local_154 [4];
  undefined1 local_150 [4];
  undefined1 local_14c [4];
  undefined1 local_148 [12];
  undefined1 local_13c [4];
  undefined1 local_138 [4];
  undefined1 local_134 [4];
  float local_130;
  char local_12c;
  char local_12b;
  byte local_12a;
  undefined1 local_129;
  undefined1 local_128;
  undefined1 local_127 [2];
  undefined1 local_125 [281];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0cdb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_(pkt->data,pkt->length,0);
  local_4 = 0;
  local_173[1] = 0;
  if (this->nGameState == 5) {
    puVar1 = pkt->data;
    puVar5 = &local_160;
    for (iVar4 = 0xf; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = 0;
      puVar5 = puVar5 + 1;
    }
    *(undefined2 *)puVar5 = 0;
    *(undefined1 *)((int)puVar5 + 2) = 0;
    local_168 = 0;
    if (*puVar1 == '(') {
      BitStream::ReadBits(local_173 + 1,8,1);
      BitStream::ReadBits(&local_168,0x20,1);
    }
    BitStream::ReadBits(local_173 + 1,8,1);
    BitStream::ReadBits(local_16c,0x10,1);
    BitStream::ReadBits(&local_160,0x10,1);
    BitStream::ReadBits((int)&local_160 + 2,0x10,1);
    BitStream::ReadBits(local_15c,0x10,1);
    BitStream::ReadBits(local_15a,0x10,1);
    BitStream::ReadNormQuat(local_158,local_154,local_150,local_14c);
    BitStream::Read(local_148,0xc);
    BitStream::ReadVector(local_13c,local_138,local_134);
    BitStream::ReadBits(local_170,0x10,1);
    local_164 = (uint)local_170[0];
    local_130 = (float)local_164;
    BitStream::ReadBits(local_173 + 2,8,1);
    bVar3 = local_173[2] & 0xf;
    local_173[2] = local_173[2] >> 4;
    if (bVar3 == 0xf) {
      local_12b = 'd';
    }
    else if (bVar3 == 0) {
      local_12b = '\0';
    }
    else {
      local_12b = bVar3 * '\a';
    }
    if (local_173[2] == 0xf) {
      local_12c = 'd';
    }
    else if (local_173[2] == 0) {
      local_12c = '\0';
    }
    else {
      local_12c = local_173[2] * '\a';
    }
    local_173[0] = 0;
    BitStream::ReadBits(local_173,8,1);
    local_12a = local_12a ^ (local_12a ^ local_173[0]) & 0x3f;
    BitStream::ReadBit(&local_174);
    if (local_174 != '\0') {
      local_129 = 1;
    }
    BitStream::ReadBit(&local_174);
    if (local_174 != '\0') {
      local_128 = 1;
    }
    BitStream::ReadBit(&local_174);
    if (local_174 != '\0') {
      BitStream::ReadBits(local_125,0x20,1);
    }
    BitStream::ReadBit(&local_174);
    if (local_174 != '\0') {
      BitStream::ReadBits(local_127,0x10,1);
    }
    if (((local_16c[0] < 0x3ed) &&
        (pCVar2 = this->pPools->pPlayer->pObject[local_16c[0]], pCVar2 != (CPlayerInfo *)0x0)) &&
       (pCVar2->pPlayer != (CRemotePlayerLayout *)0x0)) {
      CRemotePlayer::StoreInCarFullSyncData(&local_160,local_168);
    }
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1000a990 CNetGame::Packet_ConnectionLost  size=143  callers=1  [reversed] ----
 * strings: 'Lost connection to the server. Reconnecting..'
 */
/* samp-re: reversed */

void __thiscall CNetGame::Packet_ConnectionLost(CNetGame *this,Packet *pkt)

{
  uint uVar1;
  
  if (this->pRakClient != (RakClientInterface *)0x0) {
    (*this->pRakClient->vtable[2])(0,0);
  }
  CChat::AddInfoMessage(g_pChat,"Lost connection to the server. Reconnecting..");
  ShutdownForRestart(this);
  if (this->pPools->pPlayer != (CPlayerPoolLayout *)0x0) {
    uVar1 = 0;
    do {
      if (((ushort)uVar1 < 0x3ec) && (this->pPools->pPlayer->bNotEmpty[uVar1 & 0xffff] != 0)) {
        CPlayerPool::Delete(uVar1,0);
      }
      uVar1 = uVar1 + 1;
    } while (uVar1 != 0x3ec);
  }
  if (g_pAudioStream != 0) {
    CAudioStream::Stop(1);
  }
  this->nGameState = 1;
  return;
}

/* ---- 1000aa20 CNetGame::Packet_ConnectionSucceeded  size=722  callers=1  [reversed] ----
 * strings: 'Connected. Joining the game...'; '0.3.7-R3'
 */
/* WARNING: Type propagation algorithm not settling */
/* samp-re: reversed */

void __thiscall CNetGame::Packet_ConnectionSucceeded(CNetGame *this,Packet *pkt)

{
  char *pcVar1;
  char cVar2;
  CPlayerPoolLayout *pCVar3;
  char *pcVar4;
  char *pcVar5;
  int iVar6;
  undefined1 local_2b8 [7];
  undefined1 local_2b1;
  uint local_2b0;
  uint local_2ac [4];
  undefined1 local_29c [276];
  char local_188 [356];
  void *pvStack_24;
  uint uStack_1c;
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0d06;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  BitStream::BitStream_data_(pkt->data,pkt->length,1);
  pcVar4 = local_188;
  for (iVar6 = 0x19; iVar6 != 0; iVar6 = iVar6 + -1) {
    pcVar4[0] = '\0';
    pcVar4[1] = '\0';
    pcVar4[2] = '\0';
    pcVar4[3] = '\0';
    pcVar4 = pcVar4 + 4;
  }
  *pcVar4 = '\0';
  local_4 = 0;
  local_2b1 = 0;
  local_2ac[2] = 0;
  local_2ac[1] = 0;
  local_2ac[3] = 0;
  local_2b0 = 0;
  BitStream::ReadBits(&local_2b1,8,1);
  BitStream::ReadBits(local_2ac + 2,0x20,1);
  BitStream::ReadBits(local_2ac + 1,0x10,1);
  BitStream::ReadBits(local_2ac + 3,0x10,1);
  BitStream::ReadBits(&local_2b0,0x20,1);
  local_2b0 = local_2b0 ^ 0xfd9;
  if (g_pChat != 0) {
    CChat::AddInfoMessage(g_pChat,"Connected. Joining the game...");
  }
  this->nGameState = 6;
  pCVar3 = this->pPools->pPlayer;
  if ((pCVar3->localPlayerName).capacity < 0x10) {
    pcVar4 = (pCVar3->localPlayerName).buf;
  }
  else {
    pcVar4 = *(char **)(pCVar3->localPlayerName).buf;
  }
  pcVar1 = pcVar4 + 1;
  do {
    cVar2 = *pcVar4;
    pcVar4 = pcVar4 + 1;
  } while (cVar2 != '\0');
  BitStream::BitStream();
  local_4 = CONCAT31(local_4._1_3_,1);
  local_2ac[0] = 0xfd9;
  BitStream::WriteBits(local_2ac,0x20,1);
  local_2b8[0] = 1;
  BitStream::WriteBits(local_2b8,8,1);
  local_2b8[0] = (undefined1)((int)pcVar4 - (int)pcVar1);
  BitStream::WriteBits(local_2b8,8,1);
  pCVar3 = this->pPools->pPlayer;
  if ((pCVar3->localPlayerName).capacity < 0x10) {
    pcVar5 = (pCVar3->localPlayerName).buf;
  }
  else {
    pcVar5 = *(char **)(pCVar3->localPlayerName).buf;
  }
  BitStream::Write(pcVar5,(int)pcVar4 - (int)pcVar1 & 0xff);
  local_2ac[0] = local_2b0;
  BitStream::WriteBits(local_2ac,0x20,1);
  RakNet::GenerateGPCI(local_188,0xc9236c,0x3e9);
  pcVar4 = local_188;
  do {
    cVar2 = *pcVar4;
    pcVar4 = pcVar4 + 1;
  } while (cVar2 != '\0');
  local_2b8[0] = (undefined1)((int)pcVar4 - (int)(local_188 + 1));
  BitStream::WriteBits(local_2b8,8,1);
  BitStream::Write(local_188,(int)pcVar4 - (int)(local_188 + 1) & 0xff);
  local_2b8[0] = 8;
  BitStream::WriteBits(local_2b8,8,1);
  BitStream::Write("0.3.7-R3",8);
  local_2ac[0] = local_2b0;
  BitStream::WriteBits(local_2ac,0x20,1);
  (*this->pRakClient->vtable[0x19])(&DAT_100e5b88,local_29c,1,8,0,0);
  uStack_1c = uStack_1c & 0xffffff00;
  BitStream::~BitStream();
  uStack_1c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = pvStack_24;
  return;
}

/* ---- 1000ad60 std::string::erase  size=117  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void std::string::erase(uint param_1,uint param_2)

{
  undefined4 *puVar1;
  uint uVar2;
  int iVar3;
  int in_ECX;
  undefined4 *puVar4;
  undefined4 *puVar5;
  
  if (*(uint *)(in_ECX + 0x14) < param_1) {
    Xran();
  }
  uVar2 = *(int *)(in_ECX + 0x14) - param_1;
  if (uVar2 < param_2) {
    param_2 = uVar2;
  }
  if (param_2 != 0) {
    puVar5 = (undefined4 *)(in_ECX + 4);
    puVar4 = puVar5;
    puVar1 = puVar5;
    if (0xf < *(uint *)(in_ECX + 0x18)) {
      puVar4 = (undefined4 *)*puVar5;
      puVar1 = (undefined4 *)*puVar5;
    }
    _memmove((void *)((int)puVar4 + param_1),(void *)((int)puVar1 + param_2 + param_1),
             uVar2 - param_2);
    iVar3 = *(int *)(in_ECX + 0x14) - param_2;
    *(int *)(in_ECX + 0x14) = iVar3;
    if (0xf < *(uint *)(in_ECX + 0x18)) {
      puVar5 = (undefined4 *)*puVar5;
    }
    *(undefined1 *)((int)puVar5 + iVar3) = 0;
  }
  return;
}

/* ---- 1000ade0 std::string::_Copy  size=115  callers=6  [reversed] ----
 */
/* samp-re: reversed */

void std::string::_Copy(uint param_1)

{
  uint uVar1;
  int in_ECX;
  uint uVar2;
  uint uVar3;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_100e0d10;
  pvStack_10 = ExceptionList;
  uVar3 = param_1 | 0xf;
  if (uVar3 != 0xffffffff) {
    uVar1 = *(uint *)(in_ECX + 0x18);
    uVar2 = uVar1 >> 1;
    param_1 = uVar3;
    if ((uVar3 / 3 < uVar2) && (uVar1 <= -uVar2 - 2)) {
      param_1 = uVar2 + uVar1;
    }
  }
  local_8 = 0;
  ExceptionList = &pvStack_10;
  crt::New(param_1 + 1);
  _Copy();
  return;
}

/* ---- 1000ae53 Catch@1000ae53  size=32  callers=0  [library] ----
 */
undefined * Catch_1000ae53(void)

{
  void *pvVar1;
  int unaff_EBP;
  
  *(int *)(unaff_EBP + -0x18) = *(int *)(unaff_EBP + 8);
  *(BADSPACEBASE **)(unaff_EBP + -0x10) = register0x00000010;
  *(undefined1 *)(unaff_EBP + -4) = 2;
  pvVar1 = crt::New(*(int *)(unaff_EBP + 8) + 1);
  *(void **)(unaff_EBP + 8) = pvVar1;
  return &DAT_1000ae73;
}

/* ---- 1000ae7c std::string::_Copy  size=111  callers=1  [library] ----
 */
/* inline/compiler-generated */

void std::string::_Copy(void)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  undefined4 *in_EDX;
  uint unaff_EBX;
  int unaff_EBP;
  int unaff_ESI;
  undefined4 *puVar4;
  undefined4 *puVar5;
  
  uVar2 = *(uint *)(unaff_EBP + 0xc);
  iVar3 = 0;
  if (uVar2 != 0) {
    if (*(uint *)(unaff_ESI + 0x18) < 0x10) {
      puVar4 = (undefined4 *)(unaff_ESI + 4);
    }
    else {
      puVar4 = *(undefined4 **)(unaff_ESI + 4);
    }
    puVar5 = in_EDX;
    for (uVar1 = uVar2 >> 2; uVar1 != 0; uVar1 = uVar1 - 1) {
      *puVar5 = *puVar4;
      puVar4 = puVar4 + 1;
      puVar5 = puVar5 + 1;
    }
    for (uVar2 = uVar2 & 3; uVar2 != 0; uVar2 = uVar2 - 1) {
      *(undefined1 *)puVar5 = *(undefined1 *)puVar4;
      puVar4 = (undefined4 *)((int)puVar4 + 1);
      puVar5 = (undefined4 *)((int)puVar5 + 1);
    }
    unaff_ESI = *(int *)(unaff_EBP + -0x14);
    iVar3 = *(int *)(unaff_EBP + 0xc);
  }
  if (0xf < *(uint *)(unaff_ESI + 0x18)) {
    crt::Delete(*(void **)(unaff_ESI + 4));
    in_EDX = *(undefined4 **)(unaff_EBP + 8);
    iVar3 = *(int *)(unaff_EBP + 0xc);
  }
  puVar4 = (undefined4 *)(unaff_ESI + 4);
  *(undefined1 *)puVar4 = 0;
  *puVar4 = in_EDX;
  *(uint *)(unaff_ESI + 0x18) = unaff_EBX;
  *(int *)(unaff_ESI + 0x14) = iVar3;
  if (0xf < unaff_EBX) {
    puVar4 = in_EDX;
  }
  *(undefined1 *)((int)puVar4 + iVar3) = 0;
  ExceptionList = *(void **)(unaff_EBP + -0xc);
  return;
}

/* ---- 1000aeeb Catch@1000aeeb  size=48  callers=0  [library] ----
 */
void Catch_1000aeeb(void)

{
  int iVar1;
  int unaff_EBP;
  
  iVar1 = *(int *)(unaff_EBP + -0x14);
  if (0xf < *(uint *)(iVar1 + 0x18)) {
    crt::Delete(*(void **)(iVar1 + 4));
  }
  *(undefined4 *)(iVar1 + 0x18) = 0xf;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(undefined1 *)(iVar1 + 4) = 0;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

/* ---- 1000af20 CNetGame::UpdateNetwork  size=359  callers=1  [reversed] ----
 * strings: 'You are banned from this server.'; 'Failed to initialize encryption.'; 'The server is full. Retrying...'; 'Wrong server password.'; "The server didn't respond. Retrying.."
 */
/* samp-re: reversed */

void __thiscall CNetGame::UpdateNetwork(CNetGame *this)

{
  uint8_t uVar1;
  Packet *pkt;
  char *pcVar2;
  
  pkt = (Packet *)(*this->pRakClient->vtable[8])();
  do {
    if (pkt == (Packet *)0x0) {
      return;
    }
    uVar1 = *pkt->data;
    if (uVar1 == '(') {
      uVar1 = pkt->data[5];
    }
    switch(uVar1) {
    case '\f':
      Packet_AuthKey(this,pkt);
      break;
    case '\x1d':
      pcVar2 = "The server didn\'t respond. Retrying..";
      goto LAB_1000b049;
    case '\x1f':
      pcVar2 = "The server is full. Retrying...";
LAB_1000b049:
      CChat::AddInfoMessage(g_pChat,pcVar2);
      this->nGameState = 1;
      break;
    case ' ':
      Packet_DisconnectionNotification(this,pkt);
      break;
    case '!':
      Packet_ConnectionLost(this,pkt);
      break;
    case '\"':
      Packet_ConnectionSucceeded(this,pkt);
      break;
    case '#':
      CChat::AddInfoMessage(g_pChat,"Failed to initialize encryption.");
      break;
    case '$':
      CChat::AddInfoMessage(g_pChat,"You are banned from this server.");
      break;
    case '%':
      CChat::AddInfoMessage(g_pChat,"Wrong server password.");
      (*this->pRakClient->vtable[2])(0,0);
      break;
    case 200:
      Packet_VehicleSync(this,pkt);
      break;
    case 0xcb:
      Packet_AimSync(this,pkt);
      break;
    case 0xce:
      Packet_BulletSync(this,pkt);
      break;
    case 0xcf:
      Packet_PlayerSync(this,pkt);
      break;
    case 0xd0:
      Packet_MarkersSync(this,pkt);
      break;
    case 0xd1:
      Packet_UnoccupiedSync(this,pkt);
      break;
    case 0xd2:
      Packet_TrailerSync(this,pkt);
      break;
    case 0xd3:
      Packet_PassengerSync(this,pkt);
    }
    (*this->pRakClient->vtable[9])(pkt);
    pkt = (Packet *)(*this->pRakClient->vtable[8])();
  } while( true );
}

/* ---- 1000b1a0 std::string::_Grow  size=202  callers=0  [reversed] ----
 */
/* samp-re: reversed */

bool std::string::_Grow(uint param_1,char param_2)

{
  undefined4 *_Memory;
  undefined4 *in_ECX;
  uint uVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  if (param_1 == 0xffffffff) {
    Xlen();
  }
  uVar1 = in_ECX[6];
  if (param_1 <= uVar1) {
    if ((param_2 != '\0') && (param_1 < 0x10)) {
      uVar2 = in_ECX[5];
      if (param_1 < (uint)in_ECX[5]) {
        uVar2 = param_1;
      }
      if (0xf < uVar1) {
        _Memory = (undefined4 *)in_ECX[1];
        if (uVar2 != 0) {
          puVar3 = _Memory;
          puVar4 = in_ECX;
          for (uVar1 = uVar2 >> 2; puVar4 = puVar4 + 1, uVar1 != 0; uVar1 = uVar1 - 1) {
            *puVar4 = *puVar3;
            puVar3 = puVar3 + 1;
          }
          for (uVar1 = uVar2 & 3; uVar1 != 0; uVar1 = uVar1 - 1) {
            *(undefined1 *)puVar4 = *(undefined1 *)puVar3;
            puVar3 = (undefined4 *)((int)puVar3 + 1);
            puVar4 = (undefined4 *)((int)puVar4 + 1);
          }
        }
        crt::Delete(_Memory);
      }
      in_ECX[5] = uVar2;
      in_ECX[6] = 0xf;
      *(undefined1 *)(uVar2 + 4 + (int)in_ECX) = 0;
      return param_1 != 0;
    }
    if (param_1 == 0) {
      in_ECX[5] = 0;
      if (0xf < uVar1) {
        *(undefined1 *)in_ECX[1] = 0;
        return false;
      }
      *(undefined1 *)(in_ECX + 1) = 0;
    }
    return param_1 != 0;
  }
  _Copy(param_1,in_ECX[5]);
  return param_1 != 0;
}

/* ---- 1000b270 CNetGame::Process  size=263  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::Process(CNetGame *this)

{
  NetGameSettings *pNVar1;
  int iVar2;
  int iVar3;
  
  watchdog::Tick();
  iVar2 = watchdog::Counter(1);
  UpdateNetwork(this);
  pNVar1 = this->pSettings;
  if (pNVar1->bHoldTime != '\0') {
    CGame::SetWorldTime(pNVar1->nWorldTimeHour,pNVar1->nWorldTimeMinute);
  }
  CGame::Unk_100A1170();
  if (this->nGameState == 5) {
    if ((g_pDownloader == 0) || (*(char *)(g_pDownloader + 0x221) != '\0')) {
      if ((g_pDownloadWindow != 0) && (*(int *)(g_pDownloadWindow + 0x30) != 0)) {
        CDownloadWindow::Hide();
      }
      UpdatePlayers(this);
    }
    else {
      CDownloader::Process();
      ProcessModelsLoading(this);
    }
  }
  else {
    ProcessConnectingScene(this);
  }
  if (this->nGameState == 1) {
    UpdateConnecting(this);
  }
  iVar3 = watchdog::Counter(0);
  if (iVar3 - iVar2 < 1) {
    iVar2 = watchdog::Reapply(0x45,1,6,0xc,0x11,2,0x32);
    if (iVar2 != 0x45) {
                    /* WARNING: Subroutine does not return */
      crt::Exit(0);
    }
  }
  if (g_10117480 == 0x45) {
    iVar2 = watchdog::Reapply(0x4d,1,6,0xc,0x11,2,0x32);
    if (iVar2 != 0x45) {
                    /* WARNING: Subroutine does not return */
      crt::Exit(0);
    }
  }
  return;
}

/* ---- 1000b380 std::string::assign_substr  size=227  callers=7  [reversed] ----
 */
/* samp-re: reversed */

void std::string::assign_substr(int param_1,uint param_2,uint param_3)

{
  int *piVar1;
  int in_ECX;
  uint uVar2;
  uint uVar3;
  undefined4 *puVar4;
  int *piVar5;
  
  if (*(uint *)(param_1 + 0x14) < param_2) {
    Xran();
  }
  uVar3 = *(int *)(param_1 + 0x14) - param_2;
  if (param_3 < uVar3) {
    uVar3 = param_3;
  }
  if (in_ECX != param_1) {
    if (uVar3 == 0xffffffff) {
      Xlen();
    }
    if (*(uint *)(in_ECX + 0x18) < uVar3) {
      _Copy(uVar3,*(undefined4 *)(in_ECX + 0x14));
    }
    else if (uVar3 == 0) {
      *(undefined4 *)(in_ECX + 0x14) = 0;
      if (*(uint *)(in_ECX + 0x18) < 0x10) {
        *(undefined1 *)(in_ECX + 4) = 0;
        return;
      }
      **(undefined1 **)(in_ECX + 4) = 0;
      return;
    }
    if (uVar3 != 0) {
      if (*(uint *)(param_1 + 0x18) < 0x10) {
        param_1 = param_1 + 4;
      }
      else {
        param_1 = *(int *)(param_1 + 4);
      }
      piVar1 = (int *)(in_ECX + 4);
      piVar5 = piVar1;
      if (0xf < *(uint *)(in_ECX + 0x18)) {
        piVar5 = (undefined4 *)*piVar1;
      }
      puVar4 = (undefined4 *)(param_2 + param_1);
      for (uVar2 = uVar3 >> 2; uVar2 != 0; uVar2 = uVar2 - 1) {
        *piVar5 = *puVar4;
        puVar4 = puVar4 + 1;
        piVar5 = piVar5 + 1;
      }
      for (uVar2 = uVar3 & 3; uVar2 != 0; uVar2 = uVar2 - 1) {
        *(undefined1 *)piVar5 = *(undefined1 *)puVar4;
        puVar4 = (undefined4 *)((int)puVar4 + 1);
        piVar5 = (undefined4 *)((int)piVar5 + 1);
      }
      *(uint *)(in_ECX + 0x14) = uVar3;
      if (0xf < *(uint *)(in_ECX + 0x18)) {
        piVar1 = (int *)*piVar1;
      }
      *(undefined1 *)((int)piVar1 + uVar3) = 0;
    }
    return;
  }
  erase(uVar3 + param_2,0xffffffff);
  erase(0,param_2);
  return;
}

/* ---- 1000b470 std::string::assign  size=234  callers=8  [reversed] ----
 */
/* samp-re: reversed */

void std::string::assign(undefined4 *param_1,uint param_2)

{
  undefined4 *puVar1;
  int in_ECX;
  undefined4 *puVar2;
  uint uVar3;
  
  uVar3 = *(uint *)(in_ECX + 0x18);
  if (uVar3 < 0x10) {
    puVar1 = (undefined4 *)(in_ECX + 4);
  }
  else {
    puVar1 = *(undefined4 **)(in_ECX + 4);
  }
  if (puVar1 <= param_1) {
    puVar1 = (undefined4 *)(in_ECX + 4);
    puVar2 = puVar1;
    if (0xf < uVar3) {
      puVar2 = (undefined4 *)*puVar1;
    }
    if (param_1 < (undefined4 *)(*(int *)(in_ECX + 0x14) + (int)puVar2)) {
      if (0xf < uVar3) {
        puVar1 = (undefined4 *)*puVar1;
      }
      assign_substr(in_ECX,(int)param_1 - (int)puVar1,param_2);
      return;
    }
  }
  if (param_2 == 0xffffffff) {
    Xlen();
  }
  if (*(uint *)(in_ECX + 0x18) < param_2) {
    _Copy(param_2,*(undefined4 *)(in_ECX + 0x14));
  }
  else if (param_2 == 0) {
    *(undefined4 *)(in_ECX + 0x14) = 0;
    if (*(uint *)(in_ECX + 0x18) < 0x10) {
      *(undefined1 *)(in_ECX + 4) = 0;
      return;
    }
    **(undefined1 **)(in_ECX + 4) = 0;
    return;
  }
  if (param_2 != 0) {
    if (*(uint *)(in_ECX + 0x18) < 0x10) {
      puVar1 = (undefined4 *)(in_ECX + 4);
    }
    else {
      puVar1 = *(undefined4 **)(in_ECX + 4);
    }
    for (uVar3 = param_2 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
      *puVar1 = *param_1;
      param_1 = param_1 + 1;
      puVar1 = puVar1 + 1;
    }
    for (uVar3 = param_2 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
      *(undefined1 *)puVar1 = *(undefined1 *)param_1;
      param_1 = (undefined4 *)((int)param_1 + 1);
      puVar1 = (undefined4 *)((int)puVar1 + 1);
    }
    *(uint *)(in_ECX + 0x14) = param_2;
    if (0xf < *(uint *)(in_ECX + 0x18)) {
      *(undefined1 *)(*(int *)(in_ECX + 4) + param_2) = 0;
      return;
    }
    *(undefined1 *)(in_ECX + 4 + param_2) = 0;
  }
  return;
}

/* ---- 1000b5f0 CNetGame::CNetGame  size=488  callers=1  [reversed] ----
 * strings: 'nonametagstatus'; '{FFFFFF}SA-MP {B9C9BF}0.3.7-R3 {FFFFFF}Started'
 */
/* samp-re: reversed */

CNetGame * __thiscall CNetGame::CNetGame(CNetGame *this,char *host,int port,char *nick,char *pass)

{
  char cVar1;
  NetGameSettings *pNVar2;
  RakClientInterface *pRVar3;
  char *pcVar4;
  DWORD DVar5;
  int iVar6;
  int *piVar7;
  
  pNVar2 = SampCalloc(1,0x3a);
  this->pSettings = pNVar2;
  pcVar4 = this->szHostname;
  for (iVar6 = 0x40; iVar6 != 0; iVar6 = iVar6 + -1) {
    pcVar4[0] = '\0';
    pcVar4[1] = '\0';
    pcVar4[2] = '\0';
    pcVar4[3] = '\0';
    pcVar4 = pcVar4 + 4;
  }
  pcVar4 = this->szHostAddress;
  for (iVar6 = 0x40; iVar6 != 0; iVar6 = iVar6 + -1) {
    pcVar4[0] = '\0';
    pcVar4[1] = '\0';
    pcVar4[2] = '\0';
    pcVar4[3] = '\0';
    pcVar4 = pcVar4 + 4;
  }
  builtin_strncpy(this->szHostname,"SA-MP",6);
  _strncpy(this->szHostAddress,host,0x101);
  this->nPort = port;
  pRVar3 = (RakClientInterface *)RakNetworkFactory::GetRakClientInterface();
  this->pRakClient = pRVar3;
  InitPools(this);
  pcVar4 = nick;
  do {
    cVar1 = *pcVar4;
    pcVar4 = pcVar4 + 1;
  } while (cVar1 != '\0');
  std::string::assign(nick,(int)pcVar4 - (int)(nick + 1));
  RakNet::InitEncryption(port);
  RakNet::RegisterCoreRPCs(this->pRakClient,this->pRakClient);
  RakNet::RegisterScriptRPCs();
  (*this->pRakClient->vtable[4])(pass);
  piVar7 = this->aMapIcons;
  for (iVar6 = 100; iVar6 != 0; iVar6 = iVar6 + -1) {
    *piVar7 = 0;
    piVar7 = piVar7 + 1;
  }
  CGame::Unk_100A0D30(0);
  CGame::Unk_100A0DF0(0);
  this->pSettings->nDeadDropMoney = 0;
  this->pSettings->iClassesAvailable = 0;
  this->pSettings->bNoNametagsBehindWalls = '\x01';
  this->pSettings->bHoldTime = '\x01';
  this->pSettings->bUseCJWalk = '\0';
  this->pSettings->bDisableEnterExits = '\0';
  this->pSettings->bZoneNames = '\0';
  this->pSettings->bInstagib = '\0';
  this->pSettings->fNameTagsDrawDist = 60.0;
  this->pSettings->bFriendlyFire = '\x01';
  this->pSettings->nWorldTimeHour = '\f';
  this->pSettings->nWorldTimeMinute = '\0';
  this->pSettings->nWeather = '\x01';
  this->pSettings->fGravity = 0.008;
  this->bNametagStatus = '\x01';
  if (g_pConfig != 0) {
    iVar6 = CConfig::GetIntValue("nonametagstatus");
    if (iVar6 != 0) {
      this->bNametagStatus = '\0';
    }
  }
  this->bDisableCollision = '\0';
  this->bUpdateCameraTarget = '\0';
  DVar5 = GetTickCount();
  this->lastConnectAttempt = DVar5;
  this->nGameState = 1;
  this->bLanMode = 0;
  this->bModelsLoading = '\0';
  if (g_pChat != 0) {
    CChat::AddInfoMessage(g_pChat,"{FFFFFF}SA-MP {B9C9BF}0.3.7-R3 {FFFFFF}Started");
  }
  return this;
}

