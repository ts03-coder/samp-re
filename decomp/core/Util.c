/*
 * Module: core/Util (own)
 * Range: 0x10001000-0x10002490
 * Notes: no strings, small helpers
 * Functions: 39
 */

/* ---- 10001010 CGame::FindPlayerPed  size=94  callers=56  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CGame::FindPlayerPed(void)

{
  void *pvVar1;
  undefined4 uVar2;
  int in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e06cb;
  local_c = ExceptionList;
  if (*(int *)(in_ECX + 8) == 0) {
    ExceptionList = &local_c;
    pvVar1 = crt::New(0x32d);
    local_4 = 0;
    if (pvVar1 == (void *)0x0) {
      uVar2 = 0;
    }
    else {
      uVar2 = CPlayerPed::CPlayerPed();
    }
    *(undefined4 *)(in_ECX + 8) = uVar2;
  }
  ExceptionList = local_c;
  return *(undefined4 *)(in_ECX + 8);
}

/* ---- 10001080 CRemotePlayer::IsActive  size=24  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CRemotePlayer::IsActive(void)

{
  int *in_ECX;
  
  if ((*in_ECX != 0) && (*(char *)((int)in_ECX + 0x10a) != '\0')) {
    return 1;
  }
  return 0;
}

/* ---- 100010b0 CPlayerPool::GetSlotState  size=29  callers=3  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPool::GetSlotState(ushort param_1)

{
  int in_ECX;
  
  if (0x3eb < param_1) {
    return 0;
  }
  return *(undefined4 *)(in_ECX + 0xfb4 + (uint)param_1 * 4);
}

/* ---- 100010f0 CPlayerPool::GetAt  size=32  callers=10  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPool::GetAt(ushort param_1)

{
  undefined4 *puVar1;
  int in_ECX;
  
  if ((param_1 < 0x3ed) &&
     (puVar1 = *(undefined4 **)(in_ECX + 4 + (uint)param_1 * 4), puVar1 != (undefined4 *)0x0)) {
    return *puVar1;
  }
  return 0;
}

/* ---- 10001110 CVehiclePool::GetAt  size=40  callers=17  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehiclePool::GetAt(ushort param_1)

{
  int in_ECX;
  
  if ((param_1 < 2000) && (*(int *)(in_ECX + 0x3074 + (uint)param_1 * 4) != 0)) {
    return *(undefined4 *)(in_ECX + 0x1134 + (uint)param_1 * 4);
  }
  return 0;
}

/* ---- 10001140 CVehiclePool::GetSlotState  size=29  callers=5  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehiclePool::GetSlotState(ushort param_1)

{
  int in_ECX;
  
  if (1999 < param_1) {
    return 0;
  }
  return *(undefined4 *)(in_ECX + 0x3074 + (uint)param_1 * 4);
}

/* ---- 10001160 CNetGame::GetPlayerPool  size=10  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::GetPlayerPool(CNetGame *this)

{
  return;
}

/* ---- 10001170 CNetGame::GetVehiclePool  size=10  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CNetGame::GetVehiclePool(CNetGame *this)

{
  return;
}

/* ---- 10001180 CLabelPool::CLabelPool  size=60  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CLabelPool::CLabelPool(void)

{
  undefined4 *in_ECX;
  undefined4 *puVar1;
  int iVar2;
  
  puVar1 = in_ECX + 0x3a00;
  iVar2 = 0x800;
  do {
    *in_ECX = 0;
    in_ECX[1] = 0;
    in_ECX[2] = 0;
    in_ECX[3] = 0;
    in_ECX[4] = 0;
    in_ECX[5] = 0;
    in_ECX[6] = 0;
    *(undefined1 *)(in_ECX + 7) = 0;
    *puVar1 = 0;
    puVar1 = puVar1 + 1;
    in_ECX = (undefined4 *)((int)in_ECX + 0x1d);
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  return;
}

/* ---- 100011c0 CLabelPool::New  size=270  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CLabelPool::New(ushort param_1,char *param_2,uint param_3,undefined4 param_4,undefined4 param_5
                    ,undefined4 param_6,undefined4 param_7,undefined1 param_8,undefined2 param_9,
                    undefined2 param_10)

{
  undefined4 *puVar1;
  char cVar2;
  char *pcVar3;
  char *pcVar4;
  int in_ECX;
  uint uVar5;
  
  if (param_1 < 0x800) {
    uVar5 = (uint)param_1;
    if (*(int *)(in_ECX + 0xe800 + uVar5 * 4) != 0) {
      puVar1 = (undefined4 *)(uVar5 * 0x1d + in_ECX);
      if ((void *)*puVar1 != (void *)0x0) {
        crt::free((void *)*puVar1);
      }
      *puVar1 = 0;
      puVar1[1] = 0;
      puVar1[2] = 0;
      puVar1[3] = 0;
      puVar1[4] = 0;
      puVar1[5] = 0;
      puVar1[6] = 0;
      *(undefined1 *)(puVar1 + 7) = 0;
    }
    pcVar3 = param_2;
    do {
      cVar2 = *pcVar3;
      pcVar3 = pcVar3 + 1;
    } while (cVar2 != '\0');
    pcVar3 = SampCalloc(1,(size_t)(pcVar3 + (1 - (int)(param_2 + 1))));
    puVar1 = (undefined4 *)(uVar5 * 0x1d + in_ECX);
    *puVar1 = pcVar3;
    do {
      cVar2 = *param_2;
      param_2 = param_2 + 1;
      *pcVar3 = cVar2;
      pcVar3 = pcVar3 + 1;
    } while (cVar2 != '\0');
    pcVar3 = (char *)*puVar1;
    pcVar4 = pcVar3;
    do {
      cVar2 = *pcVar4;
      pcVar4 = pcVar4 + 1;
    } while (cVar2 != '\0');
    if ((uint)((int)pcVar4 - (int)(pcVar3 + 1)) < 400) {
      game::InsertControlKeys(pcVar3,399);
    }
    puVar1[1] = param_3 << 0x18 | param_3 >> 8;
    puVar1[2] = param_4;
    puVar1[3] = param_5;
    puVar1[4] = param_6;
    puVar1[5] = param_7;
    *(undefined1 *)(puVar1 + 6) = param_8;
    *(undefined2 *)((int)puVar1 + 0x19) = param_9;
    *(undefined2 *)((int)puVar1 + 0x1b) = param_10;
    *(undefined4 *)(in_ECX + 0xe800 + uVar5 * 4) = 1;
  }
  return;
}

/* ---- 100012d0 CLabelPool::Delete  size=109  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CLabelPool::Delete(ushort param_1)

{
  undefined4 *puVar1;
  int in_ECX;
  uint uVar2;
  
  if (0x7ff < param_1) {
    return 0;
  }
  uVar2 = (uint)param_1;
  if (*(int *)(in_ECX + 0xe800 + uVar2 * 4) == 0) {
    return 0;
  }
  puVar1 = (undefined4 *)(uVar2 * 0x1d + in_ECX);
  if ((void *)*puVar1 != (void *)0x0) {
    crt::free((void *)*puVar1);
  }
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1[4] = 0;
  puVar1[5] = 0;
  puVar1[6] = 0;
  *(undefined1 *)(puVar1 + 7) = 0;
  *(undefined4 *)(in_ECX + 0xe800 + uVar2 * 4) = 0;
  return 1;
}

/* ---- 10001340 CLabelPool::Draw  size=643  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CLabelPool::Draw(void)

{
  undefined1 uVar1;
  ushort uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  int in_ECX;
  ushort *puVar7;
  int *piVar8;
  float10 fVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  int local_78;
  float local_70;
  float local_6c;
  float local_68;
  float local_64;
  float local_60;
  float local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  float local_4c;
  float local_48;
  float local_44;
  undefined1 local_40 [64];
  
  iVar4 = CGame::FindPlayerPed();
  if ((iVar4 != 0) && (g_pNetGame != 0)) {
    iVar4 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
    if (g_1026E8A4 != 0) {
      CLabelRenderer::Begin();
    }
    puVar7 = (ushort *)(in_ECX + 0x19);
    piVar8 = (int *)(in_ECX + 0xe800);
    local_78 = 0x800;
    do {
      if (*piVar8 != 0) {
        uVar3 = *(uint *)((int)puVar7 + -0x15);
        if ((*(char **)((int)puVar7 + -0x19) != (char *)0x0) &&
           (**(char **)((int)puVar7 + -0x19) != '\0')) {
          uVar2 = *puVar7;
          if (uVar2 == 0xffff) {
            uVar2 = puVar7[1];
            if (uVar2 == 0xffff) {
              fVar9 = (float10)CEntity::GetDistanceFromPoint
                                         (*(undefined4 *)((int)puVar7 + -0x11),
                                          *(undefined4 *)((int)puVar7 + -0xd),
                                          *(undefined4 *)((int)puVar7 + -9));
              if (fVar9 < (float10)*(float *)((int)puVar7 + -5) !=
                  (fVar9 == (float10)*(float *)((int)puVar7 + -5))) {
                local_70 = *(float *)((int)puVar7 + -0x11);
                local_6c = *(float *)((int)puVar7 + -0xd);
                local_68 = *(float *)((int)puVar7 + -9);
LAB_1000156d:
                uVar11 = *(undefined4 *)((int)puVar7 + -0x15);
                uVar10 = *(undefined4 *)((int)puVar7 + -0x19);
                uVar1 = *(undefined1 *)((int)puVar7 + -1);
LAB_10001581:
                CLabelRenderer::Draw
                          (&local_70,uVar10,uVar11,(uVar3 & 0xff000000) == 0xff000000,uVar1);
              }
            }
            else {
              iVar5 = CVehiclePool::GetSlotState(uVar2);
              if (iVar5 != 0) {
                iVar5 = CVehiclePool::GetAt(uVar2);
                if (iVar5 != 0) {
                  fVar9 = (float10)CEntity::GetDistanceFromCamera();
                  if (fVar9 < (float10)*(float *)((int)puVar7 + -5) !=
                      (fVar9 == (float10)*(float *)((int)puVar7 + -5))) {
                    CEntity::GetMatrix(local_40);
                    local_58 = *(undefined4 *)((int)puVar7 + -0x11);
                    local_54 = *(undefined4 *)((int)puVar7 + -0xd);
                    local_50 = *(undefined4 *)((int)puVar7 + -9);
                    game::ProjectPoint(&local_4c,local_40,&local_58);
                    local_70 = local_4c;
                    uVar1 = *(undefined1 *)((int)puVar7 + -1);
                    local_6c = local_48;
                    uVar11 = *(undefined4 *)((int)puVar7 + -0x15);
                    local_68 = local_44;
                    uVar10 = *(undefined4 *)((int)puVar7 + -0x19);
                    goto LAB_10001581;
                  }
                }
              }
            }
          }
          else if ((uVar2 < 0x3ec) && (*(int *)(iVar4 + 0xfb4 + (uint)uVar2 * 4) != 0)) {
            CPlayerPool::GetAt(uVar2);
            iVar5 = CRemotePlayer::IsActive();
            if (iVar5 != 0) {
              piVar6 = (int *)CPlayerPool::GetAt(uVar2);
              if (*piVar6 != 0) {
                fVar9 = (float10)CEntity::GetDistanceFromCamera();
                if (fVar9 < (float10)*(float *)((int)puVar7 + -5) !=
                    (fVar9 == (float10)*(float *)((int)puVar7 + -5))) {
                  CPlayerPed::GetBonePosition(8,&local_64);
                  local_70 = local_64 + *(float *)((int)puVar7 + -0x11);
                  local_68 = local_5c;
                  local_6c = local_60 + *(float *)((int)puVar7 + -0xd);
                  fVar9 = (float10)CEntity::GetDistanceFromLocalPlayerPed();
                  local_68 = (float)(fVar9 * (float10)0.05 + (float10)*(float *)((int)puVar7 + -9) +
                                    (float10)local_68);
                  goto LAB_1000156d;
                }
              }
            }
          }
        }
      }
      piVar8 = piVar8 + 1;
      puVar7 = (ushort *)((int)puVar7 + 0x1d);
      local_78 = local_78 + -1;
    } while (local_78 != 0);
    if (g_1026E8A4 != 0) {
      CLabelRenderer::End();
    }
  }
  return;
}

/* ---- 100015d0 CLabelPool::~CLabelPool  size=44  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CLabelPool::~CLabelPool(void)

{
  int in_ECX;
  int iVar1;
  int *piVar2;
  
  iVar1 = 0;
  piVar2 = (int *)(in_ECX + 0xe800);
  do {
    if (*piVar2 != 0) {
      Delete(iVar1);
    }
    iVar1 = iVar1 + 1;
    piVar2 = piVar2 + 1;
  } while ((ushort)iVar1 < 0x800);
  return;
}

/* ---- 10001650 CActorPool::UpdateLastIndex  size=85  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CActorPool::UpdateLastIndex(void)

{
  int iVar1;
  int iVar2;
  int *in_ECX;
  int *piVar3;
  int iVar4;
  
  iVar4 = 0;
  piVar3 = in_ECX + 0x3ea;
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

/* ---- 100016b0 CActorPool::CActorPool  size=41  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CActorPool::CActorPool(void)

{
  undefined4 *puVar1;
  undefined4 *in_ECX;
  int iVar2;
  
  iVar2 = 1000;
  puVar1 = in_ECX;
  do {
    puVar1[0x3e9] = 0;
    puVar1[1] = 0;
    puVar1[0x7d1] = 0;
    iVar2 = iVar2 + -1;
    puVar1 = puVar1 + 1;
  } while (iVar2 != 0);
  *in_ECX = 0;
  return;
}

/* ---- 100016e0 CActorPool::Delete  size=97  callers=3  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CActorPool::Delete(ushort param_1)

{
  undefined4 *puVar1;
  int in_ECX;
  uint uVar2;
  
  if (((param_1 < 1000) && (uVar2 = (uint)param_1, *(int *)(in_ECX + 0xfa4 + uVar2 * 4) != 0)) &&
     (puVar1 = *(undefined4 **)(in_ECX + 4 + uVar2 * 4), puVar1 != (undefined4 *)0x0)) {
    *(undefined4 *)(in_ECX + 0xfa4 + uVar2 * 4) = 0;
    (**(code **)*puVar1)(1);
    *(undefined4 *)(in_ECX + 4 + uVar2 * 4) = 0;
    *(undefined4 *)(in_ECX + 0x1f44 + uVar2 * 4) = 0;
    UpdateLastIndex();
    return 1;
  }
  return 0;
}

/* ---- 10001760 CActorPool::FindAlongRay  size=318  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4
CActorPool::FindAlongRay(float param_1,undefined4 *param_2,undefined4 *param_3,int *param_4)

{
  int iVar1;
  undefined4 *puVar2;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  int *in_ECX;
  uint uVar6;
  float10 fVar7;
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
  uVar6 = 0;
  param_2 = (undefined4 *)0x47c35000;
  param_3 = (undefined4 *)0xffff;
  if (-1 < *in_ECX) {
    param_4 = in_ECX + 0x3e9;
    do {
      if (((((*param_4 != 0) && ((ushort)uVar6 < 1000)) && (in_ECX[(uVar6 & 0xffff) + 0x3e9] != 0))
          && ((iVar1 = in_ECX[(uVar6 & 0xffff) + 1], iVar1 != 0 &&
              (iVar5 = CEntity::Unk_1009ECC0(), iVar5 != 0)))) &&
         (fVar7 = (float10)CEntity::GetDistanceFromLocalPlayerPed(), fVar7 < (float10)param_1)) {
        CEntity::Unk_1009E7E0(local_34);
        cVar3 = game::IsLineOfSightClear
                          (&local_14,&local_28,*(undefined4 *)(iVar1 + 0x40),local_34,0x3fc00000,1);
        if ((cVar3 != '\0') &&
           (fVar7 = (float10)CEntity::GetDistanceFromPoint(*puVar2,puVar2[1],puVar2[2]),
           fVar7 < (float10)(float)param_2)) {
          param_2 = (undefined4 *)(float)fVar7;
          param_3 = (undefined4 *)uVar6;
        }
      }
      uVar6 = uVar6 + 1;
      param_4 = param_4 + 1;
    } while ((int)uVar6 <= *in_ECX);
    uVar4 = CONCAT22((short)((uint)*in_ECX >> 0x10),param_3._0_2_);
  }
  return uVar4;
}

/* ---- 100018a0 CActorPool::FindIDFromGtaPtr  size=39  callers=2  [reversed] ----
 */
