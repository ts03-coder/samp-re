/*
 * Module: game/Debug (own)
 * Range: 0x1009C000-0x100A0180
 * Notes: HeightMap, "Vehicle Select", DEBUGSCRIPT, AddStaticVehicle
 * Functions: 158
 */

/* ---- 1009c040 CActorPed::Destruct  size=70  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CActorPed::Destruct(void)

{
  undefined4 *in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e4628;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  *in_ECX = &PTR_ScalarDelete_100ec298;
  local_4 = 0;
  DestroyPed();
  *in_ECX = &PTR_ScalarDelete_100ec28c;
  ExceptionList = local_c;
  return;
}

/* ---- 1009c090 CActorPed::ScalarDelete  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CActorPed::ScalarDelete(byte param_1)

{
  void *in_ECX;
  
  Destruct();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 1009c0b0 game::SaveCameraZoomAspect  size=27  callers=4  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void game::SaveCameraZoomAspect(void)

{
  _DAT_10143d20 = *DAT_101039bc;
  _DAT_101468d8 = *DAT_101039b8;
  return;
}

/* ---- 1009c0d0 game::RestoreCameraZoomAspect  size=28  callers=4  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void game::RestoreCameraZoomAspect(void)

{
  *DAT_101039bc = _DAT_10143d20;
  *DAT_101039b8 = _DAT_101468d8;
  return;
}

/* ---- 1009c0f0 game::SetPlayerCameraZoomAspect  size=31  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::SetPlayerCameraZoomAspect(byte param_1,undefined4 param_2,undefined4 param_3)

{
  (&DAT_10143e00)[param_1] = param_2;
  (&DAT_10146908)[param_1] = param_3;
  return;
}

/* ---- 1009c110 game::GetAspectRatioMinusOne  size=14  callers=1  [reversed] ----
 */
/* samp-re: reversed */

float10 game::GetAspectRatioMinusOne(void)

{
  return (float10)*DAT_101039b8 - (float10)1.0;
}

/* ---- 1009c120 game::GetCameraZoomNormalized  size=20  callers=1  [reversed] ----
 */
/* samp-re: reversed */

float10 game::GetCameraZoomNormalized(void)

{
  return ((float10)*DAT_101039bc - (float10)35.0) * (float10)0.028571429;
}

/* ---- 1009c140 game::ApplyPlayerZoomAspect  size=57  callers=4  [reversed] ----
 */
/* samp-re: reversed */

void game::ApplyPlayerZoomAspect(byte param_1)

{
  *DAT_101039bc = (float)(&DAT_10143e00)[param_1] * 35.0 + 35.0;
  *DAT_101039b8 = (float)(&DAT_10146908)[param_1] + 1.0;
  return;
}

/* ---- 1009c180 game::SetPlayerCameraMode  size=18  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::SetPlayerCameraMode(undefined1 param_1,byte param_2)

{
  *(undefined1 *)((int)&DAT_10143d28 + (uint)param_2) = param_1;
  return;
}

/* ---- 1009c1a0 game::GetPlayerCameraMode  size=14  callers=9  [reversed] ----
 */
/* samp-re: reversed */

undefined1 game::GetPlayerCameraMode(byte param_1)

{
  return *(undefined1 *)((int)&DAT_10143d28 + (uint)param_1);
}

/* ---- 1009c1b0 game::GetLocalCameraMode  size=8  callers=5  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::GetLocalCameraMode(void)

{
  return CONCAT31((int3)((uint)DAT_1011395c >> 8),*DAT_1011395c);
}

/* ---- 1009c1c0 game::InitPlayerContexts  size=99  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::InitPlayerContexts(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = &DAT_10144148;
  for (iVar1 = 0xc; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = &DAT_10144178;
  for (iVar1 = 0x9d8; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = &DAT_10143d28;
  for (iVar1 = 0x34; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0x4040404;
    puVar2 = puVar2 + 1;
  }
  *(undefined2 *)puVar2 = 0x404;
  puVar2 = &DAT_10146c50;
  for (iVar1 = 0x906; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0x4479c000;
    puVar2 = puVar2 + 1;
  }
  puVar2 = &DAT_10146908;
  for (iVar1 = 0xd2; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0x3eaaaa9f;
    puVar2 = puVar2 + 1;
  }
  puVar2 = &DAT_10143e00;
  for (iVar1 = 0xd2; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0x3f800000;
    puVar2 = puVar2 + 1;
  }
  return;
}

/* ---- 1009c230 game::SaveLocalCameraAim  size=23  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void game::SaveLocalCameraAim(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  puVar2 = DAT_101039b0;
  puVar3 = &DAT_10144148;
  for (iVar1 = 0xc; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  return;
}

/* ---- 1009c250 game::RestoreLocalCameraAim  size=23  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void game::RestoreLocalCameraAim(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  puVar2 = &DAT_10144148;
  puVar3 = DAT_101039b0;
  for (iVar1 = 0xc; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  return;
}

/* ---- 1009c270 game::GetLocalCameraAim  size=6  callers=8  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::GetLocalCameraAim(void)

{
  return DAT_101039b0;
}

/* ---- 1009c280 game::SetCameraAim  size=34  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::SetCameraAim(int param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = &DAT_10144178 + param_1 * 0xc;
  for (iVar1 = 0xc; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = *param_2;
    param_2 = param_2 + 1;
    puVar2 = puVar2 + 1;
  }
  return;
}

/* ---- 1009c2b0 game::ApplyPlayerCameraAim  size=36  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void game::ApplyPlayerCameraAim(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  puVar2 = &DAT_10144178 + param_1 * 0xc;
  puVar3 = DAT_101039b0;
  for (iVar1 = 0xc; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  return;
}

/* ---- 1009c2e0 game::GetPlayerCameraFront  size=18  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 * game::GetPlayerCameraFront(int param_1)

{
  return &DAT_10144178 + param_1 * 0xc;
}

/* ---- 1009c300 game::SetPlayerWeaponSkill  size=48  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::SetPlayerWeaponSkill(int param_1,int param_2,ushort param_3)

{
  if ((param_2 < 0xb) && (param_1 < 0xd2)) {
    (&DAT_10146c50)[param_1 * 0xb + param_2] = (float)param_3;
  }
  return;
}

/* ---- 1009c330 game::SetLocalWeaponSkill  size=45  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::SetLocalWeaponSkill(int param_1,ushort param_2)

{
  int iVar1;
  
  iVar1 = DAT_101039b4;
  if (param_1 < 0xb) {
    *(float *)(&DAT_101468dc + param_1 * 4) = (float)param_2;
    *(float *)(iVar1 + 0x114 + param_1 * 4) = (float)param_2;
  }
  return;
}

/* ---- 1009c360 FUN_1009c360  size=191  callers=0  [todo] ----
 */
void FUN_1009c360(float *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  float local_7c;
  float local_78;
  float local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  float local_58;
  float local_54;
  float local_50;
  undefined1 local_4c [4];
  float local_48;
  float local_44;
  undefined1 local_40 [8];
  float local_38;
  float local_28;
  float local_18;
  
  local_58 = param_1[3];
  local_54 = param_1[4];
  local_50 = param_1[5];
  local_64 = param_2;
  local_60 = param_3;
  local_5c = param_4;
  local_70 = 0;
  local_6c = 0;
  local_68 = 0x3f800000;
  D3DXMatrixLookAtRH(local_40,&local_58,&local_64,&local_70);
  local_7c = -local_38;
  local_78 = -local_28;
  local_74 = -local_18;
  game::CalcCameraUp(&local_7c,local_4c);
  *param_1 = local_78;
  param_1[2] = local_74;
  param_1[9] = local_48;
  param_1[0xb] = local_44;
  return;
}

/* ---- 1009c420 game::SaveLocalWeaponSkills  size=137  callers=10  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void game::SaveLocalWeaponSkills(void)

{
  _DAT_101468dc = *(undefined4 *)(DAT_101039b4 + 0x114);
  _DAT_101468e0 = *(undefined4 *)(DAT_101039b4 + 0x118);
  _DAT_101468e4 = *(undefined4 *)(DAT_101039b4 + 0x11c);
  _DAT_101468e8 = *(undefined4 *)(DAT_101039b4 + 0x120);
  _DAT_101468ec = *(undefined4 *)(DAT_101039b4 + 0x124);
  _DAT_101468f0 = *(undefined4 *)(DAT_101039b4 + 0x128);
  _DAT_101468f4 = *(undefined4 *)(DAT_101039b4 + 300);
  _DAT_101468f8 = *(undefined4 *)(DAT_101039b4 + 0x130);
  _DAT_101468fc = *(undefined4 *)(DAT_101039b4 + 0x134);
  _DAT_10146900 = *(undefined4 *)(DAT_101039b4 + 0x138);
  _DAT_10146904 = *(undefined4 *)(DAT_101039b4 + 0x13c);
  return;
}

/* ---- 1009c4b0 game::RestoreLocalWeaponSkills  size=195  callers=9  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void game::RestoreLocalWeaponSkills(void)

{
  *(undefined4 *)(DAT_101039b4 + 0x114) = _DAT_101468dc;
  *(undefined4 *)(DAT_101039b4 + 0x118) = _DAT_101468e0;
  *(undefined4 *)(DAT_101039b4 + 0x11c) = _DAT_101468e4;
  *(undefined4 *)(DAT_101039b4 + 0x120) = _DAT_101468e8;
  *(undefined4 *)(DAT_101039b4 + 0x124) = _DAT_101468ec;
  *(undefined4 *)(DAT_101039b4 + 0x128) = _DAT_101468f0;
  *(undefined4 *)(DAT_101039b4 + 300) = _DAT_101468f4;
  *(undefined4 *)(DAT_101039b4 + 0x130) = _DAT_101468f8;
  *(undefined4 *)(DAT_101039b4 + 0x134) = _DAT_101468fc;
  *(undefined4 *)(DAT_101039b4 + 0x138) = _DAT_10146900;
  *(undefined4 *)(DAT_101039b4 + 0x13c) = _DAT_10146904;
  return;
}

/* ---- 1009c580 game::MaxLocalWeaponSkills  size=142  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::MaxLocalWeaponSkills(void)

{
  *(undefined4 *)(DAT_101039b4 + 0x114) = 0x4479c000;
  *(undefined4 *)(DAT_101039b4 + 0x118) = 0x4479c000;
  *(undefined4 *)(DAT_101039b4 + 0x11c) = 0x4479c000;
  *(undefined4 *)(DAT_101039b4 + 0x120) = 0x4479c000;
  *(undefined4 *)(DAT_101039b4 + 0x124) = 0x4479c000;
  *(undefined4 *)(DAT_101039b4 + 0x128) = 0x4479c000;
  *(undefined4 *)(DAT_101039b4 + 300) = 0x4479c000;
  *(undefined4 *)(DAT_101039b4 + 0x130) = 0x4479c000;
  *(undefined4 *)(DAT_101039b4 + 0x134) = 0x4479c000;
  *(undefined4 *)(DAT_101039b4 + 0x138) = 0x4479c000;
  *(undefined4 *)(DAT_101039b4 + 0x13c) = 0x4479c000;
  SaveLocalWeaponSkills();
  return;
}

/* ---- 1009c610 game::ApplyPlayerWeaponSkills  size=208  callers=9  [reversed] ----
 */
/* samp-re: reversed */

void game::ApplyPlayerWeaponSkills(int param_1)

{
  int iVar1;
  
  iVar1 = param_1 * 0x2c;
  *(undefined4 *)(DAT_101039b4 + 0x114) = (&DAT_10146c50)[param_1 * 0xb];
  *(undefined4 *)(DAT_101039b4 + 0x118) = (&DAT_10146c54)[param_1 * 0xb];
  *(undefined4 *)(DAT_101039b4 + 0x11c) = *(undefined4 *)(&DAT_10146c58 + iVar1);
  *(undefined4 *)(DAT_101039b4 + 0x120) = *(undefined4 *)(&DAT_10146c5c + iVar1);
  *(undefined4 *)(DAT_101039b4 + 0x124) = *(undefined4 *)(&DAT_10146c60 + iVar1);
  *(undefined4 *)(DAT_101039b4 + 0x128) = *(undefined4 *)(&DAT_10146c64 + iVar1);
  *(undefined4 *)(DAT_101039b4 + 300) = *(undefined4 *)(&DAT_10146c68 + iVar1);
  *(undefined4 *)(DAT_101039b4 + 0x130) = *(undefined4 *)(&DAT_10146c6c + iVar1);
  *(undefined4 *)(DAT_101039b4 + 0x134) = *(undefined4 *)(&DAT_10146c70 + iVar1);
  *(undefined4 *)(DAT_101039b4 + 0x138) = *(undefined4 *)(&DAT_10146c74 + iVar1);
  *(undefined4 *)(DAT_101039b4 + 0x13c) = *(undefined4 *)(&DAT_10146c78 + iVar1);
  return;
}

/* ---- 1009c6e0 game::GetAnimIndex  size=220  callers=1  [reversed] ----
 * strings: '%s:%s'; 'AIRPORT:THRW_BARL_THRW'; 'AIRPORT:THRW_BARL_THRW'
 */
/* samp-re: reversed */

int game::GetAnimIndex(char *param_1,char *param_2)

