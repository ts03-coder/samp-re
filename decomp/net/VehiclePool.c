/*
 * Module: net/VehiclePool (own)
 * Range: 0x1001E000-0x1001F100
 * Notes: "All vehicle waiting slots are consumed!", "vehicle %u was not deleted"
 * Functions: 33
 */

/* ---- 1001e050 CTextDrawPool::CTextDrawPool  size=36  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CTextDrawPool::CTextDrawPool(void)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = 0;
  do {
    *(undefined4 *)(in_ECX + 0x2400 + iVar1 * 4) = 0;
    *(undefined4 *)(in_ECX + iVar1 * 4) = 0;
    iVar1 = iVar1 + 1;
  } while (iVar1 != 0x900);
  game::InitTextDrawFonts();
  return;
}

/* ---- 1001e080 FUN_1001e080  size=30  callers=0  [todo] ----
 */
void FUN_1001e080(byte param_1)

{
  void *in_ECX;
  
  CTextDraw::Destruct();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 1001e0a0 CTextDrawPool::Delete  size=61  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CTextDrawPool::Delete(ushort param_1)

{
  void *_Memory;
  int in_ECX;
  uint uVar1;
  
  uVar1 = (uint)param_1;
  _Memory = *(void **)(in_ECX + 0x2400 + uVar1 * 4);
  if (_Memory != (void *)0x0) {
    CTextDraw::Destruct();
    crt::Delete(_Memory);
    *(undefined4 *)(in_ECX + 0x2400 + uVar1 * 4) = 0;
    *(undefined4 *)(in_ECX + uVar1 * 4) = 0;
  }
  return;
}

/* ---- 1001e0e0 CTextDrawPool::Draw  size=50  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CTextDrawPool::Draw(void)

{
  int in_ECX;
  int iVar1;
  
  iVar1 = 0;
  if ((g_pScoreboard == (int *)0x0) || (*g_pScoreboard == 0)) {
    do {
      if (*(int *)(in_ECX + iVar1 * 4) != 0) {
        CTextDraw::Draw();
      }
      iVar1 = iVar1 + 1;
    } while (iVar1 != 0x900);
  }
  return;
}

/* ---- 1001e120 CTextDrawPool::Unk_1001E120  size=36  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CTextDrawPool::Unk_1001E120(void)

{
  int in_ECX;
  int iVar1;
  
  iVar1 = 0;
  do {
    if (*(int *)(in_ECX + iVar1 * 4) != 0) {
      CTextDraw::CreatePreview();
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 != 0x900);
  return;
}

/* ---- 1001e150 CTextDrawPool::Unk_1001E150  size=36  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CTextDrawPool::Unk_1001E150(void)

{
  int in_ECX;
  int iVar1;
  
  iVar1 = 0;
  do {
    if (*(int *)(in_ECX + iVar1 * 4) != 0) {
      CTextDraw::DestroyPreview();
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 != 0x900);
  return;
}

/* ---- 1001e180 CTextDrawPool::~CTextDrawPool  size=64  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CTextDrawPool::~CTextDrawPool(void)

{
  void *_Memory;
  int in_ECX;
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = (undefined4 *)(in_ECX + 0x2400);
  iVar1 = 0x900;
  do {
    _Memory = (void *)*puVar2;
    if (_Memory != (void *)0x0) {
      CTextDraw::Destruct();
      crt::Delete(_Memory);
      *puVar2 = 0;
      puVar2[-0x900] = 0;
    }
    puVar2 = puVar2 + 1;
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  return;
}

/* ---- 1001e1c0 CTextDrawPool::New  size=155  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int CTextDrawPool::New(uint param_1,undefined4 param_2,undefined4 param_3)

{
  void *pvVar1;
  int iVar2;
  int in_ECX;
  uint uVar3;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1f8b;
  local_c = ExceptionList;
  uVar3 = param_1 & 0xffff;
  ExceptionList = &local_c;
  if (*(int *)(in_ECX + 0x2400 + uVar3 * 4) != 0) {
    ExceptionList = &local_c;
    Delete(param_1);
  }
  pvVar1 = crt::New(0x9d6);
  local_4 = 0;
  if (pvVar1 != (void *)0x0) {
    iVar2 = CTextDraw::Construct(param_2,param_3);
    if (iVar2 != 0) {
      *(int *)(in_ECX + 0x2400 + uVar3 * 4) = iVar2;
      *(undefined4 *)(in_ECX + uVar3 * 4) = 1;
      ExceptionList = local_c;
      return iVar2;
    }
  }
  ExceptionList = local_c;
  return 0;
}

/* ---- 1001e260 CVehiclePool::UpdateLastIndex  size=85  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CVehiclePool::UpdateLastIndex(void)

{
  int iVar1;
  int iVar2;
  int *in_ECX;
  int *piVar3;
  int iVar4;
  
  iVar4 = 0;
  piVar3 = in_ECX + 0xc1e;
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
  } while (iVar1 < 2000);
  *in_ECX = iVar4;
  return;
}

/* ---- 1001e2c0 CVehiclePool::CVehiclePool  size=99  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 * CVehiclePool::CVehiclePool(void)

{
  DWORD DVar1;
  undefined4 *in_ECX;
  undefined4 *puVar2;
  int iVar3;
  
  puVar2 = in_ECX + 0x44d;
  iVar3 = 2000;
  do {
    puVar2[2000] = 0;
    *puVar2 = 0;
    puVar2[4000] = 0;
    DVar1 = GetTickCount();
    puVar2[9000] = DVar1;
    puVar2 = puVar2 + 1;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  puVar2 = in_ECX + 0x3e9;
  for (iVar3 = 100; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *in_ECX = 0;
  in_ECX[0x5e25] = 1;
  return in_ECX;
}

/* ---- 1001e330 CVehiclePool::Delete  size=119  callers=4  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehiclePool::Delete(ushort param_1)

{
  undefined4 *puVar1;
  int in_ECX;
  uint uVar2;
  
  if (((param_1 < 2000) && (uVar2 = (uint)param_1, *(int *)(in_ECX + 0x3074 + uVar2 * 4) != 0)) &&
     (*(int *)(in_ECX + 0x1134 + uVar2 * 4) != 0)) {
    CVehicle::Unk_100B7950();
    puVar1 = *(undefined4 **)(in_ECX + 0x1134 + uVar2 * 4);
    *(undefined4 *)(in_ECX + 0x3074 + uVar2 * 4) = 0;
    if (puVar1 != (undefined4 *)0x0) {
      (**(code **)*puVar1)(1);
    }
    *(undefined4 *)(in_ECX + 0x1134 + uVar2 * 4) = 0;
    *(undefined4 *)(in_ECX + 0x4fb4 + uVar2 * 4) = 0;
    UpdateLastIndex();
    return 1;
  }
  return 0;
}

/* ---- 1001e3b0 CVehiclePool::LinkToInterior  size=36  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CVehiclePool::LinkToInterior(ushort param_1,undefined4 param_2)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x3074 + (uint)param_1 * 4) != 0) {
    CVehicle::LinkToInterior(param_2);
  }
  return;
}

/* ---- 1001e3e0 CVehiclePool::SetParamsForPlayer  size=84  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CVehiclePool::SetParamsForPlayer(ushort param_1,char param_2,undefined1 param_3)

{
  int iVar1;
  uint uVar2;
  int in_ECX;
  
  if ((((param_1 < 2000) && (uVar2 = (uint)param_1, *(int *)(in_ECX + 0x3074 + uVar2 * 4) != 0)) &&
      (iVar1 = *(int *)(in_ECX + 0x1134 + uVar2 * 4), iVar1 != 0)) &&
     (*(int *)(in_ECX + 0xbd14 + uVar2 * 4) != 0)) {
    if (param_2 != '\0') {
      *(undefined1 *)(iVar1 + 100) = 1;
      *(undefined4 *)(iVar1 + 0x65) = 0;
    }
    CVehicle::SetDoorsLocked(param_3);
  }
  return;
}

/* ---- 1001e440 CVehiclePool::FindIDFromGtaPtr  size=42  callers=21  [reversed] ----
 */
/* samp-re: reversed */

int CVehiclePool::FindIDFromGtaPtr(int param_1)

{
  int iVar1;
  int *in_ECX;
  int *piVar2;
  
  iVar1 = 1;
  if (0 < *in_ECX) {
    piVar2 = in_ECX + 0x13ee;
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

/* ---- 1001e470 CVehiclePool::GetRefFromId  size=32  callers=3  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehiclePool::GetRefFromId(int param_1)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4fb4 + param_1 * 4) != 0) {
    uVar1 = game::GetVehicleRef();
    return uVar1;
  }
  return 0xffff;
}

/* ---- 1001e4b0 CVehiclePool::FindNearestToCamera  size=112  callers=1  [reversed] ----
 */
/* samp-re: reversed */

ushort CVehiclePool::FindNearestToCamera(void)

{
  uint uVar1;
  int *in_ECX;
  ushort uVar2;
  ushort uVar3;
  float10 fVar4;
  float local_4;
  
  uVar3 = 0;
  local_4 = 10000.0;
  uVar2 = 0xffff;
  if (-1 < *in_ECX) {
    uVar1 = 0;
    do {
      if ((((uVar3 < 2000) && (in_ECX[uVar1 + 0xc1d] != 0)) && (in_ECX[uVar1 + 0x2f45] != 0)) &&
         (fVar4 = (float10)CEntity::GetDistanceFromCamera(), fVar4 < (float10)local_4)) {
        local_4 = (float)fVar4;
        uVar2 = uVar3;
      }
      uVar3 = uVar3 + 1;
      uVar1 = (uint)uVar3;
    } while ((int)uVar1 <= *in_ECX);
  }
  return uVar2;
}

/* ---- 1001e620 CVehiclePool::ProcessLicensePlates  size=100  callers=1  [reversed] ----
 * strings: 'XYZSR998'
 */
/* samp-re: reversed */

void CVehiclePool::ProcessLicensePlates(void)

{
  undefined4 uVar1;
  uint uVar2;
  int *in_ECX;
  uint uVar3;
  
  if (in_ECX[0x5e25] != 0) {
    if ((g_1026E8E8 != 0) && (*(int *)(g_1026E8E8 + 0x20) == 0)) {
      uVar1 = CLicensePlate::Create("XYZSR998");
      *(undefined4 *)(g_1026E8E8 + 0x20) = uVar1;
    }
    uVar3 = 0;
    if (-1 < *in_ECX) {
      uVar2 = 0;
      do {
        if (in_ECX[uVar2 + 0xc1d] != 0) {
          CVehicle::Unk_100B7900();
        }
        uVar3 = uVar3 + 1;
        uVar2 = uVar3 & 0xffff;
      } while ((int)uVar2 <= *in_ECX);
    }
  }
  return;
}

/* ---- 1001e690 CVehiclePool::Unk_1001E690  size=52  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CVehiclePool::Unk_1001E690(void)

{
  uint uVar1;
  int *in_ECX;
  uint uVar2;
  
  if (-1 < *in_ECX) {
    uVar1 = 0;
    uVar2 = 0;
    do {
      if (in_ECX[uVar1 + 0xc1d] != 0) {
        CVehicle::Unk_100B7950();
      }
      uVar2 = uVar2 + 1;
      uVar1 = uVar2 & 0xffff;
    } while ((int)uVar1 <= *in_ECX);
  }
  return;
}

/* ---- 1001e6d0 CVehiclePool::IsLineBlocked  size=131  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehiclePool::IsLineBlocked(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  int iVar2;
  int *in_ECX;
  int iVar3;
  int *piVar4;
  float10 fVar5;
  
  iVar3 = 0;
  if (-1 < *in_ECX) {
    piVar4 = in_ECX + 0x44d;
    do {
      if ((piVar4[2000] != 0) && (*piVar4 != 0)) {
        iVar2 = CEntity::Unk_1009ECC0();
        if (iVar2 != 0) {
          fVar5 = (float10)CEntity::GetDistanceFromLocalPlayerPed();
          if (fVar5 < (float10)300.0) {
            cVar1 = CEntity::Unk_1009F5D0();
            if (cVar1 == '\0') {
              cVar1 = CEntity::Unk_1009F4F0(param_1,param_2,1);
              if (cVar1 != '\0') {
                return 1;
              }
            }
          }
        }
      }
      iVar3 = iVar3 + 1;
      piVar4 = piVar4 + 1;
    } while (iVar3 <= *in_ECX);
  }
  return 0;
}

/* ---- 1001e760 CVehiclePool::FindIDByLineOfSight  size=121  callers=0  [reversed] ----
 */
/* samp-re: reversed */

int CVehiclePool::FindIDByLineOfSight(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined2 extraout_var;
  int iVar1;
  int *in_ECX;
  int *piVar2;
  int local_38;
  undefined1 local_34 [52];
  
  local_38 = 0;
  game::Unk_100B3280(param_2,param_3,local_34,&local_38,0,1,0,0,0,0,0,0);
  if (local_38 == 0) {
    return CONCAT22(extraout_var,0xffff);
  }
  iVar1 = 1;
  if (0 < *in_ECX) {
    piVar2 = in_ECX + 0x13ee;
    do {
      if (local_38 == *piVar2) {
        return iVar1;
      }
      iVar1 = iVar1 + 1;
      piVar2 = piVar2 + 1;
    } while (iVar1 <= *in_ECX);
  }
  return 0xffff;
}

/* ---- 1001e7e0 CVehiclePool::FindAlongRay  size=298  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4
CVehiclePool::FindAlongRay(float param_1,undefined4 *param_2,undefined4 *param_3,float param_4)

{
  int iVar1;
  undefined4 *puVar2;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  int *in_ECX;
  int *piVar6;
  int iVar7;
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
  local_10 = param_2[1];
  local_c = param_2[2];
  local_8 = param_4;
  local_28 = *param_3;
  local_24 = param_3[1];
  local_20 = param_3[2];
  local_1c = param_4;
  uVar4 = 0xffff;
  param_4 = 100000.0;
  param_2 = (undefined4 *)0xffff;
  if (-1 < *in_ECX) {
    piVar6 = in_ECX + 0x44d;
    iVar7 = 0;
    do {
      if ((((piVar6[2000] != 0) && (iVar1 = *piVar6, iVar1 != 0)) &&
          (iVar5 = CEntity::Unk_1009ECC0(), iVar5 != 0)) &&
         ((fVar8 = (float10)CEntity::GetDistanceFromLocalPlayerPed(), fVar8 < (float10)param_1 &&
          (iVar5 = CVehicle::Unk_100B6B90(), iVar5 == 0)))) {
        CEntity::Unk_1009E7E0(local_34);
        cVar3 = game::IsLineOfSightClear
                          (&local_14,&local_28,*(undefined4 *)(iVar1 + 0x40),local_34,0x3f800000,1);
        if ((cVar3 != '\0') &&
           (fVar8 = (float10)CEntity::GetDistanceFromPoint(*puVar2,puVar2[1],puVar2[2]),
           fVar8 < (float10)param_4)) {
          param_4 = (float)fVar8;
          param_2 = (undefined4 *)iVar7;
        }
      }
      iVar7 = iVar7 + 1;
      piVar6 = piVar6 + 1;
    } while (iVar7 <= *in_ECX);
    uVar4 = CONCAT22((short)((uint)*in_ECX >> 0x10),param_2._0_2_);
  }
  return uVar4;
}

/* ---- 1001e910 CVehiclePool::~CVehiclePool  size=25  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CVehiclePool::~CVehiclePool(void)

{
  int iVar1;
  
  iVar1 = 0;
  do {
    Delete(iVar1);
    iVar1 = iVar1 + 1;
  } while ((ushort)iVar1 < 2000);
  return;
}

/* ---- 1001e930 CVehiclePool::New  size=418  callers=2  [reversed] ----
 * strings: 'Warning: vehicle %u was not deleted'
 */
/* samp-re: reversed */

undefined4 CVehiclePool::New(ushort *param_1)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x1134 + (uint)*param_1 * 4) != 0) {
    CChat::AddInfoMessage(g_pChat,"Warning: vehicle %u was not deleted",(uint)*param_1);
    Delete(*param_1);
  }
  uVar1 = CGame::NewVehicle(*(undefined4 *)(param_1 + 1),*(undefined4 *)(param_1 + 3),
                            *(undefined4 *)(param_1 + 5),*(undefined4 *)(param_1 + 7),
                            *(undefined4 *)(param_1 + 9),*(undefined1 *)((int)param_1 + 0x27));
  *(undefined4 *)(in_ECX + 0x1134 + (uint)*param_1 * 4) = uVar1;
  if (*(int *)(in_ECX + 0x1134 + (uint)*param_1 * 4) != 0) {
    if (((char)param_1[0xb] != -1) || (*(char *)((int)param_1 + 0x17) != -1)) {
      CVehicle::SetColor((int)(char)param_1[0xb],(int)*(char *)((int)param_1 + 0x17));
    }
    CVehicle::SetHealth(*(undefined4 *)(param_1 + 0xc));
    *(undefined4 *)(in_ECX + 0x4fb4 + (uint)*param_1 * 4) =
         *(undefined4 *)(*(int *)(in_ECX + 0x1134 + (uint)*param_1 * 4) + 0x4c);
    *(undefined4 *)(in_ECX + 0x3074 + (uint)*param_1 * 4) = 1;
    *(undefined4 *)(in_ECX + 0x11ad4 + (uint)*param_1 * 0xc) = *(undefined4 *)(param_1 + 3);
    *(undefined4 *)(in_ECX + (*param_1 + 0x1792) * 0xc) = *(undefined4 *)(param_1 + 5);
    *(undefined4 *)(in_ECX + 0x11adc + (uint)*param_1 * 0xc) = *(undefined4 *)(param_1 + 7);
    if (((char)param_1[0xe] != '\0') && (*(int *)(in_ECX + 0x3074 + (uint)*param_1 * 4) != 0)) {
      CVehicle::LinkToInterior((char)param_1[0xe]);
    }
    if (((*(int *)((int)param_1 + 0x21) != 0) || (*(int *)((int)param_1 + 0x1d) != 0)) ||
       (*(char *)((int)param_1 + 0x25) != '\0')) {
      CVehicle::UpdateDamageStatus
                (*(int *)((int)param_1 + 0x21),*(undefined4 *)((int)param_1 + 0x1d),
                 *(undefined1 *)((int)param_1 + 0x25));
    }
    CVehicle::SetTireDamageStatus((char)param_1[0x13]);
    *(undefined4 *)(in_ECX + 0xbd14 + (uint)*param_1 * 4) = 1;
    *(undefined4 *)(in_ECX + 0xdc54 + (uint)*param_1 * 4) = 0;
    *(undefined4 *)(in_ECX + 0xfb94 + (uint)*param_1 * 4) = 0;
    UpdateLastIndex();
    return 1;
  }
  return 0;
}

