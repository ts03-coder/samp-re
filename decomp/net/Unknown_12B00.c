/*
 * Module: net/Unknown_12B00 (own)
 * Range: 0x10012B00-0x10016800
 * Notes: "Sphere1", "FollowPedSA", "CARRY"; purpose unknown
 * Functions: 60
 */

/* ---- 10012b20 CObjectPool::FindAlongRay  size=467  callers=2  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 CObjectPool::FindAlongRay(float param_1,undefined4 *param_2,undefined4 *param_3)

{
  int iVar1;
  undefined4 *puVar2;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int *in_ECX;
  int *piVar7;
  float10 fVar8;
  int local_3c;
  undefined1 local_34 [12];
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  puVar2 = param_2;
  _g_10118A1C = *param_2;
  _DAT_10118a20 = param_2[1];
  _DAT_10118a24 = param_2[2];
  _g_10118A08 = *param_3;
  _DAT_10118a0c = param_3[1];
  _DAT_10118a10 = param_3[2];
  local_8 = 0x3e800000;
  _DAT_10118a28 = 0x3e800000;
  _DAT_10118a2c = local_4;
  local_1c = 0x3e800000;
  _DAT_10118a14 = 0x3e800000;
  _DAT_10118a18 = local_18;
  uVar4 = 0xffff;
  local_3c = 0xffff;
  param_2 = (undefined4 *)0x0;
  if (-1 < *in_ECX) {
    piVar7 = in_ECX + 0x3e9;
    local_28 = _g_10118A08;
    local_24 = _DAT_10118a0c;
    local_20 = _DAT_10118a10;
    local_14 = _g_10118A1C;
    local_10 = _DAT_10118a20;
    local_c = _DAT_10118a24;
    do {
      if (piVar7[-1000] != 0) {
        iVar1 = *piVar7;
        fVar8 = (float10)CEntity::GetDistanceFromPoint(*puVar2,puVar2[1],puVar2[2]);
        if (iVar1 != 0) {
          iVar5 = CObject::Unk_100A7540();
          if (iVar5 != 0) {
            iVar5 = CEntity::GetModelIndex();
            if ((iVar5 != 0x4b64) && ((float)fVar8 < param_1)) {
              uVar4 = CEntity::GetModelIndex();
              iVar5 = game::GetModelColInfo(uVar4);
              if (iVar5 != 0) {
                iVar6 = CEntity::Unk_1009EF50();
                if ((iVar6 == 0) || (*(int *)(iVar5 + 0x2c) == 0)) {
                  CEntity::Unk_1009E7E0(local_34);
                  cVar3 = game::IsLineOfSightClear
                                    (&local_14,&local_28,*(undefined4 *)(iVar1 + 0x40),local_34,
                                     0x3f800000,1);
                }
                else {
                  cVar3 = CEntity::Unk_1009F4F0(&local_14,&local_28,0);
                }
                if (cVar3 != '\0') {
                  local_3c = (int)param_2;
                  param_1 = (float)fVar8;
                }
              }
            }
          }
        }
      }
      param_2 = (undefined4 *)((int)param_2 + 1);
      piVar7 = piVar7 + 1;
    } while ((int)param_2 <= *in_ECX);
    uVar4 = CONCAT22((short)((uint)param_2 >> 0x10),(undefined2)local_3c);
  }
  return uVar4;
}

/* ---- 10012e10 CObjectPool::~CObjectPool  size=26  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CObjectPool::~CObjectPool(void)

{
  int iVar1;
  
  iVar1 = 0;
  do {
    Delete(iVar1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 1000);
  return;
}

/* ---- 10012f20 CPickupPool::New  size=176  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPickupPool::New(int *param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int *in_ECX;
  
  iVar2 = param_2;
  if (((*in_ECX < 0x1000) && (-1 < param_2)) && (param_2 < 0x1000)) {
    if (in_ECX[param_2 + 1] != 0) {
      game::ScriptCommand(&DAT_100e60cc,in_ECX[param_2 + 1]);
    }
    piVar1 = in_ECX + iVar2 * 5 + 0x3c01;
    *piVar1 = *param_1;
    piVar1[1] = param_1[1];
    piVar1[2] = param_1[2];
    piVar1[3] = param_1[3];
    piVar1[4] = param_1[4];
    *(undefined1 *)(iVar2 * 3 + 0xc004 + (int)in_ECX) = 0;
    iVar3 = CGame::CreatePickup(*param_1,param_1[1],param_1[2],param_1[3],param_1[4],&param_2);
    in_ECX[iVar2 + 1] = iVar3;
    in_ECX[iVar2 + 0x1001] = param_2;
    *in_ECX = *in_ECX + 1;
  }
  return;
}

/* ---- 10012fd0 CPickupPool::Delete  size=87  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPickupPool::Delete(int param_1)

{
  int *in_ECX;
  
  if ((((0 < *in_ECX) && (-1 < param_1)) && (param_1 < 0x1000)) && (in_ECX[param_1 + 1] != 0)) {
    game::ScriptCommand(&DAT_100e60cc,in_ECX[param_1 + 1]);
    in_ECX[param_1 + 1] = 0;
    in_ECX[param_1 + 0x2001] = 0;
    in_ECX[param_1 + 0x1001] = -1;
    *in_ECX = *in_ECX + -1;
  }
  return;
}

/* ---- 10013030 CPickupPool::DeleteDroppedWeapons  size=95  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPickupPool::DeleteDroppedWeapons(short param_1)

{
  int *piVar1;
  int *in_ECX;
  int iVar2;
  short *psVar3;
  int *piVar4;
  
  psVar3 = (short *)((int)in_ECX + 0xc005);
  iVar2 = 0x1000;
  piVar1 = in_ECX;
  do {
    piVar4 = piVar1 + 1;
    if (((*piVar4 != 0) && (*(char *)((int)psVar3 + -1) != '\0')) && (*psVar3 == param_1)) {
      game::ScriptCommand(&DAT_100e60cc,*piVar4);
      *piVar4 = 0;
      piVar1[0x2001] = 0;
      *in_ECX = *in_ECX + -1;
    }
    psVar3 = (short *)((int)psVar3 + 3);
    iVar2 = iVar2 + -1;
    piVar1 = piVar4;
  } while (iVar2 != 0);
  return;
}

/* ---- 10013090 CPickupPool::GetIdFromGtaId  size=37  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int CPickupPool::GetIdFromGtaId(int param_1)

{
  int iVar1;
  int in_ECX;
  int *piVar2;
  
  iVar1 = 0;
  piVar2 = (int *)(in_ECX + 0x4004);
  do {
    if (*piVar2 == param_1) {
      return iVar1;
    }
    iVar1 = iVar1 + 1;
    piVar2 = piVar2 + 1;
  } while (iVar1 != 0x1000);
  return -1;
}

/* ---- 100130c0 CPickupPool::~CPickupPool  size=45  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CPickupPool::~CPickupPool(void)

{
  int *in_ECX;
  int iVar1;
  
  iVar1 = 0x1000;
  do {
    in_ECX = in_ECX + 1;
    if (*in_ECX != 0) {
      game::ScriptCommand(&DAT_100e60cc,*in_ECX);
    }
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  return;
}

/* ---- 100130f0 CPickupPool::PickedUp  size=218  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPickupPool::PickedUp(undefined4 param_1)

{
  int iVar1;
  int in_ECX;
  int local_124;
  undefined1 local_120 [276];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e139b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  iVar1 = GetIdFromGtaId(param_1);
  if ((((iVar1 != -1) && (*(int *)(in_ECX + 4 + iVar1 * 4) != 0)) &&
      (*(int *)(in_ECX + 0x8004 + iVar1 * 4) == 0)) &&
     (*(char *)(iVar1 * 3 + 0xc004 + in_ECX) == '\0')) {
    BitStream::BitStream();
    local_4 = 0;
    local_124 = iVar1;
    BitStream::WriteBits(&local_124,0x20,1);
    (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e60e0,local_120,1,9,0,0);
    *(undefined4 *)(in_ECX + 0x8004 + iVar1 * 4) = 0xf;
    local_4 = 0xffffffff;
    BitStream::~BitStream();
  }
  ExceptionList = local_c;
  return;
}

/* ---- 100131d0 CPickupPool::Process  size=325  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPickupPool::Process(void)

{
  int iVar1;
  int in_ECX;
  int *piVar2;
  int *piVar3;
  int iVar4;
  char *pcVar5;
  int local_128;
  uint local_124;
  undefined1 local_120 [276];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e13bb;
  local_c = ExceptionList;
  iVar4 = 0;
  pcVar5 = (char *)(in_ECX + 0xc004);
  piVar3 = (int *)(in_ECX + 0x8004);
  piVar2 = (int *)(in_ECX + 0xf008);
  ExceptionList = &local_c;
  do {
    if (piVar3[-0x2000] != 0) {
      if ((*pcVar5 == '\0') && (*piVar2 != 0xe)) {
        if (*piVar3 != 0) {
          *piVar3 = *piVar3 + -1;
        }
      }
      else {
        iVar1 = game::ScriptCommand(&DAT_100e60b8,piVar3[-0x2000]);
        if (iVar1 != 0) {
          BitStream::BitStream();
          local_4 = 0;
          if (*pcVar5 == '\0') {
            local_128 = iVar4;
            BitStream::WriteBits(&local_128,0x20,1);
            (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e60e0,local_120,1,10,0,0);
          }
          else {
            local_124 = (uint)*(ushort *)(pcVar5 + 1);
            BitStream::WriteBits(&local_124,0x10,1);
            (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e60e4,local_120,1,10,0,0);
          }
          local_4 = 0xffffffff;
          BitStream::~BitStream();
        }
      }
    }
    iVar4 = iVar4 + 1;
    piVar2 = piVar2 + 5;
    piVar3 = piVar3 + 1;
    pcVar5 = pcVar5 + 3;
  } while (iVar4 < 0x1000);
  ExceptionList = local_c;
  return;
}

/* ---- 10013330 CPlayerPed::GetAttachedObject  size=36  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::GetAttachedObject(int param_1)

{
  int in_ECX;
  
  if (((-1 < param_1) && (param_1 < 10)) && (*(int *)(in_ECX + 0x4c + param_1 * 4) != 0)) {
    return *(undefined4 *)(in_ECX + 0x27c + param_1 * 4);
  }
  return 0;
}

/* ---- 100133c0 FUN_100133c0  size=30  callers=0  [todo] ----
 */
void FUN_100133c0(byte param_1)

{
  void *in_ECX;
  
  CRemotePlayer::~CRemotePlayer();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10013400 CPlayerPool::UpdateLastIndex  size=75  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPool::UpdateLastIndex(void)

{
  int iVar1;
  int iVar2;
  int *in_ECX;
  int *piVar3;
  int iVar4;
  
  iVar4 = 0;
  piVar3 = in_ECX + 0x3ee;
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
    iVar1 = iVar2 + 2;
    piVar3 = piVar3 + 4;
    iVar2 = iVar2 + 4;
  } while (iVar1 < 0x3ec);
  *in_ECX = iVar4;
  return;
}

/* ---- 10013470 CPlayerPool::Process  size=157  callers=2  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 CPlayerPool::Process(void)

{
  int in_ECX;
  uint uVar1;
  void *local_14;
  undefined1 *puStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  puStack_c = &DAT_100e60f8;
  puStack_10 = &LAB_100c7d04;
  local_14 = ExceptionList;
  _g_10118A44 = _g_10118A44 + 1;
  uVar1 = 0;
  ExceptionList = &local_14;
  while ((ushort)uVar1 < 0x3ec) {
    if (*(int *)(in_ECX + 0xfb4 + (uVar1 & 0xffff) * 4) == 1) {
      local_8 = 0;
      GetAt(uVar1);
      CRemotePlayer::Process();
      uVar1 = uVar1 + 1;
    }
    else {
      uVar1 = uVar1 + 1;
    }
  }
  local_8 = 1;
  if (*(CLocalPlayer **)(in_ECX + 0x2f3a) != (CLocalPlayer *)0x0) {
    CLocalPlayer::Process(*(CLocalPlayer **)(in_ECX + 0x2f3a));
  }
  ExceptionList = local_14;
  return 1;
}

/* ---- 10013570 CPlayerPool::FindRemotePlayerIDFromGtaPtr  size=120  callers=5  [reversed] ----
 */
/* samp-re: reversed */

undefined2 CPlayerPool::FindRemotePlayerIDFromGtaPtr(int param_1)

{
  int iVar1;
  int *piVar2;
  int *in_ECX;
  ushort uVar3;
  
  uVar3 = 0;
  if (-1 < *in_ECX) {
    do {
      if ((uVar3 < 0x3ec) && (in_ECX[uVar3 + 0x3ed] == 1)) {
        if ((undefined4 *)in_ECX[uVar3 + 1] == (undefined4 *)0x0) {
          piVar2 = (int *)0x0;
        }
        else {
          piVar2 = *(int **)in_ECX[uVar3 + 1];
        }
        if (((*piVar2 != 0) && (iVar1 = *(int *)(*piVar2 + 0x2a4), iVar1 != 0)) &&
           (param_1 == iVar1)) {
          if ((int *)in_ECX[uVar3 + 1] == (int *)0x0) {
            return uRam00000008;
          }
          return *(undefined2 *)(*(int *)in_ECX[uVar3 + 1] + 8);
        }
      }
      uVar3 = uVar3 + 1;
    } while ((int)(uint)uVar3 <= *in_ECX);
  }
  return 0xffff;
}

/* ---- 100135f0 CPlayerPool::Unk_100135F0  size=114  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPool::Unk_100135F0(void)

{
  int iVar1;
  uint uVar2;
  int *in_ECX;
  ushort uVar3;
  int *piVar4;
  
  if ((*(int **)((int)in_ECX + 0x2f3a) != (int *)0x0) && (**(int **)((int)in_ECX + 0x2f3a) != 0)) {
    CPlayerPed::ProcessHandPoses();
    CPlayerPed::ProcessAttachedObjects();
  }
  iVar1 = *in_ECX;
  uVar3 = 0;
  if (-1 < iVar1) {
    uVar2 = 0;
    do {
      if ((uVar3 < 0x3ec) && (in_ECX[uVar2 + 0x3ed] == 1)) {
        if ((undefined4 *)in_ECX[uVar2 + 1] == (undefined4 *)0x0) {
          piVar4 = (int *)0x0;
        }
        else {
          piVar4 = *(int **)in_ECX[uVar2 + 1];
        }
        if (*piVar4 != 0) {
          CPlayerPed::ProcessHandPoses();
          CPlayerPed::ProcessAttachedObjects();
        }
      }
      uVar3 = uVar3 + 1;
      uVar2 = (uint)uVar3;
    } while ((int)uVar2 <= iVar1);
  }
  return;
}

/* ---- 10013670 CPlayerPool::GetCount  size=285  callers=2  [reversed] ----
 */
/* samp-re: reversed */

int CPlayerPool::GetCount(int param_1)