{
  char cVar1;
  byte bVar2;
  char *pcVar3;
  char *pcVar4;
  byte *pbVar5;
  int iVar6;
  int iVar7;
  byte *pbVar8;
  bool bVar9;
  byte local_28 [40];
  
  iVar7 = 0;
  if ((param_1 == (char *)0x0) || (param_2 == (char *)0x0)) {
    return 0xffff;
  }
  pcVar3 = param_1;
  do {
    cVar1 = *pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '\0');
  pcVar4 = param_2;
  do {
    cVar1 = *pcVar4;
    pcVar4 = pcVar4 + 1;
  } while (cVar1 != '\0');
  if ((char *)0x24 < pcVar3 + (int)(pcVar4 + (-(int)(param_2 + 1) - (int)(param_1 + 1)))) {
    return 0xffff;
  }
  PrintStats((char *)local_28,"%s:%s",param_1,param_2);
  util::StrUpper(local_28);
  pcVar3 = s_AIRPORT_THRW_BARL_THRW_101039d0;
  do {
    pbVar5 = local_28;
    pbVar8 = (byte *)pcVar3;
    do {
      bVar2 = *pbVar5;
      bVar9 = bVar2 < *pbVar8;
      if (bVar2 != *pbVar8) {
LAB_1009c788:
        iVar6 = (1 - (uint)bVar9) - (uint)(bVar9 != 0);
        goto LAB_1009c78d;
      }
      if (bVar2 == 0) break;
      bVar2 = pbVar5[1];
      bVar9 = bVar2 < pbVar8[1];
      if (bVar2 != pbVar8[1]) goto LAB_1009c788;
      pbVar5 = pbVar5 + 2;
      pbVar8 = pbVar8 + 2;
    } while (bVar2 != 0);
    iVar6 = 0;
LAB_1009c78d:
    if (iVar6 == 0) {
      return iVar7 + 1;
    }
    pcVar3 = pcVar3 + 0x24;
    iVar7 = iVar7 + 1;
    if (pcVar3 == &DAT_101138a0) {
      return 0xffff;
    }
  } while( true );
}

/* ---- 1009c7c0 game::GetAnimName  size=34  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined * game::GetAnimName(short param_1)

{
  if ((param_1 < 0x715) && (0 < param_1)) {
    return &DAT_101039ac + param_1 * 0x24;
  }
  return (undefined *)0x0;
}

/* ---- 1009c7f0 game::InitAnimTable  size=193  callers=1  [reversed] ----
 * strings: 'AIRPORT:THRW_BARL_THRW'; 'AIRPORT:THRW_BARL_THRW'; 'AIRPORT:THRW_BARL_THRW'; 'AIRPORT:THRW_BARL_THRW'
 */
/* samp-re: reversed */

void game::InitAnimTable(void)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *puVar6;
  char local_40 [64];
  
  iVar5 = 0;
  puVar6 = &DAT_10149068;
  do {
    local_40[0x20] = '\0';
    local_40[0x21] = '\0';
    local_40[0x22] = '\0';
    local_40[0x23] = '\0';
    local_40[0] = '\0';
    local_40[1] = '\0';
    local_40[2] = '\0';
    local_40[3] = '\0';
    local_40[0x24] = '\0';
    local_40[0x25] = '\0';
    local_40[0x26] = '\0';
    local_40[0x27] = '\0';
    local_40[4] = '\0';
    local_40[5] = '\0';
    local_40[6] = '\0';
    local_40[7] = '\0';
    local_40[0x28] = '\0';
    local_40[0x29] = '\0';
    local_40[0x2a] = '\0';
    local_40[0x2b] = '\0';
    local_40[8] = '\0';
    local_40[9] = '\0';
    local_40[10] = '\0';
    local_40[0xb] = '\0';
    local_40[0x2c] = '\0';
    local_40[0x2d] = '\0';
    local_40[0x2e] = '\0';
    local_40[0x2f] = '\0';
    local_40[0xc] = '\0';
    local_40[0xd] = '\0';
    local_40[0xe] = '\0';
    local_40[0xf] = '\0';
    local_40[0x30] = '\0';
    local_40[0x31] = '\0';
    local_40[0x32] = '\0';
    local_40[0x33] = '\0';
    local_40[0x10] = '\0';
    local_40[0x11] = '\0';
    local_40[0x12] = '\0';
    local_40[0x13] = '\0';
    local_40[0x34] = '\0';
    local_40[0x35] = '\0';
    local_40[0x36] = '\0';
    local_40[0x37] = '\0';
    local_40[0x14] = '\0';
    local_40[0x15] = '\0';
    local_40[0x16] = '\0';
    local_40[0x17] = '\0';
    local_40[0x38] = '\0';
    local_40[0x39] = '\0';
    local_40[0x3a] = '\0';
    local_40[0x3b] = '\0';
    local_40[0x18] = '\0';
    local_40[0x19] = '\0';
    local_40[0x1a] = '\0';
    local_40[0x1b] = '\0';
    local_40[0x3c] = '\0';
    local_40[0x3d] = '\0';
    local_40[0x3e] = '\0';
    local_40[0x3f] = '\0';
    local_40[0x1c] = '\0';
    local_40[0x1d] = '\0';
    local_40[0x1e] = '\0';
    local_40[0x1f] = '\0';
    pcVar3 = _strchr(s_AIRPORT_THRW_BARL_THRW_101039d0 + iVar5,0x3a);
    if (pcVar3 != (char *)0x0) {
      _strncpy(local_40 + 0x20,s_AIRPORT_THRW_BARL_THRW_101039d0 + iVar5,
               (size_t)(pcVar3 + (-0x101039d0 - iVar5)));
      pcVar3 = pcVar3 + 1;
      iVar2 = -(int)pcVar3;
      do {
        cVar1 = *pcVar3;
        pcVar3[(int)(local_40 + iVar2)] = cVar1;
        pcVar3 = pcVar3 + 1;
      } while (cVar1 != '\0');
      uVar4 = Unk_100B3BF0(local_40);
      *puVar6 = uVar4;
    }
    puVar6 = puVar6 + 1;
    iVar5 = iVar5 + 0x24;
  } while (puVar6 != &DAT_1014acb8);
  return;
}

/* ---- 1009c8c0 game::FindAnimByValue  size=30  callers=2  [reversed] ----
 */
/* samp-re: reversed */

int game::FindAnimByValue(int param_1)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    piVar1 = &DAT_10149068 + iVar2;
    iVar2 = iVar2 + 1;
    if (*piVar1 == param_1) {
      return iVar2;
    }
  } while (iVar2 != 0x714);
  return 0xffff;
}

/* ---- 1009c8e0 game::HideBuilding  size=40  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::HideBuilding(int param_1)

{
  int iVar1;
  
  *(undefined1 *)(param_1 + 0x2f) = 1;
  *(float *)(param_1 + 0xc) = *(float *)(param_1 + 0xc) - 2000.0;
  iVar1 = *(int *)(param_1 + 0x14);
  if (iVar1 != 0) {
    *(float *)(iVar1 + 0x38) = *(float *)(iVar1 + 0x38) - 2000.0;
  }
  return;
}

/* ---- 1009c910 game::HideBuildingChecked  size=44  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::HideBuildingChecked(int param_1)

{
  int iVar1;
  
  if (param_1 != 0) {
    *(undefined1 *)(param_1 + 0x2f) = 1;
    *(float *)(param_1 + 0xc) = *(float *)(param_1 + 0xc) - 2000.0;
    iVar1 = *(int *)(param_1 + 0x14);
    if (iVar1 != 0) {
      *(float *)(iVar1 + 0x38) = *(float *)(iVar1 + 0x38) - 2000.0;
    }
  }
  return;
}

/* ---- 1009c940 game::IsBuildingRemoved  size=109  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4
game::IsBuildingRemoved(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int *piVar1;
  int iVar2;
  float10 fVar3;
  
  iVar2 = 0;
  if (DAT_1014fad8 != 0) {
    piVar1 = &DAT_1014acb8;
    do {
      if ((*piVar1 == -1) || (param_1 == *piVar1)) {
        fVar3 = (float10)Distance3D(param_2,param_3,param_4,piVar1[1],piVar1[2],piVar1[3]);
        if (fVar3 < (float10)(float)piVar1[4] != (fVar3 == (float10)(float)piVar1[4])) {
          return 1;
        }
      }
      iVar2 = iVar2 + 1;
      piVar1 = piVar1 + 5;
    } while (iVar2 != DAT_1014fad8);
  }
  return 0;
}

/* ---- 1009c9b0 game::ClearNodesNear  size=181  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void game::ClearNodesNear(undefined4 param_1,undefined4 param_2,undefined4 param_3,float param_4)

{
  short *psVar1;
  float10 fVar2;
  int local_8;
  
  if (0 < _DAT_00c73f98) {
    psVar1 = (short *)&DAT_00c73fa4;
    local_8 = _DAT_00c73f98;
    do {
      fVar2 = (float10)Distance3D((float)(int)psVar1[-2] * 0.25,(float)(int)psVar1[-1] * 0.25,
                                  (float)(int)*psVar1 * 0.25,param_1,param_2,param_3);
      if (fVar2 < (float10)param_4) {
        psVar1[-2] = 0;
        psVar1[-1] = 0;
        *psVar1 = 0;
        psVar1[1] = 0;
        psVar1[2] = 0;
        psVar1[3] = 0;
      }
      psVar1 = psVar1 + 9;
      local_8 = local_8 + -1;
    } while (local_8 != 0);
  }
  return;
}

/* ---- 1009ca70 game::RemoveBuildingsInSphere  size=446  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::RemoveBuildingsInSphere
               (uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,float param_5)

{
  int iVar1;
  int *piVar2;
  float10 fVar3;
  int iVar4;
  int iVar5;
  int local_4;
  
  iVar1 = PoolObjects_B74498();
  ClearNodesNear(param_2,param_3,param_4,0x43fa0000);
  piVar2 = (int *)(iVar1 + 0x14);
  local_4 = 20000;
  do {
    if (((piVar2[-5] != 0) && (piVar2[-5] != 0x863c40)) &&
       ((*(ushort *)((int)piVar2 + 0xe) == param_1 || (param_1 == 0xffffffff)))) {
      iVar1 = *piVar2;
      if (iVar1 == 0) {
        iVar5 = piVar2[-2];
        iVar4 = piVar2[-3];
        iVar1 = piVar2[-4];
      }
      else {
        iVar5 = *(int *)(iVar1 + 0x38);
        iVar4 = *(int *)(iVar1 + 0x34);
        iVar1 = *(int *)(iVar1 + 0x30);
      }
      fVar3 = (float10)Distance3D(iVar1,iVar4,iVar5,param_2,param_3,param_4);
      if (fVar3 < (float10)param_5 != (fVar3 == (float10)param_5)) {
        HideBuildingChecked(piVar2 + -5);
      }
    }
    piVar2 = piVar2 + 0xe;
    local_4 = local_4 + -1;
  } while (local_4 != 0);
  iVar1 = PoolObjects_B744A0();
  piVar2 = (int *)(iVar1 + 0x14);
  local_4 = 4000;
  do {
    if (((piVar2[-5] != 0) && (piVar2[-5] != 0x863c40)) &&
       ((*(ushort *)((int)piVar2 + 0xe) == param_1 || (param_1 == 0xffffffff)))) {
      iVar1 = *piVar2;
      if (iVar1 == 0) {
        iVar5 = piVar2[-2];
        iVar4 = piVar2[-3];
        iVar1 = piVar2[-4];
      }
      else {
        iVar5 = *(int *)(iVar1 + 0x38);
        iVar4 = *(int *)(iVar1 + 0x34);
        iVar1 = *(int *)(iVar1 + 0x30);
      }
      fVar3 = (float10)Distance3D(iVar1,iVar4,iVar5,param_2,param_3,param_4);
      if (fVar3 < (float10)param_5 != (fVar3 == (float10)param_5)) {
        HideBuildingChecked(piVar2 + -5);
      }
    }
    piVar2 = piVar2 + 0xe;
    local_4 = local_4 + -1;
  } while (local_4 != 0);
  iVar1 = PoolObjects_B7449C();
  piVar2 = (int *)(iVar1 + 0x14);
  local_4 = 3000;
  do {
    if (((piVar2[-5] != 0) && (piVar2[-5] != 0x863c40)) &&
       ((*(ushort *)((int)piVar2 + 0xe) == param_1 || (param_1 == 0xffffffff)))) {
      iVar1 = *piVar2;
      if (iVar1 == 0) {
        iVar5 = piVar2[-2];
        iVar4 = piVar2[-3];
        iVar1 = piVar2[-4];
      }
      else {
        iVar5 = *(int *)(iVar1 + 0x38);
        iVar4 = *(int *)(iVar1 + 0x34);
        iVar1 = *(int *)(iVar1 + 0x30);
      }
      fVar3 = (float10)Distance3D(iVar1,iVar4,iVar5,param_2,param_3,param_4);
      if (fVar3 < (float10)param_5 != (fVar3 == (float10)param_5)) {
        HideBuilding(piVar2 + -5);
      }
    }
    piVar2 = piVar2 + 0x67;
    local_4 = local_4 + -1;
  } while (local_4 != 0);
  return;
}

/* ---- 1009ccc0 game::RemoveBuilding  size=101  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void game::RemoveBuilding
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
               undefined4 param_5)

{
  RemoveBuildingsInSphere(param_1,param_2,param_3,param_4,param_5);
  (&DAT_1014acb8)[DAT_1014fad8 * 5] = param_1;
  (&DAT_1014acbc)[DAT_1014fad8 * 5] = param_2;
  (&DAT_1014acc0)[DAT_1014fad8 * 5] = param_3;
  (&DAT_1014acc4)[DAT_1014fad8 * 5] = param_4;
  (&DAT_1014acc8)[DAT_1014fad8 * 5] = param_5;
  DAT_1014fad8 = DAT_1014fad8 + 1;
  return;
}

/* ---- 1009cd30 CCamera::Unk_1009CD30  size=26  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CCamera::Unk_1009CD30(undefined4 param_1)

{
  game::ScriptCommand(&UNK_100ec2c0,500,param_1);
  return;
}

/* ---- 1009cd50 CCamera::GetMatrix  size=113  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CCamera::GetMatrix(undefined4 *param_1)

{
  int in_ECX;
  
  *param_1 = **(undefined4 **)(in_ECX + 4);
  param_1[1] = *(undefined4 *)(*(int *)(in_ECX + 4) + 4);
  param_1[2] = *(undefined4 *)(*(int *)(in_ECX + 4) + 8);
  param_1[4] = *(undefined4 *)(*(int *)(in_ECX + 4) + 0x10);
  param_1[5] = *(undefined4 *)(*(int *)(in_ECX + 4) + 0x14);
  param_1[6] = *(undefined4 *)(*(int *)(in_ECX + 4) + 0x18);
  param_1[8] = *(undefined4 *)(*(int *)(in_ECX + 4) + 0x20);
  param_1[9] = *(undefined4 *)(*(int *)(in_ECX + 4) + 0x24);
  param_1[10] = *(undefined4 *)(*(int *)(in_ECX + 4) + 0x28);
  param_1[0xc] = *(undefined4 *)(*(int *)(in_ECX + 4) + 0x30);
  param_1[0xd] = *(undefined4 *)(*(int *)(in_ECX + 4) + 0x34);
  param_1[0xe] = *(undefined4 *)(*(int *)(in_ECX + 4) + 0x38);
  return;
}

/* ---- 1009cdd0 CCamera::SetMatrix  size=122  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CCamera::SetMatrix(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                       undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8,
                       undefined4 param_9,undefined4 param_10,undefined4 param_11,
                       undefined4 param_12,undefined4 param_13,undefined4 param_14,
                       undefined4 param_15)

{
  int in_ECX;
  
  **(undefined4 **)(in_ECX + 4) = param_1;
  *(undefined4 *)(*(int *)(in_ECX + 4) + 4) = param_2;
  *(undefined4 *)(*(int *)(in_ECX + 4) + 8) = param_3;
  *(undefined4 *)(*(int *)(in_ECX + 4) + 0x10) = param_5;
  *(undefined4 *)(*(int *)(in_ECX + 4) + 0x14) = param_6;
  *(undefined4 *)(*(int *)(in_ECX + 4) + 0x18) = param_7;
  *(undefined4 *)(*(int *)(in_ECX + 4) + 0x20) = param_9;
  *(undefined4 *)(*(int *)(in_ECX + 4) + 0x24) = param_10;
  *(undefined4 *)(*(int *)(in_ECX + 4) + 0x28) = param_11;
  *(undefined4 *)(*(int *)(in_ECX + 4) + 0x30) = param_13;
  *(undefined4 *)(*(int *)(in_ECX + 4) + 0x34) = param_14;
  *(undefined4 *)(*(int *)(in_ECX + 4) + 0x38) = param_15;
  return;
}

/* ---- 1009ce50 CCamera::Unk_1009CE50  size=12  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CCamera::Unk_1009CE50(undefined1 param_1)

{
  DAT_1014fadc = param_1;
  return;
}

/* ---- 1009ce60 CCamera::Unk_1009CE60  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CCamera::Unk_1009CE60(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  (*(code *)0x50c7c0)(param_1,param_2,param_3,1);
  return;
}

/* ---- 1009ce80 CCamera::InterpolatePosition  size=102  callers=3  [reversed] ----
 * strings: '6\tffffffii'
 */
