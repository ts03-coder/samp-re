/*
 * Module: net/NetRPC (own)
 * Range: 0x1000E000-0x10012B00
 * Notes: core RPC handlers, RegisterCoreRPCs 0x10012100
 * Functions: 70
 */

/* ---- 1000e0e0 CLocalPlayer::ResetSurfing  size=20  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CLocalPlayer::ResetSurfing(void)

{
  CLocalPlayer *in_ECX;
  
  in_ECX->nSurfingMode = 0;
  SetUnk2DA(in_ECX,0,0);
  return;
}

/* ---- 1000e130 CPlayerPool::IsNPC  size=33  callers=3  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPool::IsNPC(ushort param_1)

{
  int iVar1;
  int in_ECX;
  
  if ((param_1 < 0x3ed) && (iVar1 = *(int *)(in_ECX + 4 + (uint)param_1 * 4), iVar1 != 0)) {
    return *(undefined4 *)(iVar1 + 0x28);
  }
  return 0;
}

/* ---- 1000e260 RPC::DisableCheckpoint  size=13  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::DisableCheckpoint(RPCParameters *rpcParams)

{
  *(undefined4 *)(g_pGame + 0x4d) = 0;
  return;
}

/* ---- 1000e270 RPC::DisableRaceCheckpoint  size=13  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::DisableRaceCheckpoint(RPCParameters *rpcParams)

{
  *(undefined4 *)(g_pGame + 0x29) = 0;
  return;
}

/* ---- 1000e280 RPC::SrvNetStats  size=132  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SrvNetStats(RPCParameters *rpcParams)

{
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0dab;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::Read(&DAT_1012e6b8,0x128);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1000e310 RPC::GameModeRestart  size=11  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::GameModeRestart(RPCParameters *rpcParams)

{
  CNetGame::ShutdownForRestart(g_pNetGame);
  return;
}

/* ---- 1000e330 RPC::WorldVehicleAdd  size=569  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::WorldVehicleAdd(RPCParameters *rpcParams)

{
  int iVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar2;
  ushort local_160;
  undefined2 uStack_15e;
  undefined2 local_15c;
  undefined2 uStack_15a;
  undefined4 local_158;
  undefined4 local_154;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined4 local_144;
  undefined4 local_140;
  undefined4 local_13c;
  byte local_138 [15];
  int iStack_129;
  undefined1 uStack_125;
  undefined2 local_124;
  undefined1 local_122;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0dcb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  local_4 = 0;
  if (iVar1 == 0) {
LAB_1000e53f:
    local_4 = 0xffffffff;
    BitStream::~BitStream();
    ExceptionList = local_c;
    return;
  }
  local_160 = 0;
  uStack_15e = 0;
  local_15c = 0;
  uStack_15a = 0;
  local_158 = 0;
  local_154 = 0;
  local_138[0] = 0;
  local_138[1] = 0;
  local_138[2] = 0;
  local_138[3] = 0;
  local_150 = 0;
  local_138[4] = 0;
  local_138[5] = 0;
  local_138[6] = 0;
  local_138[7] = 0;
  local_14c = 0;
  local_138[8] = 0;
  local_138[9] = 0;
  local_138[10] = 0;
  local_138[0xb] = 0;
  local_148 = 0;
  local_138[0xc] = 0;
  local_138[0xd] = 0;
  local_138[0xe] = '\0';
  local_144 = 0;
  iStack_129 = 0;
  uStack_125 = 0;
  local_140 = 0;
  local_124 = 0;
  local_13c = 0;
  local_122 = 0;
  BitStream::Read(&local_160,0x28);
  BitStream::Read(local_138,0x17);
  RakNet::GetTimeNS();
  if ((CONCAT22(local_15c,uStack_15e) < 400) || (0x263 < CONCAT22(local_15c,uStack_15e)))
  goto LAB_1000e53f;
  CVehiclePool::New(&local_160);
  if (((1999 < local_160) || (*(int *)(iVar1 + 0x3074 + (uint)local_160 * 4) == 0)) ||
     (*(int *)(iVar1 + 0x1134 + (uint)local_160 * 4) == 0)) goto LAB_1000e514;
  if (CONCAT22(local_15c,uStack_15e) == 0x219) {
    uStack_15e = 0x239;
LAB_1000e47a:
    local_15c = 0;
    local_160 = local_160 + 1;
    CVehiclePool::New(&local_160);
    local_160 = local_160 + 1;
    CVehiclePool::New(&local_160);
    local_160 = local_160 + 1;
    CVehiclePool::New(&local_160);
  }
  else if (CONCAT22(local_15c,uStack_15e) == 0x21a) {
    uStack_15e = 0x23a;
    goto LAB_1000e47a;
  }
  iVar1 = CVehicle::GetVehicleSubtype();
  if (iVar1 == 1) {
    iVar1 = 0;
    uVar2 = extraout_ECX;
    do {
      if (local_138[iVar1] != 0) {
        CVehicle::AddComponent
                  (CONCAT22((short)((uint)uVar2 >> 0x10),(ushort)local_138[iVar1]) + 999);
        uVar2 = extraout_ECX_00;
      }
      iVar1 = iVar1 + 1;
    } while (iVar1 < 0xe);
    if (local_138[0xe] != '\0') {
      CVehicle::SetPaintjob(local_138[0xe] + -1);
    }
  }
  iVar1 = CONCAT13(local_122,CONCAT21(local_124,uStack_125));
  if ((iStack_129 != -1) || (iVar1 != -1)) {
    CVehicle::SetColor(iStack_129,iVar1);
  }
  RakNet::GetTimeNS();
LAB_1000e514:
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1000e570 RPC::SelectObject  size=177  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SelectObject(RPCParameters *rpcParams)

{
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0deb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  if ((g_pTextDrawSelection != (int *)0x0) && (*g_pTextDrawSelection != 0)) {
    CTextDrawSelection::Disable();
  }
  if ((g_pObjEditA != 0) && (*(int *)(g_pObjEditA + 0x80) != 0)) {
    CObjectEdit::Stop(0);
  }
  if (g_pObjectSelection != 0) {
    CObjectSelection::Enable(1);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1000e630 RPC::CancelEdit  size=162  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::CancelEdit(RPCParameters *rpcParams)

{
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0e0b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  if ((g_pObjEditA != 0) && (*(int *)(g_pObjEditA + 0x80) != 0)) {
    CObjectEdit::Stop(0);
  }
  if ((g_pObjectSelection != (int *)0x0) && (*g_pObjectSelection != 0)) {
    CObjectSelection::Enable(0);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1000e6e0 RPC::ToggleCameraTargetNotify  size=95  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::ToggleCameraTargetNotify(RPCParameters *rpcParams)

{
  undefined1 local_115 [277];
  
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_115[0] = 0;
  BitStream::ReadBit(local_115);
  if (g_pNetGame != 0) {
    *(undefined1 *)(g_pNetGame + 0x233) = local_115[0];
  }
  BitStream::~BitStream();
  return;
}

/* ---- 1000e740 Checksum  size=35  callers=1  [reversed] ----
 */
/* samp-re: reversed */

byte Checksum(int param_1,ushort param_2)

{
  byte bVar1;
  uint uVar2;
  
  bVar1 = 0;
  uVar2 = 0;
  if (param_2 != 0) {
    do {
      bVar1 = bVar1 ^ *(byte *)(uVar2 + param_1) & 0xcc;
      uVar2 = uVar2 + 1;
    } while (uVar2 != param_2);
  }
  return bVar1;
}

/* ---- 1000e770 RPC::WorldActorAdd  size=240  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::WorldActorAdd(RPCParameters *rpcParams)

{
  int iVar1;
  ushort local_13c;
  undefined2 uStack_13a;
  undefined2 local_138;
  undefined2 uStack_136;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined2 local_124;
  undefined1 local_122;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0e2b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  if (*(int *)(*(int *)(g_pNetGame + 0x3de) + 4) != 0) {
    local_13c = 0;
    uStack_13a = 0;
    local_138 = 0;
    uStack_136 = 0;
    local_134 = 0;
    local_130 = 0;
    local_12c = 0;
    local_128 = 0;
    local_124 = 0;
    local_122 = 0;
    BitStream::Read(&local_13c,0x1b);
    iVar1 = game::IsPedModel(CONCAT22(local_138,uStack_13a));
    if (iVar1 != 0) {
      CActorPool::New(&local_13c);
    }
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1000e860 FUN_1000e860  size=141  callers=0  [todo] ----
 */
void FUN_1000e860(undefined4 *param_1)

{
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0e4b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (*param_1,((int)(param_1[1] + ((int)param_1[1] >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  if (g_pDownloader != 0) {
    FUN_1000ba20();
    FUN_1000d7f0(0);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1000e8f0 FUN_1000e8f0  size=136  callers=0  [todo] ----
 */
void FUN_1000e8f0(undefined4 *param_1)

{
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0e6b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (*param_1,((int)(param_1[1] + ((int)param_1[1] >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  if (g_pDownloader != 0) {
    *(undefined1 *)(g_pDownloader + 0x221) = 1;
    FUN_1000bd80();
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1000e980 RakNet::UnregisterCoreRPCs  size=559  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void RakNet::UnregisterCoreRPCs(int *param_1)

{
  (**(code **)(*param_1 + 0x60))(&DAT_100e5f1c);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5f18);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5f14);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5f10);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5f0c);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5f08);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5f04);
  (**(code **)(*param_1 + 0x60))(&DAT_100e58e4);
  (**(code **)(*param_1 + 0x60))(&DAT_100e580c);
  (**(code **)(*param_1 + 0x60))(&DAT_100e58f8);
  (**(code **)(*param_1 + 0x60))(&DAT_100e58f0);
  (**(code **)(*param_1 + 0x60))(&DAT_100e58f4);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5f00);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5efc);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5ef8);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5ef4);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5ef0);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5eec);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5ee8);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5ee4);
  (**(code **)(*param_1 + 0x60))(&DAT_100e58ec);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5ee0);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5edc);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5ed8);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5ed4);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5b28);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5ed0);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5ecc);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5ec8);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5ec4);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5ec0);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5ebc);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5eb8);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5eb4);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5620);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5eb0);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5eac);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5ea8);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5ea4);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5ea0);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5e9c);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5e98);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5e94);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5e90);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5e8c);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5e88);
  return;
}