{
  int iVar1;
  int in_ECX;
  uint uVar2;
  uint uVar3;
  
  iVar1 = 0;
  if (param_1 != 0) {
    uVar2 = 0;
    do {
      if (((ushort)uVar2 < 0x3ec) && (*(int *)(in_ECX + 0xfb4 + (uVar2 & 0xffff) * 4) == 1)) {
        iVar1 = iVar1 + 1;
      }
      if (((ushort)(uVar2 + 1) < 0x3ec) &&
         (*(int *)(in_ECX + 0xfb4 + (uVar2 + 1 & 0xffff) * 4) == 1)) {
        iVar1 = iVar1 + 1;
      }
      if (((ushort)(uVar2 + 2) < 0x3ec) &&
         (*(int *)(in_ECX + 0xfb4 + (uVar2 + 2 & 0xffff) * 4) == 1)) {
        iVar1 = iVar1 + 1;
      }
      if (((ushort)(uVar2 + 3) < 0x3ec) &&
         (*(int *)(in_ECX + 0xfb4 + (uVar2 + 3 & 0xffff) * 4) == 1)) {
        iVar1 = iVar1 + 1;
      }
      uVar2 = uVar2 + 4;
    } while ((int)uVar2 < 0x3ec);
    return iVar1;
  }
  uVar2 = 0;
  do {
    if ((((ushort)uVar2 < 0x3ec) && (*(int *)(in_ECX + 0xfb4 + (uVar2 & 0xffff) * 4) == 1)) &&
       (*(int *)(*(int *)(in_ECX + 4 + (uVar2 & 0xffff) * 4) + 0x28) == 0)) {
      iVar1 = iVar1 + 1;
    }
    if ((((ushort)(uVar2 + 1) < 0x3ec) &&
        (uVar3 = uVar2 + 1 & 0xffff, *(int *)(in_ECX + 0xfb4 + uVar3 * 4) == 1)) &&
       (*(int *)(*(int *)(in_ECX + 4 + uVar3 * 4) + 0x28) == 0)) {
      iVar1 = iVar1 + 1;
    }
    if ((((ushort)(uVar2 + 2) < 0x3ec) &&
        (uVar3 = uVar2 + 2 & 0xffff, *(int *)(in_ECX + 0xfb4 + uVar3 * 4) == 1)) &&
       (*(int *)(*(int *)(in_ECX + 4 + uVar3 * 4) + 0x28) == 0)) {
      iVar1 = iVar1 + 1;
    }
    if ((((ushort)(uVar2 + 3) < 0x3ec) &&
        (uVar3 = uVar2 + 3 & 0xffff, *(int *)(in_ECX + 0xfb4 + uVar3 * 4) == 1)) &&
       (*(int *)(*(int *)(in_ECX + 4 + uVar3 * 4) + 0x28) == 0)) {
      iVar1 = iVar1 + 1;
    }
    uVar2 = uVar2 + 4;
  } while ((int)uVar2 < 0x3ec);
  return iVar1;
}

/* ---- 10013790 CPlayerPool::Unk_10013790  size=88  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPool::Unk_10013790(void)

{
  int *piVar1;
  int iVar2;
  int *in_ECX;
  ushort uVar3;
  
  *(undefined4 *)(*(int *)((int)in_ECX + 0x2f3a) + 0xf4) = 0;
  *(undefined4 *)(*(int *)((int)in_ECX + 0x2f3a) + 0x2fe) = 0;
  uVar3 = 0;
  do {
    if (in_ECX[0x3ed] == 1) {
      piVar1 = (int *)in_ECX[1];
      if (piVar1 == (int *)0x0) {
        iVar2 = 0;
      }
      else {
        iVar2 = *piVar1;
      }
      *(undefined1 *)(iVar2 + 0x10a) = 0;
      *(undefined4 *)(iVar2 + 0x10) = 1;
    }
    uVar3 = uVar3 + 1;
    in_ECX = in_ECX + 1;
  } while (uVar3 < 0x3ec);
  return;
}

/* ---- 100137f0 CPlayerPool::FindAttachedObject  size=208  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPool::FindAttachedObject(int param_1)

{
  int iVar1;
  int *piVar2;
  int *in_ECX;
  ushort uVar3;
  int iVar4;
  
  if ((*(int **)((int)in_ECX + 0x2f3a) != (int *)0x0) &&
     (iVar4 = **(int **)((int)in_ECX + 0x2f3a), iVar4 != 0)) {
    iVar1 = 0;
    piVar2 = (int *)(iVar4 + 0x27c);
    do {
      if ((((-1 < iVar1) && (iVar1 < 10)) && (piVar2[-0x8c] != 0)) &&
         ((*piVar2 != 0 && (*(int *)(*piVar2 + 0x40) == param_1)))) {
LAB_100138aa:
        if (*(int *)(iVar4 + 0x4c + iVar1 * 4) == 0) {
          return 0;
        }
        return *(undefined4 *)(iVar4 + 0x27c + iVar1 * 4);
      }
      iVar1 = iVar1 + 1;
      piVar2 = piVar2 + 1;
    } while (iVar1 < 10);
  }
  uVar3 = 0;
  if (-1 < *in_ECX) {
    do {
      if ((uVar3 < 0x3ec) && (in_ECX[uVar3 + 0x3ed] == 1)) {
        if ((undefined4 *)in_ECX[uVar3 + 1] == (undefined4 *)0x0) {
          piVar2 = (int *)0x0;
        }
        else {
          piVar2 = *(int **)in_ECX[uVar3 + 1];
        }
        iVar4 = *piVar2;
        if (iVar4 != 0) {
          iVar1 = 0;
          piVar2 = (int *)(iVar4 + 0x27c);
          do {
            if ((((-1 < iVar1) && (iVar1 < 10)) && (piVar2[-0x8c] != 0)) &&
               ((*piVar2 != 0 && (*(int *)(*piVar2 + 0x40) == param_1)))) goto LAB_100138aa;
            iVar1 = iVar1 + 1;
            piVar2 = piVar2 + 1;
          } while (iVar1 < 10);
        }
      }
      uVar3 = uVar3 + 1;
    } while ((int)(uint)uVar3 <= *in_ECX);
  }
  return 0;
}

/* ---- 100138c0 CPlayerPool::Unk_100138C0  size=110  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPool::Unk_100138C0(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int *in_ECX;
  ushort uVar4;
  uint uVar5;
  
  iVar1 = *in_ECX;
  uVar4 = 0;
  if (-1 < iVar1) {
    uVar5 = 0;
    do {
      if ((uVar4 < 0x3ec) && (in_ECX[uVar5 + 0x3ed] == 1)) {
        if ((undefined4 *)in_ECX[uVar5 + 1] == (undefined4 *)0x0) {
          piVar2 = (int *)0x0;
        }
        else {
          piVar2 = *(int **)in_ECX[uVar5 + 1];
        }
        if ((*piVar2 != 0) && (iVar3 = CPlayerPed::Unk_100AB5E0(), iVar3 == 0)) {
          iVar3 = CEntity::Unk_1009EF50();
          in_ECX[uVar5 + 0x7d9] = iVar3;
          CEntity::SetUsesCollision(1);
        }
      }
      uVar4 = uVar4 + 1;
      uVar5 = (uint)uVar4;
    } while ((int)uVar5 <= iVar1);
  }
  return;
}

/* ---- 10013930 CPlayerPool::Unk_10013930  size=111  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPool::Unk_10013930(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int *in_ECX;
  ushort uVar4;
  uint uVar5;
  
  iVar1 = *in_ECX;
  uVar4 = 0;
  if (-1 < iVar1) {
    uVar5 = 0;
    do {
      if ((uVar4 < 0x3ec) && (in_ECX[uVar5 + 0x3ed] == 1)) {
        if ((undefined4 *)in_ECX[uVar5 + 1] == (undefined4 *)0x0) {
          piVar2 = (int *)0x0;
        }
        else {
          piVar2 = *(int **)in_ECX[uVar5 + 1];
        }
        if ((*piVar2 != 0) && (iVar3 = CPlayerPed::Unk_100AB5E0(), iVar3 == 0)) {
          CEntity::SetUsesCollision(in_ECX[uVar5 + 0x7d9] != 0);
        }
      }
      uVar4 = uVar4 + 1;
      uVar5 = (uint)uVar4;
    } while ((int)uVar5 <= iVar1);
  }
  return;
}

/* ---- 100139a0 CPlayerPool::FindAlongRay  size=311  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4
CPlayerPool::FindAlongRay(float param_1,undefined4 *param_2,undefined4 *param_3,int *param_4)

{
  int iVar1;
  undefined4 *puVar2;
  char cVar3;
  undefined4 uVar4;
  int *piVar5;
  int iVar6;
  int *in_ECX;
  uint uVar7;
  float10 fVar8;
  undefined1 local_34 [12];
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puVar2 = param_2;
  local_14 = *param_2;
  local_c = param_2[2];
  local_10 = param_2[1];
  local_8 = param_4;
  local_28 = *param_3;
  local_24 = param_3[1];
  local_20 = param_3[2];
  local_1c = param_4;
  uVar4 = 0xffff;
  uVar7 = 0;
  param_2 = (undefined4 *)0x47c35000;
  param_3 = (undefined4 *)0xffff;
  if (-1 < *in_ECX) {
    param_4 = in_ECX + 0x3ed;
    do {
      if (*param_4 != 0) {
        if (((ushort)uVar7 < 0x3ed) &&
           ((undefined4 *)in_ECX[(uVar7 & 0xffff) + 1] != (undefined4 *)0x0)) {
          piVar5 = *(int **)in_ECX[(uVar7 & 0xffff) + 1];
        }
        else {
          piVar5 = (int *)0x0;
        }
        iVar1 = *piVar5;
        if (((iVar1 != 0) && (iVar6 = CEntity::Unk_1009ECC0(), iVar6 != 0)) &&
           (fVar8 = (float10)CEntity::GetDistanceFromLocalPlayerPed(), fVar8 < (float10)param_1)) {
          CEntity::Unk_1009E7E0(local_34);
          cVar3 = game::IsLineOfSightClear
                            (&local_14,&local_28,*(undefined4 *)(iVar1 + 0x40),local_34,0x3fc00000,1
                            );
          if ((cVar3 != '\0') &&
             (fVar8 = (float10)CEntity::GetDistanceFromPoint(*puVar2,puVar2[1],puVar2[2]),
             fVar8 < (float10)(float)param_2)) {
            param_2 = (undefined4 *)(float)fVar8;
            param_3 = (undefined4 *)uVar7;
          }
        }
      }
      uVar7 = uVar7 + 1;
      param_4 = param_4 + 1;
    } while ((int)uVar7 <= *in_ECX);
    uVar4 = CONCAT22((short)((uint)*in_ECX >> 0x10),param_3._0_2_);
  }
  return uVar4;
}

/* ---- 10013b30 std::string::~string  size=38  callers=12  [reversed] ----
 */
/* samp-re: reversed */

void std::string::~string(void)

{
  int in_ECX;
  
  if (0xf < *(uint *)(in_ECX + 0x18)) {
    crt::Delete(*(void **)(in_ECX + 4));
  }
  *(undefined4 *)(in_ECX + 0x18) = 0xf;
  *(undefined4 *)(in_ECX + 0x14) = 0;
  *(undefined1 *)(in_ECX + 4) = 0;
  return;
}

/* ---- 10013b60 CPlayerInfo::~CPlayerInfo  size=119  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerInfo::~CPlayerInfo(void)

{
  void *_Memory;
  undefined4 *in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e13db;
  local_c = ExceptionList;
  _Memory = (void *)*in_ECX;
  local_4 = 0;
  ExceptionList = &local_c;
  if (_Memory != (void *)0x0) {
    ExceptionList = &local_c;
    CRemotePlayer::~CRemotePlayer();
    crt::Delete(_Memory);
    *in_ECX = 0;
  }
  if (0xf < (uint)in_ECX[8]) {
    crt::Delete((void *)in_ECX[3]);
  }
  in_ECX[8] = 0xf;
  in_ECX[7] = 0;
  *(undefined1 *)(in_ECX + 3) = 0;
  ExceptionList = local_c;
  return;
}

/* ---- 10013be0 CPlayerPool::CPlayerPool  size=175  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPool::CPlayerPool(void)

{
  ushort uVar1;
  CLocalPlayer *pCVar2;
  undefined4 *in_ECX;
  undefined4 *puVar3;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e1409;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  *(undefined4 *)((int)in_ECX + 0x2f36) = 0xf;
  *(undefined4 *)((int)in_ECX + 0x2f32) = 0;
  *(undefined1 *)((int)in_ECX + 0x2f22) = 0;
  uVar1 = 0;
  local_4 = 0;
  puVar3 = in_ECX + 0x3ed;
  do {
    puVar3[-0x3ec] = 0;
    *puVar3 = 0;
    uVar1 = uVar1 + 1;
    puVar3 = puVar3 + 1;
  } while (uVar1 < 0x3ec);
  pCVar2 = crt::New(0x324);
  local_4 = CONCAT31(local_4._1_3_,1);
  if (pCVar2 == (CLocalPlayer *)0x0) {
    pCVar2 = (CLocalPlayer *)0x0;
  }
  else {
    pCVar2 = CLocalPlayer::CLocalPlayer(pCVar2);
  }
  *(CLocalPlayer **)((int)in_ECX + 0x2f3a) = pCVar2;
  in_ECX[0xbc6] = 0;
  in_ECX[0xbc5] = 0;
  *(undefined2 *)(in_ECX + 0xbc7) = 0;
  *in_ECX = 0;
  ExceptionList = local_c;
  return;
}

/* ---- 10013c90 FUN_10013c90  size=30  callers=0  [todo] ----
 */
void FUN_10013c90(byte param_1)