/* samp-re: reversed */

void CCamera::InterpolatePosition
               (float *param_1,float *param_2,undefined4 param_3,undefined1 param_4)

{
  game::ScriptCommand(&DAT_100ec324);
  game::ScriptCommand();
  game::ScriptCommand("6\tffffffii",(double)*param_1,(double)param_1[1],(double)param_1[2],
                      (double)*param_2,(double)param_2[1],(double)param_2[2],param_3,param_4);
  return;
}

/* ---- 1009cef0 CCamera::InterpolateLookAt  size=92  callers=1  [reversed] ----
 * strings: ' \tffffffii'
 */
/* samp-re: reversed */

void CCamera::InterpolateLookAt(float *param_1,float *param_2,undefined4 param_3,undefined1 param_4)

{
  game::ScriptCommand(&DAT_100ec360,1);
  game::ScriptCommand(" \tffffffii",(double)*param_1,(double)param_1[1],(double)param_1[2],
                      (double)*param_2,(double)param_2[1],(double)param_2[2],param_3,param_4);
  return;
}

/* ---- 1009cf50 CCamera::AttachToEntity  size=69  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CCamera::AttachToEntity(int param_1)

{
  char cVar1;
  int *in_ECX;
  undefined1 local_40 [48];
  undefined1 local_10 [16];
  
  *in_ECX = param_1;
  if (param_1 != 0) {
    CEntity::GetMatrix(local_40);
    cVar1 = game::IsValidPosition(local_10);
    if (cVar1 != '\0') {
      InterpolatePosition(local_10,local_10,100,1);
    }
  }
  return;
}

/* ---- 1009cfa0 CCamera::UpdateAttached  size=70  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CCamera::UpdateAttached(void)

{
  char cVar1;
  int *in_ECX;
  undefined1 local_40 [48];
  undefined1 local_10 [16];
  
  if ((*in_ECX != 0) && (*(int *)(*in_ECX + 0x40) != 0)) {
    CEntity::GetMatrix(local_40);
    cVar1 = game::IsValidPosition(local_10);
    if (cVar1 != '\0') {
      InterpolatePosition(local_10,local_10,100,1);
    }
  }
  return;
}

/* ---- 1009cff0 CCamera::GetDistanceToLocalPed  size=57  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

float10 CCamera::GetDistanceToLocalPed(float *param_1)

{
  return SQRT(((float10)param_1[2] - (float10)_DAT_00b6f9d4) *
              ((float10)param_1[2] - (float10)_DAT_00b6f9d4) +
              ((float10)param_1[1] - (float10)_DAT_00b6f9d0) *
              ((float10)param_1[1] - (float10)_DAT_00b6f9d0) +
              ((float10)*param_1 - (float10)_DAT_00b6f9cc) *
              ((float10)*param_1 - (float10)_DAT_00b6f9cc));
}

/* ---- 1009d030 CCamera::Unk_1009D030  size=56  callers=8  [reversed] ----
 */
/* samp-re: reversed */

void CCamera::Unk_1009D030(void)

{
  undefined4 *in_ECX;
  
  game::ScriptCommand(&DAT_100ec374,0);
  game::ScriptCommand(&DAT_100ec324);
  *in_ECX = 0;
  game::ScriptCommand(&DAT_100ec2d4);
  game::ScriptCommand(&DAT_100ec2fc);
  return;
}

/* ---- 1009d070 CCamera::SetPosition  size=86  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void CCamera::SetPosition
               (float param_1,float param_2,float param_3,float param_4,float param_5,float param_6)

{
  undefined4 *in_ECX;
  
  game::ScriptCommand();
  *in_ECX = 0;
  game::ScriptCommand(&DAT_100ec310,(double)param_1,(double)param_2,(double)param_3,(double)param_4,
                      (double)param_5,(double)param_6);
  return;
}

/* ---- 1009d0d0 CCamera::LookAt  size=70  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void CCamera::LookAt(float param_1,float param_2,float param_3,undefined4 param_4)

{
  undefined4 *in_ECX;
  
  game::ScriptCommand(&DAT_100ec324);
  *in_ECX = 0;
  game::ScriptCommand(&DAT_100ec2e8,(double)param_1,(double)param_2,(double)param_3,param_4);
  return;
}

/* ---- 1009d120 CCamera::Unk_1009D120  size=18  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CCamera::Unk_1009D120(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = 0;
  game::ScriptCommand(&DAT_100ec2fc);
  return;
}

/* ---- 1009d140 game::VehiclePoolObjects  size=18  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 game::VehiclePoolObjects(void)

{
  return *_DAT_00b74494;
}

/* ---- 1009d160 game::PedPoolObjects  size=18  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 game::PedPoolObjects(void)

{
  return *_DAT_00b74490;
}

/* ---- 1009d180 game::XorDwords  size=27  callers=1  [reversed] ----
 */
/* samp-re: reversed */

uint game::XorDwords(int param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = 0;
  iVar2 = 0;
  if (param_2 != 0) {
    do {
      uVar1 = uVar1 ^ *(uint *)(param_1 + iVar2 * 4);
      iVar2 = iVar2 + 1;
    } while (iVar2 != param_2);
  }
  return uVar1;
}

/* ---- 1009d1a0 game::CheckPoolIntegrity  size=326  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void game::CheckPoolIntegrity(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  iVar3 = 0;
  if (DAT_1014faec != 0) {
    iVar1 = VehiclePoolObjects();
    if (iVar1 != 0) {
      iVar2 = XorDwords(iVar1,2000);
    }
    iVar1 = PedPoolObjects();
    if (iVar1 != 0) {
      iVar3 = XorDwords(iVar1,500);
    }
    if (DAT_1014fae0 != 0) {
      if (DAT_1014fae0 != iVar2) {
        DAT_1026e918 = DAT_1026e918 + 1;
        iVar2 = watchdog::Reapply(0xc,1,6,0xc,0x11,2,0x32);
        if (iVar2 != 0x45) {
                    /* WARNING: Subroutine does not return */
          crt::Exit(0);
        }
      }
      if (DAT_1014faf0 == '\0') {
        DAT_1014fae8 = DAT_1014fae8 + 1;
      }
    }
    if (DAT_1014fae4 != 0) {
      if (DAT_1014fae4 != iVar3) {
        DAT_1026e918 = DAT_1026e918 + 1;
        iVar2 = watchdog::Reapply(0xb,1,6,0xc,0x11,2,0x32);
        if (iVar2 != 0x45) {
                    /* WARNING: Subroutine does not return */
          crt::Exit(0);
        }
      }
      if (DAT_1014faf0 == '\0') {
        DAT_1014fae8 = DAT_1014fae8 + 1;
      }
    }
    DAT_1014faec = 0;
    return;
  }
  iVar2 = VehiclePoolObjects();
  if (iVar2 == 0) {
    DAT_1014fae0 = 0;
  }
  else {
    DAT_1014fae0 = XorDwords(iVar2,2000);
  }
  iVar2 = PedPoolObjects();
  if (iVar2 != 0) {
    DAT_1014fae4 = XorDwords(iVar2,500);
    DAT_1014faec = 1;
    return;
  }
  DAT_1014fae4 = 0;
  DAT_1014faec = 1;
  return;
}

/* ---- 1009d640 game::SetFlag1014FAF4  size=11  callers=2  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void game::SetFlag1014FAF4(void)

{
  _DAT_1014faf4 = 1;
  return;
}

/* ---- 1009d730 FUN_1009d730  size=73  callers=0  [todo] ----
 */
float10 FUN_1009d730(undefined4 *param_1)

{
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined1 local_34 [8];
  float fStack_2c;
  
  local_40 = *param_1;
  local_3c = param_1[1];
  local_38 = 0xc2c80000;
  game::Unk_100B3280(param_1,&local_40,local_34,&param_1,1,0,0,1,1,1,0,0);
  return (float10)fStack_2c;
}

/* ---- 1009d780 FUN_1009d780  size=203  callers=0  [todo] ----
 */
void FUN_1009d780(void)

