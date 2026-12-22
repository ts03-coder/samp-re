/*
 * Module: net/ScriptRPC (own)
 * Range: 0x10016800-0x1001E000
 * Notes: script RPC handlers, RegisterScriptRPCs 0x1001D9E0
 * Functions: 110
 */

/* ---- 10016a90 CRemotePlayer::Spawn  size=280  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4
CRemotePlayer::Spawn
          (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4,
          undefined4 param_5,int param_6,char param_7)

{
  int iVar1;
  int *in_ECX;
  
  iVar1 = CGame::Unk_100A0220();
  if (iVar1 == 0) {
    return 0;
  }
  if (*in_ECX != 0) {
    CGame::RemovePlayer(*in_ECX);
    *in_ECX = 0;
  }
  iVar1 = CGame::NewPlayer(param_2,*param_4,param_4[1],param_4[2],param_5,1,in_ECX[0x43]);
  if (iVar1 != 0) {
    if (param_6 != 0) {
      game::SetPlayerColor((short)in_ECX[2],param_6);
    }
    if (*(int *)((int)in_ECX + 0x1f9) != 0) {
      CGame::DisableMarker(*(int *)((int)in_ECX + 0x1f9));
      *(undefined4 *)((int)in_ECX + 0x1f9) = 0;
    }
    if (*(int *)(*(int *)(g_pNetGame + 0x3d5) + 0x30) != 0) {
      CPlayerPed::Unk_100AEEA0((short)in_ECX[2]);
    }
    *in_ECX = iVar1;
    in_ECX[0x6c] = 0x42c80000;
    CPlayerPed::SetKeys(0,0,0);
    if (param_7 != '\x04') {
      CPlayerPed::SetFightingStyle(param_7);
    }
    if (*(char *)((int)in_ECX + 0x10a) != '!') {
      *(undefined1 *)((int)in_ECX + 0x10a) = 0x21;
    }
    return 1;
  }
  if (*(char *)((int)in_ECX + 0x10a) != '\0') {
    *(undefined1 *)((int)in_ECX + 0x10a) = 0;
  }
  return 0;
}

/* ---- 10016bb0 CRemotePlayer::StoreOnFootFullSyncData  size=212  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::StoreOnFootFullSyncData(undefined4 *param_1,int param_2)

{
  byte bVar1;
  DWORD DVar2;
  int *in_ECX;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  
  in_ECX[1] = 0;
  if ((param_2 == 0) || (-1 < param_2 - *(int *)((int)in_ECX + 0x1c9))) {
    *(int *)((int)in_ECX + 0x1c9) = param_2;
    puVar4 = param_1;
    puVar5 = (undefined4 *)((int)in_ECX + 0xc5);
    for (iVar3 = 0x11; iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar5 = *puVar4;
      puVar4 = puVar4 + 1;
      puVar5 = puVar5 + 1;
    }
    in_ECX[0x6c] = (int)(float)*(byte *)((int)param_1 + 0x22);
    bVar1 = *(byte *)((int)param_1 + 0x23);
    *(undefined1 *)(in_ECX + 0x71) = 0x10;
    in_ECX[0x6b] = (int)(float)bVar1;
    DVar2 = GetTickCount();
    *(DWORD *)((int)in_ECX + 0x1c5) = DVar2;
    *(undefined1 *)(in_ECX + 6) = *(undefined1 *)((int)param_1 + 0x25);
    if (*(int *)((int)in_ECX + 0x105) < 0) {
      *(undefined4 *)((int)in_ECX + 0x105) = 0;
    }
    if (*in_ECX != 0) {
      iVar3 = CPlayerPed::Unk_100AB5E0();
      if (((iVar3 != 0) && ((char)in_ECX[6] != '\x03')) && ((char)in_ECX[6] != '\x04')) {
        iVar3 = CPlayerPed::IsExitingVehicle();
        if (iVar3 == 0) {
          ExitVehicleNow();
        }
      }
    }
    if (*(char *)((int)in_ECX + 0x10a) != '\x11') {
      *(undefined1 *)((int)in_ECX + 0x10a) = 0x11;
    }
  }
  return;
}

/* ---- 10016c90 CRemotePlayer::StoreInCarFullSyncData  size=234  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::StoreInCarFullSyncData(ushort *param_1,int param_2)

{
  byte bVar1;
  ushort uVar2;
  DWORD DVar3;
  int *in_ECX;
  int iVar4;
  ushort *puVar5;
  ushort *puVar6;
  
  if ((param_2 == 0) || (-1 < param_2 - *(int *)((int)in_ECX + 0x1c9))) {
    *(int *)((int)in_ECX + 0x1c9) = param_2;
    puVar5 = param_1;
    puVar6 = (ushort *)((int)in_ECX + 0x19);
    for (iVar4 = 0xf; iVar4 != 0; iVar4 = iVar4 + -1) {
      *(undefined4 *)puVar6 = *(undefined4 *)puVar5;
      puVar5 = puVar5 + 2;
      puVar6 = puVar6 + 2;
    }
    *puVar6 = *puVar5;
    *(char *)(puVar6 + 1) = (char)puVar5[1];
    uVar2 = *param_1;
    *(ushort *)((int)in_ECX + 10) = uVar2;
    iVar4 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
    if ((uVar2 < 2000) && (*(int *)(iVar4 + 0x3074 + (uint)uVar2 * 4) != 0)) {
      iVar4 = *(int *)(iVar4 + 0x1134 + (uint)uVar2 * 4);
    }
    else {
      iVar4 = 0;
    }
    in_ECX[1] = iVar4;
    *(undefined1 *)((int)in_ECX + 0x10b) = 0;
    in_ECX[0x6c] = (int)(float)(byte)param_1[0x1a];
    bVar1 = *(byte *)((int)param_1 + 0x35);
    *(undefined1 *)(in_ECX + 0x71) = 0x11;
    in_ECX[0x6b] = (int)(float)bVar1;
    DVar3 = GetTickCount();
    *(DWORD *)((int)in_ECX + 0x1c5) = DVar3;
    *(undefined1 *)(in_ECX + 6) = 0;
    if (*in_ECX != 0) {
      iVar4 = CPlayerPed::Unk_100AB5E0();
      if (iVar4 == 0) {
        EnterVehicleFromSync();
      }
    }
    if (*(char *)((int)in_ECX + 0x10a) != '\x13') {
      CheckCarJack(0x13,*(char *)((int)in_ECX + 0x10a));
      *(undefined1 *)((int)in_ECX + 0x10a) = 0x13;
    }
  }
  return;
}

/* ---- 10016d80 CRemotePlayer::StorePassengerFullSyncData  size=225  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::StorePassengerFullSyncData(undefined4 *param_1)

{
  byte bVar1;
  ushort uVar2;
  DWORD DVar3;
  int iVar4;
  int *in_ECX;
  
  *(undefined4 *)((int)in_ECX + 0xad) = *param_1;
  *(undefined4 *)((int)in_ECX + 0xb1) = param_1[1];
  *(undefined4 *)((int)in_ECX + 0xb5) = param_1[2];
  *(undefined4 *)((int)in_ECX + 0xb9) = param_1[3];
  *(undefined4 *)((int)in_ECX + 0xbd) = param_1[4];
  *(undefined4 *)((int)in_ECX + 0xc1) = param_1[5];
  *(undefined2 *)((int)in_ECX + 10) = *(undefined2 *)param_1;
  *(byte *)((int)in_ECX + 0x10b) = *(byte *)((int)param_1 + 2) & 0x3f;
  uVar2 = *(ushort *)((int)in_ECX + 10);
  iVar4 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  if ((uVar2 < 2000) && (*(int *)(iVar4 + 0x3074 + (uint)uVar2 * 4) != 0)) {
    iVar4 = *(int *)(iVar4 + 0x1134 + (uint)uVar2 * 4);
  }
  else {
    iVar4 = 0;
  }
  in_ECX[1] = iVar4;
  in_ECX[0x6c] = (int)(float)*(byte *)(param_1 + 1);
  bVar1 = *(byte *)((int)param_1 + 5);
  *(undefined1 *)(in_ECX + 0x71) = 0x12;
  in_ECX[0x6b] = (int)(float)bVar1;
  DVar3 = GetTickCount();
  *(DWORD *)((int)in_ECX + 0x1c5) = DVar3;
  *(undefined1 *)(in_ECX + 6) = 0;
  if (*in_ECX != 0) {
    iVar4 = CPlayerPed::Unk_100AB5E0();
    if (iVar4 == 0) {
      EnterVehicleFromSync();
    }
  }
  if (*(char *)((int)in_ECX + 0x10a) != '\x12') {
    *(undefined1 *)((int)in_ECX + 0x10a) = 0x12;
  }
  return;
}

/* ---- 10016e70 CRemotePlayer::ResetAfterException  size=49  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::ResetAfterException(void)

{
  int *in_ECX;
  
  if (*in_ECX != 0) {
    ResetAllSyncAttributes();
    CGame::RemovePlayer(*in_ECX);
    *in_ECX = 0;
  }
  *(undefined1 *)((int)in_ECX + 0x10a) = 0;
  in_ECX[4] = 1;
  return;
}

/* ---- 10016eb0 CRemotePlayer::HandleDeath  size=53  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::HandleDeath(void)

{
  int *in_ECX;
  
  if (*in_ECX != 0) {
    CPlayerPed::SetKeys(0,0,0);
    CPlayerPed::Unk_100AF740();
  }
  if (*(char *)((int)in_ECX + 0x10a) != ' ') {
    *(undefined1 *)((int)in_ECX + 0x10a) = 0x20;
  }
  ResetAllSyncAttributes();
  return;
}

/* ---- 10016f00 CPlayerPool::GetPlayerName  size=81  callers=4  [reversed] ----
 */
/* samp-re: reversed */

int CPlayerPool::GetPlayerName(ushort param_1)

{
  int iVar1;
  int in_ECX;
  
  if (param_1 == *(ushort *)(in_ECX + 0x2f1c)) {
    if (0xf < *(uint *)(in_ECX + 0x2f36)) {
      return *(int *)(in_ECX + 0x2f22);
    }
    return in_ECX + 0x2f22;
  }
  if ((param_1 < 0x3ed) && (iVar1 = *(int *)(in_ECX + 4 + (uint)param_1 * 4), iVar1 != 0)) {
    if (0xf < *(uint *)(iVar1 + 0x20)) {
      return *(int *)(iVar1 + 0xc);
    }
    return iVar1 + 0xc;
  }
  return 0;
}

/* ---- 10016f60 CRemotePlayer::AddChatMessage  size=70  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::AddChatMessage(undefined4 param_1)

{
  undefined2 uVar1;
  undefined4 uVar2;
  uint uVar3;
  int in_ECX;
  
  uVar1 = *(undefined2 *)(in_ECX + 8);
  uVar2 = CPlayerPool::GetPlayerName(uVar1);
  uVar3 = game::GetPlayerColor(uVar1);
  CChat::AddChatMessage(uVar2,uVar3 >> 8 | 0xff000000,param_1);
  return;
}

/* ---- 10016fb0 util::WordWrap  size=314  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int util::WordWrap(char *param_1,int param_2,int param_3)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  char *pcVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  int local_20c;
  int local_208;
  char local_204 [516];
  
  pcVar2 = param_1;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  local_20c = (int)pcVar2 - (int)(param_1 + 1);
  iVar8 = 0;
  pcVar2 = local_204;
  for (iVar6 = 0x80; iVar6 != 0; iVar6 = iVar6 + -1) {
    pcVar2[0] = '\0';
    pcVar2[1] = '\0';
    pcVar2[2] = '\0';
    pcVar2[3] = '\0';
    pcVar2 = pcVar2 + 4;
  }
  *pcVar2 = '\0';
  local_208 = 1;
  pcVar2 = param_1;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  iVar6 = param_2;
  if (0x200 < (uint)((int)pcVar2 - (int)(param_1 + 1))) {
    return -1;
  }
  for (; param_2 < local_20c; local_20c = local_20c - iVar3) {
    cVar1 = param_1[iVar8 + param_2];
    iVar3 = param_2;
    while ((cVar1 != ' ' && (iVar3 != 0))) {
      iVar3 = iVar3 + -1;
      cVar1 = param_1[iVar8 + iVar3];
    }
    if (param_3 < (iVar6 - iVar8) - iVar3) {
      pcVar2 = param_1 + iVar6;
      pcVar4 = pcVar2;
      do {
        cVar1 = *pcVar4;
        pcVar4[(int)(local_204 + -(int)pcVar2)] = cVar1;
        pcVar4 = pcVar4 + 1;
      } while (cVar1 != '\0');
      param_1[iVar6 + 1] = '\0';
      *pcVar2 = '\n';
      pcVar2 = local_204;
      do {
        cVar1 = *pcVar2;
        pcVar2 = pcVar2 + 1;
      } while (cVar1 != '\0');
      uVar5 = (int)pcVar2 - (int)local_204;
      pcVar2 = param_1 + -1;
      do {
        pcVar4 = pcVar2 + 1;
        pcVar2 = pcVar2 + 1;
      } while (*pcVar4 != '\0');
      pcVar4 = local_204;
      for (uVar7 = uVar5 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
        *(undefined4 *)pcVar2 = *(undefined4 *)pcVar4;
        pcVar4 = pcVar4 + 4;
        pcVar2 = pcVar2 + 4;
      }
      for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
        *pcVar2 = *pcVar4;
        pcVar4 = pcVar4 + 1;
        pcVar2 = pcVar2 + 1;
      }
      iVar8 = iVar6 + 1;
      iVar3 = param_2;
    }
    else {
      iVar8 = iVar8 + iVar3;
      param_1[iVar8] = '\n';
    }
    local_208 = local_208 + 1;
    iVar6 = iVar8 + param_2;
  }
  return local_208;
}

/* ---- 10017190 util::StrStrI  size=177  callers=2  [reversed] ----
 */
/* samp-re: reversed */