{
  void *in_ECX;
  
  CPlayerInfo::~CPlayerInfo();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10013cb0 CPlayerPool::Delete  size=141  callers=3  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPool::Delete(ushort param_1)

{
  CLocalPlayer *this;
  void *_Memory;
  int in_ECX;
  uint uVar1;
  
  if (((param_1 < 0x3ec) && (uVar1 = (uint)param_1, *(int *)(in_ECX + 0xfb4 + uVar1 * 4) != 0)) &&
     (*(int *)(in_ECX + 4 + uVar1 * 4) != 0)) {
    this = *(CLocalPlayer **)(in_ECX + 0x2f3a);
    if (((this != (CLocalPlayer *)0x0) && (this->bIsSpectating != 0)) &&
       (this->nSpectateID == uVar1)) {
      CLocalPlayer::SetSpectating(this,0);
    }
    _Memory = *(void **)(in_ECX + 4 + uVar1 * 4);
    *(undefined4 *)(in_ECX + 0xfb4 + uVar1 * 4) = 0;
    if (_Memory != (void *)0x0) {
      CPlayerInfo::~CPlayerInfo();
      crt::Delete(_Memory);
    }
    *(undefined4 *)(in_ECX + 4 + uVar1 * 4) = 0;
    UpdateLastIndex();
    return 1;
  }
  return 0;
}

/* ---- 10013d40 CPlayerPool::~CPlayerPool  size=145  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPool::~CPlayerPool(void)

{
  int in_ECX;
  int iVar1;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e142e;
  local_c = ExceptionList;
  local_4 = 0;
  ExceptionList = &local_c;
  if (*(void **)(in_ECX + 0x2f3a) != (void *)0x0) {
    ExceptionList = &local_c;
    crt::Delete(*(void **)(in_ECX + 0x2f3a));
  }
  *(undefined4 *)(in_ECX + 0x2f3a) = 0;
  iVar1 = 0;
  do {
    Delete(iVar1,0);
    iVar1 = iVar1 + 1;
  } while ((ushort)iVar1 < 0x3ec);
  if (0xf < *(uint *)(in_ECX + 0x2f36)) {
    crt::Delete(*(void **)(in_ECX + 0x2f22));
  }
  *(undefined4 *)(in_ECX + 0x2f32) = 0;
  *(undefined4 *)(in_ECX + 0x2f36) = 0xf;
  *(undefined1 *)(in_ECX + 0x2f22) = 0;
  ExceptionList = local_c;
  return;
}

/* ---- 10013de0 CPlayerInfo::CPlayerInfo  size=158  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerInfo::CPlayerInfo(char *param_1,undefined4 param_2)

{
  char cVar1;
  char *pcVar2;
  void *pvVar3;
  undefined4 uVar4;
  undefined4 *in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e1456;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  in_ECX[8] = 0xf;
  in_ECX[7] = 0;
  *(undefined1 *)(in_ECX + 3) = 0;
  in_ECX[10] = param_2;
  local_4 = 0;
  in_ECX[1] = 0;
  in_ECX[9] = 0;
  pcVar2 = param_1;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  std::string::assign(param_1,(int)pcVar2 - (int)(param_1 + 1));
  pvVar3 = crt::New(0x1fd);
  local_4 = CONCAT31(local_4._1_3_,1);
  if (pvVar3 == (void *)0x0) {
    *in_ECX = 0;
  }
  else {
    uVar4 = CRemotePlayer::CRemotePlayer();
    *in_ECX = uVar4;
  }
  ExceptionList = local_c;
  return;
}

/* ---- 10013e80 CPlayerPool::New  size=193  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPool::New(ushort param_1,undefined4 param_2,int param_3)

{
  void *pvVar1;
  int *piVar2;
  int iVar3;
  int in_ECX;
  uint uVar4;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e146b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  pvVar1 = crt::New(0x2c);
  local_4 = 0;
  if (pvVar1 == (void *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)CPlayerInfo::CPlayerInfo(param_2,param_3);
  }
  if (param_1 < 0x3ed) {
    uVar4 = (uint)param_1;
    *(int **)(in_ECX + 4 + uVar4 * 4) = piVar2;
    if (piVar2 != (int *)0x0) {
      *(ushort *)(*piVar2 + 8) = param_1;
      if (param_3 != 0) {
        piVar2 = *(int **)(in_ECX + 4 + uVar4 * 4);
        if (piVar2 == (int *)0x0) {
          iVar3 = 0;
        }
        else {
          iVar3 = *piVar2;
        }
        *(undefined4 *)(iVar3 + 0x10c) = 1;
      }
      *(undefined4 *)(in_ECX + 0xfb4 + uVar4 * 4) = 1;
      UpdateLastIndex();
      ExceptionList = local_c;
      return 1;
    }
  }
  ExceptionList = local_c;
  return 0;
}

/* ---- 10013fd0 CRemotePlayer::ProcessHeadTracking  size=330  callers=1  [reversed] ----
 * strings: 'FollowPedSA'
 */
/* samp-re: reversed */

void CRemotePlayer::ProcessHeadTracking(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  DWORD DVar5;
  float *pfVar6;
  int *in_ECX;
  float local_4c;
  float local_48;
  float local_44;
  undefined1 local_40 [48];
  float local_10;
  float local_c;
  float local_8;
  
  if ((((*in_ECX != 0) && (iVar4 = CEntity::Unk_1009ECC0(), iVar4 != 0)) && (in_ECX[0x43] == 0)) &&
     (((g_pGame == 0 || (*(int *)(g_pGame + 0x59) != 0)) &&
      (iVar4 = CPlayerPed::GetStuffType(), iVar4 == 0)))) {
    CEntity::GetMatrix(local_40);
    DVar5 = GetTickCount();
    if (1000 < DVar5 - *(int *)((int)in_ECX + 0x1e1)) {
      pfVar6 = (float *)game::GetPlayerCameraFront(*(undefined1 *)(*in_ECX + 0x2b0));
      fVar1 = *pfVar6;
      fVar2 = pfVar6[1];
      fVar3 = pfVar6[2];
      *(DWORD *)((int)in_ECX + 0x1e1) = DVar5;
      *(float *)((int)in_ECX + 0x1d5) = (fVar1 * 20.0 + local_10) - local_10;
      *(float *)((int)in_ECX + 0x1d9) = (fVar2 * 20.0 + local_c) - local_c;
      *(float *)((int)in_ECX + 0x1dd) = (fVar3 * 20.0 + local_8) - local_8;
    }
    if (200 < DVar5 - *(int *)((int)in_ECX + 0x1e5)) {
      local_4c = local_10 + *(float *)((int)in_ECX + 0x1d5);
      local_48 = local_c + *(float *)((int)in_ECX + 0x1d9);
      local_44 = local_8 + *(float *)((int)in_ECX + 0x1dd);
      CPlayerPed::TaskFollow("FollowPedSA",0,1000,0xffffffff,&local_4c,0,0x3dcccccd,500,3,0);
      *(DWORD *)((int)in_ECX + 0x1e5) = DVar5;
    }
  }
  return;
}

/* ---- 10014120 CRemotePlayer::HideGlobalMarker  size=51  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::HideGlobalMarker(int param_1)

{
  int in_ECX;
  
  if ((param_1 == 0) && (*(int *)(in_ECX + 0x1f9) != 0)) {
    CGame::DisableMarker(*(int *)(in_ECX + 0x1f9));
    *(undefined4 *)(in_ECX + 0x1f9) = 0;
  }
  *(int *)(in_ECX + 0x1e9) = param_1;
  return;
}

/* ---- 10014160 CRemotePlayer::ShowGlobalMarker  size=157  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::ShowGlobalMarker(short param_1,short param_2,short param_3)

{
  undefined4 uVar1;
  int *in_ECX;
  
  *(undefined4 *)((int)in_ECX + 0x1e9) = 1;
  if (*(int *)((int)in_ECX + 0x1f9) != 0) {
    CGame::DisableMarker(*(int *)((int)in_ECX + 0x1f9));
    *(undefined4 *)((int)in_ECX + 0x1f9) = 0;
  }
  if (*in_ECX == 0) {
    uVar1 = CGame::CreateRadarMarkerIcon
                      (0,(float)(int)param_1,(float)(int)param_2,(float)(int)param_3,
                       (short)in_ECX[2],0);
    *(int *)((int)in_ECX + 0x1f5) = (int)param_3;
    *(int *)((int)in_ECX + 0x1ed) = (int)param_1;
    *(int *)((int)in_ECX + 0x1f1) = (int)param_2;
    *(undefined4 *)((int)in_ECX + 0x1f9) = uVar1;
  }
  return;
}

/* ---- 10014200 CRemotePlayer::IsSurfing  size=42  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CRemotePlayer::IsSurfing(void)

{
  ushort uVar1;
  int in_ECX;
  
  if ((((*(char *)(in_ECX + 0x10a) == '\x11') && (uVar1 = *(ushort *)(in_ECX + 0x103), uVar1 != 0))
      && (uVar1 != 0xffff)) && (uVar1 < 3000)) {
    return 1;
  }
  return 0;
}

/* ---- 10014260 CRemotePlayer::UpdateSurfing  size=419  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::UpdateSurfing(void)

{
  int iVar1;
  ushort uVar2;
  int in_ECX;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 auStack_f0 [12];
  undefined4 uStack_c0;
  undefined4 *puStack_bc;
  undefined1 *puStack_b8;
  float *pfStack_b4;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined1 local_98 [12];
  undefined1 local_8c [12];
  undefined4 local_80 [12];
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined1 local_40 [64];
  
  if ((((*(char *)(in_ECX + 0x10a) == '\x11') && (uVar2 = *(ushort *)(in_ECX + 0x103), uVar2 != 0))
      && (uVar2 != 0xffff)) && (uVar2 < 3000)) {
    iVar3 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
    iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14);
    if (uVar2 < 2000) {
      if (*(int *)(iVar3 + 0x3074 + (uint)uVar2 * 4) == 0) {
        return;
      }
      iVar3 = *(int *)(iVar3 + 0x1134 + (uint)uVar2 * 4);
    }
    else {
      uVar2 = uVar2 - 2000;
      if (1000 < uVar2) {
        return;
      }
      if (*(int *)(iVar1 + 4 + (uint)uVar2 * 4) == 0) {
        return;
      }
      iVar3 = *(int *)(iVar1 + 0xfa4 + (uint)uVar2 * 4);
    }
    if (((((iVar3 != 0) && (*(float *)(in_ECX + 0xf7) <= 100.0)) &&
         ((-100.0 <= *(float *)(in_ECX + 0xf7) &&
          ((*(float *)(in_ECX + 0xfb) <= 100.0 && (-100.0 <= *(float *)(in_ECX + 0xfb))))))) &&
        (*(float *)(in_ECX + 0xff) <= 100.0)) && (-100.0 <= *(float *)(in_ECX + 0xff))) {
      pfStack_b4 = (float *)local_40;
      puStack_b8 = (undefined1 *)0x10014390;
      CEntity::GetMatrix();
      pfStack_b4 = (float *)local_8c;
      puStack_b8 = (undefined1 *)0x1001439c;
      CEntity::GetMoveSpeedVector();
      pfStack_b4 = (float *)local_98;
      puStack_b8 = (undefined1 *)0x100143a8;
      CEntity::GetTurnSpeedVector();
      pfStack_b4 = (float *)local_80;
      puStack_b8 = (undefined1 *)0x100143b4;
      CEntity::GetMatrix();
      puStack_b8 = local_40;
      puStack_bc = &local_a4;
      uStack_c0 = 0x100143c4;
      pfStack_b4 = (float *)(in_ECX + 0xf7);
      game::ProjectPoint();
      local_48 = local_9c;
      local_50 = local_a4;
      local_4c = local_a0;
      puVar4 = local_80;
      puVar5 = auStack_f0;
      for (iVar3 = 0x10; iVar3 != 0; iVar3 = iVar3 + -1) {
        *puVar5 = *puVar4;
        puVar4 = puVar4 + 1;
        puVar5 = puVar5 + 1;
      }
      CEntity::Unk_1009F5F0();
    }
  }
  return;
}

/* ---- 10014410 CRemotePlayer::EnterVehicleFromSync  size=197  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::EnterVehicleFromSync(void)

{
  ushort uVar1;
  int iVar2;
  byte bVar3;
  int iVar4;
  undefined4 uVar5;
  int *in_ECX;
  byte bVar6;
  
  iVar2 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  if ((((*in_ECX != 0) && (iVar4 = CPlayerPed::Unk_100AB5E0(), iVar4 == 0)) &&
      (uVar1 = *(ushort *)((int)in_ECX + 10), uVar1 < 2000)) &&
     ((*(int *)(iVar2 + 0x3074 + (uint)uVar1 * 4) != 0 &&
      (*(int *)(iVar2 + 0x1134 + (uint)uVar1 * 4) != 0)))) {
    if (*(char *)((int)in_ECX + 0x10b) == '\0') {
      bVar6 = *(byte *)((int)in_ECX + 0x4f);
    }
    else {
      bVar6 = *(byte *)(in_ECX + 0x2c);
    }
    bVar6 = bVar6 & 0x3f;
    bVar3 = CPlayerPed::GetCurrentWeapon();
    if (bVar3 != bVar6) {
      CPlayerPed::SetArmedWeapon(bVar6,0);
      bVar3 = CPlayerPed::GetCurrentWeapon();
      if (bVar3 != bVar6) {
        CPlayerPed::GiveWeapon(bVar6,9999);
        CPlayerPed::SetArmedWeapon(bVar6,0);
      }
    }
    uVar5 = CVehiclePool::GetRefFromId(*(undefined2 *)((int)in_ECX + 10));
    CPlayerPed::PutInVehicleSeat(uVar5,*(undefined1 *)((int)in_ECX + 0x10b));
  }
  return;
}

/* ---- 100144e0 CRemotePlayer::ExitVehicleNow  size=67  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::ExitVehicleNow(void)

{
  int iVar1;
  int *in_ECX;
  undefined1 local_40 [48];
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  if (*in_ECX != 0) {
    iVar1 = CPlayerPed::Unk_100AB5E0();
    if (iVar1 != 0) {
      CEntity::GetMatrix(local_40);
      CPlayerPed::Unk_100ABCE0(local_10,local_c,local_8);
      in_ECX[1] = 0;
    }
  }
  return;
}

/* ---- 10014530 CRemotePlayer::ProcessSpecialActions  size=577  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::ProcessSpecialActions(void)

{
  char cVar1;
  int iVar2;
  int *in_ECX;
  
  if (*in_ECX == 0) {
    return;
  }
  iVar2 = CEntity::Unk_1009ECC0();
  if (iVar2 == 0) {
    return;
  }
  if ((char)in_ECX[6] == '\x01') {
    iVar2 = CPlayerPed::IsDucking();
    if (iVar2 == 0) {
      CPlayerPed::StartDucking();
      return;
    }
    if ((char)in_ECX[6] != '\x01') goto LAB_10014561;
  }
  else {
LAB_10014561:
    iVar2 = CPlayerPed::IsDucking();
    if (iVar2 != 0) {
      CPlayerPed::StopDucking();
    }
  }
  if ((char)in_ECX[6] == '\v') {
    iVar2 = CPlayerPed::IsUsingCellphone();
    if (iVar2 == 0) {
      CPlayerPed::Unk_100AD7E0(1);
      return;
    }
    if ((char)in_ECX[6] != '\v') goto LAB_10014599;
  }
  else {
LAB_10014599:
    iVar2 = CPlayerPed::IsUsingCellphone();
    if (iVar2 != 0) {
      CPlayerPed::Unk_100AD7E0(0);
      return;
    }
  }
  if ((char)in_ECX[6] == '\x02') {
    iVar2 = CPlayerPed::IsUsingJetpack();
    if (iVar2 == 0) {
      in_ECX[5] = 1;
      CPlayerPed::StartJetpack();
      return;
    }
    if ((char)in_ECX[6] != '\x02') goto LAB_100145d7;
  }
  else {
LAB_100145d7:
    iVar2 = CPlayerPed::IsUsingJetpack();
    if (iVar2 != 0) {
      in_ECX[5] = 0;
      CPlayerPed::StopJetpack();
      return;
    }
  }
  if ((char)in_ECX[6] == '\n') {
    iVar2 = CPlayerPed::HasHandsUp();
    if (iVar2 == 0) {
      CPlayerPed::HandsUp();
    }
    if ((char)in_ECX[6] == '\n') goto LAB_10014624;
  }
  iVar2 = CPlayerPed::HasHandsUp();
  if (iVar2 != 0) {
    CPlayerPed::StopDancing();
  }
LAB_10014624:
  iVar2 = CPlayerPed::IsPissing();
  if ((iVar2 == 0) && ((char)in_ECX[6] == 'D')) {
    CPlayerPed::StartPissing();
  }
  iVar2 = CPlayerPed::IsPissing();
  if ((iVar2 != 0) && ((char)in_ECX[6] != 'D')) {
    CPlayerPed::StopPissing();
  }
  if (((char)in_ECX[6] == '\x14') && (iVar2 = CPlayerPed::GetStuffType(), iVar2 != 1)) {
    CPlayerPed::GiveStuff(1);
  }
  if (((char)in_ECX[6] == '\x16') && (iVar2 = CPlayerPed::GetStuffType(), iVar2 != 2)) {
    CPlayerPed::GiveStuff(2);
  }
  if (((char)in_ECX[6] == '\x17') && (iVar2 = CPlayerPed::GetStuffType(), iVar2 != 3)) {
    CPlayerPed::GiveStuff(3);
  }
  if (((char)in_ECX[6] == '\x15') && (iVar2 = CPlayerPed::GetStuffType(), iVar2 != 4)) {
    CPlayerPed::GiveStuff(4);
  }
  iVar2 = CPlayerPed::GetStuffType();
  if (iVar2 != 0) {
    cVar1 = (char)in_ECX[6];
    if ((((cVar1 == '\x14') || (cVar1 == '\x16')) || (cVar1 == '\x17')) || (cVar1 == '\x15')) {
      CPlayerPed::Unk_100AD410();
    }
    else {
      CPlayerPed::Unk_100AD370();
    }
  }
  iVar2 = CPlayerPed::IsCuffed();
  if ((iVar2 == 0) && ((char)in_ECX[6] == '\x18')) {
    CPlayerPed::Unk_100AC670(1);
  }
  iVar2 = CPlayerPed::IsCuffed();
  if (((iVar2 != 0) && (cVar1 = (char)in_ECX[6], cVar1 != '\x18')) &&
     ((cVar1 != '\x03' && (cVar1 != '\x04')))) {
    CPlayerPed::Unk_100AC670(0);
  }
  iVar2 = CPlayerPed::IsCarrying();
  if ((iVar2 == 0) && ((char)in_ECX[6] == '\x19')) {
    CPlayerPed::SetCarrying(1);
  }
  iVar2 = CPlayerPed::IsCarrying();
  if ((((iVar2 != 0) && (cVar1 = (char)in_ECX[6], cVar1 != '\x19')) && (cVar1 != '\x03')) &&
     (cVar1 != '\x04')) {
    CPlayerPed::SetCarrying(0);
  }
  CPlayerPed::Unk_100ACBB0();
  return;
}

/* ---- 10014780 CRemotePlayer::UpdateOnFootPositionAndSpeed  size=516  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CRemotePlayer::UpdateOnFootPositionAndSpeed(void)

{
  float fVar1;
  int iVar2;
  int *in_ECX;
  undefined4 *puVar3;
  undefined4 *puVar4;
  float10 fVar5;
  undefined4 auStack_9c [9];
  undefined4 uStack_78;
  int iStack_74;
  float fStack_70;
  int iStack_6c;
  float local_68;
  float local_64;
  float *local_60;
  float local_4c;
  float local_48;
  float local_44;
  undefined4 local_40 [12];
  float local_10;
  float local_c;
  float local_8;
  
  if (*in_ECX != 0) {
    local_60 = (float *)local_40;
    local_64 = 2.549593e-29;
    CEntity::GetMatrix();
    local_60 = (float *)0x100147a3;
    iVar2 = CEntity::Unk_1009ECC0();
    if (iVar2 == 0) {
      local_10 = (float)in_ECX[0x45];
      local_c = (float)in_ECX[0x46];
      local_8 = (float)in_ECX[0x47];
    }
    else {
      local_64 = (float)in_ECX[0x45];
      local_60 = (float *)local_10;
      local_68 = 2.549612e-29;
      fVar5 = (float10)game::FloatDifference();
      in_ECX[100] = (int)(float)fVar5;
      iStack_6c = in_ECX[0x46];
      local_68 = local_c;
      fStack_70 = 2.549619e-29;
      fVar5 = (float10)game::FloatDifference();
      in_ECX[0x65] = (int)(float)fVar5;
      iStack_74 = in_ECX[0x47];
      fStack_70 = local_8;
      uStack_78 = 0x10014809;
      fVar5 = (float10)game::FloatDifference();
      fVar1 = (float)fVar5;
      in_ECX[0x66] = (int)fVar1;
      if ((((float)in_ECX[100] < 1e-05 != ((float)in_ECX[100] == 1e-05)) &&
          ((float)in_ECX[0x65] < 1e-05 != ((float)in_ECX[0x65] == 1e-05))) &&
         (fVar1 < 1e-05 != (fVar1 == 1e-05))) {
        return;
      }
      if ((((float)in_ECX[100] <= 2.0) && ((float)in_ECX[0x65] <= 2.0)) && (fVar1 <= 1.0)) {
        local_60 = &local_4c;
        local_64 = 2.5496724e-29;
        CEntity::GetMoveSpeedVector();
        if (1e-05 < (float)in_ECX[100]) {
          local_4c = ((float)in_ECX[0x45] - local_10) * _g_100FE498 + local_4c;
        }
        if (1e-05 < (float)in_ECX[0x65]) {
          local_48 = ((float)in_ECX[0x46] - local_c) * _g_100FE498 + local_48;
        }
        if (1e-05 < (float)in_ECX[0x66]) {
          local_44 = ((float)in_ECX[0x47] - local_8) * _g_100FE498 + local_44;
        }
        local_68 = local_4c;
        local_64 = local_48;
        local_60 = (float *)local_44;
        iStack_6c = 0x10014941;
        CEntity::SetMoveSpeedVector();
        return;
      }
      local_10 = (float)in_ECX[0x45];
      local_c = (float)in_ECX[0x46];
      local_8 = (float)in_ECX[0x47];
    }
    puVar3 = local_40;
    puVar4 = auStack_9c;
    for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar4 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar4 = puVar4 + 1;
    }
    CEntity::SetMatrix();
  }
  return;
}

/* ---- 10014990 FUN_10014990  size=369  callers=0  [todo] ----
 */
void FUN_10014990(void)

{
  int iVar1;
  int *in_ECX;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  float10 fVar5;
  undefined4 auStack_98 [11];
  undefined4 uStack_6c;
  int iStack_68;
  float local_64;
  float local_60;
  float *local_5c;
  float local_4c;
  float local_48;
  undefined4 local_44;
  undefined4 local_40 [12];
  float local_10;
  float local_c;
  
  if (*in_ECX == 0) {
    return;
  }
  local_5c = (float *)local_40;
  local_60 = 2.549752e-29;
  CEntity::GetMatrix();
  local_5c = (float *)0x100149b3;
  iVar1 = CEntity::Unk_1009ECC0();
  iVar2 = in_ECX[0x45];
  if (iVar1 != 0) {
    local_5c = (float *)local_10;
    local_64 = 2.5497615e-29;
    local_60 = (float)iVar2;
    fVar5 = (float10)game::FloatDifference();
    in_ECX[100] = (int)(float)fVar5;
    iStack_68 = in_ECX[0x46];
    local_64 = local_c;
    uStack_6c = 0x100149e3;
    fVar5 = (float10)game::FloatDifference();
    in_ECX[0x65] = (int)(float)fVar5;
    if (((float)in_ECX[100] < 0.01 != ((float)in_ECX[100] == 0.01)) &&
       (fVar5 < (float10)0.01 != (fVar5 == (float10)0.01))) {
      return;
    }
    if (((float)in_ECX[100] <= 2.0) && (fVar5 <= (float10)2.0)) {
      local_5c = &local_4c;
      local_60 = 2.5497976e-29;
      CEntity::GetMoveSpeedVector();
      if (0.001 < (float)in_ECX[100]) {
        local_4c = ((float)in_ECX[0x45] - local_10) * 0.1 + local_4c;
      }
      if (0.001 < (float)in_ECX[0x65]) {
        local_48 = ((float)in_ECX[0x46] - local_c) * 0.1 + local_48;
      }
      local_64 = local_4c;
      local_60 = local_48;
      local_5c = (float *)local_44;
      iStack_68 = 0x10014aba;
      CEntity::SetMoveSpeedVector();
      return;
    }
    iVar2 = in_ECX[0x45];
  }
  local_10 = (float)iVar2;
  local_c = (float)in_ECX[0x46];
  puVar3 = local_40;
  puVar4 = auStack_98;
  for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = *puVar3;
    puVar3 = puVar3 + 1;
    puVar4 = puVar4 + 1;
  }
  CEntity::SetMatrix();
  return;
}