{
  float fVar1;
  int iVar2;
  int iVar3;
  undefined4 uStack_54;
  undefined1 local_50 [4];
  float local_4c;
  float local_48;
  undefined4 local_44;
  float local_40;
  float local_3c;
  undefined4 local_38;
  undefined1 local_34 [8];
  undefined4 uStack_2c;
  
  fVar1 = DAT_1014fc08;
  if (DAT_1014fce4 != (FILE *)0x0) {
    local_48 = DAT_1014fc9c;
    local_44 = 0x44048000;
    iVar3 = 200;
    do {
      iVar2 = 200;
      local_4c = fVar1;
      do {
        local_3c = local_48;
        local_38 = 0xc2c80000;
        local_40 = local_4c;
        game::Unk_100B3280(&local_4c,&local_40,local_34,local_50,1,0,0,1,1,1,0,0);
        uStack_54 = uStack_2c;
        crt::fwrite(&uStack_54,1,4,DAT_1014fce4);
        local_4c = local_4c + 1.0;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
      iVar3 = iVar3 + -1;
      local_48 = local_48 - 1.0;
    } while (iVar3 != 0);
  }
  return;
}

/* ---- 1009d990 game::SetDebugMode  size=30  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void game::SetDebugMode(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  DAT_1014fca0 = param_3;
  _DAT_1014fca4 = param_1;
  _DAT_1014fca8 = param_2;
  return;
}

/* ---- 1009d9c0 game::RespawnSelectVehicle  size=59  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::RespawnSelectVehicle(void)

{
  if (DAT_1014fcec != (undefined4 *)0x0) {
    (**(code **)*DAT_1014fcec)(1);
  }
  DAT_1014fcec = (undefined4 *)CGame::NewVehicle(DAT_101138d4,0x40a00000,0x40a00000,0x43fa0000,0,0);
  return;
}

/* ---- 1009da00 game::VehicleSelect  size=886  callers=1  [reversed] ----
 * strings: 'Vehicle Select'
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void game::VehicleSelect(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 auStackY_a4 [9];
  undefined4 uStackY_80;
  int iStackY_7c;
  float fStackY_78;
  float fStackY_74;
  char acStack_58 [8];
  uint uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 auStack_40 [12];
  float fStack_10;
  float fStack_c;
  undefined4 uStack_8;
  
  if (DAT_1014fce8 == 0) {
    DAT_1014fc00 = GetPadState();
    DAT_1014fc04 = *(undefined4 *)(g_pGame + 4);
    fStackY_74 = 502.0;
    fStackY_78 = -4.0;
    iStackY_7c = 0xc0800000;
    uStackY_80 = 0x1009da44;
    CCamera::SetPosition();
    fStackY_74 = 5.0;
    fStackY_78 = 2.7186716e-29;
    CCamera::LookAt();
    CGame::FindPlayerPed();
    CPlayerPed::Unk_100ABF00();
    fStackY_74 = 2.7186842e-29;
    CGame::DisplayGameText();
    if (DAT_1014fcec != (undefined4 *)0x0) {
      (**(code **)*DAT_1014fcec)();
    }
    fStackY_74 = 5.0;
    fStackY_78 = 5.0;
    iStackY_7c = DAT_101138d4;
    uStackY_80 = 0x1009dabc;
    DAT_1014fcec = (undefined4 *)CGame::NewVehicle();
    DAT_1014fce8 = 1;
  }
  CGame::Unk_100A1680();
  if ((DAT_1014fcec != (undefined4 *)0x0) && (DAT_1014fcec[0x10] != 0)) {
    acStack_58[0] = '\0';
    acStack_58[1] = '\0';
    acStack_58[2] = '\0';
    acStack_58[3] = '\0';
    acStack_58[4] = '\0';
    acStack_58[5] = '\0';
    acStack_58[6] = '\0';
    acStack_58[7] = '\0';
    uStack_50 = 0x3cf5c28f;
    uStack_4c = 0;
    uStack_48 = 0;
    uStack_44 = 0;
    fStackY_74 = 2.7187378e-29;
    CEntity::SetTurnSpeedVector();
    fStackY_74 = 2.7187486e-29;
    CEntity::SetMoveSpeedVector();
    CEntity::GetMatrix();
    fStack_10 = 5.0;
    fStack_c = 5.0;
    uStack_8 = 0x43fa0000;
    puVar2 = auStack_40;
    puVar3 = auStackY_a4;
    for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar3 = *puVar2;
      puVar2 = puVar2 + 1;
      puVar3 = puVar3 + 1;
    }
    CEntity::SetMatrix();
  }
  if ((*(short *)(DAT_1014fc00 + 0x1c) != 0) && (*(short *)(DAT_1014fc00 + 0x4c) == 0)) {
    DAT_101138d4 = DAT_101138d4 + -1;
    if (DAT_101138d4 == 0x21a) {
      DAT_101138d4 = 0x218;
      RespawnSelectVehicle();
      return;
    }
    if (DAT_101138d4 == 399) {
      DAT_101138d4 = 0x263;
    }
    RespawnSelectVehicle();
    return;
  }
  if ((*(short *)(DAT_1014fc00 + 0x20) != 0) && (*(short *)(DAT_1014fc00 + 0x50) == 0)) {
    DAT_101138d4 = DAT_101138d4 + 1;
    if (DAT_101138d4 == 0x219) {
      DAT_101138d4 = 0x21b;
      RespawnSelectVehicle();
      return;
    }
    if (DAT_101138d4 == 0x264) {
      DAT_101138d4 = 400;
    }
    RespawnSelectVehicle();
    return;
  }
  if ((*(short *)(DAT_1014fc00 + 0x1e) != 0) && (*(short *)(DAT_1014fc00 + 0x4e) == 0)) {
    if (DAT_1014fcec != (undefined4 *)0x0) {
      (**(code **)*DAT_1014fcec)();
    }
    DAT_1014fcec = (undefined4 *)0x0;
    CCamera::Unk_1009D030();
    DAT_1014fca0 = 0;
    _DAT_1014fca4 = 0;
    _DAT_1014fca8 = 0;
    iVar1 = CGame::FindPlayerPed();
    if (iVar1 != 0) {
      CEntity::GetMatrix();
      acStack_58[0] = '\0';
      acStack_58[1] = '\0';
      acStack_58[2] = '\0';
      acStack_58[3] = '\0';
      acStack_58[4] = '\0';
      acStack_58[5] = '\0';
      acStack_58[6] = '\0';
      acStack_58[7] = '\0';
      uStack_50 = uStack_50 & 0xffffff00;
      fStackY_74 = 2.718864e-29;
      PrintStats(acStack_58,"TYPE_%d");
      fStackY_74 = fStack_c - 5.0;
      fStackY_78 = fStack_10 - 5.0;
      iStackY_7c = DAT_101138d4;
      uStackY_80 = 0x1009dd22;
      iVar1 = CGame::NewVehicle();
      if (iVar1 != 0) {
        CPlayerPed::PutInVehicleSeat();
      }
    }
    CCamera::Unk_1009D120();
    CCamera::Unk_1009D030();
    CGame::FindPlayerPed();
    CPlayerPed::Unk_100ABF00();
    CGame::Unk_100A1680();
    DAT_1014fce8 = 0;
  }
  return;
}

/* ---- 1009dd80 game::ProcessDebugMode  size=20  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::ProcessDebugMode(void)

{
  if ((DAT_1014fca0 != 0) && (DAT_1014fca0 == 10)) {
    VehicleSelect();
    return;
  }
  return;
}

/* ---- 1009dda0 game::ExtractParens  size=70  callers=1  [reversed] ----
 */
/* samp-re: reversed */

char * game::ExtractParens(char *param_1)

{
  char *pcVar1;
  char *pcVar2;
  
  pcVar1 = _strchr(param_1,0x28);
  pcVar2 = _strchr(param_1,0x29);
  if ((pcVar1 != (char *)0x0) && (pcVar2 != (char *)0x0)) {
    _strncpy(param_1,pcVar1 + 1,((int)pcVar2 - (int)pcVar1) - 1);
    param_1[(int)pcVar2 - (int)pcVar1] = '\0';
    return param_1;
  }
  return (char *)0x0;
}

/* ---- 1009ddf0 game::ScriptCreateObject  size=265  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::ScriptCreateObject(char *param_1)

{
  char *pcVar1;
  long lVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  
  if (param_1 != (char *)0x0) {
    pcVar1 = _strtok(param_1,",");
    lVar2 = _atol(pcVar1);
    pcVar1 = _strtok((char *)0x0,",");
    dVar3 = _atof(pcVar1);
    pcVar1 = _strtok((char *)0x0,",");
    dVar4 = _atof(pcVar1);
    pcVar1 = _strtok((char *)0x0,",");
    dVar5 = _atof(pcVar1);
    pcVar1 = _strtok((char *)0x0,",");
    dVar6 = _atof(pcVar1);
    pcVar1 = _strtok((char *)0x0,",");
    dVar7 = _atof(pcVar1);
    pcVar1 = _strtok((char *)0x0,",");
    dVar8 = _atof(pcVar1);
    if (DAT_1014fcfc != 0) {
      CObjectPool::New(DAT_1014fd00,lVar2,(float)dVar3,(float)dVar4,(float)dVar5,(float)dVar6,
                       (float)dVar7,(float)dVar8,0x4415c000);
      DAT_1014fd00 = DAT_1014fd00 + 1;
    }
  }
  return;
}

/* ---- 1009df00 game::ScriptCreateVehicle  size=260  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::ScriptCreateVehicle(char *param_1)

{
  char *pcVar1;
  long lVar2;
  void *pvVar3;
  double dVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e464b;
  local_c = ExceptionList;
  if (param_1 != (char *)0x0) {
    ExceptionList = &local_c;
    pcVar1 = _strtok(param_1,",");
    lVar2 = _atol(pcVar1);
    pcVar1 = _strtok((char *)0x0,",");
    dVar4 = _atof(pcVar1);
    pcVar1 = _strtok((char *)0x0,",");
    dVar5 = _atof(pcVar1);
    pcVar1 = _strtok((char *)0x0,",");
    dVar6 = _atof(pcVar1);
    pcVar1 = _strtok((char *)0x0,",");
    dVar7 = _atof(pcVar1);
    pcVar1 = _strtok((char *)0x0,",");
    _atol(pcVar1);
    pcVar1 = _strtok((char *)0x0,",");
    _atol(pcVar1);
    pvVar3 = crt::New(0xb8);
    local_4 = 0;
    if (pvVar3 != (void *)0x0) {
      CVehicle::Construct(lVar2,(float)dVar4,(float)dVar5,(float)dVar6,(float)dVar7,0,0);
    }
  }
  ExceptionList = local_c;
  return;
}

/* ---- 1009e010 game::ScriptSetCameraPos  size=112  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::ScriptSetCameraPos(char *param_1)

{
  char *pcVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  
  if (param_1 != (char *)0x0) {
    _strtok(param_1,",");
    pcVar1 = _strtok((char *)0x0,",");
    dVar2 = _atof(pcVar1);
    pcVar1 = _strtok((char *)0x0,",");
    dVar3 = _atof(pcVar1);
    pcVar1 = _strtok((char *)0x0,",");
    dVar4 = _atof(pcVar1);
    DAT_1014fcf8 = (float)dVar4;
    DAT_1014fcf0 = (float)dVar2;
    DAT_1014fcf4 = (float)dVar3;
  }
  return;
}

/* ---- 1009e080 game::ScriptRemoveBuilding  size=172  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::ScriptRemoveBuilding(char *param_1)

{
  char *pcVar1;
  long lVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  double dVar6;
  
  if (param_1 != (char *)0x0) {
    _strtok(param_1,",");
    pcVar1 = _strtok((char *)0x0,",");
    lVar2 = _atol(pcVar1);
    pcVar1 = _strtok((char *)0x0,",");
    dVar3 = _atof(pcVar1);
    pcVar1 = _strtok((char *)0x0,",");
    dVar4 = _atof(pcVar1);
    pcVar1 = _strtok((char *)0x0,",");
    dVar5 = _atof(pcVar1);
    pcVar1 = _strtok((char *)0x0,",");
    dVar6 = _atof(pcVar1);
    RemoveBuilding(lVar2,(float)dVar3,(float)dVar4,(float)dVar5,(float)dVar6);
  }
  return;
}

/* ---- 1009e140 game::ScriptSetInterior  size=70  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::ScriptSetInterior(char *param_1)

{
  char *_Str;
  long lVar1;
  int iVar2;
  
  if (param_1 != (char *)0x0) {
    _strtok(param_1,",");
    _Str = _strtok((char *)0x0,",");
    lVar1 = _atol(_Str);
    iVar2 = CGame::FindPlayerPed();
    if (iVar2 != 0) {
      CPlayerPed::Unk_100ACAB0(lVar1,1);
    }
  }
  return;
}

/* ---- 1009e190 game::ProcessScriptLine  size=259  callers=1  [reversed] ----
 * strings: 'CreateObject'; 'CreateVehicle'; 'AddStaticVehicle'; 'SetPlayerCameraPos'; 'SetPlayerCameraLookAt'; 'RemoveBuildingForPlayer'; 'SetPlayerInterior'
 */
/* samp-re: reversed */

void game::ProcessScriptLine(char *param_1)

{
  int iVar1;
  
  iVar1 = _strncmp(param_1,"CreateObject",0xc);
  if (iVar1 == 0) {
    ExtractParens(param_1);
    ScriptCreateObject();
    return;
  }
  iVar1 = _strncmp(param_1,"CreateVehicle",0xd);
  if (iVar1 != 0) {
    iVar1 = _strncmp(param_1,"AddStaticVehicle",0x10);
    if (iVar1 != 0) {
      iVar1 = _strncmp(param_1,"SetPlayerCameraPos",0x12);
      if (iVar1 == 0) {
        ExtractParens(param_1);
        ScriptSetCameraPos();
        return;
      }
      iVar1 = _strncmp(param_1,"SetPlayerCameraLookAt",0x15);
      if (iVar1 == 0) {
        ExtractParens(param_1);
      }
      else {
        iVar1 = _strncmp(param_1,"RemoveBuildingForPlayer",0x17);
        if (iVar1 == 0) {
          ExtractParens(param_1);
          ScriptRemoveBuilding();
          return;
        }
        iVar1 = _strncmp(param_1,"SetPlayerInterior",0x11);
        if (iVar1 == 0) {
          ExtractParens(param_1);
          ScriptSetInterior();
          return;
        }
      }
      return;
    }
  }
  ExtractParens(param_1);
  ScriptCreateVehicle();
  return;
}

/* ---- 1009e2a0 game::LoadDebugScript  size=308  callers=1  [reversed] ----
 * strings: 'DEBUGSCRIPT: Loading %s'; "DEBUGSCRIPT: I can't open %s"
 */
/* samp-re: reversed */

void game::LoadDebugScript(undefined4 param_1)

{
  byte bVar1;
  void *pvVar2;
  FILE *_File;
  int iVar3;
  char local_110 [260];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e466e;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  CGame::SetWorldTime(0xc,0);
  CChat::AddInfoMessage(g_pChat,"DEBUGSCRIPT: Loading %s",param_1);
  pvVar2 = crt::New(0x1f44);
  local_4 = 0;
  if (pvVar2 == (void *)0x0) {
    DAT_1014fcfc = 0;
  }
  else {
    DAT_1014fcfc = CObjectPool::CObjectPool();
  }
  local_4 = 0xffffffff;
  _File = (FILE *)crt::fopen(param_1,&DAT_100e9b48);
  if (_File != (FILE *)0x0) {
    bVar1 = (byte)_File->_flag;
    while ((bVar1 & 0x10) == 0) {
      _fgets(local_110,0x100,_File);
      ProcessScriptLine(local_110);
      bVar1 = (byte)_File->_flag;
    }
    crt::fclose(_File);
    iVar3 = CGame::FindPlayerPed();
    if (iVar3 != 0) {
      CEntity::Teleport(DAT_1014fcf0,DAT_1014fcf4,DAT_1014fcf8);
    }
    ExceptionList = local_c;
    return;
  }
  CChat::AddInfoMessage(g_pChat,"DEBUGSCRIPT: I can\'t open %s",param_1);
  ExceptionList = local_c;
  return;
}

/* ---- 1009e400 CEntity::GetMatrix  size=168  callers=72  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::GetMatrix(undefined4 *param_1)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 0x40);
  if ((iVar1 != 0) && (*(int *)(iVar1 + 0x14) != 0)) {
    *param_1 = **(undefined4 **)(iVar1 + 0x14);
    param_1[1] = *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x40) + 0x14) + 4);
    param_1[2] = *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x40) + 0x14) + 8);
    param_1[4] = *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x40) + 0x14) + 0x10);
    param_1[5] = *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x40) + 0x14) + 0x14);
    param_1[6] = *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x40) + 0x14) + 0x18);
    param_1[8] = *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x40) + 0x14) + 0x20);
    param_1[9] = *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x40) + 0x14) + 0x24);
    param_1[10] = *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x40) + 0x14) + 0x28);
    param_1[0xc] = *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x40) + 0x14) + 0x30);
    param_1[0xd] = *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x40) + 0x14) + 0x34);
    param_1[0xe] = *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x40) + 0x14) + 0x38);
  }
  return;
}

/* ---- 1009e4b0 CEntity::SetMatrix  size=177  callers=16  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::SetMatrix(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                       undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8,
                       undefined4 param_9,undefined4 param_10,undefined4 param_11,
                       undefined4 param_12,undefined4 param_13,undefined4 param_14,
                       undefined4 param_15)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 0x40);
  if ((iVar1 != 0) && (*(int *)(iVar1 + 0x14) != 0)) {
    **(undefined4 **)(iVar1 + 0x14) = param_1;
    *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x40) + 0x14) + 4) = param_2;
    *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x40) + 0x14) + 8) = param_3;
    *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x40) + 0x14) + 0x10) = param_5;
    *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x40) + 0x14) + 0x14) = param_6;
    *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x40) + 0x14) + 0x18) = param_7;
    *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x40) + 0x14) + 0x20) = param_9;
    *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x40) + 0x14) + 0x24) = param_10;
    *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x40) + 0x14) + 0x28) = param_11;
    *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x40) + 0x14) + 0x30) = param_13;
    *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x40) + 0x14) + 0x34) = param_14;
    *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x40) + 0x14) + 0x38) = param_15;
  }
  return;
}

/* ---- 1009e570 CEntity::UpdateRwFrame  size=82  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::UpdateRwFrame(void)

{
  int *piVar1;
  int iVar2;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x40);
  if ((piVar1 != (int *)0x0) && (*piVar1 != 0x863c40)) {
    iVar2 = piVar1[6];
    if ((piVar1 != (int *)0x0) && ((iVar2 != 0 && (piVar1[5] != 0)))) {
      (*(code *)0x59ad70)(*(int *)(iVar2 + 4) + 0x10,iVar2,piVar1[5],piVar1);
      (*(code *)0x532b00)();
    }
  }
  return;
}

/* ---- 1009e5d0 CEntity::GetMoveSpeedVector  size=33  callers=12  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::GetMoveSpeedVector(undefined4 *param_1)

{
  int in_ECX;
  
  *param_1 = *(undefined4 *)(*(int *)(in_ECX + 0x40) + 0x44);
  param_1[1] = *(undefined4 *)(*(int *)(in_ECX + 0x40) + 0x48);
  param_1[2] = *(undefined4 *)(*(int *)(in_ECX + 0x40) + 0x4c);
  return;
}

/* ---- 1009e600 CEntity::SetMoveSpeedVector  size=33  callers=17  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::SetMoveSpeedVector(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int in_ECX;
  
  *(undefined4 *)(*(int *)(in_ECX + 0x40) + 0x44) = param_1;
  *(undefined4 *)(*(int *)(in_ECX + 0x40) + 0x48) = param_2;
  *(undefined4 *)(*(int *)(in_ECX + 0x40) + 0x4c) = param_3;
  return;
}

/* ---- 1009e720 CEntity::GetTurnSpeedVector  size=33  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::GetTurnSpeedVector(undefined4 *param_1)

{
  int in_ECX;
  
  *param_1 = *(undefined4 *)(*(int *)(in_ECX + 0x40) + 0x50);
  param_1[1] = *(undefined4 *)(*(int *)(in_ECX + 0x40) + 0x54);
  param_1[2] = *(undefined4 *)(*(int *)(in_ECX + 0x40) + 0x58);
  return;
}

/* ---- 1009e750 CEntity::SetTurnSpeedVector  size=33  callers=9  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::SetTurnSpeedVector(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int in_ECX;
  
  *(undefined4 *)(*(int *)(in_ECX + 0x40) + 0x50) = param_1;
  *(undefined4 *)(*(int *)(in_ECX + 0x40) + 0x54) = param_2;
  *(undefined4 *)(*(int *)(in_ECX + 0x40) + 0x58) = param_3;
  return;
}

/* ---- 1009e780 CEntity::Unk_1009E780  size=28  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::Unk_1009E780(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x40) != 0) {
    (*(code *)0x542e20)(*(int *)(in_ECX + 0x40));
  }
  return;
}

/* ---- 1009e7a0 CEntity::Unk_1009E7A0  size=53  callers=0  [reversed] ----
 */
/* samp-re: reversed */

float10 CEntity::Unk_1009E7A0(void)

{
  float fVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x40) == 0) {
    return (float10)0.0;
  }
  fVar1 = (float)(*(code *)0x536be0)(*(int *)(in_ECX + 0x40),0);
  return (float10)fVar1;
}