char * util::StrStrI(char *param_1,char *param_2)

{
  char cVar1;
  char cVar2;
  char cVar3;
  char *pcVar4;
  
  cVar2 = *param_1;
  if (cVar2 != '\0') {
    cVar1 = *param_2;
LAB_100171b0:
    do {
      if (('`' < cVar2) && (cVar2 < '{')) {
        cVar2 = cVar2 + -0x20;
      }
      cVar3 = cVar1;
      if (('`' < cVar1) && (cVar1 < '{')) {
        cVar3 = cVar1 + -0x20;
      }
      if (cVar2 != cVar3) {
        cVar2 = param_1[1];
        param_1 = param_1 + 1;
        if (cVar2 != '\0') goto LAB_100171b0;
      }
      pcVar4 = param_2;
      cVar2 = cVar1;
      while( true ) {
        cVar3 = pcVar4[(int)param_1 - (int)param_2];
        if (('`' < cVar3) && (cVar3 < '{')) {
          cVar3 = cVar3 + -0x20;
        }
        if (('`' < cVar2) && (cVar2 < '{')) {
          cVar2 = cVar2 + -0x20;
        }
        if (cVar3 != cVar2) break;
        cVar2 = pcVar4[1];
        pcVar4 = pcVar4 + 1;
        if (cVar2 == '\0') {
          return param_1;
        }
      }
      cVar2 = param_1[1];
      param_1 = param_1 + 1;
    } while (cVar2 != '\0');
  }
  return (char *)0x0;
}

/* ---- 10017250 util::StrUpper  size=48  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void util::StrUpper(char *param_1)

{
  char *pcVar1;
  char cVar2;
  
  cVar2 = *param_1;
  while (cVar2 != '\0') {
    cVar2 = *param_1;
    if (('`' < cVar2) && (cVar2 < '{')) {
      cVar2 = cVar2 + -0x20;
    }
    *param_1 = cVar2;
    pcVar1 = param_1 + 1;
    param_1 = param_1 + 1;
    cVar2 = *pcVar1;
  }
  return;
}

/* ---- 100174b0 util::Base64Encode  size=161  callers=1  [reversed] ----
 * strings: 'ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/='; 'ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/='; 'ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/='; 'ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/='
 */
/* samp-re: reversed */

void util::Base64Encode(byte *param_1,undefined1 *param_2)

{
  byte bVar1;
  byte bVar2;
  byte *pbVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  bVar1 = *param_1;
  if (bVar1 == 0) {
    *param_2 = 0;
    return;
  }
  do {
    uVar4 = (bVar1 & 3) << 4;
    bVar2 = param_1[1];
    if (bVar2 == 0) {
      uVar5 = 0x40;
      pbVar3 = param_1 + 1;
LAB_10017507:
      param_1 = pbVar3;
      uVar6 = 0x40;
    }
    else {
      uVar4 = uVar4 | bVar2 >> 4;
      uVar5 = (bVar2 & 0xf) << 2;
      bVar2 = param_1[2];
      pbVar3 = param_1 + 2;
      if (bVar2 == 0) goto LAB_10017507;
      uVar6 = bVar2 & 0x3f;
      uVar5 = uVar5 | bVar2 >> 6;
      param_1 = param_1 + 3;
    }
    *param_2 = PTR_s_ABCDEFGHIJKLMNOPQRSTUVWXYZabcdef_100fe4b4[bVar1 >> 2];
    param_2[1] = PTR_s_ABCDEFGHIJKLMNOPQRSTUVWXYZabcdef_100fe4b4[uVar4];
    param_2[2] = PTR_s_ABCDEFGHIJKLMNOPQRSTUVWXYZabcdef_100fe4b4[uVar5];
    param_2[3] = PTR_s_ABCDEFGHIJKLMNOPQRSTUVWXYZabcdef_100fe4b4[uVar6];
    bVar1 = *param_1;
    param_2 = param_2 + 4;
    if (bVar1 == 0) {
      *param_2 = 0;
      return;
    }
  } while( true );
}

/* ---- 10017670 RPC::EnableStuntBonus  size=142  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::EnableStuntBonus(RPCParameters *rpcParams)

{
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e148b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBit(local_124);
  CGame::Unk_100A0E10(local_124[0]);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10017700 RPC::DisableVehicleCollisions  size=95  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::DisableVehicleCollisions(RPCParameters *rpcParams)

{
  undefined1 local_115 [277];
  
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_115[0] = 0;
  BitStream::ReadBit(local_115);
  if (g_pNetGame != 0) {
    *(undefined1 *)(g_pNetGame + 0x232) = local_115[0];
  }
  BitStream::~BitStream();
  return;
}

/* ---- 10017770 RPC::SetPlayerShopName  size=247  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetPlayerShopName(RPCParameters *rpcParams)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  char local_148 [36];
  int local_124;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e14ab;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_148[0] = '\0';
  local_148[1] = '\0';
  local_148[2] = '\0';
  local_148[3] = '\0';
  local_148[4] = '\0';
  local_148[5] = '\0';
  local_148[6] = '\0';
  local_148[7] = '\0';
  local_148[8] = '\0';
  local_148[9] = '\0';
  local_148[10] = '\0';
  local_148[0xb] = '\0';
  local_148[0xc] = '\0';
  local_148[0xd] = '\0';
  local_148[0xe] = '\0';
  local_148[0xf] = '\0';
  local_148[0x10] = '\0';
  local_148[0x11] = '\0';
  local_148[0x12] = '\0';
  local_148[0x13] = '\0';
  local_148[0x14] = '\0';
  local_148[0x15] = '\0';
  local_148[0x16] = '\0';
  local_148[0x17] = '\0';
  local_148[0x18] = '\0';
  local_148[0x19] = '\0';
  local_148[0x1a] = '\0';
  local_148[0x1b] = '\0';
  local_148[0x1c] = '\0';
  local_148[0x1d] = '\0';
  local_148[0x1e] = '\0';
  local_148[0x1f] = '\0';
  local_4 = 0;
  local_148[0x20] = 0;
  BitStream::Read(local_148,0x20);
  iVar2 = CGame::FindPlayerPed();
  if (iVar2 != 0) {
    pcVar3 = local_148;
    do {
      cVar1 = *pcVar3;
      pcVar3 = pcVar3 + 1;
    } while (cVar1 != '\0');
    local_124 = (int)pcVar3 - (int)(local_148 + 1);
    if (local_124 == 0) {
      CPlayerPed::Unk_100ADAF0(0);
      pcVar3 = "";
    }
    else {
      CPlayerPed::Unk_100ADAF0(local_148);
      pcVar3 = local_148;
    }
    CPlayerPed::Unk_100ADA70(pcVar3);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10017870 RPC::SetSpawnInfo  size=162  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetSpawnInfo(RPCParameters *rpcParams)

{
  int iVar1;
  PLAYER_SPAWN_INFO local_150 [7];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e14cb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
  local_4 = 0;
  BitStream::Read(local_150,0x2e);
  CLocalPlayer::SetSpawnInfo(*(CLocalPlayer **)(iVar1 + 0x2f3a),local_150);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10017920 RPC::RemovePlayerFromVehicle  size=140  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::RemovePlayerFromVehicle(RPCParameters *rpcParams)

{
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e14eb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  CPlayerPed::RemoveFromVehicle();
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 100179b0 RPC::SetCameraBehindPlayer  size=13  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetCameraBehindPlayer(RPCParameters *rpcParams)

{
  CCamera::Unk_1009D030();
  return;
}

/* ---- 100179c0 RPC::ResetPlayerMoney  size=11  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::ResetPlayerMoney(RPCParameters *rpcParams)

{
  CGame::Unk_100A1990();
  return;
}

/* ---- 100179d0 RPC::ResetPlayerWeapons  size=27  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::ResetPlayerWeapons(RPCParameters *rpcParams)

{
  CPlayerPed::Unk_100AB780();
  return;
}

/* ---- 100179f0 RPC::Unk125  size=1  callers=0  [todo] ----
 */
/* RPC id 125 */

void __cdecl RPC::Unk125(RPCParameters *rpcParams)

{
  return;
}

/* ---- 10017a00 RPC::ForceClassSelection  size=31  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::ForceClassSelection(RPCParameters *rpcParams)

{
  *(undefined4 *)(*(int *)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) + 0x2f3a) + 0x2fa) = 1;
  return;
}

/* ---- 10017a20 RPC::StopAudioStream  size=18  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::StopAudioStream(RPCParameters *rpcParams)

{
  if (g_pAudioStream != 0) {
    CAudioStream::Stop(0);
  }
  return;
}

/* ---- 10017a40 RakNet::UnregisterScriptRPCs  size=1135  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void RakNet::UnregisterScriptRPCs(int *param_1)

{
  (**(code **)(*param_1 + 0x60))(&DAT_100e63b8);
  (**(code **)(*param_1 + 0x60))(&DAT_100e63b4);
  (**(code **)(*param_1 + 0x60))(&DAT_100e63b0);
  (**(code **)(*param_1 + 0x60))(&DAT_100e63ac);
  (**(code **)(*param_1 + 0x60))(&DAT_100e63a8);
  (**(code **)(*param_1 + 0x60))(&DAT_100e63a4);
  (**(code **)(*param_1 + 0x60))(&DAT_100e63a0);
  (**(code **)(*param_1 + 0x60))(&DAT_100e639c);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6398);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6394);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6390);
  (**(code **)(*param_1 + 0x60))(&DAT_100e638c);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6388);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6384);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6380);
  (**(code **)(*param_1 + 0x60))(&DAT_100e637c);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6378);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6374);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6370);
  (**(code **)(*param_1 + 0x60))(&DAT_100e636c);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6368);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6364);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6360);
  (**(code **)(*param_1 + 0x60))(&DAT_100e635c);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6358);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6354);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6350);
  (**(code **)(*param_1 + 0x60))(&DAT_100e634c);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6348);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6344);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6340);
  (**(code **)(*param_1 + 0x60))(&DAT_100e633c);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6338);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6334);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6330);
  (**(code **)(*param_1 + 0x60))(&DAT_100e632c);
  (**(code **)(*param_1 + 0x60))(&DAT_100e5624);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6328);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6324);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6320);
  (**(code **)(*param_1 + 0x60))(&DAT_100e631c);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6318);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6314);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6310);
  (**(code **)(*param_1 + 0x60))(&DAT_100e630c);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6308);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6304);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6300);
  (**(code **)(*param_1 + 0x60))(&DAT_100e62fc);
  (**(code **)(*param_1 + 0x60))(&DAT_100e62f8);
  (**(code **)(*param_1 + 0x60))(&DAT_100e62f4);
  (**(code **)(*param_1 + 0x60))(&DAT_100e62f0);
  (**(code **)(*param_1 + 0x60))(&DAT_100e62ec);
  (**(code **)(*param_1 + 0x60))(&DAT_100e62e8);
  (**(code **)(*param_1 + 0x60))(&DAT_100e62e4);
  (**(code **)(*param_1 + 0x60))(&DAT_100e62e0);
  (**(code **)(*param_1 + 0x60))(&DAT_100e62dc);
  (**(code **)(*param_1 + 0x60))(&DAT_100e62d8);
  (**(code **)(*param_1 + 0x60))(&DAT_100e62d4);
  (**(code **)(*param_1 + 0x60))(&DAT_100e62d0);
  (**(code **)(*param_1 + 0x60))(&DAT_100e62cc);
  (**(code **)(*param_1 + 0x60))(&DAT_100e62c8);
  (**(code **)(*param_1 + 0x60))(&DAT_100e62c4);
  (**(code **)(*param_1 + 0x60))(&DAT_100e62c0);
  (**(code **)(*param_1 + 0x60))(&DAT_100e62bc);
  (**(code **)(*param_1 + 0x60))(&DAT_100e62b8);
  (**(code **)(*param_1 + 0x60))(&DAT_100e62b4);
  (**(code **)(*param_1 + 0x60))(&DAT_100e62b0);
  (**(code **)(*param_1 + 0x60))(&DAT_100e62ac);
  (**(code **)(*param_1 + 0x60))(&DAT_100e62a8);
  (**(code **)(*param_1 + 0x60))(&DAT_100e62a4);
  (**(code **)(*param_1 + 0x60))(&DAT_100e62a0);
  (**(code **)(*param_1 + 0x60))(&DAT_100e629c);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6298);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6294);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6290);
  (**(code **)(*param_1 + 0x60))(&DAT_100e628c);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6288);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6284);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6280);
  (**(code **)(*param_1 + 0x60))(&DAT_100e627c);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6278);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6274);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6270);
  (**(code **)(*param_1 + 0x60))(&DAT_100e626c);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6268);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6264);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6260);
  (**(code **)(*param_1 + 0x60))(&DAT_100e625c);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6258);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6254);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6250);
  (**(code **)(*param_1 + 0x60))(&DAT_100e624c);
  (**(code **)(*param_1 + 0x60))(&DAT_100e6248);
  return;
}

/* ---- 10017eb0 RPC::ClearAnimations  size=262  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::ClearAnimations(RPCParameters *rpcParams)

{
  int iVar1;
  int *piVar2;
  ushort local_164 [2];
  undefined1 local_160 [48];
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e150b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_164,0x10,1);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
  if (iVar1 != 0) {
    if (local_164[0] == *(ushort *)(iVar1 + 0x2f1c)) {
      piVar2 = *(int **)(iVar1 + 0x2f3a);
    }
    else {
      if ((((0x3eb < local_164[0]) || (*(int *)(iVar1 + 0xfb4 + (uint)local_164[0] * 4) == 0)) ||
          (piVar2 = *(int **)(iVar1 + 4 + (uint)local_164[0] * 4), piVar2 == (int *)0x0)) ||
         (piVar2 = (int *)*piVar2, piVar2 == (int *)0x0)) goto LAB_10017f8d;
      *(undefined4 *)((int)piVar2 + 0x1cd) = 0;
    }
    if (*piVar2 != 0) {
      CEntity::GetMatrix(local_160);
      CEntity::Teleport(local_130,local_12c,local_128);
    }
  }
LAB_10017f8d:
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10017fc0 RPC::SetPlayerSpecialAction  size=168  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetPlayerSpecialAction(RPCParameters *rpcParams)

{
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e152b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_124,8,1);
  if (*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) != 0) {
    CLocalPlayer::ApplySpecialAction(local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10018070 RPC::SetPlayerFightingStyle  size=251  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetPlayerFightingStyle(RPCParameters *rpcParams)

{
  int iVar1;
  undefined4 *puVar2;
  int *piVar3;
  undefined1 local_125;
  ushort local_124 [140];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e154b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  local_125 = 0;
  BitStream::ReadBits(local_124,0x10,1);
  BitStream::ReadBits(&local_125,8,1);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
  if (iVar1 != 0) {
    if (local_124[0] == *(ushort *)(iVar1 + 0x2f1c)) {
      piVar3 = *(int **)(iVar1 + 0x2f3a);
    }
    else {
      if ((0x3eb < local_124[0]) || (*(int *)(iVar1 + 0xfb4 + (uint)local_124[0] * 4) == 0))
      goto LAB_10018142;
      puVar2 = *(undefined4 **)(iVar1 + 4 + (uint)local_124[0] * 4);
      if (puVar2 == (undefined4 *)0x0) {
        piVar3 = (int *)0x0;
      }
      else {
        piVar3 = (int *)*puVar2;
      }
    }
    if (*piVar3 != 0) {
      CPlayerPed::SetFightingStyle(local_125);
    }
  }
LAB_10018142:
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10018170 RPC::SetPlayerVelocity  size=248  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetPlayerVelocity(RPCParameters *rpcParams)

{
  int iVar1;
  uint uVar2;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e156b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(&local_12c,0x20,1);
  BitStream::ReadBits(&local_128,0x20,1);
  BitStream::ReadBits(local_124,0x20,1);
  iVar1 = CGame::FindPlayerPed();
  if (iVar1 != 0) {
    iVar1 = CPlayerPed::Unk_100ACFD0();
    if (iVar1 != 0) {
      uVar2 = CPlayerPed::GetPedFlags();
      CPlayerPed::SetPedFlags(uVar2 ^ 3);
    }
    CEntity::SetMoveSpeedVector(local_12c,local_128,local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10018270 RPC::SetVehicleVelocity  size=368  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetVehicleVelocity(RPCParameters *rpcParams)

{
  int iVar1;
  ushort uVar2;
  int iVar3;
  undefined4 uVar4;
  char local_12d;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e158b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  local_12d = '\0';
  BitStream::ReadBits(&local_12d,8,1);
  BitStream::ReadBits(&local_12c,0x20,1);
  BitStream::ReadBits(&local_128,0x20,1);
  BitStream::ReadBits(local_124,0x20,1);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  iVar3 = CGame::FindPlayerPed();
  if (iVar3 != 0) {
    iVar3 = CPlayerPed::Unk_100AB5E0();
    if (iVar3 != 0) {
      uVar4 = CPlayerPed::GetGtaVehicle();
      uVar2 = CVehiclePool::FindIDFromGtaPtr(uVar4);
      if ((((uVar2 != 0xffff) && (uVar2 < 2000)) &&
          (*(int *)(iVar1 + 0x3074 + (uint)uVar2 * 4) != 0)) &&
         (*(int *)(iVar1 + 0x1134 + (uint)uVar2 * 4) != 0)) {
        if (local_12d == '\0') {
          CEntity::SetMoveSpeedVector(local_12c,local_128,local_124[0]);
        }
        else if (local_12d == '\x01') {
          CEntity::SetTurnSpeedVector(local_12c,local_128,local_124[0]);
        }
      }
    }
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 100183e0 RPC::ToggleWidescreen  size=174  callers=0  [reversed] ----
 * strings: 'Widescreen = %i'
 */