/* ---- 1000ebb0 RPC::SetWorldTime  size=151  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetWorldTime(RPCParameters *rpcParams)

{
  undefined1 local_121 [277];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0e8b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_121,8,1);
  *(undefined1 *)(*(int *)(g_pNetGame + 0x3d5) + 0x2c) = local_121[0];
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1000ec50 RPC::ClientMessage  size=232  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::ClientMessage(RPCParameters *rpcParams)

{
  int iVar1;
  undefined4 *puVar2;
  uint local_238;
  undefined4 local_234 [71];
  undefined4 local_118 [65];
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_100e0eab;
  local_14 = ExceptionList;
  ExceptionList = &local_14;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  puVar2 = local_118;
  for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  local_c = 0;
  BitStream::ReadBits(local_234,0x20,1);
  BitStream::ReadBits(&local_238,0x20,1);
  if (local_238 < 0x100) {
    BitStream::Read(local_118,local_238);
    *(undefined1 *)((int)local_118 + local_238) = 0;
    CChat::AddMessage(local_234[0],local_118);
  }
  local_c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_14;
  return;
}

/* ---- 1000ed40 RPC::CreatePickup  size=181  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::CreatePickup(RPCParameters *rpcParams)

{
  undefined4 local_138;
  undefined1 local_134 [296];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0ecb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(&local_138,0x20,1);
  BitStream::Read(local_134,0x14);
  if (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0x10) != 0) {
    CPickupPool::New(local_134,local_138);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1000ee00 RPC::DestroyPickup  size=160  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::DestroyPickup(RPCParameters *rpcParams)

{
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0eeb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_124,0x20,1);
  if (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0x10) != 0) {
    CPickupPool::Delete(local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1000eea0 RPC::Unk151  size=159  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::Unk151(RPCParameters *rpcParams)

{
  undefined1 local_121 [277];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0f0b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_121,8,1);
  CPickupPool::DeleteDroppedWeapons(local_121[0]);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1000ef40 RPC::ScmEvent  size=236  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::ScmEvent(RPCParameters *rpcParams)

{
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0f2b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(&local_128,0x10,1);
  BitStream::ReadBits(&local_130,0x20,1);
  BitStream::ReadBits(&local_134,0x20,1);
  BitStream::ReadBits(&local_12c,0x20,1);
  BitStream::ReadBits(local_124,0x20,1);
  util::ScmEvent(local_128,local_130,local_134,local_12c,local_124[0]);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1000f030 RPC::SetWeather  size=168  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetWeather(RPCParameters *rpcParams)

{
  undefined1 local_121 [277];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0f4b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_121,8,1);
  *(undefined1 *)(*(int *)(g_pNetGame + 0x3d5) + 0x2e) = local_121[0];
  CGame::Unk_100A0430(local_121[0]);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1000f0e0 RPC::SetPlayerTime  size=211  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetPlayerTime(RPCParameters *rpcParams)

{
  undefined1 local_122;
  undefined1 local_121 [277];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0f6b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_121,8,1);
  BitStream::ReadBits(&local_122,8,1);
  CGame::SetWorldTime(local_121[0],local_122);
  *(undefined1 *)(*(int *)(g_pNetGame + 0x3d5) + 0x2c) = local_121[0];
  *(undefined1 *)(*(int *)(g_pNetGame + 0x3d5) + 0x2d) = local_122;
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1000f1c0 RPC::ToggleClock  size=218  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::ToggleClock(RPCParameters *rpcParams)

{
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0f8b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_124,8,1);
  CGame::Unk_100A0D30(local_124[0]);
  if ((char)local_124[0] == '\0') {
    *(undefined1 *)(*(int *)(g_pNetGame + 0x3d5) + 0x1f) = 1;
    CGame::GetWorldTime(*(int *)(g_pNetGame + 0x3d5) + 0x2c,*(int *)(g_pNetGame + 0x3d5) + 0x2d);
  }
  else {
    *(undefined1 *)(*(int *)(g_pNetGame + 0x3d5) + 0x1f) = 0;
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1000f2a0 RPC::SetPlayerSkillLevel  size=297  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetPlayerSkillLevel(RPCParameters *rpcParams)

{
  int *piVar1;
  int iVar2;
  ushort local_12c [2];
  undefined4 local_128;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0fab;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_12c,0x10,1);
  BitStream::ReadBits(local_124,0x20,1);
  BitStream::ReadBits(&local_128,0x10,1);
  iVar2 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
  if (iVar2 != 0) {
    if (local_12c[0] == *(ushort *)(iVar2 + 0x2f1c)) {
      iVar2 = CGame::FindPlayerPed();
      if (iVar2 == 0) goto LAB_1000f3a0;
    }
    else if ((((0x3eb < local_12c[0]) || (*(int *)(iVar2 + 0xfb4 + (uint)local_12c[0] * 4) == 0)) ||
             (piVar1 = *(int **)(iVar2 + 4 + (uint)local_12c[0] * 4), piVar1 == (int *)0x0)) ||
            (((piVar1 = (int *)*piVar1, piVar1 == (int *)0x0 || (*piVar1 == 0)) ||
             (*(char *)((int)piVar1 + 0x10a) == '\0')))) goto LAB_1000f3a0;
    CPlayerPed::SetWeaponSkill(local_124[0],local_128);
  }
LAB_1000f3a0:
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1000f3d0 RPC::Create3DTextLabel  size=421  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::Create3DTextLabel(RPCParameters *rpcParams)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined1 *puVar4;
  undefined4 uVar5;
  uint local_95c;
  undefined4 local_958;
  undefined4 local_954;
  undefined4 local_950;
  undefined4 local_94c;
  undefined4 local_948;
  undefined4 local_944;
  undefined4 local_940;
  undefined4 local_93c;
  undefined1 local_938 [280];
  undefined4 local_820 [515];
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_100e0fcb;
  local_14 = ExceptionList;
  ExceptionList = &local_14;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_c = 0;
  if (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0x1c) != 0) {
    puVar2 = local_820;
    for (iVar1 = 0x200; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar2 = 0;
      puVar2 = puVar2 + 1;
    }
    local_95c = local_95c & 0xffffff00;
    *(undefined1 *)puVar2 = 0;
    BitStream::ReadBits(&local_93c,0x10,1);
    BitStream::ReadBits(&local_944,0x20,1);
    BitStream::ReadBits(&local_94c,0x20,1);
    BitStream::ReadBits(&local_954,0x20,1);
    BitStream::ReadBits(&local_958,0x20,1);
    BitStream::ReadBits(&local_948,0x20,1);
    BitStream::ReadBits(&local_95c,8,1);
    BitStream::ReadBits(&local_940,0x10,1);
    BitStream::ReadBits(&local_950,0x10,1);
    uVar5 = 0;
    puVar4 = local_938;
    puVar2 = local_820;
    uVar3 = 0x800;
    StringCompressor::Instance(puVar2,0x800,puVar4,0);
    StringCompressor::DecodeString(puVar2,uVar3,puVar4,uVar5);
    if ((ushort)local_93c < 0x800) {
      CLabelPool::New(local_93c,local_820,local_944,local_94c,local_954,local_958,local_948,
                      local_95c,local_940,local_950);
    }
  }
  local_c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_14;
  return;
}

/* ---- 1000f580 RPC::Delete3DTextLabel  size=184  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::Delete3DTextLabel(RPCParameters *rpcParams)

{
  int iVar1;
  uint local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0feb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0x1c);
  local_4 = 0;
  if (((iVar1 != 0) && (BitStream::ReadBits(local_124,0x10,1), (ushort)local_124[0] < 0x800)) &&
     (*(int *)(iVar1 + 0xe800 + (local_124[0] & 0xffff) * 4) != 0)) {
    CLabelPool::Delete(local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1000f640 RPC::ChatBubble  size=355  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::ChatBubble(RPCParameters *rpcParams)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  byte local_249;
  undefined4 local_248;
  undefined4 local_244;
  undefined4 local_240;
  uint local_23c [71];
  undefined4 local_120 [67];
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_100e100b;
  local_14 = ExceptionList;
  ExceptionList = &local_14;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_c = 0;
  if ((g_pNetGame != 0) && (iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8), iVar1 != 0)) {
    puVar3 = local_120;
    for (iVar2 = 0x40; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar3 = 0;
      puVar3 = puVar3 + 1;
    }
    *(undefined1 *)puVar3 = 0;
    BitStream::ReadBits(local_23c,0x10,1);
    BitStream::ReadBits(&local_244,0x20,1);
    BitStream::ReadBits(&local_248,0x20,1);
    BitStream::ReadBits(&local_240,0x20,1);
    BitStream::ReadBits(&local_249,8,1);
    if (local_249 < 0x91) {
      BitStream::Read(local_120,local_249);
      *(undefined1 *)((int)local_120 + (uint)local_249) = 0;
      if (((ushort)local_23c[0] < 0x3ec) &&
         (*(int *)(iVar1 + 0xfb4 + (local_23c[0] & 0xffff) * 4) != 0)) {
        CChatBubble::Add(local_23c[0],local_120,local_244,local_248,local_240);
      }
    }
  }
  local_c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_14;
  return;
}

/* ---- 1000f7b0 RPC::ShowDialog  size=495  callers=0  [reversed] ----
 */
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* samp-re: reversed */