/* ---- 1009e7e0 CEntity::Unk_1009E7E0  size=33  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::Unk_1009E7E0(undefined4 param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x40) != 0) {
    (*(code *)0x534250)(param_1,*(int *)(in_ECX + 0x40));
  }
  return;
}

/* ---- 1009e810 CEntity::Unk_1009E810  size=33  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::Unk_1009E810(undefined4 param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x40) != 0) {
    (*(code *)0x534120)(param_1,*(int *)(in_ECX + 0x40));
  }
  return;
}

/* ---- 1009e840 CEntity::SetModelIndex  size=217  callers=5  [reversed] ----
 * strings: "Warning: Model %u wouldn't load in time!"
 */
/* samp-re: reversed */

undefined4 CEntity::SetModelIndex(undefined4 param_1)

{
  int *piVar1;
  int iVar2;
  int in_ECX;
  undefined4 uVar3;
  int iVar4;
  
  if (*(int *)(in_ECX + 0x40) == 0) {
    return 0;
  }
  uVar3 = 0;
  iVar4 = 0;
  iVar2 = CGame::IsModelLoaded(param_1);
  if ((iVar2 == 0) && (iVar2 = game::GetModelInfoChecked(param_1), iVar2 == 0)) {
    CGame::RequestModel(param_1,2);
    CGame::LoadRequestedModels();
    iVar2 = CGame::IsModelLoaded(param_1);
    while (iVar2 == 0) {
      Sleep(1);
      iVar4 = iVar4 + 1;
      if (200 < iVar4) {
        if (g_pChat == 0) {
          return 0;
        }
        CChat::AddInfoMessage(g_pChat,"Warning: Model %u wouldn\'t load in time!",param_1);
        return 0;
      }
      iVar2 = CGame::IsModelLoaded(param_1);
    }
    uVar3 = 1;
  }
  piVar1 = *(int **)(in_ECX + 0x40);
  (**(code **)(*piVar1 + 0x20))();
  *(short *)((int)piVar1 + 0x22) = (short)param_1;
  (**(code **)(*piVar1 + 0x14))(param_1);
  return uVar3;
}

/* ---- 1009e920 CEntity::GetModelIndex  size=8  callers=10  [reversed] ----
 */
/* samp-re: reversed */

undefined2 CEntity::GetModelIndex(void)

{
  int in_ECX;
  
  return *(undefined2 *)(*(int *)(in_ECX + 0x40) + 0x22);
}

/* ---- 1009e930 CEntity::Teleport  size=115  callers=25  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::Teleport(float param_1,float param_2,float param_3)

{
  short sVar1;
  int *piVar2;
  int in_ECX;
  
  piVar2 = *(int **)(in_ECX + 0x40);
  if ((piVar2 != (int *)0x0) && (*piVar2 != 0x863c40)) {
    sVar1 = *(short *)((int)piVar2 + 0x22);
    if ((sVar1 != 0x21a) && ((sVar1 != 0x219 && (sVar1 != 0x1c1)))) {
      (**(code **)(*piVar2 + 0x38))(param_1,param_2,param_3,0);
      return;
    }
    game::ScriptCommand(&DAT_100ec4b4,*(undefined4 *)(in_ECX + 0x44),(double)param_1,(double)param_2
                        ,(double)param_3);
  }
  return;
}

/* ---- 1009e9b0 CEntity::GetDistanceFromCamera  size=202  callers=10  [reversed] ----
 */
/* samp-re: reversed */

float10 CEntity::GetDistanceFromCamera(void)

{
  int iVar1;
  undefined1 local_80 [48];
  float local_50;
  float local_4c;
  float local_48;
  undefined1 local_40 [48];
  float local_10;
  float local_c;
  float local_8;
  
  iVar1 = CGame::FindPlayerPed();
  if (iVar1 != 0) {
    GetMatrix(local_40);
    if (((g_pNetGame == 0) ||
        (iVar1 = *(int *)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) + 0x2f3a), iVar1 == 0)) ||
       ((*(int *)(iVar1 + 0x108) == 0 && (*(int *)(iVar1 + 0x1d0) == 0)))) {
      GetMatrix(local_80);
    }
    else {
      CCamera::GetMatrix(local_80);
    }
    return SQRT(((float10)local_8 - (float10)local_48) * ((float10)local_8 - (float10)local_48) +
                ((float10)local_c - (float10)local_4c) * ((float10)local_c - (float10)local_4c) +
                ((float10)local_10 - (float10)local_50) * ((float10)local_10 - (float10)local_50));
  }
  return (float10)100000.0;
}

/* ---- 1009ea80 CEntity::GetDistanceFromLocalPlayerPed  size=95  callers=16  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

float10 CEntity::GetDistanceFromLocalPlayerPed(void)

{
  int in_ECX;
  undefined1 local_40 [48];
  float local_10;
  float local_c;
  float local_8;
  
  if ((*(int **)(in_ECX + 0x40) != (int *)0x0) && (**(int **)(in_ECX + 0x40) != 0x863c40)) {
    GetMatrix(local_40);
    return SQRT(((float10)local_8 - (float10)_DAT_00b6f9d4) *
                ((float10)local_8 - (float10)_DAT_00b6f9d4) +
                ((float10)local_c - (float10)_DAT_00b6f9d0) *
                ((float10)local_c - (float10)_DAT_00b6f9d0) +
                ((float10)local_10 - (float10)_DAT_00b6f9cc) *
                ((float10)local_10 - (float10)_DAT_00b6f9cc));
  }
  return (float10)100000.0;
}

/* ---- 1009eae0 CEntity::GetDistance2DFromCamera  size=183  callers=0  [reversed] ----
 */
/* samp-re: reversed */

float10 CEntity::GetDistance2DFromCamera(void)