/* samp-re: reversed */

void __cdecl RPC::ToggleWidescreen(RPCParameters *rpcParams)

{
  undefined1 local_121 [277];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e15ab;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_121,8,1);
  CChat::AddInfoMessage(g_pChat,"Widescreen = %i",local_121[0]);
  game::ScriptCommand(&DAT_100e61e4,local_121[0]);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10018490 RPC::Unk98  size=219  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::Unk98(RPCParameters *rpcParams)

{
  int iVar1;
  int iVar2;
  ushort local_128 [2];
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e15cb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_128,0x10,1);
  BitStream::ReadBits(local_124,8,1);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  if ((local_128[0] < 2000) && (*(int *)(iVar1 + 0x3074 + (uint)local_128[0] * 4) != 0)) {
    iVar2 = *(int *)(iVar1 + 0x1134 + (uint)local_128[0] * 4);
  }
  else {
    iVar2 = 0;
  }
  if ((iVar1 != 0) && (iVar2 != 0)) {
    CVehicle::SetTireDamageStatus(local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10018570 RPC::Unk92  size=166  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::Unk92(RPCParameters *rpcParams)

{
  int iVar1;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e15eb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_124,0x20,1);
  iVar1 = CGame::FindPlayerPed();
  if (iVar1 != 0) {
    game::ScriptCommand(&DAT_100e6220,0,local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10018620 RPC::Unk150  size=166  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::Unk150(RPCParameters *rpcParams)

{
  int iVar1;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e160b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_124,0x20,1);
  iVar1 = CGame::FindPlayerPed();
  if (iVar1 != 0) {
    game::ScriptCommand(&DAT_100e6234,0,local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 100186d0 RPC::SetPlayerDrunkLevel  size=158  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetPlayerDrunkLevel(RPCParameters *rpcParams)

{
  int iVar1;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e162b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_124,0x20,1);
  iVar1 = CGame::FindPlayerPed();
  if (iVar1 != 0) {
    CPlayerPed::Unk_100AD720(local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10018770 RPC::SetPlayerArmedWeapon  size=174  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetPlayerArmedWeapon(RPCParameters *rpcParams)

{
  int iVar1;
  int local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e164b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  iVar1 = CGame::FindPlayerPed();
  if (((iVar1 != 0) && (BitStream::ReadBits(local_124,0x20,1), -1 < local_124[0])) &&
     (local_124[0] < 0x2f)) {
    CPlayerPed::SetArmedWeapon(local_124[0],0);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10018820 RPC::SetPlayerAttachedObject  size=317  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetPlayerAttachedObject(RPCParameters *rpcParams)

{
  int *piVar1;
  int iVar2;
  undefined4 *puVar3;
  char local_15d;
  ushort local_15c [2];
  undefined4 local_158;
  undefined4 local_154 [82];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e166b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  puVar3 = local_154;
  for (iVar2 = 0xd; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  local_4 = 0;
  BitStream::ReadBits(local_15c,0x10,1);
  BitStream::ReadBits(&local_158,0x20,1);
  BitStream::ReadBit(&local_15d);
  if (local_15d != '\0') {
    BitStream::Read(local_154,0x34);
  }
  iVar2 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
  if (iVar2 != 0) {
    if (local_15c[0] == *(ushort *)(iVar2 + 0x2f1c)) {
      piVar1 = *(int **)(iVar2 + 0x2f3a);
    }
    else {
      if ((0x3eb < local_15c[0]) || (*(int *)(iVar2 + 0xfb4 + (uint)local_15c[0] * 4) == 0))
      goto LAB_10018932;
      puVar3 = *(undefined4 **)(iVar2 + 4 + (uint)local_15c[0] * 4);
      if (puVar3 == (undefined4 *)0x0) {
        piVar1 = (int *)0x0;
      }
      else {
        piVar1 = (int *)*puVar3;
      }
    }
    if (*piVar1 != 0) {
      if (local_15d == '\0') {
        CPlayerPed::RemoveAttachedObject(local_158);
      }
      else {
        CPlayerPed::SetAttachedObject(local_158,local_154);
      }
    }
  }
LAB_10018932:
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10018960 RPC::PlayCrimeReport  size=309  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::PlayCrimeReport(RPCParameters *rpcParams)

{
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined1 local_130 [4];
  undefined1 local_12c [4];
  undefined1 local_128 [4];
  undefined1 local_124 [280];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e168b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  local_140 = 0;
  local_13c = 0;
  local_134 = 0;
  local_138 = 0;
  BitStream::ReadBits(local_130,0x10,1);
  BitStream::ReadBits(&local_140,0x20,1);
  BitStream::ReadBits(&local_13c,0x20,1);
  BitStream::ReadBits(&local_134,0x20,1);
  BitStream::ReadBits(&local_138,0x20,1);
  BitStream::ReadBits(local_12c,0x20,1);
  BitStream::ReadBits(local_128,0x20,1);
  BitStream::ReadBits(local_124,0x20,1);
  CGame::Unk_100A1060(local_138,local_12c,local_140,local_13c,local_134);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10018aa0 RPC::SetPlayerSkin  size=392  callers=0  [reversed] ----
 * strings: "Warning: SetPlayerSkin %d isn't a valid ped model."
 */
/* samp-re: reversed */

void __cdecl RPC::SetPlayerSkin(RPCParameters *rpcParams)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int *piVar4;
  undefined4 local_128;
  uint local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e16ab;
  local_c = ExceptionList;
  local_128 = 0;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
  local_4 = 0;
  if (iVar1 == 0) {
    local_4 = 0xffffffff;
    BitStream::~BitStream();
    ExceptionList = local_c;
    return;
  }
  BitStream::ReadBits(local_124,0x20,1);
  BitStream::ReadBits(&local_128,0x20,1);
  uVar2 = local_128;
  iVar3 = game::IsPedModel(local_128);
  if (iVar3 != 0) {
    if ((local_124[0] == *(ushort *)(iVar1 + 0x2f1c)) ||
       (((((ushort)local_124[0] < 0x3ec &&
          (*(int *)(iVar1 + 0xfb4 + (local_124[0] & 0xffff) * 4) != 0)) &&
         (piVar4 = (int *)CPlayerPool::GetAt(local_124[0]), *piVar4 != 0)) &&
        ((*(char *)((int)piVar4 + 0x10a) != '\0' &&
         (piVar4 = (int *)CPlayerPool::GetAt(local_124[0]), *piVar4 != 0)))))) {
      CPlayerPed::SetModelIndex(uVar2);
    }
    local_4 = 0xffffffff;
    BitStream::~BitStream();
    ExceptionList = local_c;
    return;
  }
  if (g_pChat != 0) {
    CChat::AddDebugMessage(g_pChat,"Warning: SetPlayerSkin %d isn\'t a valid ped model.",uVar2);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10018c30 RPC::SetPlayerPos  size=278  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetPlayerPos(RPCParameters *rpcParams)

{
  int iVar1;
  CLocalPlayer *this;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e16cb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
  local_4 = 0;
  if (iVar1 == 0) {
    local_4 = 0xffffffff;
    BitStream::~BitStream();
    ExceptionList = local_c;
    return;
  }
  this = *(CLocalPlayer **)(iVar1 + 0x2f3a);
  if (this != (CLocalPlayer *)0x0) {
    BitStream::ReadBits(&local_12c,0x20,1);
    BitStream::ReadBits(&local_128,0x20,1);
    BitStream::ReadBits(local_124,0x20,1);
    this->nSurfingMode = 0;
    CLocalPlayer::SetUnk2DA(this,0,0);
    CEntity::Teleport(local_12c,local_128,local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10018d50 RPC::SetPlayerPosFindZ  size=269  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetPlayerPosFindZ(RPCParameters *rpcParams)

{
  CLocalPlayer *this;
  float10 fVar1;
  undefined4 local_12c;
  undefined4 local_128;
  float local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e16eb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  this = *(CLocalPlayer **)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) + 0x2f3a);
  local_4 = 0;
  BitStream::ReadBits(&local_12c,0x20,1);
  BitStream::ReadBits(&local_128,0x20,1);
  BitStream::ReadBits(local_124,0x20,1);
  fVar1 = (float10)CGame::FindGroundZForCoord(local_12c,local_128,local_124[0]);
  local_124[0] = (float)(fVar1 + (float10)1.5);
  this->nSurfingMode = 0;
  CLocalPlayer::SetUnk2DA(this,0,0);
  CEntity::Teleport(local_12c,local_128,local_124[0]);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10018e60 RPC::SetPlayerHealth  size=167  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetPlayerHealth(RPCParameters *rpcParams)

{
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e170b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_124,0x20,1);
  CPlayerPed::SetHealth(local_124[0]);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10018f10 RPC::PutPlayerInVehicle  size=263  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::PutPlayerInVehicle(RPCParameters *rpcParams)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  byte local_125;
  ushort local_124 [140];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e172b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_124,0x10,1);
  BitStream::ReadBits(&local_125,8,1);
  iVar1 = CVehiclePool::GetRefFromId(local_124[0]);
  iVar2 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  if (local_124[0] < 2000) {
    if (*(int *)(iVar2 + 0x3074 + (uint)local_124[0] * 4) != 0) {
      iVar2 = *(int *)(iVar2 + 0x1134 + (uint)local_124[0] * 4);
      goto LAB_10018fcd;
    }
  }
  iVar2 = 0;
LAB_10018fcd:
  if ((iVar1 != 0) && (iVar2 != 0)) {
    uVar3 = (uint)local_125;
    CGame::FindPlayerPed(iVar1,uVar3);
    CPlayerPed::PutInVehicleSeat(iVar1,uVar3);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10019020 RPC::SetPlayerTeam  size=235  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetPlayerTeam(RPCParameters *rpcParams)

{
  int iVar1;
  int *piVar2;
  undefined1 local_125;
  ushort local_124 [140];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e174b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
  local_4 = 0;
  BitStream::ReadBits(local_124,0x10,1);
  BitStream::ReadBits(&local_125,8,1);
  if (local_124[0] == *(ushort *)(iVar1 + 0x2f1c)) {
    *(undefined1 *)(*(int *)(iVar1 + 0x2f3a) + 0x10c) = local_125;
  }
  else if (((local_124[0] < 0x3ed) &&
           (piVar2 = *(int **)(iVar1 + 4 + (uint)local_124[0] * 4), piVar2 != (int *)0x0)) &&
          (iVar1 = *piVar2, iVar1 != 0)) {
    *(undefined1 *)(iVar1 + 0x109) = local_125;
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10019110 RPC::SetPlayerColor  size=235  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetPlayerColor(RPCParameters *rpcParams)

{
  int iVar1;
  int *piVar2;
  ushort local_128 [2];
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e176b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
  local_4 = 0;
  BitStream::ReadBits(local_128,0x10,1);
  BitStream::ReadBits(local_124,0x20,1);
  if (local_128[0] == *(ushort *)(iVar1 + 0x2f1c)) {
    CLocalPlayer::SetColor(local_124[0]);
  }
  else if (((local_128[0] < 0x3ed) &&
           (piVar2 = *(int **)(iVar1 + 4 + (uint)local_128[0] * 4), piVar2 != (int *)0x0)) &&
          (*piVar2 != 0)) {
    CRemotePlayer::SetColor(local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10019200 RPC::DisplayGameText  size=260  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::DisplayGameText(RPCParameters *rpcParams)

{
  int iVar1;
  undefined4 *puVar2;
  int local_23c;
  undefined4 local_238;
  undefined4 local_234 [71];
  undefined4 local_118 [65];
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_100e178b;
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
  BitStream::ReadBits(&local_23c,0x20,1);
  if ((0 < local_23c) && (local_23c < 0xc9)) {
    BitStream::Read(local_118,local_23c);
    *(undefined1 *)((int)local_118 + local_23c) = 0;
    CGame::DisplayGameText(local_118,local_238,local_234[0]);
  }
  local_c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_14;
  return;
}

/* ---- 10019310 RPC::SetPlayerInterior  size=156  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetPlayerInterior(RPCParameters *rpcParams)

{
  undefined4 uVar1;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e17ab;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_124,8,1);
  uVar1 = 1;
  CGame::FindPlayerPed(local_124[0],1);
  CPlayerPed::Unk_100ACAB0(local_124[0],uVar1);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 100193b0 RPC::SetCameraPos  size=202  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetCameraPos(RPCParameters *rpcParams)

{
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e17cb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(&local_12c,0x20,1);
  BitStream::ReadBits(&local_128,0x20,1);
  BitStream::ReadBits(local_124,0x20,1);
  CCamera::SetPosition(local_12c,local_128,local_124[0],0,0,0);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10019480 RPC::SetCameraLookAt  size=242  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetCameraLookAt(RPCParameters *rpcParams)

{
  byte local_12d;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e17eb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  local_12d = 0;
  BitStream::ReadBits(&local_12c,0x20,1);
  BitStream::ReadBits(&local_128,0x20,1);
  BitStream::ReadBits(local_124,0x20,1);
  BitStream::ReadBits(&local_12d,8,1);
  if ((local_12d == 0) || (2 < local_12d)) {
    local_12d = 2;
  }
  CCamera::LookAt(local_12c,local_128,local_124[0],local_12d);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10019580 RPC::SetVehiclePos  size=268  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetVehiclePos(RPCParameters *rpcParams)

{
  int iVar1;
  ushort local_130 [2];
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e180b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_130,0x10,1);
  BitStream::ReadBits(&local_128,0x20,1);
  BitStream::ReadBits(&local_12c,0x20,1);
  BitStream::ReadBits(local_124,0x20,1);
  if ((((g_pNetGame != 0) && (iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc), iVar1 != 0)) &&
      (local_130[0] < 2000)) && (*(int *)(iVar1 + 0x3074 + (uint)local_130[0] * 4) != 0)) {
    CEntity::Teleport(local_128,local_12c,local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10019690 RPC::SetVehicleZAngle  size=211  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetVehicleZAngle(RPCParameters *rpcParams)

{
  int iVar1;
  ushort local_128 [2];
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e182b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_128,0x10,1);
  BitStream::ReadBits(local_124,0x20,1);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  if (((iVar1 != 0) && (local_128[0] < 2000)) &&
     (*(int *)(iVar1 + 0x3074 + (uint)local_128[0] * 4) != 0)) {
    CVehicle::SetZAngle(local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10019770 RPC::SetVehicleParamsForPlayer  size=205  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetVehicleParamsForPlayer(RPCParameters *rpcParams)

{
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e184b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(&local_128,0x10,1);
  BitStream::ReadBits(&local_12c,8,1);
  BitStream::ReadBits(local_124,8,1);
  if (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc) != 0) {
    CVehiclePool::SetParamsForPlayer(local_128,local_12c,local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10019840 RPC::LinkVehicleToInterior  size=181  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::LinkVehicleToInterior(RPCParameters *rpcParams)

{
  undefined1 local_125;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e186b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_124,0x10,1);
  BitStream::ReadBits(&local_125,8,1);
  CVehiclePool::LinkToInterior(local_124[0],local_125);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10019900 RPC::AttachCameraToObject  size=252  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::AttachCameraToObject(RPCParameters *rpcParams)

{
  int iVar1;
  undefined4 uVar2;
  ushort local_124 [140];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e188b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_124,0x10,1);
  if ((local_124[0] < 0x3e9) &&
     (*(int *)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14) + 4 + (uint)local_124[0] * 4) != 0)) {
    *(undefined4 *)(*(int *)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) + 0x2f3a) + 0x314) = 1;
    iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14);
    if ((local_124[0] < 0x3e9) && (*(int *)(iVar1 + 4 + (uint)local_124[0] * 4) != 0)) {
      uVar2 = *(undefined4 *)(iVar1 + 0xfa4 + (uint)local_124[0] * 4);
    }
    else {
      uVar2 = 0;
    }
    CCamera::AttachToEntity(uVar2);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10019a00 RPC::InterpolateCamera  size=409  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::InterpolateCamera(RPCParameters *rpcParams)

{
  char local_141;
  undefined4 local_140;
  int local_13c;
  undefined1 local_138 [4];
  undefined1 local_134 [4];
  undefined1 local_130 [4];
  undefined1 local_12c [4];
  undefined1 local_128 [4];
  undefined1 local_124 [280];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e18ab;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  local_141 = '\x01';
  BitStream::ReadBit(&local_141);
  BitStream::ReadBits(local_138,0x20,1);
  BitStream::ReadBits(local_134,0x20,1);
  BitStream::ReadBits(local_130,0x20,1);
  BitStream::ReadBits(local_12c,0x20,1);
  BitStream::ReadBits(local_128,0x20,1);
  BitStream::ReadBits(local_124,0x20,1);
  BitStream::ReadBits(&local_13c,0x20,1);
  BitStream::ReadBits(&local_140,8,1);
  if (((byte)local_140 == 0) || (2 < (byte)local_140)) {
    local_140 = CONCAT31(local_140._1_3_,2);
  }
  if (0 < local_13c) {
    *(undefined4 *)(*(int *)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) + 0x2f3a) + 0x314) = 1;
    if (local_141 == '\0') {
      CCamera::InterpolateLookAt(local_138,local_12c,local_13c,local_140);
    }
    else {
      CCamera::InterpolatePosition(local_138,local_12c,local_13c,local_140);
    }
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10019ba0 RPC::TogglePlayerControllable  size=156  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::TogglePlayerControllable(RPCParameters *rpcParams)

{
  uint uVar1;
  byte local_121 [277];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e18cb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_121,8,1);
  uVar1 = (uint)local_121[0];
  CGame::FindPlayerPed(uVar1);
  CPlayerPed::Unk_100ABF00(uVar1);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10019c40 RPC::PlaySound  size=219  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::PlaySound(RPCParameters *rpcParams)

{
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e18eb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(&local_128,0x20,1);
  BitStream::ReadBits(&local_130,0x20,1);
  BitStream::ReadBits(local_124,0x20,1);
  BitStream::ReadBits(&local_12c,0x20,1);
  CAudio::PlaySound(local_128,local_130,local_124[0],local_12c);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10019d20 RPC::SetPlayerWorldBounds  size=227  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetPlayerWorldBounds(RPCParameters *rpcParams)

{
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e190b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(*(int *)(g_pNetGame + 0x3d5) + 5,0x20,1);
  BitStream::ReadBits(*(int *)(g_pNetGame + 0x3d5) + 9,0x20,1);
  BitStream::ReadBits(*(int *)(g_pNetGame + 0x3d5) + 0xd,0x20,1);
  BitStream::ReadBits(*(int *)(g_pNetGame + 0x3d5) + 0x11,0x20,1);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10019e10 RPC::GivePlayerMoney  size=147  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::GivePlayerMoney(RPCParameters *rpcParams)

{
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e192b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_124,0x20,1);
  CGame::Unk_100A0840(local_124[0]);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10019eb0 RPC::SetPlayerFacingAngle  size=154  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetPlayerFacingAngle(RPCParameters *rpcParams)

{
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e194b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_124,0x20,1);
  CGame::FindPlayerPed(local_124[0]);
  CPlayerPed::SetRotation(local_124[0]);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10019f50 RPC::GivePlayerWeapon  size=189  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::GivePlayerWeapon(RPCParameters *rpcParams)

{
  undefined4 local_128;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e196b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(&local_128,0x20,1);
  BitStream::ReadBits(local_124,0x20,1);
  CPlayerPed::GiveWeapon(local_128,local_124[0]);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001a010 RPC::Unk64  size=132  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::Unk64(RPCParameters *rpcParams)

{
  undefined1 local_124 [280];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e198b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_124,0x10,1);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001a0a0 RPC::SetPlayerMapIcon  size=287  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetPlayerMapIcon(RPCParameters *rpcParams)

{
  byte local_139;
  uint8_t local_138 [4];
  uint8_t local_134 [4];
  float local_130;
  float local_12c;
  float local_128;
  int local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e19ab;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_134,8,1);
  BitStream::ReadBits(&local_130,0x20,1);
  BitStream::ReadBits(&local_12c,0x20,1);
  BitStream::ReadBits(&local_128,0x20,1);
  BitStream::ReadBits(local_138,8,1);
  BitStream::ReadBits(local_124,0x20,1);
  BitStream::ReadBits(&local_139,8,1);
  CNetGame::SetMapIcon
            (g_pNetGame,local_134[0],local_130,local_12c,local_128,local_138[0],local_124[0],
             (uint)local_139);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001a1c0 RPC::RemovePlayerMapIcon  size=147  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::RemovePlayerMapIcon(RPCParameters *rpcParams)

{
  uint8_t local_124 [280];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e19cb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_124,8,1);
  CNetGame::DisableMapIcon(g_pNetGame,local_124[0]);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001a260 RPC::ApplyAnimation  size=516  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::ApplyAnimation(RPCParameters *rpcParams)

{
  int *piVar1;
  int iVar2;
  undefined4 *puVar3;
  byte local_342;
  byte local_341;
  undefined1 local_340;
  undefined1 local_33f;
  undefined1 local_33e;
  undefined1 local_33d;
  ushort local_33c [2];
  undefined4 local_338;
  undefined4 local_334 [71];
  undefined4 local_218 [64];
  undefined4 local_118 [65];
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_100e19eb;
  local_14 = ExceptionList;
  ExceptionList = &local_14;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  puVar3 = local_218;
  for (iVar2 = 0x40; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  puVar3 = local_118;
  for (iVar2 = 0x40; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  local_c = 0;
  BitStream::ReadBits(local_33c,0x10,1);
  BitStream::ReadBits(&local_342,8,1);
  BitStream::Read(local_218,local_342);
  BitStream::ReadBits(&local_341,8,1);
  BitStream::Read(local_118,local_341);
  BitStream::ReadBits(local_334,0x20,1);
  BitStream::ReadBit(&local_340);
  BitStream::ReadBit(&local_33f);
  BitStream::ReadBit(&local_33d);
  BitStream::ReadBit(&local_33e);
  BitStream::ReadBits(&local_338,0x20,1);
  *(undefined1 *)((int)local_218 + (uint)local_342) = 0;
  *(undefined1 *)((int)local_118 + (uint)local_341) = 0;
  iVar2 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
  if (iVar2 != 0) {
    if (local_33c[0] == *(ushort *)(iVar2 + 0x2f1c)) {
      piVar1 = *(int **)(iVar2 + 0x2f3a);
    }
    else {
      if ((((0x3eb < local_33c[0]) || (*(int *)(iVar2 + 0xfb4 + (uint)local_33c[0] * 4) == 0)) ||
          (piVar1 = *(int **)(iVar2 + 4 + (uint)local_33c[0] * 4), piVar1 == (int *)0x0)) ||
         (piVar1 = (int *)*piVar1, piVar1 == (int *)0x0)) goto LAB_1001a43d;
      *(undefined4 *)((int)piVar1 + 0x1cd) = 1;
    }
    if (*piVar1 != 0) {
      CPlayerPed::ApplyAnimation
                (local_118,local_218,local_334[0],local_340,local_33f,local_33d,local_33e,local_338)
      ;
    }
  }
LAB_1001a43d:
  local_c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_14;
  return;
}

/* ---- 1001a470 RPC::SetPlayerArmour  size=167  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetPlayerArmour(RPCParameters *rpcParams)

{
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1a0b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_124,0x20,1);
  CPlayerPed::Unk_100AB520(local_124[0]);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001a520 RPC::SetPlayerAmmo  size=190  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetPlayerAmmo(RPCParameters *rpcParams)

{
  undefined4 local_128;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1a2b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(&local_128,8,1);
  BitStream::ReadBits(local_124,0x10,1);
  CPlayerPed::SetWeaponAmmo(local_128,local_124[0]);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001a5e0 RPC::SetGravity  size=147  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetGravity(RPCParameters *rpcParams)

{
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1a4b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_124,0x20,1);
  CGame::SetGravity(local_124[0]);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001a680 RPC::SetVehicleHealth  size=219  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetVehicleHealth(RPCParameters *rpcParams)

{
  int iVar1;
  int iVar2;
  ushort local_128 [2];
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1a6b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_128,0x10,1);
  BitStream::ReadBits(local_124,0x20,1);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  if ((iVar1 != 0) && (local_128[0] < 2000)) {
    iVar2 = *(int *)(iVar1 + 0x3074 + (uint)local_128[0] * 4);
    if ((iVar2 != 0) && ((iVar2 != 0 && (*(int *)(iVar1 + 0x1134 + (uint)local_128[0] * 4) != 0))))
    {
      CVehicle::SetHealth(local_124[0]);
    }
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001a760 RPC::AttachTrailerToVehicle  size=318  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::AttachTrailerToVehicle(RPCParameters *rpcParams)

{
  int iVar1;
  int iVar2;
  ushort local_128 [2];
  ushort local_124 [140];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1a8b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  if (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc) == 0) {
    local_4 = 0xffffffff;
    BitStream::~BitStream();
    ExceptionList = local_c;
    return;
  }
  BitStream::ReadBits(local_124,0x10,1);
  BitStream::ReadBits(local_128,0x10,1);
  iVar2 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  if ((local_124[0] < 2000) && (*(int *)(iVar2 + 0x3074 + (uint)local_124[0] * 4) != 0)) {
    iVar1 = *(int *)(iVar2 + 0x1134 + (uint)local_124[0] * 4);
  }
  else {
    iVar1 = 0;
  }
  if ((local_128[0] < 2000) && (*(int *)(iVar2 + 0x3074 + (uint)local_128[0] * 4) != 0)) {
    iVar2 = *(int *)(iVar2 + 0x1134 + (uint)local_128[0] * 4);
  }
  else {
    iVar2 = 0;
  }
  if ((iVar1 != 0) && (iVar2 != 0)) {
    CVehicle::SetTrailer(iVar1);
    CVehicle::Unk_100B7380();
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001a8a0 RPC::DetachTrailerFromVehicle  size=221  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::DetachTrailerFromVehicle(RPCParameters *rpcParams)

{
  int iVar1;
  ushort local_124 [140];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1aab;
  local_c = ExceptionList;
  if (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc) != 0) {
    ExceptionList = &local_c;
    BitStream::BitStream_data_
              (rpcParams->input,
               ((int)(rpcParams->numberOfBitsOfData +
                     ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
    local_4 = 0;
    BitStream::ReadBits(local_124,0x10,1);
    iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
    if (((local_124[0] < 2000) && (*(int *)(iVar1 + 0x3074 + (uint)local_124[0] * 4) != 0)) &&
       (*(int *)(iVar1 + 0x1134 + (uint)local_124[0] * 4) != 0)) {
      CVehicle::Unk_100B73A0();
      CVehicle::SetTrailer(0);
    }
    local_4 = 0xffffffff;
    BitStream::~BitStream();
  }
  ExceptionList = local_c;
  return;
}

/* ---- 1001a980 util::ReadObjectMaterials  size=711  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void util::ReadObjectMaterials(byte param_1,int param_2,undefined4 param_3)

{
  char cVar1;
  char *pcVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined1 local_b53;
  undefined1 local_b52;
  char local_b51;
  ushort local_b50 [2];
  undefined4 local_b4c;
  uint local_b48;
  undefined4 local_b44;
  undefined4 local_b40;
  undefined4 local_b3c;
  undefined4 local_b38;
  undefined4 local_b34;
  undefined4 local_b30;
  int local_b2c;
  char local_b28 [264];
  char local_a20 [264];
  char local_918 [264];
  char local_810 [2060];
  
  local_b4c = 0;
  local_b53 = 0;
  for (local_b48 = (uint)param_1; local_b48 != 0; local_b48 = local_b48 - 1) {
    pcVar2 = local_b28;
    for (iVar4 = 0x40; iVar4 != 0; iVar4 = iVar4 + -1) {
      pcVar2[0] = '\0';
      pcVar2[1] = '\0';
      pcVar2[2] = '\0';
      pcVar2[3] = '\0';
      pcVar2 = pcVar2 + 4;
    }
    *pcVar2 = '\0';
    pcVar2 = local_918;
    for (iVar4 = 0x40; iVar4 != 0; iVar4 = iVar4 + -1) {
      pcVar2[0] = '\0';
      pcVar2[1] = '\0';
      pcVar2[2] = '\0';
      pcVar2[3] = '\0';
      pcVar2 = pcVar2 + 4;
    }
    *pcVar2 = '\0';
    pcVar2 = local_a20;
    for (iVar4 = 0x40; iVar4 != 0; iVar4 = iVar4 + -1) {
      pcVar2[0] = '\0';
      pcVar2[1] = '\0';
      pcVar2[2] = '\0';
      pcVar2[3] = '\0';
      pcVar2 = pcVar2 + 4;
    }
    *pcVar2 = '\0';
    pcVar2 = local_810;
    for (iVar4 = 0x200; iVar4 != 0; iVar4 = iVar4 + -1) {
      pcVar2[0] = '\0';
      pcVar2[1] = '\0';
      pcVar2[2] = '\0';
      pcVar2[3] = '\0';
      pcVar2 = pcVar2 + 4;
    }
    *pcVar2 = '\0';
    BitStream::ReadBits(&local_b51,8,1);
    if (local_b51 == '\x01') {
      BitStream::ReadBits(&local_b52,8,1);
      BitStream::ReadBits(local_b50,0x10,1);
      BitStream::ReadBits(&local_b53,8,1);
      BitStream::Read(local_b28,local_b53);
      BitStream::ReadBits(&local_b53,8,1);
      BitStream::Read(local_918,local_b53);
      BitStream::ReadBits(&local_b4c,0x20,1);
      pcVar2 = local_b28;
      do {
        cVar1 = *pcVar2;
        pcVar2 = pcVar2 + 1;
      } while (cVar1 != '\0');
      if ((uint)((int)pcVar2 - (int)(local_b28 + 1)) < 0x20) {
        pcVar2 = local_918;
        do {
          cVar1 = *pcVar2;
          pcVar2 = pcVar2 + 1;
        } while (cVar1 != '\0');
        if ((uint)((int)pcVar2 - (int)(local_918 + 1)) < 0x20) {
          uVar3 = (uint)local_b50[0];
          if ((uVar3 == 0xffff) || (20000 < uVar3)) {
            uVar3 = 0xffffffff;
          }
          if (param_2 != 0) {
            CObject::SetMaterial(uVar3,local_b52,local_b28,local_918,local_b4c);
          }
        }
      }
    }
    else if (local_b51 == '\x02') {
      BitStream::ReadBits(&local_b52,8,1);
      BitStream::ReadBits(&local_b40,8,1);
      BitStream::ReadBits(&local_b53,8,1);
      BitStream::Read(local_a20,local_b53);
      BitStream::ReadBits(&local_b38,8,1);
      BitStream::ReadBits(&local_b3c,8,1);
      BitStream::ReadBits(&local_b44,0x20,1);
      BitStream::ReadBits(&local_b30,0x20,1);
      BitStream::ReadBits(&local_b34,8,1);
      uVar7 = 0;
      pcVar2 = local_810;
      uVar5 = 0x800;
      uVar6 = param_3;
      StringCompressor::Instance(pcVar2,0x800,param_3,0);
      StringCompressor::DecodeString(pcVar2,uVar5,uVar6,uVar7);
      pcVar2 = local_a20;
      do {
        cVar1 = *pcVar2;
        pcVar2 = pcVar2 + 1;
      } while (cVar1 != '\0');
      if ((uint)((int)pcVar2 - (int)(local_a20 + 1)) < 0x20) {
        pcVar2 = local_810;
        do {
          cVar1 = *pcVar2;
          pcVar2 = pcVar2 + 1;
        } while (cVar1 != '\0');
        local_b2c = (int)pcVar2 - (int)(local_810 + 1);
        if ((local_b2c != 0) && (param_2 != 0)) {
          CObject::SetMaterialText
                    (local_b52,local_810,local_b40,local_a20,local_b38,local_b3c,local_b44,local_b30
                     ,local_b34);
        }
      }
    }
  }
  return;
}

/* ---- 1001ac50 RPC::CreateObject  size=857  callers=0  [reversed] ----
 */
/* WARNING: Type propagation algorithm not settling */
/* samp-re: reversed */

void __cdecl RPC::CreateObject(RPCParameters *rpcParams)

{
  int iVar1;
  char local_16d;
  undefined4 local_16c;
  undefined4 local_168;
  uint local_164;
  uint local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined4 local_154;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined4 local_144;
  undefined4 local_140;
  uint local_13c [7];
  undefined1 local_120 [276];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1acb;
  local_c = ExceptionList;
  local_164 = 0xffff;
  local_15c = 0xffffffff;
  local_158 = 0;
  local_154 = 0;
  local_150 = 0;
  local_148 = 0;
  local_144 = 0;
  local_140 = 0;
  local_14c = 0;
  local_16c = 0xffff;
  local_168 = 0xffff;
  local_13c[4] = 0;
  local_13c[5] = 0;
  local_13c[6] = 0;
  local_13c[1] = 0;
  local_13c[2] = 0;
  local_13c[3] = 0;
  local_13c[0] = local_13c[0] & 0xffffff00;
  local_160 = local_160 & 0xffffff00;
  local_16d = '\0';
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(&local_164,0x10,1);
  BitStream::ReadBits(&local_15c,0x20,1);
  BitStream::ReadBits(&local_158,0x20,1);
  BitStream::ReadBits(&local_154,0x20,1);
  BitStream::ReadBits(&local_150,0x20,1);
  BitStream::ReadBits(&local_148,0x20,1);
  BitStream::ReadBits(&local_144,0x20,1);
  BitStream::ReadBits(&local_140,0x20,1);
  BitStream::ReadBits(&local_14c,0x20,1);
  BitStream::ReadBits(&local_16d,8,1);
  BitStream::ReadBits(&local_16c,0x10,1);
  BitStream::ReadBits(&local_168,0x10,1);
  if (((short)local_16c != -1) || ((short)local_168 != -1)) {
    BitStream::ReadBits(local_13c + 4,0x20,1);
    BitStream::ReadBits(local_13c + 5,0x20,1);
    BitStream::ReadBits(local_13c + 6,0x20,1);
    BitStream::ReadBits(local_13c + 1,0x20,1);
    BitStream::ReadBits(local_13c + 2,0x20,1);
    BitStream::ReadBits(local_13c + 3,0x20,1);
    BitStream::ReadBits(local_13c,8,1);
  }
  BitStream::ReadBits(&local_160,8,1);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14);
  CObjectPool::New(local_164,local_15c,local_158,local_154,local_150,local_148,local_144,local_140,
                   local_14c);
  if (((ushort)local_164 < 0x3e9) && (*(int *)(iVar1 + 4 + (local_164 & 0xffff) * 4) != 0)) {
    iVar1 = *(int *)(iVar1 + 0xfa4 + (local_164 & 0xffff) * 4);
  }
  else {
    iVar1 = 0;
  }
  if ((short)local_16c == -1) {
    if (((short)local_168 != -1) && (iVar1 != 0)) {
      CObject::SetAttachedObject(local_168,local_13c + 4,local_13c + 1,local_13c[0]);
    }
  }
  else if (iVar1 != 0) {
    CObject::SetAttachedVehicle(local_16c,local_13c + 4,local_13c + 1);
  }
  if ((char)local_160 != '\0') {
    util::ReadObjectMaterials(local_160,iVar1,local_120);
  }
  if ((iVar1 != 0) && (local_16d != '\0')) {
    *(undefined1 *)(iVar1 + 0x53) = 1;
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001afb0 RPC::SetObjectMaterial  size=878  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetObjectMaterial(RPCParameters *rpcParams)

{
  char cVar1;
  char *pcVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  undefined1 *puVar7;
  undefined4 uVar8;
  undefined1 local_c7b;
  undefined1 local_c7a;
  char local_c79;
  ushort local_c78 [2];
  ushort local_c74 [2];
  undefined4 local_c70;
  undefined4 local_c6c;
  undefined4 local_c68;
  undefined4 local_c64;
  undefined4 local_c60;
  undefined4 local_c5c;
  undefined4 local_c58;
  int local_c54;
  undefined1 local_c50 [280];
  char local_b38 [264];
  char local_a30 [264];
  char local_928 [264];
  char local_820 [2060];
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_100e1aeb;
  local_14 = ExceptionList;
  ExceptionList = &local_14;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  iVar5 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14);
  local_c = 0;
  BitStream::ReadBits(local_c74,0x10,1);
  if ((local_c74[0] < 0x3e9) && (*(int *)(iVar5 + 4 + (uint)local_c74[0] * 4) != 0)) {
    iVar5 = *(int *)(iVar5 + 0xfa4 + (uint)local_c74[0] * 4);
  }
  else {
    iVar5 = 0;
  }
  pcVar2 = local_a30;
  for (iVar4 = 0x40; iVar4 != 0; iVar4 = iVar4 + -1) {
    pcVar2[0] = '\0';
    pcVar2[1] = '\0';
    pcVar2[2] = '\0';
    pcVar2[3] = '\0';
    pcVar2 = pcVar2 + 4;
  }
  *pcVar2 = '\0';
  pcVar2 = local_928;
  for (iVar4 = 0x40; iVar4 != 0; iVar4 = iVar4 + -1) {
    pcVar2[0] = '\0';
    pcVar2[1] = '\0';
    pcVar2[2] = '\0';
    pcVar2[3] = '\0';
    pcVar2 = pcVar2 + 4;
  }
  *pcVar2 = '\0';
  pcVar2 = local_b38;
  for (iVar4 = 0x40; iVar4 != 0; iVar4 = iVar4 + -1) {
    pcVar2[0] = '\0';
    pcVar2[1] = '\0';
    pcVar2[2] = '\0';
    pcVar2[3] = '\0';
    pcVar2 = pcVar2 + 4;
  }
  *pcVar2 = '\0';
  pcVar2 = local_820;
  for (iVar4 = 0x200; iVar4 != 0; iVar4 = iVar4 + -1) {
    pcVar2[0] = '\0';
    pcVar2[1] = '\0';
    pcVar2[2] = '\0';
    pcVar2[3] = '\0';
    pcVar2 = pcVar2 + 4;
  }
  *pcVar2 = '\0';
  local_c7b = 0;
  local_c70 = 0;
  BitStream::ReadBits(&local_c79,8,1);
  if (local_c79 == '\x01') {
    BitStream::ReadBits(&local_c7a,8,1);
    BitStream::ReadBits(local_c78,0x10,1);
    BitStream::ReadBits(&local_c7b,8,1);
    BitStream::Read(local_a30,local_c7b);
    BitStream::ReadBits(&local_c7b,8,1);
    BitStream::Read(local_928,local_c7b);
    BitStream::ReadBits(&local_c70,0x20,1);
    pcVar2 = local_a30;
    do {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    if ((uint)((int)pcVar2 - (int)(local_a30 + 1)) < 0x20) {
      pcVar2 = local_928;
      do {
        cVar1 = *pcVar2;
        pcVar2 = pcVar2 + 1;
      } while (cVar1 != '\0');
      if ((uint)((int)pcVar2 - (int)(local_928 + 1)) < 0x20) {
        uVar3 = (uint)local_c78[0];
        if (uVar3 == 0xffff) {
          uVar3 = 0xffffffff;
        }
        if (iVar5 != 0) {
          CObject::SetMaterial(uVar3,local_c7a,local_a30,local_928,local_c70);
        }
      }
    }
  }
  else if (local_c79 == '\x02') {
    BitStream::ReadBits(&local_c7a,8,1);
    BitStream::ReadBits(&local_c58,8,1);
    BitStream::ReadBits(&local_c7b,8,1);
    BitStream::Read(local_b38,local_c7b);
    BitStream::ReadBits(&local_c60,8,1);
    BitStream::ReadBits(&local_c68,8,1);
    BitStream::ReadBits(&local_c6c,0x20,1);
    BitStream::ReadBits(&local_c64,0x20,1);
    BitStream::ReadBits(&local_c5c,8,1);
    uVar8 = 0;
    puVar7 = local_c50;
    pcVar2 = local_820;
    uVar6 = 0x800;
    StringCompressor::Instance(pcVar2,0x800,puVar7,0);
    StringCompressor::DecodeString(pcVar2,uVar6,puVar7,uVar8);
    pcVar2 = local_b38;
    do {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    if ((uint)((int)pcVar2 - (int)(local_b38 + 1)) < 0x20) {
      pcVar2 = local_820;
      do {
        cVar1 = *pcVar2;
        pcVar2 = pcVar2 + 1;
      } while (cVar1 != '\0');
      local_c54 = (int)pcVar2 - (int)(local_820 + 1);
      if ((local_c54 != 0) && (iVar5 != 0)) {
        CObject::SetMaterialText
                  (local_c7a,local_820,local_c58,local_b38,local_c60,local_c68,local_c6c,local_c64,
                   local_c5c);
      }
    }
  }
  local_c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_14;
  return;
}

/* ---- 1001b320 RPC::SetObjectPos  size=272  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetObjectPos(RPCParameters *rpcParams)

{
  int iVar1;
  ushort local_134 [2];
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined1 local_124 [280];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1b0b;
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
  BitStream::ReadBits(&local_128,0x20,1);
  BitStream::ReadBits(local_124,0x20,1);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14);
  if (((local_134[0] < 0x3e9) && (*(int *)(iVar1 + 4 + (uint)local_134[0] * 4) != 0)) &&
     (*(int *)(iVar1 + 0xfa4 + (uint)local_134[0] * 4) != 0)) {
    CEntity::Teleport(local_12c,local_130,local_128);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001b430 RPC::SetObjectRot  size=248  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetObjectRot(RPCParameters *rpcParams)

{
  int iVar1;
  ushort local_130 [2];
  undefined1 local_12c [4];
  undefined1 local_128 [4];
  undefined1 local_124 [280];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1b2b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_130,0x10,1);
  BitStream::ReadBits(local_12c,0x20,1);
  BitStream::ReadBits(local_128,0x20,1);
  BitStream::ReadBits(local_124,0x20,1);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14);
  if ((((iVar1 != 0) && (local_130[0] < 0x3e9)) &&
      (*(int *)(iVar1 + 4 + (uint)local_130[0] * 4) != 0)) &&
     (*(int *)(iVar1 + 0xfa4 + (uint)local_130[0] * 4) != 0)) {
    CObject::SetRotation(local_12c);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001b530 RPC::DestroyObject  size=235  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::DestroyObject(RPCParameters *rpcParams)

{
  int iVar1;
  int iVar2;
  uint local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1b4b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_124,0x10,1);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14);
  iVar2 = *(int *)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) + 0x2f3a);
  if ((((ushort)local_124[0] < 0x3e9) && (*(int *)(iVar1 + 4 + (local_124[0] & 0xffff) * 4) != 0))
     && (iVar1 = *(int *)(iVar1 + 0xfa4 + (local_124[0] & 0xffff) * 4), iVar1 != 0)) {
    if ((iVar2 != 0) && (*(int *)(iVar2 + 0x2da) == iVar1)) {
      *(undefined4 *)(iVar2 + 0x2da) = 0;
      *(undefined4 *)(iVar2 + 0x2e2) = 0;
    }
    CObjectPool::Delete(local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001b620 RPC::CreateExplosion  size=258  callers=0  [reversed] ----
 * strings: 'H\tfffii'
 */
/* samp-re: reversed */

void __cdecl RPC::CreateExplosion(RPCParameters *rpcParams)

{
  float local_134;
  float local_130;
  undefined4 local_12c;
  float local_128;
  float local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1b6b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(&local_128,0x20,1);
  BitStream::ReadBits(&local_130,0x20,1);
  BitStream::ReadBits(&local_134,0x20,1);
  BitStream::ReadBits(&local_12c,0x20,1);
  BitStream::ReadBits(local_124,0x20,1);
  game::ScriptCommand("H\tfffii",(double)local_128,(double)local_130,(double)local_134,local_12c,
                      (double)local_124[0]);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001b730 RPC::ShowPlayerNameTagForPlayer  size=219  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::ShowPlayerNameTagForPlayer(RPCParameters *rpcParams)

{
  int *piVar1;
  int iVar2;
  char local_125;
  ushort local_124 [140];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1b8b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_124,0x10,1);
  BitStream::ReadBits(&local_125,8,1);
  iVar2 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
  if ((local_124[0] < 0x3ec) && (*(int *)(iVar2 + 0xfb4 + (uint)local_124[0] * 4) != 0)) {
    piVar1 = *(int **)(iVar2 + 4 + (uint)local_124[0] * 4);
    if (piVar1 == (int *)0x0) {
      iVar2 = 0;
    }
    else {
      iVar2 = *piVar1;
    }
    *(uint *)(iVar2 + 0x10) = (uint)(local_125 != '\0');
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001b810 RPC::MoveObject  size=427  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::MoveObject(RPCParameters *rpcParams)

{
  int iVar1;
  ushort local_14c [2];
  undefined4 local_148;
  undefined4 local_144;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined1 local_12c [4];
  undefined1 local_128 [4];
  undefined1 local_124 [280];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1bab;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_14c,0x10,1);
  BitStream::ReadBits(local_12c,0x20,1);
  BitStream::ReadBits(local_124,0x20,1);
  BitStream::ReadBits(local_128,0x20,1);
  BitStream::ReadBits(&local_140,0x20,1);
  BitStream::ReadBits(&local_144,0x20,1);
  BitStream::ReadBits(&local_148,0x20,1);
  BitStream::ReadBits(&local_130,0x20,1);
  BitStream::ReadBits(&local_13c,0x20,1);
  BitStream::ReadBits(&local_138,0x20,1);
  BitStream::ReadBits(&local_134,0x20,1);
  if ((((g_pObjEditA == 0) || (*(int *)(g_pObjEditA + 0x80) == 0)) ||
      (*(ushort *)(g_pObjEditA + 0x88) != local_14c[0])) &&
     (((iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14), local_14c[0] < 0x3e9 &&
       (*(int *)(iVar1 + 4 + (uint)local_14c[0] * 4) != 0)) &&
      (*(int *)(iVar1 + 0xfa4 + (uint)local_14c[0] * 4) != 0)))) {
    CObject::MoveTo(local_140,local_144,local_148,local_130,local_13c,local_138,local_134);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001b9c0 RPC::StopObject  size=185  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::StopObject(RPCParameters *rpcParams)

{
  int iVar1;
  ushort local_124 [140];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1bcb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_124,0x10,1);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14);
  if (((local_124[0] < 0x3e9) && (*(int *)(iVar1 + 4 + (uint)local_124[0] * 4) != 0)) &&
     (*(int *)(iVar1 + 0xfa4 + (uint)local_124[0] * 4) != 0)) {
    CObject::StopMoving();
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001ba80 RPC::Unk169  size=184  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::Unk169(RPCParameters *rpcParams)

{
  int iVar1;
  ushort local_124 [140];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1beb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_124,0x10,1);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14);
  if (((local_124[0] < 0x3e9) && (*(int *)(iVar1 + 4 + (uint)local_124[0] * 4) != 0)) &&
     (iVar1 = *(int *)(iVar1 + 0xfa4 + (uint)local_124[0] * 4), iVar1 != 0)) {
    *(undefined1 *)(iVar1 + 0x53) = 1;
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001bb40 RPC::SetNumberPlate  size=281  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetNumberPlate(RPCParameters *rpcParams)

{
  int iVar1;
  byte local_149;
  ushort local_148 [2];
  undefined4 local_144;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined1 local_124;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1c0b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_144 = 0;
  local_140 = 0;
  local_13c = 0;
  local_138 = 0;
  local_134 = 0;
  local_130 = 0;
  local_12c = 0;
  local_128 = 0;
  local_4 = 0;
  local_149 = 0;
  local_124 = 0;
  BitStream::ReadBits(local_148,0x10,1);
  BitStream::ReadBits(&local_149,8,1);
  if (local_149 < 0x21) {
    BitStream::Read(&local_144,local_149);
    iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
    if (((iVar1 != 0) && (local_148[0] < 2000)) &&
       (*(int *)(iVar1 + 0x3074 + (uint)local_148[0] * 4) != 0)) {
      CVehicle::SetNumberPlate(&local_144);
    }
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001bc60 RPC::TogglePlayerSpectating  size=165  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::TogglePlayerSpectating(RPCParameters *rpcParams)

{
  int iVar1;
  int local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1c2b;
  local_c = ExceptionList;
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_124,0x20,1);
  CLocalPlayer::SetSpectating(*(CLocalPlayer **)(iVar1 + 0x2f3a),local_124[0]);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001bd10 RPC::PlayerSpectatePlayer  size=213  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::PlayerSpectatePlayer(RPCParameters *rpcParams)

{
  char local_125;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1c4b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_124,0x10,1);
  BitStream::ReadBits(&local_125,8,1);
  if (local_125 == '\x02') {
    local_125 = '\x0f';
  }
  else if (local_125 == '\x03') {
    local_125 = '\x0e';
  }
  else {
    local_125 = '\x04';
  }
  *(char *)(*(int *)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) + 0x2f3a) + 0x30e) = local_125;
  CLocalPlayer::SpectatePlayer(local_124[0]);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001bdf0 RPC::PlayerSpectateVehicle  size=213  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::PlayerSpectateVehicle(RPCParameters *rpcParams)

{
  char local_125;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1c6b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_124,0x10,1);
  BitStream::ReadBits(&local_125,8,1);
  if (local_125 == '\x02') {
    local_125 = '\x0f';
  }
  else if (local_125 == '\x03') {
    local_125 = '\x0e';
  }
  else {
    local_125 = '\x03';
  }
  *(char *)(*(int *)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) + 0x2f3a) + 0x30e) = local_125;
  CLocalPlayer::SpectateVehicle(local_124[0]);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001bed0 RPC::RemoveVehicleComponent  size=214  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::RemoveVehicleComponent(RPCParameters *rpcParams)

{
  int iVar1;
  ushort local_128 [2];
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1c8b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  local_4 = 0;
  if (iVar1 != 0) {
    BitStream::ReadBits(local_128,0x10,1);
    BitStream::ReadBits(local_124,0x10,1);
    if ((local_128[0] < 2000) && (*(int *)(iVar1 + 0x3074 + (uint)local_128[0] * 4) != 0)) {
      CVehicle::RemoveComponent(local_124[0]);
    }
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001bfb0 RPC::AttachObjectToPlayer  size=441  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::AttachObjectToPlayer(RPCParameters *rpcParams)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  ushort local_150;
  ushort local_14c;
  float local_148;
  float local_144;
  float local_140;
  float local_13c;
  float local_138;
  float local_134;
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_100e1cab;
  local_14 = ExceptionList;
  ExceptionList = &local_14;
  BitStream::BitStream_data_();
  local_c = 0;
  BitStream::ReadBits();
  BitStream::ReadBits();
  BitStream::ReadBits();
  BitStream::ReadBits();
  BitStream::ReadBits();
  BitStream::ReadBits();
  BitStream::ReadBits();
  BitStream::ReadBits();
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14);
  if (((local_150 < 0x3e9) && (*(int *)(iVar1 + 4 + (uint)local_150 * 4) != 0)) &&
     (iVar1 = *(int *)(iVar1 + 0xfa4 + (uint)local_150 * 4), iVar1 != 0)) {
    iVar2 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
    if (local_14c == *(ushort *)(iVar2 + 0x2f1c)) {
      piVar3 = *(int **)(iVar2 + 0x2f3a);
    }
    else if (((0x3ec < local_14c) ||
             (piVar3 = *(int **)(iVar2 + 4 + (uint)local_14c * 4), piVar3 == (int *)0x0)) ||
            (piVar3 = (int *)*piVar3, piVar3 == (int *)0x0)) goto LAB_1001c142;
    game::ScriptCommand(&DAT_100e61f8,*(undefined4 *)(iVar1 + 0x44),*(undefined4 *)(*piVar3 + 0x44),
                        (double)local_138,(double)local_140,(double)local_144,(double)local_148,
                        (double)local_134,(double)local_13c);
  }
LAB_1001c142:
  local_c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_14;
  return;
}

/* ---- 1001c170 RPC::InitMenu  size=701  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::InitMenu(RPCParameters *rpcParams)

{
  int iVar1;
  byte bVar2;
  undefined1 *puVar3;
  int iVar4;
  byte local_19d;
  uint local_19c;
  int local_198;
  uint local_194;
  undefined4 local_190;
  undefined4 local_18c;
  undefined4 local_188;
  undefined4 local_184;
  undefined1 local_180 [308];
  undefined1 local_4c [4];
  undefined1 local_48 [60];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1ccb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  if (g_pNetGame != 0) {
    iVar1 = **(int **)(g_pNetGame + 0x3de);
    local_190 = 0;
    BitStream::ReadBits(&local_194,8,1);
    BitStream::ReadBits(&local_198,0x20,1);
    BitStream::Read(local_180,0x20);
    BitStream::ReadBits(&local_184,0x20,1);
    BitStream::ReadBits(&local_188,0x20,1);
    BitStream::ReadBits(&local_18c,0x20,1);
    if (local_198 != 0) {
      BitStream::ReadBits(&local_190,0x20,1);
    }
    BitStream::ReadBits(local_4c,0x20,1);
    puVar3 = local_48;
    iVar4 = 0xc;
    do {
      BitStream::ReadBits(puVar3,0x20,1);
      puVar3 = puVar3 + 4;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
    if (((byte)local_194 < 0x81) && (*(int *)(iVar1 + 0x200 + (local_194 & 0xff) * 4) != 0)) {
      CMenuPool::Delete(local_194);
    }
    iVar1 = CMenuPool::New(local_194,local_180,local_184,local_188,(char)local_198 + '\x01',
                           local_18c,local_190,local_4c);
    if (iVar1 != 0) {
      BitStream::Read(local_180,0x20);
      CMenu::SetColumnHeader(0,local_180);
      BitStream::ReadBits(&local_19d,8,1);
      bVar2 = 0;
      local_19c = local_19c & 0xffffff00;
      if (local_19d != 0) {
        do {
          BitStream::Read(local_180,0x20);
          CMenu::SetItem(0,local_19c,local_180);
          bVar2 = bVar2 + 1;
          local_19c = CONCAT31(local_19c._1_3_,bVar2);
        } while (bVar2 < local_19d);
      }
      if (local_198 != 0) {
        BitStream::Read(local_180,0x20);
        CMenu::SetColumnHeader(1,local_180);
        BitStream::ReadBits(&local_19d,8,1);
        bVar2 = 0;
        local_19c = local_19c & 0xffffff00;
        if (local_19d != 0) {
          do {
            BitStream::Read(local_180,0x20);
            CMenu::SetItem(1,local_19c,local_180);
            bVar2 = bVar2 + 1;
            local_19c = CONCAT31(local_19c._1_3_,bVar2);
          } while (bVar2 < local_19d);
        }
      }
    }
    local_4 = 0xffffffff;
    BitStream::~BitStream();
    ExceptionList = local_c;
    return;
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001c430 RPC::ShowMenu  size=164  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::ShowMenu(RPCParameters *rpcParams)

{
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1ceb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  if (g_pNetGame != 0) {
    BitStream::ReadBits(local_124,8,1);
    CMenuPool::ShowMenu(local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001c4e0 RPC::HideMenu  size=164  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::HideMenu(RPCParameters *rpcParams)

{
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1d0b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  if (g_pNetGame != 0) {
    BitStream::ReadBits(local_124,8,1);
    CMenuPool::HideMenu(local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001c590 RPC::SetPlayerWantedLevel  size=156  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetPlayerWantedLevel(RPCParameters *rpcParams)

{
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1d2b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  if (g_pGame != 0) {
    BitStream::ReadBits(local_124,8,1);
    CGame::Unk_100A0CF0(local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001c630 RPC::ShowTextDraw  size=297  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::ShowTextDraw(RPCParameters *rpcParams)

{
  uint local_488;
  undefined4 local_484;
  undefined1 local_480 [340];
  undefined1 local_32c [800];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1d4b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_488 = 0;
  local_4 = 0;
  if (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0x20) != 0) {
    BitStream::ReadBits(&local_484,0x10,1);
    BitStream::Read(local_480,0x3f);
    BitStream::ReadBits(&local_488,0x10,1);
    if ((ushort)local_488 < 800) {
      BitStream::Read(local_32c,local_488 & 0xffff);
      local_32c[local_488 & 0xffff] = 0;
      CTextDrawPool::New(local_484,local_480,local_32c);
    }
    else if (g_pChat != 0) {
      CChat::AddDebugMessage(g_pChat,"Warning: ignoring large TextDraw size=%u",local_488 & 0xffff);
    }
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001c760 RPC::HideTextDraw  size=164  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::HideTextDraw(RPCParameters *rpcParams)

{
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1d6b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  if (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0x20) != 0) {
    BitStream::ReadBits(local_124,0x10,1);
    CTextDrawPool::Delete(local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001c810 RPC::TextDrawSetString  size=268  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::TextDrawSetString(RPCParameters *rpcParams)

{
  int iVar1;
  uint local_448;
  ushort local_444 [140];
  undefined1 local_32c [800];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1d8b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_448 = 0;
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0x20);
  local_4 = 0;
  if (iVar1 != 0) {
    BitStream::ReadBits(local_444,0x10,1);
    BitStream::ReadBits(&local_448,0x10,1);
    if ((ushort)local_448 < 0x321) {
      BitStream::Read(local_32c,local_448 & 0xffff);
      local_32c[local_448 & 0xffff] = 0;
      if (((local_444[0] < 0x900) && (*(int *)(iVar1 + (uint)local_444[0] * 4) != 0)) &&
         (*(int *)(iVar1 + 0x2400 + (uint)local_444[0] * 4) != 0)) {
        CTextDraw::SetText(local_32c);
      }
    }
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001c920 RPC::GangZoneCreate  size=283  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::GangZoneCreate(RPCParameters *rpcParams)

{
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1dab;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  if (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0x18) != 0) {
    BitStream::ReadBits(&local_128,0x10,1);
    BitStream::ReadBits(&local_130,0x20,1);
    BitStream::ReadBits(&local_138,0x20,1);
    BitStream::ReadBits(&local_12c,0x20,1);
    BitStream::ReadBits(local_124,0x20,1);
    BitStream::ReadBits(&local_134,0x20,1);
    CGangZonePool::New(local_128,local_130,local_138,local_12c,local_124[0],local_134);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001ca40 RPC::GangZoneDestroy  size=164  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::GangZoneDestroy(RPCParameters *rpcParams)

{
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1dcb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  if (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0x18) != 0) {
    BitStream::ReadBits(local_124,0x10,1);
    CGangZonePool::Delete(local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001caf0 RPC::GangZoneFlash  size=187  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::GangZoneFlash(RPCParameters *rpcParams)

{
  undefined4 local_128;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1deb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  if (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0x18) != 0) {
    BitStream::ReadBits(&local_128,0x10,1);
    BitStream::ReadBits(local_124,0x20,1);
    CGangZonePool::Flash(local_128,local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001cbb0 RPC::GangZoneStopFlash  size=164  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::GangZoneStopFlash(RPCParameters *rpcParams)

{
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1e0b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  if (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0x18) != 0) {
    BitStream::ReadBits(local_124,0x10,1);
    CGangZonePool::StopFlash(local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001cc60 RPC::PlayAudioStream  size=353  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::PlayAudioStream(RPCParameters *rpcParams)

{
  int iVar1;
  undefined4 *puVar2;
  undefined1 local_24d;
  undefined4 local_24c;
  undefined4 local_248;
  undefined4 local_244;
  undefined4 local_240;
  uint local_23c [71];
  undefined4 local_120 [67];
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_100e1e2b;
  local_14 = ExceptionList;
  ExceptionList = &local_14;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  puVar2 = local_120;
  for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined1 *)puVar2 = 0;
  local_c = 0;
  local_24d = 0;
  local_248 = 0;
  local_244 = 0;
  local_240 = 0;
  local_24c = 0;
  local_23c[0] = local_23c[0] & 0xffffff00;
  BitStream::ReadBits(&local_24d,8,1);
  BitStream::Read(local_120,local_24d);
  BitStream::ReadBits(&local_248,0x20,1);
  BitStream::ReadBits(&local_244,0x20,1);
  BitStream::ReadBits(&local_240,0x20,1);
  BitStream::ReadBits(&local_24c,0x20,1);
  BitStream::ReadBits(local_23c,8,1);
  if (g_pAudioStream != 0) {
    CAudioStream::Play(local_120,local_248,local_244,local_240,local_24c,local_23c[0]);
  }
  local_c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_14;
  return;
}

/* ---- 1001cdd0 RPC::RemoveBuildingForPlayer  size=276  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::RemoveBuildingForPlayer(RPCParameters *rpcParams)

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
  puStack_8 = &LAB_100e1e4b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  local_128 = 0;
  local_130 = 0;
  local_134 = 0;
  local_12c = 0;
  local_124[0] = 0;
  BitStream::ReadBits(&local_128,0x20,1);
  BitStream::ReadBits(&local_130,0x20,1);
  BitStream::ReadBits(&local_134,0x20,1);
  BitStream::ReadBits(&local_12c,0x20,1);
  BitStream::ReadBits(local_124,0x20,1);
  game::RemoveBuilding(local_128,local_130,local_134,local_12c,local_124[0]);
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001cef0 RPC::SelectTextDraw  size=247  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SelectTextDraw(RPCParameters *rpcParams)

{
  char local_125;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1e6b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  local_125 = '\0';
  local_124[0] = 0;
  BitStream::ReadBit(&local_125);
  BitStream::ReadBits(local_124,0x20,1);
  if ((g_pObjectSelection != (int *)0x0) && (*g_pObjectSelection != 0)) {
    CObjectSelection::Enable(0);
  }
  if ((g_pObjEditA != 0) && (*(int *)(g_pObjEditA + 0x80) != 0)) {
    CObjectEdit::Stop(0);
  }
  if (local_125 == '\0') {
    if (g_pTextDrawSelection != 0) {
      CTextDrawSelection::Disable();
    }
  }
  else if (g_pTextDrawSelection != 0) {
    CTextDrawSelection::Enable(local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001cff0 RPC::ApplyActorAnimation  size=477  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::ApplyActorAnimation(RPCParameters *rpcParams)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  byte local_342;
  byte local_341;
  undefined1 local_340;
  undefined1 local_33f;
  undefined1 local_33e;
  undefined1 local_33d;
  ushort local_33c [2];
  undefined4 local_338;
  undefined4 local_334 [71];
  undefined4 local_218 [64];
  undefined4 local_118 [65];
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_100e1e8b;
  local_14 = ExceptionList;
  ExceptionList = &local_14;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 4);
  local_c = 0;
  if (iVar1 != 0) {
    puVar3 = local_218;
    for (iVar2 = 0x40; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar3 = 0;
      puVar3 = puVar3 + 1;
    }
    puVar3 = local_118;
    for (iVar2 = 0x40; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar3 = 0;
      puVar3 = puVar3 + 1;
    }
    BitStream::ReadBits(local_33c,0x10,1);
    BitStream::ReadBits(&local_342,8,1);
    BitStream::Read(local_218,local_342);
    BitStream::ReadBits(&local_341,8,1);
    BitStream::Read(local_118,local_341);
    BitStream::ReadBits(local_334,0x20,1);
    BitStream::ReadBit(&local_340);
    BitStream::ReadBit(&local_33f);
    BitStream::ReadBit(&local_33d);
    BitStream::ReadBit(&local_33e);
    BitStream::ReadBits(&local_338,0x20,1);
    *(undefined1 *)((int)local_218 + (uint)local_342) = 0;
    *(undefined1 *)((int)local_118 + (uint)local_341) = 0;
    if (((local_33c[0] < 1000) && (*(int *)(iVar1 + 0xfa4 + (uint)local_33c[0] * 4) != 0)) &&
       (*(int *)(iVar1 + 4 + (uint)local_33c[0] * 4) != 0)) {
      CActorPed::ApplyAnimation
                (local_118,local_218,local_334[0],local_340,local_33f,local_33d,local_33e,local_338)
      ;
    }
  }
  local_c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_14;
  return;
}

/* ---- 1001d1d0 RPC::ClearActorAnimation  size=189  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::ClearActorAnimation(RPCParameters *rpcParams)

{
  int iVar1;
  ushort local_124 [140];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1eab;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_124,0x10,1);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 4);
  if ((((iVar1 != 0) && (local_124[0] < 1000)) &&
      (*(int *)(iVar1 + 0xfa4 + (uint)local_124[0] * 4) != 0)) &&
     (*(int *)(iVar1 + 4 + (uint)local_124[0] * 4) != 0)) {
    CActorPed::ClearAnimations();
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001d290 RPC::SetActorFacingAngle  size=212  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetActorFacingAngle(RPCParameters *rpcParams)

{
  int iVar1;
  ushort local_128 [2];
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1ecb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_128,0x10,1);
  BitStream::ReadBits(local_124,0x20,1);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 4);
  if ((((iVar1 != 0) && (local_128[0] < 1000)) &&
      (*(int *)(iVar1 + 0xfa4 + (uint)local_128[0] * 4) != 0)) &&
     (*(int *)(iVar1 + 4 + (uint)local_128[0] * 4) != 0)) {
    CActorPed::SetFacingAngle(local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001d370 RPC::SetActorPos  size=258  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetActorPos(RPCParameters *rpcParams)

{
  int iVar1;
  ushort local_130 [2];
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1eeb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_130,0x10,1);
  BitStream::ReadBits(&local_12c,0x20,1);
  BitStream::ReadBits(&local_128,0x20,1);
  BitStream::ReadBits(local_124,0x20,1);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 4);
  if ((((iVar1 != 0) && (local_130[0] < 1000)) &&
      (*(int *)(iVar1 + 0xfa4 + (uint)local_130[0] * 4) != 0)) &&
     (*(int *)(iVar1 + 4 + (uint)local_130[0] * 4) != 0)) {
    CEntity::Teleport(local_12c,local_128,local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001d480 RPC::SetActorHealth  size=212  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetActorHealth(RPCParameters *rpcParams)

{
  int iVar1;
  ushort local_128 [2];
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1f0b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  BitStream::ReadBits(local_128,0x10,1);
  BitStream::ReadBits(local_124,0x20,1);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 4);
  if ((((iVar1 != 0) && (local_128[0] < 1000)) &&
      (*(int *)(iVar1 + 0xfa4 + (uint)local_128[0] * 4) != 0)) &&
     (*(int *)(iVar1 + 4 + (uint)local_128[0] * 4) != 0)) {
    CActorPed::SetHealth(local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001d560 RPC::Unk48  size=174  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::Unk48(RPCParameters *rpcParams)

{
  int iVar1;
  int local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1f2b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  local_4 = 0;
  local_124[0] = 0;
  BitStream::ReadBits(local_124,0x20,1);
  iVar1 = g_pDownloader;
  if ((g_pDownloader != 0) && (*(int *)(g_pDownloader + 0x217) != local_124[0])) {
    *(int *)(g_pDownloader + 0x217) = local_124[0];
    *(undefined1 *)(iVar1 + 0x221) = 0;
    *(undefined1 *)(iVar1 + 0x220) = 0;
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001d610 RPC::DeathMessage  size=510  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::DeathMessage(RPCParameters *rpcParams)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  ushort uVar5;
  int local_130;
  uint local_12c;
  uint local_128;
  undefined4 local_124 [70];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1f4b;
  local_c = ExceptionList;
  iVar4 = 0;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
  local_4 = 0;
  BitStream::ReadBits(&local_128,0x10,1);
  BitStream::ReadBits(&local_12c,0x10,1);
  BitStream::ReadBits(local_124,8,1);
  if ((short)local_12c == -1) {
    local_4 = 0xffffffff;
    BitStream::~BitStream();
    ExceptionList = local_c;
    return;
  }
  uVar5 = (ushort)local_128;
  if (uVar5 != 0xffff) {
    if (*(ushort *)(iVar1 + 0x2f1c) == uVar5) {
      if (*(uint *)(iVar1 + 0x2f36) < 0x10) {
        local_130 = iVar1 + 0x2f22;
      }
      else {
        local_130 = *(int *)(iVar1 + 0x2f22);
      }
      uVar2 = CLocalPlayer::GetColorAsARGB();
      goto LAB_1001d755;
    }
    if ((uVar5 < 0x3ec) && (*(int *)(iVar1 + 0xfb4 + (local_128 & 0xffff) * 4) != 0)) {
      local_130 = CPlayerPool::GetPlayerName(local_128);
      CPlayerPool::GetAt(local_128);
      uVar2 = CRemotePlayer::GetColorAsARGB();
      goto LAB_1001d755;
    }
  }
  local_130 = 0;
  uVar2 = 0;
LAB_1001d755:
  if (*(ushort *)(iVar1 + 0x2f1c) == (ushort)local_12c) {
    if (*(uint *)(iVar1 + 0x2f36) < 0x10) {
      iVar4 = iVar1 + 0x2f22;
      uVar3 = CLocalPlayer::GetColorAsARGB();
    }
    else {
      iVar4 = *(int *)(iVar1 + 0x2f22);
      uVar3 = CLocalPlayer::GetColorAsARGB();
    }
  }
  else if (((ushort)local_12c < 0x3ec) && (*(int *)(iVar1 + 0xfb4 + (local_12c & 0xffff) * 4) != 0))
  {
    iVar4 = CPlayerPool::GetPlayerName(local_12c);
    if (*(int *)(iVar1 + 4 + (local_12c & 0xffff) * 4) == 0) {
      uVar3 = CRemotePlayer::GetColorAsARGB();
    }
    else {
      uVar3 = CRemotePlayer::GetColorAsARGB();
    }
  }
  else {
    uVar3 = 0;
  }
  if (g_pDeathWindow != 0) {
    cmd::DeathWindowAdd(local_130,iVar4,uVar2,uVar3,local_124[0]);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001d880 RPC::SetPlayerName  size=337  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void __cdecl RPC::SetPlayerName(RPCParameters *rpcParams)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  byte local_142;
  char local_141;
  ushort local_140 [2];
  char local_13c [304];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1f6b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream_data_
            (rpcParams->input,
             ((int)(rpcParams->numberOfBitsOfData +
                   ((int)rpcParams->numberOfBitsOfData >> 0x1f & 7U)) >> 3) + 1,0);
  iVar2 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
  local_4 = 0;
  BitStream::ReadBits(local_140,0x10,1);
  BitStream::ReadBits(&local_142,8,1);
  if (local_142 < 0x19) {
    BitStream::Read(local_13c,local_142);
    BitStream::ReadBits(&local_141,8,1);
    local_13c[local_142] = '\0';
    if (((local_141 == '\x01') && (local_140[0] < 0x3ed)) &&
       (*(int *)(iVar2 + 4 + (uint)local_140[0] * 4) != 0)) {
      pcVar3 = local_13c;
      do {
        cVar1 = *pcVar3;
        pcVar3 = pcVar3 + 1;
      } while (cVar1 != '\0');
      std::string::assign(local_13c,(int)pcVar3 - (int)(local_13c + 1));
    }
    if (*(ushort *)(iVar2 + 0x2f1c) == local_140[0]) {
      pcVar3 = local_13c;
      do {
        cVar1 = *pcVar3;
        pcVar3 = pcVar3 + 1;
      } while (cVar1 != '\0');
      std::string::assign(local_13c,(int)pcVar3 - (int)(local_13c + 1));
    }
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 1001d9e0 RakNet::RegisterScriptRPCs  size=1622  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall RakNet::RegisterScriptRPCs(undefined4 param_1,int *param_2)

{
  (**(code **)(*param_2 + 0x58))(&DAT_100e63b8,RPC::DisableVehicleCollisions);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6350,RPC::SetPlayerMapIcon);
  (**(code **)(*param_2 + 0x58))(&DAT_100e634c,RPC::RemovePlayerMapIcon);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6348,RPC::SetPlayerAmmo);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6344,RPC::SetGravity);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6340,RPC::SetVehicleHealth);
  (**(code **)(*param_2 + 0x58))(&DAT_100e633c,RPC::AttachTrailerToVehicle);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6338,RPC::DetachTrailerFromVehicle);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6334,RPC::CreateObject);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6330,RPC::SetObjectPos);
  (**(code **)(*param_2 + 0x58))(&DAT_100e632c,RPC::SetObjectRot);
  (**(code **)(*param_2 + 0x58))(&DAT_100e5624,RPC::DestroyObject);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6328,RPC::CreateExplosion);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6324,RPC::ShowPlayerNameTagForPlayer);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6320,RPC::MoveObject);
  (**(code **)(*param_2 + 0x58))(&DAT_100e631c,RPC::StopObject);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6318,RPC::SetNumberPlate);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6314,RPC::TogglePlayerSpectating);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6310,RPC::Unk125);
  (**(code **)(*param_2 + 0x58))(&DAT_100e630c,RPC::PlayerSpectatePlayer);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6308,RPC::PlayerSpectateVehicle);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6304,RPC::RemoveVehicleComponent);
  (**(code **)(*param_2 + 0x58))(&DAT_100e63b4,RPC::ForceClassSelection);
  (**(code **)(*param_2 + 0x58))(&DAT_100e63b0,RPC::AttachObjectToPlayer);
  (**(code **)(*param_2 + 0x58))(&DAT_100e63ac,RPC::InitMenu);
  (**(code **)(*param_2 + 0x58))(&DAT_100e63a8,RPC::ShowMenu);
  (**(code **)(*param_2 + 0x58))(&DAT_100e63a4,RPC::HideMenu);
  (**(code **)(*param_2 + 0x58))(&DAT_100e63a0,RPC::SetPlayerWantedLevel);
  (**(code **)(*param_2 + 0x58))(&DAT_100e639c,RPC::ShowTextDraw);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6398,RPC::HideTextDraw);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6394,RPC::TextDrawSetString);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6390,RPC::GangZoneCreate);
  (**(code **)(*param_2 + 0x58))(&DAT_100e638c,RPC::GangZoneDestroy);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6388,RPC::GangZoneFlash);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6384,RPC::GangZoneStopFlash);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6380,RPC::ApplyAnimation);
  (**(code **)(*param_2 + 0x58))(&DAT_100e637c,RPC::ClearAnimations);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6378,RPC::SetPlayerSpecialAction);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6374,RPC::EnableStuntBonus);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6370,RPC::SetPlayerFightingStyle);
  (**(code **)(*param_2 + 0x58))(&DAT_100e636c,RPC::SetPlayerVelocity);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6368,RPC::SetVehicleVelocity);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6364,RPC::ToggleWidescreen);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6360,RPC::Unk98);
  (**(code **)(*param_2 + 0x58))(&DAT_100e635c,RPC::Unk92);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6358,RPC::Unk150);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6354,RPC::PlayCrimeReport);
  (**(code **)(*param_2 + 0x58))(&DAT_100e62e4,RPC::SetSpawnInfo);
  (**(code **)(*param_2 + 0x58))(&DAT_100e62e0,RPC::SetPlayerTeam);
  (**(code **)(*param_2 + 0x58))(&DAT_100e62d8,RPC::SetPlayerSkin);
  (**(code **)(*param_2 + 0x58))(&DAT_100e62dc,RPC::SetPlayerName);
  (**(code **)(*param_2 + 0x58))(&DAT_100e62d4,RPC::SetPlayerPos);
  (**(code **)(*param_2 + 0x58))(&DAT_100e62d0,RPC::SetPlayerPosFindZ);
  (**(code **)(*param_2 + 0x58))(&DAT_100e62cc,RPC::SetPlayerHealth);
  (**(code **)(*param_2 + 0x58))(&DAT_100e62c8,RPC::PutPlayerInVehicle);
  (**(code **)(*param_2 + 0x58))(&DAT_100e62c4,RPC::RemovePlayerFromVehicle);
  (**(code **)(*param_2 + 0x58))(&DAT_100e62c0,RPC::SetPlayerColor);
  (**(code **)(*param_2 + 0x58))(&DAT_100e62bc,RPC::DisplayGameText);
  (**(code **)(*param_2 + 0x58))(&DAT_100e62b8,RPC::SetPlayerInterior);
  (**(code **)(*param_2 + 0x58))(&DAT_100e62b4,RPC::SetCameraPos);
  (**(code **)(*param_2 + 0x58))(&DAT_100e62b0,RPC::SetCameraLookAt);
  (**(code **)(*param_2 + 0x58))(&DAT_100e62ac,RPC::SetVehiclePos);
  (**(code **)(*param_2 + 0x58))(&DAT_100e62a8,RPC::SetVehicleZAngle);
  (**(code **)(*param_2 + 0x58))(&DAT_100e62a4,RPC::SetVehicleParamsForPlayer);
  (**(code **)(*param_2 + 0x58))(&DAT_100e62a0,RPC::SetCameraBehindPlayer);
  (**(code **)(*param_2 + 0x58))(&DAT_100e629c,RPC::TogglePlayerControllable);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6298,RPC::PlaySound);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6294,RPC::SetPlayerWorldBounds);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6290,RPC::GivePlayerMoney);
  (**(code **)(*param_2 + 0x58))(&DAT_100e628c,RPC::SetPlayerFacingAngle);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6288,RPC::ResetPlayerMoney);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6284,RPC::ResetPlayerWeapons);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6280,RPC::GivePlayerWeapon);
  (**(code **)(*param_2 + 0x58))(&DAT_100e627c,RPC::Unk64);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6278,RPC::LinkVehicleToInterior);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6430,RPC::SetPlayerArmour);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6274,RPC::DeathMessage);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6300,RPC::SetPlayerShopName);
  (**(code **)(*param_2 + 0x58))(&DAT_100e62fc,RPC::SetPlayerDrunkLevel);
  (**(code **)(*param_2 + 0x58))(&DAT_100e62f8,RPC::SetPlayerArmedWeapon);
  (**(code **)(*param_2 + 0x58))(&DAT_100e62f4,RPC::SetPlayerAttachedObject);
  (**(code **)(*param_2 + 0x58))(&DAT_100e62f0,RPC::PlayAudioStream);
  (**(code **)(*param_2 + 0x58))(&DAT_100e62ec,RPC::StopAudioStream);
  (**(code **)(*param_2 + 0x58))(&DAT_100e62e8,RPC::RemoveBuildingForPlayer);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6270,RPC::AttachCameraToObject);
  (**(code **)(*param_2 + 0x58))(&DAT_100e626c,RPC::InterpolateCamera);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6268,RPC::SelectTextDraw);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6264,RPC::SetObjectMaterial);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6260,RPC::Unk169);
  (**(code **)(*param_2 + 0x58))(&DAT_100e625c,RPC::ApplyActorAnimation);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6258,RPC::ClearActorAnimation);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6254,RPC::SetActorFacingAngle);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6250,RPC::SetActorPos);
  (**(code **)(*param_2 + 0x58))(&DAT_100e624c,RPC::SetActorHealth);
  (**(code **)(*param_2 + 0x58))(&DAT_100e6248,RPC::Unk48);
  return;
}