/* ---- 10014b10 CRemotePlayer::UpdateOnFootRotation  size=201  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::UpdateOnFootRotation(void)

{
  int *in_ECX;
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  float10 fVar4;
  undefined4 auStack_b0 [7];
  undefined4 uStack_94;
  undefined1 *puStack_90;
  undefined4 *puStack_8c;
  undefined1 *puStack_88;
  int iStack_84;
  undefined1 *puStack_80;
  undefined4 uStack_7c;
  undefined4 *puStack_78;
  undefined4 *puStack_74;
  float local_64;
  undefined1 local_60 [16];
  undefined1 local_50 [16];
  undefined4 local_40 [4];
  float local_30;
  float local_2c;
  
  if (*in_ECX != 0) {
    puStack_74 = local_40;
    puStack_78 = (undefined4 *)0x10014b2c;
    CEntity::GetMatrix();
    puStack_74 = (undefined4 *)local_60;
    puStack_78 = local_40;
    uStack_7c = 0x10014b3b;
    game::MatrixToQuaternion();
    uStack_7c = 0x3f400000;
    puStack_80 = local_60;
    iStack_84 = (int)in_ECX + 0xd7;
    puStack_88 = local_50;
    puStack_8c = (undefined4 *)0x10014b56;
    game::Slerp();
    puStack_8c = local_40;
    puStack_90 = local_50;
    uStack_94 = 0x10014b65;
    game::QuaternionToMatrix();
    puVar2 = local_40;
    puVar3 = auStack_b0;
    for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar3 = *puVar2;
      puVar2 = puVar2 + 1;
      puVar3 = puVar3 + 1;
    }
    CEntity::SetMatrix();
    fVar4 = (float10)fpatan(-(float10)local_30,(float10)local_2c);
    local_64 = (float)(fVar4 * (float10)57.295776);
    if ((float10)0.0 <= fVar4 * (float10)57.295776) {
      if (360.0 <= local_64) {
        local_64 = local_64 - 360.0;
      }
    }
    else {
      local_64 = local_64 + 360.0;
    }
    puStack_74 = (undefined4 *)local_64;
    puStack_78 = (undefined4 *)0x10014bd2;
    CPlayerPed::ForceTargetRotation();
  }
  return;
}

/* ---- 10014be0 CRemotePlayer::UpdateOnFootTarget  size=101  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::UpdateOnFootTarget(undefined4 *param_1,undefined4 *param_2)

{
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 0x114) = *param_1;
  *(undefined4 *)(in_ECX + 0x118) = param_1[1];
  *(undefined4 *)(in_ECX + 0x11c) = param_1[2];
  *(undefined4 *)(in_ECX + 0x120) = *param_2;
  *(undefined4 *)(in_ECX + 0x124) = param_2[1];
  *(undefined4 *)(in_ECX + 0x128) = param_2[2];
  CEntity::SetMoveSpeedVector
            (*(undefined4 *)(in_ECX + 0x120),*(undefined4 *)(in_ECX + 0x124),
             *(undefined4 *)(in_ECX + 0x128));
  return;
}

/* ---- 10014c50 CRemotePlayer::UpdateInCarPositionAndSpeed  size=757  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CRemotePlayer::UpdateInCarPositionAndSpeed(void)

{
  int iVar1;
  int in_ECX;
  undefined4 *puVar2;
  undefined4 *puVar3;
  float10 fVar4;
  undefined4 auStack_9c [9];
  undefined4 uStack_78;
  undefined4 uStack_74;
  float fStack_70;
  undefined4 uStack_6c;
  float local_68;
  float local_64;
  float *local_60;
  float local_50;
  float local_4c;
  float local_48;
  float local_44;
  undefined4 local_40 [12];
  float local_10;
  float local_c;
  float local_8;
  
  local_4c = 0.0;
  local_48 = 0.0;
  local_44 = 0.0;
  if (*(int *)(in_ECX + 4) == 0) {
    return;
  }
  local_60 = (float *)local_40;
  local_64 = 2.5499713e-29;
  CEntity::GetMatrix();
  local_60 = (float *)0x10014c8d;
  iVar1 = CEntity::Unk_1009ECC0();
  if (iVar1 == 0) {
    local_10 = (float)*(undefined4 *)(in_ECX + 300);
    local_c = (float)*(undefined4 *)(in_ECX + 0x130);
    local_8 = (float)*(undefined4 *)(in_ECX + 0x134);
    puVar2 = local_40;
    puVar3 = auStack_9c;
    for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar3 = *puVar2;
      puVar2 = puVar2 + 1;
      puVar3 = puVar3 + 1;
    }
    CEntity::SetMatrix();
    return;
  }
  local_64 = *(float *)(in_ECX + 300);
  local_60 = (float *)local_10;
  local_68 = 2.5500002e-29;
  fVar4 = (float10)game::FloatDifference();
  *(float *)(in_ECX + 400) = (float)fVar4;
  uStack_6c = *(undefined4 *)(in_ECX + 0x130);
  local_68 = local_c;
  fStack_70 = 2.550007e-29;
  fVar4 = (float10)game::FloatDifference();
  *(float *)(in_ECX + 0x194) = (float)fVar4;
  uStack_74 = *(undefined4 *)(in_ECX + 0x134);
  fStack_70 = local_8;
  uStack_78 = 0x10014d13;
  fVar4 = (float10)game::FloatDifference();
  *(float *)(in_ECX + 0x198) = (float)fVar4;
  if (((*(float *)(in_ECX + 400) < 0.05 != (*(float *)(in_ECX + 400) == 0.05)) &&
      (*(float *)(in_ECX + 0x194) < 0.05 != (*(float *)(in_ECX + 0x194) == 0.05))) &&
     (fVar4 < (float10)0.05 != (fVar4 == (float10)0.05))) {
    return;
  }
  local_50 = 0.5;
  local_60 = (float *)0x10014d67;
  iVar1 = CVehicle::GetVehicleSubtype();
  if (iVar1 != 4) {
    local_60 = (float *)0x10014d74;
    iVar1 = CVehicle::GetVehicleSubtype();
    if (iVar1 != 5) {
      local_60 = (float *)0x10014d81;
      iVar1 = CVehicle::GetVehicleSubtype();
      if (iVar1 != 3) goto LAB_10014d8e;
    }
  }
  local_50 = 2.0;
LAB_10014d8e:
  if (((*(float *)(in_ECX + 400) <= 8.0) && (*(float *)(in_ECX + 0x194) <= 8.0)) &&
     (*(float *)(in_ECX + 0x198) <= local_50)) {
    local_60 = &local_4c;
    local_64 = 2.550075e-29;
    CEntity::GetMoveSpeedVector();
    if (0.05 < *(float *)(in_ECX + 400)) {
      local_4c = (*(float *)(in_ECX + 300) - local_10) * _g_100FE49C + local_4c;
    }
    if (0.05 < *(float *)(in_ECX + 0x194)) {
      local_48 = (*(float *)(in_ECX + 0x130) - local_c) * _g_100FE49C + local_48;
    }
    if (0.05 < *(float *)(in_ECX + 0x198)) {
      local_44 = (*(float *)(in_ECX + 0x134) - local_8) * _g_100FE49C + local_44;
    }
    local_60 = (float *)0x0;
    local_64 = local_4c;
    local_68 = 2.5501175e-29;
    fVar4 = (float10)game::FloatDifference();
    if (fVar4 <= (float10)0.01) {
      local_60 = (float *)0x0;
      local_64 = local_48;
      local_68 = 2.550126e-29;
      fVar4 = (float10)game::FloatDifference();
      if (fVar4 <= (float10)0.01) {
        local_60 = (float *)0x0;
        local_64 = local_44;
        local_68 = 2.5501344e-29;
        fVar4 = (float10)game::FloatDifference();
        if (fVar4 <= (float10)0.01) {
          return;
        }
      }
    }
    local_68 = local_4c;
    local_64 = local_48;
    local_60 = (float *)local_44;
    uStack_6c = 0x10014ed8;
    CEntity::SetMoveSpeedVector();
    return;
  }
  local_10 = (float)*(undefined4 *)(in_ECX + 300);
  local_c = (float)*(undefined4 *)(in_ECX + 0x130);
  local_8 = (float)*(undefined4 *)(in_ECX + 0x134);
  puVar2 = local_40;
  puVar3 = auStack_9c;
  for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  CEntity::SetMatrix();
  local_68 = *(float *)(in_ECX + 0x138);
  local_64 = *(float *)(in_ECX + 0x13c);
  local_60 = *(float **)(in_ECX + 0x140);
  uStack_6c = 0x10014f3e;
  CEntity::SetMoveSpeedVector();
  return;
}

/* ---- 10014f50 CRemotePlayer::UpdateInCarRotation  size=366  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::UpdateInCarRotation(void)

{
  int in_ECX;
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 auStack_b8 [6];
  undefined4 uStack_a0;
  undefined1 *puStack_9c;
  undefined4 *puStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  int iStack_8c;
  undefined1 *puStack_88;
  float local_84;
  undefined4 *local_80;
  float *local_7c;
  float local_6c;
  float local_68;
  float local_64;
  undefined1 local_60 [16];
  undefined1 local_50 [16];
  undefined4 local_40 [16];
  
  local_6c = 0.0;
  local_68 = 0.0;
  local_64 = 0.0;
  if (*(int *)(in_ECX + 4) != 0) {
    if (g_100FE4A0 != 0) {
      local_7c = &local_6c;
      local_80 = (undefined4 *)0x10014f92;
      CEntity::GetTurnSpeedVector();
      if (local_6c <= 0.02) {
        if (local_6c < -0.02) {
          local_6c = -0.02;
        }
      }
      else {
        local_6c = 0.02;
      }
      if (local_68 <= 0.02) {
        if (local_68 < -0.02) {
          local_68 = -0.02;
        }
      }
      else {
        local_68 = 0.02;
      }
      if (local_64 <= 0.02) {
        if (local_64 < -0.02) {
          local_64 = -0.02;
        }
      }
      else {
        local_64 = 0.02;
      }
      local_84 = local_6c;
      local_80 = (undefined4 *)local_68;
      local_7c = (float *)local_64;
      puStack_88 = (undefined1 *)0x1001504f;
      CEntity::SetTurnSpeedVector();
    }
    local_7c = (float *)local_40;
    local_80 = (undefined4 *)0x1001505c;
    CEntity::GetMatrix();
    local_7c = (float *)local_50;
    local_80 = local_40;
    local_84 = 2.5502716e-29;
    game::MatrixToQuaternion2();
    local_84 = 0.75;
    puStack_88 = local_50;
    iStack_8c = in_ECX + 0x19c;
    puStack_90 = local_60;
    puStack_94 = (undefined1 *)0x10015086;
    game::Slerp();
    puStack_94 = local_60;
    puStack_98 = (undefined4 *)0x10015090;
    game::NormalizeQuaternion();
    puStack_98 = local_40;
    puStack_9c = local_60;
    uStack_a0 = 0x1001509f;
    game::QuaternionToMatrix2();
    puVar2 = local_40;
    puVar3 = auStack_b8;
    for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar3 = *puVar2;
      puVar2 = puVar2 + 1;
      puVar3 = puVar3 + 1;
    }
    CEntity::SetMatrix();
  }
  return;
}

/* ---- 100150c0 CRemotePlayer::UpdateInCarTarget  size=107  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::UpdateInCarTarget(undefined4 param_1,undefined4 *param_2,undefined4 *param_3)

{
  int in_ECX;
  
  game::MatrixToQuaternion2(param_1,in_ECX + 0x19c);
  *(undefined4 *)(in_ECX + 300) = *param_2;
  *(undefined4 *)(in_ECX + 0x130) = param_2[1];
  *(undefined4 *)(in_ECX + 0x134) = param_2[2];
  *(undefined4 *)(in_ECX + 0x138) = *param_3;
  *(undefined4 *)(in_ECX + 0x13c) = param_3[1];
  *(undefined4 *)(in_ECX + 0x140) = param_3[2];
  CEntity::SetMoveSpeedVector(*param_3,param_3[1],param_3[2]);
  return;
}

/* ---- 10015130 CRemotePlayer::UpdateTrainDriving  size=250  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::UpdateTrainDriving(int param_1,undefined4 *param_2,undefined4 param_3)

{
  int *in_ECX;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined1 local_40 [48];
  float local_10;
  float local_c;
  
  if ((*in_ECX != 0) && (in_ECX[1] != 0)) {
    CEntity::GetMatrix(local_40);
    if (*(float *)(param_1 + 0x30) < local_10) {
      local_10 = local_10 - *(float *)(param_1 + 0x30);
    }
    else {
      local_10 = *(float *)(param_1 + 0x30) - local_10;
    }
    if (*(float *)(param_1 + 0x34) < local_c) {
      local_c = local_c - *(float *)(param_1 + 0x34);
    }
    else {
      local_c = *(float *)(param_1 + 0x34) - local_c;
    }
    if ((10.0 < local_c) || (10.0 < local_10)) {
      CEntity::Teleport(*(undefined4 *)(param_1 + 0x30),*(undefined4 *)(param_1 + 0x34),
                        *(undefined4 *)(param_1 + 0x38));
    }
    CEntity::GetMoveSpeedVector(&local_4c);
    local_4c = *param_2;
    local_48 = param_2[1];
    local_44 = param_2[2];
    CEntity::SetMoveSpeedVector(local_4c,local_48,local_44);
    CVehicle::SetTrainSpeed(param_3);
  }
  return;
}

/* ---- 10015230 CRemotePlayer::StoreAimFullSyncData  size=334  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::StoreAimFullSyncData(undefined1 *param_1)

{
  int iVar1;
  byte bVar2;
  int *in_ECX;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  if (*in_ECX != 0) {
    game::SetPlayerCameraMode(*param_1,*(undefined1 *)(*in_ECX + 0x2b0));
    local_3c = *(undefined4 *)(param_1 + 1);
    local_38 = *(undefined4 *)(param_1 + 5);
    local_34 = *(undefined4 *)(param_1 + 9);
    local_48 = 0;
    local_44 = 0;
    local_40 = 0;
    local_30 = local_3c;
    local_2c = local_38;
    local_28 = local_34;
    game::CalcCameraUp(&local_3c,&local_48);
    local_c = local_48;
    local_24 = *(undefined4 *)(param_1 + 0xd);
    local_8 = local_44;
    local_20 = *(undefined4 *)(param_1 + 0x11);
    local_4 = local_40;
    local_1c = *(undefined4 *)(param_1 + 0x15);
    local_18 = local_24;
    local_14 = local_20;
    local_10 = local_1c;
    CPlayerPed::SetCameraAim(&local_30);
    CPlayerPed::SetAimZ(*(undefined4 *)(param_1 + 0x19));
    game::SetPlayerCameraZoomAspect
              (*(undefined1 *)(*in_ECX + 0x2b0),(float)(param_1[0x1d] & 0x3f) * 0.015873017,
               (float)(byte)param_1[0x1e] * 0.003921569);
    iVar1 = CPlayerPed::GetCurrentWeaponSlot();
    bVar2 = (byte)param_1[0x1d] >> 6;
    if (bVar2 == 3) {
      *(undefined4 *)(iVar1 + 4) = 2;
      return;
    }
    if (bVar2 != 2) {
      *(uint *)(iVar1 + 8) = (uint)((byte)param_1[0x1d] >> 6);
      return;
    }
    if (*(uint *)(iVar1 + 8) < 2) {
      *(undefined4 *)(iVar1 + 8) = 2;
    }
  }
  return;
}

/* ---- 10015380 CRemotePlayer::StoreUnoccupiedSyncData  size=947  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CRemotePlayer::StoreUnoccupiedSyncData(ushort *param_1)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  ushort uVar3;
  char cVar4;
  int iVar5;
  int in_ECX;
  int iVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  float10 fVar9;
  undefined4 auStack_a0 [12];
  undefined4 uStack_70;
  float local_6c;
  float local_68;
  float *local_64;
  float local_4c;
  float local_48;
  float local_44;
  undefined4 local_40 [4];
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  float local_10;
  float local_c;
  float local_8;
  
  uVar3 = *param_1;
  if (((uVar3 != 0) && (uVar3 != 0xffff)) &&
     (iVar5 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc), iVar5 != 0)) {
    if ((uVar3 < 2000) && (*(int *)(iVar5 + 0x3074 + (uint)uVar3 * 4) != 0)) {
      iVar6 = *(int *)(iVar5 + 0x1134 + (uint)uVar3 * 4);
    }
    else {
      iVar6 = 0;
    }
    *(undefined2 *)(iVar5 + 0x8e34 + (uint)uVar3 * 2) = *(undefined2 *)(in_ECX + 8);
    if (iVar6 != 0) {
      local_64 = (float *)0x100153f6;
      iVar5 = CVehicle::Unk_100B6850();
      if (iVar5 == 0) {
        local_64 = (float *)0x10015405;
        iVar5 = CVehicle::GetTractor();
        if (iVar5 == 0) {
          local_64 = (float *)((int)param_1 + 0xf);
          local_68 = 2.5505542e-29;
          cVar4 = game::IsValidNormal();
          if (cVar4 != '\0') {
            local_68 = 2.5505602e-29;
            local_64 = (float *)((int)param_1 + 3);
            cVar4 = game::IsValidNormal();
            if (cVar4 != '\0') {
              puVar7 = (undefined4 *)((int)param_1 + 0x1b);
              local_68 = 2.5505662e-29;
              local_64 = (float *)puVar7;
              cVar4 = game::IsValidPosition();
              if (cVar4 != '\0') {
                puVar1 = (undefined4 *)((int)param_1 + 0x27);
                local_68 = 2.5505734e-29;
                local_64 = (float *)puVar1;
                cVar4 = game::IsValidSpeed();
                if (cVar4 != '\0') {
                  puVar2 = (undefined4 *)((int)param_1 + 0x33);
                  local_68 = 2.5505806e-29;
                  local_64 = (float *)puVar2;
                  cVar4 = game::IsValidSpeed();
                  if (cVar4 != '\0') {
                    local_64 = (float *)local_40;
                    local_68 = 2.5505876e-29;
                    CEntity::GetMatrix();
                    local_30 = *(undefined4 *)((int)param_1 + 0xf);
                    local_2c = *(undefined4 *)((int)param_1 + 0x13);
                    local_28 = *(undefined4 *)((int)param_1 + 0x17);
                    local_40[0] = *(undefined4 *)((int)param_1 + 3);
                    local_40[1] = *(undefined4 *)((int)param_1 + 7);
                    local_68 = (float)*puVar7;
                    local_40[2] = *(undefined4 *)((int)param_1 + 0xb);
                    local_64 = (float *)local_10;
                    local_6c = 2.5506038e-29;
                    fVar9 = (float10)game::FloatDifference();
                    if (fVar9 < (float10)0.1 != (fVar9 == (float10)0.1)) {
                      local_68 = *(float *)((int)param_1 + 0x1f);
                      local_64 = (float *)local_c;
                      local_6c = 2.5506128e-29;
                      fVar9 = (float10)game::FloatDifference();
                      if (fVar9 < (float10)0.1 != (fVar9 == (float10)0.1)) {
                        local_68 = *(float *)((int)param_1 + 0x23);
                        local_64 = (float *)local_8;
                        local_6c = 2.550622e-29;
                        fVar9 = (float10)game::FloatDifference();
                        if (fVar9 < (float10)0.1 != (fVar9 == (float10)0.1)) {
                          return;
                        }
                      }
                    }
                    local_68 = (float)*puVar7;
                    local_64 = (float *)local_10;
                    local_6c = 2.5506318e-29;
                    fVar9 = (float10)game::FloatDifference();
                    if (fVar9 <= (float10)6.0) {
                      local_68 = *(float *)((int)param_1 + 0x1f);
                      local_64 = (float *)local_c;
                      local_6c = 2.550642e-29;
                      fVar9 = (float10)game::FloatDifference();
                      if (fVar9 <= (float10)6.0) {
                        local_68 = *(float *)((int)param_1 + 0x23);
                        local_64 = (float *)local_8;
                        local_6c = 2.5506523e-29;
                        fVar9 = (float10)game::FloatDifference();
                        if (fVar9 <= (float10)3.0) {
                          puVar7 = local_40;
                          puVar8 = auStack_a0;
                          for (iVar5 = 0x10; iVar5 != 0; iVar5 = iVar5 + -1) {
                            *puVar8 = *puVar7;
                            puVar7 = puVar7 + 1;
                            puVar8 = puVar8 + 1;
                          }
                          CEntity::SetMatrix();
                          local_6c = (float)*puVar1;
                          local_68 = *(float *)((int)param_1 + 0x2b);
                          local_64 = *(float **)((int)param_1 + 0x2f);
                          uStack_70 = 0x100155a7;
                          CEntity::SetMoveSpeedVector();
                          local_6c = (float)*puVar2;
                          local_68 = *(float *)((int)param_1 + 0x37);
                          local_64 = *(float **)((int)param_1 + 0x3b);
                          uStack_70 = 0x100155c7;
                          CEntity::SetTurnSpeedVector();
                          local_64 = &local_4c;
                          local_4c = 0.0;
                          local_48 = 0.0;
                          local_44 = 0.0;
                          local_68 = 2.5506953e-29;
                          CEntity::GetMoveSpeedVector();
                          local_68 = *(float *)((int)param_1 + 0x1b);
                          local_64 = (float *)local_10;
                          local_6c = 2.5506995e-29;
                          fVar9 = (float10)game::FloatDifference();
                          if ((float10)0.05 < fVar9) {
                            local_4c = (*(float *)((int)param_1 + 0x1b) - local_10) * _g_100FE49C +
                                       local_4c;
                          }
                          local_68 = *(float *)((int)param_1 + 0x1f);
                          local_64 = (float *)local_c;
                          local_6c = 2.550715e-29;
                          fVar9 = (float10)game::FloatDifference();
                          if ((float10)0.05 < fVar9) {
                            local_48 = (*(float *)((int)param_1 + 0x1f) - local_c) * _g_100FE49C +
                                       local_48;
                          }
                          local_68 = *(float *)((int)param_1 + 0x23);
                          local_64 = (float *)local_8;
                          local_6c = 2.5507302e-29;
                          fVar9 = (float10)game::FloatDifference();
                          if ((float10)0.05 < fVar9) {
                            local_44 = (*(float *)((int)param_1 + 0x23) - local_8) * _g_100FE49C +
                                       local_44;
                          }
                          local_6c = local_4c;
                          local_68 = local_48;
                          local_64 = (float *)local_44;
                          uStack_70 = 0x100156a4;
                          CEntity::SetMoveSpeedVector();
                          *(undefined4 *)(iVar6 + 0x83) = 1;
                          return;
                        }
                      }
                    }
                    local_10 = (float)*puVar7;
                    local_c = (float)*(undefined4 *)((int)param_1 + 0x1f);
                    local_8 = (float)*(undefined4 *)((int)param_1 + 0x23);
                    puVar7 = local_40;
                    puVar8 = auStack_a0;
                    for (iVar5 = 0x10; iVar5 != 0; iVar5 = iVar5 + -1) {
                      *puVar8 = *puVar7;
                      puVar7 = puVar7 + 1;
                      puVar8 = puVar8 + 1;
                    }
                    CEntity::SetMatrix();
                    local_6c = (float)*puVar1;
                    local_68 = *(float *)((int)param_1 + 0x2b);
                    local_64 = *(float **)((int)param_1 + 0x2f);
                    uStack_70 = 0x10015709;
                    CEntity::SetMoveSpeedVector();
                    local_6c = (float)*puVar2;
                    local_68 = *(float *)((int)param_1 + 0x37);
                    local_64 = *(float **)((int)param_1 + 0x3b);
                    uStack_70 = 0x10015729;
                    CEntity::SetTurnSpeedVector();
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  return;
}

/* ---- 10015740 CRemotePlayer::StoreTrailerFullSyncData  size=779  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::StoreTrailerFullSyncData(ushort *param_1)

{
  ushort uVar1;
  int iVar2;
  int in_ECX;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  float10 fVar6;
  undefined4 auStack_9c [11];
  undefined4 uStack_70;
  undefined4 uStack_6c;
  float local_68;
  ushort *local_64;
  float *local_60;
  float local_4c;
  float local_48;
  float local_44;
  undefined4 local_40 [12];
  float local_10;
  float local_c;
  float local_8;
  
  uVar1 = *param_1;
  if ((uVar1 != 0) && (uVar1 != 0xffff)) {
    iVar3 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
    if ((uVar1 < 2000) && (*(int *)(iVar3 + 0x3074 + (uint)uVar1 * 4) != 0)) {
      iVar3 = *(int *)(iVar3 + 0x1134 + (uint)uVar1 * 4);
    }
    else {
      iVar3 = 0;
    }
    if ((*(int *)(in_ECX + 4) != 0) && (iVar3 != 0)) {
      local_60 = (float *)0x100157a9;
      iVar2 = CVehicle::Unk_100B74E0();
      if (iVar2 == 0) {
        local_60 = (float *)0x100157b4;
        iVar2 = CVehicle::Unk_100B7540();
        if (iVar2 == 0) {
          return;
        }
      }
      local_60 = (float *)0x100157c3;
      iVar2 = CVehicle::GetTrailer();
      if (iVar2 != iVar3) {
        local_64 = (ushort *)0x100157cf;
        local_60 = (float *)iVar3;
        CVehicle::SetTrailer();
        local_60 = (float *)0x100157d6;
        CVehicle::Unk_100B7380();
      }
      local_60 = (float *)local_40;
      local_64 = (ushort *)0x100157e2;
      CEntity::GetMatrix();
      local_60 = (float *)local_40;
      local_64 = param_1 + 7;
      local_68 = 2.550851e-29;
      game::QuaternionToMatrix();
      uStack_6c = *(undefined4 *)(param_1 + 1);
      local_68 = local_10;
      uStack_70 = 0x100157fe;
      fVar6 = (float10)game::FloatDifference();
      if (fVar6 < (float10)0.5 != (fVar6 == (float10)0.5)) {
        local_64 = *(ushort **)(param_1 + 3);
        local_60 = (float *)local_c;
        local_68 = 2.550864e-29;
        fVar6 = (float10)game::FloatDifference();
        if (fVar6 < (float10)0.5 != (fVar6 == (float10)0.5)) {
          local_64 = *(ushort **)(param_1 + 5);
          local_60 = (float *)local_8;
          local_68 = 2.550873e-29;
          fVar6 = (float10)game::FloatDifference();
          if (fVar6 < (float10)0.5 != (fVar6 == (float10)0.5)) {
            return;
          }
        }
      }
      local_64 = *(ushort **)(param_1 + 1);
      local_60 = (float *)local_10;
      local_68 = 2.5508834e-29;
      fVar6 = (float10)game::FloatDifference();
      if (fVar6 <= (float10)6.0) {
        local_64 = *(ushort **)(param_1 + 3);
        local_60 = (float *)local_c;
        local_68 = 2.5508936e-29;
        fVar6 = (float10)game::FloatDifference();
        if (fVar6 <= (float10)6.0) {
          local_64 = *(ushort **)(param_1 + 5);
          local_60 = (float *)local_8;
          local_68 = 2.5509038e-29;
          fVar6 = (float10)game::FloatDifference();
          if (fVar6 <= (float10)3.0) {
            puVar4 = local_40;
            puVar5 = auStack_9c;
            for (iVar3 = 0x10; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar5 = *puVar4;
              puVar4 = puVar4 + 1;
              puVar5 = puVar5 + 1;
            }
            CEntity::SetMatrix();
            local_68 = *(float *)(param_1 + 0x15);
            local_64 = *(ushort **)(param_1 + 0x17);
            local_60 = *(float **)(param_1 + 0x19);
            uStack_6c = 0x100158ea;
            CEntity::SetTurnSpeedVector();
            local_60 = &local_4c;
            local_4c = 0.0;
            local_48 = 0.0;
            local_44 = 0.0;
            local_64 = (ushort *)0x1001590e;
            CEntity::GetMoveSpeedVector();
            local_64 = *(ushort **)(param_1 + 1);
            local_60 = (float *)local_10;
            local_68 = 2.5509412e-29;
            fVar6 = (float10)game::FloatDifference();
            if ((float10)0.05 < fVar6) {
              local_4c = (*(float *)(param_1 + 1) - local_10) * 0.025 + local_4c;
            }
            local_64 = *(ushort **)(param_1 + 3);
            local_60 = (float *)local_c;
            local_68 = 2.5509565e-29;
            fVar6 = (float10)game::FloatDifference();
            if ((float10)0.05 < fVar6) {
              local_48 = (*(float *)(param_1 + 3) - local_c) * 0.025 + local_48;
            }
            local_64 = *(ushort **)(param_1 + 5);
            local_60 = (float *)local_8;
            local_68 = 2.550972e-29;
            fVar6 = (float10)game::FloatDifference();
            if ((float10)0.05 < fVar6) {
              local_44 = (*(float *)(param_1 + 5) - local_8) * 0.025 + local_44;
            }
            local_68 = local_4c;
            local_64 = (ushort *)local_48;
            local_60 = (float *)local_44;
            uStack_6c = 0x100159c7;
            CEntity::SetMoveSpeedVector();
            return;
          }
        }
      }
      local_10 = (float)*(undefined4 *)(param_1 + 1);
      local_c = (float)*(undefined4 *)(param_1 + 3);
      local_8 = (float)*(undefined4 *)(param_1 + 5);
      puVar4 = local_40;
      puVar5 = auStack_9c;
      for (iVar3 = 0x10; iVar3 != 0; iVar3 = iVar3 + -1) {
        *puVar5 = *puVar4;
        puVar4 = puVar4 + 1;
        puVar5 = puVar5 + 1;
      }
      CEntity::SetMatrix();
      local_68 = *(float *)(param_1 + 0xf);
      local_64 = *(ushort **)(param_1 + 0x11);
      local_60 = *(float **)(param_1 + 0x13);
      uStack_6c = 0x10015a22;
      CEntity::SetMoveSpeedVector();
      local_68 = *(float *)(param_1 + 0x15);
      local_64 = *(ushort **)(param_1 + 0x17);
      local_60 = *(float **)(param_1 + 0x19);
      uStack_6c = 0x10015a41;
      CEntity::SetTurnSpeedVector();
    }
  }
  return;
}

/* ---- 10015a50 CRemotePlayer::ResetAllSyncAttributes  size=238  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::ResetAllSyncAttributes(void)

{
  undefined4 uVar1;
  int in_ECX;
  int iVar2;
  undefined4 *puVar3;
  
  *(undefined2 *)(in_ECX + 10) = 0;
  *(undefined4 *)(in_ECX + 0x1b0) = 0;
  *(undefined4 *)(in_ECX + 0x1ac) = 0;
  *(undefined4 *)(in_ECX + 4) = 0;
  *(undefined1 *)(in_ECX + 0x10b) = 0;
  *(undefined4 *)(in_ECX + 0x110) = 0;
  *(undefined4 *)(in_ECX + 0x1ed) = 0;
  *(undefined4 *)(in_ECX + 0x1f1) = 0;
  *(undefined4 *)(in_ECX + 0x1f5) = 0;
  *(undefined1 *)(in_ECX + 0x18) = 0;
  *(undefined4 *)(in_ECX + 0x1c0) = 0;
  *(undefined4 *)(in_ECX + 0x1d1) = 2;
  puVar3 = (undefined4 *)(in_ECX + 0xc5);
  for (iVar2 = 0x11; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  puVar3 = (undefined4 *)(in_ECX + 0x19);
  for (iVar2 = 0xf; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  *(undefined2 *)puVar3 = 0;
  *(undefined1 *)((int)puVar3 + 2) = 0;
  *(undefined4 *)(in_ECX + 0xad) = 0;
  *(undefined4 *)(in_ECX + 0xb1) = 0;
  *(undefined4 *)(in_ECX + 0xb5) = 0;
  *(undefined4 *)(in_ECX + 0xb9) = 0;
  *(undefined4 *)(in_ECX + 0xbd) = 0;
  *(undefined4 *)(in_ECX + 0xc1) = 0;
  *(undefined4 *)(in_ECX + 0x8e) = 0;
  *(undefined4 *)(in_ECX + 0x92) = 0;
  *(undefined4 *)(in_ECX + 0x96) = 0;
  *(undefined4 *)(in_ECX + 0x9a) = 0;
  *(undefined4 *)(in_ECX + 0x9e) = 0;
  *(undefined4 *)(in_ECX + 0xa2) = 0;
  *(undefined4 *)(in_ECX + 0xa6) = 0;
  *(undefined2 *)(in_ECX + 0xaa) = 0;
  *(undefined1 *)(in_ECX + 0xac) = 0;
  *(undefined4 *)(in_ECX + 0x1d5) = 0;
  *(undefined4 *)(in_ECX + 0x1d9) = 0;
  *(undefined4 *)(in_ECX + 0x1dd) = 0;
  if (*(int *)(in_ECX + 0x1f9) != 0) {
    CGame::DisableMarker(*(int *)(in_ECX + 0x1f9));
    *(undefined4 *)(in_ECX + 0x1f9) = 0;
  }
  *(undefined4 *)(in_ECX + 0x1e9) = 0;
  if (g_pNetGame != 0) {
    uVar1 = RakNet::GetTime();
    *(undefined4 *)(in_ECX + 0x1c9) = uVar1;
  }
  return;
}

/* ---- 10015bb0 CRemotePlayer::GetDistanceFromCamera  size=38  callers=2  [reversed] ----
 */