void __cdecl RPC::ShowDialog(RPCParameters *rpcParams)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  undefined1 *puVar6;
  undefined4 uVar7;
  undefined1 local_145a;
  undefined1 local_1459;
  short local_1458 [2];
  int local_1454;
  undefined1 local_1450 [280];
  char local_1338 [264];
  undefined4 local_1230 [66];
  undefined4 local_1128 [66];
  char local_1020 [4100];
  undefined4 uStack_1c;
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_100e102b;
  local_14 = ExceptionList;
  uStack_1c = 0x1000f7d6;
  ExceptionList = &local_14;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  pcVar2 = local_1338;
  for (iVar3 = 0x40; iVar3 != 0; iVar3 = iVar3 + -1) {
    pcVar2[0] = '\0';
    pcVar2[1] = '\0';
    pcVar2[2] = '\0';
    pcVar2[3] = '\0';
    pcVar2 = pcVar2 + 4;
  }
  *pcVar2 = '\0';
  puVar4 = local_1128;
  for (iVar3 = 0x40; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar4 = 0;
    puVar4 = puVar4 + 1;
  }
  *(undefined1 *)puVar4 = 0;
  puVar4 = local_1230;
  for (iVar3 = 0x40; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar4 = 0;
    puVar4 = puVar4 + 1;
  }
  *(undefined1 *)puVar4 = 0;
  pcVar2 = local_1020;
  for (iVar3 = 0x400; iVar3 != 0; iVar3 = iVar3 + -1) {
    pcVar2[0] = '\0';
    pcVar2[1] = '\0';
    pcVar2[2] = '\0';
    pcVar2[3] = '\0';
    pcVar2 = pcVar2 + 4;
  }
  *pcVar2 = '\0';
  local_c = 0;
  BitStream::ReadBits(local_1458,0x10,1);
  BitStream::ReadBits(&local_1459,8,1);
  BitStream::ReadBits(&local_145a,8,1);
  BitStream::Read(local_1338,local_145a);
  BitStream::ReadBits(&local_145a,8,1);
  BitStream::Read(local_1128,local_145a);
  BitStream::ReadBits(&local_145a,8,1);
  BitStream::Read(local_1230,local_145a);
  uVar7 = 0;
  puVar6 = local_1450;
  pcVar2 = local_1020;
  uVar5 = 0x1000;
  StringCompressor::Instance(pcVar2,0x1000,puVar6,0);
  StringCompressor::DecodeString(pcVar2,uVar5,puVar6,uVar7);
  pcVar2 = local_1338;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  local_1454 = (int)pcVar2 - (int)(local_1338 + 1);
  if (local_1454 != 0) {
    pcVar2 = local_1020;
    do {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    local_1454 = (int)pcVar2 - (int)(local_1020 + 1);
    if (local_1454 != 0) {
      CDialog::Show((int)local_1458[0],local_1459,local_1338,local_1020,local_1128,local_1230,1);
    }
  }
  local_c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_14;
  return;
}

/* ---- 1000f9a0 RPC::ServerJoin  size=383  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::ServerJoin(RPCParameters *rpcParams)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  undefined4 uVar4;
  int iVar5;
  byte local_23e;
  char local_23d;
  uint local_23c;
  undefined4 local_238;
  int local_234 [71];
  char local_118 [260];
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_100e104b;
  local_14 = ExceptionList;
  ExceptionList = &local_14;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  iVar2 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
  pcVar3 = local_118;
  for (iVar5 = 0x40; iVar5 != 0; iVar5 = iVar5 + -1) {
    pcVar3[0] = '\0';
    pcVar3[1] = '\0';
    pcVar3[2] = '\0';
    pcVar3[3] = '\0';
    pcVar3 = pcVar3 + 4;
  }
  local_c = 0;
  local_23e = 0;
  local_23d = '\0';
  local_238 = 0;
  BitStream::ReadBits(&local_23c,0x10,1);
  BitStream::ReadBits(local_234,0x20,1);
  BitStream::ReadBits(&local_23d,8,1);
  BitStream::ReadBits(&local_23e,8,1);
  BitStream::Read(local_118,local_23e);
  pcVar3 = local_118;
  local_118[local_23e] = '\0';
  do {
    cVar1 = *pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '\0');
  if ((uint)((int)pcVar3 - (int)(local_118 + 1)) < 0x19) {
    uVar4 = 1;
    if (local_23d == '\0') {
      uVar4 = local_238;
    }
    CPlayerPool::New(local_23c,local_118,uVar4);
    if (((local_234[0] != 0) && ((ushort)local_23c < 0x3ec)) &&
       (*(int *)(iVar2 + 0xfb4 + (local_23c & 0xffff) * 4) != 0)) {
      CRemotePlayer::SetColor(local_234[0]);
    }
  }
  local_c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_14;
  return;
}

/* ---- 1000fb20 RPC::ServerQuit  size=183  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::ServerQuit(RPCParameters *rpcParams)

{
  undefined4 local_128;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e106b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(&local_128,0x10,1);
  BitStream::ReadBits(local_124,8,1);
  CPlayerPool::Delete(local_128,local_124[0]);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1000fbe0 RPC::Unk60  size=155  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::Unk60(RPCParameters *rpcParams)

{
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e108b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  local_124[0] = 0;
  BitStream::ReadBits(local_124,0x20,1);
  CGame::Unk_100A1020(local_124[0]);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1000fc80 RPC::RequestClass  size=208  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::RequestClass(RPCParameters *rpcParams)

{
  CLocalPlayer *this;
  bool bVar1;
  char local_151;
  PLAYER_SPAWN_INFO local_150 [7];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e10ab;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_151 = '\0';
  this = *(CLocalPlayer **)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) + 0x2f3a);
  local_4 = 0;
  BitStream::ReadBits(&local_151,8,1);
  BitStream::Read(local_150,0x2e);
  bVar1 = local_151 != '\0';
  if (bVar1) {
    CLocalPlayer::SetSpawnInfo(this,local_150);
  }
  CLocalPlayer::HandleClassSelectionOutcome(this,(uint)bVar1);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1000fd50 RPC::RequestSpawn  size=200  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::RequestSpawn(RPCParameters *rpcParams)

{
  CLocalPlayer *this;
  char local_121 [277];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e10cb;
  local_c = ExceptionList;
  local_121[0] = '\0';
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_121,8,1);
  this = *(CLocalPlayer **)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) + 0x2f3a);
  if ((local_121[0] == '\x02') || ((local_121[0] != '\0' && (this->bWaitingForSpawnReply != 0)))) {
    CLocalPlayer::Spawn(this);
  }
  else {
    this->bWaitingForSpawnReply = 0;
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1000fe20 RPC::SetCheckpoint  size=262  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetCheckpoint(RPCParameters *rpcParams)

{
  undefined4 local_148;
  undefined4 local_144;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e10eb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(&local_13c,0x20,1);
  BitStream::ReadBits(&local_140,0x20,1);
  BitStream::ReadBits(&local_144,0x20,1);
  BitStream::ReadBits(&local_148,0x20,1);
  local_12c = local_13c;
  local_128 = local_140;
  local_124 = local_144;
  local_138 = local_148;
  local_134 = local_148;
  local_130 = local_148;
  CGame::SetRaceCheckpointMarker(&local_12c,&local_138);
  *(undefined4 *)(g_pGame + 0x4d) = 1;
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1000ff30 RPC::SetRaceCheckpoint  size=346  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetRaceCheckpoint(RPCParameters *rpcParams)

{
  undefined4 local_148;
  undefined4 local_144;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e110b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(&local_13c,8,1);
  BitStream::ReadBits(&local_148,0x20,1);
  BitStream::ReadBits(&local_144,0x20,1);
  BitStream::ReadBits(&local_140,0x20,1);
  local_138 = local_148;
  local_134 = local_144;
  local_130 = local_140;
  BitStream::ReadBits(&local_148,0x20,1);
  BitStream::ReadBits(&local_144,0x20,1);
  BitStream::ReadBits(&local_140,0x20,1);
  local_12c = local_148;
  local_128 = local_144;
  local_124 = local_140;
  BitStream::ReadBits(&local_148,0x20,1);
  CGame::SetCheckpoint(local_13c,&local_138,&local_12c,local_148);
  *(undefined4 *)(g_pGame + 0x29) = 1;
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10010090 RPC::UpdateScoresPingsIPs  size=353  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::UpdateScoresPingsIPs(RPCParameters *rpcParams)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  ushort local_12c [2];
  undefined4 local_128;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e112b;
  local_c = ExceptionList;
  uVar4 = (int)(rpcParams->numberOfBitsOfData + ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U))
          >> 3;
  ExceptionList = &local_c;
  BitStream::BitStream_data_(rpcParams->input,uVar4 + 1,0);
  local_4 = 0;
  if (uVar4 != 0) {
    iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
    uVar3 = 0;
    if (uVar4 / 10 != 0) {
      do {
        BitStream::ReadBits(local_12c,0x10,1);
        BitStream::ReadBits(&local_128,0x20,1);
        BitStream::ReadBits(local_124,0x20,1);
        if (local_12c[0] < 0x3ec) {
          if (local_12c[0] == *(ushort *)(iVar1 + 0x2f1c)) {
            *(undefined4 *)(iVar1 + 0x2f18) = local_128;
          }
          else {
            iVar2 = *(int *)(iVar1 + 4 + (uint)local_12c[0] * 4);
            if (iVar2 != 0) {
              *(undefined4 *)(iVar2 + 0x24) = local_128;
            }
          }
          if (local_12c[0] == *(ushort *)(iVar1 + 0x2f1c)) {
            *(undefined4 *)(iVar1 + 0x2f14) = local_124[0];
          }
          else if ((local_12c[0] < 0x3ed) &&
                  (iVar2 = *(int *)(iVar1 + 4 + (uint)local_12c[0] * 4), iVar2 != 0)) {
            *(undefined4 *)(iVar2 + 4) = local_124[0];
          }
        }
        uVar3 = uVar3 + 1;
      } while ((uVar3 & 0xffff) < uVar4 / 10);
    }
    if (g_pScoreboard != 0) {
      CScoreboard::UpdateList();
    }
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10010200 RPC::ConnectionRejected  size=285  callers=0  [reversed] ----
 * strings: 'CONNECTION REJECTED: Incorrect Version.'; 'CONNECTION REJECTED: Unacceptable NickName'; 'Please choose another nick between and 3-20 characters'; 'Please use only a-z, A-Z, 0-9'; 'Use /quit to exit or press ESC and select Quit Game'; 'CONNECTION REJECTED: Bad mod version.'; 'CONNECTION REJECTED: Unable to allocate a player slot.'
 */
/* samp-re: reversed */

void __cdecl RPC::ConnectionRejected(RPCParameters *rpcParams)

{
  char *pcVar1;
  char local_121 [269];
  void *pvStack_14;
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e114b;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_121,8,1);
  if (local_121[0] == '\x01') {
    pcVar1 = "CONNECTION REJECTED: Incorrect Version.";
  }
  else {
    if (local_121[0] == '\x02') {
      CChat::AddDebugMessage(g_pChat,"CONNECTION REJECTED: Unacceptable NickName");
      CChat::AddDebugMessage(g_pChat,"Please choose another nick between and 3-20 characters");
      CChat::AddDebugMessage(g_pChat,"Please use only a-z, A-Z, 0-9");
      CChat::AddDebugMessage(g_pChat,"Use /quit to exit or press ESC and select Quit Game");
      goto LAB_100102df;
    }
    if (local_121[0] == '\x03') {
      pcVar1 = "CONNECTION REJECTED: Bad mod version.";
    }
    else {
      if (local_121[0] != '\x04') goto LAB_100102df;
      pcVar1 = "CONNECTION REJECTED: Unable to allocate a player slot.";
    }
  }
  CChat::AddDebugMessage(g_pChat,pcVar1);