/* ---- 1001eae0 CVehiclePool::SendVehicleDestroyed  size=211  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CVehiclePool::SendVehicleDestroyed(undefined4 param_1)

{
  undefined4 local_124;
  undefined1 local_120 [276];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e1fab;
  local_c = ExceptionList;
  if (*(short *)(*(int *)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) + 0x2f3a) + 0xfe) ==
      (short)param_1) {
    ExceptionList = &local_c;
    BitStream::BitStream();
    local_4 = 0;
    local_124 = param_1;
    BitStream::WriteBits(&local_124,0x10,1);
    (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e648c,local_120,1,10,0,0);
    *(undefined2 *)(*(int *)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) + 0x2f3a) + 0xfe) = 0xffff;
    local_4 = 0xffffffff;
    BitStream::~BitStream();
  }
  ExceptionList = local_c;
  return;
}

/* ---- 1001ebc0 CVehiclePool::ProcessWaitingList  size=178  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CVehiclePool::ProcessWaitingList(void)

{
  int iVar1;
  int in_ECX;
  int *piVar2;
  int iVar3;
  short *psVar4;
  
  piVar2 = (int *)(in_ECX + 0xfa4);
  psVar4 = (short *)(in_ECX + 4);
  iVar3 = 100;
  do {
    if (*piVar2 != 0) {
      iVar1 = CGame::IsModelLoaded(*(undefined4 *)(psVar4 + 1));
      if (iVar1 != 0) {
        New(psVar4);
        if (*(int *)(psVar4 + 1) == 0x219) {
          *psVar4 = *psVar4 + 1;
          psVar4[1] = 0x239;
          psVar4[2] = 0;
          New(psVar4);
          *psVar4 = *psVar4 + 1;
          New(psVar4);
          *psVar4 = *psVar4 + 1;
          New(psVar4);
        }
        if (*(int *)(psVar4 + 1) == 0x21a) {
          *psVar4 = *psVar4 + 1;
          psVar4[1] = 0x23a;
          psVar4[2] = 0;
          New(psVar4);
          *psVar4 = *psVar4 + 1;
          New(psVar4);
          *psVar4 = *psVar4 + 1;
          New(psVar4);
        }
        *piVar2 = 0;
      }
    }
    piVar2 = piVar2 + 1;
    psVar4 = psVar4 + 0x14;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  return;
}

/* ---- 1001ec80 CVehiclePool::Process  size=614  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CVehiclePool::Process(void)

{
  int iVar1;
  char cVar2;
  DWORD DVar3;
  int iVar4;
  DWORD DVar5;
  int *in_ECX;
  uint uVar6;
  uint uVar7;
  float10 fVar8;
  undefined4 uVar9;
  int local_10;
  
  DVar3 = GetTickCount();
  uVar6 = 0;
  uVar7 = 0;
  local_10 = 0;
  if (-1 < *in_ECX) {
    do {
      if ((((ushort)uVar7 < 2000) && (in_ECX[uVar6 + 0xc1d] == 1)) &&
         (iVar1 = in_ECX[uVar6 + 0x44d], in_ECX[uVar6 + 0x2f45] != 0)) {
        if ((in_ECX[uVar6 + 0x3715] == 0) || ((int)(DVar3 - in_ECX[uVar6 + 0x3ee5]) < 0x3a99)) {
          iVar4 = CVehicle::Unk_100B6B60();
          CVehicle::Unk_100B6900(iVar4 == 0);
          fVar8 = (float10)CVehicle::GetHealth();
          if ((float10)0.0 == fVar8) {
            SendVehicleDestroyed(uVar7);
            if (in_ECX[uVar6 + 0x3715] == 0) {
              in_ECX[uVar6 + 0x3715] = 1;
              DVar5 = GetTickCount();
              in_ECX[uVar6 + 0x3ee5] = DVar5;
            }
          }
          else {
            fVar8 = (float10)CEntity::GetDistanceFromCamera();
            iVar4 = CVehicle::GetVehicleSubtype();
            if (((iVar4 == 4) || (200.0 <= (float)fVar8)) ||
               (iVar4 = CVehicle::Unk_100B6B20(), iVar4 == 0)) {
              iVar4 = CVehicle::Unk_100B6BD0();
              if ((iVar4 == 0) &&
                 ((((iVar4 = CVehicle::Unk_100B74E0(), iVar4 == 0 ||
                    (iVar4 = CVehicle::GetTractor(), iVar4 == 0)) && (local_10 < 3)) &&
                  ((100 < (int)(DVar3 - in_ECX[uVar6 + 0x2775]) &&
                   (cVar2 = CLocalPlayer::ProcessUnoccupiedSync(uVar7,iVar1), cVar2 != '\0')))))) {
                DVar5 = GetTickCount();
                in_ECX[uVar6 + 0x2775] = DVar5;
                local_10 = local_10 + 1;
              }
              if (*(char *)(*(int *)(g_pNetGame + 0x3d5) + 0x2b) == '\0') {
                iVar4 = CVehicle::GetEngineState();
                if (iVar4 == -1) {
                  iVar4 = CVehicle::Unk_100B6850();
                  if (iVar4 == 0) {
                    uVar9 = 0;
                  }
                  else {
LAB_1001ee60:
                    uVar9 = 1;
                  }
LAB_1001ee62:
                  CVehicle::SetEngineState(uVar9);
                }
                else {
                  iVar4 = CVehicle::GetEngineState();
                  if (iVar4 == 0) {
                    uVar9 = 0;
                    goto LAB_1001ee62;
                  }
                  iVar4 = CVehicle::GetEngineState();
                  if (iVar4 == 1) goto LAB_1001ee60;
                }
                iVar4 = CVehicle::GetLightsState();
                if (iVar4 == 0) {
                  uVar9 = 0;
                  goto LAB_1001ee85;
                }
                iVar4 = CVehicle::GetLightsState();
                if (iVar4 == 1) goto LAB_1001ee81;
              }
              else {
                iVar4 = CVehicle::GetEngineState();
                CVehicle::SetEngineState(0 < iVar4);
                iVar4 = CVehicle::GetLightsState();
                if (iVar4 < 1) {
                  uVar9 = 0;
                }
                else {
LAB_1001ee81:
                  uVar9 = 1;
                }
LAB_1001ee85:
                CVehicle::SetLightsState(uVar9);
              }
              iVar1 = *(int *)(iVar1 + 0x4c);
              if (iVar1 != in_ECX[uVar6 + 0x13ed]) {
                in_ECX[uVar6 + 0x13ed] = iVar1;
              }
              CVehicle::Unk_100B6AA0();
              CVehicle::Unk_100B6E50();
            }
            else {
              SendVehicleDestroyed(uVar7);
            }
          }
        }
        else {
          Delete(uVar7);
        }
      }
      uVar7 = uVar7 + 1;
      uVar6 = uVar7 & 0xffff;
    } while ((int)uVar6 <= *in_ECX);
  }
  return;
}

/* ---- 1001eef0 RakNet::EncryptChecksum  size=34  callers=1  [reversed] ----
 */