/* samp-re: reversed */

float10 CRemotePlayer::GetDistanceFromCamera(void)

{
  int *in_ECX;
  float10 fVar1;
  
  if (*in_ECX != 0) {
    fVar1 = (float10)CEntity::GetDistanceFromCamera();
    return fVar1;
  }
  return (float10)10000.0;
}

/* ---- 10015be0 CRemotePlayer::SetColor  size=18  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::SetColor(undefined4 param_1)

{
  int in_ECX;
  
  game::SetPlayerColor(*(undefined2 *)(in_ECX + 8),param_1);
  return;
}

/* ---- 10015c10 CRemotePlayer::GetColorAsARGB  size=19  callers=3  [reversed] ----
 */
/* samp-re: reversed */

uint CRemotePlayer::GetColorAsARGB(void)

{
  uint uVar1;
  int in_ECX;
  
  uVar1 = game::GetPlayerColor(*(undefined2 *)(in_ECX + 8));
  return uVar1 >> 8 | 0xff000000;
}

/* ---- 10015c30 CRemotePlayer::PutInVehicle  size=132  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::PutInVehicle(ushort param_1,undefined4 param_2)

{
  int iVar1;
  int *in_ECX;
  
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  if ((param_1 < 2000) && (*(int *)(iVar1 + 0x3074 + (uint)param_1 * 4) != 0)) {
    iVar1 = *(int *)(iVar1 + 0x1134 + (uint)param_1 * 4);
  }
  else {
    iVar1 = 0;
  }
  if ((*in_ECX != 0) && (iVar1 != 0)) {
    iVar1 = CPlayerPed::Unk_100AB5E0();
    if (iVar1 == 0) {
      iVar1 = CVehiclePool::GetRefFromId(param_1);
      if ((iVar1 != 0) && (iVar1 != 0xffff)) {
        CPlayerPed::SetKeys(0,0,0);
        CPlayerPed::PutDirectlyInVehicle(iVar1,param_2);
      }
    }
  }
  return;
}

/* ---- 10015cc0 CRemotePlayer::RemoveFromVehicle  size=41  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::RemoveFromVehicle(void)

{
  int iVar1;
  int *in_ECX;
  
  if (*in_ECX != 0) {
    iVar1 = CPlayerPed::Unk_100AB5E0();
    if (iVar1 != 0) {
      CPlayerPed::SetKeys(0,0,0);
      CPlayerPed::RemoveFromVehicle();
      return;
    }
  }
  return;
}

/* ---- 10015cf0 CRemotePlayer::CheckCarJack  size=180  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::CheckCarJack(char param_1,char param_2)

{
  short sVar1;
  int iVar2;
  undefined4 uVar3;
  int in_ECX;
  undefined1 local_40 [48];
  undefined4 local_10;
  undefined4 local_c;
  float local_8;
  
  if ((((param_1 == '\x13') && (param_2 == '\x11')) && (iVar2 = CGame::FindPlayerPed(), iVar2 != 0))
     && ((iVar2 = CPlayerPed::Unk_100AB5E0(), iVar2 != 0 &&
         (iVar2 = CPlayerPed::IsAPassenger(), iVar2 == 0)))) {
    uVar3 = CPlayerPed::GetGtaVehicle();
    sVar1 = CVehiclePool::FindIDFromGtaPtr(uVar3);
    if (sVar1 == *(short *)(in_ECX + 10)) {
      CEntity::GetMatrix(local_40);
      CPlayerPed::Unk_100ABCE0(local_10,local_c,local_8 + 1.0);
      CGame::DisplayGameText("~r~Car Jacked~w~!",1000,5);
    }
  }
  return;
}

/* ---- 10015db0 CRemotePlayer::GetUnk1D1  size=52  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CRemotePlayer::GetUnk1D1(void)

{
  int iVar1;
  int *in_ECX;
  
  if (*in_ECX != 0) {
    iVar1 = CEntity::Unk_1009ECC0();
    if (iVar1 != 0) {
      iVar1 = CPlayerPed::IsEnteringVehicle();
      if (iVar1 == 0) {
        iVar1 = CPlayerPed::IsExitingVehicle();
        if (iVar1 == 0) {
          return *(undefined4 *)((int)in_ECX + 0x1d1);
        }
      }
    }
  }
  return 0;
}

/* ---- 10015df0 CRemotePlayer::StoreBulletSyncData  size=532  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::StoreBulletSyncData(char *param_1)

{
  char cVar1;
  short sVar2;
  undefined2 uVar3;
  char cVar4;
  int iVar5;
  int *piVar6;
  int *in_ECX;
  undefined4 *puVar7;
  undefined4 uVar8;
  undefined4 local_2c [4];
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  float local_10;
  float local_c;
  float local_8;
  undefined4 local_4;
  
  if ((*in_ECX != 0) && (iVar5 = CEntity::Unk_1009ECC0(), iVar5 != 0)) {
    uVar8 = *(undefined4 *)(param_1 + 0xb);
    puVar7 = local_2c;
    for (iVar5 = 0xb; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar7 = 0;
      puVar7 = puVar7 + 1;
    }
    local_2c[2] = *(undefined4 *)(param_1 + 7);
    local_2c[1] = *(undefined4 *)(param_1 + 3);
    local_18 = *(undefined4 *)(param_1 + 0x13);
    local_c = *(float *)(param_1 + 0x1f);
    local_1c = *(undefined4 *)(param_1 + 0xf);
    local_14 = *(undefined4 *)(param_1 + 0x17);
    cVar1 = *param_1;
    local_10 = *(float *)(param_1 + 0x1b);
    local_8 = *(float *)(param_1 + 0x23);
    local_2c[3] = uVar8;
    if (cVar1 != '\0') {
      if (300.0 < local_10) {
        return;
      }
      if (local_10 < -300.0) {
        return;
      }
      if (300.0 < local_c) {
        return;
      }
      if (local_c < -300.0) {
        return;
      }
      if (300.0 < local_8) {
        return;
      }
      if (local_8 < -300.0) {
        return;
      }
      if (cVar1 == '\x01') {
        iVar5 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
        if (iVar5 != 0) {
          sVar2 = *(short *)(param_1 + 1);
          uVar8 = CONCAT22((short)((uint)puVar7 >> 0x10),sVar2);
          if (sVar2 == *(short *)(iVar5 + 0x2f1c)) {
            iVar5 = CGame::FindPlayerPed();
            local_4 = *(undefined4 *)(iVar5 + 0x2a4);
          }
          else {
            if (sVar2 == (short)in_ECX[2]) {
              return;
            }
            iVar5 = CPlayerPool::GetSlotState(uVar8);
            if (iVar5 != 0) {
              piVar6 = (int *)CPlayerPool::GetAt(uVar8);
              if (*piVar6 != 0) {
                local_4 = *(undefined4 *)(*piVar6 + 0x2a4);
              }
            }
          }
        }
      }
      else if ((cVar1 == '\x02') && (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc) != 0)) {
        uVar3 = *(undefined2 *)(param_1 + 1);
        iVar5 = CVehiclePool::GetSlotState(uVar3);
        if (iVar5 != 0) {
          iVar5 = CVehiclePool::GetAt(uVar3);
          local_4 = *(undefined4 *)(iVar5 + 0x4c);
        }
      }
    }
    iVar5 = CEntity::Unk_1009ECC0();
    if (iVar5 != 0) {
      cVar1 = param_1[0x27];
      cVar4 = CPlayerPed::GetCurrentWeapon();
      if (cVar4 != cVar1) {
        CPlayerPed::SetArmedWeapon(cVar1,1);
        cVar1 = param_1[0x27];
        cVar4 = CPlayerPed::GetCurrentWeapon();
        if (cVar4 != cVar1) {
          CPlayerPed::GiveWeapon(cVar1,9999);
          CPlayerPed::SetArmedWeapon(param_1[0x27],1);
        }
      }
    }
    CPlayerPed::ProcessBulletData(local_2c);
    CPlayerPed::Unk_100AF1E0();
  }
  return;
}

/* ---- 10016040 CRemotePlayer::CRemotePlayer  size=113  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::CRemotePlayer(void)

{
  DWORD DVar1;
  undefined4 *in_ECX;
  
  *(undefined2 *)((int)in_ECX + 10) = 0;
  *(undefined1 *)((int)in_ECX + 0x10a) = 0;
  *(undefined2 *)(in_ECX + 2) = 0xffff;
  *in_ECX = 0;
  *(undefined1 *)(in_ECX + 0x71) = 0;
  *(undefined1 *)((int)in_ECX + 0x109) = 0xff;
  in_ECX[4] = 1;
  in_ECX[3] = 0;
  in_ECX[5] = 0;
  *(undefined4 *)((int)in_ECX + 0x1f9) = 0;
  *(undefined1 *)(in_ECX + 6) = 0;
  in_ECX[0x43] = 0;
  *(undefined4 *)((int)in_ECX + 0x1cd) = 0;
  DVar1 = GetTickCount();
  *(DWORD *)((int)in_ECX + 0x1e1) = DVar1;
  DVar1 = GetTickCount();
  *(DWORD *)((int)in_ECX + 0x1e5) = DVar1;
  DVar1 = GetTickCount();
  *(DWORD *)((int)in_ECX + 0x1c5) = DVar1;
  ResetAllSyncAttributes();
  return;
}

/* ---- 100160c0 CRemotePlayer::~CRemotePlayer  size=71  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CRemotePlayer::~CRemotePlayer(void)

{
  int *in_ECX;
  
  if (*(int *)((int)in_ECX + 0x1f9) != 0) {
    CGame::DisableMarker(*(int *)((int)in_ECX + 0x1f9));
    *(undefined4 *)((int)in_ECX + 0x1f9) = 0;
  }
  *(undefined4 *)((int)in_ECX + 0x1e9) = 0;
  if (*in_ECX != 0) {
    CGame::RemovePlayer(*in_ECX);
    *in_ECX = 0;
  }
  return;
}

/* ---- 10016110 CRemotePlayer::Process  size=2424  callers=1  [reversed] ----
 * strings: 'VENDING'; 'VEND_EAT_P'; 'CARRY'
 */