LAB_100102df:
  (**(code **)(**(int **)(g_pNetGame + 0x2c) + 8))(500,0);
  pvStack_c = (void *)0xffffffff;
  BitStream::~BitStream();
  ExceptionList = pvStack_14;
  return;
}

/* ---- 10010320 RPC::InitGame  size=1185  callers=0  [reversed] ----
 * strings: 'Connected to {B9C9BF}%.64s'
 */
/* samp-re: reversed */

void __cdecl RPC::InitGame(RPCParameters *rpcParams)

{
  CPlayerPoolLayout *pCVar1;
  int iVar2;
  char *pcVar3;
  byte local_202;
  char local_201;
  uint16_t local_200 [2];
  int local_1fc;
  undefined4 local_1f8 [70];
  undefined1 local_e0 [212];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e116b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  pCVar1 = g_pNetGame->pPools->pPlayer;
  local_1fc = 0;
  local_4 = 0;
  BitStream::ReadBit(&g_pNetGame->pSettings->bZoneNames);
  BitStream::ReadBit(g_pNetGame->pSettings);
  BitStream::ReadBit(&g_pNetGame->pSettings->bAllowWeapons);
  BitStream::ReadBit(&g_pNetGame->pSettings->bLimitChatRadius);
  BitStream::ReadBits(&g_pNetGame->pSettings->fChatRadius,0x20,1);
  BitStream::ReadBit(local_1f8);
  BitStream::ReadBits(&g_pNetGame->pSettings->fNameTagsDrawDist,0x20,1);
  BitStream::ReadBit(&g_pNetGame->pSettings->bDisableEnterExits);
  BitStream::ReadBit(&g_pNetGame->pSettings->bNoNametagsBehindWalls);
  g_pNetGame->pSettings->bNoNametagsBehindWalls = '\x01';
  BitStream::ReadBit(&g_pNetGame->pSettings->bManualVehEngine);
  BitStream::ReadBits(&g_pNetGame->pSettings->iClassesAvailable,0x20,1);
  BitStream::ReadBits(local_200,0x10,1);
  BitStream::ReadBit(&g_pNetGame->pSettings->bNameTags);
  BitStream::ReadBits(&g_pNetGame->pSettings->nPlayerMarkersMode,0x20,1);
  BitStream::ReadBits(&g_pNetGame->pSettings->nWorldTimeHour,8,1);
  BitStream::ReadBits(&g_pNetGame->pSettings->nWeather,8,1);
  BitStream::ReadBits(&g_pNetGame->pSettings->fGravity,0x20,1);
  BitStream::ReadBit(&local_201);
  BitStream::ReadBits(&g_pNetGame->pSettings->nDeadDropMoney,0x20,1);
  BitStream::ReadBit(&g_pNetGame->pSettings->bInstagib);
  BitStream::ReadBits(&g_nOnfootSendRate,0x20,1);
  BitStream::ReadBits(&g_nIncarSendRate,0x20,1);
  BitStream::ReadBits(&g_nFiringSendRate,0x20,1);
  BitStream::ReadBits(&g_nSendMultiplier,0x20,1);
  BitStream::ReadBits(&local_1fc,0x20,1);
  if (local_1fc == 1) {
    g_nUnk10118970 = 0;
  }
  else {
    if (local_1fc != 2) {
      g_nUnk10118970 = 2;
      goto LAB_100105f0;
    }
    g_nUnk10118970 = 1;
  }
  game::InstallGtaCallPatches();
  if (g_pGame != 0) {
    CGame::Unk_100A14A0();
  }
LAB_100105f0:
  BitStream::ReadBits(&local_202,8,1);
  if (local_202 != 0) {
    pcVar3 = g_pNetGame->szHostname;
    for (iVar2 = 0x40; iVar2 != 0; iVar2 = iVar2 + -1) {
      pcVar3[0] = '\0';
      pcVar3[1] = '\0';
      pcVar3[2] = '\0';
      pcVar3[3] = '\0';
      pcVar3 = pcVar3 + 4;
    }
    *pcVar3 = '\0';
    BitStream::Read(g_pNetGame->szHostname,local_202);
  }
  g_pNetGame->szHostname[local_202] = '\0';
  BitStream::Read(local_e0,0xd4);
  CGame::PreloadVehicleModels(local_e0);
  BitStream::ReadBits(&g_pNetGame->pSettings->bVehicleFriendlyFire,0x20,1);
  pCVar1->localPlayerId = local_200[0];
  CGame::Unk_100A0E10(local_1f8[0]);
  if (local_201 != '\0') {
    g_pNetGame->bLanMode = 1;
  }
  CNetGame::ResetWorldBounds(g_pNetGame);
  CGame::SetGravity(g_pNetGame->pSettings->fGravity);
  if (g_pNetGame->pSettings->bDisableEnterExits != '\0') {
    CGame::Unk_100A0E30();
  }
  if (g_pNetGame->pSettings->bVehicleFriendlyFire != 0) {
    game::InstallVehicleFriendlyFirePatch();
  }
  CGame::Unk_100A0430(g_pNetGame->pSettings->nWeather);
  CChat::AddInfoMessage(g_pChat,"Connected to {B9C9BF}%.64s",g_pNetGame->szHostname);
  g_pNetGame->nGameState = 5;
  CLocalPlayer::ReturnToClassSelection((CLocalPlayer *)pCVar1->pLocalPlayer);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 100107d0 RPC::WorldPlayerAdd  size=552  callers=0  [reversed] ----
 * strings: "Warning: Couldn't spawn player(%u)"
 */
/* samp-re: reversed */

void __cdecl RPC::WorldPlayerAdd(RPCParameters *rpcParams)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  uint local_15c;
  uint local_158;
  undefined4 local_154;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined1 local_144 [4];
  undefined1 local_140 [4];
  undefined1 local_13c [4];
  undefined2 local_138 [150];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e118b;
  local_c = ExceptionList;
  iVar3 = 0;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  iVar2 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
  local_4 = 0;
  local_14c = CONCAT31(local_14c._1_3_,4);
  local_15c = local_15c & 0xffffff00;
  local_150 = 0;
  local_154 = 0;
  local_148 = 0;
  BitStream::ReadBits(&local_158,0x10,1);
  BitStream::ReadBits(&local_15c,8,1);
  BitStream::ReadBits(&local_150,0x20,1);
  BitStream::ReadBits(local_144,0x20,1);
  BitStream::ReadBits(local_140,0x20,1);
  BitStream::ReadBits(local_13c,0x20,1);
  BitStream::ReadBits(&local_154,0x20,1);
  BitStream::ReadBits(&local_148,0x20,1);
  BitStream::ReadBits(&local_14c,8,1);
  BitStream::Read(local_138,0x16);
  if ((((iVar2 != 0) && ((ushort)local_158 < 0x3ec)) &&
      (*(int *)(iVar2 + 0xfb4 + (local_158 & 0xffff) * 4) != 0)) &&
     ((piVar1 = *(int **)(iVar2 + 4 + (local_158 & 0xffff) * 4), piVar1 != (int *)0x0 &&
      (piVar1 = (int *)*piVar1, piVar1 != (int *)0x0)))) {
    iVar2 = CRemotePlayer::Spawn(local_15c,local_150,0,local_144,local_154,local_148,local_14c);
    if (iVar2 == 0) {
      if (g_pChat != 0) {
        CChat::AddInfoMessage(g_pChat,"Warning: Couldn\'t spawn player(%u)",local_158 & 0xffff);
      }
    }
    else {
      if (*piVar1 != 0) {
        do {
          CPlayerPed::SetWeaponSkill(iVar3,local_138[iVar3]);
          iVar3 = iVar3 + 1;
        } while (iVar3 != 0xb);
      }
      if ((char)local_15c != -1) {
        *(char *)((int)piVar1 + 0x109) = (char)local_15c;
      }
      iVar2 = CPlayerPool::IsNPC(local_158);
      if ((iVar2 != 0) && (*piVar1 != 0)) {
        CPlayerPed::Unk_100AB470(0,1,1,0,0);
      }
    }
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10010a00 RPC::WorldPlayerDeath  size=185  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::WorldPlayerDeath(RPCParameters *rpcParams)

{
  int iVar1;
  int *piVar2;
  ushort local_124 [140];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e11ab;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
  local_4 = 0;
  BitStream::ReadBits(local_124,0x10,1);
  if ((((iVar1 != 0) && (local_124[0] < 0x3ed)) &&
      (piVar2 = *(int **)(iVar1 + 4 + (uint)local_124[0] * 4), piVar2 != (int *)0x0)) &&
     (*piVar2 != 0)) {
    CRemotePlayer::HandleDeath();
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10010ac0 RPC::WorldPlayerRemove  size=208  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::WorldPlayerRemove(RPCParameters *rpcParams)

{
  int iVar1;
  int *piVar2;
  uint local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e11cb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_124[0] = 0;
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
  local_4 = 0;
  BitStream::ReadBits(local_124,0x10,1);
  if (iVar1 != 0) {
    if ((((ushort)local_124[0] < 0x3ed) &&
        (piVar2 = *(int **)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) + 4 +
                           (local_124[0] & 0xffff) * 4), piVar2 != (int *)0x0)) && (*piVar2 != 0)) {
      CRemotePlayer::ResetAfterException();
    }
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10010b90 RPC::WorldVehicleRemove  size=722  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::WorldVehicleRemove(RPCParameters *rpcParams)

{
  int iVar1;
  undefined4 *puVar2;
  short sVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int *piVar7;
  int *piVar8;
  ushort uVar9;
  undefined1 *puVar10;
  uint local_168;
  int local_164;
  undefined1 local_160 [48];
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e11eb;
  local_c = ExceptionList;
  iVar6 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  if (iVar6 == 0) {
    local_4 = 0xffffffff;
    BitStream::~BitStream();
    ExceptionList = local_c;
    return;
  }
  BitStream::ReadBits(&local_168,0x10,1);
  if (((ushort)local_168 < 2000) && (*(int *)(iVar6 + 0x3074 + (local_168 & 0xffff) * 4) != 0)) {
    local_164 = *(int *)(iVar6 + 0x1134 + (local_168 & 0xffff) * 4);
  }
  else {
    local_164 = 0;
  }
  piVar8 = *(int **)(*(int *)(g_pNetGame + 0x3de) + 8);
  if ((local_164 != 0) && (piVar8 != (int *)0x0)) {
    iVar1 = *(int *)((int)piVar8 + 0x2f3a);
    CGame::FindPlayerPed();
    iVar4 = CPlayerPed::Unk_100AB5E0();
    if (iVar4 != 0) {
      CGame::FindPlayerPed();
      uVar5 = CPlayerPed::GetGtaVehicle();
      sVar3 = CVehiclePool::FindIDFromGtaPtr(uVar5);
      if (sVar3 == (ushort)local_168) {
        puVar10 = local_160;
        CGame::FindPlayerPed(puVar10);
        CEntity::GetMatrix(puVar10);
        CGame::FindPlayerPed(local_130,local_12c,local_128);
        CPlayerPed::Unk_100ABCE0(local_130,local_12c,local_128);
        g_1026E920 = 1;
      }
    }
    if ((iVar1 != 0) &&
       (iVar1 = *(int *)(iVar1 + 0x2da), iVar4 = CVehiclePool::GetAt(local_168), iVar1 == iVar4)) {
      CLocalPlayer::ResetSurfing();
    }
    uVar9 = 0;
    do {
      if ((uVar9 < 0x3ec) && (piVar8[0x3ed] != 0)) {
        puVar2 = (undefined4 *)piVar8[1];
        if (puVar2 == (undefined4 *)0x0) {
          piVar7 = (int *)0x0;
        }
        else {
          piVar7 = (int *)*puVar2;
        }
        if (((*piVar7 != 0) && (*(char *)((int)piVar7 + 0x10a) != '\0')) && (piVar7[1] == local_164)
           ) {
          CRemotePlayer::ExitVehicleNow();
        }
      }
      uVar9 = uVar9 + 1;
      piVar8 = piVar8 + 1;
    } while (uVar9 != 0x3ec);
    uVar9 = 1;
    piVar8 = (int *)(iVar6 + 0x3078);
    do {
      if (((uVar9 < 2000) && (*piVar8 != 0)) && (uVar9 != (ushort)local_168)) {
        if (*piVar8 == 0) {
          iVar6 = 0;
        }
        else {
          iVar6 = piVar8[-2000];
        }
        if (*(int *)(iVar6 + 0x48) == local_164) {
          CVehicle::Unk_100B73A0();
          CVehicle::SetTrailer(0);
        }
      }
      uVar9 = uVar9 + 1;
      piVar8 = piVar8 + 1;
    } while (uVar9 != 2000);
    iVar6 = CEntity::GetModelIndex();
    CVehiclePool::Delete(local_168);
    if ((iVar6 == 0x219) || (iVar6 == 0x21a)) {
      CVehiclePool::Delete(local_168 + 1);
      CVehiclePool::Delete(local_168 + 2);
      CVehiclePool::Delete(local_168 + 3);
    }
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10010e70 RPC::DamageVehicle  size=291  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::DamageVehicle(RPCParameters *rpcParams)

{
  int iVar1;
  ushort local_134 [2];
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e120b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_134,0x10,1);
  BitStream::ReadBits(&local_12c,0x20,1);
  BitStream::ReadBits(&local_130,0x20,1);
  BitStream::ReadBits(local_124,8,1);
  BitStream::ReadBits(&local_128,8,1);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  if (((local_134[0] < 2000) && (*(int *)(iVar1 + 0x3074 + (uint)local_134[0] * 4) != 0)) &&
     (*(int *)(iVar1 + 0x1134 + (uint)local_134[0] * 4) != 0)) {
    CVehicle::UpdateDamageStatus(local_12c,local_130,local_124[0]);
    CVehicle::SetTireDamageStatus(local_128);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10010fa0 RPC::SetVehicleParamsEx  size=725  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetVehicleParamsEx(RPCParameters *rpcParams)

{
  int iVar1;
  char cVar2;
  undefined4 uVar3;
  char local_134;
  char local_133;
  char local_132;
  char local_131;
  char local_130;
  char local_12f;
  char local_12e;
  char local_12d;
  char local_12c;
  char local_12b;
  char local_12a;
  char local_129;
  undefined4 local_128;
  undefined2 uStack_126;
  ushort local_124 [140];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e122b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  if (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc) == 0) goto LAB_10011250;
  BitStream::ReadBits(local_124,0x10,1);
  BitStream::Read(&local_134,0x10);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  if (((1999 < local_124[0]) || (*(int *)(iVar1 + 0x3074 + (uint)local_124[0] * 4) == 0)) ||
     (iVar1 = *(int *)(iVar1 + 0x1134 + (uint)local_124[0] * 4), iVar1 == 0)) goto LAB_10011250;
  if (local_134 == '\0') {
    uVar3 = 0;
LAB_10011073:
    CVehicle::SetEngineParam(uVar3);
  }
  else if (local_134 == '\x01') {
    uVar3 = 1;
    goto LAB_10011073;
  }
  if (local_133 == '\0') {
    uVar3 = 0;
LAB_1001108c:
    CVehicle::SetLightsParam(uVar3);
  }
  else if (local_133 == '\x01') {
    uVar3 = 1;
    goto LAB_1001108c;
  }
  if (local_131 == '\0') {
    uVar3 = 0;
LAB_100110a5:
    CVehicle::SetDoorsLocked(uVar3);
  }
  else if (local_131 == '\x01') {
    uVar3 = 1;
    goto LAB_100110a5;
  }
  if (local_12e == '\0') {
    *(undefined1 *)(iVar1 + 100) = 0;
  }
  else if (local_12e == '\x01') {
    *(undefined1 *)(iVar1 + 100) = 1;
  }
  if (local_12f == '\0') {
    uVar3 = 0;
LAB_100110d5:
    CVehicle::Unk_100B79B0(1,0x11,uVar3);
  }
  else if (local_12f == '\x01') {
    uVar3 = 0x3f800000;
    goto LAB_100110d5;
  }
  if (local_130 == '\0') {
    uVar3 = 0;
LAB_100110f5:
    CVehicle::Unk_100B79B0(0,0x10,uVar3);
  }
  else if (local_130 == '\x01') {
    uVar3 = 0x3f800000;
    goto LAB_100110f5;
  }
  if (local_132 == '\0') {
    CVehicle::SetSirenOn(0);
    uVar3 = 0;
LAB_10011127:
    CVehicle::SetField45C(uVar3);
  }
  else if (local_132 == '\x01') {
    CVehicle::SetSirenOn(1);
    uVar3 = 20000;
    goto LAB_10011127;
  }
  if (local_12d == '\0') {
    uVar3 = 0;
LAB_10011140:
    CVehicle::SetSirenOn(uVar3);
  }
  else if (local_12d == '\x01') {
    uVar3 = 1;
    goto LAB_10011140;
  }
  if (local_12c == '\0') {
    uVar3 = 0;
LAB_1001115c:
    CVehicle::Unk_100B79B0(2,10,uVar3);
  }
  else if (local_12c == '\x01') {
    uVar3 = 0x3f800000;
    goto LAB_1001115c;
  }
  if (local_12b == '\0') {
    uVar3 = 0;
LAB_1001117c:
    CVehicle::Unk_100B79B0(3,8,uVar3);
  }
  else if (local_12b == '\x01') {
    uVar3 = 0x3f800000;
    goto LAB_1001117c;
  }
  if (local_12a == '\0') {
    uVar3 = 0;
LAB_1001119c:
    CVehicle::Unk_100B79B0(4,0xb,uVar3);
  }
  else if (local_12a == '\x01') {
    uVar3 = 0x3f800000;
    goto LAB_1001119c;
  }
  if (local_129 == '\0') {
    uVar3 = 0;
LAB_100111bc:
    CVehicle::Unk_100B79B0(5,9,uVar3);
  }
  else if (local_129 == '\x01') {
    uVar3 = 0x3f800000;
    goto LAB_100111bc;
  }
  if ((char)local_128 == '\0') {
    CVehicle::Unk_100B7AD0(10);
  }
  else if ((char)local_128 == '\x01') {
    CVehicle::Unk_100B7B00(10);
  }
  cVar2 = (char)((uint)local_128 >> 8);
  if (cVar2 == '\0') {
    CVehicle::Unk_100B7AD0(8);
  }
  else if (cVar2 == '\x01') {
    CVehicle::Unk_100B7B00(8);
  }
  if ((char)uStack_126 == '\0') {
    CVehicle::Unk_100B7AD0(0xb);
  }
  else if ((char)uStack_126 == '\x01') {
    CVehicle::Unk_100B7B00(0xb);
  }
  cVar2 = (char)((ushort)uStack_126 >> 8);
  if (cVar2 == '\0') {
    CVehicle::Unk_100B7AD0(9);
  }
  else if (cVar2 == '\x01') {
    CVehicle::Unk_100B7B00(9);
  }
LAB_10011250:
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10011280 RPC::EnterVehicle  size=276  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::EnterVehicle(RPCParameters *rpcParams)

{
  int *piVar1;
  bool bVar2;
  float10 fVar3;
  char local_129;
  ushort local_128 [2];
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e124b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  local_124[0] = 0;
  local_129 = '\0';
  BitStream::ReadBits(local_128,0x10,1);
  BitStream::ReadBits(local_124,0x10,1);
  BitStream::ReadBits(&local_129,8,1);
  bVar2 = local_129 != '\0';
  if ((((local_128[0] < 0x3ed) &&
       (piVar1 = *(int **)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) + 4 + (uint)local_128[0] * 4),
       piVar1 != (int *)0x0)) && (*piVar1 != 0)) &&
     (fVar3 = (float10)CRemotePlayer::GetDistanceFromCamera(), fVar3 < (float10)200.0)) {
    CRemotePlayer::PutInVehicle(local_124[0],bVar2);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 100113a0 RPC::ExitVehicle  size=230  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::ExitVehicle(RPCParameters *rpcParams)

{
  int *piVar1;
  float10 fVar2;
  ushort local_128 [2];
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e126b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  local_124[0] = 0;
  BitStream::ReadBits(local_128,0x10,1);
  BitStream::ReadBits(local_124,0x10,1);
  if ((((local_128[0] < 0x3ed) &&
       (piVar1 = *(int **)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) + 4 + (uint)local_128[0] * 4),
       piVar1 != (int *)0x0)) && (*piVar1 != 0)) &&
     (fVar2 = (float10)CRemotePlayer::GetDistanceFromCamera(), fVar2 < (float10)200.0)) {
    CRemotePlayer::RemoveFromVehicle();
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10011490 RPC::EditAttachedObject  size=177  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::EditAttachedObject(RPCParameters *rpcParams)

{
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e128b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  local_124[0] = 0;
  BitStream::ReadBits(local_124,0x20,1);
  if ((g_pObjectSelection != (int *)0x0) && (*g_pObjectSelection != 0)) {
    CObjectSelection::Enable(0);
  }
  CObjectEdit::EditAttachedObject(local_124[0]);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10011550 RPC::EditObject  size=236  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::EditObject(RPCParameters *rpcParams)

{
  char local_125;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e12ab;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  local_125 = '\0';
  local_124[0] = 0xffff;
  BitStream::ReadBit(&local_125);
  BitStream::ReadBits(local_124,0x10,1);
  if ((g_pObjectSelection != (int *)0x0) && (*g_pObjectSelection != 0)) {
    CObjectSelection::Enable(0);
  }
  if ((g_pTextDrawSelection != (int *)0x0) && (*g_pTextDrawSelection != 0)) {
    CTextDrawSelection::Disable();
  }
  CObjectEdit::EditObject(local_124[0],local_125 != '\0');
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10011640 SendClientCheckResponse  size=206  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void SendClientCheckResponse(undefined1 param_1,undefined4 param_2,undefined1 param_3)

{
  undefined1 local_128 [4];
  undefined4 local_124;
  undefined1 local_120 [252];
  void *pvStack_24;
  undefined4 uStack_1c;
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e12cb;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  BitStream::BitStream();
  local_4 = 0;
  local_128[0] = param_1;
  BitStream::WriteBits(local_128,8,1);
  local_124 = param_2;
  BitStream::WriteBits(&local_124,0x20,1);
  local_128[0] = param_3;
  BitStream::WriteBits(local_128,8,1);
  (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e5e90,local_120,1,9,0,0);
  uStack_1c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = pvStack_24;
  return;
}

/* ---- 10011710 RPC::ClientCheck  size=928  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::ClientCheck(RPCParameters *rpcParams)

{
  undefined1 uVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined4 uVar6;
  uint uVar7;
  uint local_134;
  uint local_12d;
  char local_129;
  undefined4 local_128;
  uint local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e12eb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  local_129 = '\0';
  local_124[0] = 0;
  local_128 = 0;
  local_12d = local_12d & 0xffffff00;
  local_134 = 0;
  BitStream::ReadBits(&local_129,8,1);
  BitStream::ReadBits(&local_134,0x20,1);
  BitStream::ReadBits(local_124,0x10,1);
  BitStream::ReadBits(&local_128,0x10,1);
  uVar5 = local_134;
  if (((0x100 < (ushort)local_124[0]) || (0x100 < (ushort)local_128)) || ((ushort)local_128 < 2))
  goto LAB_100118ca;
  if (local_129 == 'F') {
    iVar3 = game::IsModelInfoPresent(local_134);
    if ((iVar3 != 0) && (iVar3 = game::GetModelInfo(local_134), iVar3 != 0)) {
      uVar1 = Checksum((local_124[0] & 0xffff) + iVar3,local_128);
      local_12d = CONCAT31(local_12d._1_3_,uVar1);
    }
    uVar6 = 0x46;
  }
  else {
    if (local_129 != '\x02') {
      if (local_129 == 'G') {
        iVar3 = game::IsModelInfoPresent(local_134);
        if (iVar3 != 0) {
          iVar3 = 0;
          iVar4 = CGame::IsModelLoaded(local_134);
          if (iVar4 == 0) {
            CGame::RequestModel(local_134,2);
            CGame::LoadRequestedModels();
            iVar4 = CGame::IsModelLoaded(local_134);
            while ((iVar4 == 0 && (iVar3 = iVar3 + 1, iVar3 < 0x3e9))) {
              Sleep(1);
              iVar4 = CGame::IsModelLoaded(local_134);
            }
          }
          iVar3 = CGame::IsModelLoaded(local_134);
          if (iVar3 != 0) {
            iVar3 = game::GetModelColInfo(local_134);
            if (iVar3 != 0) {
              uVar1 = Checksum((local_124[0] & 0xffff) + iVar3,local_128);
              local_12d = CONCAT31(local_12d._1_3_,uVar1);
            }
            sVar2 = game::GetModelRefCount(local_134);
            if (sVar2 == 0) {
              CGame::ReleaseModel(local_134,0);
            }
          }
        }
        uVar6 = 0x47;
        uVar5 = local_134;
        uVar7 = local_12d;
      }
      else if (local_129 == '\x05') {
        if ((local_134 < 0x400000) || (0x856e00 < local_134)) goto LAB_100119f1;
        if (local_134 != 0) {
          uVar1 = Checksum((local_124[0] & 0xffff) + local_134,local_128);
          local_12d = CONCAT31(local_12d._1_3_,uVar1);
        }
        uVar6 = 5;
        uVar7 = local_12d;
      }
      else if (local_129 == 'E') {
        if (800000 < local_134) goto LAB_100119f1;
        if (g_1026E880 + local_134 != 0) {
          uVar1 = Checksum((local_124[0] & 0xffff) + g_1026E880 + local_134,local_128);
          local_12d = CONCAT31(local_12d._1_3_,uVar1);
        }
        uVar6 = 0x45;
        uVar7 = local_12d;
      }
      else {
        if (local_129 != 'H') goto LAB_100119f1;
        uVar7 = 0;
        uVar5 = RakNet::GetTime(0);
        uVar5 = uVar5 & 0xfffffff | 0x30000000;
        uVar6 = 0x48;
      }
      SendClientCheckResponse(uVar6,uVar5,uVar7);
LAB_100119f1:
      local_4 = 0xffffffff;
      BitStream::~BitStream();
      ExceptionList = local_c;
      return;
    }
    iVar3 = CGame::FindPlayerPed();
    if (iVar3 != 0) {
      CGame::FindPlayerPed();
      iVar3 = CPlayerPed::Unk_100AB5E0();
      if (iVar3 != 0) {
        CGame::FindPlayerPed();
        iVar3 = CPlayerPed::IsAPassenger();
        if (iVar3 == 0) {
          iVar3 = CGame::FindPlayerPed();
          iVar3 = *(int *)(*(int *)(iVar3 + 0x2a4) + 0x58c);
          if (iVar3 != 0) {
            local_134 = *(uint *)(iVar3 + 0x40);
            local_12d = CONCAT31(local_12d._1_3_,2);
          }
          goto LAB_100118b6;
        }
      }
      iVar3 = CGame::FindPlayerPed();
      if (*(int *)(iVar3 + 0x2a4) != 0) {
        local_134 = *(uint *)(*(int *)(iVar3 + 0x2a4) + 0x40);
        local_12d = CONCAT31(local_12d._1_3_,1);
      }
    }
LAB_100118b6:
    uVar6 = 2;
  }
  SendClientCheckResponse(uVar6,local_134,local_12d);
LAB_100118ca:
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10011ab0 RPC::WorldActorRemove  size=164  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::WorldActorRemove(RPCParameters *rpcParams)

{
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e130b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  if (*(int *)(*(int *)(g_pNetGame + 0x3de) + 4) != 0) {
    BitStream::ReadBits(local_124,0x10,1);
    CActorPool::Delete(local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10011b60 FUN_10011b60  size=509  callers=0  [todo] ----
 */
void FUN_10011b60(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 local_18c;
  undefined4 local_188;
  void *local_184;
  undefined4 local_180;
  undefined1 local_179;
  undefined1 local_178 [4];
  undefined1 local_174 [4];
  undefined1 local_170 [54];
  undefined1 local_13a [4];
  undefined1 local_136 [4];
  undefined1 local_132 [4];
  undefined1 local_12e [4];
  undefined1 local_12a;
  undefined1 local_129 [285];
  void *local_c;
  undefined1 *puStack_8;
  int local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1339;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (*param_1,((int)(param_1[1] + ((int)param_1[1] >> 0x1f & 7U)) >> 3) + 1,0);
  puVar2 = &local_180;
  for (iVar1 = 0x17; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined2 *)puVar2 = 0;
  local_4 = 0;
  local_18c = 0;
  local_188 = 0;
  if (g_pDownloader == 0) {
    local_184 = crt::New(0x206d);
    local_4._0_1_ = 1;
    if (local_184 == (void *)0x0) {
      g_pDownloader = 0;
    }
    else {
      g_pDownloader = FUN_1000dae0();
    }
    local_4 = (uint)local_4._1_3_ << 8;
    FUN_1000ba20();
    if (g_pDownloader == 0) goto LAB_10011d32;
  }
  BitStream::ReadBits(&local_18c,0x20,1);
  BitStream::ReadBits(&local_188,0x20,1);
  BitStream::ReadBits(&local_179,8,1);
  BitStream::ReadBits(local_178,0x20,1);
  BitStream::ReadBits(local_174,0x20,1);
  BitStream::ReadBits(local_170,0x20,1);
  BitStream::ReadBits(local_13a,0x20,1);
  BitStream::ReadBits(local_136,0x20,1);
  BitStream::ReadBits(local_132,0x20,1);
  BitStream::ReadBits(local_12e,0x20,1);
  BitStream::ReadBits(&local_12a,8,1);
  BitStream::ReadBits(local_129,8,1);
  FUN_1000d7a0(local_18c,&local_180);
  FUN_1000d180(local_188);
LAB_10011d32:
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10011d60 FUN_10011d60  size=570  callers=0  [todo] ----
 */
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void FUN_10011d60(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined1 local_124e;
  char local_124d;
  undefined4 local_124c;
  uint local_1248;
  int local_1244;
  uint local_1240;
  undefined4 local_123c [71];
  undefined4 local_1120 [66];
  undefined1 local_1018 [4092];
  undefined4 uStack_1c;
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_100e135b;
  local_14 = ExceptionList;
  uStack_1c = 0x10011d86;
  ExceptionList = &local_14;
  BitStream::BitStream_data_
            (*param_1,((int)(param_1[1] + ((int)param_1[1] >> 0x1f & 7U)) >> 3) + 1,0);
  puVar2 = local_1120;
  for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined1 *)puVar2 = 0;
  local_c = 0;
  local_124d = '\0';
  local_1240 = local_1240 & 0xffffff00;
  local_1244 = 0;
  local_123c[0] = 0;
  local_124e = 0;
  local_1248 = local_1248 & 0xffffff00;
  local_124c = 0;
  BitStream::ReadBits(&local_124d,8,1);
  if (local_124d == '\0') {
    FUN_1000be00();
    FUN_1000c8b0(0,0x1771,0);
  }
  else if (local_124d == '\x02') {
    FUN_1000de20(0);
  }
  else if (local_124d == '\x06') {
    BitStream::ReadBits(&local_1248,8,1);
    BitStream::ReadBits(&local_124c,0x20,1);
    BitStream::ReadBits(&local_124e,8,1);
    BitStream::Read(local_1120,local_124e);
    FUN_1000be00();
    FUN_1000d310(local_1248,local_124c,local_1120);
  }
  else if (local_124d == '\x05') {
    BitStream::ReadBits(&local_1248,8,1);
    BitStream::ReadBits(&local_124c,0x20,1);
    FUN_1000be00();
    FUN_1000d410(local_1248,local_124c);
  }
  else if (local_124d == '\x01') {
    BitStream::ReadBits(&local_1240,8,1);
    BitStream::ReadBits(local_123c,0x20,1);
    BitStream::ReadBits(&local_1244,0x20,1);
    if ((-1 < local_1244) && (local_1244 < 0x1001)) {
      BitStream::Read(local_1018,local_1244);
      FUN_1000d1c0(local_1240,local_123c[0],local_1018,local_1244);
    }
  }
  local_c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_14;
  return;
}

/* ---- 10011fa0 RPC::Chat  size=350  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::Chat(RPCParameters *rpcParams)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  byte local_235;
  ushort local_234 [142];
  undefined4 local_118 [65];
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_100e137b;
  local_14 = ExceptionList;
  ExceptionList = &local_14;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_c = 0;
  if (*(int *)(g_pNetGame + 0x3cd) == 5) {
    puVar4 = local_118;
    for (iVar3 = 0x40; iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar4 = 0;
      puVar4 = puVar4 + 1;
    }
    BitStream::ReadBits(local_234,0x10,1);
    BitStream::ReadBits(&local_235,8,1);
    BitStream::Read(local_118,local_235);
    *(undefined1 *)((int)local_118 + (uint)local_235) = 0;
    iVar3 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
    if (local_234[0] == *(ushort *)(iVar3 + 0x2f1c)) {
      if (*(uint *)(iVar3 + 0x2f36) < 0x10) {
        iVar3 = iVar3 + 0x2f22;
      }
      else {
        iVar3 = *(int *)(iVar3 + 0x2f22);
      }
      puVar4 = local_118;
      uVar2 = CLocalPlayer::GetColorAsARGB(puVar4);
      CChat::AddChatMessage(iVar3,uVar2,puVar4);
    }
    else if (((local_234[0] < 0x3ed) &&
             (piVar1 = *(int **)(iVar3 + 4 + (uint)local_234[0] * 4), piVar1 != (int *)0x0)) &&
            (*piVar1 != 0)) {
      CRemotePlayer::AddChatMessage(local_118);
    }
  }
  local_c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_14;
  return;
}

/* ---- 10012100 RakNet::RegisterCoreRPCs  size=789  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall RakNet::RegisterCoreRPCs(undefined4 param_1,int *param_2)

{
  (**(code **)(*param_2 + 0x58))(&DAT_100e5f00,RPC::SetPlayerSkillLevel);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5efc,RPC::Create3DTextLabel);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5ef8,RPC::Delete3DTextLabel);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5ef4,RPC::ChatBubble);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5ef0,RPC::ShowDialog);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5ee0,RPC::SetCheckpoint);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5edc,RPC::DisableCheckpoint);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5ed8,RPC::SetRaceCheckpoint);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5ed4,RPC::DisableRaceCheckpoint);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5b28,RPC::UpdateScoresPingsIPs);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5ed0,RPC::SrvNetStats);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5ecc,RPC::GameModeRestart);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5ec8,RPC::ConnectionRejected);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5ec4,RPC::ClientMessage);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5ec0,RPC::SetWorldTime);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5ebc,RPC::CreatePickup);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5eb8,RPC::DestroyPickup);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5eb4,RPC::Unk151);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5620,RPC::ScmEvent);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5eb0,RPC::SetWeather);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5eac,RPC::SetPlayerTime);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5ea8,RPC::ToggleClock);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5f1c,RPC::Unk60);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5f18,RPC::WorldPlayerAdd);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5f14,RPC::WorldPlayerDeath);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5f10,RPC::WorldPlayerRemove);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5f0c,RPC::WorldVehicleAdd);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5f08,RPC::WorldVehicleRemove);
  (**(code **)(*param_2 + 0x58))(&DAT_100e58f8,RPC::DamageVehicle);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5f04,RPC::SetVehicleParamsEx);
  (**(code **)(*param_2 + 0x58))(&DAT_100e58f0,RPC::EnterVehicle);
  (**(code **)(*param_2 + 0x58))(&DAT_100e58f4,RPC::ExitVehicle);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5eec,RPC::ServerJoin);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5ee8,RPC::ServerQuit);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5ee4,RPC::InitGame);
  (**(code **)(*param_2 + 0x58))(&DAT_100e58ec,RPC::Chat);
  (**(code **)(*param_2 + 0x58))(&DAT_100e58e4,RPC::RequestClass);
  (**(code **)(*param_2 + 0x58))(&DAT_100e580c,RPC::RequestSpawn);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5ea4,RPC::EditAttachedObject);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5ea0,RPC::EditObject);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5e9c,RPC::SelectObject);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5e98,RPC::CancelEdit);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5e94,RPC::ToggleCameraTargetNotify);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5e90,RPC::ClientCheck);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5e8c,RPC::WorldActorAdd);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5e88,RPC::WorldActorRemove);
  return;
}

/* ---- 10012450 CObjectPool::UpdateLastIndex  size=85  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CObjectPool::UpdateLastIndex(void)

{
  int iVar1;
  int iVar2;
  int *in_ECX;
  int *piVar3;
  int iVar4;
  
  iVar4 = 0;
  piVar3 = in_ECX + 2;
  iVar2 = 2;
  do {
    if (piVar3[-1] != 0) {
      iVar4 = iVar2 + -2;
    }
    if (*piVar3 != 0) {
      iVar4 = iVar2 + -1;
    }
    if (piVar3[1] != 0) {
      iVar4 = iVar2;
    }
    if (piVar3[2] != 0) {
      iVar4 = iVar2 + 1;
    }
    if (piVar3[3] != 0) {
      iVar4 = iVar2 + 2;
    }
    iVar1 = iVar2 + 3;
    piVar3 = piVar3 + 5;
    iVar2 = iVar2 + 5;
  } while (iVar1 < 1000);
  *in_ECX = iVar4;
  return;
}

/* ---- 100124b0 CObjectPool::CObjectPool  size=34  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CObjectPool::CObjectPool(void)

{
  undefined4 *in_ECX;
  undefined4 *puVar1;
  int iVar2;
  
  puVar1 = in_ECX + 0x3e9;
  iVar2 = 1000;
  do {
    puVar1[-1000] = 0;
    *puVar1 = 0;
    puVar1 = puVar1 + 1;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  *in_ECX = 0;
  return;
}

/* ---- 100124e0 CObjectPool::GetCount  size=29  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int CObjectPool::GetCount(void)

{
  int iVar1;
  int *in_ECX;
  int iVar2;
  
  iVar1 = 0;
  iVar2 = 1000;
  do {
    in_ECX = in_ECX + 1;
    if (*in_ECX != 0) {
      iVar1 = iVar1 + 1;
    }
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  return iVar1;
}

/* ---- 10012500 CObjectPool::Delete  size=117  callers=3  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CObjectPool::Delete(ushort param_1)

{
  int iVar1;
  undefined4 *puVar2;
  uint uVar3;
  int in_ECX;
  
  if (((param_1 < 0x3e9) && (uVar3 = (uint)param_1, *(int *)(in_ECX + 4 + uVar3 * 4) != 0)) &&
     (iVar1 = *(int *)(in_ECX + 0xfa4 + uVar3 * 4), iVar1 != 0)) {
    if (**(int **)(g_pGame + 4) == iVar1) {
      CCamera::AttachToEntity(0);
    }
    puVar2 = *(undefined4 **)(in_ECX + 0xfa4 + uVar3 * 4);
    *(undefined4 *)(in_ECX + 4 + uVar3 * 4) = 0;
    if (puVar2 != (undefined4 *)0x0) {
      (**(code **)*puVar2)(1);
    }
    *(undefined4 *)(in_ECX + 0xfa4 + uVar3 * 4) = 0;
    UpdateLastIndex();
    return 1;
  }
  return 0;
}

/* ---- 10012580 CObjectPool::New  size=253  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4
CObjectPool::New(uint param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
                undefined4 param_6,undefined4 param_7,undefined4 param_8,undefined4 param_9)

{
  char cVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  int iVar4;
  int in_ECX;
  uint uVar5;
  
  uVar5 = param_1 & 0xffff;
  if (*(int *)(in_ECX + 0xfa4 + uVar5 * 4) != 0) {
    Delete(param_1);
  }
  uVar2 = 0;
  uVar3 = 0;
  if ((param_2 < 0) && (g_pDownloader != 0)) {
    cVar1 = CDownloader::IsCustomModel(param_2);
    if (cVar1 != '\0') {
      uVar2 = CDownloader::Unk_1000D050(param_2);
      uVar3 = CDownloader::Unk_1000D090(param_2);
      cVar1 = CDownloader::Unk_1000CE50(param_2);
      if (cVar1 == '\0') {
        iVar4 = CDownloader::Unk_1000CFE0(param_2);
        if (iVar4 == 0) {
          param_2 = 0x48c7;
        }
      }
    }
  }
  iVar4 = CGame::NewObject(param_2,param_3,param_4,param_5,param_6,param_7,param_8,param_9,uVar2,
                           uVar3);
  *(int *)(in_ECX + 0xfa4 + uVar5 * 4) = iVar4;
  if (iVar4 != 0) {
    *(undefined4 *)(in_ECX + 4 + uVar5 * 4) = 1;
    UpdateLastIndex();
    return 1;
  }
  return 0;
}

/* ---- 10012680 CObjectPool::GetObjectFromGtaPtr  size=64  callers=3  [reversed] ----
 */
/* samp-re: reversed */

int CObjectPool::GetObjectFromGtaPtr(int param_1)

{
  int *in_ECX;
  int iVar1;
  int *piVar2;
  
  iVar1 = 1;
  if (0 < *in_ECX) {
    piVar2 = in_ECX + 0x3ea;
    do {
      if ((*piVar2 != 0) && (param_1 == *(int *)(*piVar2 + 0x40))) {
        return in_ECX[iVar1 + 0x3e9];
      }
      iVar1 = iVar1 + 1;
      piVar2 = piVar2 + 1;
    } while (iVar1 <= *in_ECX);
  }
  return 0;
}

/* ---- 100126c0 CObjectPool::FindIDFromGtaPtr  size=52  callers=2  [reversed] ----
 */
/* samp-re: reversed */

int CObjectPool::FindIDFromGtaPtr(int param_1)

{
  int iVar1;
  int *in_ECX;
  int *piVar2;
  
  iVar1 = 1;
  if (0 < *in_ECX) {
    piVar2 = in_ECX + 0x3ea;
    do {
      if ((*piVar2 != 0) && (param_1 == *(int *)(*piVar2 + 0x40))) {
        return iVar1;
      }
      iVar1 = iVar1 + 1;
      piVar2 = piVar2 + 1;
    } while (iVar1 <= *in_ECX);
  }
  return 0xffff;
}

/* ---- 10012700 CObjectPool::Process  size=124  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObjectPool::Process(void)

{
  int iVar1;
  int iVar2;
  int *in_ECX;
  int *piVar3;
  int iVar4;
  
  if (g_10118A34 == 0) {
    g_10118A34 = RakNet::GetTime();
  }
  iVar1 = RakNet::GetTime();
  iVar2 = iVar1 - g_10118A34;
  iVar4 = 0;
  if (-1 < *in_ECX) {
    piVar3 = in_ECX + 0x3e9;
    do {
      if (piVar3[-1000] != 0) {
        CObject::Process((float)iVar2 * 0.001);
      }
      iVar4 = iVar4 + 1;
      piVar3 = piVar3 + 1;
    } while (iVar4 <= *in_ECX);
  }
  g_10118A34 = iVar1;
  return;
}

/* ---- 10012780 CObjectPool::Unk_10012780  size=50  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CObjectPool::Unk_10012780(void)

{
  int *in_ECX;
  int *piVar1;
  int iVar2;
  
  iVar2 = 0;
  if (-1 < *in_ECX) {
    piVar1 = in_ECX + 0x3e9;
    do {
      if (piVar1[-1000] != 0) {
        CObject::Unk_100A7590();
      }
      iVar2 = iVar2 + 1;
      piVar1 = piVar1 + 1;
    } while (iVar2 <= *in_ECX);
  }
  return;
}

/* ---- 100127c0 CObjectPool::Unk_100127C0  size=60  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObjectPool::Unk_100127C0(void)

{
  int *in_ECX;
  int *piVar1;
  int iVar2;
  
  iVar2 = 0;
  if (-1 < *in_ECX) {
    piVar1 = in_ECX + 0x3e9;
    do {
      if ((piVar1[-1000] != 0) && (*(int *)(*piVar1 + 0x118b) != 0)) {
        CObject::Unk_100A9650();
      }
      iVar2 = iVar2 + 1;
      piVar1 = piVar1 + 1;
    } while (iVar2 <= *in_ECX);
  }
  return;
}

/* ---- 10012800 CObjectPool::Unk_10012800  size=60  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObjectPool::Unk_10012800(void)

{
  int *in_ECX;
  int *piVar1;
  int iVar2;
  
  iVar2 = 0;
  if (-1 < *in_ECX) {
    piVar1 = in_ECX + 0x3e9;
    do {
      if ((piVar1[-1000] != 0) && (*(int *)(*piVar1 + 0x118b) != 0)) {
        CObject::Unk_100A8640();
      }
      iVar2 = iVar2 + 1;
      piVar1 = piVar1 + 1;
    } while (iVar2 <= *in_ECX);
  }
  return;
}

/* ---- 10012840 CObjectPool::RenderUnsorted  size=64  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObjectPool::RenderUnsorted(void)

{
  int *in_ECX;
  int *piVar1;
  int iVar2;
  
  iVar2 = 0;
  if (-1 < *in_ECX) {
    piVar1 = in_ECX + 0x3e9;
    do {
      if (((piVar1[-1000] != 0) && (*(char *)(*piVar1 + 0x49) != '\0')) &&
         (*(char *)(*piVar1 + 0x6c) == '\0')) {
        CObject::Render();
      }
      iVar2 = iVar2 + 1;
      piVar1 = piVar1 + 1;
    } while (iVar2 <= *in_ECX);
  }
  return;
}

/* ---- 10012880 CObjectPool::RenderSorted  size=522  callers=1  [reversed] ----
 */
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* samp-re: reversed */

void CObjectPool::RenderSorted(void)

{
  float fVar1;
  int iVar2;
  int *in_ECX;
  int iVar3;
  int iVar4;
  int *piVar5;
  float *pfVar6;
  int iVar7;
  int iVar8;
  float10 fVar9;
  float local_1f48 [1000];
  int local_fa8 [1001];
  
  local_fa8[999] = 0x10012890;
  pfVar6 = local_1f48;
  for (iVar3 = 1000; iVar3 != 0; iVar3 = iVar3 + -1) {
    *pfVar6 = 0.0;
    pfVar6 = pfVar6 + 1;
  }
  piVar5 = local_fa8;
  for (iVar3 = 1000; iVar3 != 0; iVar3 = iVar3 + -1) {
    *piVar5 = 0;
    piVar5 = piVar5 + 1;
  }
  iVar3 = 0;
  iVar7 = 0;
  if (-1 < *in_ECX) {
    piVar5 = in_ECX + 0x3e9;
    do {
      if ((((piVar5[-1000] != 0) && (iVar3 < 1000)) &&
          (iVar8 = *piVar5, *(char *)(iVar8 + 0x49) != '\0')) && (*(char *)(iVar8 + 0x6c) != '\0'))
      {
        local_fa8[iVar3] = iVar8;
        fVar9 = (float10)CEntity::GetDistanceFromLocalPlayerPed();
        local_1f48[iVar3] = (float)fVar9;
        iVar3 = iVar3 + 1;
      }
      iVar7 = iVar7 + 1;
      piVar5 = piVar5 + 1;
    } while (iVar7 <= *in_ECX);
  }
  iVar7 = iVar3 + -1;
  iVar8 = iVar7;
  if (0 < iVar7) {
    do {
      iVar4 = 0;
      if (3 < iVar7) {
        do {
          if (local_1f48[iVar4] < local_1f48[iVar4 + 1]) {
            fVar1 = local_1f48[iVar4 + 1];
            iVar2 = local_fa8[iVar4];
            local_1f48[iVar4 + 1] = local_1f48[iVar4];
            local_1f48[iVar4] = fVar1;
            local_fa8[iVar4] = local_fa8[iVar4 + 1];
            local_fa8[iVar4 + 1] = iVar2;
          }
          if (local_1f48[iVar4 + 1] < local_1f48[iVar4 + 2]) {
            fVar1 = local_1f48[iVar4 + 2];
            iVar2 = local_fa8[iVar4 + 1];
            local_1f48[iVar4 + 2] = local_1f48[iVar4 + 1];
            local_1f48[iVar4 + 1] = fVar1;
            local_fa8[iVar4 + 1] = local_fa8[iVar4 + 2];
            local_fa8[iVar4 + 2] = iVar2;
          }
          if (local_1f48[iVar4 + 2] < local_1f48[iVar4 + 3]) {
            fVar1 = local_1f48[iVar4 + 3];
            iVar2 = local_fa8[iVar4 + 2];
            local_1f48[iVar4 + 3] = local_1f48[iVar4 + 2];
            local_1f48[iVar4 + 2] = fVar1;
            local_fa8[iVar4 + 2] = local_fa8[iVar4 + 3];
            local_fa8[iVar4 + 3] = iVar2;
          }
          if (local_1f48[iVar4 + 3] < local_1f48[iVar4 + 4]) {
            fVar1 = local_1f48[iVar4 + 4];
            iVar2 = local_fa8[iVar4 + 3];
            local_1f48[iVar4 + 4] = local_1f48[iVar4 + 3];
            local_1f48[iVar4 + 3] = fVar1;
            local_fa8[iVar4 + 3] = local_fa8[iVar4 + 4];
            local_fa8[iVar4 + 4] = iVar2;
          }
          iVar4 = iVar4 + 4;
        } while (iVar4 < iVar7 + -3);
      }
      for (; iVar4 < iVar7; iVar4 = iVar4 + 1) {
        if (local_1f48[iVar4] < local_1f48[iVar4 + 1]) {
          fVar1 = local_1f48[iVar4 + 1];
          iVar2 = local_fa8[iVar4];
          local_1f48[iVar4 + 1] = local_1f48[iVar4];
          local_1f48[iVar4] = fVar1;
          local_fa8[iVar4] = local_fa8[iVar4 + 1];
          local_fa8[iVar4 + 1] = iVar2;
        }
      }
      iVar7 = iVar7 + -1;
      iVar8 = iVar8 + -1;
    } while (iVar8 != 0);
  }
  iVar7 = 0;
  if (0 < iVar3) {
    do {
      if (local_fa8[iVar7] != 0) {
        CObject::Render();
      }
      iVar7 = iVar7 + 1;
    } while (iVar7 < iVar3);
  }
  return;
}

/* ---- 10012a90 CObjectPool::IsLineBlocked  size=138  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CObjectPool::IsLineBlocked(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  char cVar2;
  int iVar3;
  int *in_ECX;
  int iVar4;
  int *piVar5;
  float10 fVar6;
  
  iVar4 = 0;
  if (-1 < *in_ECX) {
    piVar5 = in_ECX + 0x3e9;
    do {
      if ((piVar5[-1000] != 0) && (iVar1 = *piVar5, iVar1 != 0)) {
        iVar3 = CObject::Unk_100A7540();
        if ((iVar3 != 0) && (*(char *)(iVar1 + 0x53) == '\0')) {
          fVar6 = (float10)CEntity::GetDistanceFromLocalPlayerPed();
          if (fVar6 < (float10)200.0) {
            cVar2 = CEntity::Unk_1009F5D0();
            if (cVar2 == '\0') {
              cVar2 = CEntity::Unk_1009F4F0(param_1,param_2,1);
              if (cVar2 != '\0') {
                return 1;
              }
            }
          }
        }
      }
      iVar4 = iVar4 + 1;
      piVar5 = piVar5 + 1;
    } while (iVar4 <= *in_ECX);
  }
  return 0;
}