{
  int iVar1;
  undefined1 auStack_80 [48];
  float fStack_50;
  float fStack_4c;
  undefined1 auStack_40 [48];
  float fStack_10;
  float fStack_c;
  
  iVar1 = CGame::FindPlayerPed();
  if (iVar1 != 0) {
    GetMatrix(auStack_40);
    if (((g_pNetGame == 0) ||
        (iVar1 = *(int *)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) + 0x2f3a), iVar1 == 0)) ||
       ((*(int *)(iVar1 + 0x108) == 0 && (*(int *)(iVar1 + 0x1d0) == 0)))) {
      GetMatrix(auStack_80);
    }
    else {
      CCamera::GetMatrix(auStack_80);
    }
    return SQRT(((float10)fStack_c - (float10)fStack_4c) * ((float10)fStack_c - (float10)fStack_4c)
                + ((float10)fStack_10 - (float10)fStack_50) *
                  ((float10)fStack_10 - (float10)fStack_50));
  }
  return (float10)100000.0;
}

/* ---- 1009eba0 CEntity::GetDistanceFromPoint  size=66  callers=7  [reversed] ----
 */
/* samp-re: reversed */

float10 CEntity::GetDistanceFromPoint(float param_1,float param_2,float param_3)

{
  undefined1 local_40 [48];
  float local_10;
  float local_c;
  float local_8;
  
  GetMatrix(local_40);
  return SQRT(((float10)local_8 - (float10)param_3) * ((float10)local_8 - (float10)param_3) +
              ((float10)local_c - (float10)param_2) * ((float10)local_c - (float10)param_2) +
              ((float10)local_10 - (float10)param_1) * ((float10)local_10 - (float10)param_1));
}

/* ---- 1009ebf0 CEntity::AddToWorld  size=207  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::AddToWorld(void)

{
  int *piVar1;
  int in_ECX;
  undefined1 local_40 [48];
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  piVar1 = *(int **)(in_ECX + 0x40);
  if (((piVar1 != (int *)0x0) && (*piVar1 != 0x863c40)) && (piVar1[0x2d] == 0)) {
    *(undefined4 *)(*(int *)(in_ECX + 0x40) + 0x44) = 0;
    *(undefined4 *)(*(int *)(in_ECX + 0x40) + 0x48) = 0;
    *(undefined4 *)(*(int *)(in_ECX + 0x40) + 0x4c) = 0;
    *(undefined4 *)(*(int *)(in_ECX + 0x40) + 0x50) = 0;
    *(undefined4 *)(*(int *)(in_ECX + 0x40) + 0x54) = 0;
    *(undefined4 *)(*(int *)(in_ECX + 0x40) + 0x58) = 0;
    game::WorldAdd(*(undefined4 *)(in_ECX + 0x40));
    GetMatrix(local_40);
    Teleport(local_10,local_c,local_8);
  }
  return;
}

/* ---- 1009ecc0 CEntity::Unk_1009ECC0  size=34  callers=26  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CEntity::Unk_1009ECC0(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x40);
  if (((piVar1 != (int *)0x0) && (*piVar1 != 0x863c40)) && (piVar1[0x2d] != 0)) {
    return 1;
  }
  return 0;
}

/* ---- 1009ecf0 CEntity::RemoveFromWorld  size=32  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::RemoveFromWorld(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x40);
  if (((piVar1 != (int *)0x0) && (*piVar1 != 0x863c40)) && (piVar1[0x2d] != 0)) {
    game::WorldRemove(piVar1);
  }
  return;
}

/* ---- 1009ed10 CEntity::EnforceWorldBoundries  size=404  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CEntity::EnforceWorldBoundries(float param_1,float param_2,float param_3,float param_4)

{
  int in_ECX;
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 auStack_a4 [12];
  undefined4 uStack_74;
  float local_70;
  float local_6c;
  undefined4 *local_68;
  float local_58;
  float local_54;
  undefined4 *local_50;
  undefined4 local_40 [12];
  float local_10;
  float local_c;
  float local_8;
  
  if (*(int *)(in_ECX + 0x40) == 0) {
    return 0;
  }
  local_68 = local_40;
  local_6c = 2.72012e-29;
  GetMatrix();
  iVar1 = *(int *)(in_ECX + 0x40);
  local_58 = *(float *)(iVar1 + 0x44);
  local_54 = *(float *)(iVar1 + 0x48);
  local_50 = *(undefined4 **)(iVar1 + 0x4c);
  if (local_10 <= param_1) {
    if (param_2 <= local_10) {
      if (local_c <= param_3) {
        if (param_4 <= local_c) {
          return 0;
        }
        if (local_54 != 0.0) {
          local_54 = 0.2;
          local_50 = (undefined4 *)0x3dcccccd;
        }
        local_6c = local_54;
        local_68 = local_50;
        uStack_74 = 0x1009ee63;
        local_70 = local_58;
        SetMoveSpeedVector();
        goto LAB_1009ee63;
      }
      if (local_54 != 0.0) {
        local_54 = -0.2;
        goto LAB_1009ed6f;
      }
    }
    else if (local_58 != 0.0) {
      local_58 = 0.2;
      goto LAB_1009ed6f;
    }
  }
  else if (local_58 != 0.0) {
    local_58 = -0.2;
LAB_1009ed6f:
    local_50 = (undefined4 *)0x3dcccccd;
  }
  *(float *)(*(int *)(in_ECX + 0x40) + 0x44) = local_58;
  *(float *)(*(int *)(in_ECX + 0x40) + 0x48) = local_54;
  *(undefined4 **)(*(int *)(in_ECX + 0x40) + 0x4c) = local_50;
LAB_1009ee63:
  local_8 = local_8 + 0.04;
  puVar2 = local_40;
  puVar3 = auStack_a4;
  for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  SetMatrix();
  return 1;
}

/* ---- 1009eeb0 CEntity::IsOutsideBounds  size=98  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CEntity::IsOutsideBounds(float param_1,float param_2,float param_3,float param_4)

{
  int in_ECX;
  undefined1 local_40 [48];
  float local_10;
  float local_c;
  
  if (*(int *)(in_ECX + 0x40) != 0) {
    GetMatrix(local_40);
    if ((((param_1 < local_10) || (local_10 < param_2)) || (param_3 < local_c)) ||
       (local_c < param_4)) {
      return 1;
    }
  }
  return 0;
}

/* ---- 1009ef20 CEntity::SetUsesCollision  size=47  callers=10  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::SetUsesCollision(int param_1)

{
  int iVar1;
  int in_ECX;
  
  if ((*(int **)(in_ECX + 0x40) != (int *)0x0) && (**(int **)(in_ECX + 0x40) != 0x863c40)) {
    iVar1 = *(int *)(in_ECX + 0x40);
    if (param_1 != 0) {
      *(uint *)(iVar1 + 0x1c) = *(uint *)(iVar1 + 0x1c) | 1;
      return;
    }
    *(uint *)(iVar1 + 0x1c) = *(uint *)(iVar1 + 0x1c) & 0xfffffffe;
  }
  return;
}

/* ---- 1009ef50 CEntity::Unk_1009EF50  size=29  callers=2  [reversed] ----
 */
/* samp-re: reversed */

byte CEntity::Unk_1009EF50(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x40);
  if ((piVar1 != (int *)0x0) && (*piVar1 != 0x863c40)) {
    return *(byte *)(piVar1 + 7) & 1;
  }
  return 1;
}

/* ---- 1009ef70 CEntity::SetVisible  size=51  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::SetVisible(int param_1)

{
  int iVar1;
  int in_ECX;
  
  if ((*(int **)(in_ECX + 0x40) != (int *)0x0) && (**(int **)(in_ECX + 0x40) != 0x863c40)) {
    iVar1 = *(int *)(in_ECX + 0x40);
    if (param_1 != 0) {
      *(uint *)(iVar1 + 0x1c) = *(uint *)(iVar1 + 0x1c) & 0x7ffffffd;
      return;
    }
    *(uint *)(iVar1 + 0x1c) = *(uint *)(iVar1 + 0x1c) | 0x80000002;
  }
  return;
}

/* ---- 1009efb0 CEntity::SetFlag40000  size=54  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::SetFlag40000(int param_1)

{
  int *in_ECX;
  
  if (((int *)in_ECX[0x10] != (int *)0x0) && (*(int *)in_ECX[0x10] != 0x863c40)) {
    if (param_1 != 0) {
      *(uint *)(in_ECX[0x10] + 0x1c) = *(uint *)(in_ECX[0x10] + 0x1c) | 0x40000;
      return;
    }
    *(uint *)(in_ECX[0x10] + 0x1c) = *(uint *)(in_ECX[0x10] + 0x1c) & 0xfffbffff;
    (**(code **)(*in_ECX + 4))();
  }
  return;
}

/* ---- 1009eff0 CEntity::SetFlags80400  size=23  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::SetFlags80400(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x40);
  if ((piVar1 != (int *)0x0) && (*piVar1 != 0x863c40)) {
    piVar1[7] = piVar1[7] | 0x80400;
  }
  return;
}

/* ---- 1009f010 CEntity::SetFlag80000000  size=23  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::SetFlag80000000(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x40);
  if ((piVar1 != (int *)0x0) && (*piVar1 != 0x863c40)) {
    piVar1[7] = piVar1[7] | 0x80000000;
  }
  return;
}

/* ---- 1009f030 CEntity::SetPhysicalFlag2000  size=59  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::SetPhysicalFlag2000(int param_1)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x40);
  if ((piVar1 != (int *)0x0) && (*piVar1 != 0x863c40)) {
    if (param_1 == 0) {
      piVar1[0x10] = piVar1[0x10] | 0x2000;
      return;
    }
    piVar1[0x10] = piVar1[0x10] & 0xffffdfff;
  }
  return;
}

/* ---- 1009f070 CEntity::ClearPhysicalFlag8  size=12  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::ClearPhysicalFlag8(void)

{
  uint *puVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x40) != 0) {
    puVar1 = (uint *)(*(int *)(in_ECX + 0x40) + 0x40);
    *puVar1 = *puVar1 & 0xfffffff7;
  }
  return;
}

/* ---- 1009f080 CEntity::Unk_1009F080  size=54  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::Unk_1009F080(undefined4 param_1)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x40);
  if (((piVar1 != (int *)0x0) && (piVar1[6] != 0)) && (*piVar1 != 0x863c40)) {
    (*(code *)0x732b00)(piVar1[6],param_1);
  }
  return;
}

/* ---- 1009f0c0 CEntity::Unk_1009F0C0  size=29  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CEntity::Unk_1009F0C0(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x40);
  if (((piVar1 != (int *)0x0) && (piVar1[6] != 0)) && (*piVar1 != 0x863c40)) {
    return *(undefined4 *)(piVar1[6] + 0x38);
  }
  return 0;
}

/* ---- 1009f1e0 CEntity::GetEulerRotation  size=105  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::GetEulerRotation(float *param_1,float *param_2,float *param_3)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x40) != 0) {
    iVar1 = *(int *)(*(int *)(in_ECX + 0x40) + 0x14);
    if (iVar1 != 0) {
      (*(code *)0x59a840)(param_1,param_2,param_3,0x15,iVar1);
    }
    *param_1 = *param_1 * 57.295776 * -1.0;
    *param_2 = *param_2 * 57.295776 * -1.0;
    *param_3 = *param_3 * 57.295776 * -1.0;
  }
  return;
}

/* ---- 1009f250 CEntity::Unk_1009F250  size=101  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::Unk_1009F250(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  int iVar1;
  int in_ECX;
  undefined4 uStack_4;
  
  if ((*(int *)(in_ECX + 0x40) != 0) &&
     (iVar1 = *(int *)(*(int *)(in_ECX + 0x40) + 0x14), iVar1 != 0)) {
    uStack_4 = 0;
    game::MatrixComponentToAngle(iVar1,0,&uStack_4);
    *param_1 = uStack_4;
    game::MatrixComponentToAngle(iVar1,1,&uStack_4);
    *param_2 = uStack_4;
    game::MatrixComponentToAngle(iVar1,2,&uStack_4);
    *param_3 = uStack_4;
  }
  return;
}

/* ---- 1009f2c0 CEntity::Unk_1009F2C0  size=48  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::Unk_1009F2C0
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
               undefined4 param_5,undefined4 param_6)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x40) != 0) {
    (*(code *)0x542a50)(param_1,param_2,param_3,param_4,param_5,param_6,*(int *)(in_ECX + 0x40));
  }
  return;
}

/* ---- 1009f2f0 CEntity::Unk_1009F2F0  size=41  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::Unk_1009F2F0(undefined4 param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x40) != 0) {
    (*(code *)0x4f6420)(param_1,0,*(int *)(in_ECX + 0x40));
  }
  return;
}

/* ---- 1009f320 CEntity::Unk_1009F320  size=35  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CEntity::Unk_1009F320(void)

{
  int iVar1;
  undefined4 uVar2;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x40) != 0) {
    iVar1 = game::GetModelInfoChecked(*(undefined2 *)(*(int *)(in_ECX + 0x40) + 0x22));
    if (iVar1 != 0) {
      uVar2 = rw::Unk_100B0B80(iVar1);
      return uVar2;
    }
  }
  return 0xffffffff;
}

/* ---- 1009f350 CEntity::GetRwObject  size=12  callers=10  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CEntity::GetRwObject(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x40) == 0) {
    return 0;
  }
  return *(undefined4 *)(*(int *)(in_ECX + 0x40) + 0x18);
}

/* ---- 1009f360 FUN_1009f360  size=149  callers=0  [todo] ----
 */
void FUN_1009f360(int *param_1,int param_2)