/* samp-re: reversed */

void CRemotePlayer::Process(void)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  DWORD DVar4;
  int iVar5;
  int *in_ECX;
  int iVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  bool bVar9;
  bool bVar10;
  undefined4 auStack_e0 [7];
  undefined4 uStack_c4;
  char *pcStack_c0;
  char *pcStack_bc;
  undefined4 uStack_b8;
  undefined4 uStack_b4;
  undefined4 uStack_b0;
  undefined1 *local_ac;
  undefined4 *local_a8;
  undefined4 *local_a4;
  undefined1 local_80 [48];
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_40 [12];
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  if (*in_ECX == 0) {
    return;
  }
  if (*(char *)((int)in_ECX + 0x10a) == '\0') {
    local_a4 = (undefined4 *)0x10016a6b;
    ResetAllSyncAttributes();
    local_a4 = (undefined4 *)*in_ECX;
    local_a8 = (undefined4 *)0x10016a7a;
    CGame::RemovePlayer();
    *in_ECX = 0;
    return;
  }
  local_a4 = (undefined4 *)0x1001613d;
  DVar4 = GetTickCount();
  iVar6 = DVar4 - *(int *)((int)in_ECX + 0x1c5);
  if ((*(char *)((int)in_ECX + 0x10a) == '\x11') && ((char)in_ECX[0x71] == '\x10')) {
    local_a4 = (undefined4 *)0x10016173;
    iVar5 = CPlayerPed::Unk_100AB5E0();
    if (iVar5 != 0) goto LAB_10016314;
    local_a4 = (undefined4 *)0x10016182;
    iVar5 = IsSurfing();
    if (iVar5 == 0) {
      local_a4 = (undefined4 *)((int)in_ECX + 0xeb);
      local_a8 = (undefined4 *)((int)in_ECX + 0xcb);
      local_ac = (undefined1 *)0x1001619b;
      UpdateOnFootTarget();
      local_a4 = (undefined4 *)0x100161a2;
      UpdateOnFootPositionAndSpeed();
    }
    else {
      local_a4 = (undefined4 *)((int)in_ECX + 0xeb);
      local_a8 = (undefined4 *)((int)in_ECX + 0xcb);
      local_ac = (undefined1 *)0x100161b9;
      UpdateOnFootTarget();
    }
    local_a4 = (undefined4 *)0x100161c1;
    iVar5 = CEntity::Unk_1009ECC0();
    if (iVar5 != 0) {
      bVar1 = *(byte *)((int)in_ECX + 0xe9);
      local_a4 = (undefined4 *)0x100161d3;
      bVar2 = CPlayerPed::GetCurrentWeapon();
      if (bVar2 != (bVar1 & 0x3f)) {
        local_a4 = (undefined4 *)0x0;
        local_a8 = (undefined4 *)(bVar1 & 0x3f);
        local_ac = (undefined1 *)0x100161e9;
        CPlayerPed::SetArmedWeapon();
        bVar1 = *(byte *)((int)in_ECX + 0xe9);
        local_a4 = (undefined4 *)0x100161f7;
        bVar2 = CPlayerPed::GetCurrentWeapon();
        if (bVar2 != (bVar1 & 0x3f)) {
          local_a4 = (undefined4 *)0x270f;
          local_a8 = (undefined4 *)(bVar1 & 0x3f);
          local_ac = (undefined1 *)0x10016211;
          CPlayerPed::GiveWeapon();
          local_a4 = (undefined4 *)0x0;
          local_a8 = (undefined4 *)(*(byte *)((int)in_ECX + 0xe9) & 0x3f);
          local_ac = (undefined1 *)0x10016226;
          CPlayerPed::SetArmedWeapon();
        }
      }
    }
    if (*(char *)((int)in_ECX + 0xc9) < '\0') {
      local_a4 = (undefined4 *)0x1001623d;
      cVar3 = CPlayerPed::GetCurrentWeapon();
      if (cVar3 != '\"') {
        local_a4 = (undefined4 *)0x10016249;
        cVar3 = CPlayerPed::GetCurrentWeapon();
        if (cVar3 != '#') {
          local_a4 = (undefined4 *)0x10016255;
          cVar3 = CPlayerPed::GetCurrentWeapon();
          if (cVar3 != '$') goto LAB_10016270;
        }
      }
      local_a4 = (undefined4 *)0xc;
LAB_10016268:
      local_a8 = (undefined4 *)0x10016270;
      CPlayerPed::SetPedStateRaw();
    }
    else {
      local_a4 = (undefined4 *)0x10016262;
      cVar3 = CPlayerPed::GetPedState();
      if (cVar3 == '\f') {
        local_a4 = (undefined4 *)0x1;
        goto LAB_10016268;
      }
    }
LAB_10016270:
    local_a4 = *(undefined4 **)((int)in_ECX + 0x105);
    if ((undefined4 *)in_ECX[0x70] != local_a4) {
      if (local_a4 != (undefined4 *)0x0) {
        local_a8 = (undefined4 *)0x1001628b;
        CPlayerPed::PlayAnimationById();
      }
      if ((*(int *)((int)in_ECX + 0x105) == 0) && (in_ECX[0x70] == 0x1804067c)) {
        local_a4 = (undefined4 *)0xffffffff;
        local_a8 = (undefined4 *)0x0;
        local_ac = (undefined1 *)0x0;
        uStack_b0 = 0;
        uStack_b4 = 0;
        uStack_b8 = 0x40800000;
        pcStack_bc = "VENDING";
        pcStack_c0 = "VEND_EAT_P";
        uStack_c4 = 0x100162bc;
        CPlayerPed::ApplyAnimation();
        *(undefined4 *)((int)in_ECX + 0x105) = 0xffffffff;
      }
      local_a4 = *(undefined4 **)((int)in_ECX + 0x105);
      in_ECX[0x70] = (int)local_a4;
      *(undefined4 *)((int)in_ECX + 0x1cd) = 0;
    }
    if ((*(int *)((int)in_ECX + 0x1cd) == 0) && (local_a4 == (undefined4 *)0x0)) {
      local_a4 = (undefined4 *)0x100162ec;
      iVar5 = CPlayerPed::Unk_100AD1B0();
      if (iVar5 != 0) {
        local_a4 = (undefined4 *)0x0;
        local_a8 = (undefined4 *)0x0;
        local_ac = (undefined1 *)0x0;
        uStack_b0 = 0;
        uStack_b4 = 0;
        uStack_b8 = 0x40800000;
        pcStack_bc = "CARRY";
        pcStack_c0 = "crry_prtial";
        uStack_c4 = 0x1001630c;
        CPlayerPed::ApplyAnimation();
      }
    }
    in_ECX[1] = 0;
LAB_10016636:
    *(undefined1 *)(in_ECX + 0x71) = 0;
  }
  else {
LAB_10016314:
    if ((*(char *)((int)in_ECX + 0x10a) == '\x13') && ((char)in_ECX[0x71] == '\x11')) {
      local_a4 = (undefined4 *)0x10016336;
      iVar5 = CPlayerPed::Unk_100AB5E0();
      if (iVar5 != 0) {
        if (in_ECX[1] == 0) {
          return;
        }
        local_a4 = (undefined4 *)0x1001634e;
        iVar5 = CVehicle::Unk_100B78A0();
        if (iVar5 == 0) {
          return;
        }
        local_a8 = (undefined4 *)0x1001635f;
        local_a4 = (undefined4 *)((int)in_ECX + 0x21);
        game::NormalizeQuaternion();
        local_a8 = (undefined4 *)local_80;
        uStack_b0 = 0x1001636a;
        local_ac = (undefined1 *)((int)in_ECX + 0x21);
        game::QuaternionToMatrix();
        local_50 = *(undefined4 *)((int)in_ECX + 0x31);
        local_4c = *(undefined4 *)((int)in_ECX + 0x35);
        local_48 = *(undefined4 *)((int)in_ECX + 0x39);
        local_a4 = (undefined4 *)0x1001638e;
        iVar5 = CEntity::GetModelIndex();
        if (iVar5 == 0x21a) {
LAB_100163cd:
          local_a4 = (undefined4 *)in_ECX[0x15];
          local_a8 = (undefined4 *)((int)in_ECX + 0x3d);
          local_ac = local_80;
          uStack_b0 = 0x100163e1;
          UpdateTrainDriving();
        }
        else {
          local_a4 = (undefined4 *)0x1001639d;
          iVar5 = CEntity::GetModelIndex();
          if (iVar5 == 0x219) goto LAB_100163cd;
          local_a4 = (undefined4 *)0x100163ac;
          iVar5 = CEntity::GetModelIndex();
          if (iVar5 == 0x1c1) goto LAB_100163cd;
          local_a4 = (undefined4 *)((int)in_ECX + 0x3d);
          local_ac = local_80;
          uStack_b0 = 0x100163c4;
          local_a8 = (undefined4 *)((int)in_ECX + 0x31);
          UpdateInCarTarget();
          local_a4 = (undefined4 *)0x100163cb;
          UpdateInCarPositionAndSpeed();
        }
        local_a4 = (undefined4 *)0x100163e9;
        iVar5 = CEntity::GetModelIndex();
        if (iVar5 == 0x208) {
          local_a4 = (undefined4 *)in_ECX[0x15];
          local_a8 = (undefined4 *)0x100163fc;
          CVehicle::SetHydraThrusters();
        }
        local_a4 = (undefined4 *)0x10016404;
        iVar5 = CVehicle::GetVehicleSubtype();
        if (iVar5 == 2) {
LAB_10016416:
          local_a4 = (undefined4 *)in_ECX[0x15];
          local_a8 = (undefined4 *)0x10016422;
          CVehicle::SetBikeLean();
        }
        else {
          local_a4 = (undefined4 *)0x10016411;
          iVar5 = CVehicle::GetVehicleSubtype();
          if (iVar5 == 6) goto LAB_10016416;
        }
        local_a4 = (undefined4 *)(uint)*(byte *)(in_ECX + 0x14);
        local_a8 = (undefined4 *)0x1001642f;
        CVehicle::SetSirenOn();
        local_a4 = (undefined4 *)(uint)*(byte *)((int)in_ECX + 0x51);
        local_a8 = (undefined4 *)0x1001643c;
        CVehicle::SetLandingGearState();
        local_a4 = *(undefined4 **)((int)in_ECX + 0x49);
        local_a8 = (undefined4 *)0x10016448;
        CVehicle::SetHealth();
        if ((*(ushort *)((int)in_ECX + 0x52) == 0) || (1999 < *(ushort *)((int)in_ECX + 0x52))) {
          local_a4 = (undefined4 *)0x1001645f;
          iVar5 = CVehicle::GetTrailer();
          if (iVar5 != 0) {
            local_a4 = (undefined4 *)0x1001646b;
            CVehicle::Unk_100B73A0();
            local_a4 = (undefined4 *)0x0;
            local_a8 = (undefined4 *)0x10016474;
            CVehicle::SetTrailer();
          }
        }
        bVar1 = *(byte *)((int)in_ECX + 0x4f);
        local_a4 = (undefined4 *)0x1001647f;
        bVar2 = CPlayerPed::GetCurrentWeapon();
        if (bVar2 != (bVar1 & 0x3f)) {
          local_a4 = (undefined4 *)0x0;
          local_a8 = (undefined4 *)(bVar1 & 0x3f);
          local_ac = (undefined1 *)0x10016495;
          CPlayerPed::SetArmedWeapon();
          bVar1 = *(byte *)((int)in_ECX + 0x4f);
          local_a4 = (undefined4 *)0x100164a0;
          bVar2 = CPlayerPed::GetCurrentWeapon();
          if (bVar2 != (bVar1 & 0x3f)) {
            local_a4 = (undefined4 *)0x270f;
            local_a8 = (undefined4 *)(bVar1 & 0x3f);
            local_ac = (undefined1 *)0x100164ba;
            CPlayerPed::GiveWeapon();
            local_a4 = (undefined4 *)0x0;
            local_a8 = (undefined4 *)(*(byte *)((int)in_ECX + 0x4f) & 0x3f);
            local_ac = (undefined1 *)0x100164cc;
            CPlayerPed::SetArmedWeapon();
          }
        }
        goto LAB_10016636;
      }
    }
    if ((*(char *)((int)in_ECX + 0x10a) == '\x12') && ((char)in_ECX[0x71] == '\x12')) {
      local_a4 = (undefined4 *)0x100164f7;
      iVar5 = CPlayerPed::Unk_100AB5E0();
      if (iVar5 != 0) {
        if (in_ECX[1] == 0) {
          return;
        }
        local_a4 = (undefined4 *)0x1001650f;
        iVar5 = CVehicle::Unk_100B78A0();
        if (iVar5 == 0) {
          return;
        }
        local_a4 = (undefined4 *)0x1001651f;
        iVar5 = CEntity::Unk_1009ECC0();
        if (iVar5 != 0) {
          bVar1 = *(byte *)(in_ECX + 0x2c);
          local_a4 = (undefined4 *)0x10016531;
          bVar2 = CPlayerPed::GetCurrentWeapon();
          if (bVar2 != (bVar1 & 0x3f)) {
            local_a4 = (undefined4 *)0x0;
            local_a8 = (undefined4 *)(bVar1 & 0x3f);
            local_ac = (undefined1 *)0x10016547;
            CPlayerPed::SetArmedWeapon();
            bVar1 = *(byte *)(in_ECX + 0x2c);
            local_a4 = (undefined4 *)0x10016555;
            bVar2 = CPlayerPed::GetCurrentWeapon();
            if (bVar2 != (bVar1 & 0x3f)) {
              local_a4 = (undefined4 *)0x270f;
              local_a8 = (undefined4 *)(bVar1 & 0x3f);
              local_ac = (undefined1 *)0x1001656f;
              CPlayerPed::GiveWeapon();
              local_a4 = (undefined4 *)0x0;
              local_a8 = (undefined4 *)(*(byte *)(in_ECX + 0x2c) & 0x3f);
              local_ac = (undefined1 *)0x10016584;
              CPlayerPed::SetArmedWeapon();
            }
          }
        }
        local_a4 = (undefined4 *)0x1001658c;
        cVar3 = CPlayerPed::GetPedState();
        if (cVar3 == '2') {
          if ((*(byte *)((int)in_ECX + 0xaf) & 0x40) != 0) {
            local_a4 = (undefined4 *)0x100165a4;
            iVar5 = CPlayerPed::Unk_100AC7A0();
            if (iVar5 == 0) {
              local_a4 = (undefined4 *)0x100165b0;
              iVar5 = CEntity::Unk_1009ECC0();
              if (iVar5 != 0) {
                local_a4 = (undefined4 *)0x100165bc;
                iVar5 = CPlayerPed::Unk_100AC700();
                if (iVar5 != 0) {
                  in_ECX[0x44] = 1;
                }
              }
            }
            if ((*(byte *)((int)in_ECX + 0xaf) & 0x40) != 0) goto LAB_100165f8;
          }
          local_a4 = (undefined4 *)0x100165da;
          iVar5 = CPlayerPed::Unk_100AC7A0();
          if (iVar5 != 0) {
            local_a4 = (undefined4 *)0x100165e6;
            iVar5 = CEntity::Unk_1009ECC0();
            if (iVar5 != 0) {
              local_a4 = (undefined4 *)0x100165f2;
              CPlayerPed::Unk_100AC7F0();
              in_ECX[0x44] = 0;
            }
          }
        }
LAB_100165f8:
        if ((*(byte *)((int)in_ECX + 0xaf) & 0x80) == 0) {
LAB_1001661c:
          local_a4 = (undefined4 *)0x10016624;
          iVar5 = CPlayerPed::IsCuffed();
          if (iVar5 == 0) goto LAB_10016636;
          local_a4 = (undefined4 *)0x0;
        }
        else {
          local_a4 = (undefined4 *)0x1001660c;
          iVar5 = CPlayerPed::IsCuffed();
          if (iVar5 != 0) {
            if ((*(byte *)((int)in_ECX + 0xaf) & 0x80) != 0) goto LAB_10016636;
            goto LAB_1001661c;
          }
          local_a4 = (undefined4 *)0x1;
        }
        local_a8 = (undefined4 *)0x10016631;
        CPlayerPed::Unk_100AC670();
        goto LAB_10016636;
      }
    }
  }
  if (*(char *)((int)in_ECX + 0x10a) == '\x11') {
    local_a4 = (undefined4 *)0x10016652;
    iVar5 = CPlayerPed::Unk_100AB5E0();
    if (iVar5 == 0) {
      local_a4 = (undefined4 *)0x10016661;
      UpdateOnFootRotation();
      local_a4 = (undefined4 *)0x10016668;
      ProcessHeadTracking();
      local_a4 = (undefined4 *)0x1001666f;
      ProcessSpecialActions();
      local_a4 = (undefined4 *)(uint)*(ushort *)((int)in_ECX + 199);
      local_a8 = (undefined4 *)(uint)*(ushort *)((int)in_ECX + 0xc5);
      local_ac = (undefined1 *)(uint)*(ushort *)((int)in_ECX + 0xc9);
      in_ECX[0x44] = 0;
      uStack_b0 = 0x1001669b;
      CPlayerPed::SetKeys();
      local_a4 = (undefined4 *)0x100166a2;
      iVar5 = IsSurfing();
      if (iVar5 == 0) {
        if ((char)in_ECX[6] == '\x03') {
          local_a4 = (undefined4 *)0x0;
          local_a8 = (undefined4 *)0x100166cc;
          CEntity::SetVisible();
          local_a4 = (undefined4 *)0x0;
        }
        else {
          local_a4 = (undefined4 *)0x1;
          local_a8 = (undefined4 *)0x100166d6;
          CEntity::SetVisible();
          local_a4 = (undefined4 *)0x1;
        }
LAB_100166d8:
        local_a8 = (undefined4 *)0x100166e0;
        CEntity::SetUsesCollision();
      }
      else if (*(ushort *)((int)in_ECX + 0x103) < 2000) {
        local_a4 = (undefined4 *)0x0;
        local_a8 = (undefined4 *)0x100166ba;
        CEntity::SetVisible();
        local_a4 = (undefined4 *)0x0;
        goto LAB_100166d8;
      }
      if (((*(float *)((int)in_ECX + 0xeb) == 0.0) && (*(float *)((int)in_ECX + 0xef) == 0.0)) &&
         (*(float *)((int)in_ECX + 0xf3) == 0.0)) {
        local_ac = *(undefined1 **)((int)in_ECX + 0xeb);
        local_a8 = *(undefined4 **)((int)in_ECX + 0xef);
        local_a4 = *(undefined4 **)((int)in_ECX + 0xf3);
        uStack_b0 = 0x10016746;
        CEntity::SetMoveSpeedVector();
        if (*(int *)((int)in_ECX + 0x1d1) != 2) {
          bVar9 = SBORROW4(iVar6,3000);
          iVar5 = -3000;
LAB_10016764:
          if (bVar9 == iVar6 + iVar5 < 0) {
            *(undefined4 *)((int)in_ECX + 0x1d1) = 2;
          }
        }
      }
      else if (*(int *)((int)in_ECX + 0x1d1) != 2) {
        bVar9 = SBORROW4(iVar6,0x5dc);
        iVar5 = -0x5dc;
        goto LAB_10016764;
      }
      local_a4 = (undefined4 *)0x10016772;
      DVar4 = GetTickCount();
      if (3000 < DVar4 - *(int *)((int)in_ECX + 0x1c5)) {
        *(undefined2 *)((int)in_ECX + 0xc5) = 0;
        *(undefined2 *)((int)in_ECX + 199) = 0;
        local_ac = (undefined1 *)0x0;
        local_a8 = (undefined4 *)0x0;
        local_a4 = (undefined4 *)0x0;
        uStack_b0 = 0x100167cc;
        CEntity::SetMoveSpeedVector();
        local_a4 = local_40;
        local_a8 = (undefined4 *)0x100167d9;
        CEntity::GetMatrix();
        local_c = *(undefined4 *)((int)in_ECX + 0xcf);
        local_10 = *(undefined4 *)((int)in_ECX + 0xcb);
        local_8 = *(undefined4 *)((int)in_ECX + 0xd3);
        puVar7 = local_40;
        puVar8 = auStack_e0;
        for (iVar5 = 0x10; iVar5 != 0; iVar5 = iVar5 + -1) {
          *puVar8 = *puVar7;
          puVar7 = puVar7 + 1;
          puVar8 = puVar8 + 1;
        }
        CEntity::SetMatrix();
      }
      goto LAB_10016a2d;
    }
  }
  if (*(char *)((int)in_ECX + 0x10a) == '\x13') {
    local_a4 = (undefined4 *)0x10016840;
    iVar5 = CPlayerPed::Unk_100AB5E0();
    if (iVar5 != 0) {
      if (in_ECX[1] != 0) {
        local_a4 = (undefined4 *)0x10016854;
        iVar5 = CEntity::GetModelIndex();
        if (iVar5 != 0x21a) {
          local_a4 = (undefined4 *)0x10016863;
          iVar5 = CEntity::GetModelIndex();
          if (iVar5 != 0x219) {
            local_a4 = (undefined4 *)0x10016872;
            iVar5 = CEntity::GetModelIndex();
            if (iVar5 != 0x1c1) {
              local_a4 = (undefined4 *)0x10016880;
              UpdateInCarRotation();
            }
          }
        }
      }
      in_ECX[0x44] = 0;
      local_a4 = (undefined4 *)0x1001688e;
      CPlayerPed::Unk_100ACB50();
      if (in_ECX[1] != 0) {
        local_a4 = (undefined4 *)0x1001689a;
        iVar5 = CVehicle::Unk_100B7570();
        if (iVar5 != 0) {
          local_a4 = (undefined4 *)0x100168a6;
          (**(code **)(*(int *)*in_ECX + 8))();
        }
      }
      if ((((in_ECX[0x43] != 0) && (*(float *)((int)in_ECX + 0x3d) == 0.0)) &&
          (*(float *)((int)in_ECX + 0x41) == 0.0)) &&
         ((*(float *)((int)in_ECX + 0x45) == 0.0 && (in_ECX[1] != 0)))) {
        local_ac = *(undefined1 **)((int)in_ECX + 0x3d);
        local_a8 = *(undefined4 **)((int)in_ECX + 0x41);
        local_a4 = *(undefined4 **)((int)in_ECX + 0x45);
        uStack_b0 = 0x10016906;
        CEntity::SetMoveSpeedVector();
      }
      local_a4 = (undefined4 *)(uint)*(ushort *)((int)in_ECX + 0x1d);
      local_a8 = (undefined4 *)(uint)*(ushort *)((int)in_ECX + 0x1b);
      local_ac = (undefined1 *)(uint)*(ushort *)((int)in_ECX + 0x1f);
      uStack_b0 = 0x10016923;
      CPlayerPed::SetKeys();
      local_a4 = (undefined4 *)0x1001692b;
      CPlayerPed::Unk_100AD9E0();
      if (((*(float *)((int)in_ECX + 0x3d) == 0.0) && (*(float *)((int)in_ECX + 0x41) == 0.0)) &&
         (*(float *)((int)in_ECX + 0x45) == 0.0)) {
        if (*(int *)((int)in_ECX + 0x1d1) != 2) {
          bVar10 = SBORROW4(iVar6,3000);
          iVar5 = -3000;
          bVar9 = iVar6 == 3000;
LAB_1001697f:
          if (!bVar9 && bVar10 == iVar6 + iVar5 < 0) {
            *(undefined4 *)((int)in_ECX + 0x1d1) = 2;
          }
        }
      }
      else if (*(int *)((int)in_ECX + 0x1d1) != 2) {
        bVar10 = SBORROW4(iVar6,0x5dc);
        iVar5 = -0x5dc;
        bVar9 = iVar6 == 0x5dc;
        goto LAB_1001697f;
      }
      local_a4 = (undefined4 *)0x1001698e;
      ProcessHeadTracking();
      goto LAB_10016a2d;
    }
  }
  if (*(char *)((int)in_ECX + 0x10a) == '\x12') {
    local_a4 = (undefined4 *)0x100169a4;
    iVar5 = CPlayerPed::Unk_100AB5E0();
    if (iVar5 != 0) {
      local_a4 = (undefined4 *)0x100169b0;
      CPlayerPed::Unk_100ACB50();
      local_ac = (undefined1 *)(uint)*(ushort *)((int)in_ECX + 0xb7);
      local_a4 = (undefined4 *)0x0;
      local_a8 = (undefined4 *)0x0;
      uStack_b0 = 0x100169c4;
      CPlayerPed::SetKeys();
      if ((*(int *)((int)in_ECX + 0x1d1) != 2) && (2999 < iVar6)) {
        *(undefined4 *)((int)in_ECX + 0x1d1) = 2;
      }
      local_a4 = (undefined4 *)0x100169e1;
      ProcessHeadTracking();
      goto LAB_10016a2d;
    }
  }
  local_ac = (undefined1 *)0x0;
  local_a8 = (undefined4 *)0x0;
  local_a4 = (undefined4 *)0x0;
  uStack_b0 = 0x10016a1c;
  CEntity::SetMoveSpeedVector();
  local_a4 = (undefined4 *)0x0;
  local_a8 = (undefined4 *)0x0;
  local_ac = (undefined1 *)0x0;
  uStack_b0 = 0x10016a27;
  CPlayerPed::SetKeys();
  in_ECX[0x44] = 0;
LAB_10016a2d:
  if (*(char *)((int)in_ECX + 0x10a) != ' ') {
    local_a4 = (undefined4 *)0x447a0000;
    local_a8 = (undefined4 *)0x10016a43;
    CPlayerPed::SetHealth();
  }
  if ((*(int *)((int)in_ECX + 0x1d1) == 2) && (iVar6 < 0x5dc)) {
    *(undefined4 *)((int)in_ECX + 0x1d1) = 0;
    return;
  }
  return;
}