/* samp-re: reversed */

int CActorPool::FindIDFromGtaPtr(int param_1)

{
  int iVar1;
  int *in_ECX;
  int *piVar2;
  
  iVar1 = 0;
  if (-1 < *in_ECX) {
    piVar2 = in_ECX + 0x7d1;
    do {
      if (param_1 == *piVar2) {
        return iVar1;
      }
      iVar1 = iVar1 + 1;
      piVar2 = piVar2 + 1;
    } while (iVar1 <= *in_ECX);
  }
  return CONCAT22((short)((uint)iVar1 >> 0x10),0xffff);
}

/* ---- 100018d0 CActorPool::~CActorPool  size=25  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CActorPool::~CActorPool(void)

{
  int iVar1;
  
  iVar1 = 0;
  do {
    Delete(iVar1);
    iVar1 = iVar1 + 1;
  } while ((ushort)iVar1 < 1000);
  return;
}

/* ---- 100018f0 CActorPool::New  size=312  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CActorPool::New(ushort *param_1)

{
  int iVar1;
  void *pvVar2;
  undefined4 uVar3;
  int in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e06eb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  if (*(int *)(in_ECX + 4 + (uint)*param_1 * 4) != 0) {
    ExceptionList = &local_c;
    CChat::AddInfoMessage(g_pChat,"Warning: actor %u was not deleted",(uint)*param_1);
    Delete(*param_1);
  }
  pvVar2 = crt::New(0x56);
  local_4 = 0;
  if (pvVar2 == (void *)0x0) {
    uVar3 = 0;
  }
  else {
    uVar3 = CActorPed::Construct
                      (*(undefined4 *)(param_1 + 1),*(undefined4 *)(param_1 + 3),
                       *(undefined4 *)(param_1 + 5),*(undefined4 *)(param_1 + 7),
                       *(undefined4 *)(param_1 + 9));
  }
  *(undefined4 *)(in_ECX + 4 + (uint)*param_1 * 4) = uVar3;
  iVar1 = *(int *)(in_ECX + 4 + (uint)*param_1 * 4);
  local_4 = 0xffffffff;
  if (iVar1 != 0) {
    *(undefined4 *)(in_ECX + 0x1f44 + (uint)*param_1 * 4) = *(undefined4 *)(iVar1 + 0x48);
    *(undefined4 *)(in_ECX + 0xfa4 + (uint)*param_1 * 4) = 1;
    CActorPed::SetHealth(*(undefined4 *)(param_1 + 0xb));
    CActorPed::SetInvulnerable((char)param_1[0xd] != '\0');
    *(undefined4 *)(in_ECX + 0x2ee4 + (uint)*param_1 * 4) = 1;
    *(undefined4 *)(in_ECX + 0x3e84 + (uint)*param_1 * 4) = 0;
    UpdateLastIndex();
    ExceptionList = local_c;
    return 1;
  }
  ExceptionList = local_c;
  return 0;
}

/* ---- 10001a30 CPlayerPool::GetLocalPlayer  size=7  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPool::GetLocalPlayer(void)

{
  int in_ECX;
  
  return *(undefined4 *)(in_ECX + 0x2f3a);
}

/* ---- 10001a50 util::ScmEvent  size=426  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void util::ScmEvent(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,
                   undefined4 param_5)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  
  if ((g_pNetGame != 0) && (g_bSkipSpawnReset == 0)) {
    iVar3 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
    if ((iVar3 != 0) && (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc) != 0)) {
      switch(param_2) {
      case 1:
        iVar3 = CVehiclePool::GetAt(param_3);
        if (iVar3 != 0) {
          CVehicle::SetPaintjob(param_4);
          return;
        }
        break;
      case 2:
        iVar3 = CVehiclePool::GetAt(param_3);
        if (iVar3 != 0) {
          CVehicle::AddComponent(param_4);
          return;
        }
        break;
      case 3:
        iVar3 = CVehiclePool::GetAt(param_3);
        if (iVar3 != 0) {
          CVehicle::SetColor(param_4,param_5);
          return;
        }
        break;
      case 4:
        if ((ushort)param_1 < 0x3ed) {
          piVar2 = (int *)CPlayerPool::GetAt(param_1);
          piVar1 = *(int **)(iVar3 + 0x2f3a);
          iVar3 = CVehiclePool::GetAt(param_3);
          if ((((((iVar3 != 0) && (piVar2 != (int *)0x0)) && (piVar1 != (int *)0x0)) &&
               ((*piVar1 != 0 && (*piVar2 != 0)))) &&
              ((iVar3 = CPlayerPed::Unk_100AB5E0(), iVar3 != 0 &&
               ((iVar3 = CPlayerPed::Unk_100AB5E0(), iVar3 != 0 &&
                (iVar3 = CPlayerPed::IsAPassenger(), iVar3 == 0)))))) &&
             (iVar3 = CPlayerPed::IsAPassenger(), iVar3 != 0)) {
            iVar3 = CPlayerPed::GetVehicleRef();
            iVar4 = CPlayerPed::GetVehicleRef();
            if (iVar3 == iVar4) {
              if (param_4 != 0) {
                if (piVar2[1] != 0) {
                  CVehicle::LinkToInterior(param_5);
                }
                CPlayerPed::Unk_100ACAB0(param_5,0);
                CPlayerPed::Unk_100ABF00(0);
                return;
              }
              if (piVar2[1] != 0) {
                CVehicle::LinkToInterior(0);
              }
              CPlayerPed::Unk_100ACAB0(0,0);
              CPlayerPed::Unk_100ABF00(1);
            }
          }
        }
      }
    }
  }
  return;
}

/* ---- 10001c10 gamehooks::NotDrivingOpcode  size=109  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::NotDrivingOpcode(void)

{
  int iVar1;
  undefined4 unaff_ESI;
  
  DAT_10118858 = 1;
  DAT_1011885c = unaff_ESI;
  if (g_pGame != 0) {
    DAT_10118840 = CGame::FindPlayerPed();
    iVar1 = CPlayerPed::Unk_100AB5E0();
    if (iVar1 != 0) {
      iVar1 = CPlayerPed::IsAPassenger();
      if (iVar1 == 0) {
        DAT_10118858 = 0;
      }
    }
  }
  (*(code *)0x4859d0)(DAT_10118858);
  (*(code *)0x47bf2b)();
  return;
}

/* ---- 10001cc0 gamehooks::SendScriptEvent  size=921  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::SendScriptEvent(undefined4 param_1,uint param_2,uint param_3,uint param_4)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  uint local_124;
  undefined1 local_120 [276];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e070b;
  local_c = ExceptionList;
  if (g_pNetGame != 0) {
    ExceptionList = &local_c;
    BitStream::BitStream();
    local_4 = 0;
    switch(param_4) {
    case 1:
      uVar2 = game::GetVehicleFromRef(param_1);
      uVar3 = CVehiclePool::FindIDFromGtaPtr(uVar2);
      if ((uVar3 & 0xffff) != 0xffff) {
        local_124 = uVar3 & 0xffff;
        BitStream::WriteBits(&local_124,0x20,1);
        local_124 = param_2;
        BitStream::WriteBits(&local_124,0x20,1);
        local_124 = param_3;
        BitStream::WriteBits(&local_124,0x20,1);
        local_124 = param_4;
        BitStream::WriteBits(&local_124,0x20,1);
        (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e5620,local_120,1,10,0,0);
      }
      break;
    case 2:
      uVar2 = game::GetVehicleFromRef(param_1);
      uVar3 = CVehiclePool::FindIDFromGtaPtr(uVar2);
      if ((uVar3 & 0xffff) != 0xffff) {
        local_124 = uVar3 & 0xffff;
        BitStream::WriteBits(&local_124,0x20,1);
        local_124 = param_2;
        BitStream::WriteBits(&local_124,0x20,1);
        local_124 = param_3;
        BitStream::WriteBits(&local_124,0x20,1);
        local_124 = param_4;
        BitStream::WriteBits(&local_124,0x20,1);
        (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e5620,local_120,1,10,0,0);
      }
      break;
    case 3:
      uVar2 = game::GetVehicleFromRef(param_1);
      uVar3 = CVehiclePool::FindIDFromGtaPtr(uVar2);
      uVar3 = uVar3 & 0xffff;
      if (uVar3 != 0xffff) {
        local_124 = uVar3;
        BitStream::WriteBits(&local_124,0x20,1);
        local_124 = param_2;
        BitStream::WriteBits(&local_124,0x20,1);
        local_124 = param_3;
        BitStream::WriteBits(&local_124,0x20,1);
        local_124 = param_4;
        BitStream::WriteBits(&local_124,0x20,1);
        (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e5620,local_120,1,10,0,0);
        iVar4 = CVehiclePool::GetAt(uVar3);
        if (iVar4 != 0) {
          CVehicle::SetColor(param_2,param_3);
        }
      }
      break;
    case 4:
      uVar2 = game::GetVehicleFromRef(param_1);
      uVar3 = CVehiclePool::FindIDFromGtaPtr(uVar2);
      uVar3 = uVar3 & 0xffff;
      iVar4 = CVehiclePool::GetAt(uVar3);
      if (uVar3 != 0xffff) {
        local_124 = uVar3;
        BitStream::WriteBits(&local_124,0x20,1);
        local_124 = param_2;
        BitStream::WriteBits(&local_124,0x20,1);
        local_124 = param_3;
        BitStream::WriteBits(&local_124,0x20,1);
        local_124 = param_4;
        BitStream::WriteBits(&local_124,0x20,1);
        (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e5620,local_120,1,10,0,0);
        if ((iVar4 != 0) && (iVar1 = *(int *)(iVar4 + 0x4c), iVar1 != 0)) {
          if (param_2 == 0) {
            CVehicle::SetColor(*(undefined1 *)(iVar1 + 0x434),*(undefined1 *)(iVar1 + 0x435));
            *(undefined4 *)(iVar4 + 0x71) = 0;
          }
          else {
            *(undefined4 *)(iVar4 + 0x71) = 1;
          }
        }
      }
    }
    local_4 = 0xffffffff;
    BitStream::~BitStream();
  }
  ExceptionList = local_c;
  return;
}

/* ---- 10002070 gamehooks::ScriptEventOpcode  size=99  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::ScriptEventOpcode(void)

{
  (*(code *)0x464080)(4);
  DAT_1011884c = _DAT_00a43c7c;
  DAT_10118850 = _DAT_00a43c80;
  DAT_10118854 = _DAT_00a43c84;
  DAT_10118848 = _DAT_00a43c78;
  SendScriptEvent(_DAT_00a43c7c,_DAT_00a43c80,_DAT_00a43c84,_DAT_00a43c78);
  (*(code *)0x47bf2b)();
  return;
}

/* ---- 100020e0 gamehooks::InstallScriptOpcodeHooks  size=21  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::InstallScriptOpcodeHooks(void)

{
  _DAT_0047bf54 = ScriptEventOpcode;
  _DAT_0047bf88 = NotDrivingOpcode;
  return;
}

/* ---- 10002100 CGangZonePool::CGangZonePool  size=40  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CGangZonePool::CGangZonePool(void)

{
  undefined4 *in_ECX;
  int iVar1;
  
  iVar1 = 0x400;
  do {
    *in_ECX = 0;
    in_ECX[0x400] = 0;
    in_ECX = in_ECX + 1;
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  return;
}

/* ---- 10002130 CGangZonePool::~CGangZonePool  size=46  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CGangZonePool::~CGangZonePool(void)

{
  undefined4 *in_ECX;
  int iVar1;
  
  iVar1 = 0x400;
  do {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::Delete((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX = in_ECX + 1;
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  return;
}

/* ---- 10002160 CGangZonePool::New  size=113  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CGangZonePool::New(ushort param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                       undefined4 param_5,undefined4 param_6)

{
  void *_Memory;
  undefined4 *puVar1;
  int in_ECX;
  uint uVar2;
  
  uVar2 = (uint)param_1;
  _Memory = *(void **)(in_ECX + uVar2 * 4);
  if (_Memory != (void *)0x0) {
    crt::Delete(_Memory);
    *(undefined4 *)(in_ECX + uVar2 * 4) = 0;
    *(undefined4 *)(in_ECX + 0x1000 + uVar2 * 4) = 0;
  }
  puVar1 = crt::malloc(0x18);
  if (puVar1 != (undefined4 *)0x0) {
    *puVar1 = param_2;
    puVar1[1] = param_5;
    puVar1[2] = param_4;
    puVar1[3] = param_3;
    puVar1[4] = param_6;
    puVar1[5] = param_6;
    *(undefined4 **)(in_ECX + uVar2 * 4) = puVar1;
    *(undefined4 *)(in_ECX + 0x1000 + uVar2 * 4) = 1;
  }
  return;
}

/* ---- 100021e0 CGangZonePool::Flash  size=22  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CGangZonePool::Flash(ushort param_1,undefined4 param_2)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + (uint)param_1 * 4);
  if (iVar1 != 0) {
    *(undefined4 *)(iVar1 + 0x14) = param_2;
  }
  return;
}

/* ---- 10002200 CGangZonePool::StopFlash  size=25  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CGangZonePool::StopFlash(ushort param_1)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + (uint)param_1 * 4);
  if (iVar1 != 0) {
    *(undefined4 *)(iVar1 + 0x14) = *(undefined4 *)(iVar1 + 0x10);
  }
  return;
}

/* ---- 10002220 CGangZonePool::Delete  size=48  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CGangZonePool::Delete(ushort param_1)

{
  void *_Memory;
  int in_ECX;
  uint uVar1;
  
  uVar1 = (uint)param_1;
  _Memory = *(void **)(in_ECX + uVar1 * 4);
  if (_Memory != (void *)0x0) {
    crt::Delete(_Memory);
    *(undefined4 *)(in_ECX + uVar1 * 4) = 0;
    *(undefined4 *)(in_ECX + 0x1000 + uVar1 * 4) = 0;
  }
  return;
}

/* ---- 10002250 CGangZonePool::Draw  size=104  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CGangZonePool::Draw(void)

{
  int iVar1;
  DWORD DVar2;
  byte bVar3;
  int *in_ECX;
  undefined4 uVar4;
  int iVar5;
  
  DVar2 = GetTickCount();
  if (499 < (int)(DVar2 - g_10118864)) {
    g_10118860 = ~g_10118860;
    g_10118864 = DVar2;
  }
  iVar5 = 0x400;
  bVar3 = g_10118860;
  do {
    if (in_ECX[0x400] != 0) {
      iVar1 = *in_ECX;
      if (bVar3 == 0) {
        uVar4 = *(undefined4 *)(iVar1 + 0x10);
      }
      else {
        uVar4 = *(undefined4 *)(iVar1 + 0x14);
      }
      CGame::DrawGangZone(iVar1,uVar4);
      bVar3 = g_10118860;
    }
    in_ECX = in_ECX + 1;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  return;
}

/* ---- 100022c0 CHttpClient::CHttpClient  size=88  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CHttpClient::CHttpClient(void)

{
  undefined4 *in_ECX;
  WSADATA local_190;
  
  in_ECX[1] = 0;
  in_ECX[2] = 0;
  in_ECX[3] = 0;
  in_ECX[4] = 0;
  in_ECX[5] = 0;
  *(undefined2 *)(in_ECX + 6) = 0;
  *(undefined4 *)((int)in_ECX + 0x1a) = 0;
  *(undefined4 *)((int)in_ECX + 0x1e) = 0;
  *(undefined4 *)((int)in_ECX + 0x22) = 0;
  *(undefined4 *)((int)in_ECX + 0x26) = 0;
  *(undefined4 *)((int)in_ECX + 0x2a) = 0;
  *(undefined4 *)((int)in_ECX + 0x2e) = 0;
  *(undefined4 *)((int)in_ECX + 0x32) = 0;
  *in_ECX = 0xffffffff;
  WSAStartup(0x202,&local_190);
  return;
}

/* ---- 10002320 CHttpClient::~CHttpClient  size=111  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CHttpClient::~CHttpClient(void)

{
  int in_ECX;
  
  if (*(void **)(in_ECX + 0xe) != (void *)0x0) {
    crt::free(*(void **)(in_ECX + 0xe));
  }
  if (*(void **)(in_ECX + 10) != (void *)0x0) {
    crt::free(*(void **)(in_ECX + 10));
  }
  if (*(void **)(in_ECX + 0x16) != (void *)0x0) {
    crt::free(*(void **)(in_ECX + 0x16));
  }
  if ((*(int *)(in_ECX + 6) == 2) && (*(void **)(in_ECX + 0x12) != (void *)0x0)) {
    crt::free(*(void **)(in_ECX + 0x12));
  }
  if (*(void **)(in_ECX + 0x1a) != (void *)0x0) {
    crt::free(*(void **)(in_ECX + 0x1a));
  }
  if (*(void **)(in_ECX + 0x1e) != (void *)0x0) {
    crt::free(*(void **)(in_ECX + 0x1e));
  }
  WSACleanup();
  return;
}

/* ---- 10002390 CHttpClient::GetHeaderValue  size=134  callers=1  [reversed] ----
 */