{
  int iVar1;
  void *local_14;
  undefined1 *puStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  puStack_c = &DAT_100ec508;
  puStack_10 = &LAB_100c7d04;
  local_14 = ExceptionList;
  if ((param_1 != (int *)0x0) && (param_2 != 0)) {
    local_8 = 0;
    iVar1 = *param_1;
    ExceptionList = &local_14;
    if ((399 < *(ushort *)((int)param_1 + 0x22)) &&
       (ExceptionList = &local_14, *(ushort *)((int)param_1 + 0x22) < 0x264)) {
      ExceptionList = &local_14;
      (*(code *)0x733160)(param_2);
    }
    (**(code **)(iVar1 + 0x44))();
    (**(code **)(iVar1 + 0x48))();
    (*(code *)0x553260)(param_1);
  }
  ExceptionList = local_14;
  return;
}

/* ---- 1009f410 CEntity::DestroyRwObject  size=138  callers=4  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::DestroyRwObject(void)

{
  ushort uVar1;
  int *piVar2;
  int iVar3;
  int in_ECX;
  int iVar4;
  
  piVar2 = *(int **)(in_ECX + 0x40);
  iVar3 = *piVar2;
  if (piVar2 == (int *)0x0) {
    iVar4 = 0;
  }
  else {
    iVar4 = piVar2[6];
  }
  if (((399 < *(ushort *)((int)piVar2 + 0x22)) && (*(ushort *)((int)piVar2 + 0x22) < 0x264)) &&
     (iVar4 != 0)) {
    (*(code *)0x733160)(iVar4);
  }
  (**(code **)(iVar3 + 0x44))();
  uVar1 = *(ushort *)(*(int *)(in_ECX + 0x40) + 0x22);
  if ((uVar1 < 400) || (0x263 < uVar1)) {
    if (iVar4 != 0) {
      (*(code *)0x553260)(piVar2);
    }
  }
  else if (iVar4 != 0) {
    (*(code *)0x553260)(piVar2);
    return;
  }
  return;
}

/* ---- 1009f4a0 CEntity::CreateRwObject  size=33  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::CreateRwObject(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x40);
  if ((piVar1 != (int *)0x0) && (piVar1[6] != 0)) {
    (**(code **)(*piVar1 + 0x20))();
  }
  return;
}

/* ---- 1009f4d0 CEntity::Unk_1009F4D0  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::Unk_1009F4D0(void)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = **(int **)(in_ECX + 0x40);
  (**(code **)(iVar1 + 0x28))(iVar1,*(int **)(in_ECX + 0x40));
  return;
}

/* ---- 1009f4f0 CEntity::Unk_1009F4F0  size=212  callers=3  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 CEntity::Unk_1009F4F0(undefined4 *param_1,undefined4 *param_2,char param_3)

{
  int *piVar1;
  char cVar2;
  int in_ECX;
  float10 fVar3;
  
  piVar1 = *(int **)(in_ECX + 0x40);
  if ((piVar1 != (int *)0x0) && (*piVar1 != 0x863c40)) {
    fVar3 = (float10)game::GetModelColRadius(*(undefined2 *)((int)piVar1 + 0x22));
    if (fVar3 < (float10)0.0 == (fVar3 == (float10)0.0)) {
      _DAT_1014fd18 = *param_1;
      _DAT_1014fd1c = param_1[1];
      _DAT_1014fd20 = param_1[2];
      _DAT_1014fd24 = param_1[3];
      _DAT_1014fd28 = param_1[4];
      _DAT_1014fd04 = *param_2;
      _DAT_1014fd08 = param_2[1];
      _DAT_1014fd0c = param_2[2];
      _DAT_1014fd10 = param_2[3];
      _DAT_1014fd14 = param_2[4];
      _DAT_1014fd34 = *(undefined4 *)(in_ECX + 0x40);
      if (param_3 == '\0') {
        cVar2 = game::ProcessLineOfSight2(&DAT_1014fd18,&DAT_1014fd04,_DAT_1014fd34);
        if (cVar2 != '\0') {
          return 1;
        }
      }
      else {
        cVar2 = game::ProcessLineOfSight1(&DAT_1014fd18,&DAT_1014fd04,_DAT_1014fd34);
        if (cVar2 != '\0') {
          return 1;
        }
      }
    }
  }
  return 0;
}

/* ---- 1009f5d0 CEntity::Unk_1009F5D0  size=21  callers=2  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

int CEntity::Unk_1009F5D0(void)

{
  int iVar1;
  uint3 uVar2;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 0x40);
  uVar2 = (uint3)((uint)iVar1 >> 8);
  if ((iVar1 != 0) && (iVar1 == _DAT_00b7cd68)) {
    return CONCAT31(uVar2,1);
  }
  return (uint)uVar2 << 8;
}

/* ---- 1009f5f0 CEntity::Unk_1009F5F0  size=91  callers=9  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::Unk_1009F5F0(void)

{
  int *piVar1;
  int iVar2;
  int in_ECX;
  int iVar3;
  undefined4 *puVar4;
  undefined4 auStack_58 [15];
  undefined4 uStack_1c;
  
  piVar1 = *(int **)(in_ECX + 0x40);
  if ((piVar1 != (int *)0x0) && (piVar1[5] != 0)) {
    iVar2 = *piVar1;
    uStack_1c = 0x1009f61c;
    (**(code **)(iVar2 + 0xc))();
    puVar4 = auStack_58;
    for (iVar3 = 0x10; register0x00000010 = (BADSPACEBASE *)((int)register0x00000010 + 4),
        iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar4 = *(undefined4 *)register0x00000010;
      puVar4 = puVar4 + 1;
    }
    SetMatrix();
    uStack_1c = 0x1009f639;
    UpdateRwFrame();
    uStack_1c = 0x1009f642;
    (**(code **)(iVar2 + 8))();
  }
  return;
}

/* ---- 1009f650 CEntity::ApplyMoveSpeed  size=113  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::ApplyMoveSpeed(void)

{
  int in_ECX;
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  float10 fVar4;
  undefined4 auStack_8c [14];
  undefined4 uStack_54;
  undefined4 *puStack_50;
  undefined4 local_40 [12];
  float local_10;
  float local_c;
  float local_8;
  
  if (*(int *)(in_ECX + 0x40) != 0) {
    puStack_50 = local_40;
    uStack_54 = 0x1009f66f;
    fVar4 = (float10)GetMatrix();
    iVar1 = *(int *)(in_ECX + 0x40);
    local_10 = (float)(fVar4 * (float10)*(float *)(iVar1 + 0x44) + (float10)local_10);
    local_c = (float)(fVar4 * (float10)*(float *)(iVar1 + 0x48) + (float10)local_c);
    local_8 = (float)(fVar4 * (float10)*(float *)(iVar1 + 0x4c) + (float10)local_8);
    puVar2 = local_40;
    puVar3 = auStack_8c;
    for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar3 = *puVar2;
      puVar2 = puVar2 + 1;
      puVar3 = puVar3 + 1;
    }
    Unk_1009F5F0();
  }
  return;
}

/* ---- 1009f6d0 CEntity::Unk_1009F6D0  size=88  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CEntity::Unk_1009F6D0(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x40);
  if ((((piVar1 != (int *)0x0) && (*piVar1 != 0x863c40)) && (piVar1[0x2d] != 0)) &&
     ((((float)piVar1[0x11] == 0.0 && ((float)piVar1[0x12] == 0.0)) && ((float)piVar1[0x13] == 0.0))
     )) {
    return 1;
  }
  return 0;
}

/* ---- 1009f730 font::PrintString  size=24  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 font::PrintString(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  (*(code *)0x71a700)(param_1,param_2);
  return param_3;
}

/* ---- 1009f750 font::SetColor  size=7  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void font::SetColor(void)

{
  (*(code *)0x719430)();
  return;
}

/* ---- 1009f760 font::SetDropColor  size=7  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void font::SetDropColor(void)

{
  (*(code *)0x719510)();
  return;
}

/* ---- 1009f770 font::SetEdge  size=7  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void font::SetEdge(void)

{
  (*(code *)0x719590)();
  return;
}

/* ---- 1009f780 font::SetJustify  size=7  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void font::SetJustify(void)

{
  (*(code *)0x719600)();
  return;
}

/* ---- 1009f790 font::SetScale  size=7  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void font::SetScale(void)

{
  (*(code *)0x719380)();
  return;
}

/* ---- 1009f7a0 font::SetOrientation  size=7  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void font::SetOrientation(void)

{
  (*(code *)0x719610)();
  return;
}

/* ---- 1009f7b0 font::SetFontStyle  size=7  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void font::SetFontStyle(void)

{
  (*(code *)0x719490)();
  return;
}

/* ---- 1009f7c0 font::SetProportional  size=7  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void font::SetProportional(void)

{
  (*(code *)0x7195b0)();
  return;
}

/* ---- 1009f7d0 font::SetRightJustifyWrap  size=7  callers=0  [todo] ----
 */
/* samp-re: reversed */

void font::SetRightJustifyWrap(void)

{
  (*(code *)0x7194f0)();
  return;
}

/* ---- 1009f7e0 font::SetBackground  size=7  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void font::SetBackground(void)

{
  (*(code *)0x7195c0)();
  return;
}

/* ---- 1009f7f0 font::SetBackgroundColor  size=7  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void font::SetBackgroundColor(void)

{
  (*(code *)0x7195e0)();
  return;
}

/* ---- 1009f800 font::SetWrapx  size=7  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void font::SetWrapx(void)

{
  (*(code *)0x7194d0)();
  return;
}

/* ---- 1009f810 font::SetCentreSize  size=7  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void font::SetCentreSize(void)

{
  (*(code *)0x7194e0)();
  return;
}

/* ---- 1009f820 font::SetDropShadowPosition  size=7  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void font::SetDropShadowPosition(void)

{
  (*(code *)0x719570)();
  return;
}

/* ---- 1009f830 font::InsertNumbers  size=6  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 font::InsertNumbers(void)

{
  return 0x69de90;
}

/* ---- 1009f840 font::InsertControlKeys  size=7  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void font::InsertControlKeys(void)

{
  (*(code *)0x69e160)();
  return;
}

/* ---- 1009f850 CCamera::CCamera  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CCamera::CCamera(void)

{
  undefined4 *in_ECX;
  
  in_ECX[1] = 0xb6f99c;
  *in_ECX = 0;
  return;
}

/* ---- 1009f860 CAudio::CAudio  size=13  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CAudio::CAudio(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = 0;
  *(undefined1 *)(in_ECX + 1) = 0;
  return;
}

/* ---- 1009f870 CGame::CGame  size=133  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CGame::CGame(void)

{
  undefined4 *puVar1;
  undefined4 *in_ECX;
  int iVar2;
  
  puVar1 = crt::New(5);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    *puVar1 = 0;
    *(undefined1 *)(puVar1 + 1) = 0;
  }
  *in_ECX = puVar1;
  puVar1 = crt::New(8);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1[1] = 0xb6f99c;
    *puVar1 = 0;
  }
  in_ECX[1] = puVar1;
  in_ECX[2] = 0;
  *(undefined4 *)((int)in_ECX + 0x4d) = 0;
  *(undefined4 *)((int)in_ECX + 0x29) = 0;
  *(undefined4 *)((int)in_ECX + 0x31) = 0;
  *(undefined4 *)((int)in_ECX + 0x61) = 0;
  *(undefined4 *)((int)in_ECX + 0x65) = 0;
  *(undefined4 *)((int)in_ECX + 0x69) = 0;
  *(undefined1 *)((int)in_ECX + 0x6d) = 0;
  puVar1 = &DAT_10150090;
  for (iVar2 = 0xd2; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar1 = 0;
    puVar1 = puVar1 + 1;
  }
  puVar1 = (undefined4 *)((int)in_ECX + 0x6e);
  for (iVar2 = 0x35; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar1 = 0;
    puVar1 = puVar1 + 1;
  }
  *(undefined4 *)((int)in_ECX + 0x55) = 0;
  *(undefined4 *)((int)in_ECX + 0x59) = 1;
  *(undefined4 *)((int)in_ECX + 0x5d) = 0x5a;
  return;
}

/* ---- 1009f900 game::CycleUnkCounter  size=72  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::CycleUnkCounter(void)

{
  int iVar1;
  
  iVar1 = RakNet::GetTime();
  if (DAT_101503dc != 0) {
    if ((0x1e < iVar1 - DAT_101503dc) &&
       (DAT_101503d8 = DAT_101503d8 + '\x01', DAT_101503dc = iVar1, DAT_101503d8 == '\x05')) {
      DAT_101503d8 = '\0';
    }
    DAT_00b7356e = DAT_101503d8;
    return;
  }
  DAT_101503dc = iVar1;
  return;
}

/* ---- 1009f950 CGame::Unk_1009F950  size=36  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CGame::Unk_1009F950(float param_1)

{
  _DAT_00b7cb5c = param_1;
  _DAT_00b7cb58 = param_1;
  _DAT_10116700 = param_1 * 3.0;
  return;
}

/* ---- 1009f980 CGame::LimitFps  size=43  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CGame::LimitFps(int param_1,int param_2)

{
  int iVar1;
  
  if (((param_1 != 0) && (param_2 != 0)) &&
     (iVar1 = (int)(1000 / (longlong)param_2), param_1 < iVar1)) {
    Sleep((iVar1 - param_1) - 1);
  }
  return;
}

/* ---- 1009f9b0 CGame::FindFreePedSlot  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

byte CGame::FindFreePedSlot(void)

{
  byte bVar1;
  
  bVar1 = 2;
  do {
    if ((&DAT_10150090)[bVar1] != 1) {
      return bVar1;
    }
    bVar1 = bVar1 + 1;
  } while (bVar1 != 0xd2);
  return 0;
}

/* ---- 1009f9e0 CGame::Unk_1009F9E0  size=30  callers=3  [reversed] ----
 */