/* samp-re: reversed */

byte RakNet::EncryptChecksum(int param_1,int param_2)

{
  byte bVar1;
  int iVar2;
  
  bVar1 = 0;
  iVar2 = 0;
  if (param_2 != 0) {
    do {
      bVar1 = bVar1 ^ *(byte *)(iVar2 + param_1) & 0xaa;
      iVar2 = iVar2 + 1;
    } while (iVar2 != param_2);
  }
  return bVar1;
}

/* ---- 1001ef20 RakNet::EncryptBuffer  size=74  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void RakNet::EncryptBuffer(byte param_1,byte param_2,int param_3,int param_4)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = 0;
  iVar3 = 0;
  if (param_4 != 0) {
    do {
      bVar1 = (&DAT_100fe4e8)[*(byte *)(iVar3 + param_3)];
      *(byte *)(iVar3 + param_3) = bVar1;
      if (iVar4 == 0) {
        iVar4 = 1;
        bVar2 = param_1;
      }
      else {
        iVar4 = iVar4 + -1;
        bVar2 = param_2;
      }
      *(byte *)(iVar3 + param_3) = bVar1 ^ bVar2;
      iVar3 = iVar3 + 1;
    } while (iVar3 != param_4);
  }
  return;
}

/* ---- 1001ef70 RakNet::EncryptPacket  size=86  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void RakNet::EncryptPacket(undefined1 *param_1,undefined4 *param_2,uint *param_3)

{
  undefined1 uVar1;
  undefined1 uVar2;
  uint uVar3;
  uint uVar4;
  undefined4 *puVar5;
  
  uVar1 = g_10118A50;
  uVar2 = EncryptChecksum(param_2,*param_3);
  *param_1 = uVar2;
  uVar4 = *param_3;
  puVar5 = (undefined4 *)(param_1 + 1);
  for (uVar3 = uVar4 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
    *puVar5 = *param_2;
    param_2 = param_2 + 1;
    puVar5 = puVar5 + 1;
  }
  for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
    *(undefined1 *)puVar5 = *(undefined1 *)param_2;
    param_2 = (undefined4 *)((int)param_2 + 1);
    puVar5 = (undefined4 *)((int)puVar5 + 1);
  }
  EncryptBuffer(0,uVar1,param_1 + 1,*param_3);
  *param_3 = *param_3 + 1;
  return;
}

/* ---- 1001efd0 RakNet::InitEncryption  size=16  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void RakNet::InitEncryption(ushort param_1)

{
  _g_10118A50 = param_1 ^ 0xcccc;
  return;
}

/* ---- 1001eff0 BitStream::BitStream  size=33  callers=75  [reversed] ----
 */