/* samp-re: reversed */

uint CHttpClient::GetHeaderValue(char *param_1,char *param_2,int param_3)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  int iVar4;
  char *pcVar5;
  uint uVar6;
  int in_ECX;
  uint uVar7;
  
  pcVar3 = param_1;
  do {
    cVar1 = *pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '\0');
  iVar4 = util::StrStrI(*(undefined4 *)(in_ECX + 0x1a),param_1);
  uVar6 = 0;
  if (iVar4 != 0) {
    pcVar3 = pcVar3 + ((iVar4 + 1) - (int)(param_1 + 1));
    pcVar5 = _strchr(pcVar3,10);
    if (pcVar5 == (char *)0x0) {
      pcVar2 = *(char **)(in_ECX + 0x1a);
      do {
        pcVar5 = pcVar2;
        pcVar2 = pcVar5 + 1;
      } while (*pcVar5 != '\0');
    }
    uVar6 = (int)pcVar5 - (int)pcVar3;
    if ((int)uVar6 <= param_3) {
      pcVar5 = param_2;
      for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
        *(undefined4 *)pcVar5 = *(undefined4 *)pcVar3;
        pcVar3 = pcVar3 + 4;
        pcVar5 = pcVar5 + 4;
      }
      for (uVar7 = uVar6 & 3; uVar7 != 0; uVar7 = uVar7 - 1) {
        *pcVar5 = *pcVar3;
        pcVar3 = pcVar3 + 1;
        pcVar5 = pcVar5 + 1;
      }
      param_2[uVar6] = '\0';
      return CONCAT31((int3)(uVar6 >> 8),1);
    }
  }
  return uVar6 & 0xffffff00;
}

/* ---- 10002420 CHttpClient::CloseConnection  size=9  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CHttpClient::CloseConnection(void)

{
  SOCKET *in_ECX;
  
  closesocket(*in_ECX);
  return;
}

/* ---- 10002430 CHttpClient::Send  size=62  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CHttpClient::Send(char *param_1)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  SOCKET *in_ECX;
  
  pcVar2 = param_1;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  iVar3 = send(*in_ECX,param_1,(int)pcVar2 - (int)(param_1 + 1),0);
  if (iVar3 < 0) {
    *(undefined4 *)((int)in_ECX + 0x32) = 4;
    return 0;
  }
  return 1;
}

/* ---- 10002470 CHttpClient::Recv  size=23  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CHttpClient::Recv(char *param_1,int param_2)

{
  SOCKET *in_ECX;
  
  recv(*in_ECX,param_1,param_2,0);
  return;
}