/* samp-re: reversed */

char CGame::Unk_1009F9E0(void)

{
  char cVar1;
  int *piVar2;
  int iVar3;
  
  cVar1 = '\0';
  piVar2 = &DAT_10150098;
  iVar3 = 0xd0;
  do {
    if (*piVar2 == 1) {
      cVar1 = cVar1 + '\x01';
    }
    piVar2 = piVar2 + 1;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  return cVar1;
}

/* ---- 1009fa00 CGame::NewPlayer  size=250  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int CGame::NewPlayer(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                    undefined4 param_5,undefined4 param_6,int param_7)

{
  void *pvVar1;
  byte bVar2;
  uint uVar3;
  int iVar4;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e468b;
  local_c = ExceptionList;
  uVar3 = 2;
  do {
    if ((&DAT_10150090)[uVar3] != 1) {
      if ((char)uVar3 == '\0') {
        return 0;
      }
      ExceptionList = &local_c;
      pvVar1 = crt::New(0x32d);
      iVar4 = 0;
      local_4 = 0;
      if (pvVar1 != (void *)0x0) {
        iVar4 = CPlayerPed::ConstructRemote(uVar3,param_1,param_2,param_3,param_4,param_5);
      }
      local_4 = 0xffffffff;
      if ((iVar4 != 0) && (*(int *)(iVar4 + 0x2a4) != 0)) {
        (&DAT_10150090)[uVar3] = 1;
        game::SetSlotValue_B908(uVar3,param_7 != 0);
      }
      ExceptionList = local_c;
      return iVar4;
    }
    bVar2 = (char)uVar3 + 1;
    uVar3 = (uint)bVar2;
  } while (bVar2 != 0xd2);
  return 0;
}

/* ---- 1009fb00 CGame::RemovePlayer  size=49  callers=4  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CGame::RemovePlayer(undefined4 *param_1)

{
  byte bVar1;
  
  if (param_1 != (undefined4 *)0x0) {
    bVar1 = *(byte *)(param_1 + 0xac);
    (**(code **)*param_1)(1);
    (&DAT_10150090)[bVar1] = 0;
    return 1;
  }
  return 0;
}

/* ---- 1009fb40 CGame::NewVehicle  size=142  callers=4  [reversed] ----
 */
/* samp-re: reversed */

uint CGame::NewVehicle(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                      undefined4 param_5,undefined4 param_6)

{
  char cVar1;
  void *pvVar2;
  uint uVar3;
  int in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e46ab;
  local_c = ExceptionList;
  cVar1 = *(char *)(param_1 + -0x122 + in_ECX);
  ExceptionList = &local_c;
  pvVar2 = crt::New(0xb8);
  local_4 = 0;
  if (pvVar2 == (void *)0x0) {
    uVar3 = 0;
  }
  else {
    uVar3 = CVehicle::Construct(param_1,param_2,param_3,param_4,param_5,cVar1 != '\0',param_6);
  }
  ExceptionList = local_c;
  return -(uint)(*(int *)(uVar3 + 0x4c) != 0) & uVar3;
}

/* ---- 1009fbd0 CGame::Unk_1009FBD0  size=44  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CGame::Unk_1009FBD0(char *param_1)

{
  char cVar1;
  char *pcVar2;
  
  if ((param_1 != (char *)0x0) && (*param_1 != '\0')) {
    pcVar2 = param_1;
    do {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    if ((uint)((int)pcVar2 - (int)(param_1 + 1)) < 9) {
      gamehooks::SetString113950(param_1);
    }
  }
  return;
}

/* ---- 1009fc00 CGame::DeleteObject  size=27  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CGame::DeleteObject(undefined4 *param_1)

{
  if (param_1 != (undefined4 *)0x0) {
    (**(code **)*param_1)(1);
    return 1;
  }
  return 0;
}

/* ---- 1009fc20 CGame::NewObject  size=155  callers=3  [reversed] ----
 */
/* samp-re: reversed */

undefined4
CGame::NewObject(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8,
                undefined4 param_9,undefined4 param_10)

{
  void *pvVar1;
  undefined4 uVar2;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e46cb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  pvVar1 = crt::New(0x119c);
  local_4 = 0;
  if (pvVar1 != (void *)0x0) {
    uVar2 = CObject::CObject(param_1,param_2,param_3,param_4,param_5,param_6,param_7,param_8,0,
                             param_9,param_10);
    ExceptionList = local_c;
    return uVar2;
  }
  ExceptionList = local_c;
  return 0;
}

/* ---- 1009fcd0 CGame::IsKeyPressed  size=23  callers=0  [reversed] ----
 */
/* samp-re: reversed */

bool CGame::IsKeyPressed(int param_1)

{
  int iVar1;
  
  iVar1 = game::GetPadState();
  return *(short *)(iVar1 + param_1 * 2) != 0;
}

/* ---- 1009fcf0 CGame::FindGroundZForCoord  size=51  callers=1  [reversed] ----
 */
/* samp-re: reversed */

float10 CGame::FindGroundZForCoord(float param_1,float param_2,float param_3)

{
  game::ScriptCommand(&DAT_100ec604,(double)param_1,(double)param_2,(double)param_3,&param_3);
  return (float10)param_3;
}

/* ---- 1009fd30 CGame::ReleaseMouse  size=31  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CGame::ReleaseMouse(void)

{
  _DAT_101503f0 = _DAT_00c8cfa4;
  if (_DAT_00c8cfa4 != (int *)0x0) {
    (**(code **)(*_DAT_00c8cfa4 + 8))(_DAT_00c8cfa4);
    _DAT_00c8cfa4 = (int *)0x0;
  }
  return;
}

/* ---- 1009fd50 CGame::AcquireMouse  size=68  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CGame::AcquireMouse(void)

{
  _DAT_101503f0 = _DAT_00c8cfa4;
  _DAT_10150088 = _DAT_00c97c1c;
  if ((_DAT_00c8cfa4 != (int *)0x0) && (_DAT_00c97c1c != 0)) {
    (**(code **)(*_DAT_00c8cfa4 + 0x20))(_DAT_00c8cfa4);
    (**(code **)(*_DAT_101503f0 + 0x34))(_DAT_101503f0,_DAT_10150088,6);
    (**(code **)(*_DAT_101503f0 + 0x1c))(_DAT_101503f0);
  }
  return;
}

/* ---- 1009fda0 CGame::Unk_1009FDA0  size=20  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CGame::Unk_1009FDA0(void)

{
  _DAT_00b73424 = 0;
  _DAT_00b73428 = 0;
  (*(code *)0x541bd0)();
  return;
}

/* ---- 1009fdc0 CGame::Unk_1009FDC0  size=8  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CGame::Unk_1009FDC0(void)

{
  (*(code *)0x541dd0)();
  return;
}

/* ---- 1009fdd0 CGame::DisablePadInput  size=75  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CGame::DisablePadInput(void)

{
  _DAT_00b7340c = 0;
  _DAT_00b73410 = 0;
  _DAT_00b73414 = 0;
  game::UnprotectMemory(&DAT_0053f47a,4);
  game::UnprotectMemory(&DAT_0053f49a,4);
  game::UnprotectMemory(&DAT_0053f4b3,4);
  _DAT_0053f47a = &DAT_10150080;
  _DAT_0053f49a = &DAT_10150080;
  _DAT_0053f4b3 = &DAT_10150080;
  return;
}

/* ---- 1009fe20 CGame::EnablePadInput  size=70  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CGame::EnablePadInput(void)

{
  game::UnprotectMemory(&DAT_0053f47a,4);
  game::UnprotectMemory(&DAT_0053f49a,4);
  game::UnprotectMemory(&DAT_0053f4b3,4);
  _DAT_0053f47a = &DAT_00b73410;
  _DAT_0053f49a = &DAT_00b73414;
  _DAT_0053f4b3 = &DAT_00b7340c;
  return;
}

/* ---- 1009fe70 CGame::Unk_1009FE70  size=71  callers=2  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CGame::Unk_1009FE70(void)

{
  game::UnprotectMemory(&DAT_0053f417,5);
  _DAT_0053f417 = 0x90909090;
  DAT_0053f41b = 0x90;
  game::UnprotectMemory(&DAT_0053f41f,4);
  DAT_0053f41f = 0x33;
  DAT_0053f420 = 0xc0;
  DAT_0053f421 = 0xf;
  DAT_0053f422 = 0x84;
  return;
}

/* ---- 1009fec0 CGame::Unk_1009FEC0  size=283  callers=5  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CGame::Unk_1009FEC0(void)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x61) == 0) {
    iVar1 = *(int *)(in_ECX + 0x65);
    if (iVar1 == 0) {
      game::UnprotectMemory(&DAT_00541df5,5);
      _DAT_00541df5 = DAT_10113918;
      DAT_00541df9 = DAT_1011391c;
      if (DAT_1026e870 == 1) {
        game::UnprotectMemory(&DAT_0053f417,5);
        _DAT_0053f417 = DAT_10113928;
        DAT_0053f41b = DAT_1011392c;
      }
      else {
        game::UnprotectMemory(&DAT_0053f417,5);
        _DAT_0053f417 = DAT_10113920;
        DAT_0053f41b = DAT_10113924;
      }
      EnablePadInput();
      game::UnprotectMemory(&DAT_0053f421,4);
      DAT_0053f41f = 0x85;
      DAT_0053f420 = 0xc0;
      DAT_0053f421 = 0xf;
      DAT_0053f422 = 0x8c;
      _DAT_00b73424 = 0;
      _DAT_00b73428 = 0;
      (*(code *)0x541bd0)();
      (*(code *)0x541dd0)();
      _DAT_00b73424 = 0;
      _DAT_00b73428 = 0;
      (*(code *)0x541bd0)();
      game::UnprotectMemory(&DAT_006194a0,1);
      DAT_006194a0 = 0xe9;
      (**(code **)(*g_pD3DDevice + 0x30))(g_pD3DDevice,0);
      *(int *)(in_ECX + 0x65) = *(int *)(in_ECX + 0x65) + -1;
      return;
    }
    if (0 < iVar1) {
      *(int *)(in_ECX + 0x65) = iVar1 + -1;
    }
  }
  return;
}

/* ---- 1009ffe0 CGame::Unk_1009FFE0  size=407  callers=19  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CGame::Unk_1009FFE0(int param_1,int param_2)

{
  int in_ECX;
  
  if (param_1 == 2) {
    game::UnprotectMemory(&DAT_00541df5,5);
    _DAT_00541df5 = 0x90909090;
    DAT_00541df9 = 0x90;
    Unk_1009FE70();
    _DAT_00b73424 = 0;
    _DAT_00b73428 = 0;
    (*(code *)0x541bd0)();
    (*(code *)0x541dd0)();
    game::UnprotectMemory(&DAT_006194a0,1);
    DAT_006194a0 = 0xc3;
    (**(code **)(*g_pD3DDevice + 0x30))(g_pD3DDevice,1);
    *(undefined4 *)(in_ECX + 0x61) = 2;
    return;
  }
  if (param_1 == 1) {
    if (*(int *)(in_ECX + 0x61) != 1) {
      game::UnprotectMemory(&DAT_00541df5,5);
      _DAT_00541df5 = 0x90909090;
      DAT_00541df9 = 0x90;
      *(undefined4 *)(in_ECX + 0x61) = 1;
      return;
    }
  }
  else if (param_1 == 3) {
    if (*(int *)(in_ECX + 0x61) != 3) {
      Unk_1009FE70();
      _DAT_00b73424 = 0;
      _DAT_00b73428 = 0;
      (*(code *)0x541bd0)();
      (*(code *)0x541dd0)();
      game::UnprotectMemory(&DAT_006194a0,1);
      DAT_006194a0 = 0xc3;
      (**(code **)(*g_pD3DDevice + 0x30))(g_pD3DDevice,1);
      *(undefined4 *)(in_ECX + 0x61) = 3;
      return;
    }
  }
  else if (param_1 == 4) {
    if (*(int *)(in_ECX + 0x61) != 4) {
      DisablePadInput();
      _DAT_00b73424 = 0;
      _DAT_00b73428 = 0;
      (*(code *)0x541bd0)();
      (*(code *)0x541dd0)();
      game::UnprotectMemory(&DAT_006194a0,1);
      DAT_006194a0 = 0xc3;
      *(undefined4 *)(in_ECX + 0x61) = 4;
      return;
    }
  }
  else if ((param_1 == 0) && (*(int *)(in_ECX + 0x61) != 0)) {
    *(uint *)(in_ECX + 0x65) = (param_2 != 0) - 1 & 10;
    (**(code **)(*g_pD3DDevice + 0x30))(g_pD3DDevice,0);
    *(undefined4 *)(in_ECX + 0x61) = 0;
  }
  return;
}