/* samp-re: reversed */

void BitStream::BitStream(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = 0;
  in_ECX[1] = 0x800;
  in_ECX[2] = 0;
  in_ECX[3] = (int)in_ECX + 0x11;
  *(undefined1 *)(in_ECX + 4) = 1;
  return;
}

/* ---- 1001f020 BitStream::BitStream(int)  size=86  callers=8  [reversed] ----
 */
/* samp-re: reversed */

void BitStream::BitStream_int_(size_t param_1)

{
  void *pvVar1;
  undefined4 *in_ECX;
  
  *in_ECX = 0;
  in_ECX[2] = 0;
  if ((int)param_1 < 0x101) {
    in_ECX[3] = (int)in_ECX + 0x11;
    in_ECX[1] = 0x800;
    *(undefined1 *)(in_ECX + 4) = 1;
    return;
  }
  pvVar1 = crt::malloc(param_1);
  in_ECX[3] = pvVar1;
  in_ECX[1] = param_1 * 8;
  *(undefined1 *)(in_ECX + 4) = 1;
  return;
}

/* ---- 1001f080 BitStream::BitStream(char)  size=127  callers=25  [reversed] ----
 */
/* samp-re: reversed */

void BitStream::BitStream_char_(undefined4 *param_1,uint param_2,char param_3)

{
  undefined4 *puVar1;
  int *in_ECX;
  uint uVar2;
  
  *in_ECX = param_2 * 8;
  in_ECX[2] = 0;
  *(char *)(in_ECX + 4) = param_3;
  in_ECX[1] = param_2 * 8;
  if (param_3 == '\0') {
    in_ECX[3] = (int)param_1;
    return;
  }
  if (param_2 != 0) {
    if (param_2 < 0x100) {
      puVar1 = (undefined4 *)((int)in_ECX + 0x11);
      in_ECX[1] = 0x800;
    }
    else {
      puVar1 = crt::malloc(param_2);
    }
    uVar2 = param_2 >> 2;
    in_ECX[3] = (int)puVar1;
    for (; uVar2 != 0; uVar2 = uVar2 - 1) {
      *puVar1 = *param_1;
      param_1 = param_1 + 1;
      puVar1 = puVar1 + 1;
    }
    for (param_2 = param_2 & 3; param_2 != 0; param_2 = param_2 - 1) {
      *(undefined1 *)puVar1 = *(undefined1 *)param_1;
      param_1 = (undefined4 *)((int)param_1 + 1);
      puVar1 = (undefined4 *)((int)puVar1 + 1);
    }
    return;
  }
  in_ECX[3] = 0;
  return;
}

