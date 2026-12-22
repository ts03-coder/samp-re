/*
 * Module: game/Game (own)
 * Range: 0x100A0180-0x100C4370
 * Notes: CGame, CPlayerPed, CVehicle, animations, models, objects, textures
 * Functions: 1034
 */

/* ---- 100a0180 CGame::Unk_100A0180  size=72  callers=1  [reversed] ----
 * strings: 'Version Error'; "I can't determine your GTA version.\nSA-MP only supports GTA:SA v1.0 USA/EU"
 */
/* samp-re: reversed */

void CGame::Unk_100A0180(void)

{
  int iVar1;
  
  DAT_10150084 = SampCalloc(1,0x201);
  gamehooks::ClearHookState();
  game::InitPlayerContexts();
  game::ResetPlayerColors();
  iVar1 = gamehooks::DetectGameVersion();
  if (iVar1 == 0) {
    MessageBoxA((HWND)0x0,
                "I can\'t determine your GTA version.\r\nSA-MP only supports GTA:SA v1.0 USA/EU",
                "Version Error",0x30);
                    /* WARNING: Subroutine does not return */
    ExitProcess(1);
  }
  return;
}

/* ---- 100a01d0 CGame::Unk_100A01D0  size=50  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CGame::Unk_100A01D0(void)

{
  gamehooks::ApplyGamePatches();
  gamehooks::InstallGameHooks();
  game::InitScriptThread();
  game::InitAnimTable();
  _DAT_00c8d4c0 = 8;
  DAT_00ba6831 = 1;
  DAT_00ba67a4 = 0;
  DAT_00ba677b = 0;
  return;
}

/* ---- 100a0210 CGame::Unk_100A0210  size=14  callers=12  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

bool CGame::Unk_100A0210(void)

{
  return _DAT_00ba67a4 != 0;
}

/* ---- 100a0220 CGame::Unk_100A0220  size=14  callers=4  [reversed] ----
 */
/* samp-re: reversed */

bool CGame::Unk_100A0220(void)

{
  return DAT_00ba6831 == '\0';
}

/* ---- 100a0230 CGame::RequestModel  size=21  callers=11  [reversed] ----
 */
/* samp-re: reversed */

void CGame::RequestModel(undefined4 param_1)

{
  game::ScriptCommand(&DAT_100ec514,param_1);
  return;
}

/* ---- 100a0250 CGame::LoadRequestedModels  size=12  callers=9  [reversed] ----
 */
/* samp-re: reversed */

void CGame::LoadRequestedModels(void)

{
  game::ScriptCommand(&DAT_100ec528);
  return;
}

/* ---- 100a0260 CGame::IsModelLoaded  size=40  callers=11  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CGame::IsModelLoaded(int param_1)

{
  undefined4 uVar1;
  
  if ((param_1 < 0x4e21) && (-1 < param_1)) {
    uVar1 = game::ScriptCommand(&DAT_100ec550,param_1);
    return uVar1;
  }
  return 1;
}

/* ---- 100a0290 CGame::ReleaseModel  size=141  callers=7  [reversed] ----
 */
/* samp-re: reversed */

void CGame::ReleaseModel(int param_1,char param_2)

{
  char cVar1;
  int iVar2;
  
  if (param_1 < 0) {
    if (g_pDownloader != 0) {
      cVar1 = CDownloader::IsCustomModel(param_1);
      if (cVar1 != '\0') {
        cVar1 = game::IsObjectModelUsed(param_1);
        if (cVar1 == '\0') {
          FUN_1000ce90(param_1);
        }
      }
    }
  }
  else if (param_1 < 20000) {
    if (param_2 == '\0') {
      iVar2 = game::ScriptCommand(&DAT_100ec550,param_1);
      if (iVar2 != 0) {
        game::ScriptCommand(&DAT_100ec654,param_1);
        return;
      }
    }
    else {
      iVar2 = game::ScriptCommand(&DAT_100ec550,param_1);
      if (iVar2 != 0) {
        (*(code *)0x4089a0)(param_1);
        return;
      }
    }
  }
  return;
}

/* ---- 100a0320 CGame::LoadModelNow  size=123  callers=0  [reversed] ----
 */
/* samp-re: reversed */

longlong CGame::LoadModelNow(uint param_1)

{
  uint in_EDX;
  undefined8 uVar1;
  
  if (((int)param_1 < 0x4e21) && (-1 < (int)param_1)) {
    uVar1 = game::ScriptCommand(&DAT_100ec550,param_1);
    in_EDX = (uint)((ulonglong)uVar1 >> 0x20);
    if ((int)uVar1 == 0) {
      (*(code *)0x4087e0)(param_1,2);
      in_EDX = 0;
      (*(code *)0x40ea10)();
      if (*(char *)(param_1 * 0x14 + 0x8e4cd0) != '\x01') {
        return (ulonglong)in_EDX << 0x20;
      }
      if ((*(byte *)(param_1 * 0x14 + 0x8e4cc6) & 2) != 0) {
        (*(code *)0x409c10)(param_1);
        in_EDX = param_1;
        (*(code *)0x409c70)();
      }
    }
  }
  return CONCAT44(in_EDX,1);
}

/* ---- 100a03a0 CGame::SetWorldTime  size=37  callers=4  [reversed] ----
 */
/* samp-re: reversed */

void CGame::SetWorldTime(undefined4 param_1,undefined4 param_2)

{
  DAT_00b70152 = (undefined1)param_2;
  DAT_00b70153 = (undefined1)param_1;
  game::ScriptCommand(&DAT_100ec53c,param_1,param_2);
  return;
}

/* ---- 100a03d0 CGame::GetWorldTime  size=26  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CGame::GetWorldTime(undefined1 *param_1,undefined1 *param_2)

{
  *param_2 = DAT_00b70152;
  *param_1 = DAT_00b70153;
  return;
}

/* ---- 100a03f0 CGame::SetClockFrozen  size=62  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CGame::SetClockFrozen(char param_1)

{
  int in_ECX;
  
  game::UnprotectMemory(&DAT_0052cf10,1);
  if (param_1 != '\0') {
    DAT_0052cf10 = 0x56;
    *(undefined4 *)(in_ECX + 0x69) = 1;
    return;
  }
  DAT_0052cf10 = 0xc3;
  *(undefined4 *)(in_ECX + 0x69) = 0;
  return;
}

/* ---- 100a0430 CGame::Unk_100A0430  size=29  callers=4  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CGame::Unk_100A0430(undefined4 param_1)

{
  int in_ECX;
  
  _DAT_00c81318 = param_1;
  if (*(int *)(in_ECX + 0x69) == 0) {
    _DAT_00c8131c = param_1;
    _DAT_00c81320 = param_1;
  }
  return;
}

/* ---- 100a0450 CGame::GetWeather  size=6  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 CGame::GetWeather(void)

{
  return _DAT_00c81318;
}

/* ---- 100a0460 CGame::Unk_100A0460  size=6  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined1 CGame::Unk_100A0460(void)

{
  return DAT_00ba6769;
}

/* ---- 100a0480 CGame::Unk_100A0480  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

bool CGame::Unk_100A0480(void)

{
  return DAT_00ba6794 != '\0';
}

/* ---- 100a0490 CGame::Unk_100A0490  size=8  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CGame::Unk_100A0490(void)

{
  DAT_00ba6794 = 1;
  return;
}

/* ---- 100a04a0 CGame::Unk_100A04A0  size=35  callers=2  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CGame::Unk_100A04A0(undefined4 param_1)

{
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 0x5d) = param_1;
  game::UnprotectMemory(&DAT_00c1704c,4);
  _DAT_00c1704c = 200;
  return;
}

/* ---- 100a04d0 CGame::Unk_100A04D0  size=37  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CGame::Unk_100A04D0(void)

{
  (*(code *)0x4399d0)();
  (*(code *)0x439940)();
  game::UnprotectMemory(&DAT_0055a070,1);
  DAT_0055a070 = 0xc3;
  return;
}

/* ---- 100a0500 CGame::Unk_100A0500  size=16  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CGame::Unk_100A0500(void)

{
  game::ScriptCommand(&DAT_100ec640,0);
  return;
}

/* ---- 100a0510 CGame::Unk_100A0510  size=34  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CGame::Unk_100A0510(float param_1,float param_2)

{
  game::ScriptCommand(&DAT_100ec67c,(double)param_1,(double)param_2);
  return;
}

/* ---- 100a0540 CGame::Unk_100A0540  size=21  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CGame::Unk_100A0540(undefined4 param_1)

{
  game::ScriptCommand(&DAT_100ec690,param_1);
  return;
}

/* ---- 100a0560 CGame::Unk_100A0560  size=21  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CGame::Unk_100A0560(undefined4 param_1)

{
  game::ScriptCommand(&DAT_100ec6a4,param_1);
  return;
}

/* ---- 100a0580 CGame::Unk_100A0580  size=41  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CGame::Unk_100A0580(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = game::ScriptCommand(&DAT_100ec6a4,param_1);
  if (iVar1 != 0) {
    game::ScriptCommand(&UNK_100ec6b8,param_1);
  }
  return;
}

/* ---- 100a05b0 CGame::Unk_100A05B0  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CGame::Unk_100A05B0(int param_1)

{
  DAT_00baa3fb = param_1 == 0;
  return;
}

/* ---- 100a05d0 CGame::DisplayGameText  size=83  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void CGame::DisplayGameText(char *param_1,undefined4 param_2,int param_3)

{
  char *pcVar1;
  
  if (param_3 < 0xc9) {
    game::ScriptCommand(&DAT_100ec6cc);
    pcVar1 = DAT_10150084;
    pcVar1[0] = '\0';
    pcVar1[1] = '\0';
    pcVar1[2] = '\0';
    pcVar1[3] = '\0';
    _strncpy(DAT_10150084,param_1,0x200);
    (*(code *)0x69f2b0)(DAT_10150084,param_2,param_3);
  }
  return;
}

/* ---- 100a0630 CGame::Unk_100A0630  size=40  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CGame::Unk_100A0630(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x31) != 0) {
    game::ScriptCommand(&DAT_100ec62c,*(int *)(in_ECX + 0x31));
    *(undefined4 *)(in_ECX + 0x31) = 0;
  }
  *(undefined4 *)(in_ECX + 0x29) = 0;
  return;
}

/* ---- 100a0660 CGame::CreateRadarMarkerIcon  size=295  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4
CGame::CreateRadarMarkerIcon
          (int param_1,float param_2,float param_3,float param_4,uint param_5,int param_6)

{
  undefined *puVar1;
  undefined8 uVar2;
  undefined4 uVar3;
  undefined4 local_c [2];
  
  local_c[0] = 0;
  if (param_6 != 0) {
    if (param_6 == 1) {
      puVar1 = &DAT_100ec5c8;
      goto LAB_100a072a;
    }
    if (param_6 == 2) {
      puVar1 = &DAT_100ec708;
      goto LAB_100a072a;
    }
    if (param_6 == 3) {
      puVar1 = &DAT_100ec5b4;
      goto LAB_100a072a;
    }
  }
  puVar1 = &DAT_100ec58c;
LAB_100a072a:
  game::ScriptCommand(puVar1,(double)param_2,(double)param_3,(double)param_4,param_1,local_c);
  if (param_1 == 0) {
    uVar3 = local_c[0];
    if (param_5 < 0x3ec) {
      puVar1 = &DAT_100ec578;
      game::ScriptCommand();
      uVar2 = CONCAT44(puVar1,2);
    }
    else {
      puVar1 = &DAT_100ec578;
      game::ScriptCommand();
      uVar2 = CONCAT44(puVar1,3);
    }
    game::ScriptCommand(&DAT_100ec5a0,local_c[0],uVar2,uVar3,param_5);
  }
  return local_c[0];
}

/* ---- 100a0790 CGame::DisableMarker  size=21  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void CGame::DisableMarker(undefined4 param_1)

{
  game::ScriptCommand(&DAT_100ec564,param_1);
  return;
}

/* ---- 100a07b0 CGame::Unk_100A07B0  size=23  callers=4  [reversed] ----
 */
/* samp-re: reversed */

undefined1 CGame::Unk_100A07B0(void)

{
  undefined1 local_4 [4];
  
  game::ScriptCommand(&DAT_100ec668,local_4);
  return local_4[0];
}

/* ---- 100a07d0 CGame::Unk_100A07D0  size=111  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CGame::Unk_100A07D0(void)

{
  float fVar1;
  int iVar2;
  char acStack_4 [4];
  
  iVar2 = game::FindPlayerPedGta();
  if (iVar2 == 0) {
    _DAT_1011396c = 1250.0;
  }
  else {
    game::ScriptCommand(&DAT_100ec668,acStack_4);
    if (acStack_4[0] != '\0') {
      _DAT_1011396c = 400.0;
      return;
    }
    fVar1 = *(float *)(*(int *)(iVar2 + 0x14) + 0x38);
    _DAT_1011396c = 1250.0 - (fVar1 + fVar1);
    if (_DAT_1011396c < 700.0) {
      _DAT_1011396c = 700.0;
      return;
    }
  }
  return;
}

/* ---- 100a0840 CGame::Unk_100A0840  size=23  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CGame::Unk_100A0840(undefined4 param_1)

{
  game::ScriptCommand(&DAT_100ec5f0,0,param_1);
  return;
}

/* ---- 100a0860 CGame::GetLocalMoney  size=6  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 CGame::GetLocalMoney(void)

{
  return _DAT_00b7ce50;
}

/* ---- 100a0ac0 CGame::CreatePickup  size=209  callers=1  [reversed] ----
 */
/* samp-re: reversed */

uint CGame::CreatePickup(uint param_1,undefined4 param_2,float param_3,float param_4,float param_5,
                        int *param_6)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = param_1;
  iVar1 = game::IsValidModel(param_1);
  if (iVar1 == 0) {
    uVar2 = 0x48c7;
  }
  else if ((20000 < (int)uVar2) || ((int)uVar2 < 0)) goto LAB_100a0b34;
  iVar1 = game::ScriptCommand();
  if (iVar1 == 0) {
    game::ScriptCommand(&DAT_100ec514);
    game::ScriptCommand();
    while (((int)uVar2 < 0x4e21 && (iVar1 = game::ScriptCommand(&DAT_100ec550), iVar1 == 0))) {
      Sleep(1);
    }
  }
LAB_100a0b34:
  game::ScriptCommand(&DAT_100ec6e0,uVar2,param_2,(double)param_3,(double)param_4,(double)param_5,
                      &param_1);
  iVar1 = (param_1 & 0xffff) * 0x20;
  if ((param_1 & 0xffff) != 0) {
    iVar1 = iVar1 >> 5;
  }
  if (param_6 != (int *)0x0) {
    *param_6 = iVar1;
  }
  return param_1;
}

/* ---- 100a0ba0 CGame::CreateWeaponPickup  size=151  callers=0  [reversed] ----
 */
/* samp-re: reversed */

int CGame::CreateWeaponPickup
              (int param_1,undefined4 param_2,float param_3,float param_4,float param_5)

{
  int iVar1;
  int iVar2;
  
  iVar1 = param_1;
  if (((param_1 < 0x4e21) && (-1 < param_1)) && (iVar2 = game::ScriptCommand(), iVar2 == 0)) {
    game::ScriptCommand(&DAT_100ec514);
    game::ScriptCommand();
    while (iVar2 = game::ScriptCommand(&DAT_100ec550), iVar2 == 0) {
      Sleep(5);
    }
  }
  game::ScriptCommand(&UNK_100ec6f4,iVar1,4,param_2,(double)param_3,(double)param_4,(double)param_5,
                      &param_1);
  return param_1;
}

/* ---- 100a0c40 CGame::Unk_100A0C40  size=59  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CGame::Unk_100A0C40(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (DAT_1026e870 == 1) {
    uVar1 = (*(code *)0x7f9d50)();
    return uVar1;
  }
  if (DAT_1026e870 == 2) {
    uVar1 = (*(code *)0x7f9d90)(0);
  }
  return uVar1;
}

/* ---- 100a0c80 CGame::Unk_100A0C80  size=43  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CGame::Unk_100A0C80(void)

{
  DAT_00ba67a5 = 1;
  DAT_00ba67a6 = 1;
  (*(code *)0x53c550)();
  (*(code *)0x561aa0)();
  (*(code *)0x53c680)();
  DAT_00ba6831 = 1;
  return;
}

/* ---- 100a0cb0 CGame::Unk_100A0CB0  size=31  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CGame::Unk_100A0CB0(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  uVar1 = (*(code *)0x743c60)(param_1,param_2);
  return uVar1;
}

/* ---- 100a0cd0 CGame::SetGravity  size=27  callers=3  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CGame::SetGravity(undefined4 param_1)

{
  game::UnprotectMemory(&DAT_00863984,4);
  _DAT_00863984 = param_1;
  return;
}

/* ---- 100a0cf0 CGame::Unk_100A0CF0  size=12  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CGame::Unk_100A0CF0(undefined1 param_1)

{
  DAT_0058db60 = param_1;
  return;
}

/* ---- 100a0d00 CGame::Unk_100A0D00  size=14  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CGame::Unk_100A0D00(undefined2 param_1)

{
  _DAT_00a44b68 = param_1;
  return;
}

/* ---- 100a0d10 CGame::DrawGangZone  size=31  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CGame::DrawGangZone(undefined4 param_1)

{
  (*(code *)0x5853d0)(param_1,&stack0x00000008,DAT_00ba67a4);
  return;
}

/* ---- 100a0d30 CGame::Unk_100A0D30  size=187  callers=4  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CGame::Unk_100A0D30(char param_1)

{
  int in_ECX;
  
  game::UnprotectMemory(&DAT_00859a6c,10);
  if (param_1 != '\0') {
    game::UnprotectMemory(&DAT_0052cf10,1);
    DAT_0052cf10 = 0x56;
    *(undefined4 *)(in_ECX + 0x69) = 1;
    _DAT_00859a6c = 0x64323025;
    _DAT_00859a70 = 0x3230253a;
    _DAT_00859a74 = 100;
    return;
  }
  game::UnprotectMemory(&DAT_0052cf10,1);
  DAT_0052cf10 = 0xc3;
  *(undefined4 *)(in_ECX + 0x69) = 0;
  _DAT_00859a6c = 0;
  _DAT_00859a70 = 0;
  _DAT_00859a74 = 0;
  return;
}

/* ---- 100a0df0 CGame::Unk_100A0DF0  size=22  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CGame::Unk_100A0DF0(undefined1 param_1)

{
  game::ScriptCommand(&DAT_100ec71c,param_1);
  return;
}

/* ---- 100a0e10 CGame::Unk_100A0E10  size=28  callers=2  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CGame::Unk_100A0E10(byte param_1)

{
  game::UnprotectMemory(&DAT_00a4a474,4);
  _DAT_00a4a474 = (uint)param_1;
  return;
}

/* ---- 100a0e30 CGame::Unk_100A0E30  size=72  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CGame::Unk_100A0E30(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *_DAT_0096a7d8;
  for (iVar2 = _DAT_0096a7d8[2]; iVar2 != 0; iVar2 = iVar2 + -1) {
    *(undefined2 *)(iVar1 + 0x30) = 0;
    iVar1 = iVar1 + 0x3c;
  }
  return;
}

/* ---- 100a0e80 CGame::Unk_100A0E80  size=20  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CGame::Unk_100A0E80(undefined4 param_1)

{
  (*(code *)0x5b8700)(param_1);
  return;
}

/* ---- 100a0ea0 CGame::GetStreamingMemUsed  size=6  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 CGame::GetStreamingMemUsed(void)

{
  return _DAT_008e4cb4;
}

/* ---- 100a0eb0 CGame::GetStreamingMemTotal  size=6  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 CGame::GetStreamingMemTotal(void)

{
  return _DAT_008a5a80;
}

/* ---- 100a0ec0 CGame::GetLoadedVehicleModelCount  size=25  callers=2  [reversed] ----
 */
/* samp-re: reversed */

int CGame::GetLoadedVehicleModelCount(void)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = 0;
  piVar2 = (int *)&DAT_008e6c10;
  do {
    if (*piVar2 != 0) {
      iVar1 = iVar1 + 1;
    }
    piVar2 = piVar2 + 5;
  } while (piVar2 != (int *)0x8e7c8c);
  return iVar1;
}

/* ---- 100a0ee0 CGame::PreloadVehicleModels  size=298  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CGame::PreloadVehicleModels(byte *param_1)

{
  byte bVar1;
  int iVar2;
  byte *pbVar3;
  char cVar4;
  int iVar5;
  int *piVar6;
  int in_ECX;
  int iVar7;
  byte *pbVar8;
  undefined4 *puVar9;
  int local_350 [212];
  
  puVar9 = (undefined4 *)(in_ECX + 0x6e);
  for (iVar7 = 0x35; iVar7 != 0; iVar7 = iVar7 + -1) {
    *puVar9 = 0;
    puVar9 = puVar9 + 1;
  }
  iVar7 = 400;
  do {
    if (iVar7 < 0) {
      if (((g_pDownloader != 0) && (cVar4 = CDownloader::IsCustomModel(iVar7), cVar4 != '\0')) &&
         (cVar4 = game::IsObjectModelUsed(iVar7), cVar4 == '\0')) {
        FUN_1000ce90(iVar7);
      }
    }
    else if (iVar7 < 20000) {
      iVar5 = game::ScriptCommand(&DAT_100ec550,iVar7);
      if (iVar5 != 0) {
        game::ScriptCommand(&DAT_100ec654,iVar7);
      }
    }
    iVar7 = iVar7 + 1;
  } while (iVar7 != 0x264);
  iVar7 = 0;
  do {
    local_350[iVar7] = iVar7 + 400;
    iVar7 = iVar7 + 1;
  } while (iVar7 != 0xd4);
  iVar7 = 0xd3;
  do {
    piVar6 = local_350;
    iVar5 = iVar7;
    pbVar3 = param_1;
    do {
      piVar6 = piVar6 + 1;
      pbVar8 = pbVar3 + 1;
      bVar1 = *pbVar3;
      if (bVar1 < *pbVar8) {
        iVar2 = piVar6[-1];
        *pbVar3 = *pbVar8;
        piVar6[-1] = *piVar6;
        *pbVar8 = bVar1;
        *piVar6 = iVar2;
      }
      iVar5 = iVar5 + -1;
      pbVar3 = pbVar8;
    } while (iVar5 != 0);
    iVar7 = iVar7 + -1;
  } while (0 < iVar7);
  iVar7 = 0;
  do {
    if (param_1[iVar7] != 0) {
      iVar5 = local_350[iVar7];
      game::ScriptCommand(&DAT_100ec514,iVar5);
      game::ScriptCommand(&DAT_100ec528);
      *(undefined1 *)(iVar5 + -0x122 + in_ECX) = 1;
    }
    iVar7 = iVar7 + 1;
  } while (iVar7 != 0x50);
  return;
}

/* ---- 100a1020 CGame::Unk_100A1020  size=31  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CGame::Unk_100A1020(uint param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x69) == 0) {
    _DAT_00b7cb84 = param_1 & 0x3fffffff;
    DAT_101503f4 = 1;
  }
  return;
}

/* ---- 100a1040 CGame::Unk_100A1040  size=6  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 CGame::Unk_100A1040(void)

{
  return _DAT_00b7cb84;
}

/* ---- 100a1050 CGame::GetRwObjectCount  size=6  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 CGame::GetRwObjectCount(void)

{
  return _DAT_00b71804;
}

/* ---- 100a1060 CGame::Unk_100A1060  size=268  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CGame::Unk_100A1060(undefined4 param_1,undefined4 param_2,int param_3,int param_4,
                        undefined4 param_5)

{
  void *pvVar1;
  int iVar2;
  int *piVar3;
  undefined4 *puVar4;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_100e46eb;
  local_10 = ExceptionList;
  piVar3 = (int *)0x0;
  puVar4 = &DAT_10150a50;
  ExceptionList = &local_10;
  for (iVar2 = 0x1e8; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = 0;
    puVar4 = puVar4 + 1;
  }
  game::UnprotectMemory(&DAT_004e7529,0x27);
  puVar4 = (undefined4 *)&DAT_004e7529;
  for (iVar2 = 9; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = 0x90909090;
    puVar4 = puVar4 + 1;
  }
  *(undefined2 *)puVar4 = 0x9090;
  *(undefined1 *)((int)puVar4 + 2) = 0x90;
  iVar2 = game::FindPlayerPedGta();
  if (((param_3 != 0) && (399 < param_4)) && (param_4 < 0x264)) {
    pvVar1 = crt::New(0xb8);
    local_8 = 0;
    if (pvVar1 != (void *)0x0) {
      piVar3 = (int *)CVehicle::Construct(param_4,0,0,0,0,0,0);
    }
    local_8 = 0xffffffff;
    CVehicle::SetColor(param_5,0xffffffff);
    (**(code **)(*piVar3 + 8))();
    _DAT_10150fdc = piVar3[0x13];
    _DAT_10150ebc = _DAT_10150ebc | 0x100;
  }
  if (iVar2 != 0) {
    (*(code *)0x4e71e0)(0xa4,param_1,param_2);
  }
  if (piVar3 != (int *)0x0) {
    (**(code **)*piVar3)(1);
  }
  ExceptionList = local_10;
  return;
}

/* ---- 100a1170 CGame::Unk_100A1170  size=721  callers=1  [reversed] ----
 * strings: 'PARACHUTE'; 'PARACHUTE'; 'GANGS'; 'GANGS'; 'PAULNMAC'; 'PAULNMAC'; 'VENDING'; 'VENDING'
 */
/* samp-re: reversed */

void CGame::Unk_100A1170(void)

{
  int iVar1;
  
  iVar1 = game::ScriptCommand(&DAT_100ec6a4,"PARACHUTE");
  if (iVar1 == 0) {
    game::ScriptCommand(&DAT_100ec690,"PARACHUTE");
  }
  iVar1 = game::ScriptCommand(&DAT_100ec6a4,&DAT_100ec990);
  if (iVar1 == 0) {
    game::ScriptCommand(&DAT_100ec690,&DAT_100ec990);
  }
  iVar1 = game::ScriptCommand(&DAT_100ec6a4,"GANGS");
  if (iVar1 == 0) {
    game::ScriptCommand(&DAT_100ec690,"GANGS");
  }
  iVar1 = game::ScriptCommand(&DAT_100ec6a4,"PAULNMAC");
  if (iVar1 == 0) {
    game::ScriptCommand(&DAT_100ec690,"PAULNMAC");
  }
  iVar1 = game::ScriptCommand(&DAT_100ec6a4,"VENDING");
  if (iVar1 == 0) {
    game::ScriptCommand(&DAT_100ec690,"VENDING");
  }
  iVar1 = game::ScriptCommand(&DAT_100ec6a4,"FIGHT_B");
  if (iVar1 == 0) {
    game::ScriptCommand(&DAT_100ec690,"FIGHT_B");
  }
  iVar1 = game::ScriptCommand(&DAT_100ec6a4,"FIGHT_C");
  if (iVar1 == 0) {
    game::ScriptCommand(&DAT_100ec690,"FIGHT_C");
  }
  iVar1 = game::ScriptCommand(&DAT_100ec6a4,"FIGHT_D");
  if (iVar1 == 0) {
    game::ScriptCommand(&DAT_100ec690,"FIGHT_D");
  }
  iVar1 = game::ScriptCommand(&DAT_100ec6a4,"FIGHT_E");
  if (iVar1 == 0) {
    game::ScriptCommand(&DAT_100ec690,"FIGHT_E");
  }
  iVar1 = game::ScriptCommand(&DAT_100ec550,0xc3b);
  if (iVar1 == 0) {
    game::ScriptCommand(&DAT_100ec514,0xc3b);
  }
  iVar1 = game::ScriptCommand(&DAT_100ec550,0x5cd);
  if (iVar1 == 0) {
    game::ScriptCommand(&DAT_100ec514,0x5cd);
  }
  iVar1 = game::ScriptCommand(&DAT_100ec550,0x5ce);
  if (iVar1 == 0) {
    game::ScriptCommand(&DAT_100ec514,0x5ce);
  }
  iVar1 = game::ScriptCommand(&DAT_100ec550,0x607);
  if (iVar1 == 0) {
    game::ScriptCommand(&DAT_100ec514,0x607);
  }
  iVar1 = game::ScriptCommand(&DAT_100ec550,0x60a);
  if (iVar1 == 0) {
    game::ScriptCommand(&DAT_100ec514,0x60a);
  }
  iVar1 = game::ScriptCommand(&DAT_100ec550,0x157);
  if (iVar1 == 0) {
    game::ScriptCommand(&DAT_100ec514,0x157);
  }
  iVar1 = game::ScriptCommand(&DAT_100ec550,0x156);
  if (iVar1 == 0) {
    game::ScriptCommand(&DAT_100ec514,0x156);
  }
  iVar1 = game::ScriptCommand(&DAT_100ec550,0x158);
  if (iVar1 == 0) {
    game::ScriptCommand(&DAT_100ec514,0x158);
  }
  iVar1 = game::ScriptCommand(&DAT_100ec550,0x14a);
  if (iVar1 == 0) {
    game::ScriptCommand(&DAT_100ec514,0x14a);
  }
  return;
}

/* ---- 100a1450 CGame::Unk_100A1450  size=21  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CGame::Unk_100A1450(undefined4 param_1)

{
  (*(code *)0x5b4e60)(param_1,0);
  return;
}

/* ---- 100a1470 CGame::Unk_100A1470  size=18  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CGame::Unk_100A1470(undefined4 param_1)

{
  (*(code *)0x5b4b40)(param_1);
  return;
}

/* ---- 100a1490 CGame::Unk_100A1490  size=14  callers=2  [reversed] ----
 */
/* samp-re: reversed */

bool CGame::Unk_100A1490(void)

{
  return DAT_00ba6818 != '\0';
}

/* ---- 100a14a0 CGame::Unk_100A14A0  size=56  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CGame::Unk_100A14A0(void)

{
  game::UnprotectMemory(&DAT_0060dc50,1);
  DAT_0060dc50 = 0xc3;
  game::UnprotectMemory(&DAT_0060e530,3);
  DAT_0060e530 = 0xc2;
  DAT_0060e531 = 8;
  DAT_0060e532 = 0;
  return;
}

/* ---- 100a14e0 CGame::ProcessFrameLimiter  size=407  callers=2  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CGame::ProcessFrameLimiter(void)

{
  int iVar1;
  int iVar2;
  int in_ECX;
  
  iVar1 = RakNet::GetTime();
  if (DAT_101503e4 == 0) {
    _DAT_00b7cb5c = 1.0;
    _DAT_00b7cb58 = 1.0;
    _DAT_10116700 = 3.0;
    DAT_101503e4 = RakNet::GetTime();
    DAT_101503e8 = DAT_101503e4;
    return;
  }
  game::CycleUnkCounter();
  DAT_101503e0 = DAT_101503e0 + 1;
  if (0xfa < iVar1 - DAT_101503e4) {
    iVar2 = DAT_101503e0 * 4 + -4;
    if (iVar2 < 0x11) {
      _DAT_00b7cb58 = 3.0;
    }
    else {
      _DAT_00b7cb58 = 50.0 / (float)iVar2;
    }
    _DAT_10116700 = _DAT_00b7cb58 * 3.0;
    _DAT_00b7cb5c = _DAT_00b7cb58;
    _DAT_101503ec = _DAT_00b7cb58;
    DAT_101503e4 = RakNet::GetTime();
    DAT_101503e0 = 0;
  }
  iVar2 = FindPlayerPed();
  if (iVar2 != 0) {
    FindPlayerPed();
    iVar2 = CPlayerPed::Unk_100AC440();
    if (iVar2 != 0) {
      if ((DAT_00ba6794 != '\0') && (*(uint *)(in_ECX + 0x5d) < 0x2e)) {
        LimitFps(iVar1 - DAT_101503e8,*(uint *)(in_ECX + 0x5d));
        DAT_101503e8 = RakNet::GetTime();
        return;
      }
      iVar1 = iVar1 - DAT_101503e8;
      if ((iVar1 != 0) && (iVar1 < 0x16)) {
        Sleep(0x15 - iVar1);
        DAT_101503e8 = RakNet::GetTime();
        return;
      }
      goto LAB_100a1669;
    }
  }
  if (DAT_00ba6794 == '\0') {
    iVar1 = iVar1 - DAT_101503e8;
    if ((iVar1 != 0) && (iVar1 < 0xb)) {
      Sleep(10 - iVar1);
    }
  }
  else {
    iVar1 = iVar1 - DAT_101503e8;
    if (((iVar1 != 0) && (*(int *)(in_ECX + 0x5d) != 0)) &&
       (iVar2 = (int)(1000 / (longlong)*(int *)(in_ECX + 0x5d)), iVar1 < iVar2)) {
      Sleep((iVar2 - iVar1) - 1);
      DAT_101503e8 = RakNet::GetTime();
      return;
    }
  }
LAB_100a1669:
  DAT_101503e8 = RakNet::GetTime();
  return;
}

/* ---- 100a1680 CGame::Unk_100A1680  size=40  callers=10  [reversed] ----
 */
/* samp-re: reversed */

void CGame::Unk_100A1680(int param_1)

{
  if (param_1 != 0) {
    DAT_00ba6769 = 1;
    DAT_00baa3fb = 0;
    return;
  }
  DAT_00ba6769 = 0;
  DAT_00baa3fb = 1;
  return;
}

/* ---- 100a16b0 CGame::SetRaceCheckpointMarker  size=179  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CGame::SetRaceCheckpointMarker(float *param_1,undefined4 *param_2)

{
  int in_ECX;
  
  *(float *)(in_ECX + 0x35) = *param_1;
  *(float *)(in_ECX + 0x39) = param_1[1];
  *(float *)(in_ECX + 0x3d) = param_1[2];
  *(undefined4 *)(in_ECX + 0x41) = *param_2;
  *(undefined4 *)(in_ECX + 0x45) = param_2[1];
  *(undefined4 *)(in_ECX + 0x49) = param_2[2];
  if (*(int *)(in_ECX + 0x51) != 0) {
    game::ScriptCommand(&DAT_100ec564,*(int *)(in_ECX + 0x51));
    *(undefined4 *)(in_ECX + 0x51) = 0;
    param_1 = (float *)0x0;
    game::ScriptCommand(&DAT_100ec58c,(double)*(float *)(in_ECX + 0x35),
                        (double)*(float *)(in_ECX + 0x39),(double)*(float *)(in_ECX + 0x3d),0,
                        &param_1);
    game::ScriptCommand(&DAT_100ec578,param_1,0x3ed);
    game::ScriptCommand(&DAT_100ec5a0,param_1,3);
    *(float **)(in_ECX + 0x51) = param_1;
  }
  return;
}

/* ---- 100a1770 CGame::CreateCheckpoint  size=121  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CGame::CreateCheckpoint(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x31) != 0) {
    game::ScriptCommand();
    *(undefined4 *)(in_ECX + 0x31) = 0;
  }
  *(undefined4 *)(in_ECX + 0x29) = 0;
  game::ScriptCommand(&DAT_100ec618,*(undefined1 *)(in_ECX + 0x28),(double)*(float *)(in_ECX + 0xc),
                      (double)*(float *)(in_ECX + 0x10),(double)*(float *)(in_ECX + 0x14),
                      (double)*(float *)(in_ECX + 0x18),(double)*(float *)(in_ECX + 0x1c),
                      (double)*(float *)(in_ECX + 0x20),(double)*(float *)(in_ECX + 0x24),
                      (undefined4 *)(in_ECX + 0x31));
  *(undefined4 *)(in_ECX + 0x29) = 1;
  return;
}

/* ---- 100a17f0 CGame::Unk_100A17F0  size=407  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CGame::Unk_100A17F0(void)

{
  int iVar1;
  int in_ECX;
  undefined *puVar2;
  undefined8 uVar3;
  undefined4 local_c [2];
  
  if (*(int *)(in_ECX + 0x4d) == 0) {
    if (*(int *)(in_ECX + 0x51) != 0) {
      game::ScriptCommand(&DAT_100ec564,*(int *)(in_ECX + 0x51));
      *(undefined4 *)(in_ECX + 0x51) = 0;
    }
  }
  else {
    iVar1 = FindPlayerPed();
    if (iVar1 != 0) {
      game::ScriptCommand(&DAT_100ec5dc,*(undefined4 *)(iVar1 + 0x44),
                          (double)*(float *)(in_ECX + 0x35),(double)*(float *)(in_ECX + 0x39),
                          (double)*(float *)(in_ECX + 0x3d),(double)*(float *)(in_ECX + 0x41),
                          (double)*(float *)(in_ECX + 0x45),(double)*(float *)(in_ECX + 0x49),1);
      if (*(int *)(in_ECX + 0x51) == 0) {
        local_c[0] = 0;
        game::ScriptCommand(&DAT_100ec58c,(double)*(float *)(in_ECX + 0x35),
                            (double)*(float *)(in_ECX + 0x39),(double)*(float *)(in_ECX + 0x3d),0,
                            local_c);
        uVar3 = CONCAT44(0x3ed,local_c[0]);
        puVar2 = &DAT_100ec578;
        game::ScriptCommand();
        game::ScriptCommand(&DAT_100ec5a0,local_c[0],3,puVar2,uVar3);
        *(undefined4 *)(in_ECX + 0x51) = local_c[0];
      }
    }
  }
  if (*(int *)(in_ECX + 0x29) == 0) {
    if (*(int *)(in_ECX + 0x2d) != 0) {
      game::ScriptCommand(&DAT_100ec564,*(int *)(in_ECX + 0x2d));
      if (*(int *)(in_ECX + 0x31) != 0) {
        game::ScriptCommand(&DAT_100ec62c,*(int *)(in_ECX + 0x31));
        *(undefined4 *)(in_ECX + 0x31) = 0;
      }
      *(undefined4 *)(in_ECX + 0x29) = 0;
      *(undefined4 *)(in_ECX + 0x2d) = 0;
    }
  }
  else {
    iVar1 = FindPlayerPed();
    if ((iVar1 != 0) && (*(int *)(in_ECX + 0x2d) == 0)) {
      local_c[0] = 0;
      game::ScriptCommand(&DAT_100ec58c,(double)*(float *)(in_ECX + 0xc),
                          (double)*(float *)(in_ECX + 0x10),(double)*(float *)(in_ECX + 0x14),0,
                          local_c);
      uVar3 = CONCAT44(0x3ed,local_c[0]);
      puVar2 = &DAT_100ec578;
      game::ScriptCommand();
      game::ScriptCommand(&DAT_100ec5a0,local_c[0],3,puVar2,uVar3);
      *(undefined4 *)(in_ECX + 0x2d) = local_c[0];
      return;
    }
  }
  return;
}

/* ---- 100a1990 CGame::Unk_100A1990  size=52  callers=2  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CGame::Unk_100A1990(void)

{
  if (_DAT_00b7ce50 != 0) {
    if ((int)_DAT_00b7ce50 < 0) {
      game::ScriptCommand(&DAT_100ec5f0,0,
                          (_DAT_00b7ce50 ^ (int)_DAT_00b7ce50 >> 0x1f) -
                          ((int)_DAT_00b7ce50 >> 0x1f));
      return;
    }
    game::ScriptCommand(&DAT_100ec5f0,0,-_DAT_00b7ce50);
  }
  return;
}

/* ---- 100a19d0 CGame::SetCheckpoint  size=200  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CGame::SetCheckpoint(undefined4 param_1,float *param_2,undefined4 *param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int in_ECX;
  
  *(float *)(in_ECX + 0xc) = *param_2;
  *(float *)(in_ECX + 0x10) = param_2[1];
  *(float *)(in_ECX + 0x14) = param_2[2];
  *(undefined4 *)(in_ECX + 0x18) = *param_3;
  *(undefined4 *)(in_ECX + 0x1c) = param_3[1];
  uVar1 = param_3[2];
  *(undefined4 *)(in_ECX + 0x24) = param_4;
  *(undefined4 *)(in_ECX + 0x20) = uVar1;
  *(undefined1 *)(in_ECX + 0x28) = (undefined1)param_1;
  if (*(int *)(in_ECX + 0x2d) != 0) {
    game::ScriptCommand(&DAT_100ec564,*(int *)(in_ECX + 0x2d));
    *(undefined4 *)(in_ECX + 0x2d) = 0;
    param_1 = 0;
    game::ScriptCommand(&DAT_100ec58c,(double)*(float *)(in_ECX + 0xc),
                        (double)*(float *)(in_ECX + 0x10),(double)*(float *)(in_ECX + 0x14),0,
                        &param_1);
    game::ScriptCommand(&DAT_100ec578,param_1,0x3ed);
    game::ScriptCommand(&DAT_100ec5a0,param_1,3);
    *(undefined4 *)(in_ECX + 0x2d) = param_1;
  }
  CreateCheckpoint();
  return;
}

/* ---- 100a1aa0 CAudio::Unk_100A1AA0  size=55  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CAudio::Unk_100A1AA0(void)

{
  int iVar1;
  int *in_ECX;
  
  if ((*in_ECX != 0) && (*in_ECX == 1)) {
    iVar1 = game::ScriptCommand(&DAT_100ec9c8,1);
    if (iVar1 != 0) {
      game::ScriptCommand(&DAT_100ec9dc,1);
      *in_ECX = 2;
    }
  }
  return;
}

/* ---- 100a1ae0 CGame::GetRadioStation  size=41  callers=0  [reversed] ----
 */
/* samp-re: reversed */

uint CGame::GetRadioStation(void)

{
  uint uVar1;
  
  uVar1 = (uint)bRam008cb7e1;
  if (0xc < uVar1) {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}

/* ---- 100a1b10 CGame::Unk_100A1B10  size=24  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CGame::Unk_100A1B10(undefined4 param_1)

{
  (*(code *)0x507dc0)(param_1,0);
  return;
}

/* ---- 100a1b30 CGame::Unk_100A1B30  size=17  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CGame::Unk_100A1B30(void)

{
  (*(code *)0x506f70)(0,0);
  return;
}

/* ---- 100a1b50 CGame::Unk_100A1B50  size=7  callers=3  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

float10 CGame::Unk_100A1B50(void)

{
  return (float10)_DAT_00b5fcc8;
}

/* ---- 100a1b60 CAudio::StopRadio  size=13  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CAudio::StopRadio(void)

{
  (*(code *)0x4d6d60)();
  return;
}

/* ---- 100a1b70 CAudio::PlayRadioEvent  size=22  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CAudio::PlayRadioEvent(undefined4 param_1)

{
  (*(code *)0x4d6d50)(param_1);
  return;
}

/* ---- 100a1b90 CAudio::PlaySound  size=213  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CAudio::PlaySound(int param_1,float param_2,float param_3,float param_4)

{
  int *in_ECX;
  
  if (param_1 == 0) {
    if (*in_ECX != 0) {
      game::ScriptCommand(&DAT_100ec9f0,1);
      *in_ECX = 0;
    }
    StopRadio();
    *(undefined1 *)(in_ECX + 1) = 0;
    return;
  }
  if (param_1 == 1) {
    *(undefined1 *)(in_ECX + 1) = 1;
    return;
  }
  if (param_1 < 1000) {
    PlayRadioEvent(param_1);
    return;
  }
  if (param_1 < 2000) {
    game::ScriptCommand(&DAT_100ec9a0,(double)param_2,(double)param_3,(double)param_4,param_1);
    return;
  }
  game::ScriptCommand(&DAT_100ec9f0,1);
  game::ScriptCommand(&DAT_100ec9b4,1,param_1);
  game::ScriptCommand(&DAT_100eca04,1,(double)param_2,(double)param_3,(double)param_4);
  *in_ECX = 1;
  return;
}

/* ---- 100a1c70 CAudio::Unk_100A1C70  size=4  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined1 CAudio::Unk_100A1C70(void)

{
  int in_ECX;
  
  return *(undefined1 *)(in_ECX + 4);
}

/* ---- 100a1cb0 game::HookSleepBefore561A80  size=15  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::HookSleepBefore561A80(void)

{
  Sleep(1);
  (*(code *)0x561a80)();
  return;
}

/* ---- 100a1cd0 game::AspectFixBegin  size=192  callers=2  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void game::AspectFixBegin(void)

{
  if (g_10117478 != '\0') {
    DAT_101513bc = _DAT_00859520;
    DAT_101513c0 = _DAT_00859524;
    _DAT_101513c4 = (float)_DAT_00c17044;
    _DAT_101513c8 = (float)_DAT_00c17048;
    if ((0 < _DAT_00c17044) && (0 < _DAT_00c17048)) {
      if (1.6 <= _DAT_101513c4 / _DAT_101513c8) {
        *DAT_10113a70 = 0x42a40000;
        *DAT_10113a74 = 0x42c00000;
        _DAT_00859524 = 0x3b1e98dd;
        _DAT_00859520 = 0.00222 / (_DAT_101513c4 / _DAT_101513c8);
        DAT_101513cc = 1;
        return;
      }
      *DAT_10113a70 = 0x42980000;
      *DAT_10113a74 = 0x42bc0000;
    }
  }
  return;
}

/* ---- 100a1d90 game::AspectFixEnd  size=62  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void game::AspectFixEnd(void)

{
  if (DAT_101513cc == '\x01') {
    _DAT_00859520 = DAT_101513bc;
    _DAT_00859524 = DAT_101513c0;
    *DAT_10113a70 = 0x42980000;
    *DAT_10113a74 = 0x42bc0000;
    DAT_101513cc = '\0';
  }
  return;
}

/* ---- 100a1dd0 game::HookAspect58A330  size=78  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined8 game::HookAspect58A330(void)

{
  undefined8 uVar1;
  
  AspectFixBegin();
  uVar1 = (*(code *)0x58a330)();
  if (DAT_101513cc == '\x01') {
    _DAT_00859520 = DAT_101513bc;
    _DAT_00859524 = DAT_101513c0;
    *DAT_10113a70 = 0x42980000;
    *DAT_10113a74 = 0x42bc0000;
    DAT_101513cc = '\0';
  }
  return uVar1;
}

/* ---- 100a1e20 game::HookAspect58E020  size=167  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined8 game::HookAspect58E020(void)

{
  char cVar1;
  int iVar2;
  undefined8 uVar3;
  
  DAT_101513cd = '\0';
  if (g_pGame != 0) {
    iVar2 = CGame::FindPlayerPed();
    if (iVar2 != 0) {
      iVar2 = CGame::FindPlayerPed();
      if (*(char *)(iVar2 + 0x2b0) == '\0') {
        cVar1 = GetLocalCameraMode();
      }
      else {
        cVar1 = GetPlayerCameraMode(*(char *)(iVar2 + 0x2b0));
      }
      if (cVar1 == '5') {
        AspectFixBegin();
        DAT_101513cd = '\x01';
      }
    }
  }
  uVar3 = (*(code *)0x58e020)();
  if (DAT_101513cd != '\0') {
    if (DAT_101513cc == '\x01') {
      _DAT_00859520 = DAT_101513bc;
      _DAT_00859524 = DAT_101513c0;
      *DAT_10113a70 = 0x42980000;
      *DAT_10113a74 = 0x42bc0000;
      DAT_101513cc = '\0';
    }
    DAT_101513cd = '\0';
  }
  return uVar3;
}

/* ---- 100a1ed0 game::HookAfter563430  size=37  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined8 game::HookAfter563430(void)

{
  undefined8 uVar1;
  
  uVar1 = (*(code *)0x563430)();
  if ((g_pNetGame != 0) && (*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) != 0)) {
    CPlayerPool::Unk_100135F0();
  }
  return uVar1;
}

/* ---- 100a1f00 game::HookBefore52B730  size=36  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::HookBefore52B730(void)

{
  if (g_pGame != 0) {
    CGame::GetCamera();
    CCamera::UpdateAttached();
  }
  (*(code *)0x52b730)();
  return;
}

/* ---- 100a1f30 game::ProcessFrameGuarded  size=262  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::ProcessFrameGuarded(void)

{
  void *local_14;
  undefined1 *puStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_100eca38;
  puStack_10 = &LAB_100c7d04;
  local_14 = ExceptionList;
  ExceptionList = &local_14;
  if (g_pGame != 0) {
    ExceptionList = &local_14;
    CGame::ProcessFrameLimiter();
  }
  if ((g_pNetGame != 0) && (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14) != 0)) {
    local_8 = 0;
    CObjectPool::Process();
    local_8 = 0xffffffff;
  }
  if (DAT_1014fcfc != 0) {
    local_8 = 1;
    CObjectPool::Process();
    local_8 = 0xffffffff;
  }
  if ((g_pNetGame != 0) && (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc) != 0)) {
    CVehiclePool::ProcessLicensePlates();
  }
  if ((g_pNetGame != 0) && (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14) != 0)) {
    CObjectPool::Unk_100127C0();
  }
  if (g_pChat != 0) {
    CChat::RenderToSurface();
  }
  local_8 = 2;
  (*(code *)0x53bee0)();
  local_8 = 0xffffffff;
  if ((g_pNetGame != 0) && (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0x20) != 0)) {
    CTextDrawPool::Unk_1001E120();
  }
  ExceptionList = local_14;
  return;
}

/* ---- 100a2090 game::ProcessPedGuarded  size=87  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::ProcessPedGuarded(void)

{
  void *local_14;
  undefined1 *puStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  puStack_c = &DAT_100eca88;
  puStack_10 = &LAB_100c7d04;
  local_14 = ExceptionList;
  local_8 = 0;
  ExceptionList = &local_14;
  (*(code *)0x60ea90)();
  ExceptionList = local_14;
  return;
}

/* ---- 100a21f0 FUN_100a21f0  size=31  callers=0  [todo] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_100a21f0(void)

{
  game::UnprotectMemory(&DAT_005e92f4,5);
  _DAT_005e92f4 = 0x90909090;
  DAT_005e92f8 = 0x90;
  return;
}

/* ---- 100a2210 gamehooks::RestoreCode5E92F4  size=23  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::RestoreCode5E92F4(void)

{
  _DAT_005e92f4 = DAT_10113a98;
  DAT_005e92f8 = DAT_10113a9c;
  return;
}

/* ---- 100a2230 gamehooks::ProcessPedHook  size=774  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined8 gamehooks::ProcessPedHook(void)

{
  undefined1 uVar1;
  byte bVar2;
  char cVar3;
  undefined4 in_EAX;
  int iVar4;
  int in_ECX;
  undefined4 in_EDX;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  
  DAT_10151364 = *DAT_10113960;
  DAT_10150418 = in_ECX;
  DAT_10151368 = in_ECX;
  DAT_1015136c = game::FindPedSlot(in_ECX);
  if (((DAT_10151368 == 0) || (DAT_1015136c == '\0')) || (DAT_10151364 != '\0')) {
    if ((g_pNetGame != 0) &&
       (*(int *)(*(int *)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) + 0x2f3a) + 0xf4) != 0)) {
      iVar4 = *(int *)(g_pNetGame + 0x3d5);
      uVar8 = *(undefined4 *)(iVar4 + 0x11);
      uVar7 = *(undefined4 *)(iVar4 + 0xd);
      uVar6 = *(undefined4 *)(iVar4 + 9);
      uVar5 = *(undefined4 *)(iVar4 + 5);
      CGame::FindPlayerPed(uVar5,uVar6,uVar7,uVar8);
      iVar4 = CEntity::IsOutsideBounds(uVar5,uVar6,uVar7,uVar8);
      if (iVar4 != 0) {
        cVar3 = CGame::Unk_100A07B0();
        if (((cVar3 == '\0') && ((*(uint *)(DAT_10150418 + 0x46c) & 0x100) == 0)) &&
           ((*(uint *)(DAT_10150418 + 0x46c) & 3) != 0)) {
          DAT_101507ec = game::GetPadState();
          *(undefined2 *)(DAT_101507ec + 0x1c) = 0xff;
          *(undefined2 *)(DAT_101507ec + 0x4c) = 0;
        }
      }
    }
    iVar4 = CGame::FindPlayerPed();
    if (iVar4 != 0) {
      iVar4 = CGame::FindPlayerPed();
      if (*(char *)(iVar4 + 0x2f7) != '\0') {
        DAT_101507ec = game::GetPadState();
        *(undefined2 *)(DAT_101507ec + 0x24) = 0;
        *(undefined2 *)(DAT_101507ec + 0x54) = 0;
      }
      iVar4 = CGame::FindPlayerPed();
      if (*(char *)(iVar4 + 0x2f6) != '\0') {
        DAT_101507ec = game::GetPadState();
        *(undefined2 *)(DAT_101507ec + 0x1c) = 0;
        *(undefined2 *)(DAT_101507ec + 0x4c) = 0;
      }
      iVar4 = CGame::FindPlayerPed();
      if (*(char *)(iVar4 + 0x2f8) != '\0') {
        DAT_101507ec = game::GetPadState();
        *(undefined2 *)(DAT_101507ec + 0x20) = 0;
        *(undefined2 *)(DAT_101507ec + 0x50) = 0;
      }
    }
    _DAT_006884c4 = DAT_10113a78;
    _DAT_006884c8 = DAT_10113a7c;
    _DAT_00688200 = DAT_10113a90;
    _DAT_00688204 = DAT_10113a94;
    (*(code *)0x60ea90)();
    _DAT_006884c4 = 0x90909090;
    _DAT_006884c8 = 0x9090;
    _DAT_00688200 = 0x90909090;
    _DAT_00688204 = 0x9090;
  }
  else {
    SaveLocalPad();
    ApplyPlayerPad(DAT_1015136c);
    DAT_10150910 = *DAT_1011395c;
    uVar1 = game::GetPlayerCameraMode(DAT_1015136c);
    *DAT_1011395c = uVar1;
    DAT_10150480 = *DAT_10113964;
    bVar2 = game::GetPlayerCameraMode(DAT_1015136c);
    *DAT_10113964 = (ushort)bVar2;
    if (*DAT_10113964 == 4) {
      *DAT_10113964 = 0;
    }
    game::SaveCameraZoomAspect();
    game::ApplyPlayerZoomAspect(DAT_1015136c);
    game::SaveLocalCameraAim();
    game::ApplyPlayerCameraAim(DAT_1015136c);
    game::SaveLocalWeaponSkills();
    game::ApplyPlayerWeaponSkills(DAT_1015136c);
    *DAT_10113960 = DAT_1015136c;
    _DAT_10150778 = *(undefined4 *)(DAT_10150418 + 0x540);
    game::UnprotectMemory(&DAT_005e92f4,5);
    _DAT_005e92f4 = 0x90909090;
    DAT_005e92f8 = 0x90;
    game::ProcessPedGuarded();
    _DAT_005e92f4 = DAT_10113a98;
    DAT_005e92f8 = DAT_10113a9c;
    game::RestoreLocalWeaponSkills();
    *DAT_1011395c = DAT_10150910;
    *DAT_10113964 = DAT_10150480;
    game::RestoreCameraZoomAspect();
    *DAT_10113960 = '\0';
    RestoreLocalPad();
    game::RestoreLocalCameraAim();
  }
  return CONCAT44(in_EDX,in_EAX);
}

/* ---- 100a2540 gamehooks::PinnedPhysicsHook  size=221  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined8 gamehooks::PinnedPhysicsHook(void)

{
  uint uVar1;
  int iVar2;
  undefined4 in_EAX;
  int in_ECX;
  int iVar3;
  undefined4 in_EDX;
  undefined4 *puVar4;
  undefined4 *puVar5;
  
  uVar1 = *(uint *)(in_ECX + 0x40);
  DAT_10150418 = in_ECX;
  DAT_10151368 = in_ECX;
  if ((((uVar1 & 0x40000) != 0) && ((uVar1 & 0x800000) != 0)) && ((uVar1 & 0x200000) != 0)) {
    *(undefined4 *)(in_ECX + 0x44) = 0;
    *(undefined4 *)(DAT_10150418 + 0x48) = 0;
  }
  iVar2 = DAT_10150418;
  if (*(undefined4 **)(DAT_10150418 + 0x14) != (undefined4 *)0x0) {
    puVar4 = *(undefined4 **)(DAT_10150418 + 0x14);
    puVar5 = &DAT_10150798;
    for (iVar3 = 0x10; iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar5 = *puVar4;
      puVar4 = puVar4 + 1;
      puVar5 = puVar5 + 1;
    }
    _DAT_1015096c = *(undefined4 *)(iVar2 + 0x44);
    _DAT_10150970 = *(undefined4 *)(iVar2 + 0x48);
    _DAT_10150974 = *(undefined4 *)(iVar2 + 0x4c);
  }
  (*(code *)0x5ddbf0)();
  uVar1 = *(uint *)(DAT_10150418 + 0x40);
  if ((((uVar1 & 0x40000) != 0) && ((uVar1 & 0x800000) != 0)) && ((uVar1 & 0x200000) != 0)) {
    if (*(int *)(DAT_10150418 + 0x14) != 0) {
      *(undefined4 *)(*(int *)(DAT_10150418 + 0x14) + 0x30) = DAT_101507c8;
      *(undefined4 *)(*(int *)(DAT_10150418 + 0x14) + 0x34) = DAT_101507cc;
      *(undefined4 *)(*(int *)(DAT_10150418 + 0x14) + 0x38) = DAT_101507d0;
    }
    *(undefined4 *)(DAT_10150418 + 0x44) = 0;
    *(undefined4 *)(DAT_10150418 + 0x48) = 0;
  }
  return CONCAT44(in_EDX,in_EAX);
}

/* ---- 100a2620 gamehooks::GetWeaponSkillHook  size=158  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 gamehooks::GetWeaponSkillHook(void)

{
  int in_ECX;
  
  DAT_10151364 = *DAT_10113960;
  DAT_10150418 = in_ECX;
  DAT_10151368 = in_ECX;
  DAT_1015136c = game::FindPedSlot(in_ECX);
  if (((DAT_10151368 != 0) && (DAT_1015136c != '\0')) && (DAT_10151364 == '\0')) {
    game::SaveLocalWeaponSkills();
    game::ApplyPlayerWeaponSkills(DAT_1015136c);
    DAT_101513d8 = 1;
  }
  DAT_101513d4 = (*(code *)0x5e3b60)(*(undefined4 *)
                                      (*(char *)(DAT_10151368 + 0x718) * 0x1c + 0x5a0 + DAT_10151368
                                      ));
  if (DAT_101513d8 != 0) {
    game::RestoreLocalWeaponSkills();
    DAT_101513d8 = 0;
  }
  return DAT_101513d4;
}

/* ---- 100a26c0 gamehooks::FireTaskHook  size=382  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::FireTaskHook(int param_1)

{
  undefined1 uVar1;
  byte bVar2;
  undefined4 in_ECX;
  
  DAT_10151368 = param_1;
  DAT_10151364 = *DAT_10113960;
  DAT_10151378 = in_ECX;
  DAT_1015136c = game::FindPedSlot(param_1);
  if (((DAT_10151368 == 0) || (DAT_1015136c == '\0')) || (DAT_10151364 != '\0')) {
    _DAT_101513dc = 1;
    (*(code *)0x624ed0)(DAT_10151368);
    _DAT_101513dc = 0;
  }
  else {
    SaveLocalPad();
    ApplyPlayerPad(DAT_1015136c);
    DAT_10150910 = *DAT_1011395c;
    uVar1 = game::GetPlayerCameraMode(DAT_1015136c);
    *DAT_1011395c = uVar1;
    DAT_10150480 = *DAT_10113964;
    bVar2 = game::GetPlayerCameraMode(DAT_1015136c);
    *DAT_10113964 = (ushort)bVar2;
    if (*DAT_10113964 == 4) {
      *DAT_10113964 = 0;
    }
    game::SaveCameraZoomAspect();
    game::ApplyPlayerZoomAspect(DAT_1015136c);
    game::SaveLocalCameraAim();
    game::ApplyPlayerCameraAim(DAT_1015136c);
    game::SaveLocalWeaponSkills();
    game::ApplyPlayerWeaponSkills(DAT_1015136c);
    *DAT_10113960 = DAT_1015136c;
    (*(code *)0x624ed0)(DAT_10151368);
    *DAT_1011395c = DAT_10150910;
    *DAT_10113964 = DAT_10150480;
    game::RestoreLocalWeaponSkills();
    game::RestoreCameraZoomAspect();
    *DAT_10113960 = '\0';
    game::RestoreLocalCameraAim();
    RestoreLocalPad();
  }
  return;
}

/* ---- 100a2840 gamehooks::Call62A380Hook  size=94  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 gamehooks::Call62A380Hook(undefined4 param_1)

{
  undefined4 in_ECX;
  
  DAT_10151368 = param_1;
  DAT_10151378 = in_ECX;
  game::UnprotectMemory(&DAT_00858ef0,4);
  _DAT_10150440 = _DAT_00858ef0;
  _DAT_00858ef0 = 0x40000000;
  _DAT_10151234 = (*(code *)0x62a380)(DAT_10151368);
  _DAT_00858ef0 = _DAT_10150440;
  return _DAT_10151234;
}

/* ---- 100a28a0 gamehooks::Call6857E0Hook  size=176  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::Call6857E0Hook(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 in_ECX;
  
  DAT_10151368 = param_1;
  _DAT_10150400 = param_2;
  _DAT_1015121c = param_3;
  DAT_10151364 = *DAT_10113960;
  _DAT_10151344 = in_ECX;
  DAT_1015136c = game::FindPedSlot(param_1);
  if (((DAT_10151368 == 0) || (DAT_1015136c == '\0')) || (DAT_10151364 != '\0')) {
    (*(code *)0x6857e0)(DAT_10151368,_DAT_10150400,_DAT_1015121c);
  }
  else {
    game::SaveLocalWeaponSkills();
    game::ApplyPlayerWeaponSkills(DAT_1015136c);
    (*(code *)0x6857e0)(DAT_10151368,_DAT_10150400,_DAT_1015121c);
    game::RestoreLocalWeaponSkills();
  }
  return;
}

/* ---- 100a2950 gamehooks::Call688810Hook  size=134  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::Call688810Hook(int param_1)

{
  undefined4 in_ECX;
  
  DAT_10151368 = param_1;
  DAT_10151364 = *DAT_10113960;
  _DAT_10151344 = in_ECX;
  DAT_1015136c = game::FindPedSlot(param_1);
  if (((DAT_10151368 == 0) || (DAT_1015136c == '\0')) || (DAT_10151364 != '\0')) {
    (*(code *)0x688810)(DAT_10151368);
  }
  else {
    game::SaveLocalWeaponSkills();
    game::ApplyPlayerWeaponSkills(DAT_1015136c);
    (*(code *)0x688810)(DAT_10151368);
    game::RestoreLocalWeaponSkills();
  }
  return;
}

/* ---- 100a29e0 gamehooks::ProcessVehicleHook  size=1336  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined8 gamehooks::ProcessVehicleHook(void)

{
  int iVar1;
  float fVar2;
  int *piVar3;
  undefined1 uVar4;
  byte bVar5;
  int iVar6;
  int *in_ECX;
  int iVar7;
  undefined4 in_EDX;
  undefined4 *puVar8;
  undefined4 *puVar9;
  
  iVar1 = *in_ECX;
  if (iVar1 == 0x871120) {
    DAT_101506c8 = (code *)0x6b1880;
  }
  else if (iVar1 == 0x8721a0) {
    DAT_101506c8 = (code *)0x6f1770;
  }
  else if (iVar1 == 0x871360) {
    DAT_101506c8 = (code *)0x6b9250;
  }
  else if (iVar1 == 0x871948) {
    DAT_101506c8 = (code *)0x6c9260;
  }
  else if (iVar1 == 0x871680) {
    DAT_101506c8 = (code *)0x6c7050;
  }
  else if (iVar1 == 0x871528) {
    DAT_101506c8 = (code *)0x6bfa30;
  }
  else if (iVar1 == 0x8717d8) {
    DAT_101506c8 = (code *)0x6c8250;
  }
  else if (iVar1 == 0x871ae8) {
    DAT_101506c8 = (code *)0x6cdcc0;
  }
  else if (iVar1 == 0x872370) {
    DAT_101506c8 = (code *)0x6f86a0;
  }
  else if (iVar1 == 0x871c28) {
    DAT_101506c8 = (code *)0x6ced20;
  }
  DAT_10151364 = DAT_00b7cd74;
  iVar7 = in_ECX[0x118];
  DAT_10150788 = in_ECX;
  DAT_1015090c = iVar1;
  if (iVar7 == 0) {
LAB_100a2ea1:
    iVar7 = game::Unk_100B3FD0(DAT_10150788);
    if (((iVar7 != 0) || (iVar7 = game::IsTrainModel(DAT_10150788), iVar7 != 0)) ||
       (iVar7 = game::IsNearPlayer(DAT_10150788), iVar7 != 0)) {
      piVar3 = DAT_10150788;
      if ((undefined4 *)DAT_10150788[5] != (undefined4 *)0x0) {
        puVar8 = (undefined4 *)DAT_10150788[5];
        puVar9 = &DAT_10150798;
        for (iVar7 = 0x10; iVar7 != 0; iVar7 = iVar7 + -1) {
          *puVar9 = *puVar8;
          puVar8 = puVar8 + 1;
          puVar9 = puVar9 + 1;
        }
        _DAT_1015096c = piVar3[0x11];
        _DAT_10150970 = piVar3[0x12];
        _DAT_10150974 = piVar3[0x13];
      }
      (*(code *)0x502280)();
      (*DAT_101506c8)();
    }
    return CONCAT44(in_EDX,iVar1);
  }
  if (((*(int *)(iVar7 + 0x598) != 0) || (iVar6 = game::FindPlayerPedGta(), iVar7 == iVar6)) ||
     (DAT_10151364 != '\0')) {
    if (((iVar7 != 0) && (*(int *)(iVar7 + 0x598) == 0)) &&
       (iVar7 = game::FindPlayerPedGta(), DAT_10150788[0x118] == iVar7)) {
      if ((*(byte *)(DAT_10150788 + 0x10a) & 0x10) == 0) {
        if (DAT_1015090c == 0x871680) {
          *(byte *)((int)DAT_10150788 + 0x36) = *(byte *)((int)DAT_10150788 + 0x36) | 0x20;
        }
        DAT_101513e0 = 1;
        SaveLocalPad();
        DAT_101507ec = game::GetPadState();
        *(undefined2 *)(DAT_101507ec + 0x1c) = 0;
        *(undefined2 *)(DAT_101507ec + 0x4c) = 0;
        *(undefined2 *)(DAT_101507ec + 0x20) = 0;
        *(undefined2 *)(DAT_101507ec + 0x50) = 0;
      }
      else {
        *(byte *)((int)DAT_10150788 + 0x36) = *(byte *)((int)DAT_10150788 + 0x36) & 0xdf;
      }
      (*(code *)0x502280)();
      (*DAT_101506c8)();
      if (DAT_101513e0 != 0) {
        DAT_101513e0 = 0;
        RestoreLocalPad();
      }
      return CONCAT44(in_EDX,iVar1);
    }
    goto LAB_100a2ea1;
  }
  DAT_1015136c = game::FindPedSlot(iVar7);
  SaveLocalPad();
  ApplyPlayerPad(DAT_1015136c);
  DAT_10150910 = *DAT_1011395c;
  uVar4 = game::GetPlayerCameraMode(DAT_1015136c);
  *DAT_1011395c = uVar4;
  DAT_10150480 = *DAT_10113964;
  bVar5 = game::GetPlayerCameraMode(DAT_1015136c);
  *DAT_10113964 = (ushort)bVar5;
  if (*DAT_10113964 == 4) {
    *DAT_10113964 = 0;
  }
  game::SaveLocalCameraAim();
  game::ApplyPlayerCameraAim(DAT_1015136c);
  if ((*(byte *)(DAT_10150788 + 0x10a) & 0x10) == 0) {
    if (DAT_1015090c == 0x871680) {
      *(byte *)((int)DAT_10150788 + 0x36) = *(byte *)((int)DAT_10150788 + 0x36) | 0x20;
    }
    DAT_101507ec = game::GetPadState();
    *(undefined2 *)(DAT_101507ec + 0x1c) = 0;
    *(undefined2 *)(DAT_101507ec + 0x4c) = 0;
    *(undefined2 *)(DAT_101507ec + 0x20) = 0;
    *(undefined2 *)(DAT_101507ec + 0x50) = 0;
  }
  else {
    *(byte *)((int)DAT_10150788 + 0x36) = *(byte *)((int)DAT_10150788 + 0x36) & 0xdf;
  }
  DAT_101509d8 = DAT_10150788[0x192];
  _DAT_10150784 = DAT_10150788[0x193];
  *DAT_10113960 = 0;
  *(undefined4 *)(DAT_10150788[0x118] + 0x598) = 4;
  DAT_101507f0 = *(undefined1 *)((int)DAT_10150788 + 0x36);
  *(undefined1 *)((int)DAT_10150788 + 0x36) = 0x1a;
  (*(code *)0x502280)();
  *(undefined1 *)((int)DAT_10150788 + 0x36) = DAT_101507f0;
  *(undefined4 *)(DAT_10150788[0x118] + 0x598) = 0;
  *DAT_10113960 = DAT_1015136c;
  piVar3 = DAT_10150788;
  if ((undefined4 *)DAT_10150788[5] != (undefined4 *)0x0) {
    puVar8 = (undefined4 *)DAT_10150788[5];
    puVar9 = &DAT_10150798;
    for (iVar7 = 0x10; iVar7 != 0; iVar7 = iVar7 + -1) {
      *puVar9 = *puVar8;
      puVar8 = puVar8 + 1;
      puVar9 = puVar9 + 1;
    }
    _DAT_1015096c = piVar3[0x11];
    _DAT_10150970 = piVar3[0x12];
    _DAT_10150974 = piVar3[0x13];
  }
  (*DAT_101506c8)();
  if (((DAT_10150788[5] == 0) || (iVar7 = game::IsNearPlayer(DAT_10150788), iVar7 != 0)) ||
     (iVar7 = game::IsTrainModel(DAT_10150788), iVar7 != 0)) {
    if ((DAT_10150788[5] != 0) &&
       (((DAT_101506c8 == (code *)0x6f1770 || (DAT_101506c8 == (code *)0x6c9260)) ||
        (DAT_101506c8 == (code *)0x6c7050)))) {
      *(undefined4 *)(DAT_10150788[5] + 0x38) = DAT_101507d0;
      goto LAB_100a2d08;
    }
  }
  else {
    *(undefined4 *)(DAT_10150788[5] + 0x38) = DAT_101507d0;
LAB_100a2d08:
    DAT_10150788[0x13] = _DAT_10150974;
  }
  if ((DAT_101506c8 == (code *)0x6bfa30) || (DAT_101506c8 == (code *)0x6b9250)) {
    DAT_10150788[0x192] = DAT_101509d8;
    DAT_10150788[0x193] = _DAT_10150784;
    if ((float)DAT_10150788[0x193] <= (float)DAT_10150788[0x192]) {
      if ((float)DAT_10150788[0x192] <= (float)DAT_10150788[0x193]) goto LAB_100a2daf;
      fVar2 = (float)DAT_10150788[0x192] -
              ((float)DAT_10150788[0x192] - (float)DAT_10150788[0x193]) * 0.5;
    }
    else {
      fVar2 = ((float)DAT_10150788[0x193] - (float)DAT_10150788[0x192]) * 0.5 +
              (float)DAT_10150788[0x192];
    }
    DAT_10150788[0x192] = (int)fVar2;
  }
LAB_100a2daf:
  *DAT_10113960 = 0;
  RestoreLocalPad();
  *DAT_1011395c = DAT_10150910;
  *DAT_10113964 = DAT_10150480;
  game::RestoreLocalCameraAim();
  return CONCAT44(in_EDX,iVar1);
}

/* ---- 100a2f30 gamehooks::Call5002C0Hook  size=105  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::Call5002C0Hook(int param_1)

{
  undefined4 in_ECX;
  
  DAT_101513e4 = param_1;
  DAT_101509dc = *(int *)(param_1 + 0x10);
  DAT_101513ec = *(undefined1 *)(DAT_101509dc + 0x36);
  DAT_101513e8 = in_ECX;
  if ((*(int *)(DAT_101509dc + 0x460) == 0) ||
     ((*(uint *)(*(int *)(DAT_101509dc + 0x460) + 0x46c) & 0x100) == 0)) {
    *(undefined1 *)(DAT_101509dc + 0x36) = 0x22;
  }
  else {
    *(undefined1 *)(DAT_101509dc + 0x36) = 2;
  }
  (*(code *)0x5002c0)(DAT_101513e4);
  *(undefined1 *)(DAT_101509dc + 0x36) = DAT_101513ec;
  return;
}

/* ---- 100a2fa0 gamehooks::CanEnterVehicle  size=326  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 gamehooks::CanEnterVehicle(void)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  
  if (g_pNetGame == 0) {
    return 1;
  }
  DAT_1015048c = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  DAT_101509d0 = *(CLocalPlayer **)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) + 0x2f3a);
  DAT_10150420 = CVehiclePool::FindIDFromGtaPtr(DAT_10150788);
  if ((((DAT_10150420 == 0xffff) || (1999 < DAT_10150420)) ||
      (*(int *)(DAT_1015048c + 0x3074 + (uint)DAT_10150420 * 4) == 0)) ||
     ((DAT_101506d4 = *(int *)(DAT_1015048c + 0x1134 + (uint)DAT_10150420 * 4),
      *(int *)(DAT_101506d4 + 0x60) != 0 ||
      (*(short *)(*(int *)(DAT_101506d4 + 0x4c) + 0x22) == 0x23a)))) {
    DAT_10150420 = DAT_10150420;
    return 0;
  }
  if (DAT_101509d0 != (CLocalPlayer *)0x0) {
    if ((DAT_101509d0->pPed != (void *)0x0) && (iVar2 = CPlayerPed::IsCuffed(), iVar2 != 0)) {
      return 0;
    }
    if (((DAT_101509d0 != (CLocalPlayer *)0x0) && (DAT_101509d0->pPed != (void *)0x0)) &&
       (iVar2 = CPlayerPed::IsCarrying(), iVar2 != 0)) {
      return 0;
    }
  }
  iVar2 = *(int *)(*(int *)(DAT_101506d4 + 0x4c) + 0x460);
  if (iVar2 != 0) {
    if (*(int *)(iVar2 + 0x598) != 0) {
      return 0;
    }
    uVar3 = CPlayerPool::FindRemotePlayerIDFromGtaPtr(iVar2);
    iVar2 = CPlayerPool::GetSlotState(uVar3);
    if ((iVar2 != 0) && (iVar2 = CPlayerPool::IsNPC(uVar3), iVar2 != 0)) {
      return 0;
    }
  }
  if ((DAT_101509d0->pPed != (void *)0x0) && (cVar1 = CPlayerPed::GetCurrentWeapon(), cVar1 == '.'))
  {
    CPlayerPed::SetArmedWeapon(0,0);
  }
  CLocalPlayer::SendEnterVehicleNotification(DAT_101509d0);
  return 1;
}

/* ---- 100a30f0 gamehooks::EnterVehicleHook  size=86  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::EnterVehicleHook(undefined4 param_1)

{
  int iVar1;
  int *in_ECX;
  undefined4 unaff_ESI;
  int unaff_retaddr;
  
  DAT_10150788 = param_1;
  DAT_1015137c = unaff_retaddr;
  if ((unaff_retaddr == 0x570a20) || (unaff_retaddr == 0x570a99)) {
    iVar1 = CanEnterVehicle();
    if (iVar1 == 0) {
      if ((undefined4 *)*in_ECX != (undefined4 *)0x0) {
        (**(code **)*in_ECX)(1);
      }
      (*(code *)0x570a9e)();
      return;
    }
  }
  (*(code *)0x6402f7)(unaff_ESI);
  return;
}

/* ---- 100a3150 gamehooks::ExitVehicleHook  size=401  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::ExitVehicleHook(int param_1)

{
  int iVar1;
  undefined4 extraout_EAX;
  uint uVar2;
  undefined4 in_ECX;
  int unaff_retaddr;
  float fVar3;
  float fVar4;
  undefined4 uVar5;
  
  DAT_10150788 = param_1;
  DAT_10113aa8 = 0xffffffff;
  DAT_10150408 = in_ECX;
  DAT_1015137c = unaff_retaddr;
  if ((DAT_10151360 == 0) && ((unaff_retaddr == 0x5704a1 || (unaff_retaddr == 0x5703fc)))) {
    if ((g_pNetGame != (CNetGame *)0x0) &&
       (iVar1 = game::FindPlayerPedGta(), *(int *)(iVar1 + 0x58c) == DAT_10150788)) {
      CNetGame::GetVehiclePool(g_pNetGame);
      DAT_1015048c = extraout_EAX;
      iVar1 = game::FindPlayerPedGta();
      uVar2 = CVehiclePool::FindIDFromGtaPtr(*(undefined4 *)(iVar1 + 0x58c));
      DAT_10150420 = (undefined2)uVar2;
      if ((uVar2 & 0xffff) != 0xffff) {
        DAT_10150720 = CVehiclePool::GetAt(uVar2);
        CNetGame::GetPlayerPool(g_pNetGame);
        DAT_101509d0 = (CLocalPlayer *)CPlayerPool::GetLocalPlayer();
        if ((DAT_10150720 != 0) && (DAT_101509d0 != (CLocalPlayer *)0x0)) {
          iVar1 = CVehicle::Unk_100B6BD0();
          if (iVar1 == 0) {
            CLocalPlayer::SendExitVehicleNotification(DAT_101509d0);
          }
          else {
            DAT_10113aa8 = 1;
            CEntity::GetMatrix(&DAT_101509e8);
            fVar4 = _DAT_10150a1c + 2.5;
            fVar3 = _DAT_10150a18 + 2.5;
            uVar5 = DAT_10150a20;
            CLocalPlayer::GetPlayerPed(fVar3,fVar4,DAT_10150a20);
            CPlayerPed::Unk_100ABCE0(fVar3,fVar4,uVar5);
          }
        }
      }
    }
  }
  else {
    DAT_10151360 = 0;
  }
  (*(code *)0x63b8c7)(DAT_10113aa8);
  return;
}

/* ---- 100a32f0 gamehooks::Hook421440  size=22  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

longlong gamehooks::Hook421440(void)

{
  uint in_EDX;
  longlong lVar1;
  
  if (_DAT_10151388 == 0) {
    return (ulonglong)in_EDX << 0x20;
  }
  lVar1 = (*(code *)0x421446)();
  return lVar1;
}

/* ---- 100a3310 gamehooks::PlayerColorHook  size=21  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::PlayerColorHook(undefined4 param_1)

{
  DAT_10151380 = param_1;
  game::GetPlayerColor(param_1);
  return;
}

/* ---- 100a3330 gamehooks::Hook438580  size=25  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::Hook438580(void)

{
  undefined4 in_EAX;
  
  DAT_0096918c = 1;
  _DAT_10151384 = in_EAX;
  (*(code *)0x438581)();
  return;
}

/* ---- 100a3350 gamehooks::HookLoadFloat396C  size=19  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::HookLoadFloat396C(void)

{
                    /* WARNING: Could not recover jumptable at 0x100a3361. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*_DAT_10151354)();
  return;
}

/* ---- 100a3370 gamehooks::QuitAfterDelay  size=61  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::QuitAfterDelay(void)

{
  DWORD DVar1;
  
  DVar1 = GetTickCount();
  DAT_10150474 = DVar1 + 2000;
  game::QuitGame();
  DVar1 = GetTickCount();
  if (DVar1 < DAT_10150474) {
    do {
      Sleep(100);
      DVar1 = GetTickCount();
    } while (DVar1 < DAT_10150474);
  }
                    /* WARNING: Subroutine does not return */
  ExitProcess(0);
}

/* ---- 100a33b0 game::FindPlayerIdByGtaEntity  size=147  callers=2  [reversed] ----
 */
/* samp-re: reversed */

uint game::FindPlayerIdByGtaEntity(int param_1)

{
  int *piVar1;
  short sVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  
  if (param_1 == 0) {
    return 0xffff;
  }
  piVar1 = *(int **)(*(int *)(g_pNetGame + 0x3de) + 8);
  uVar3 = CPlayerPool::FindRemotePlayerIDFromGtaPtr(param_1);
  if (((short)uVar3 == -1) && (sVar2 = CVehiclePool::FindIDFromGtaPtr(param_1), sVar2 != -1)) {
    uVar5 = 0;
    if (-1 < *piVar1) {
      do {
        if (((ushort)uVar5 < 0x3ec) && (piVar1[(uVar5 & 0xffff) + 0x3ed] != 0)) {
          if ((int *)piVar1[(uVar5 & 0xffff) + 1] == (int *)0x0) {
            iVar4 = 0;
          }
          else {
            iVar4 = *(int *)piVar1[(uVar5 & 0xffff) + 1];
          }
          uVar3 = uVar5;
          if (*(short *)(iVar4 + 10) == sVar2) break;
        }
        uVar5 = uVar5 + 1;
        if (*piVar1 < (int)uVar5) {
          return 0xffff;
        }
      } while( true );
    }
  }
  return uVar3 & 0xffff;
}

/* ---- 100a3450 gamehooks::ActorIdFromGtaPed  size=35  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 gamehooks::ActorIdFromGtaPed(int param_1)

{
  undefined4 uVar1;
  
  if (param_1 == 0) {
    return 0xffff;
  }
  uVar1 = CActorPool::FindIDFromGtaPtr(param_1);
  return uVar1;
}

/* ---- 100a3480 gamehooks::OnPedDamage  size=369  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 gamehooks::OnPedDamage(int *param_1,int *param_2)

{
  char cVar1;
  int *piVar2;
  bool bVar3;
  short sVar4;
  int *piVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  
  piVar5 = (int *)game::FindPlayerPedGta();
  bVar3 = false;
  if (g_pNetGame == 0) {
    return 0;
  }
  piVar2 = (int *)*param_1;
  if (((piVar2 != piVar5) && (param_2 != (int *)0x0)) && (*param_2 == 0x86c0a8)) {
    return 1;
  }
  if (param_2 == piVar5) {
    bVar3 = true;
  }
  else if (piVar2 != piVar5) {
    return 0;
  }
  iVar7 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
  if (bVar3) {
    iVar8 = *(int *)(*(int *)(iVar7 + 0x2f3a) + 0x2da);
    if (iVar8 != 0) {
      if (*(int **)(iVar8 + 0x40) == piVar2) {
        return 1;
      }
      if (param_1[3] == 0x36) {
        return 1;
      }
    }
    uVar6 = game::FindPlayerIdByGtaEntity(piVar2);
    CLocalPlayer::SendTakeDamage(*(CLocalPlayer **)(iVar7 + 0x2f3a));
  }
  else {
    uVar6 = game::FindPlayerIdByGtaEntity(param_2);
    if ((short)uVar6 == -1) {
      sVar4 = ActorIdFromGtaPed(param_2);
      if (sVar4 != -1) {
        CLocalPlayer::SendGiveActorDamage(*(CLocalPlayer **)(iVar7 + 0x2f3a));
        return 1;
      }
    }
    else {
      CLocalPlayer::SendGiveDamage(*(CLocalPlayer **)(iVar7 + 0x2f3a));
      iVar8 = CPlayerPool::GetAt(uVar6);
      if (*(int *)(iVar8 + 0x10c) != 0) {
        return 1;
      }
    }
  }
  if (((*(char *)(*(int *)(g_pNetGame + 0x3d5) + 0x22) != '\0') &&
      (cVar1 = *(char *)(*(int *)(iVar7 + 0x2f3a) + 0x10c), cVar1 != -1)) &&
     (((short)uVar6 != -1 && (iVar7 = CPlayerPool::GetAt(uVar6), *(char *)(iVar7 + 0x109) == cVar1))
     )) {
    return 1;
  }
  return 0;
}

/* ---- 100a3600 gamehooks::PedDamageHook  size=65  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined8 gamehooks::PedDamageHook(int param_1)

{
  void *pvVar1;
  int iVar2;
  int in_ECX;
  undefined4 in_EDX;
  undefined8 uVar3;
  
  pvVar1 = ExceptionList;
  if ((in_ECX != 0) && (DAT_101513f0 = in_ECX, param_1 != 0)) {
    DAT_101513f4 = param_1;
    iVar2 = OnPedDamage(in_ECX,param_1);
    if (iVar2 != 0) {
      return CONCAT44(in_EDX,pvVar1);
    }
  }
  uVar3 = (*(code *)0x4b5ac6)();
  return uVar3;
}

/* ---- 100a3650 gamehooks::SkipCall73ACE2  size=1  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::SkipCall73ACE2(void)

{
  return;
}

/* ---- 100a3660 gamehooks::Hook73C260  size=46  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::Hook73C260(undefined4 param_1,int param_2)

{
  int iVar1;
  
  DAT_10151368 = param_2;
  iVar1 = game::FindPlayerPedGta();
  if (DAT_10151368 == iVar1) {
    DAT_00c8a7c0 = 1;
    DAT_00c8a7c1 = 1;
  }
  (*(code *)0x73c260)();
  return;
}

/* ---- 100a3690 gamehooks::SetUnitSign5A4  size=23  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::SetUnitSign5A4(void)

{
  int unaff_ESI;
  
  *(uint *)(unaff_ESI + 0x5a4) = *(uint *)(unaff_ESI + 0x5a4) & 0x80000000 | 0x3f800000;
  return;
}

/* ---- 100a36b0 gamehooks::Hook4D41C0  size=18  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::Hook4D41C0(int param_1)

{
  if (param_1 != 0) {
    (*(code *)0x4d41c5)();
    return;
  }
  return;
}

/* ---- 100a36d0 gamehooks::Hook746920  size=19  callers=0  [reversed] ----
 */
/* samp-re: reversed */

int gamehooks::Hook746920(void)

{
  if (iRam00c17054 != 0) {
    return iRam00c17054;
  }
  return 0;
}

/* ---- 100a36f0 gamehooks::Hook4C3870  size=43  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::Hook4C3870(int *param_1)

{
  undefined4 in_ECX;
  
  DAT_101506b0 = param_1;
  _DAT_10150a44 = in_ECX;
  _DAT_10150444 = (**(code **)(*param_1 + 4))(param_1);
  (*(code *)0x4c3876)();
  return;
}

/* ---- 100a3720 gamehooks::NoFogCall5E7680  size=45  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined8 gamehooks::NoFogCall5E7680(void)

{
  undefined4 extraout_ECX;
  undefined4 unaff_EBX;
  undefined4 unaff_EBP;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined8 uVar1;
  undefined4 uVar2;
  
  game::SetFogEnabled(0);
  uVar1 = (*(code *)0x5e7680)();
  uVar2 = (undefined4)((ulonglong)uVar1 >> 0x20);
  game::SetFogEnabled(DAT_1026e924 != 0,unaff_EDI,unaff_ESI,unaff_EBP,&stack0x00000000,unaff_EBX,
                      uVar2,extraout_ECX);
  return CONCAT44(uVar2,(int)uVar1);
}

/* ---- 100a3750 gamehooks::PedSayHook  size=153  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::PedSayHook
               (int param_1,undefined4 param_2,float param_3,undefined4 param_4,undefined4 param_5,
               undefined4 param_6)

{
  _DAT_10150780 = param_1;
  _DAT_101511f8 = param_2;
  _DAT_1015095c = param_3;
  _DAT_101511f4 = param_4;
  _DAT_101503fc = param_5;
  _DAT_101507e0 = param_6;
  if ((param_1 != 0x2d) && (g_pChat != 0)) {
    CChat::AddInfoMessage
              (g_pChat,"CPed::Say(%u,%u,%f,%u,%u,%u)",param_1,param_2,(double)param_3,param_4,
               param_5,param_6);
  }
  (*(code *)0x5effe7)();
  return;
}

/* ---- 100a37f0 gamehooks::DrawGangZonesHook  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined8 gamehooks::DrawGangZonesHook(void)

{
  undefined4 in_EAX;
  undefined4 in_EDX;
  
  if ((g_pNetGame != 0) && (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0x18) != 0)) {
    CGangZonePool::Draw();
  }
  return CONCAT44(in_EDX,in_EAX);
}

/* ---- 100a3810 gamehooks::Store4D4Hook  size=32  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined8 gamehooks::Store4D4Hook(void)

{
  undefined4 in_EAX;
  undefined4 in_EDX;
  int unaff_ESI;
  
  if ((g_pNetGame != 0) && (**(char **)(g_pNetGame + 0x3d5) != '\0')) {
    *(undefined4 *)(unaff_ESI + 0x4d4) = in_EAX;
  }
  return CONCAT44(in_EDX,in_EAX);
}

/* ---- 100a3830 gamehooks::PickupHook  size=62  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined8 gamehooks::PickupHook(void)

{
  undefined4 in_EAX;
  undefined4 in_EDX;
  int unaff_ESI;
  
  DAT_101506b0 = unaff_ESI;
  if ((g_pNetGame != 0) && (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0x10) != 0)) {
    CPickupPool::PickedUp(unaff_ESI - 0x9788c0U >> 5);
  }
  return CONCAT44(in_EDX,CONCAT31((int3)((uint)in_EAX >> 8),*(undefined1 *)(unaff_ESI + 0x1c)));
}

/* ---- 100a3870 gamehooks::Hook738F30  size=59  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined8 gamehooks::Hook738F30(void)

{
  undefined4 in_EAX;
  undefined4 in_EDX;
  undefined3 uVar2;
  undefined4 uVar1;
  int unaff_EBX;
  undefined4 unaff_ESI;
  
  uVar2 = (undefined3)((uint)in_EDX >> 8);
  DAT_101513f8 = unaff_ESI;
  DAT_101513fc = unaff_EBX;
  if (*(int *)(unaff_EBX + 4) == 0) {
    (*(code *)0x739a40)();
    uVar1 = CONCAT31(uVar2,0xff);
  }
  else {
    uVar1 = CONCAT31(uVar2,*(undefined1 *)(*(int *)(unaff_EBX + 4) + 0x36));
  }
  return CONCAT44(uVar1,in_EAX);
}

/* ---- 100a38b0 gamehooks::Hook7388B0  size=34  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::Hook7388B0(void)

{
  int unaff_ESI;
  int unaff_retaddr;
  
  if ((*(int *)(unaff_ESI + -0x20) == 0x27) && (*(int *)(unaff_ESI + -0x1c) == unaff_retaddr)) {
    (*(code *)0x738880)();
    return;
  }
  (*(code *)0x7388db)();
  return;
}

/* ---- 100a38e0 gamehooks::Hook63A040  size=27  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::Hook63A040(void)

{
  int in_ECX;
  
  if (in_ECX != 0) {
    (*(code *)0x63a047)();
    return;
  }
  (*(code *)0x63a04d)();
  return;
}

/* ---- 100a3900 gamehooks::Hook47EAB0  size=25  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::Hook47EAB0(void)

{
  int in_EAX;
  
  if (in_EAX != 0) {
                    /* WARNING: Could not recover jumptable at 0x100a3910. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)CONCAT31(0x47ea,DAT_00a43c7c))();
    return;
  }
  (*(code *)0x47eaca)();
  return;
}

/* ---- 100a3920 gamehooks::GxtLookupHook  size=170  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined8 gamehooks::GxtLookupHook(char *param_1)

{
  int extraout_EAX;
  undefined4 in_EDX;
  char *pcVar1;
  undefined8 uVar2;
  
  DAT_10151378 = param_1;
  DAT_10150484 = 0;
  if ((((g_pNetGame != (CNetGame *)0x0) && (*param_1 == 'S')) && (param_1[1] == 'A')) &&
     ((param_1[2] == 'M' && (param_1[3] == 'P')))) {
    CNetGame::GetMenuPool(g_pNetGame);
    if (extraout_EAX != 0) {
      pcVar1 = DAT_10151378 + 4;
      CNetGame::GetMenuPool(g_pNetGame);
      DAT_10150484 = CMenuPool::GetTextPointer(pcVar1);
    }
  }
  if (DAT_10150484 != 0) {
    return CONCAT44(in_EDX,DAT_10150484);
  }
  uVar2 = (*(code *)0x6a0059)();
  return uVar2;
}

/* ---- 100a39d0 gamehooks::RandHook  size=14  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::RandHook(void)

{
  undefined4 unaff_retaddr;
  
  _DAT_101509e4 = unaff_retaddr;
  OrigRand();
  return;
}

/* ---- 100a39e0 gamehooks::Hook54DFB0  size=24  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::Hook54DFB0(void)

{
  int in_ECX;
  
  if (in_ECX == 0) {
    return;
  }
  if (*(int *)(in_ECX + 0x1c) < 0) {
    return;
  }
  (*(code *)0x54dfb0)();
  return;
}

/* ---- 100a3a00 gamehooks::Hook4C8840  size=69  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::Hook4C8840(undefined4 param_1,undefined4 param_2)

{
  _DAT_10150968 = param_1;
  _DAT_10151208 = param_2;
  game::UnprotectMemory(&DAT_006d64f0,1);
  DAT_006d64f0 = 0xc3;
  (*(code *)0x811c80)(_DAT_10150968,0);
  (*(code *)0x4c8848)();
  return;
}

/* ---- 100a3a50 gamehooks::GetBuffer150A50  size=6  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 * gamehooks::GetBuffer150A50(void)

{
  return &DAT_10150a50;
}

/* ---- 100a3a60 gamehooks::SetString113950  size=34  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::SetString113950(char *param_1)

{
  char cVar1;
  int iVar2;
  
  _DAT_10113950 = 0;
  _DAT_10113954 = 0;
  iVar2 = (int)&DAT_10113950 - (int)param_1;
  do {
    cVar1 = *param_1;
    param_1[iVar2] = cVar1;
    param_1 = param_1 + 1;
  } while (cVar1 != '\0');
  return;
}

/* ---- 100a3a90 gamehooks::GetString113950  size=33  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 gamehooks::GetString113950(undefined4 *param_1)

{
  *param_1 = 0;
  param_1[1] = 0;
  *param_1 = _DAT_10113950;
  param_1[1] = _DAT_10113954;
  return 1;
}

/* ---- 100a3ac0 gamehooks::AddAnimationHook  size=170  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::AddAnimationHook(int param_1,int param_2,int param_3)

{
  undefined4 unaff_retaddr;
  
  DAT_1015043c = param_1;
  DAT_10151400 = param_2;
  DAT_10151404 = param_3;
  DAT_1015137c = unaff_retaddr;
  DAT_10150a48 = game::FindPlayerPedGta();
  if (DAT_10150a48 == 0) {
    DAT_10150a40 = 0;
  }
  else {
    DAT_10150a40 = *(int *)(DAT_10150a48 + 0x18);
  }
  if ((DAT_1015043c == DAT_10150a40) && ((DAT_10151400 != 0 || (DAT_10151404 != 0xa0)))) {
    _DAT_101513a4 = 1;
    DAT_101513a8 = DAT_10151400;
    DAT_101513ac = DAT_10151404;
  }
                    /* WARNING: Could not recover jumptable at 0x100a3b64. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*_DAT_10113aac)();
  return;
}

/* ---- 100a3b70 gamehooks::BlendAnimationHook  size=188  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::BlendAnimationHook(int param_1,int param_2,int param_3,undefined4 param_4)

{
  undefined4 unaff_retaddr;
  
  DAT_1015043c = param_1;
  DAT_10151400 = param_2;
  DAT_10151404 = param_3;
  DAT_10151408 = param_4;
  DAT_1015137c = unaff_retaddr;
  DAT_10150a48 = game::FindPlayerPedGta();
  if (DAT_10150a48 == 0) {
    DAT_10150a40 = 0;
  }
  else {
    DAT_10150a40 = *(int *)(DAT_10150a48 + 0x18);
  }
  if ((DAT_1015043c == DAT_10150a40) && ((DAT_10151400 != 0 || (DAT_10151404 != 0xa0)))) {
    _DAT_101513a4 = 2;
    DAT_101513a8 = DAT_10151400;
    DAT_101513ac = DAT_10151404;
    _DAT_101513b0 = DAT_10151408;
  }
                    /* WARNING: Could not recover jumptable at 0x100a3c26. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*_DAT_10113ab0)();
  return;
}

/* ---- 100a3c30 gamehooks::BlendAnimation2Hook  size=109  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::BlendAnimation2Hook
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 unaff_retaddr;
  
  DAT_1015043c = param_1;
  _DAT_101509d4 = param_2;
  DAT_10151404 = param_3;
  DAT_10151408 = param_4;
  DAT_1015137c = unaff_retaddr;
  DAT_10150a48 = game::FindPlayerPedGta();
  if (DAT_10150a48 == 0) {
    DAT_10150a40 = 0;
  }
  else {
    DAT_10150a40 = *(undefined4 *)(DAT_10150a48 + 0x18);
  }
                    /* WARNING: Could not recover jumptable at 0x100a3c97. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*_DAT_10113ab4)(0xffffffff);
  return;
}

/* ---- 100a3ca0 gamehooks::AnimIdHook  size=92  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::AnimIdHook
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  DAT_1015043c = param_1;
  _DAT_10151410 = param_2;
  DAT_10151400 = param_3;
  DAT_10151404 = param_4;
  _DAT_10151414 = game::Unk_100B3BA0(param_3,param_4);
  _DAT_10113abc = game::FindAnimByValue(_DAT_10151414);
                    /* WARNING: Could not recover jumptable at 0x100a3cf6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*_DAT_10113ab8)();
  return;
}

/* ---- 100a3d00 gamehooks::Hook4C95C0  size=17  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::Hook4C95C0(void)

{
  undefined4 unaff_retaddr;
  
  _DAT_10150770 = unaff_retaddr;
  (*(code *)0x4c95c0)();
  return;
}

/* ---- 100a3d20 gamehooks::KeepSampRasterHook  size=63  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined8 gamehooks::KeepSampRasterHook(int param_1)

{
  undefined4 in_EDX;
  undefined8 uVar1;
  
  DAT_10151420 = param_1;
  if (((DAT_10113ac0 != 0) && (DAT_10151418 != 0)) && (param_1 == DAT_10151418)) {
    return CONCAT44(in_EDX,1);
  }
                    /* WARNING: Could not recover jumptable at 0x100a3d5d. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  uVar1 = (*DAT_10151424)();
  return uVar1;
}

/* ---- 100a3d60 game::GetRenderedMaterialTexture  size=40  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::GetRenderedMaterialTexture(void)

{
  if (DAT_10151418 != 0) {
    DAT_1015141c = *(undefined4 *)(DAT_10151418 + 0x34);
    return *(undefined4 *)(DAT_10151418 + 0x34);
  }
  return 0;
}

/* ---- 100a3d90 gamehooks::DestroySampRaster  size=62  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::DestroySampRaster(void)

{
  undefined4 local_8;
  
  local_8 = (code *)0x7fb060;
  if (DAT_1026e870 == 1) {
    local_8 = (code *)0x7fb020;
  }
  if (DAT_10151418 != 0) {
    (*local_8)(DAT_10151418);
  }
  DAT_10151418 = 0;
  return;
}

/* ---- 100a3dd0 gamehooks::CreateSampRaster  size=50  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::CreateSampRaster(void)

{
  if (DAT_1026e870 == 1) {
    DAT_10113ac4 = (code *)0x7fb230;
  }
  DAT_10151418 = (*DAT_10113ac4)(0x40,0x10,0x20,0x604);
  return;
}

/* ---- 100a3e10 gamehooks::GetSampRaster  size=62  callers=0  [reversed] ----
 */
/* samp-re: reversed */

int gamehooks::GetSampRaster(void)

{
  if (DAT_10151418 == 0) {
    if (DAT_1026e870 == 1) {
      DAT_10113ac4 = (code *)0x7fb230;
    }
    DAT_10151418 = (*DAT_10113ac4)(0x40,0x10,0x20,0x604);
  }
  return DAT_10151418;
}

/* ---- 100a3e50 gamehooks::StoreEsi1428  size=7  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::StoreEsi1428(void)

{
  undefined4 unaff_ESI;
  
  DAT_10151428 = unaff_ESI;
  return;
}

/* ---- 100a3e60 gamehooks::EntityRenderHook  size=250  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined8 gamehooks::EntityRenderHook(void)

{
  int in_ECX;
  undefined4 extraout_ECX;
  undefined4 unaff_EBX;
  undefined4 unaff_EBP;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined8 uVar1;
  undefined4 unaff_retaddr;
  undefined4 uVar2;
  undefined4 uVar3;
  
  if (in_ECX != 0) {
    DAT_1015143c = *(undefined2 *)(in_ECX + 0x22);
  }
  DAT_10151430 = 0;
  DAT_1015142c = in_ECX;
  _DAT_10151438 = unaff_retaddr;
  if ((((g_pNetGame != 0) && (in_ECX != 0)) && ((*(uint *)(in_ECX + 0x1c) & 0x80000000) != 0)) &&
     ((DAT_10151430 = CObjectPool::GetObjectFromGtaPtr(in_ECX), DAT_10151430 != 0 ||
      ((_DAT_10151434 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8), _DAT_10151434 != 0 &&
       (DAT_10151430 = CPlayerPool::FindAttachedObject(DAT_1015142c), DAT_10151430 != 0)))))) {
    CObject::PreRender();
  }
  if (((DAT_1014fcfc != 0) && (DAT_1015142c != 0)) &&
     (((*(uint *)(DAT_1015142c + 0x1c) & 0x80000000) != 0 &&
      (DAT_10151430 = CObjectPool::GetObjectFromGtaPtr(DAT_1015142c), DAT_10151430 != 0)))) {
    CObject::PreRender();
  }
  uVar1 = (*(code *)0x59f180)();
  uVar2 = (undefined4)((ulonglong)uVar1 >> 0x20);
  uVar3 = extraout_ECX;
  if ((g_pNetGame != 0) && (DAT_10151430 != 0)) {
    CObject::PostRender(unaff_EDI,unaff_ESI,unaff_EBP,&stack0x00000000,unaff_EBX,uVar2,extraout_ECX)
    ;
  }
  if ((DAT_1014fcfc != 0) && (DAT_10151430 != 0)) {
    CObject::PostRender(unaff_EDI,unaff_ESI,unaff_EBP,register0x00000010,unaff_EBX,uVar2,uVar3);
  }
  return CONCAT44(uVar2,(int)uVar1);
}

/* ---- 100a3f60 gamehooks::CuffedBlockHook  size=124  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined8
gamehooks::CuffedBlockHook
          (int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5)

{
  int iVar1;
  undefined4 in_EDX;
  undefined8 uVar2;
  undefined4 unaff_retaddr;
  
  _DAT_1015144c = param_1;
  _DAT_10150a30 = param_2;
  _DAT_1015047c = param_3;
  _DAT_10150490 = param_4;
  _DAT_1015120c = param_5;
  _DAT_10150960 = unaff_retaddr;
  iVar1 = game::FindPlayerPedGta();
  if ((_DAT_1015144c == iVar1) && (g_pNetGame != (CNetGame *)0x0)) {
    CNetGame::GetPlayerPool(g_pNetGame);
    CPlayerPool::GetLocalPlayer();
    CLocalPlayer::GetPlayerPed();
    iVar1 = CPlayerPed::IsCuffed();
    if (iVar1 != 0) {
      return CONCAT44(in_EDX,param_5);
    }
  }
  uVar2 = (*(code *)0x6a6ae0)();
  return uVar2;
}

/* ---- 100a3fe0 gamehooks::VehicleLightsHook  size=189  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::VehicleLightsHook(void)

{
  undefined4 extraout_EAX;
  int iVar1;
  undefined2 extraout_var;
  int unaff_ESI;
  
  _DAT_10151450 = unaff_ESI;
  if (g_pNetGame != (CNetGame *)0x0) {
    CNetGame::GetVehiclePool(g_pNetGame);
    _DAT_10151454 = extraout_EAX;
    _DAT_10113acc = CVehiclePool::FindIDFromGtaPtr(_DAT_10151450);
    if (_DAT_10113acc != -1) {
      _DAT_10151458 = CVehiclePool::GetAt(CONCAT22(extraout_var,_DAT_10113acc));
      if (_DAT_10151458 != 0) {
        iVar1 = CVehicle::GetLightsState();
        if (iVar1 == 0) {
          *(byte *)(_DAT_10151450 + 0x428) = *(byte *)(_DAT_10151450 + 0x428) & 0xbf;
        }
        else {
          *(byte *)(_DAT_10151450 + 0x428) = *(byte *)(_DAT_10151450 + 0x428) | 0x40;
        }
      }
    }
  }
  (*(code *)0x6d55c0)();
  return;
}

/* ---- 100a40a0 gamehooks::CameraProcessHook  size=368  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined8
gamehooks::CameraProcessHook
          (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int in_ECX;
  undefined4 unaff_ESI;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 unaff_retaddr;
  undefined4 uVar4;
  
  _DAT_10151210 = param_1;
  _DAT_10150404 = param_2;
  _DAT_101507e4 = param_3;
  _DAT_101511f0 = param_4;
  _DAT_101506c4 = in_ECX;
  _DAT_10151214 = unaff_retaddr;
  (*(code *)0x521500)(param_1,param_2,param_3,param_4);
  uVar4 = 0x10150730;
  CGame::FindPlayerPed(0x10150730);
  CPlayerPed::Unk_100AE650(uVar4);
  CGame::FindPlayerPed();
  iVar1 = CPlayerPed::Unk_100AB5E0();
  if (iVar1 != 0) {
    CGame::FindPlayerPed();
    _DAT_10151238 = CPlayerPed::GetGtaVehicle();
    if (_DAT_10151238 != 0) {
      puVar2 = *(undefined4 **)(_DAT_10151238 + 0x14);
      puVar3 = (undefined4 *)&DAT_10150990;
      for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
        *puVar3 = *puVar2;
        puVar2 = puVar2 + 1;
        puVar3 = puVar3 + 1;
      }
      game::RotateMatrixAxis(&DAT_10150990,2,0x42b40000);
      game::RotateMatrixAxis(&DAT_10150990,0,0x42b40000);
      _DAT_10150a2c = (undefined4 *)game::GetLocalCameraAim();
      *_DAT_10150a2c = _DAT_10150990;
      _DAT_10150a2c[1] = _DAT_10150994;
      _DAT_10150a2c[2] = _DAT_10150998;
      _DAT_10150a2c[9] = _DAT_101509a0;
      _DAT_10150a2c[10] = _DAT_101509a4;
      _DAT_10150a2c[0xb] = _DAT_101509a8;
    }
  }
  *(undefined4 *)(_DAT_101506c4 + 0x19c) = _DAT_10150760;
  *(undefined4 *)(_DAT_101506c4 + 0x1a0) = _DAT_10150764;
  *(undefined4 *)(_DAT_101506c4 + 0x1a4) = _DAT_10150768;
  return CONCAT44(unaff_ESI,&stack0x00000000);
}

/* ---- 100a4210 gamehooks::Hook40C6B0  size=36  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::Hook40C6B0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  _DAT_10150964 = param_1;
  _DAT_10151348 = param_2;
  _DAT_101511fc = param_3;
  (*(code *)0x40c6b0)();
  return;
}

/* ---- 100a4240 gamehooks::AfterWorldProcessHook  size=184  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined8 gamehooks::AfterWorldProcessHook(void)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined8 uVar4;
  
  uVar4 = (*(code *)0x5647f0)();
  if (g_pNetGame != 0) {
    if (*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) != 0) {
      CLocalPlayer::UpdateSurfing();
    }
    if ((g_pNetGame != 0) && (*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) != 0)) {
      DAT_1015145c = 0;
      iVar3 = g_pNetGame;
      do {
        if ((ushort)DAT_1015145c < 0x3ec) {
          iVar1 = *(int *)(*(int *)(iVar3 + 0x3de) + 8);
          if (*(int *)(iVar1 + 0xfb4 + (DAT_1015145c & 0xffff) * 4) != 0) {
            puVar2 = *(undefined4 **)(iVar1 + 4 + (DAT_1015145c & 0xffff) * 4);
            if (puVar2 == (undefined4 *)0x0) {
              _DAT_101506ac = (int *)0x0;
            }
            else {
              _DAT_101506ac = (int *)*puVar2;
            }
            if (((_DAT_101506ac != (int *)0x0) && (*_DAT_101506ac != 0)) &&
               (*(char *)((int)_DAT_101506ac + 0x10a) != '\0')) {
              CRemotePlayer::UpdateSurfing();
              iVar3 = g_pNetGame;
            }
          }
        }
        DAT_1015145c = DAT_1015145c + 1;
      } while (DAT_1015145c != 0x3ec);
    }
  }
  return uVar4;
}

/* ---- 100a4300 gamehooks::PassengerHook  size=82  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined * gamehooks::PassengerHook(void)

{
  int iVar1;
  undefined *puVar2;
  
  if (g_pGame != 0) {
    iVar1 = CGame::FindPlayerPed();
    if (iVar1 != 0) {
      CGame::FindPlayerPed();
      iVar1 = CPlayerPed::Unk_100AB5E0();
      if (iVar1 != 0) {
        CGame::FindPlayerPed();
        iVar1 = CPlayerPed::IsAPassenger();
        if (iVar1 != 0) {
          return &DAT_10151460;
        }
      }
    }
  }
  puVar2 = (undefined *)(*(code *)0x56e090)();
  return puVar2;
}

/* ---- 100a4360 gamehooks::RemoveBuildingHook  size=126  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::RemoveBuildingHook(undefined4 *param_1,undefined4 param_2)

{
  int iVar1;
  
  DAT_1015146c = param_1;
  _DAT_10151470 = param_2;
  if (param_1 != (undefined4 *)0x0) {
    iVar1 = game::IsBuildingRemoved(param_1[7],*param_1,param_1[1],param_1[2]);
    if (iVar1 != 0) {
      DAT_1015146c[7] = 0x4b64;
    }
  }
  if (DAT_10151474 != 0) {
    DAT_1015146c[7] = 0x4b64;
  }
  (*(code *)0x538097)(0xffffffff);
  return;
}

/* ---- 100a43e0 gamehooks::Call533D30Hook  size=74  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined8 gamehooks::Call533D30Hook(void)

{
  undefined8 uVar1;
  undefined4 unaff_retaddr;
  
  _DAT_1015147c = unaff_retaddr;
  game::UnprotectMemory(&DAT_004096aa,3);
  _DAT_004096aa = 0x9090;
  DAT_004096ac = 0x90;
  uVar1 = (*(code *)0x533d30)();
  _DAT_004096aa = DAT_10113ad0;
  DAT_004096ac = DAT_10113ad2;
  return uVar1;
}

/* ---- 100a4430 gamehooks::Hook5A2BD0  size=23  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::Hook5A2BD0(void)

{
  undefined4 in_ECX;
  undefined4 unaff_retaddr;
  
  _DAT_1015147c = unaff_retaddr;
  _DAT_10151480 = in_ECX;
  (*(code *)0x5a2bd0)();
  return;
}

/* ---- 100a4450 gamehooks::SpecialModelHook  size=154  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined8 gamehooks::SpecialModelHook(void)

{
  int in_ECX;
  undefined8 uVar1;
  undefined4 unaff_retaddr;
  
  _DAT_1015147c = unaff_retaddr;
  DAT_10151484 = in_ECX;
  if ((((*(short *)(in_ECX + 0x22) != 0xe02) && (*(short *)(in_ECX + 0x22) != 0xe9f)) &&
      (*(short *)(in_ECX + 0x22) != 0x2314)) && (*(short *)(in_ECX + 0x22) != 0x2313)) {
    uVar1 = (*(code *)0x534030)();
    return uVar1;
  }
  game::UnprotectMemory(&DAT_0071791f,5);
  _DAT_0071791f = 0x90909090;
  DAT_00717923 = 0x90;
  uVar1 = (*(code *)0x534030)();
  _DAT_0071791f = DAT_10113ad4;
  DAT_00717923 = DAT_10113ad8;
  return uVar1;
}

/* ---- 100a44f0 gamehooks::Call717D30Hook  size=103  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined8 gamehooks::Call717D30Hook(void)

{
  undefined8 uVar1;
  
  game::UnprotectMemory(&DAT_00858ba4,4);
  game::UnprotectMemory(&DAT_00858f84,4);
  DAT_1015148c = _DAT_00858ba4;
  DAT_10151490 = _DAT_00858f84;
  _DAT_00858ba4 = 0x42200000;
  _DAT_00858f84 = 0x42480000;
  uVar1 = (*(code *)0x717d30)();
  _DAT_00858ba4 = DAT_1015148c;
  _DAT_00858f84 = DAT_10151490;
  return uVar1;
}

/* ---- 100a4560 gamehooks::SkipVehicleTaskHook  size=200  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined8 gamehooks::SkipVehicleTaskHook(void)

{
  undefined4 in_EAX;
  undefined4 extraout_EAX;
  int iVar1;
  int in_ECX;
  undefined2 extraout_var;
  undefined4 in_EDX;
  undefined8 uVar2;
  
  DAT_10150438 = in_ECX;
  if ((((g_pNetGame != (CNetGame *)0x0) && (DAT_10151494 == 0)) && (in_ECX != 0)) &&
     (0.0 < *(float *)(in_ECX + 0x4c0))) {
    CNetGame::GetVehiclePool(g_pNetGame);
    DAT_101506b4 = extraout_EAX;
    DAT_101506a8 = CVehiclePool::FindIDFromGtaPtr(*(undefined4 *)(DAT_10150438 + 0x4c4));
    if (DAT_101506a8 != -1) {
      DAT_10151498 = CVehiclePool::GetAt(CONCAT22(extraout_var,DAT_101506a8));
      if (DAT_10151498 != 0) {
        iVar1 = CVehicle::Unk_100B6B60();
        if ((iVar1 == 0) && (*(int *)(DAT_10151498 + 0x48) != 0)) {
          return CONCAT44(in_EDX,in_EAX);
        }
      }
    }
  }
  uVar2 = (*(code *)0x6a4400)();
  return uVar2;
}

/* ---- 100a4630 gamehooks::Call514970Hook  size=116  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined8
gamehooks::Call514970Hook
          (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
          undefined4 param_5,undefined4 param_6)

{
  undefined4 in_ECX;
  undefined8 uVar1;
  
  _DAT_10151218 = param_1;
  _DAT_10150958 = param_2;
  _DAT_1015072c = param_3;
  _DAT_10150a28 = param_4;
  _DAT_101506d0 = param_5;
  _DAT_101507dc = param_6;
  _DAT_101503f8 = in_ECX;
  uVar1 = (*(code *)0x514970)();
  return uVar1;
}

/* ---- 100a46b0 gamehooks::FireHook742300  size=91  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::FireHook742300(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  _DAT_1015149c = param_1;
  _DAT_1015041c = param_2;
  _DAT_101506cc = param_3;
  if (g_pGame != 0) {
    iVar1 = CGame::FindPlayerPed();
    if (iVar1 != 0) {
      uVar3 = 0x101506b8;
      uVar2 = 0x101508f8;
      CGame::FindPlayerPed(0x101508f8,0x101506b8);
      CPlayerPed::GetAimTarget(uVar2,uVar3);
    }
  }
  (*(code *)0x742300)();
  return;
}

/* ---- 100a4710 gamehooks::FireHook73FB10  size=131  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::FireHook73FB10
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
               undefined4 param_5,undefined4 param_6,undefined4 param_7)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  _DAT_1015149c = param_1;
  _DAT_1015041c = param_2;
  _DAT_101506cc = param_3;
  _DAT_1015078c = param_4;
  _DAT_10151204 = param_5;
  _DAT_10150724 = param_6;
  _DAT_10151220 = param_7;
  if (g_pGame != 0) {
    iVar1 = CGame::FindPlayerPed();
    if (iVar1 != 0) {
      uVar3 = 0x101506b8;
      uVar2 = 0x101508f8;
      CGame::FindPlayerPed(0x101508f8,0x101506b8);
      CPlayerPed::GetAimTarget(uVar2,uVar3);
    }
  }
  (*(code *)0x73fb10)();
  return;
}

/* ---- 100a47a0 gamehooks::FrameLimiterHook  size=31  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined8 gamehooks::FrameLimiterHook(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = (*(code *)0x5618d0)();
  if (g_pGame != 0) {
    CGame::ProcessFrameLimiter();
  }
  return CONCAT44(param_1,uVar1);
}

/* ---- 100a47c0 gamehooks::AttachedObjectHook  size=88  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined8 gamehooks::AttachedObjectHook(void)

{
  undefined4 in_ECX;
  undefined4 in_EDX;
  
  DAT_101514b0 = in_ECX;
  _DAT_101514b8 = (undefined1 *)register0x00000010;
  DAT_101514bc = (*(code *)0x546ff0)();
  if ((g_pNetGame != 0) && (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14) != 0)) {
    _DAT_101514b4 = CObjectPool::GetObjectFromGtaPtr(DAT_101514b0);
    if (_DAT_101514b4 != 0) {
      CObject::Unk_100A7590();
    }
  }
  return CONCAT44(in_EDX,DAT_101514bc);
}

/* ---- 100a4820 gamehooks::SkipInMenuHook  size=23  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::SkipInMenuHook(void)

{
  int iVar1;
  
  iVar1 = CGame::Unk_100A0210();
  if (iVar1 != 0) {
    return;
  }
  (*(code *)0x69efc0)();
  return;
}

/* ---- 100a4840 gamehooks::Jmp61E3F0  size=9  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::Jmp61E3F0(void)

{
  (*(code *)0x61e3f0)();
  return;
}

/* ---- 100a4850 gamehooks::Call554230Hook  size=293  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined8 gamehooks::Call554230Hook(int param_1,undefined4 param_2)

{
  undefined8 uVar1;
  
  if (param_1 != _DAT_101514c0) {
    uVar1 = (*(code *)0x554230)();
    return uVar1;
  }
  _DAT_101514c4 = param_1;
  _DAT_10151200 = param_2;
  _DAT_1015069c = uRam00b76870;
  _DAT_101506a0 = uRam00b76874;
  _DAT_101506a4 = uRam00b76878;
  uRam00b76870 = _DAT_10113adc;
  uRam00b76874 = _DAT_10113ae0;
  uRam00b76878 = _DAT_10113ae4;
  game::UnprotectMemory(0x5543c0,0x20);
  uRam005543c0 = 0x90909090;
  uRam005543c4 = 0x90909090;
  uRam005543c8 = 0x90909090;
  uRam005543cc = 0x90909090;
  uRam005543d0 = 0x90909090;
  uRam005543d4 = 0x9090;
  _DAT_005543dc = 0x9090;
  _DAT_101514c8 = (*(code *)0x554230)(_DAT_101514c4,_DAT_10151200);
  uRam00b76870 = _DAT_1015069c;
  uRam00b76874 = _DAT_101506a0;
  uRam00b76878 = _DAT_101506a4;
  uRam005543c0 = _DAT_10113ae8;
  uRam005543c4 = _DAT_10113aec;
  uRam005543c8 = _DAT_10113af0;
  uRam005543cc = _DAT_10113af4;
  uRam005543d0 = _DAT_10113af8;
  uRam005543d4 = _DAT_10113afc;
  _DAT_005543dc = _DAT_10113b00;
  return CONCAT44(param_2,_DAT_101514c8);
}

/* ---- 100a4980 gamehooks::RenderUnsortedHook  size=56  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::RenderUnsortedHook(void)

{
  (*(code *)0x553aa0)();
  if ((g_pNetGame != 0) &&
     (_DAT_101514cc = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14), _DAT_101514cc != 0)) {
    CObjectPool::RenderUnsorted();
  }
  if (DAT_1014fcfc != 0) {
    CObjectPool::RenderUnsorted();
  }
  return;
}

/* ---- 100a49c0 gamehooks::RenderSortedHook  size=56  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::RenderSortedHook(void)

{
  (*(code *)0x5531e0)();
  if ((g_pNetGame != 0) &&
     (_DAT_101514cc = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14), _DAT_101514cc != 0)) {
    CObjectPool::RenderSorted();
  }
  if (DAT_1014fcfc != 0) {
    CObjectPool::RenderSorted();
  }
  return;
}

/* ---- 100a4a00 gamehooks::SkipObjectHook  size=295  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined8 gamehooks::SkipObjectHook(int *param_1)

{
  undefined4 in_EAX;
  undefined4 in_EDX;
  undefined8 uVar1;
  
  DAT_101514d0 = param_1;
  if ((((g_pNetGame != (CNetGame *)0x0) && (param_1 != (int *)0x0)) && (*param_1 == 0x866f60)) &&
     ((param_1[7] & 0x80000000U) != 0)) {
    CNetGame::GetObjectPool(g_pNetGame);
    DAT_10151430 = CObjectPool::GetObjectFromGtaPtr(param_1);
    if ((DAT_10151430 != 0) &&
       (((*(int *)(DAT_10151430 + 0x118b) != 0 || (300.0 < *(float *)(DAT_10151430 + 0x54))) ||
        (*(char *)(DAT_10151430 + 0x1199) != '\0')))) {
      return CONCAT44(in_EDX,in_EAX);
    }
  }
  if (((DAT_1014fcfc != 0) && (DAT_101514d0 != (int *)0x0)) &&
     ((*DAT_101514d0 == 0x866f60 && ((DAT_101514d0[7] & 0x80000000U) != 0)))) {
    DAT_10151430 = CObjectPool::GetObjectFromGtaPtr(DAT_101514d0);
    if ((DAT_10151430 != 0) &&
       ((*(int *)(DAT_10151430 + 0x118b) != 0 || (300.0 < *(float *)(DAT_10151430 + 0x54))))) {
      return CONCAT44(in_EDX,in_EAX);
    }
  }
  uVar1 = (*(code *)0x5534b9)();
  return uVar1;
}

/* ---- 100a4b30 game::IsTeammateShootingMyVehicle  size=237  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 game::IsTeammateShootingMyVehicle(int param_1,undefined4 param_2)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  
  if ((g_pNetGame != 0) && (g_pGame != 0)) {
    iVar2 = CGame::FindPlayerPed();
    if (iVar2 != 0) {
      CGame::FindPlayerPed();
      iVar2 = CPlayerPed::Unk_100AB5E0();
      if (iVar2 != 0) {
        CGame::FindPlayerPed();
        iVar2 = CPlayerPed::IsAPassenger();
        if (iVar2 == 0) {
          CGame::FindPlayerPed();
          iVar2 = CPlayerPed::GetGtaVehicle();
          if (iVar2 == param_1) {
            uVar3 = FindPlayerIdByGtaEntity(param_2);
            _DAT_10113b04 = (short)uVar3;
            if (_DAT_10113b04 != -1) {
              _DAT_101514dc = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
              if (_DAT_101514dc != 0) {
                if ((*(char *)(*(int *)(g_pNetGame + 0x3d5) + 0x22) != '\0') &&
                   (cVar1 = *(char *)(*(int *)(_DAT_101514dc + 0x2f3a) + 0x10c), cVar1 != -1)) {
                  iVar2 = CPlayerPool::GetAt(uVar3);
                  if (*(char *)(iVar2 + 0x109) == cVar1) {
                    return 1;
                  }
                }
                return 0;
              }
            }
          }
        }
      }
    }
  }
  return 0;
}

/* ---- 100a4c20 gamehooks::VehicleDamageHook  size=108  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

longlong gamehooks::VehicleDamageHook(undefined4 param_1,undefined4 param_2)

{
  undefined4 in_ECX;
  uint in_EDX;
  longlong lVar1;
  undefined4 unaff_retaddr;
  
  DAT_101514e0 = param_1;
  DAT_101514e8 = param_2;
  DAT_101514e4 = in_ECX;
  _DAT_101514f0 = unaff_retaddr;
  DAT_101514ec = game::IsTeammateShootingMyVehicle();
  if (DAT_101514ec != 0) {
    return (ulonglong)in_EDX << 0x20;
  }
  if (DAT_1026e870 == 1) {
    lVar1 = (*(code *)0x404cdc)();
    return lVar1;
  }
  lVar1 = (*(code *)0x404ce3)();
  return lVar1;
}

/* ---- 100a4c90 gamehooks::LocalInContextHook  size=72  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined8 gamehooks::LocalInContextHook(int param_1)

{
  int iVar1;
  undefined4 in_ECX;
  undefined4 in_EDX;
  undefined8 uVar2;
  
  DAT_101514f8 = param_1;
  _DAT_101514f4 = in_ECX;
  if (g_pNetGame != 0) {
    iVar1 = game::FindPlayerPedGta();
    if ((DAT_101514f8 == iVar1) && (*DAT_10113960 != '\0')) {
      return CONCAT44(in_EDX,1);
    }
  }
  uVar2 = (*(code *)0x4b35a6)();
  return uVar2;
}

/* ---- 100a4ce0 gamehooks::Hook6FF350  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::Hook6FF350(int param_1)

{
  if (param_1 != 0) {
    (*(code *)0x6ff350)();
    return;
  }
  return;
}

/* ---- 100a4cf0 gamehooks::Return2  size=6  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 gamehooks::Return2(void)

{
  return 2;
}

/* ---- 100a4d00 gamehooks::BulletHitHook  size=282  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::BulletHitHook(undefined4 *param_1,undefined4 param_2,float *param_3,int *param_4)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  
  puVar3 = &DAT_10150448;
  for (iVar1 = 0xb; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  DAT_1015044c = *param_1;
  _DAT_10150450 = param_1[1];
  _DAT_10150454 = param_1[2];
  _DAT_10150458 = *param_3;
  _DAT_1015045c = param_3[1];
  _DAT_10150460 = param_3[2];
  if (((param_4 != (int *)0x0) && (iVar1 = *param_4, DAT_101514fc = iVar1, iVar1 != 0)) &&
     (*(int *)(iVar1 + 0x14) != 0)) {
    if (g_nUnk10118970 == 0) {
      puVar3 = &DAT_101506e0;
      for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
        *puVar3 = 0;
        puVar3 = puVar3 + 1;
      }
      puVar3 = &DAT_10150918;
      for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
        *puVar3 = 0;
        puVar3 = puVar3 + 1;
      }
      game::Unk_100B5080(&DAT_10150918,*(undefined4 *)(iVar1 + 0x14));
      game::InvertMatrix(&DAT_101506e0,&DAT_10150918);
      game::ProjectPoint(&DAT_10150464,&DAT_101506e0,param_3);
      _DAT_10150470 = DAT_101514fc;
    }
    else {
      _DAT_10150464 = *param_3 - *(float *)(*(int *)(iVar1 + 0x14) + 0x30);
      _DAT_10150468 = param_3[1] - *(float *)(*(int *)(iVar1 + 0x14) + 0x34);
      _DAT_1015046c = param_3[2] - *(float *)(*(int *)(iVar1 + 0x14) + 0x38);
      _DAT_10150470 = iVar1;
    }
  }
  puVar3 = &DAT_10150448;
  CGame::FindPlayerPed(&DAT_10150448);
  CPlayerPed::ProcessBulletData(puVar3);
  return;
}

/* ---- 100a4e20 gamehooks::Call60DC50Hook  size=55  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined8 gamehooks::Call60DC50Hook(void)

{
  undefined4 in_EAX;
  int iVar1;
  undefined4 in_ECX;
  undefined4 in_EDX;
  
  _DAT_10151510 = in_ECX;
  if (g_pGame != 0) {
    iVar1 = CGame::Unk_100A1490();
    if (iVar1 != 0) {
      return CONCAT44(in_EDX,in_EAX);
    }
  }
  (*(code *)&DAT_0060dc50)();
  return CONCAT44(in_EDX,in_EAX);
}

/* ---- 100a4e60 gamehooks::CameraAimDebugHook  size=122  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined8 gamehooks::CameraAimDebugHook(float *param_1)

{
  undefined4 uVar1;
  undefined4 in_ECX;
  undefined4 unaff_EBX;
  
  _DAT_10151514 = param_1;
  _DAT_10151518 = in_ECX;
  if ((g_pNetGame != 0) && (g_pChat != 0)) {
    uVar1 = CGame::Unk_100A1490(_DAT_101513dc,(double)*param_1,(double)param_1[1],(double)param_1[2]
                               );
    CChat::AddInfoMessage(g_pChat,"Joypad: %d LocalContext: %u UpdateCameraAim: %f %f %f",uVar1);
  }
  (*(code *)0x50cb10)();
  return CONCAT44(unaff_EBX,in_ECX);
}

/* ---- 100a4ee0 gamehooks::Return0  size=3  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 gamehooks::Return0(void)

{
  return 0;
}

/* ---- 100a4ef0 gamehooks::ProcessLineOfSightHook  size=472  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4
gamehooks::ProcessLineOfSightHook
          (float *param_1,float *param_2,undefined4 *param_3,int *param_4,undefined4 param_5,
          undefined4 param_6,undefined4 param_7,undefined4 param_8,undefined4 param_9,
          undefined4 param_10,undefined4 param_11,undefined4 param_12)

{
  int *piVar1;
  int iVar2;
  
  if (((((g_nUnk10118970 != 2) && (DAT_1015151c != 0)) &&
       (iVar2 = CGame::FindPlayerPed(), DAT_1015151c != iVar2)) &&
      ((DAT_10151520 != 0 && (piVar1 = *(int **)(DAT_10151520 + 0x28), piVar1 != (int *)0x0)))) &&
     ((*piVar1 != 0x863c40 && (piVar1[5] != 0)))) {
    if (g_nUnk10118970 == 0) {
      game::ProjectPoint(&DAT_10150a34,piVar1[5],DAT_10151520 + 0x1c);
    }
    else {
      _DAT_10150a34 =
           *(float *)(*(int *)(*(int *)(DAT_10151520 + 0x28) + 0x14) + 0x30) +
           *(float *)(DAT_10151520 + 0x1c);
      _DAT_10150a38 =
           *(float *)(*(int *)(*(int *)(DAT_10151520 + 0x28) + 0x14) + 0x34) +
           *(float *)(DAT_10151520 + 0x20);
      _DAT_10150a3c =
           *(float *)(*(int *)(*(int *)(DAT_10151520 + 0x28) + 0x14) + 0x38) +
           *(float *)(DAT_10151520 + 0x24);
    }
    *param_2 = (_DAT_10150a34 - *param_1) + _DAT_10150a34;
    param_2[1] = (_DAT_10150a38 - param_1[1]) + _DAT_10150a38;
    param_2[2] = (_DAT_10150a3c - param_1[2]) + _DAT_10150a3c;
  }
  DAT_10151500 = game::Unk_100B3280(param_1,param_2,param_3,param_4,param_5,param_6,param_7,param_8,
                                    param_9,param_10,param_11,param_12);
  if (g_nUnk10118970 != 2) {
    if (DAT_1015151c == 0) {
      return DAT_10151500;
    }
    iVar2 = CGame::FindPlayerPed();
    if ((((DAT_1015151c != iVar2) && (DAT_10151520 != 0)) && (*(int *)(DAT_10151520 + 0x28) == 0))
       && ((iVar2 = game::FindPlayerPedGta(), *param_4 == iVar2 ||
           ((iVar2 = game::FindPlayerPedGta(), (*(uint *)(iVar2 + 0x46c) & 0x100) != 0 &&
            (iVar2 = game::FindPlayerPedGta(), *param_4 == *(int *)(iVar2 + 0x58c))))))) {
      *param_4 = 0;
      *param_3 = 0;
      param_3[1] = 0;
      param_3[2] = 0;
      return 0;
    }
  }
  if ((DAT_1015151c != 0) && (iVar2 = CGame::FindPlayerPed(), DAT_1015151c == iVar2)) {
    BulletHitHook(param_1,param_2,param_3,param_4);
  }
  return DAT_10151500;
}

/* ---- 100a50d0 gamehooks::FireInstantHitHook  size=185  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined8
gamehooks::FireInstantHitHook
          (int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
          undefined4 param_6,undefined4 param_7,undefined4 param_8)

{
  int iVar1;
  undefined4 in_EDX;
  
  DAT_10151524 = param_1;
  _DAT_10151528 = param_2;
  _DAT_1015152c = param_3;
  _DAT_10151530 = param_4;
  _DAT_10151534 = param_5;
  _DAT_10151538 = param_6;
  _DAT_1015153c = param_7;
  _DAT_10151540 = param_8;
  iVar1 = game::FindPlayerPedGta();
  if (DAT_10151524 != iVar1) {
    return CONCAT44(in_EDX,param_8);
  }
  if ((g_pNetGame != 0) && (*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) != 0)) {
    CPlayerPool::Unk_100138C0();
  }
  if (g_pGame != 0) {
    iVar1 = CGame::FindPlayerPed();
    if (iVar1 != 0) {
      CGame::FindPlayerPed();
      CPlayerPed::Unk_100AF1E0();
    }
  }
  if ((g_pNetGame != 0) && (*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) != 0)) {
    CPlayerPool::Unk_10013930();
  }
  return CONCAT44(in_EDX,param_8);
}

/* ---- 100a5190 gamehooks::FireSniperHook  size=68  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined8 gamehooks::FireSniperHook(int param_1)

{
  int iVar1;
  undefined4 in_EDX;
  
  DAT_10151524 = param_1;
  iVar1 = game::FindPlayerPedGta();
  if (DAT_10151524 != iVar1) {
    return CONCAT44(in_EDX,param_1);
  }
  if (g_pGame != 0) {
    iVar1 = CGame::FindPlayerPed();
    if (iVar1 != 0) {
      CGame::FindPlayerPed();
      CPlayerPed::Unk_100AF1E0();
    }
  }
  return CONCAT44(in_EDX,param_1);
}

/* ---- 100a51e0 game::ScaledGtaCall  size=82  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::ScaledGtaCall(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4
                        ,undefined4 param_5,float param_6,float param_7,float param_8)

{
  (*(code *)0x736010)(param_1,param_2,param_3,param_4,param_5,param_6 * 50.0,param_7 * 50.0,
                      param_8 * 50.0);
  (*(code *)0x7360d0)();
  return;
}

/* ---- 100a5240 gamehooks::ObjectLineOfSightHook  size=368  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

char gamehooks::ObjectLineOfSightHook(undefined4 *param_1,float *param_2)

{
  char cVar1;
  
  _DAT_10150978 = *param_1;
  _DAT_1015097c = param_1[1];
  _DAT_10150980 = param_1[2];
  _DAT_10150984 = param_1[3];
  _DAT_10150988 = param_1[4];
  _DAT_10150424 = *param_2;
  _DAT_10150428 = param_2[1];
  _DAT_1015042c = param_2[2];
  _DAT_10150430 = param_2[3];
  _DAT_10150434 = param_2[4];
  DAT_10151544 = 0;
  DAT_10151544 = (*(code *)0x41ac40)(param_1,param_2);
  if ((((3000.0 < *param_2) || (*param_2 < -3000.0)) || (3000.0 < param_2[1])) ||
     (param_2[1] < -3000.0)) {
    if (((g_pNetGame != 0) && (DAT_10151544 == '\0')) &&
       (cVar1 = CObjectPool::IsLineBlocked(&DAT_10150978,&DAT_10150424), cVar1 != '\0')) {
      DAT_10151544 = '\x01';
    }
    if (((DAT_1014fcfc != 0) && (DAT_10151544 == '\0')) &&
       (cVar1 = CObjectPool::IsLineBlocked(&DAT_10150978,&DAT_10150424), cVar1 != '\0')) {
      DAT_10151544 = '\x01';
    }
    if (g_pNetGame == 0) {
      return DAT_10151544;
    }
    if (*(char *)(g_pNetGame + 0x232) != '\0') {
      return DAT_10151544;
    }
    if (DAT_10151544 != '\0') {
      return DAT_10151544;
    }
    cVar1 = CVehiclePool::IsLineBlocked(&DAT_10150978,&DAT_10150424);
    if (cVar1 != '\0') {
      DAT_10151544 = 1;
      return '\x01';
    }
  }
  return DAT_10151544;
}

/* ---- 100a53b0 gamehooks::SkipPhysicalProcessingHook  size=38  callers=0  [reversed] ----
 */
/* samp-re: reversed */

longlong gamehooks::SkipPhysicalProcessingHook(void)

{
  uint in_EDX;
  longlong lVar1;
  
  if ((g_pNetGame != 0) && (*(char *)(g_pNetGame + 0x232) != '\0')) {
    return (ulonglong)in_EDX << 0x20;
  }
  lVar1 = (*(code *)0x41a990)();
  return lVar1;
}

/* ---- 100a53e0 gamehooks::CameraIgnoreEntityHook  size=32  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 gamehooks::CameraIgnoreEntityHook(int param_1)

{
  undefined4 uVar1;
  
  if ((param_1 != 0) && (*(int *)(param_1 + 0xfc) == 0)) {
    uVar1 = (*(code *)0x563f40)();
    return uVar1;
  }
  return 1;
}

/* ---- 100a5400 gamehooks::BlockVehicleCollisionA  size=150  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

longlong gamehooks::BlockVehicleCollisionA(uint param_1)

{
  int in_ECX;
  longlong lVar1;
  undefined4 unaff_retaddr;
  
  DAT_10151548 = in_ECX;
  _DAT_10151550 = unaff_retaddr;
  DAT_1015154c = param_1;
  if (((((g_pNetGame != 0) && (*(char *)(g_pNetGame + 0x232) != '\0')) && (in_ECX != 0)) &&
      ((param_1 != 0 && (399 < *(ushort *)(param_1 + 0x22))))) &&
     ((*(ushort *)(param_1 + 0x22) < 0x264 &&
      ((*(int *)(in_ECX + 0x460) != 0 && (*(int *)(param_1 + 0x460) != 0)))))) {
    return (ulonglong)param_1 << 0x20;
  }
  lVar1 = (*(code *)0x6ace70)();
  return lVar1;
}

/* ---- 100a54a0 gamehooks::BlockVehicleCollisionB  size=150  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

longlong gamehooks::BlockVehicleCollisionB(uint param_1)

{
  int in_ECX;
  longlong lVar1;
  undefined4 unaff_retaddr;
  
  DAT_10151548 = in_ECX;
  _DAT_10151550 = unaff_retaddr;
  DAT_1015154c = param_1;
  if (((((g_pNetGame != 0) && (*(char *)(g_pNetGame + 0x232) != '\0')) && (in_ECX != 0)) &&
      ((param_1 != 0 && (399 < *(ushort *)(param_1 + 0x22))))) &&
     ((*(ushort *)(param_1 + 0x22) < 0x264 &&
      ((*(int *)(in_ECX + 0x460) != 0 && (*(int *)(param_1 + 0x460) != 0)))))) {
    return (ulonglong)param_1 << 0x20;
  }
  lVar1 = (*(code *)0x6bdea0)();
  return lVar1;
}

/* ---- 100a5540 gamehooks::BlockVehicleCollisionC  size=150  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

longlong gamehooks::BlockVehicleCollisionC(uint param_1)

{
  int in_ECX;
  longlong lVar1;
  undefined4 unaff_retaddr;
  
  DAT_10151548 = in_ECX;
  _DAT_10151550 = unaff_retaddr;
  DAT_1015154c = param_1;
  if (((((g_pNetGame != 0) && (*(char *)(g_pNetGame + 0x232) != '\0')) && (in_ECX != 0)) &&
      ((param_1 != 0 && (399 < *(ushort *)(param_1 + 0x22))))) &&
     ((*(ushort *)(param_1 + 0x22) < 0x264 &&
      ((*(int *)(in_ECX + 0x460) != 0 && (*(int *)(param_1 + 0x460) != 0)))))) {
    return (ulonglong)param_1 << 0x20;
  }
  lVar1 = (*(code *)0x6c8ae0)();
  return lVar1;
}

/* ---- 100a55e0 gamehooks::BlockVehicleCollisionD  size=150  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

longlong gamehooks::BlockVehicleCollisionD(uint param_1)

{
  int in_ECX;
  longlong lVar1;
  undefined4 unaff_retaddr;
  
  DAT_10151548 = in_ECX;
  _DAT_10151550 = unaff_retaddr;
  DAT_1015154c = param_1;
  if (((((g_pNetGame != 0) && (*(char *)(g_pNetGame + 0x232) != '\0')) && (in_ECX != 0)) &&
      ((param_1 != 0 && (399 < *(ushort *)(param_1 + 0x22))))) &&
     ((*(ushort *)(param_1 + 0x22) < 0x264 &&
      ((*(int *)(in_ECX + 0x460) != 0 && (*(int *)(param_1 + 0x460) != 0)))))) {
    return (ulonglong)param_1 << 0x20;
  }
  lVar1 = (*(code *)0x546d00)();
  return lVar1;
}

/* ---- 100a5680 gamehooks::UsesSirenHook  size=142  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

char gamehooks::UsesSirenHook(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 in_ECX;
  
  if (DAT_1015155c == 0) {
    DAT_10151554 = in_ECX;
    DAT_10151558 = (*(code *)0x6d8470)();
    if (((DAT_10151558 == '\0') && (g_pNetGame != 0)) &&
       (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc) != 0)) {
      uVar1 = CVehiclePool::FindIDFromGtaPtr(DAT_10151554);
      _DAT_10113b14 = (short)uVar1;
      if (_DAT_10113b14 != -1) {
        CVehiclePool::GetAt(uVar1);
        iVar2 = CVehicle::HasField8B();
        if (iVar2 != 0) {
          DAT_10151558 = '\x01';
        }
      }
    }
    return DAT_10151558;
  }
  DAT_1015155c = 0;
  return '\x01';
}

/* ---- 100a5710 gamehooks::WeatherUpdateHook  size=8  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::WeatherUpdateHook(void)

{
  (*(code *)0x72b850)();
  return;
}

/* ---- 100a5720 gamehooks::WeatherAreaHook  size=92  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::WeatherAreaHook(undefined4 param_1,undefined4 param_2)

{
  DAT_10151564 = param_1;
  DAT_10151568 = param_2;
  DAT_10151560 = _DAT_00b72914;
  if ((g_pGame != (int *)0x0) && (*(char *)(*g_pGame + 4) != '\0')) {
    _DAT_00b72914 = 1;
  }
  (*(code *)0x505a00)(param_1,param_2);
  _DAT_00b72914 = DAT_10151560;
  return;
}

/* ---- 100a5780 gamehooks::StreamingIndexHook  size=21  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::StreamingIndexHook(void)

{
  int unaff_EBP;
  
  if (-1 < unaff_EBP) {
    (*(code *)0x4087f0)();
    return;
  }
  return;
}

/* ---- 100a57a0 FUN_100a57a0  size=122  callers=0  [todo] ----
 * strings: 'SA-MP: FrameNode name was too long (%u). SA-MP must exit.'
 */
/* WARNING: This function may have set the stack pointer */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_100a57a0(undefined4 param_1,uint param_2,undefined4 param_3)

{
  code *pcVar1;
  undefined4 uVar2;
  
  if (0x17 < param_2) {
    if (g_pGame != 0) {
      __snprintf(&DAT_10151240,0x100,"SA-MP: FrameNode name was too long (%u). SA-MP must exit.",
                 param_2);
      ShowWindow(_DAT_00c97c1c,6);
      MessageBoxA((HWND)0x0,&DAT_10151240,"SA-MP",0x30);
    }
    pcVar1 = (code *)swi(3);
    uVar2 = (*pcVar1)();
    return uVar2;
  }
  uVar2 = (*(code *)0x72fa50)(param_1,param_2,param_3,0);
  return uVar2;
}

/* ---- 100a5820 FUN_100a5820  size=136  callers=0  [todo] ----
 */
undefined4 FUN_100a5820(undefined4 param_1,size_t param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  if (DAT_1015156c != '\0') {
    DAT_10151570 = SampCalloc(1,param_2);
    rw::StreamRead(param_1,DAT_10151570,param_2);
    game::Load2dEffects(DAT_10151570,param_2,param_3);
    if (DAT_10151570 != (void *)0x0) {
      crt::free(DAT_10151570);
      DAT_10151570 = (void *)0x0;
    }
    return param_1;
  }
  uVar1 = (*(code *)0x6f9fd0)(param_1,param_2,param_3);
  return uVar1;
}

/* ---- 100a5920 gamehooks::PatchPointerAndCopy  size=111  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::PatchPointerAndCopy
               (undefined4 *param_1,undefined4 param_2,undefined4 *param_3,undefined4 *param_4,
               uint param_5)

{
  uint dwSize;
  uint uVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  DWORD local_4;
  
  puVar2 = param_3;
  VirtualProtect(param_3,4,0x40,(PDWORD)&param_3);
  *puVar2 = param_2;
  VirtualProtect(puVar2,4,(DWORD)param_3,&local_4);
  dwSize = param_5;
  VirtualProtect(param_1,param_5,0x40,(PDWORD)&param_3);
  puVar2 = param_4;
  puVar3 = param_1;
  for (uVar1 = dwSize >> 2; uVar1 != 0; uVar1 = uVar1 - 1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  for (uVar1 = dwSize & 3; uVar1 != 0; uVar1 = uVar1 - 1) {
    *(undefined1 *)puVar3 = *(undefined1 *)puVar2;
    puVar2 = (undefined4 *)((int)puVar2 + 1);
    puVar3 = (undefined4 *)((int)puVar3 + 1);
  }
  VirtualProtect(param_1,dwSize,(DWORD)param_3,&local_4);
  return;
}

/* ---- 100a59d0 gamehooks::InstallMainLoopHooks  size=493  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::InstallMainLoopHooks(void)

{
  DWORD local_8;
  DWORD local_4;
  
  game::UnprotectMemory(&DAT_0053eb13,4);
  _DAT_0053eb13 = DAT_1026e884 + -0x53eb17;
  VirtualProtect(&DAT_0058fc53,5,0x40,&local_8);
  DAT_0058fc53 = 0xe8;
  _DAT_0058fc54 = 0xfb12178;
  VirtualProtect(&DAT_0058fc53,5,local_8,&local_4);
  VirtualProtect(&DAT_0058fbbf,5,0x40,&local_8);
  DAT_0058fbbf = 0xe8;
  _DAT_0058fbc0 = 0xfb1225c;
  VirtualProtect(&DAT_0058fbbf,5,local_8,&local_4);
  VirtualProtect(&DAT_0053c104,5,0x40,&local_8);
  DAT_0053c104 = 0xe8;
  _DAT_0053c105 = 0xfb65df7;
  VirtualProtect(&DAT_0053c104,5,local_8,&local_4);
  VirtualProtect(&DAT_0053e981,5,0x40,&local_8);
  DAT_0053e981 = 0xe8;
  _DAT_0053e982 = 0xfb635aa;
  VirtualProtect(&DAT_0053e981,5,local_8,&local_4);
  VirtualProtect(&DAT_0086d1b0,4,0x40,&local_8);
  _DAT_0086d1b0 = NoFogCall5E7680;
  VirtualProtect(&DAT_0086d1b0,4,local_8,&local_4);
  VirtualProtect(&DAT_0086c0f0,4,0x40,&local_8);
  _DAT_0086c0f0 = NoFogCall5E7680;
  VirtualProtect(&DAT_0086c0f0,4,local_8,&local_4);
  VirtualProtect(&DAT_0086c168,4,0x40,&local_8);
  _DAT_0086c168 = NoFogCall5E7680;
  VirtualProtect(&DAT_0086c168,4,local_8,&local_4);
  VirtualProtect(&DAT_0086c248,4,0x40,&local_8);
  _DAT_0086c248 = NoFogCall5E7680;
  VirtualProtect(&DAT_0086c248,4,local_8,&local_4);
  VirtualProtect(&DAT_0086c3a0,4,0x40,&local_8);
  _DAT_0086c3a0 = NoFogCall5E7680;
  VirtualProtect(&DAT_0086c3a0,4,local_8,&local_4);
  VirtualProtect(&DAT_0053e930,5,0x40,&local_8);
  DAT_0053e930 = 0xe8;
  _DAT_0053e931 = 0xfb6337b;
  VirtualProtect(&DAT_0053e930,5,local_8,&local_4);
  return;
}

/* ---- 100a5bc0 gamehooks::InstallGameHooks  size=3300  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::InstallGameHooks(void)

{
  DWORD local_8;
  DWORD local_4;
  
  InstallMainLoopHooks();
  PatchPointerAndCopy(&DAT_004d3aa0,AddAnimationHook,0x4d3934,&DAT_10113a10,10);
  PatchPointerAndCopy(0x4d4610,BlendAnimationHook,0x4d4609,&DAT_10113a1c,7);
  VirtualProtect(&DAT_0086d190,4,0x40,&local_8);
  _DAT_0086d190 = ProcessPedHook;
  VirtualProtect(&DAT_0086d190,4,local_8,&local_4);
  VirtualProtect(&DAT_0086c0d0,4,0x40,&local_8);
  _DAT_0086c0d0 = PinnedPhysicsHook;
  VirtualProtect(&DAT_0086c0d0,4,local_8,&local_4);
  VirtualProtect(&DAT_0086d744,4,0x40,&local_8);
  _DAT_0086d744 = FireTaskHook;
  VirtualProtect(&DAT_0086d744,4,local_8,&local_4);
  VirtualProtect(&DAT_007330a2,5,0x40,&local_8);
  DAT_007330a2 = 0xe8;
  _DAT_007330a3 = 0xf96f579;
  VirtualProtect(&DAT_007330a2,5,local_8,&local_4);
  VirtualProtect(&DAT_0086d194,4,0x40,&local_8);
  _DAT_0086d194 = Hook54DFB0;
  VirtualProtect(&DAT_0086d194,4,local_8,&local_4);
  VirtualProtect(&DAT_005689fd,5,0x40,&local_8);
  DAT_005689fd = 0xe8;
  _DAT_005689fe = 0xfb3b83e;
  VirtualProtect(&DAT_005689fd,5,local_8,&local_4);
  VirtualProtect(&DAT_0053ea03,5,0x40,&local_8);
  DAT_0053ea03 = 0xe8;
  _DAT_0053ea04 = 0xfb634c8;
  VirtualProtect(&DAT_0053ea03,5,local_8,&local_4);
  VirtualProtect(&DAT_00871148,4,0x40,&local_8);
  _DAT_00871148 = ProcessVehicleHook;
  VirtualProtect(&DAT_00871148,4,local_8,&local_4);
  VirtualProtect(&DAT_008721c8,4,0x40,&local_8);
  _DAT_008721c8 = ProcessVehicleHook;
  VirtualProtect(&DAT_008721c8,4,local_8,&local_4);
  VirtualProtect(&DAT_00871388,4,0x40,&local_8);
  _DAT_00871388 = ProcessVehicleHook;
  VirtualProtect(&DAT_00871388,4,local_8,&local_4);
  VirtualProtect(&DAT_00871970,4,0x40,&local_8);
  _DAT_00871970 = ProcessVehicleHook;
  VirtualProtect(&DAT_00871970,4,local_8,&local_4);
  VirtualProtect(&DAT_008716a8,4,0x40,&local_8);
  _DAT_008716a8 = ProcessVehicleHook;
  VirtualProtect(&DAT_008716a8,4,local_8,&local_4);
  VirtualProtect(&DAT_00871550,4,0x40,&local_8);
  _DAT_00871550 = ProcessVehicleHook;
  VirtualProtect(&DAT_00871550,4,local_8,&local_4);
  VirtualProtect(&DAT_00871800,4,0x40,&local_8);
  _DAT_00871800 = ProcessVehicleHook;
  VirtualProtect(&DAT_00871800,4,local_8,&local_4);
  VirtualProtect(&DAT_00871b10,4,0x40,&local_8);
  _DAT_00871b10 = ProcessVehicleHook;
  VirtualProtect(&DAT_00871b10,4,local_8,&local_4);
  VirtualProtect(&DAT_00872398,4,0x40,&local_8);
  _DAT_00872398 = ProcessVehicleHook;
  VirtualProtect(&DAT_00872398,4,local_8,&local_4);
  VirtualProtect(&DAT_00871c50,4,0x40,&local_8);
  _DAT_00871c50 = ProcessVehicleHook;
  VirtualProtect(&DAT_00871c50,4,local_8,&local_4);
  VirtualProtect(&DAT_00501b1d,5,0x40,&local_8);
  DAT_00501b1d = 0xe8;
  _DAT_00501b1e = 0xfba140e;
  VirtualProtect(&DAT_00501b1d,5,local_8,&local_4);
  VirtualProtect(&DAT_00501b42,5,0x40,&local_8);
  DAT_00501b42 = 0xe8;
  _DAT_00501b43 = 0xfba13e9;
  VirtualProtect(&DAT_00501b42,5,local_8,&local_4);
  VirtualProtect(&DAT_00501fc2,5,0x40,&local_8);
  DAT_00501fc2 = 0xe8;
  _DAT_00501fc3 = 0xfba0f69;
  VirtualProtect(&DAT_00501fc2,5,local_8,&local_4);
  VirtualProtect(&DAT_00502067,5,0x40,&local_8);
  DAT_00502067 = 0xe8;
  _DAT_00502068 = 0xfba0ec4;
  VirtualProtect(&DAT_00502067,5,local_8,&local_4);
  VirtualProtect(&DAT_005021ae,5,0x40,&local_8);
  DAT_005021ae = 0xe8;
  _DAT_005021af = 0xfba0d7d;
  VirtualProtect(&DAT_005021ae,5,local_8,&local_4);
  VirtualProtect(&DAT_005869bf,5,0x40,&local_8);
  DAT_005869bf = 0xe8;
  _DAT_005869c0 = 0xfb1ce2c;
  VirtualProtect(&DAT_005869bf,5,local_8,&local_4);
  VirtualProtect(&DAT_005759e4,5,0x40,&local_8);
  DAT_005759e4 = 0xe8;
  _DAT_005759e5 = 0xfb2de07;
  VirtualProtect(&DAT_005759e4,5,local_8,&local_4);
  VirtualProtect(&DAT_00609a4e,5,0x40,&local_8);
  DAT_00609a4e = 0xe8;
  _DAT_00609a4f = 0xfa99dbd;
  VirtualProtect(&DAT_00609a4e,5,local_8,&local_4);
  VirtualProtect(&DAT_004579c6,5,0x40,&local_8);
  DAT_004579c6 = 0xe9;
  _DAT_004579c7 = 0xfc4be65;
  VirtualProtect(&DAT_004579c6,5,local_8,&local_4);
  VirtualProtect(&DAT_0073c252,5,0x40,&local_8);
  DAT_0073c252 = 0xe9;
  _DAT_0073c253 = 0xf967409;
  VirtualProtect(&DAT_0073c252,5,local_8,&local_4);
  VirtualProtect(&DAT_0073ace2,5,0x40,&local_8);
  DAT_0073ace2 = 0xe8;
  _DAT_0073ace3 = 0xf968969;
  VirtualProtect(&DAT_0073ace2,5,local_8,&local_4);
  VirtualProtect(&DAT_006f8cf8,5,0x40,&local_8);
  DAT_006f8cf8 = 0xe8;
  _DAT_006f8cf9 = 0xf9aa993;
  VirtualProtect(&DAT_006f8cf8,5,local_8,&local_4);
  PatchPointerAndCopy(0x6402f0,EnterVehicleHook,0x6919bb,&DAT_1011397c,7);
  PatchPointerAndCopy(0x63b8c0,ExitVehicleHook,0x63b8ba,&DAT_10113984,7);
  PatchPointerAndCopy(0x438576,Hook438580,0x4385aa,&DAT_10113994,7);
  PatchPointerAndCopy(0x584770,PlayerColorHook,0x584a79,&DAT_1011398c,7);
  PatchPointerAndCopy(0x53c900,QuitAfterDelay,0x53c8f1,&DAT_101139b0,7);
  PatchPointerAndCopy(0x4b5ac0,PedDamageHook,0x4b5abc,&DAT_101139b8,6);
  VirtualProtect(&DAT_004d41c0,5,0x40,&local_8);
  DAT_004d41c0 = 0xe9;
  _DAT_004d41c1 = 0xfbcf4eb;
  VirtualProtect(&DAT_004d41c0,5,local_8,&local_4);
  VirtualProtect(&DAT_004e7427,5,0x40,&local_8);
  DAT_004e7427 = 0xe8;
  _DAT_004e7428 = 0xfbbc624;
  VirtualProtect(&DAT_004e7427,5,local_8,&local_4);
  PatchPointerAndCopy(0x738f3a,Hook738F30,0x738b1b,&DAT_101139e8,6);
  PatchPointerAndCopy(0x738877,Hook7388B0,0x73885b,&DAT_101139f0,6);
  PatchPointerAndCopy(0x6a0050,GxtLookupHook,0x6a0043,&DAT_101139d4,9);
  VirtualProtect(&DAT_006fded6,5,0x40,&local_8);
  DAT_006fded6 = 0xe8;
  _DAT_006fded7 = 0xf9a5f35;
  VirtualProtect(&DAT_006fded6,5,local_8,&local_4);
  if (DAT_1026e870 == 1) {
    PatchPointerAndCopy(0x7fb020,KeepSampRasterHook,0x59c721,&DAT_10113a34,6);
    DAT_10151424 = 0x7fb026;
  }
  else {
    PatchPointerAndCopy(0x7fb060,KeepSampRasterHook,0x59c721,&DAT_10113a34,6);
    DAT_10151424 = 0x7fb066;
  }
  VirtualProtect(&DAT_006d0e7e,5,0x40,&local_8);
  DAT_006d0e7e = 0xe8;
  _DAT_006d0e7f = 0xf9d2fcd;
  VirtualProtect(&DAT_006d0e7e,5,local_8,&local_4);
  VirtualProtect(&DAT_00866fa8,4,0x40,&local_8);
  _DAT_00866fa8 = EntityRenderHook;
  VirtualProtect(&DAT_00866fa8,4,local_8,&local_4);
  VirtualProtect(&DAT_00586c0a,5,0x40,&local_8);
  DAT_00586c0a = 0xe8;
  _DAT_00586c0b = 0xfb1d6f1;
  VirtualProtect(&DAT_00586c0a,5,local_8,&local_4);
  PatchPointerAndCopy(0x538090,RemoveBuildingHook,0x538084,&DAT_10113a3c,7);
  VirtualProtect(&DAT_00718599,5,0x40,&local_8);
  DAT_00718599 = 0xe8;
  _DAT_0071859a = 0xf98bf52;
  VirtualProtect(&DAT_00718599,5,local_8,&local_4);
  VirtualProtect(&DAT_00866f7c,4,0x40,&local_8);
  _DAT_00866f7c = Call533D30Hook;
  VirtualProtect(&DAT_00866f7c,4,local_8,&local_4);
  VirtualProtect(&DAT_00866f80,4,0x40,&local_8);
  _DAT_00866f80 = SpecialModelHook;
  VirtualProtect(&DAT_00866f80,4,local_8,&local_4);
  VirtualProtect(&DAT_008585e8,4,0x40,&local_8);
  _DAT_008585e8 = SpecialModelHook;
  VirtualProtect(&DAT_008585e8,4,local_8,&local_4);
  VirtualProtect(&DAT_00871218,4,0x40,&local_8);
  _DAT_00871218 = SkipVehicleTaskHook;
  VirtualProtect(&DAT_00871218,4,local_8,&local_4);
  VirtualProtect(&DAT_00871778,4,0x40,&local_8);
  _DAT_00871778 = SkipVehicleTaskHook;
  VirtualProtect(&DAT_00871778,4,local_8,&local_4);
  VirtualProtect(&DAT_008718d0,4,0x40,&local_8);
  _DAT_008718d0 = SkipVehicleTaskHook;
  VirtualProtect(&DAT_008718d0,4,local_8,&local_4);
  VirtualProtect(&DAT_00871a40,4,0x40,&local_8);
  _DAT_00871a40 = SkipVehicleTaskHook;
  VirtualProtect(&DAT_00871a40,4,local_8,&local_4);
  VirtualProtect(&DAT_00871be0,4,0x40,&local_8);
  _DAT_00871be0 = SkipVehicleTaskHook;
  VirtualProtect(&DAT_00871be0,4,local_8,&local_4);
  VirtualProtect(&DAT_005648d3,5,0x40,&local_8);
  DAT_005648d3 = 0xe8;
  _DAT_005648d4 = 0xfb3fee8;
  VirtualProtect(&DAT_005648d3,5,local_8,&local_4);
  VirtualProtect(&DAT_0053dfdd,5,0x40,&local_8);
  DAT_0053dfdd = 0xe8;
  _DAT_0053dfde = 0xfb6699e;
  VirtualProtect(&DAT_0053dfdd,5,local_8,&local_4);
  VirtualProtect(&DAT_0053e019,5,0x40,&local_8);
  DAT_0053e019 = 0xe8;
  _DAT_0053e01a = 0xfb669a2;
  VirtualProtect(&DAT_0053e019,5,local_8,&local_4);
  PatchPointerAndCopy(0x5534b0,SkipObjectHook,0x5534a6,&DAT_10113a44,9);
  VirtualProtect(&DAT_005342f9,5,0x40,&local_8);
  DAT_005342f9 = 0xe8;
  _DAT_005342fa = 0xfb709e2;
  VirtualProtect(&DAT_005342f9,5,local_8,&local_4);
  PatchPointerAndCopy(0x4b35a0,LocalInContextHook,0x4b3433,&DAT_10113a50,6);
  VirtualProtect(&DAT_0041b02e,5,0x40,&local_8);
  DAT_0041b02e = 0xe8;
  _DAT_0041b02f = 0xfc8a20d;
  VirtualProtect(&DAT_0041b02e,5,local_8,&local_4);
  VirtualProtect(&DAT_0041af80,5,0x40,&local_8);
  DAT_0041af80 = 0xe8;
  _DAT_0041af81 = 0xfc8a42b;
  VirtualProtect(&DAT_0041af80,5,local_8,&local_4);
  VirtualProtect(&DAT_0041ab78,5,0x40,&local_8);
  DAT_0041ab78 = 0xe8;
  _DAT_0041ab79 = 0xfc8a863;
  VirtualProtect(&DAT_0041ab78,5,local_8,&local_4);
  VirtualProtect(&DAT_00871178,4,0x40,&local_8);
  _DAT_00871178 = BlockVehicleCollisionA;
  VirtualProtect(&DAT_00871178,4,local_8,&local_4);
  VirtualProtect(&DAT_008716d8,4,0x40,&local_8);
  _DAT_008716d8 = BlockVehicleCollisionA;
  VirtualProtect(&DAT_008716d8,4,local_8,&local_4);
  VirtualProtect(&DAT_008719a0,4,0x40,&local_8);
  _DAT_008719a0 = BlockVehicleCollisionA;
  VirtualProtect(&DAT_008719a0,4,local_8,&local_4);
  VirtualProtect(&DAT_00871b40,4,0x40,&local_8);
  _DAT_00871b40 = BlockVehicleCollisionA;
  VirtualProtect(&DAT_00871b40,4,local_8,&local_4);
  VirtualProtect(&DAT_008713b8,4,0x40,&local_8);
  _DAT_008713b8 = BlockVehicleCollisionB;
  VirtualProtect(&DAT_008713b8,4,local_8,&local_4);
  VirtualProtect(&DAT_00871580,4,0x40,&local_8);
  _DAT_00871580 = BlockVehicleCollisionB;
  VirtualProtect(&DAT_00871580,4,local_8,&local_4);
  VirtualProtect(&DAT_00871830,4,0x40,&local_8);
  _DAT_00871830 = BlockVehicleCollisionC;
  VirtualProtect(&DAT_00871830,4,local_8,&local_4);
  VirtualProtect(&DAT_008721f8,4,0x40,&local_8);
  _DAT_008721f8 = BlockVehicleCollisionD;
  VirtualProtect(&DAT_008721f8,4,local_8,&local_4);
  VirtualProtect(&DAT_006e0954,5,0x40,&local_8);
  DAT_006e0954 = 0xe8;
  _DAT_006e0955 = 0xf9c4d27;
  VirtualProtect(&DAT_006e0954,5,local_8,&local_4);
  VirtualProtect(&DAT_006b2bcb,5,0x40,&local_8);
  DAT_006b2bcb = 0xe8;
  _DAT_006b2bcc = 0xf9f2ab0;
  VirtualProtect(&DAT_006b2bcb,5,local_8,&local_4);
  VirtualProtect(&DAT_004f77da,5,0x40,&local_8);
  DAT_004f77da = 0xe8;
  _DAT_004f77db = 0xfbadea1;
  VirtualProtect(&DAT_004f77da,5,local_8,&local_4);
  VirtualProtect(&DAT_00872a74,4,0x40,&local_8);
  _DAT_00872a74 = WeatherAreaHook;
  VirtualProtect(&DAT_00872a74,4,local_8,&local_4);
  return;
}

/* ---- 100a68b0 gamehooks::InstallStreamingIndexHook  size=31  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::InstallStreamingIndexHook(void)

{
  PatchPointerAndCopy(0x4087ea,StreamingIndexHook,0x4087d7,&DAT_10113a60,6);
  return;
}

/* ---- 100a68d0 game::InstallGtaCallPatches  size=429  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void game::InstallGtaCallPatches(void)

{
  DWORD local_8;
  DWORD local_4;
  
  VirtualProtect(&DAT_00742495,5,0x40,&local_8);
  DAT_00742495 = 0xe8;
  _DAT_00742496 = 0xf962c36;
  VirtualProtect(&DAT_00742495,5,local_8,&local_4);
  VirtualProtect(&DAT_007424ec,5,0x40,&local_8);
  DAT_007424ec = 0xe8;
  _DAT_007424ed = 0xf962bdf;
  VirtualProtect(&DAT_007424ec,5,local_8,&local_4);
  VirtualProtect(&DAT_00742548,5,0x40,&local_8);
  DAT_00742548 = 0xe8;
  _DAT_00742549 = 0xf962b83;
  VirtualProtect(&DAT_00742548,5,local_8,&local_4);
  VirtualProtect(&DAT_00740721,5,0x40,&local_8);
  DAT_00740721 = 0xe8;
  _DAT_00740722 = 0xf9647ca;
  VirtualProtect(&DAT_00740721,5,local_8,&local_4);
  VirtualProtect(&DAT_00740b69,5,0x40,&local_8);
  DAT_00740b69 = 0xe8;
  _DAT_00740b6a = 0xf964382;
  VirtualProtect(&DAT_00740b69,5,local_8,&local_4);
  VirtualProtect(&DAT_00736247,5,0x40,&local_8);
  DAT_00736247 = 0xe8;
  _DAT_00736248 = 0xf96eca4;
  VirtualProtect(&DAT_00736247,5,local_8,&local_4);
  VirtualProtect(&DAT_007424cb,5,0x40,&local_8);
  DAT_007424cb = 0xe8;
  _DAT_007424cc = 0xf962cc0;
  VirtualProtect(&DAT_007424cb,5,local_8,&local_4);
  VirtualProtect(&DAT_0073ac4b,5,0x40,&local_8);
  DAT_0073ac4b = 0xe8;
  _DAT_0073ac4c = 0xf96a590;
  VirtualProtect(&DAT_0073ac4b,5,local_8,&local_4);
  return;
}

/* ---- 100a6a80 game::InstallVehicleFriendlyFirePatch  size=69  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void game::InstallVehicleFriendlyFirePatch(void)

{
  DWORD local_8;
  DWORD local_4;
  
  VirtualProtect(&DAT_006d7c90,5,0x40,&local_8);
  DAT_006d7c90 = 0xe9;
  _DAT_006d7c91 = 0xf9ccf8b;
  VirtualProtect(&DAT_006d7c90,5,local_8,&local_4);
  return;
}

/* ---- 100a6ad0 game::SetPlayerColor  size=25  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void game::SetPlayerColor(uint param_1,undefined4 param_2)

{
  if (param_1 < 4000) {
    (&DAT_10151578)[param_1] = param_2;
  }
  return;
}

/* ---- 100a6af0 game::GetPlayerColor  size=66  callers=4  [reversed] ----
 */
/* samp-re: reversed */

uint game::GetPlayerColor(uint param_1)

{
  if (param_1 == 0x3ec) {
    return 0x89a4c440;
  }
  if (param_1 == 0x3ed) {
    return 0xaa0000ff;
  }
  if (param_1 == 0x3ee) {
    return 0xe2c063ff;
  }
  if (param_1 < 4000) {
    param_1 = (&DAT_10151578)[param_1];
  }
  return param_1;
}

/* ---- 100a6b40 game::ResetPlayerColors  size=22  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void game::ResetPlayerColors(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  puVar2 = &DAT_10113b30;
  puVar3 = &DAT_10151578;
  for (iVar1 = 1000; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  return;
}

/* ---- 100a6b60 gamehooks::ClearHookState  size=29  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::ClearHookState(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = &DAT_10152518;
  for (iVar1 = 0x4d; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = &DAT_10152650;
  for (iVar1 = 0x3f2a; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  return;
}

/* ---- 100a6b80 gamehooks::SaveLocalPad  size=49  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::SaveLocalPad(void)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  
  puVar2 = DAT_10114ad8;
  puVar1 = DAT_10114ad4;
  puVar4 = DAT_10114ad0;
  puVar5 = &DAT_10152518;
  for (iVar3 = 0x4d; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar5 = *puVar4;
    puVar4 = puVar4 + 1;
    puVar5 = puVar5 + 1;
  }
  DAT_101622f8 = *puVar1;
  DAT_101622f9 = *puVar2;
  return;
}

/* ---- 100a6bc0 gamehooks::RestoreLocalPad  size=49  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::RestoreLocalPad(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  puVar2 = &DAT_10152518;
  puVar3 = DAT_10114ad0;
  for (iVar1 = 0x4d; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  *DAT_10114ad4 = DAT_101622f8;
  *DAT_10114ad8 = DAT_101622f9;
  return;
}

/* ---- 100a6c00 game::SetPad  size=32  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::SetPad(int param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = &DAT_10152650 + param_1 * 0x4d;
  for (iVar1 = 0x4d; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = *param_2;
    param_2 = param_2 + 1;
    puVar2 = puVar2 + 1;
  }
  return;
}

/* ---- 100a6c20 gamehooks::ApplyPlayerPad  size=72  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::ApplyPlayerPad(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  puVar2 = &DAT_10152650 + param_1 * 0x4d;
  puVar3 = DAT_10114ad0;
  for (iVar1 = 0x4d; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  *(bool *)DAT_10114ad4 = *(short *)(&DAT_1015265a + param_1 * 0x134) != 0;
  *(bool *)DAT_10114ad8 = *(short *)(&DAT_1015265e + param_1 * 0x134) != 0;
  return;
}

/* ---- 100a6c70 game::GetPadState  size=6  callers=13  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::GetPadState(void)

{
  return DAT_10114ad0;
}

/* ---- 100a6c90 game::PadOf  size=16  callers=3  [reversed] ----
 */
/* samp-re: reversed */

undefined4 * game::PadOf(int param_1)

{
  return &DAT_10152650 + param_1 * 0x4d;
}

/* ---- 100a6ca0 game::ClearPad  size=28  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void game::ClearPad(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = &DAT_10152650 + param_1 * 0x4d;
  for (iVar1 = 0x4d; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  return;
}

/* ---- 100a6ce0 CMenu::Construct  size=145  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CMenu::Construct(char *param_1,undefined4 param_2,undefined4 param_3,char param_4,
                     undefined4 param_5,undefined4 param_6,undefined4 *param_7)

{
  char cVar1;
  int in_ECX;
  undefined1 *puVar2;
  int iVar3;
  undefined4 *puVar4;
  
  puVar2 = (undefined1 *)(in_ECX + 0x41);
  iVar3 = 0xc;
  do {
    puVar2[-0x20] = 0;
    *puVar2 = 0;
    puVar2 = puVar2 + 0x40;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  *(undefined1 *)(in_ECX + 1) = 0;
  *(undefined1 *)(in_ECX + 0x321) = 0;
  *(undefined1 *)(in_ECX + 0x341) = 0;
  iVar3 = (in_ECX + 1) - (int)param_1;
  do {
    cVar1 = *param_1;
    param_1[iVar3] = cVar1;
    param_1 = param_1 + 1;
  } while (cVar1 != '\0');
  *(undefined4 *)(in_ECX + 0x361) = param_2;
  *(undefined4 *)(in_ECX + 0x369) = param_5;
  *(undefined4 *)(in_ECX + 0x365) = param_3;
  *(char *)(in_ECX + 0x371) = (param_4 == '\x02') + '\x01';
  *(undefined4 *)(in_ECX + 0x36d) = param_6;
  puVar4 = (undefined4 *)(in_ECX + 0x372);
  for (iVar3 = 0x10; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar4 = *param_7;
    param_7 = param_7 + 1;
    puVar4 = puVar4 + 1;
  }
  *(undefined4 *)(in_ECX + 0x3b4) = 0;
  return;
}

/* ---- 100a6d80 CMenu::SetItem  size=45  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CMenu::SetItem(byte param_1,byte param_2,char *param_3)

{
  char cVar1;
  int in_ECX;
  int iVar2;
  
  iVar2 = ((uint)param_1 + (uint)param_2 * 2) * 0x20 - (int)param_3;
  do {
    cVar1 = *param_3;
    param_3[iVar2 + 0x21 + in_ECX] = cVar1;
    param_3 = param_3 + 1;
  } while (cVar1 != '\0');
  return;
}

/* ---- 100a6db0 CMenu::SetColumnHeader  size=34  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CMenu::SetColumnHeader(byte param_1,char *param_2)

{
  char cVar1;
  int in_ECX;
  int iVar2;
  
  iVar2 = (uint)param_1 * 0x20 - (int)param_2;
  do {
    cVar1 = *param_2;
    param_2[iVar2 + 0x321 + in_ECX] = cVar1;
    param_2 = param_2 + 1;
  } while (cVar1 != '\0');
  return;
}

/* ---- 100a6de0 CMenu::Hide  size=21  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CMenu::Hide(void)

{
  int in_ECX;
  
  game::ScriptCommand(&DAT_100ecb2c,*(undefined4 *)(in_ECX + 0x3b4));
  return;
}

/* ---- 100a6e00 CMenu::GetItem  size=23  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int CMenu::GetItem(byte param_1,byte param_2)

{
  int in_ECX;
  
  return ((uint)param_1 + (uint)param_2 * 2) * 0x20 + 0x21 + in_ECX;
}

/* ---- 100a6e20 CMenu::GetTitle  size=4  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int CMenu::GetTitle(void)

{
  int in_ECX;
  
  return in_ECX + 1;
}

/* ---- 100a6e30 CMenu::GetColumnTitle  size=18  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int CMenu::GetColumnTitle(byte param_1)

{
  int in_ECX;
  
  return (uint)param_1 * 0x20 + 0x321 + in_ECX;
}

/* ---- 100a6e50 CMenu::GetItemKey  size=38  callers=1  [reversed] ----
 * strings: 'DUMMY'
 */
/* samp-re: reversed */

char * CMenu::GetItemKey(byte param_1,byte param_2)

{
  int iVar1;
  char *pcVar2;
  int in_ECX;
  
  iVar1 = ((uint)param_2 + (uint)param_1 * 2) * 0x20;
  pcVar2 = &DAT_100fe0c8 + iVar1;
  if (*(char *)(iVar1 + 0x21 + in_ECX) == '\0') {
    pcVar2 = "DUMMY";
  }
  return pcVar2;
}

/* ---- 100a6e80 CMenu::GetSelectedRow  size=45  callers=1  [reversed] ----
 */
/* samp-re: reversed */

uint CMenu::GetSelectedRow(void)

{
  uint in_ECX;
  uint local_4;
  
  if (*(int *)(in_ECX + 0x372) == 0) {
    return 0xff;
  }
  local_4 = in_ECX;
  game::ScriptCommand(&DAT_100ecb90,*(undefined4 *)(in_ECX + 0x3b4),&local_4);
  return local_4 & 0xff;
}

/* ---- 100a6eb0 CMenu::Show  size=546  callers=1  [reversed] ----
 * strings: 'SAMPHED'; 'DUMMY'; 'DUMMY'; 'SAMPRW1'; 'DUMMY'; 'DUMMY'; 'SAMPRW2'; 'DUMMY'
 */
/* samp-re: reversed */

void CMenu::Show(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int in_ECX;
  char *pcVar4;
  int iVar5;
  int iVar6;
  undefined4 *puVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  
  pcVar4 = "SAMPHED";
  if (*(char *)(in_ECX + 1) == '\0') {
    pcVar4 = "DUMMY";
  }
  puVar1 = (undefined4 *)(in_ECX + 0x3b4);
  game::ScriptCommand(&DAT_100ecb40,pcVar4,(double)*(float *)(in_ECX + 0x361),
                      (double)*(float *)(in_ECX + 0x365),
                      (double)((*(float *)(in_ECX + 0x36d) + *(float *)(in_ECX + 0x369)) /
                              (float)*(byte *)(in_ECX + 0x371)),*(byte *)(in_ECX + 0x371),
                      *(undefined4 *)(in_ECX + 0x372),1,1,puVar1);
  pcVar4 = "SAMPRW1";
  if (*(char *)(in_ECX + 0x321) == '\0') {
    pcVar4 = "DUMMY";
  }
  GetItemKey(0xb,0);
  GetItemKey(10,0);
  GetItemKey(9,0);
  GetItemKey(8,0);
  GetItemKey();
  GetItemKey(6,0);
  GetItemKey();
  uVar2 = GetItemKey(4,0);
  uVar3 = GetItemKey();
  uVar9 = CONCAT44(uVar2,uVar3);
  uVar2 = GetItemKey(2,0);
  uVar3 = GetItemKey(1,0);
  uVar8 = CONCAT44(uVar2,uVar3);
  uVar2 = GetItemKey(0,0);
  game::ScriptCommand(&DAT_100ecb54,*puVar1,0,pcVar4,uVar2,uVar8,uVar9);
  uVar2 = FUN_100c7c84();
  game::ScriptCommand(&DAT_100ecb68,*puVar1,0,uVar2);
  if (*(char *)(in_ECX + 0x371) == '\x02') {
    pcVar4 = "SAMPRW2";
    if (*(char *)(in_ECX + 0x341) == '\0') {
      pcVar4 = "DUMMY";
    }
    GetItemKey(0xb,1);
    GetItemKey(10,1);
    GetItemKey(9,1);
    GetItemKey(8,1);
    GetItemKey();
    GetItemKey(6,1);
    GetItemKey();
    uVar2 = GetItemKey(4,1);
    uVar3 = GetItemKey();
    uVar9 = CONCAT44(uVar2,uVar3);
    uVar2 = GetItemKey(2,1);
    uVar3 = GetItemKey(1,1);
    uVar8 = CONCAT44(uVar2,uVar3);
    uVar2 = GetItemKey(0,1);
    game::ScriptCommand(&DAT_100ecb54,*puVar1,1,pcVar4,uVar2,uVar8,uVar9);
    uVar2 = FUN_100c7c84();
    game::ScriptCommand(&DAT_100ecb68,*puVar1,1,uVar2);
  }
  iVar5 = 0;
  puVar7 = (undefined4 *)(in_ECX + 0x376);
  iVar6 = 0xc;
  do {
    game::ScriptCommand(&DAT_100ecb7c,*puVar1,iVar5,*puVar7);
    iVar5 = iVar5 + 1;
    puVar7 = puVar7 + 1;
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  return;
}

/* ---- 100a70e0 game::RedirectModelInfoRefs  size=134  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::RedirectModelInfoRefs(void)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  
  iVar3 = 0;
  do {
    if (DAT_1026e870 == 1) {
      pcVar2 = *(char **)((int)&DAT_10114af8 + iVar3);
      cVar1 = (&DAT_10114afc)[iVar3];
    }
    else {
      pcVar2 = *(char **)(iVar3 + 0x101158c8);
      cVar1 = *(char *)(iVar3 + 0x101158cc);
    }
    if (cVar1 == *pcVar2) {
      if (((cVar1 == -0x75) || (cVar1 == -0x77)) || (cVar1 == '9')) {
        UnprotectMemory(pcVar2 + 3,4);
        *(undefined **)(pcVar2 + 3) = PTR_DAT_10114af0;
      }
      else if ((cVar1 == -0x42) || (cVar1 == -0x41)) {
        UnprotectMemory(pcVar2 + 1,4);
        *(undefined **)(pcVar2 + 1) = PTR_DAT_10114af0;
      }
    }
    iVar3 = iVar3 + 5;
  } while (iVar3 != 0xdcf);
  DAT_101a22fc = 1;
  return 1;
}

/* ---- 100a7170 game::InitCustomModelInfos  size=52  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::InitCustomModelInfos(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  puVar2 = &DAT_10162300;
  for (iVar1 = 0xffff; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = (undefined4 *)&DAT_00a9b0c8;
  puVar3 = (undefined4 *)PTR_DAT_10114af0;
  for (iVar1 = 20000; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  RedirectModelInfoRefs();
  gamehooks::InstallStreamingIndexHook();
  return 1;
}

/* ---- 100a71b0 game::GetModelInfo  size=51  callers=31  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::GetModelInfo(int param_1)

{
  if (DAT_101a22fc != 0) {
    return *(undefined4 *)(PTR_DAT_10114af0 + param_1 * 4);
  }
  if ((-1 < param_1) && (param_1 < 0x4e21)) {
    return *(undefined4 *)(&DAT_00a9b0c8 + param_1 * 4);
  }
  return 0;
}

/* ---- 100a71f0 game::ClonePedModelInfo  size=76  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 * game::ClonePedModelInfo(undefined4 param_1,int param_2)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined8 uVar5;
  
  puVar1 = SampCalloc(0x44,1);
  uVar5 = GetModelInfo(param_1);
  if ((undefined4 *)uVar5 != (undefined4 *)0x0) {
    iVar2 = IsPedModel((int)((ulonglong)uVar5 >> 0x20));
    if (iVar2 != 0) {
      puVar3 = (undefined4 *)uVar5;
      puVar4 = puVar1;
      for (iVar2 = 0x11; iVar2 != 0; iVar2 = iVar2 + -1) {
        *puVar4 = *puVar3;
        puVar3 = puVar3 + 1;
        puVar4 = puVar4 + 1;
      }
      *(undefined4 **)(PTR_DAT_10114af0 + param_2 * 4) = puVar1;
      return puVar1;
    }
  }
  return (undefined4 *)0x0;
}

/* ---- 100a7240 game::CloneAtomicModelInfo  size=91  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 * game::CloneAtomicModelInfo(undefined4 param_1,int param_2)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 *puVar4;
  
  puVar2 = *(undefined4 **)(PTR_DAT_10114af0 + param_2 * 4);
  if (puVar2 == (undefined4 *)0x0) {
    puVar1 = SampCalloc(0x20,1);
    puVar2 = (undefined4 *)GetModelInfo(param_1);
    if (puVar2 != (undefined4 *)0x0) {
      iVar3 = ModelHasDrawDist(puVar2);
      if (iVar3 != 0) {
        puVar4 = puVar1;
        for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
          *puVar4 = *puVar2;
          puVar2 = puVar2 + 1;
          puVar4 = puVar4 + 1;
        }
        *(undefined4 **)(PTR_DAT_10114af0 + param_2 * 4) = puVar1;
        return puVar1;
      }
    }
    puVar2 = (undefined4 *)0x0;
  }
  return puVar2;
}

/* ---- 100a72a0 game::FreeCustomModelInfo  size=41  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::FreeCustomModelInfo(int param_1)

{
  if (*(void **)(PTR_DAT_10114af0 + param_1 * 4) != (void *)0x0) {
    crt::free(*(void **)(PTR_DAT_10114af0 + param_1 * 4));
    *(undefined4 *)(PTR_DAT_10114af0 + param_1 * 4) = 0;
  }
  return;
}

/* ---- 100a72d0 game::LoadModelTxd  size=100  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::LoadModelTxd(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  
  iVar1 = TxdFindSlot(param_2);
  if (iVar1 == -1) {
    iVar1 = TxdAddSlot(param_2);
    iVar2 = FileExists(param_3);
    if (iVar2 == 0) {
      return 0;
    }
    TxdLoad(iVar1,param_3);
  }
  SetModelTxd(param_1,iVar1);
  TxdPushCurrent();
  TxdSetCurrent(iVar1);
  return 1;
}

/* ---- 100a7340 game::LoadCustomPedModel  size=81  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4
game::LoadCustomPedModel
          (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
          undefined4 param_5)

{
  char cVar1;
  int iVar2;
  
  iVar2 = ClonePedModelInfo(param_1,param_2);
  if (iVar2 != 0) {
    cVar1 = LoadModelTxd(param_2,param_3,param_5);
    if (cVar1 != '\0') {
      iVar2 = rw::LoadClumpFromMemory(param_4);
      if (iVar2 != 0) {
        Unk_100B3D40(param_2,iVar2);
        return 1;
      }
    }
  }
  return 0;
}

/* ---- 100a73a0 game::LoadCustomObjectModel  size=133  callers=1  [reversed] ----
 * strings: '[error] Failed to load model ID: %d'; '[error] Failed to load texture for model ID: %d'
 */
/* samp-re: reversed */

undefined4
game::LoadCustomObjectModel
          (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
          undefined4 param_5)

{
  char cVar1;
  int iVar2;
  
  DAT_101a2300 = param_2;
  iVar2 = CloneAtomicModelInfo(param_1,param_2);
  if (iVar2 != 0) {
    cVar1 = LoadModelTxd(param_2,param_3,param_5);
    if (cVar1 == '\0') {
      if (g_pChat != 0) {
        CChat::AddInfoMessage(g_pChat,"[error] Failed to load texture for model ID: %d",param_2);
      }
    }
    else {
      iVar2 = rw::LoadAtomicFromMemory(param_4,param_2);
      if (iVar2 != 0) {
        return 1;
      }
      if (g_pChat != 0) {
        CChat::AddInfoMessage(g_pChat,"[error] Failed to load model ID: %d",param_2);
        return 0;
      }
    }
  }
  return 0;
}

/* ---- 100a7430 game::ReadCustomCollision  size=201  callers=0  [reversed] ----
 * strings: '[Error] not a COL3 collision'; '[Error] model loader failed to load col.'; '[Error] model loader failed to allocated a new col.'
 */
/* samp-re: reversed */

undefined4 game::ReadCustomCollision(undefined4 param_1,uint param_2)

{
  int *_Memory;
  int iVar1;
  int iVar2;
  char *pcVar3;
  
  if (0x40000 < param_2) {
    return 0;
  }
  _Memory = SampCalloc(1,param_2);
  rw::StreamRead(param_1,_Memory,param_2);
  if (*_Memory != 0x334c4f43) {
    if (g_pChat != 0) {
      CChat::AddInfoMessage(g_pChat,"[Error] not a COL3 collision");
    }
    crt::free(_Memory);
    return 0;
  }
  iVar1 = Unk_100B5FC0();
  if (iVar1 == 0) {
    if (g_pChat == 0) goto LAB_100a74ea;
    pcVar3 = "[Error] model loader failed to allocated a new col.";
  }
  else {
    iVar2 = Unk_100B5FF0(_Memory,param_2,iVar1);
    if (iVar2 != 0) {
      Unk_100B3DA0(DAT_101a2300,iVar1);
      crt::free(_Memory);
      return 1;
    }
    if (g_pChat == 0) goto LAB_100a74ea;
    pcVar3 = "[Error] model loader failed to load col.";
  }
  CChat::AddInfoMessage(g_pChat,pcVar3);
LAB_100a74ea:
  crt::free(_Memory);
  return 0;
}

/* ---- 100a7500 game::RegisterCollisionChunk  size=29  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::RegisterCollisionChunk(void)

{
  rw::Unk_100B1910(0x253f2ff);
  rw::Unk_100B1970(0x253f2ff,ReadCustomCollision);
  return;
}

/* ---- 100a7520 CObject::AddToWorldV  size=22  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CObject::AddToWorldV(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x40);
  if ((piVar1 != (int *)0x0) && (*piVar1 != 0x863c40)) {
    game::WorldAdd(piVar1);
  }
  return;
}

/* ---- 100a7540 CObject::Unk_100A7540  size=38  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CObject::Unk_100A7540(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x40);
  if ((((piVar1 != (int *)0x0) && (*piVar1 != 0x863c40)) && (piVar1[6] != 0)) &&
     (*(char *)(in_ECX + 0x48) != '\0')) {
    return 1;
  }
  return 0;
}

/* ---- 100a7570 CObject::RemoveFromWorldV  size=22  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CObject::RemoveFromWorldV(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x40);
  if ((piVar1 != (int *)0x0) && (*piVar1 != 0x863c40)) {
    game::WorldRemove(piVar1);
  }
  return;
}

/* ---- 100a7590 CObject::Unk_100A7590  size=296  callers=2  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CObject::Unk_100A7590(void)

{
  int in_ECX;
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 auStack_4c [6];
  undefined4 uStack_34;
  undefined4 *puStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 *puStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 *local_18;
  undefined4 local_14;
  undefined4 *local_10;
  
  if ((*(short *)(in_ECX + 0xc0) != -1) && (*(char *)(in_ECX + 0xda) == '\0')) {
    local_10 = &DAT_101a2308;
    local_14 = 0x100a75bc;
    CEntity::GetMatrix();
    DAT_101a2308 = *(undefined4 *)(in_ECX + 0x11b);
    DAT_101a230c = *(undefined4 *)(in_ECX + 0x11f);
    _DAT_101a2310 = *(undefined4 *)(in_ECX + 0x123);
    _DAT_101a2318 = *(undefined4 *)(in_ECX + 299);
    _DAT_101a231c = *(undefined4 *)(in_ECX + 0x12f);
    _DAT_101a2320 = *(undefined4 *)(in_ECX + 0x133);
    _DAT_101a2328 = *(undefined4 *)(in_ECX + 0x13b);
    _DAT_101a232c = *(undefined4 *)(in_ECX + 0x13f);
    _DAT_101a2330 = *(undefined4 *)(in_ECX + 0x143);
    local_10 = *(undefined4 **)(in_ECX + 0xce);
    local_14 = 0;
    local_18 = &DAT_101a2308;
    uStack_1c = 0x100a762c;
    game::RotateMatrixAxis();
    uStack_1c = *(undefined4 *)(in_ECX + 0xd2);
    uStack_20 = 1;
    puStack_24 = &DAT_101a2308;
    uStack_28 = 0x100a763f;
    game::RotateMatrixAxis();
    uStack_28 = *(undefined4 *)(in_ECX + 0xd6);
    uStack_2c = 2;
    puStack_30 = &DAT_101a2308;
    uStack_34 = 0x100a7652;
    game::RotateMatrixAxis();
    puVar2 = &DAT_101a2308;
    puVar3 = auStack_4c;
    for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar3 = *puVar2;
      puVar2 = puVar2 + 1;
      puVar3 = puVar3 + 1;
    }
    CEntity::SetMatrix();
    local_18 = (undefined4 *)DAT_101a2354;
    local_14 = DAT_101a2358;
    local_10 = (undefined4 *)DAT_101a235c;
    uStack_1c = 0x100a7690;
    CEntity::SetTurnSpeedVector();
    local_18 = (undefined4 *)DAT_101a2354;
    local_14 = DAT_101a2358;
    local_10 = (undefined4 *)DAT_101a235c;
    uStack_1c = 0x100a76b4;
    CEntity::SetMoveSpeedVector();
  }
  return;
}

/* ---- 100a76c0 CObject::IsInTimeWindow  size=102  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int CObject::IsInTimeWindow(void)

{
  byte bVar1;
  byte bVar2;
  undefined4 in_EAX;
  uint3 uVar3;
  uint3 extraout_var;
  int in_ECX;
  byte bVar4;
  undefined4 uStack_4;
  
  uVar3 = (uint3)((uint)in_EAX >> 8);
  uStack_4 = (uint)((uint3)in_ECX & 0xffff);
  if (*(char *)(in_ECX + 0x1199) != '\0') {
    bVar4 = 0;
    if (g_pGame != 0) {
      CGame::GetWorldTime((int)&uStack_4 + 2,(int)&uStack_4 + 3);
      uVar3 = extraout_var;
      bVar4 = uStack_4._2_1_;
    }
    bVar1 = *(byte *)(in_ECX + 0x119b);
    bVar2 = *(byte *)(in_ECX + 0x119a);
    if (bVar2 < bVar1) {
      if ((bVar2 <= bVar4) && (bVar4 < bVar1)) {
        return CONCAT31(uVar3,1);
      }
    }
    else if ((bVar1 < bVar2) && ((bVar2 <= bVar4 || (bVar4 < bVar1)))) {
      return CONCAT31(uVar3,1);
    }
  }
  return (uint)uVar3 << 8;
}

/* ---- 100a7730 CObject::GetDistanceToTarget  size=58  callers=1  [reversed] ----
 */
/* samp-re: reversed */

float10 CObject::GetDistanceToTarget(int param_1)

{
  int in_ECX;
  float10 fVar1;
  float10 fVar2;
  float10 fVar3;
  
  fVar1 = (float10)*(float *)(param_1 + 0x38) - (float10)*(float *)(in_ECX + 0x113);
  fVar2 = (float10)*(float *)(param_1 + 0x34) - (float10)*(float *)(in_ECX + 0x10f);
  fVar3 = (float10)*(float *)(param_1 + 0x30) - (float10)*(float *)(in_ECX + 0x10b);
  return SQRT(fVar1 * fVar1 + fVar2 * fVar2 + fVar3 * fVar3);
}

/* ---- 100a7770 CObject::AngleDifference  size=34  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CObject::AngleDifference(float param_1,undefined4 param_2)

{
  float10 fVar1;
  
  fVar1 = (float10)game::NormalizeAngle(param_2);
  game::NormalizeAngle((float)(fVar1 - (float10)param_1));
  return;
}

/* ---- 100a77a0 CObject::StopMoving  size=105  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CObject::StopMoving(void)

{
  int in_ECX;
  
  CEntity::SetMoveSpeedVector(0,0,0);
  CEntity::SetTurnSpeedVector(0,0,0);
  *(byte *)(in_ECX + 0x1af) = *(byte *)(in_ECX + 0x1af) & 0xfe;
  return;
}

/* ---- 100a7810 CObject::SetRotation  size=98  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CObject::SetRotation(float *param_1)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x40) != 0) {
    iVar1 = game::GetObjectFromHandle(*(undefined4 *)(in_ECX + 0x44));
    if (iVar1 != 0) {
      game::ScriptCommand(&DAT_100eccac,*(undefined4 *)(in_ECX + 0x44),(double)*param_1,
                          (double)param_1[1],(double)param_1[2]);
      *(float *)(in_ECX + 0xad) = *param_1;
      *(float *)(in_ECX + 0xb1) = param_1[1];
      *(float *)(in_ECX + 0xb5) = param_1[2];
    }
  }
  return;
}

/* ---- 100a7880 CObject::SetAttachedVehicle  size=129  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObject::SetAttachedVehicle(short param_1,undefined4 *param_2,undefined4 *param_3)

{
  int in_ECX;
  
  if (param_1 == -1) {
    *(undefined2 *)(in_ECX + 0xbe) = 0xffff;
    *(undefined4 *)(in_ECX + 0xc2) = 0;
    *(undefined4 *)(in_ECX + 0xc6) = 0;
    *(undefined4 *)(in_ECX + 0xca) = 0;
    *(undefined4 *)(in_ECX + 0xce) = 0;
    *(undefined4 *)(in_ECX + 0xd2) = 0;
    *(undefined4 *)(in_ECX + 0xd6) = 0;
    return;
  }
  *(short *)(in_ECX + 0xbe) = param_1;
  *(undefined4 *)(in_ECX + 0xc2) = *param_2;
  *(undefined4 *)(in_ECX + 0xc6) = param_2[1];
  *(undefined4 *)(in_ECX + 0xca) = param_2[2];
  *(undefined4 *)(in_ECX + 0xce) = *param_3;
  *(undefined4 *)(in_ECX + 0xd2) = param_3[1];
  *(undefined4 *)(in_ECX + 0xd6) = param_3[2];
  return;
}

/* ---- 100a7910 CObject::SetAttachedObject  size=146  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObject::SetAttachedObject
               (short param_1,undefined4 *param_2,undefined4 *param_3,undefined1 param_4)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (param_1 == -1) {
    *(undefined2 *)(in_ECX + 0xc0) = 0xffff;
    *(undefined4 *)(in_ECX + 0xc2) = 0;
    *(undefined4 *)(in_ECX + 0xc6) = 0;
    *(undefined4 *)(in_ECX + 0xca) = 0;
    *(undefined4 *)(in_ECX + 0xce) = 0;
    *(undefined4 *)(in_ECX + 0xd2) = 0;
    *(undefined1 *)(in_ECX + 0xda) = 1;
    *(undefined4 *)(in_ECX + 0xd6) = 0;
    return;
  }
  *(short *)(in_ECX + 0xc0) = param_1;
  *(undefined4 *)(in_ECX + 0xc2) = *param_2;
  *(undefined4 *)(in_ECX + 0xc6) = param_2[1];
  *(undefined4 *)(in_ECX + 0xca) = param_2[2];
  *(undefined4 *)(in_ECX + 0xce) = *param_3;
  *(undefined4 *)(in_ECX + 0xd2) = param_3[1];
  uVar1 = param_3[2];
  *(undefined1 *)(in_ECX + 0xda) = param_4;
  *(undefined4 *)(in_ECX + 0xd6) = uVar1;
  return;
}

/* ---- 100a79b0 CObject::AttachToVehicle  size=115  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObject::AttachToVehicle(int param_1)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = game::ScriptCommand(&DAT_100eccd4,*(undefined4 *)(in_ECX + 0x44));
  if (iVar1 == 0) {
    game::ScriptCommand(&DAT_100eccc0,*(undefined4 *)(in_ECX + 0x44),*(undefined4 *)(param_1 + 0x44)
                        ,(double)*(float *)(in_ECX + 0xc2),(double)*(float *)(in_ECX + 0xc6),
                        (double)*(float *)(in_ECX + 0xca),(double)*(float *)(in_ECX + 0xce),
                        (double)*(float *)(in_ECX + 0xd2),(double)*(float *)(in_ECX + 0xd6));
  }
  return;
}

/* ---- 100a7a30 CObject::AttachToObject  size=115  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObject::AttachToObject(int param_1)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = game::ScriptCommand(&DAT_100eccd4,*(undefined4 *)(in_ECX + 0x44));
  if (iVar1 == 0) {
    game::ScriptCommand(&DAT_100ecce8,*(undefined4 *)(in_ECX + 0x44),*(undefined4 *)(param_1 + 0x44)
                        ,(double)*(float *)(in_ECX + 0xc2),(double)*(float *)(in_ECX + 0xc6),
                        (double)*(float *)(in_ECX + 0xca),(double)*(float *)(in_ECX + 0xce),
                        (double)*(float *)(in_ECX + 0xd2),(double)*(float *)(in_ECX + 0xd6));
  }
  return;
}

/* ---- 100a7ab0 CObject::Unk_100A7AB0  size=121  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CObject::Unk_100A7AB0(int param_1,undefined4 *param_2,float *param_3)

{
  int in_ECX;
  
  if ((*(int *)(in_ECX + 0x40) != 0) && (param_1 != 0)) {
    (*(code *)0x54d570)(param_1,*param_2,param_2[1],param_2[2],*param_3 * 0.017453292,
                        param_3[1] * 0.017453292,param_3[2] * 0.017453292);
  }
  return;
}

/* ---- 100a7b30 CObject::SetRotationMatrix  size=255  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObject::SetRotationMatrix(float param_1,float param_2,float param_3)

{
  float fVar1;
  float fVar2;
  int in_ECX;
  float10 fVar3;
  float10 fVar4;
  float10 fVar5;
  float10 fVar6;
  float10 fVar7;
  
  *(float *)(in_ECX + 0xad) = param_1;
  *(float *)(in_ECX + 0xb1) = param_2;
  *(float *)(in_ECX + 0xb5) = param_3;
  fVar3 = (float10)fcos((float10)param_1 * (float10)0.017453292);
  fVar1 = (float)fVar3;
  fVar3 = (float10)fsin((float10)param_1 * (float10)0.017453292);
  fVar4 = (float10)fcos((float10)(param_2 * 0.017453292));
  fVar5 = (float10)fsin((float10)(param_2 * 0.017453292));
  fVar6 = (float10)fcos((float10)(param_3 * 0.017453292));
  fVar7 = (float10)fsin((float10)(param_3 * 0.017453292));
  fVar2 = (float)fVar7;
  *(float *)(in_ECX + 0xdb) = (float)(fVar6 * fVar4 - fVar7 * fVar3 * fVar5);
  *(float *)(in_ECX + 0xdf) =
       (float)((float10)fVar2 * fVar4 + (float10)(float)(fVar6 * fVar3) * fVar5);
  *(float *)(in_ECX + 0xe3) = (float)-(fVar5 * (float10)fVar1);
  *(float *)(in_ECX + 0xeb) = -(fVar2 * fVar1);
  *(float *)(in_ECX + 0xef) = (float)(fVar6 * (float10)fVar1);
  *(float *)(in_ECX + 0xf3) = (float)fVar3;
  *(float *)(in_ECX + 0xfb) = (float)(fVar6 * fVar5 + fVar7 * fVar3 * fVar4);
  *(float *)(in_ECX + 0xff) =
       (float)((float10)fVar2 * fVar5 - (float10)(float)(fVar6 * fVar3) * fVar4);
  *(float *)(in_ECX + 0x103) = (float)(fVar4 * (float10)fVar1);
  return;
}

/* ---- 100a7c30 CObject::Unk_100A7C30  size=105  callers=1  [reversed] ----
 */
/* samp-re: reversed */

byte CObject::Unk_100A7C30(void)

{
  ushort uVar1;
  int iVar2;
  int in_ECX;
  
  uVar1 = *(ushort *)(in_ECX + 0xc0);
  if (uVar1 == 0xffff) {
    if (*(short *)(in_ECX + 0xbe) == -1) {
      return *(byte *)(in_ECX + 0x1af) & 1;
    }
  }
  else if ((((g_pNetGame == 0) ||
            (iVar2 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14), iVar2 == 0)) || (1000 < uVar1))
          || (((*(int *)(iVar2 + 4 + (uint)uVar1 * 4) == 0 ||
               (iVar2 = *(int *)(iVar2 + 0xfa4 + (uint)uVar1 * 4), iVar2 == 0)) ||
              ((*(byte *)(iVar2 + 0x1af) & 1) == 0)))) {
    return 0;
  }
  return 1;
}

/* ---- 100a7ca0 CObject::SetMaterial  size=374  callers=3  [reversed] ----
 * strings: 'blanktex'; 'blanktex'; 'blanktex'; 'blanktex'
 */
/* samp-re: reversed */

void CObject::SetMaterial
               (int param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5)

{
  short sVar1;
  int iVar2;
  undefined4 uVar3;
  int in_ECX;
  int iVar4;
  
  if ((param_2 < 0x11) &&
     ((iVar4 = 0, param_1 < 1 || (iVar2 = game::IsValidModel(param_1), iVar2 != 0)))) {
    iVar2 = *(int *)(in_ECX + 0x217 + param_2 * 4);
    if (iVar2 != 0) {
      game::TextureDestroy(iVar2);
      *(undefined4 *)(in_ECX + 0x217 + param_2 * 4) = 0;
      if (*(int *)(in_ECX + 0x110b + param_2 * 4) != 0) {
        *(undefined4 *)(in_ECX + 0x110b + param_2 * 4) = 0;
      }
    }
    if (param_1 < 1) {
      if (param_1 == 0) {
        if (DAT_101a2350 == 0) {
          game::TextureLoadTxd("blanktex","blanktex",1);
          DAT_101a2350 = game::TextureRead("blanktex","blanktex");
        }
        *(int *)(in_ECX + 0x217 + param_2 * 4) = DAT_101a2350;
      }
    }
    else {
      iVar2 = CGame::IsModelLoaded(param_1);
      if (iVar2 == 0) {
        CGame::RequestModel(param_1,2);
        CGame::LoadRequestedModels();
        iVar2 = CGame::IsModelLoaded(param_1);
        while (iVar2 == 0) {
          iVar4 = iVar4 + 1;
          if (0xfa < iVar4) {
            *(undefined4 *)(in_ECX + 0x217 + param_2 * 4) = 0;
            goto LAB_100a7d7a;
          }
          Sleep(2);
          iVar2 = CGame::IsModelLoaded(param_1);
        }
      }
      uVar3 = game::TextureRead(param_3,param_4);
      *(undefined4 *)(in_ECX + 0x217 + param_2 * 4) = uVar3;
LAB_100a7d7a:
      sVar1 = game::GetModelRefCount(param_1);
      if ((sVar1 == 0) && (iVar4 = CGame::IsModelLoaded(param_1), iVar4 != 0)) {
        CGame::ReleaseModel(param_1,0);
      }
    }
    *(undefined4 *)(in_ECX + 599 + param_2 * 4) = param_5;
    *(undefined4 *)(in_ECX + 0x2db + param_2 * 4) = 1;
    *(undefined4 *)(in_ECX + 0x118b) = 1;
  }
  return;
}

/* ---- 100a7e20 CObject::SetMaterialText  size=388  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CObject::SetMaterialText
               (int param_1,char *param_2,undefined1 param_3,char *param_4,undefined1 param_5,
               char param_6,undefined4 param_7,undefined4 param_8,undefined1 param_9)

{
  char cVar1;
  int *piVar2;
  void *_Memory;
  undefined4 uVar3;
  int iVar4;
  char *pcVar5;
  int in_ECX;
  int iVar6;
  
  if (param_1 < 0x11) {
    iVar4 = *(int *)(in_ECX + 0x217 + param_1 * 4);
    if (iVar4 != 0) {
      game::TextureDestroy(iVar4);
      *(undefined4 *)(in_ECX + 0x217 + param_1 * 4) = 0;
      if (*(int *)(in_ECX + 0x110b + param_1 * 4) != 0) {
        *(undefined4 *)(in_ECX + 0x110b + param_1 * 4) = 0;
      }
    }
    piVar2 = *(int **)(in_ECX + 0x114b + param_1 * 4);
    if (piVar2 != (int *)0x0) {
      (**(code **)(*piVar2 + 8))(piVar2);
      *(undefined4 *)(in_ECX + 0x114b + param_1 * 4) = 0;
      *(undefined4 *)(in_ECX + 0x31b + param_1 * 4) = 0;
    }
    _Memory = *(void **)(in_ECX + 0x10cb + param_1 * 4);
    if (_Memory != (void *)0x0) {
      crt::free(_Memory);
      *(undefined4 *)(in_ECX + 0x10cb + param_1 * 4) = 0;
    }
    uVar3 = rw::RasterCreate(2,2,0,0);
    iVar4 = rw::TextureCreate(uVar3);
    *(int *)(in_ECX + 0x217 + param_1 * 4) = iVar4;
    if (iVar4 != 0) {
      *(int *)(iVar4 + 0x50) = *(int *)(iVar4 + 0x50) + 1;
      pcVar5 = param_2;
      do {
        cVar1 = *pcVar5;
        pcVar5 = pcVar5 + 1;
      } while (cVar1 != '\0');
      pcVar5 = SampCalloc(1,(size_t)(pcVar5 + (1 - (int)(param_2 + 1))));
      *(char **)(in_ECX + 0x10cb + param_1 * 4) = pcVar5;
      do {
        cVar1 = *param_2;
        param_2 = param_2 + 1;
        *pcVar5 = cVar1;
        pcVar5 = pcVar5 + 1;
      } while (cVar1 != '\0');
      iVar4 = param_1 * 0xd7 + in_ECX;
      *(char *)((param_1 + 4) * 0xd7 + in_ECX) = (char)param_1;
      *(undefined1 *)(iVar4 + 0x3e5) = param_3;
      iVar6 = (iVar4 + 0x3e6) - (int)param_4;
      do {
        cVar1 = *param_4;
        param_4[iVar6] = cVar1;
        param_4 = param_4 + 1;
      } while (cVar1 != '\0');
      *(undefined1 *)(iVar4 + 0x427) = param_5;
      *(bool *)(iVar4 + 0x428) = param_6 != '\0';
      *(undefined4 *)(iVar4 + 0x429) = param_7;
      *(undefined4 *)(iVar4 + 0x42d) = param_8;
      *(undefined1 *)(iVar4 + 0x431) = param_9;
      *(undefined4 *)(in_ECX + 599 + param_1 * 4) = 0;
      *(undefined4 *)(in_ECX + 0x2db + param_1 * 4) = 2;
      iVar4 = **(int **)(in_ECX + 0x217 + param_1 * 4);
      if (iVar4 != 0) {
        uVar3 = rw::RasterToD3DTexture(iVar4);
        *(undefined4 *)(in_ECX + 0x110b + param_1 * 4) = uVar3;
      }
      *(undefined4 *)(in_ECX + 0x118b) = 1;
    }
  }
  return;
}

/* ---- 100a7fb0 CObject::ApplyAtomicMaterials  size=646  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CObject::ApplyAtomicMaterials(char *param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  int iStack_10;
  int iStack_c;
  
  iVar2 = param_2;
  if (((*param_1 == '\x01') && (*(int *)(param_1 + 0x18) != 0)) && (param_2 != 0)) {
    param_2 = *(int *)(*(int *)(param_1 + 0x18) + 0x24);
    if (0x10 < param_2) {
      param_2 = 0x10;
    }
    iStack_10 = 0;
    if (3 < param_2) {
      iStack_c = (param_2 - 4U >> 2) + 1;
      iStack_10 = iStack_c * 4;
      piVar3 = (int *)(iVar2 + 599);
      do {
        piVar1 = *(int **)((int)piVar3 + *(int *)(*(int *)(param_1 + 0x18) + 0x20) + (-599 - iVar2))
        ;
        if (piVar1 != (int *)0x0) {
          if (piVar3[-0x10] != 0) {
            *piVar1 = piVar3[-0x10];
            *(undefined4 *)(iVar2 + 0x1cb) = 1;
          }
          if (*piVar3 != 0) {
            *(uint *)(*(int *)(param_1 + 0x18) + 8) = *(uint *)(*(int *)(param_1 + 0x18) + 8) | 0x40
            ;
            *(uint *)(*(int *)(param_1 + 0x18) + 8) =
                 *(uint *)(*(int *)(param_1 + 0x18) + 8) & 0xfffffff7;
            piVar1[3] = 0x3f800000;
            piVar1[4] = 0;
            piVar1[5] = 0x3f800000;
            piVar1[1] = *piVar3;
            *(undefined4 *)(iVar2 + 0x1cf) = 1;
          }
        }
        piVar1 = *(int **)((int)piVar3 +
                          *(int *)(*(int *)(param_1 + 0x18) + 0x20) + 4 + (-599 - iVar2));
        if (piVar1 != (int *)0x0) {
          if (piVar3[-0xf] != 0) {
            *piVar1 = piVar3[-0xf];
            *(undefined4 *)(iVar2 + 0x1cb) = 1;
          }
          if (piVar3[1] != 0) {
            *(uint *)(*(int *)(param_1 + 0x18) + 8) = *(uint *)(*(int *)(param_1 + 0x18) + 8) | 0x40
            ;
            *(uint *)(*(int *)(param_1 + 0x18) + 8) =
                 *(uint *)(*(int *)(param_1 + 0x18) + 8) & 0xfffffff7;
            piVar1[3] = 0x3f800000;
            piVar1[4] = 0;
            piVar1[5] = 0x3f800000;
            piVar1[1] = piVar3[1];
            *(undefined4 *)(iVar2 + 0x1cf) = 1;
          }
        }
        piVar1 = *(int **)(*(int *)(*(int *)(param_1 + 0x18) + 0x20) + (-0x24f - iVar2) +
                          (int)piVar3);
        if (piVar1 != (int *)0x0) {
          if (piVar3[-0xe] != 0) {
            *piVar1 = piVar3[-0xe];
            *(undefined4 *)(iVar2 + 0x1cb) = 1;
          }
          if (piVar3[2] != 0) {
            *(uint *)(*(int *)(param_1 + 0x18) + 8) = *(uint *)(*(int *)(param_1 + 0x18) + 8) | 0x40
            ;
            *(uint *)(*(int *)(param_1 + 0x18) + 8) =
                 *(uint *)(*(int *)(param_1 + 0x18) + 8) & 0xfffffff7;
            piVar1[3] = 0x3f800000;
            piVar1[4] = 0;
            piVar1[5] = 0x3f800000;
            piVar1[1] = piVar3[2];
            *(undefined4 *)(iVar2 + 0x1cf) = 1;
          }
        }
        piVar1 = *(int **)(*(int *)(*(int *)(param_1 + 0x18) + 0x20) + (-0x24b - iVar2) +
                          (int)piVar3);
        if (piVar1 != (int *)0x0) {
          if (piVar3[-0xd] != 0) {
            *piVar1 = piVar3[-0xd];
            *(undefined4 *)(iVar2 + 0x1cb) = 1;
          }
          if (piVar3[3] != 0) {
            *(uint *)(*(int *)(param_1 + 0x18) + 8) = *(uint *)(*(int *)(param_1 + 0x18) + 8) | 0x40
            ;
            *(uint *)(*(int *)(param_1 + 0x18) + 8) =
                 *(uint *)(*(int *)(param_1 + 0x18) + 8) & 0xfffffff7;
            piVar1[3] = 0x3f800000;
            piVar1[4] = 0;
            piVar1[5] = 0x3f800000;
            piVar1[1] = piVar3[3];
            *(undefined4 *)(iVar2 + 0x1cf) = 1;
          }
        }
        piVar3 = piVar3 + 4;
        iStack_c = iStack_c + -1;
      } while (iStack_c != 0);
    }
    if (iStack_10 < param_2) {
      piVar3 = (int *)(iVar2 + 599 + iStack_10 * 4);
      param_2 = param_2 - iStack_10;
      do {
        piVar1 = *(int **)((int)piVar3 + (-599 - iVar2) + *(int *)(*(int *)(param_1 + 0x18) + 0x20))
        ;
        if (piVar1 != (int *)0x0) {
          if (piVar3[-0x10] != 0) {
            *piVar1 = piVar3[-0x10];
            *(undefined4 *)(iVar2 + 0x1cb) = 1;
          }
          if (*piVar3 != 0) {
            *(uint *)(*(int *)(param_1 + 0x18) + 8) = *(uint *)(*(int *)(param_1 + 0x18) + 8) | 0x40
            ;
            *(uint *)(*(int *)(param_1 + 0x18) + 8) =
                 *(uint *)(*(int *)(param_1 + 0x18) + 8) & 0xfffffff7;
            piVar1[3] = 0x3f800000;
            piVar1[4] = 0;
            piVar1[5] = 0x3f800000;
            piVar1[1] = *piVar3;
            *(undefined4 *)(iVar2 + 0x1cf) = 1;
          }
        }
        piVar3 = piVar3 + 1;
        param_2 = param_2 + -1;
      } while (param_2 != 0);
    }
  }
  return;
}

/* ---- 100a8240 CObject::SaveAtomicMaterials  size=118  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CObject::SaveAtomicMaterials(char *param_1,int param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  
  if (((*param_1 == '\x01') && (iVar1 = *(int *)(param_1 + 0x18), iVar1 != 0)) && (param_2 != 0)) {
    iVar4 = *(int *)(iVar1 + 0x24);
    if (0x10 < iVar4) {
      iVar4 = 0x10;
    }
    *(undefined4 *)(param_2 + 0x2d7) = *(undefined4 *)(iVar1 + 8);
    if (0 < iVar4) {
      puVar3 = (undefined4 *)(param_2 + 0x297);
      do {
        puVar2 = *(undefined4 **)
                  (*(int *)(*(int *)(param_1 + 0x18) + 0x20) + (-0x297 - param_2) + (int)puVar3);
        if (puVar2 != (undefined4 *)0x0) {
          puVar3[-0x30] = *puVar2;
          *puVar3 = puVar2[1];
        }
        puVar3 = puVar3 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
    *(undefined4 *)(param_2 + 0x1c7) = 1;
  }
  return;
}

/* ---- 100a82c0 CObject::RestoreAtomicMaterials  size=168  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CObject::RestoreAtomicMaterials(char *param_1,int param_2)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  
  if (((*param_1 == '\x01') && (*(int *)(param_1 + 0x18) != 0)) && (param_2 != 0)) {
    iVar3 = *(int *)(*(int *)(param_1 + 0x18) + 0x24);
    if (0x10 < iVar3) {
      iVar3 = 0x10;
    }
    if (0 < iVar3) {
      piVar2 = (int *)(param_2 + 0x1d7);
      do {
        piVar1 = *(int **)(*(int *)(*(int *)(param_1 + 0x18) + 0x20) + (-0x1d7 - param_2) +
                          (int)piVar2);
        if (piVar1 != (int *)0x0) {
          if ((piVar2[0x10] != 0) && (*piVar1 != *piVar2)) {
            *piVar1 = *piVar2;
          }
          if ((*(int *)(param_2 + 0x1cf) != 0) && (piVar2[0x20] != 0)) {
            piVar1[1] = piVar2[0x30];
          }
        }
        piVar2 = piVar2 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
    *(undefined4 *)(*(int *)(param_1 + 0x18) + 8) = *(undefined4 *)(param_2 + 0x2d7);
    *(undefined4 *)(param_2 + 0x1cf) = 0;
    *(undefined4 *)(param_2 + 0x1cb) = 0;
  }
  return;
}

/* ---- 100a8370 CObject::ProcessMaterials  size=125  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CObject::ProcessMaterials(void)

{
  int iVar1;
  int in_ECX;
  
  if ((*(int *)(in_ECX + 0x118b) != 0) && (iVar1 = CEntity::GetRwObject(), iVar1 != 0)) {
    if (*(int *)(in_ECX + 0x1d3) == iVar1) {
      DAT_101a2348 = 1;
      DAT_101a234c = in_ECX;
      if (*(int *)(iVar1 + 4) != 0) {
        rw::ClumpForAllAtomics(*(int *)(iVar1 + 4),ApplyAtomicMaterials);
      }
    }
    else {
      *(undefined4 *)(in_ECX + 0x1c7) = 0;
      if (*(int *)(iVar1 + 4) != 0) {
        rw::ClumpForAllAtomics(*(int *)(iVar1 + 4),SaveAtomicMaterials);
        *(int *)(in_ECX + 0x1d3) = iVar1;
        *(undefined4 *)(in_ECX + 0x118f) = 0;
        return;
      }
    }
  }
  return;
}

/* ---- 100a83f0 CObject::GetMaterialSize  size=387  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CObject::GetMaterialSize(undefined4 param_1,undefined4 *param_2,undefined4 *param_3)

{
  switch(param_1) {
  case 10:
    *param_2 = 0x20;
    *param_3 = 0x20;
    return 1;
  default:
    return 0;
  case 0x14:
    *param_2 = 0x40;
    *param_3 = 0x20;
    return 1;
  case 0x1e:
    *param_2 = 0x40;
    *param_3 = 0x40;
    return 1;
  case 0x28:
    *param_2 = 0x80;
    *param_3 = 0x20;
    return 1;
  case 0x32:
    *param_2 = 0x80;
    *param_3 = 0x40;
    return 1;
  case 0x3c:
    *param_2 = 0x80;
    *param_3 = 0x80;
    return 1;
  case 0x46:
    *param_2 = 0x100;
    *param_3 = 0x20;
    return 1;
  case 0x50:
    *param_2 = 0x100;
    *param_3 = 0x40;
    return 1;
  case 0x5a:
    *param_2 = 0x100;
    *param_3 = 0x80;
    return 1;
  case 100:
    *param_2 = 0x100;
    *param_3 = 0x100;
    return 1;
  case 0x6e:
    *param_2 = 0x200;
    *param_3 = 0x40;
    return 1;
  case 0x78:
    *param_2 = 0x200;
    *param_3 = 0x80;
    return 1;
  case 0x82:
    *param_2 = 0x200;
    *param_3 = 0x100;
    return 1;
  case 0x8c:
    *param_2 = 0x200;
    *param_3 = 0x200;
    return 1;
  }
}

/* ---- 100a8640 CObject::Unk_100A8640  size=53  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CObject::Unk_100A8640(void)

{
  int *piVar1;
  int in_ECX;
  int *piVar2;
  int iVar3;
  
  piVar2 = (int *)(in_ECX + 0x114b);
  iVar3 = 0x10;
  do {
    piVar1 = (int *)*piVar2;
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 8))(piVar1);
      *piVar2 = 0;
      piVar2[-0x38c] = 0;
    }
    piVar2 = piVar2 + 1;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  return;
}

/* ---- 100a8680 CObject::NopAtomicCallback  size=5  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CObject::NopAtomicCallback(undefined4 param_1)

{
  return param_1;
}

/* ---- 100a8690 CObject::Unk_100A8690  size=56  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CObject::Unk_100A8690(void)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = CEntity::GetRwObject();
  if (((iVar1 != 0) && (*(int *)(in_ECX + 0x1c3) == 0)) && (*(int *)(iVar1 + 4) != 0)) {
    rw::ClumpForAllAtomics(*(int *)(iVar1 + 4),NopAtomicCallback);
    *(undefined4 *)(in_ECX + 0x1c3) = 1;
  }
  return;
}

/* ---- 100a86d0 CObject::DeleteRwObject  size=53  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObject::DeleteRwObject(void)

{
  int iVar1;
  int in_ECX;
  int *piVar2;
  
  piVar2 = *(int **)(in_ECX + 0x40);
  if ((piVar2 != (int *)0x0) && (iVar1 = *piVar2, iVar1 != 0x863c40)) {
    (**(code **)(iVar1 + 0x44))(iVar1,piVar2);
    (*(code *)0x553260)(piVar2);
  }
  return;
}

/* ---- 100a8710 CObject::Unk_100A8710  size=33  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObject::Unk_100A8710(void)

{
  int iVar1;
  int in_ECX;
  
  if ((*(int **)(in_ECX + 0x40) != (int *)0x0) && (**(int **)(in_ECX + 0x40) != 0x863c40)) {
    iVar1 = game::GetModelInfo(*(undefined4 *)(in_ECX + 0x4e));
    if (iVar1 != 0) {
      *(uint *)(iVar1 + 0x12) = *(uint *)(iVar1 + 0x12) & 0xfffffffe;
    }
  }
  return;
}

/* ---- 100a8740 CObject::UpdateBoundCenter  size=107  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CObject::UpdateBoundCenter(void)

{
  int iVar1;
  int in_ECX;
  undefined1 local_4c [12];
  undefined1 local_40 [48];
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  if ((*(int **)(in_ECX + 0x40) != (int *)0x0) && (**(int **)(in_ECX + 0x40) != 0x863c40)) {
    CEntity::GetMatrix(local_40);
    iVar1 = game::GetModelBoundCenter(*(undefined4 *)(in_ECX + 0x4e),local_4c);
    if (iVar1 != 0) {
      game::ProjectPoint(in_ECX + 0x5c,local_40,local_4c);
      return;
    }
    *(undefined4 *)(in_ECX + 0x5c) = local_10;
    *(undefined4 *)(in_ECX + 0x60) = local_c;
    *(undefined4 *)(in_ECX + 100) = local_8;
  }
  return;
}

/* ---- 100a87b0 CObject::Unk_100A87B0  size=63  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CObject::Unk_100A87B0(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x40);
  if ((piVar1 != (int *)0x0) && (*piVar1 != 0x863c40)) {
    piVar1[7] = piVar1[7] | 0x10000000;
    (**(code **)(**(int **)(in_ECX + 0x40) + 0x4c))();
    *(undefined1 *)(in_ECX + 0x1194) = 1;
  }
  return;
}

/* ---- 100a87f0 CObject::Unk_100A87F0  size=65  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CObject::Unk_100A87F0(void)

{
  int iVar1;
  int in_ECX;
  
  if (((*(int **)(in_ECX + 0x40) != (int *)0x0) &&
      (iVar1 = **(int **)(in_ECX + 0x40), iVar1 != 0x863c40)) &&
     (*(char *)(in_ECX + 0x1194) != '\0')) {
    (**(code **)(iVar1 + 0x50))(1);
    *(undefined1 *)(in_ECX + 0x1194) = 0;
  }
  return;
}

/* ---- 100a8840 CObject::Unk_100A8840  size=55  callers=0  [reversed] ----
 */
/* samp-re: reversed */

uint CObject::Unk_100A8840(void)

{
  int iVar1;
  int *piVar2;
  int in_ECX;
  
  piVar2 = *(int **)(in_ECX + 0x40);
  if ((piVar2 != (int *)0x0) && (*piVar2 != 0x863c40)) {
    iVar1 = CEntity::GetRwObject();
    piVar2 = (int *)0x0;
    if (((iVar1 != 0) &&
        (((piVar2 = *(int **)(iVar1 + 4), piVar2 != (int *)0x0 && ((char)*piVar2 == '\x01')) &&
         (piVar2 = (int *)piVar2[6], piVar2 != (int *)0x0)))) && ((*(byte *)(piVar2 + 2) & 8) != 0))
    {
      return CONCAT31((int3)((uint)piVar2 >> 8),1);
    }
  }
  return (uint)piVar2 & 0xffffff00;
}

/* ---- 100a8880 CObject::CObject  size=792  callers=4  [reversed] ----
 */
/* samp-re: reversed */

void CObject::CObject(int param_1,float param_2,float param_3,float param_4)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *in_ECX;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  float10 fVar8;
  float in_stack_00000020;
  undefined1 uStack00000024;
  char in_stack_00000028;
  char in_stack_0000002c;
  undefined4 auStack_64 [6];
  undefined4 uStack_4c;
  undefined *puStack_48;
  int iStack_44;
  double local_40;
  double local_38;
  undefined8 local_30;
  int *piStack_28;
  int local_14 [2];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e4708;
  local_c = ExceptionList;
  puVar6 = in_ECX;
  ExceptionList = &local_c;
  for (iVar4 = 0xf; puVar6 = puVar6 + 1, iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar6 = 0;
  }
  *(undefined2 *)((int)in_ECX + 0xbe) = 0xffff;
  *(undefined2 *)(in_ECX + 0x30) = 0xffff;
  *(undefined1 *)((int)in_ECX + 0x1193) = uStack00000024;
  local_4 = 0;
  *in_ECX = &PTR_ScalarDelete_100ecd1c;
  local_14[0] = 0;
  in_ECX[0x10] = 0;
  in_ECX[0x11] = 0;
  *(undefined4 *)((int)in_ECX + 0xc2) = 0;
  *(undefined4 *)((int)in_ECX + 0xc6) = 0;
  *(undefined4 *)((int)in_ECX + 0xca) = 0;
  *(undefined4 *)((int)in_ECX + 0xce) = 0;
  *(undefined4 *)((int)in_ECX + 0xd2) = 0;
  *(undefined4 *)((int)in_ECX + 0xd6) = 0;
  *(undefined1 *)((int)in_ECX + 0xda) = 1;
  *(undefined1 *)(in_ECX + 0x6d) = 0;
  *(undefined1 *)(in_ECX + 0x465) = 0;
  *(undefined1 *)((int)in_ECX + 0xb9) = 0;
  *(undefined4 *)((int)in_ECX + 0xba) = 0;
  *(undefined1 *)((int)in_ECX + 0x53) = 0;
  *(undefined1 *)((int)in_ECX + 0x1199) = 0;
  *(undefined1 *)((int)in_ECX + 0x119a) = 0;
  *(undefined1 *)((int)in_ECX + 0x119b) = 0;
  if ((in_stack_00000028 != '\0') || (in_stack_0000002c != '\0')) {
    *(undefined1 *)((int)in_ECX + 0x1199) = 1;
    *(char *)((int)in_ECX + 0x119a) = in_stack_00000028;
    *(char *)((int)in_ECX + 0x119b) = in_stack_0000002c;
  }
  piStack_28 = (int *)param_1;
  local_30 = (double)CONCAT44(0x100a8967,(undefined4)local_30);
  iVar4 = game::IsValidModel();
  if (iVar4 == 0) {
    param_1 = 0x48c7;
  }
  local_30 = (double)CONCAT44(0x100a897d,(undefined4)local_30);
  piStack_28 = (int *)param_1;
  iVar4 = game::GetModelInfo();
  local_30 = (double)CONCAT44(0x100a8985,(undefined4)local_30);
  piStack_28 = (int *)param_1;
  bVar1 = game::GetModelFlags();
  *(byte *)(in_ECX + 0x1b) = bVar1 >> 1 & 1;
  if ((in_stack_00000020 != 0.0) && (iVar4 != 0)) {
    local_30 = (double)CONCAT44(0x100a89a9,(undefined4)local_30);
    piStack_28 = (int *)iVar4;
    iVar2 = game::ModelHasDrawDist();
    if (iVar2 != 0) {
      piStack_28 = (int *)in_stack_00000020;
      local_30 = (double)CONCAT44(iVar4,0x100a89b8);
      game::SetModelDrawDist();
    }
  }
  if (param_1 < 0) {
    piStack_28 = (int *)0x1;
    local_30 = 2.51341924093949e-307;
    game::UnprotectMemory();
    DAT_0046977f = 0x75;
  }
  piStack_28 = local_14;
  local_30 = (double)param_4;
  local_38 = (double)param_3;
  local_40 = (double)param_2;
  puStack_48 = &DAT_100ecc98;
  uStack_4c = 0x100a89fc;
  iStack_44 = param_1;
  game::ScriptCommand();
  if (param_1 < 0) {
    DAT_0046977f = 0x7d;
  }
  if (local_14[0] != 0) {
    piStack_28 = (int *)local_14[0];
    local_30 = (double)CONCAT44(0x100a8a1c,(undefined4)local_30);
    iVar2 = game::GetObjectFromHandle();
    if (iVar2 != 0) {
      piStack_28 = (int *)local_14[0];
      local_30 = (double)CONCAT44(0x100a8a2e,(undefined4)local_30);
      uVar3 = game::GetObjectFromHandle();
      in_ECX[0x10] = uVar3;
      in_ECX[0x11] = local_14[0];
      *(undefined1 *)(in_ECX + 0x12) = 1;
      *(undefined1 *)((int)in_ECX + 0x1af) = 0;
      in_ECX[0x6c] = 0;
      *(undefined1 *)((int)in_ECX + 0x1b6) = 0;
      *(undefined4 *)((int)in_ECX + 0x163) = 0;
      *(int *)((int)in_ECX + 0x4e) = param_1;
      local_30 = (double)CONCAT44(0x100a8a5d,(undefined4)local_30);
      piStack_28 = (int *)iVar4;
      iVar2 = game::ModelHasDrawDist();
      if (iVar2 == 0) {
        *(undefined1 *)((int)in_ECX + 0x52) = 0;
        in_ECX[0x15] = in_stack_00000020;
      }
      else {
        *(undefined1 *)((int)in_ECX + 0x52) = 1;
        local_30 = (double)CONCAT44(0x100a8a6b,(undefined4)local_30);
        piStack_28 = (int *)iVar4;
        fVar8 = (float10)game::GetModelDrawDist();
        in_ECX[0x15] = (float)fVar8;
      }
      local_30 = (double)CONCAT44(0x100a8a88,(undefined4)local_30);
      piStack_28 = (undefined4 *)((int)in_ECX + 0x11b);
      CEntity::GetMatrix();
      *(float *)((int)in_ECX + 0x14f) = param_3;
      *(float *)((int)in_ECX + 0x14b) = param_2;
      *(float *)((int)in_ECX + 0x153) = param_4;
      puVar6 = (undefined4 *)((int)in_ECX + 0x11b);
      puVar5 = auStack_64;
      for (iVar4 = 0x10; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar5 = *puVar6;
        puVar6 = puVar6 + 1;
        puVar5 = puVar5 + 1;
      }
      CEntity::SetMatrix();
      piStack_28 = (int *)&stack0x00000014;
      local_30 = (double)CONCAT44(0x100a8ac5,(undefined4)local_30);
      SetRotation();
      piStack_28 = (int *)0x100a8acc;
      CEntity::SetFlag80000000();
      piStack_28 = (int *)param_1;
      *(undefined1 *)((int)in_ECX + 0x49) = 0;
      *(undefined4 *)((int)in_ECX + 0x4a) = 0;
      local_30 = (double)CONCAT44(0x100a8adc,(undefined4)local_30);
      fVar8 = (float10)game::GetModelColRadius();
      in_ECX[0x16] = (float)fVar8;
      piStack_28 = (int *)0x100a8ae9;
      UpdateBoundCenter();
    }
  }
  *(undefined4 *)((int)in_ECX + 0x118f) = 0;
  *(undefined4 *)((int)in_ECX + 0x1c3) = 0;
  *(undefined4 *)((int)in_ECX + 0x118b) = 0;
  *(undefined4 *)((int)in_ECX + 0x1c7) = 0;
  *(undefined4 *)((int)in_ECX + 0x1d3) = 0;
  *(undefined4 *)((int)in_ECX + 0x1cb) = 0;
  *(undefined4 *)((int)in_ECX + 0x1cf) = 0;
  *(undefined4 *)((int)in_ECX + 0x2d7) = 0;
  *(undefined4 *)((int)in_ECX + 0x1195) = 0;
  puVar6 = (undefined4 *)((int)in_ECX + 0x35b);
  puVar5 = (undefined4 *)((int)in_ECX + 0x217);
  _uStack00000024 = 0x10;
  do {
    puVar5[-0x10] = 0;
    *puVar5 = 0;
    puVar5[0x10] = 0;
    puVar5[0x20] = 0;
    puVar5[0x31] = 0;
    puVar5[0x41] = 0;
    puVar7 = puVar6;
    for (iVar4 = 0x35; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar7 = 0;
      puVar7 = puVar7 + 1;
    }
    *(undefined2 *)puVar7 = 0;
    *(undefined1 *)((int)puVar7 + 2) = 0;
    puVar5[0x3ad] = 0;
    puVar5[0x3bd] = 0;
    puVar5[0x3cd] = 0;
    puVar6 = (undefined4 *)((int)puVar6 + 0xd7);
    puVar5 = puVar5 + 1;
    _uStack00000024 = _uStack00000024 + -1;
  } while (_uStack00000024 != 0);
  ExceptionList = local_c;
  return;
}

/* ---- 100a8ba0 CObject::~CObject  size=300  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObject::~CObject(void)

{
  int iVar1;
  short sVar2;
  int *piVar3;
  int iVar4;
  undefined4 *in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e4728;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  *in_ECX = &PTR_ScalarDelete_100ecd1c;
  local_4 = 0;
  piVar3 = (int *)game::GetObjectFromHandle(in_ECX[0x11]);
  in_ECX[0x10] = piVar3;
  if (((piVar3 == (int *)0x0) || (*piVar3 == 0x863c40)) || (DAT_1026e878 != 0)) goto LAB_100a8cb5;
  iVar4 = CEntity::GetRwObject();
  if (iVar4 != 0) {
    CEntity::CreateRwObject();
  }
  game::ScriptCommand(&DAT_100eccfc,in_ECX[0x11]);
  if (*(int *)((int)in_ECX + 0x4e) < 0) {
LAB_100a8c2b:
    CGame::ReleaseModel(*(undefined4 *)((int)in_ECX + 0x4e),0);
  }
  else {
    sVar2 = game::GetModelRefCount(*(int *)((int)in_ECX + 0x4e));
    if (sVar2 == 0) goto LAB_100a8c2b;
  }
  if (*(int *)((int)in_ECX + 0x118b) != 0) {
    Unk_100A8640();
    piVar3 = (int *)((int)in_ECX + 0x217);
    iVar4 = 0x10;
    do {
      iVar1 = *piVar3;
      if ((iVar1 != 0) && (iVar1 != DAT_101a2350)) {
        game::TextureDestroy(iVar1);
        *piVar3 = 0;
        if (piVar3[0x3bd] != 0) {
          piVar3[0x3bd] = 0;
        }
      }
      if ((void *)piVar3[0x3ad] != (void *)0x0) {
        crt::free((void *)piVar3[0x3ad]);
        piVar3[0x3ad] = 0;
      }
      piVar3 = piVar3 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
    if (DAT_101a234c == in_ECX) {
      DAT_101a234c = (undefined4 *)0x0;
      DAT_101a2348 = 0;
    }
  }
LAB_100a8cb5:
  *in_ECX = &PTR_ScalarDelete_100ec28c;
  ExceptionList = local_c;
  return;
}

/* ---- 100a8cd0 CObject::UpdateStreaming  size=226  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObject::UpdateStreaming(void)

{
  bool bVar1;
  char cVar2;
  short sVar3;
  int iVar4;
  int in_ECX;
  float10 fVar5;
  
  bVar1 = false;
  *(undefined1 *)(in_ECX + 0x49) = 0;
  if (*(char *)(in_ECX + 0x1199) != '\0') {
    cVar2 = IsInTimeWindow();
    if (cVar2 == '\0') {
      bVar1 = true;
    }
  }
  fVar5 = (float10)CEntity::GetDistanceFromLocalPlayerPed();
  *(float *)(in_ECX + 0x68) = (float)fVar5;
  if (((float10)*(float *)(in_ECX + 0x54) < fVar5) || (bVar1)) {
    iVar4 = CEntity::GetRwObject();
    if ((iVar4 != 0) &&
       (iVar4 = *(int *)(in_ECX + 0x4a) + 1, *(int *)(in_ECX + 0x4a) = iVar4, iVar4 == 1000)) {
      CEntity::CreateRwObject();
      *(undefined4 *)(in_ECX + 0x4a) = 0;
      if (0 < *(int *)(in_ECX + 0x4e)) {
        sVar3 = game::GetModelRefCount(*(int *)(in_ECX + 0x4e));
        if (sVar3 == 0) {
          CGame::ReleaseModel(*(undefined4 *)(in_ECX + 0x4e),0);
        }
      }
    }
  }
  else {
    iVar4 = CEntity::GetRwObject();
    if (iVar4 == 0) {
      iVar4 = CGame::IsModelLoaded(*(undefined4 *)(in_ECX + 0x4e));
      if (iVar4 == 0) {
        CGame::RequestModel(*(undefined4 *)(in_ECX + 0x4e),2);
        return;
      }
      CEntity::SetModelIndex(*(undefined4 *)(in_ECX + 0x4e));
    }
    iVar4 = CEntity::GetRwObject();
    if (iVar4 != 0) {
      *(undefined1 *)(in_ECX + 0x49) = 1;
      *(undefined4 *)(in_ECX + 0x4a) = 0;
      Unk_100A8710();
      return;
    }
  }
  return;
}

/* ---- 100a8dc0 CObject::Process  size=1396  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObject::Process(float param_1)

{
  ushort uVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  int iVar5;
  int iVar6;
  ushort extraout_var;
  int in_ECX;
  undefined4 *puVar7;
  undefined4 *puVar8;
  float10 fVar9;
  undefined4 auStack_fc [8];
  undefined4 uStack_dc;
  int iStack_d8;
  undefined4 *puStack_d4;
  int iStack_d0;
  int iStack_cc;
  float *local_c8;
  float *local_c4;
  float *local_c0;
  float local_ac;
  float local_a8;
  float local_a4;
  float local_a0;
  float local_9c;
  float local_98;
  float local_94;
  undefined4 *local_90;
  float local_8c;
  float local_88;
  float local_84;
  undefined4 local_80 [12];
  float local_50;
  float local_4c;
  float local_48;
  undefined4 local_40 [16];
  
  if (((*(int *)(in_ECX + 0x118b) != 0) || (300.0 < *(float *)(in_ECX + 0x54))) ||
     (*(char *)(in_ECX + 0x1199) != '\0')) {
    local_c0 = (float *)0x100a8e55;
    iVar5 = UpdateStreaming();
  }
  else {
    local_c0 = (float *)0x100a8df5;
    iVar5 = CEntity::GetRwObject();
    if (iVar5 == 0) {
      local_c0 = (float *)0x100a8e04;
      CGame::FindPlayerPed();
      local_c0 = (float *)0x100a8e0b;
      iVar6 = CPlayerPed::Unk_100AB5E0();
      iVar5 = 0;
      if (iVar6 != 0) {
        local_c0 = (float *)0x100a8e16;
        fVar9 = (float10)CEntity::GetDistanceFromLocalPlayerPed();
        iVar5 = (uint)extraout_var << 0x10;
        if (fVar9 < (float10)*(float *)(in_ECX + 0x54) - (float10)30.0) {
          local_c0 = *(float **)(in_ECX + 0x4e);
          local_c4 = (float *)0x100a8e37;
          iVar5 = CGame::IsModelLoaded();
          if (iVar5 == 0) {
            local_c4 = *(float **)(in_ECX + 0x4e);
            local_c0 = (float *)0x2;
            local_c8 = (float *)0x100a8e4c;
            iVar5 = CGame::RequestModel();
          }
        }
      }
    }
  }
  uVar1 = *(ushort *)(in_ECX + 0xbe);
  if (uVar1 != 0xffff) {
    if (g_pNetGame == 0) {
      return;
    }
    iVar5 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
    if (iVar5 == 0) {
      return;
    }
    if (1999 < uVar1) {
      return;
    }
    if (*(int *)(iVar5 + 0x3074 + (uint)uVar1 * 4) == 0) {
      return;
    }
    iVar5 = *(int *)(iVar5 + 0x1134 + (uint)uVar1 * 4);
    if (iVar5 == 0) {
      return;
    }
    local_c0 = (float *)0x100a8eb4;
    iVar6 = CEntity::Unk_1009ECC0();
    if (iVar6 == 0) {
      return;
    }
    local_c4 = (float *)0x100a8ec4;
    local_c0 = (float *)iVar5;
    AttachToVehicle();
    return;
  }
  local_c0 = (float *)CONCAT22((short)((uint)iVar5 >> 0x10),*(short *)(in_ECX + 0xc0));
  if (*(short *)(in_ECX + 0xc0) != -1) {
    if (g_pNetGame == 0) {
      return;
    }
    if (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14) == 0) {
      return;
    }
    local_c4 = (float *)0x100a8f03;
    local_c0 = (float *)CObjectPool::GetAt();
    if (local_c0 == (float *)0x0) {
      return;
    }
    local_c4 = (float *)0x100a8f13;
    AttachToObject();
    return;
  }
  if ((*(byte *)(in_ECX + 0x1af) & 1) == 0) {
    return;
  }
  local_c0 = (float *)local_80;
  local_c4 = (float *)0x100a8f51;
  CEntity::GetMatrix();
  local_98 = param_1 * *(float *)(in_ECX + 0x1b0);
  local_c0 = (float *)local_80;
  local_c4 = (float *)0x100a8f6e;
  fVar9 = (float10)GetDistanceToTarget();
  local_9c = (float)fVar9;
  local_c0 = (float *)0x100a8f77;
  iVar5 = RakNet::GetTime();
  *(int *)(in_ECX + 0x163) = iVar5;
  local_88 = local_4c;
  local_a0 = (float)(iVar5 - *(int *)(in_ECX + 0x15f)) * 0.001 * *(float *)(in_ECX + 0x1b0);
  local_8c = local_50;
  local_84 = local_48;
  local_94 = *(float *)(in_ECX + 0x15b) - local_9c;
  if (local_9c <= local_98) {
    local_c8 = (float *)0x0;
    local_c4 = (float *)0x0;
    local_c0 = (float *)0x0;
    iStack_cc = 0x100a8ff8;
    CEntity::SetMoveSpeedVector();
    local_c8 = (float *)0x0;
    local_c4 = (float *)0x0;
    local_c0 = (float *)0x0;
    iStack_cc = 0x100a900c;
    CEntity::SetTurnSpeedVector();
    local_48 = (float)*(undefined4 *)(in_ECX + 0x113);
    local_50 = (float)*(undefined4 *)(in_ECX + 0x10b);
    local_4c = (float)*(undefined4 *)(in_ECX + 0x10f);
    if (*(char *)(in_ECX + 0x1b5) != '\0') {
      local_c0 = (float *)local_80;
      local_c4 = (float *)(in_ECX + 0x167);
      local_c8 = (float *)0x100a9045;
      game::QuaternionToMatrix2();
    }
    puVar7 = local_80;
    puVar8 = auStack_fc;
    for (iVar5 = 0x10; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar8 = *puVar7;
      puVar7 = puVar7 + 1;
      puVar8 = puVar8 + 1;
    }
    CEntity::Unk_1009F5F0();
    local_c0 = (float *)0x100a9066;
    StopMoving();
    return;
  }
  if (param_1 <= 0.0) {
    return;
  }
  fVar2 = 1.0 / (local_9c / local_98);
  fVar3 = (*(float *)(in_ECX + 0x10b) - local_50) * fVar2 + local_50;
  fVar4 = (*(float *)(in_ECX + 0x10f) - local_4c) * fVar2 + local_4c;
  fVar2 = (*(float *)(in_ECX + 0x113) - local_48) * fVar2 + local_48;
  local_98 = local_9c / *(float *)(in_ECX + 0x15b);
  local_90 = (undefined4 *)(1.0 - local_98);
  param_1 = 1.0 / param_1;
  local_ac = (fVar3 - local_50) * param_1 * 0.02;
  local_a8 = (fVar4 - local_4c) * param_1 * 0.02;
  local_a4 = (fVar2 - local_48) * param_1 * 0.02;
  local_c8 = (float *)0x100a916b;
  local_c4 = (float *)local_a0;
  local_c0 = (float *)local_94;
  local_50 = fVar3;
  local_4c = fVar4;
  local_48 = fVar2;
  fVar9 = (float10)game::FloatDifference();
  if ((float10)0.1 < fVar9) {
    if (local_a0 <= local_94) {
      if (local_94 <= local_a0) goto LAB_100a91df;
      fVar2 = 1.0 - (local_94 - local_a0) * 0.1;
    }
    else {
      fVar2 = (local_a0 - local_94) * 0.1 + 1.0;
    }
    local_ac = local_ac * fVar2;
    local_a8 = local_a8 * fVar2;
    local_a4 = fVar2 * local_a4;
  }
LAB_100a91df:
  local_c8 = (float *)local_ac;
  local_c4 = (float *)local_a8;
  local_c0 = (float *)local_a4;
  iStack_cc = 0x100a91ff;
  CEntity::SetMoveSpeedVector();
  local_c0 = (float *)0x100a9206;
  CEntity::ApplyMoveSpeed();
  if (*(char *)(in_ECX + 0x1b5) == '\0') {
    local_c0 = (float *)local_40;
    local_c4 = (float *)0x100a930d;
    CEntity::GetMatrix();
  }
  else {
    local_c0 = &local_9c;
    local_c4 = &local_a0;
    local_c8 = &local_94;
    iStack_cc = 0x100a922a;
    CEntity::GetEulerRotation();
    local_c0 = (float *)(*(float *)(in_ECX + 0x19f) - local_98 * *(float *)(in_ECX + 0x1ab));
    local_c4 = (float *)local_9c;
    local_c8 = (float *)0x100a924f;
    local_98 = (float)local_c0;
    fVar9 = (float10)AngleDifference();
    local_a4 = (float)(fVar9 * (float10)0.01);
    if (local_a4 <= 0.001) {
      if (local_a4 < -0.001) {
        local_a4 = -0.001;
      }
    }
    else {
      local_a4 = 0.001;
    }
    local_c8 = (float *)0x0;
    local_c4 = (float *)0x0;
    local_c0 = (float *)local_a4;
    iStack_cc = 0x100a92bd;
    CEntity::SetTurnSpeedVector();
    local_c0 = (float *)local_40;
    local_c4 = (float *)0x100a92c9;
    CEntity::GetMatrix();
    local_c0 = (float *)local_90;
    local_c4 = (float *)(in_ECX + 0x167);
    local_c8 = (float *)(in_ECX + 0x187);
    iVar5 = in_ECX + 0x177;
    iStack_d0 = 0x100a92e8;
    iStack_cc = iVar5;
    game::Slerp();
    puStack_d4 = (undefined4 *)0x100a92ee;
    iStack_d0 = iVar5;
    game::NormalizeQuaternion();
    puStack_d4 = local_40;
    uStack_dc = 0x100a92fc;
    iStack_d8 = iVar5;
    game::QuaternionToMatrix2();
  }
  puVar7 = local_40;
  puVar8 = auStack_fc;
  for (iVar5 = 0x10; iVar5 != 0; iVar5 = iVar5 + -1) {
    *puVar8 = *puVar7;
    puVar7 = puVar7 + 1;
    puVar8 = puVar8 + 1;
  }
  CEntity::Unk_1009F5F0();
  return;
}

/* ---- 100a9340 CObject::MoveTo  size=605  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CObject::MoveTo(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                    float param_5,float param_6,float param_7)

{
  undefined4 uVar1;
  int in_ECX;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  float10 fVar5;
  undefined4 auStack_dc [9];
  undefined4 uStack_b8;
  int iStack_b4;
  int iStack_b0;
  int iStack_ac;
  undefined4 *puStack_a8;
  undefined4 *puStack_a4;
  undefined4 *puStack_a0;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80 [12];
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined1 local_40 [64];
  
  puStack_a0 = local_80;
  puStack_a4 = (undefined4 *)0x100a9356;
  CEntity::GetMatrix();
  if ((*(byte *)(in_ECX + 0x1af) & 1) != 0) {
    puStack_a0 = (undefined4 *)0x100a9369;
    StopMoving();
    local_48 = *(undefined4 *)(in_ECX + 0x113);
    local_50 = *(undefined4 *)(in_ECX + 0x10b);
    local_4c = *(undefined4 *)(in_ECX + 0x10f);
    if (*(char *)(in_ECX + 0x1b5) != '\0') {
      puStack_a0 = local_80;
      puStack_a4 = (undefined4 *)(in_ECX + 0x167);
      puStack_a8 = (undefined4 *)0x100a93a2;
      game::QuaternionToMatrix2();
    }
    puVar3 = local_80;
    puVar4 = auStack_dc;
    for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar4 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar4 = puVar4 + 1;
    }
    CEntity::Unk_1009F5F0();
  }
  puStack_a0 = (undefined4 *)0x100a93c1;
  uVar1 = RakNet::GetTime();
  *(undefined4 *)(in_ECX + 0x15f) = uVar1;
  *(undefined4 *)(in_ECX + 0x10b) = param_1;
  *(undefined4 *)(in_ECX + 0x1b0) = param_4;
  *(byte *)(in_ECX + 0x1af) = *(byte *)(in_ECX + 0x1af) | 1;
  *(undefined4 *)(in_ECX + 0x10f) = param_2;
  *(undefined4 *)(in_ECX + 0x113) = param_3;
  if (((param_5 <= -999.0) || (param_6 <= -999.0)) || (param_7 <= -999.0)) {
    *(undefined1 *)(in_ECX + 0x1b5) = 0;
  }
  else {
    puStack_a0 = &local_8c;
    puStack_a4 = &local_84;
    puStack_a8 = &local_88;
    *(undefined1 *)(in_ECX + 0x1b5) = 1;
    iStack_ac = 0x100a946d;
    CEntity::GetEulerRotation();
    puStack_a0 = (undefined4 *)param_6;
    puStack_a4 = (undefined4 *)0x100a947a;
    fVar5 = (float10)game::NormalizeAngle();
    *(float *)(in_ECX + 0x197) = (float)fVar5;
    puStack_a4 = (undefined4 *)param_5;
    puStack_a8 = (undefined4 *)0x100a948d;
    fVar5 = (float10)game::NormalizeAngle();
    *(float *)(in_ECX + 0x19b) = (float)fVar5;
    puStack_a8 = (undefined4 *)param_7;
    iStack_ac = 0x100a94a0;
    fVar5 = (float10)game::NormalizeAngle();
    *(float *)(in_ECX + 0x19f) = (float)fVar5;
    puStack_a0 = *(undefined4 **)(in_ECX + 0x197);
    puStack_a4 = (undefined4 *)local_88;
    puStack_a8 = (undefined4 *)0x100a94bc;
    fVar5 = (float10)AngleDifference();
    *(float *)(in_ECX + 0x1a3) = (float)fVar5;
    puStack_a0 = *(undefined4 **)(in_ECX + 0x19b);
    puStack_a4 = (undefined4 *)local_84;
    puStack_a8 = (undefined4 *)0x100a94d5;
    fVar5 = (float10)AngleDifference();
    *(float *)(in_ECX + 0x1a7) = (float)fVar5;
    puStack_a0 = *(undefined4 **)(in_ECX + 0x19f);
    puStack_a4 = (undefined4 *)local_8c;
    puStack_a8 = (undefined4 *)0x100a94ee;
    fVar5 = (float10)AngleDifference();
    *(float *)(in_ECX + 0x1ab) = (float)fVar5;
    puStack_a0 = (undefined4 *)param_7;
    puStack_a4 = (undefined4 *)param_6;
    puStack_a8 = (undefined4 *)param_5;
    iStack_ac = 0x100a94fe;
    SetRotationMatrix();
    puStack_a0 = (undefined4 *)local_40;
    puStack_a4 = (undefined4 *)0x100a950a;
    CEntity::GetMatrix();
    puStack_a4 = (undefined4 *)local_40;
    puStack_a8 = (undefined4 *)0x100a951b;
    puStack_a0 = (undefined4 *)(in_ECX + 0x187);
    game::MatrixToQuaternion2();
    iStack_ac = in_ECX + 0xdb;
    iStack_b0 = 0x100a952e;
    puStack_a8 = (undefined4 *)(in_ECX + 0x167);
    game::MatrixToQuaternion2();
    iStack_b4 = 0x100a9534;
    iStack_b0 = in_ECX + 0x187;
    game::NormalizeQuaternion();
    uStack_b8 = 0x100a953a;
    iStack_b4 = in_ECX + 0x167;
    game::NormalizeQuaternion();
  }
  puStack_a0 = *(undefined4 **)(in_ECX + 0x113);
  puStack_a4 = *(undefined4 **)(in_ECX + 0x10f);
  puStack_a8 = *(undefined4 **)(in_ECX + 0x10b);
  iStack_ac = 0x100a9562;
  fVar5 = (float10)CEntity::GetDistanceFromPoint();
  *(float *)(in_ECX + 0x15b) = (float)fVar5;
  if ((g_pNetGame != 0) && (*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) != 0)) {
    puStack_a0 = (undefined4 *)0x100a9589;
    CLocalPlayer::ProcessSurfing();
  }
  puStack_a0 = (undefined4 *)0x100a9590;
  CEntity::ClearPhysicalFlag8();
  return;
}

/* ---- 100a95a0 CObject::PreRender  size=57  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObject::PreRender(void)

{
  int in_ECX;
  
  if ((*(int *)(in_ECX + 0x118b) != 0) && (*(int *)(in_ECX + 0x118f) != 0)) {
    ProcessMaterials();
    if (*(char *)(in_ECX + 0x1193) != '\0') {
      Unk_100A87B0();
    }
  }
  *(undefined4 *)(in_ECX + 0x118f) = 1;
  return;
}

/* ---- 100a95e0 CObject::PostRender  size=111  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CObject::PostRender(void)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x118b) != 0) {
    if (*(char *)(in_ECX + 0x1193) != '\0') {
      Unk_100A87F0();
    }
    DAT_101a2348 = 0;
    DAT_101a234c = 0;
    if ((*(int *)(in_ECX + 0x1cb) != 0) || (*(int *)(in_ECX + 0x1cf) != 0)) {
      iVar1 = CEntity::GetRwObject();
      if ((iVar1 != 0) && ((*(int *)(in_ECX + 0x1d3) == iVar1 && (*(int *)(iVar1 + 4) != 0)))) {
        rw::ClumpForAllAtomics(*(int *)(iVar1 + 4),RestoreAtomicMaterials);
      }
    }
  }
  return;
}

/* ---- 100a9650 CObject::Unk_100A9650  size=168  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObject::Unk_100A9650(void)

{
  char cVar1;
  int iVar2;
  int in_ECX;
  int iVar3;
  undefined1 *puVar4;
  int *piVar5;
  undefined4 local_8;
  undefined4 local_4;
  
  piVar5 = (int *)(in_ECX + 0x2db);
  puVar4 = (undefined1 *)(in_ECX + 0x431);
  iVar3 = 0x10;
  do {
    if (((piVar5[-0x31] != 0) && (*piVar5 == 2)) && (piVar5[0x10] == 0)) {
      cVar1 = GetMaterialSize(puVar4[-0x4c],&local_4,&local_8);
      if (cVar1 != '\0') {
        iVar2 = CMaterialTextGenerator::Generate
                          (piVar5[0x37c],puVar4 + -0x4b,puVar4[-10],local_4,local_8,
                           *(undefined4 *)(puVar4 + -8),*(undefined4 *)(puVar4 + -4),puVar4[-9],
                           *puVar4);
        piVar5[0x39c] = iVar2;
        piVar5[0x10] = 1;
      }
    }
    puVar4 = puVar4 + 0xd7;
    piVar5 = piVar5 + 1;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  return;
}

/* ---- 100a9700 CObject::Render  size=353  callers=2  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CObject::Render(void)

{
  int iVar1;
  uint uVar2;
  int in_ECX;
  float10 fVar3;
  undefined4 uVar4;
  
  if (*(int **)(in_ECX + 0x40) == (int *)0x0) {
    return;
  }
  if (**(int **)(in_ECX + 0x40) == 0x863c40) {
    return;
  }
  iVar1 = CEntity::GetRwObject();
  if (iVar1 == 0) {
    return;
  }
  UpdateBoundCenter();
  fVar3 = (float10)CCamera::GetDistanceToLocalPed(in_ECX + 0x5c);
  if (((float10)*(float *)(in_ECX + 0x58) <= fVar3) &&
     (iVar1 = game::IsSphereVisible(in_ECX + 0x5c,*(undefined4 *)(in_ECX + 0x58)), iVar1 == 0)) {
    return;
  }
  if (*(char *)(in_ECX + 0x6c) != '\0') {
    if ((_DAT_00b72914 == 0) &&
       (uVar2 = game::GetModelFlags(*(undefined4 *)(in_ECX + 0x4e)), (uVar2 & 8) == 0)) {
      uVar4 = 100;
    }
    else {
      uVar4 = 0;
    }
    game::RwRenderStateSet(0x1e,uVar4);
  }
  uVar2 = game::GetModelFlags(*(undefined4 *)(in_ECX + 0x4e));
  if ((uVar2 & 0x40) == 0) {
    uVar4 = 1;
  }
  else {
    uVar4 = 2;
  }
  game::RwRenderStateSet(0x14,uVar4);
  if ((*(int *)(in_ECX + 0x118b) != 0) && (*(int *)(in_ECX + 0x118f) != 0)) {
    ProcessMaterials();
  }
  game::SetFogEnabled(1);
  if ((*(int *)(in_ECX + 0x118b) == 0) || (*(int *)(in_ECX + 0x1cf) == 0)) {
    if (*(float *)(in_ECX + 0x68) < 600.0) {
      DeleteRwObject();
      goto LAB_100a9832;
    }
  }
  else if (*(float *)(in_ECX + 0x68) < 600.0) {
    Unk_100A87B0();
    uVar4 = CEntity::GetRwObject();
    game::RenderRwObject(uVar4);
    Unk_100A87F0();
    goto LAB_100a9832;
  }
  uVar4 = CEntity::GetRwObject();
  game::RenderRwObject(uVar4);
LAB_100a9832:
  if ((*(int *)(in_ECX + 0x118b) != 0) && (*(int *)(in_ECX + 0x118f) != 0)) {
    PostRender();
  }
  DAT_101a2360 = 0;
  *(undefined4 *)(in_ECX + 0x118f) = 1;
  return;
}

/* ---- 100a9870 CObject::ScalarDelete  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CObject::ScalarDelete(byte param_1)

{
  void *in_ECX;
  
  ~CObject();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 100a9890 FUN_100a9890  size=78  callers=1  [todo] ----
 */
void FUN_100a9890(undefined4 *param_1,undefined4 *param_2,uint param_3)

{
  uint uVar1;
  undefined4 *puVar2;
  DWORD local_8;
  DWORD local_4;
  
  VirtualProtect(param_1,param_3,0x40,&local_8);
  puVar2 = param_1;
  for (uVar1 = param_3 >> 2; uVar1 != 0; uVar1 = uVar1 - 1) {
    *puVar2 = *param_2;
    param_2 = param_2 + 1;
    puVar2 = puVar2 + 1;
  }
  for (uVar1 = param_3 & 3; uVar1 != 0; uVar1 = uVar1 - 1) {
    *(undefined1 *)puVar2 = *(undefined1 *)param_2;
    param_2 = (undefined4 *)((int)param_2 + 1);
    puVar2 = (undefined4 *)((int)puVar2 + 1);
  }
  VirtualProtect(param_1,param_3,local_8,&local_4);
  return;
}

/* ---- 100a98e0 FUN_100a98e0  size=268  callers=0  [todo] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_100a98e0(undefined4 *param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  undefined4 *local_8;
  DWORD local_4;
  
  uVar2 = (int)param_1 + 4;
  param_1 = crt::malloc(uVar2);
  if (param_1 != (undefined4 *)0x0) {
    puVar3 = param_1;
    for (uVar1 = uVar2 >> 2; uVar1 != 0; uVar1 = uVar1 - 1) {
      *puVar3 = 0;
      puVar3 = puVar3 + 1;
    }
    for (uVar2 = uVar2 & 3; uVar2 != 0; uVar2 = uVar2 - 1) {
      *(undefined1 *)puVar3 = 0;
      puVar3 = (undefined4 *)((int)puVar3 + 1);
    }
    local_8 = param_1;
    if (param_2 == 1) {
      FUN_100a9890(0x1569777,&param_1,4);
      FUN_100a9890(0x15649fa,&param_1,4);
      uVar4 = 0x1561160;
    }
    else {
      FUN_100a9890(0x1569717,&param_1,4);
      FUN_100a9890(0x156495a,&param_1,4);
      uVar4 = 0x156115c;
    }
    FUN_100a9890(uVar4,&param_1,4);
    VirtualProtect(&DAT_0040619b,4,0x40,(PDWORD)&local_8);
    puVar3 = param_1;
    _DAT_0040619b = param_1;
    VirtualProtect(&DAT_0040619b,4,(DWORD)local_8,&local_4);
    VirtualProtect(&DAT_00405c3d,4,0x40,(PDWORD)&local_8);
    _DAT_00405c3d = puVar3;
    VirtualProtect(&DAT_00405c3d,4,(DWORD)local_8,&local_4);
  }
  return;
}

/* ---- 100a99f0 FUN_100a99f0  size=492  callers=0  [todo] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_100a99f0(uint param_1)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  uint uVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 local_10;
  undefined4 *local_8;
  DWORD local_4;
  
  uVar3 = param_1 * 0x24 + 4;
  puVar2 = crt::malloc(uVar3);
  if (puVar2 != (undefined4 *)0x0) {
    puVar5 = puVar2;
    for (uVar3 = uVar3 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
      *puVar5 = 0;
      puVar5 = puVar5 + 1;
    }
    puVar1 = puVar2 + 1;
    for (iVar4 = 0; iVar4 != 0; iVar4 = iVar4 + -1) {
      *(undefined1 *)puVar5 = 0;
      puVar5 = (undefined4 *)((int)puVar5 + 1);
    }
    for (puVar5 = puVar1; puVar5 < puVar2 + param_1 * 9 + 1; puVar5 = puVar5 + 9) {
      *(undefined1 *)puVar5 = 0xb0;
      *(undefined1 *)((int)puVar5 + 1) = 0xbc;
      *(undefined1 *)((int)puVar5 + 2) = 0x85;
      *(undefined1 *)((int)puVar5 + 10) = 0xff;
      *(undefined1 *)((int)puVar5 + 0xb) = 0xff;
      *(undefined1 *)((int)puVar5 + 0x22) = 0xff;
      *(undefined1 *)((int)puVar5 + 0x23) = 0xff;
    }
    local_8 = puVar2;
    VirtualProtect(&DAT_004c66b1,4,0x40,(PDWORD)&local_8);
    _DAT_004c66b1 = puVar2;
    VirtualProtect(&DAT_004c66b1,4,(DWORD)local_8,&local_4);
    VirtualProtect(&DAT_004c66c2,4,0x40,(PDWORD)&local_8);
    _DAT_004c66c2 = puVar2;
    VirtualProtect(&DAT_004c66c2,4,(DWORD)local_8,&local_4);
    VirtualProtect(&DAT_0084bc51,4,0x40,(PDWORD)&local_8);
    _DAT_0084bc51 = puVar2;
    VirtualProtect(&DAT_0084bc51,4,(DWORD)local_8,&local_4);
    VirtualProtect(&DAT_00856261,4,0x40,(PDWORD)&local_8);
    _DAT_00856261 = puVar2;
    VirtualProtect(&DAT_00856261,4,(DWORD)local_8,&local_4);
    VirtualProtect(&DAT_004c683b,4,0x40,(PDWORD)&local_8);
    _DAT_004c683b = puVar2;
    VirtualProtect(&DAT_004c683b,4,(DWORD)local_8,&local_4);
    VirtualProtect(&DAT_004c6464,4,0x40,(PDWORD)&local_8);
    _DAT_004c6464 = puVar1;
    VirtualProtect(&DAT_004c6464,4,(DWORD)local_8,&local_4);
    VirtualProtect(&DAT_004c66bd,4,0x40,(PDWORD)&local_8);
    _DAT_004c66bd = puVar1;
    VirtualProtect(&DAT_004c66bd,4,(DWORD)local_8,&local_4);
    local_10 = (param_1 & 0xff) << 8;
    local_10._0_3_ = CONCAT12((char)(param_1 >> 8),(undefined2)local_10);
    local_10 = CONCAT31((uint3)local_10 >> 8,0x68);
    local_10 = CONCAT13((char)(param_1 >> 0x10),(uint3)local_10);
    VirtualProtect(&DAT_004c58a5,5,0x40,(PDWORD)&local_8);
    _DAT_004c58a5 = local_10;
    DAT_004c58a9 = (undefined1)(param_1 >> 0x18);
    VirtualProtect(&DAT_004c58a5,5,(DWORD)local_8,&local_4);
  }
  return;
}

/* ---- 100a9be0 gamehooks::WaitByteAndUnprotect  size=76  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::WaitByteAndUnprotect(char *param_1,SIZE_T param_2,char param_3)

{
  char *lpAddress;
  SIZE_T dwSize;
  char cVar1;
  
  dwSize = param_2;
  lpAddress = param_1;
  VirtualProtect(param_1,param_2,0x40,(PDWORD)&param_1);
  cVar1 = param_3;
  if (param_3 != *lpAddress) {
    do {
      Sleep(1);
    } while (cVar1 != *lpAddress);
    VirtualProtect(lpAddress,dwSize,0x40,(PDWORD)&param_1);
  }
  return;
}

/* ---- 100a9c30 game::UnprotectMemory  size=25  callers=30  [reversed] ----
 */
/* samp-re: reversed */

void game::UnprotectMemory(LPVOID param_1,SIZE_T param_2)

{
  DWORD local_4;
  
  VirtualProtect(param_1,param_2,0x40,&local_4);
  return;
}

/* ---- 100a9d00 gamehooks::PatchPopulationLimits  size=372  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::PatchPopulationLimits(void)

{
  DWORD local_4;
  
  WaitByteAndUnprotect(&DAT_00551024,7,0x68);
  _DAT_00551024 = DAT_101166c0;
  _DAT_00551028 = DAT_101166c4;
  DAT_0055102a = DAT_101166c6;
  VirtualProtect(&DAT_0055105f,4,0x40,&local_4);
  _DAT_0055105f = 20000;
  VirtualProtect(&DAT_005510cf,4,0x40,&local_4);
  _DAT_005510cf = 4000;
  VirtualProtect(&DAT_00550f46,4,0x40,&local_4);
  _DAT_00550f46 = 100000;
  VirtualProtect(&DAT_00550f82,4,0x40,&local_4);
  _DAT_00550f82 = 8000;
  VirtualProtect(&DAT_00550fba,4,0x40,&local_4);
  _DAT_00550fba = 5000;
  VirtualProtect(&DAT_00551097,4,0x40,&local_4);
  _DAT_00551097 = 3000;
  VirtualProtect(&DAT_00550ff2,1,0x40,&local_4);
  DAT_00550ff2 = 0xf0;
  VirtualProtect(&DAT_00551283,1,0x40,&local_4);
  DAT_00551283 = 0xf0;
  VirtualProtect(&DAT_00551140,1,0x40,&local_4);
  DAT_00551140 = 5;
  VirtualProtect(&DAT_00551178,1,0x40,&local_4);
  DAT_00551178 = 1;
  VirtualProtect(&DAT_0054f3a1,4,0x40,&local_4);
  _DAT_0054f3a1 = 6000;
  VirtualProtect(&DAT_00551106,5,0x40,&local_4);
  _DAT_00551106 = DAT_101166c8;
  DAT_0055110a = DAT_101166cc;
  return;
}

/* ---- 100a9e80 gamehooks::DetectGameVersion  size=673  callers=1  [reversed] ----
 */
/* WARNING: Removing unreachable block (ram,0x100a9ef8) */
/* WARNING: Removing unreachable block (ram,0x100a9f19) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 gamehooks::DetectGameVersion(void)

{
  undefined4 *puVar1;
  int iVar2;
  DWORD local_44;
  _MEMORYSTATUSEX local_40;
  
  iVar2 = 0;
  do {
    if (DAT_00747483 == -0x77) {
      DAT_1026e870 = 1;
      VirtualProtect(&DAT_00747483,6,0x40,&local_44);
      puVar1 = (undefined4 *)&DAT_00747483;
LAB_100a9f33:
      DAT_00c8d4c0 = 5;
      *puVar1 = 0x90909090;
      *(undefined2 *)(puVar1 + 1) = 0x9090;
      VirtualProtect(&DAT_00866cd8,10,0x40,&local_44);
      VirtualProtect(&DAT_00866ccc,10,0x40,&local_44);
      DAT_00866cd8 = 't';
      DAT_00866cd8_1._0_1_ = 'i';
      DAT_00866cd8_1._1_1_ = 't';
      DAT_00866cd8_1._2_1_ = 'l';
      _DAT_00866cdc = 0x65;
      DAT_00866ccc = 't';
      DAT_00866ccc_1._0_1_ = 'i';
      DAT_00866ccc_1._1_1_ = 't';
      DAT_00866ccc_1._2_1_ = 'l';
      _DAT_00866cd0 = 0x65;
      VirtualProtect(&DAT_00745b87,0x44,0x40,&local_44);
      puVar1 = (undefined4 *)&DAT_00745b87;
      for (iVar2 = 0x11; iVar2 != 0; iVar2 = iVar2 + -1) {
        *puVar1 = 0x90909090;
        puVar1 = puVar1 + 1;
      }
      VirtualProtect(&DAT_007459e1,2,0x40,&local_44);
      _DAT_007459e1 = 0x9090;
      WaitByteAndUnprotect(&DAT_00561872,0x1e,0x85);
      DAT_00561872 = 0x33;
      DAT_00561873 = 0xc0;
      _DAT_00561874 = 0x90909090;
      _DAT_00561878 = 0x90909090;
      _DAT_0056187c = 0x90909090;
      _DAT_00561880 = 0x90909090;
      _DAT_00561884 = 0x90909090;
      _DAT_00561888 = 0x90909090;
      _DAT_0056188c = 0x9090;
      DAT_0056188e = 0x90;
      local_40.dwLength = 0x40;
      GlobalMemoryStatusEx(&local_40);
      DAT_1026b128 = local_40.ullTotalPhys._0_4_ >> 0x14 | local_40.ullTotalPhys._4_4_ << 0xc;
      if (DAT_1026b128 < 0xfa1) {
        if (DAT_1026b128 < 0x7d1) {
          if (DAT_1026b128 < 0x3e9) {
            DAT_1026b12c = (-(uint)(500 < DAT_1026b128) & 0x2000000) + 0x6000000;
          }
          else {
            DAT_1026b12c = 0x10000000;
          }
        }
        else {
          DAT_1026b12c = 0x20000000;
        }
      }
      else {
        DAT_1026b12c = 0x40000000;
      }
      VirtualProtect(&DAT_005b8e6a,4,0x40,&local_44);
      _DAT_005b8e6a = DAT_1026b12c;
      WaitByteAndUnprotect(&DAT_004083c0,1,0xb8);
      DAT_004083c0 = 0xc3;
      VirtualProtect(&DAT_00590099,5,0x40,&local_44);
      _DAT_00590099 = 0x90909090;
      DAT_0059009d = 0x90;
      VirtualProtect(&DAT_0053e94c,1,0x40,&local_44);
      DAT_0053e94c = 2;
      VirtualProtect(&DAT_00731f60,4,0x40,&local_44);
      _DAT_00731f60 = 20000;
      return 1;
    }
    if (DAT_00747483 == -0x38) {
      DAT_1026e870 = 2;
      VirtualProtect(&DAT_007474d3,6,0x40,&local_44);
      puVar1 = (undefined4 *)&DAT_007474d3;
      goto LAB_100a9f33;
    }
    if (DAT_00ba6831 == '\x01') {
      return 0;
    }
    Sleep(10);
    iVar2 = iVar2 + 1;
    if (6000 < iVar2) {
      return 0;
    }
  } while( true );
}

/* ---- 100aa130 gamehooks::RelocatePedModelInfos  size=71  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::RelocatePedModelInfos(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  DWORD local_4;
  
  puVar2 = &DAT_101c946c;
  do {
    puVar2[-1] = 0x85bdc0;
    puVar3 = puVar2 + 0x11;
    for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar2 = 0;
      puVar2 = puVar2 + 1;
    }
    puVar2 = puVar3;
  } while (puVar3 != &DAT_101ce928);
  VirtualProtect(&DAT_004c67ad,4,0x40,&local_4);
  _DAT_004c67ad = &DAT_101c9468;
  return;
}

/* ---- 100aa180 gamehooks::RelocateAtomicModelInfos  size=101  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void gamehooks::RelocateAtomicModelInfos(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  DWORD local_4;
  
  puVar2 = &DAT_101ce92c;
  do {
    puVar2[-1] = 0x85bbf0;
    *puVar2 = 0;
    puVar2[1] = 0;
    puVar2[2] = 0;
    puVar2[3] = 0;
    puVar2[4] = 0;
    puVar1 = puVar2 + 8;
    puVar2[5] = 0;
    puVar2[6] = 0;
    puVar2 = puVar1;
  } while (puVar1 != &DAT_1026ad2c);
  puVar2 = &DAT_10116708;
  do {
    VirtualProtect((LPVOID)*puVar2,4,0x40,&local_4);
    puVar1 = (undefined4 *)*puVar2;
    puVar2 = puVar2 + 1;
    *puVar1 = &DAT_101ce928;
  } while (puVar2 != &DAT_10116740);
  return;
}

/* ---- 100aa1f0 gamehooks::RelocateModelArrays  size=343  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::RelocateModelArrays(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  undefined4 *puVar5;
  DWORD local_4;
  
  puVar5 = &DAT_101a2368;
  for (iVar2 = 40000; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar5 = 0;
    puVar5 = puVar5 + 1;
  }
  iVar2 = 0;
  do {
    if (DAT_1026e870 == 1) {
      VirtualProtect(*(LPVOID *)((int)&DAT_10116740 + iVar2),4,0x40,&local_4);
      puVar5 = *(undefined4 **)((int)&DAT_10116740 + iVar2);
LAB_100aa251:
      *puVar5 = &DAT_101a2368;
    }
    else if (DAT_1026e870 == 2) {
      VirtualProtect(*(LPVOID *)(iVar2 + 0x10116778),4,0x40,&local_4);
      puVar5 = *(undefined4 **)(iVar2 + 0x10116778);
      goto LAB_100aa251;
    }
    iVar2 = iVar2 + 4;
  } while (iVar2 != 0x38);
  iVar2 = 0;
  do {
    if (DAT_1026e870 == 1) {
      VirtualProtect(*(LPVOID *)((int)&DAT_101167b0 + iVar2),8,0x40,&local_4);
      iVar3 = *(int *)((int)&DAT_101167b0 + iVar2);
LAB_100aa2a1:
      *(undefined4 **)(iVar3 + 3) = &DAT_101a2368;
    }
    else if (DAT_1026e870 == 2) {
      VirtualProtect(*(LPVOID *)(iVar2 + 0x10116890),8,0x40,&local_4);
      iVar3 = *(int *)(iVar2 + 0x10116890);
      goto LAB_100aa2a1;
    }
    iVar2 = iVar2 + 4;
    if (iVar2 == 0xe0) {
      piVar4 = &DAT_10116970;
      do {
        VirtualProtect((LPVOID)*piVar4,8,0x40,&local_4);
        iVar2 = *piVar4;
        piVar4 = piVar4 + 1;
        *(undefined4 **)(iVar2 + 3) = &DAT_101a236c;
      } while (piVar4 != &DAT_1011699c);
      puVar5 = &DAT_1011699c;
      do {
        VirtualProtect((LPVOID)*puVar5,4,0x40,&local_4);
        puVar1 = (undefined4 *)*puVar5;
        puVar5 = puVar5 + 1;
        *puVar1 = &DAT_101c9468;
      } while (puVar5 != (undefined4 *)&DAT_101169ac);
      VirtualProtect(&DAT_00564dc7,4,0x40,&local_4);
      _DAT_00564dc7 = &DAT_101be568;
      VirtualProtect(&DAT_0040936a,4,0x40,&local_4);
      _DAT_0040936a = &DAT_101a236c;
      puVar5 = (undefined4 *)&DAT_00b7d0b8;
      for (iVar2 = 0x7080; iVar2 != 0; iVar2 = iVar2 + -1) {
        *puVar5 = 0;
        puVar5 = puVar5 + 1;
      }
      return;
    }
  } while( true );
}

/* ---- 100aa350 game::EnableManualEngineAndLights  size=377  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void game::EnableManualEngineAndLights(void)

{
  DWORD local_10 [4];
  
  if (DAT_1026b130 == 0) {
    VirtualProtect(&DAT_006e1be3,0x25,0x40,local_10);
    _DAT_006e1be3 = 0x9090;
    _DAT_006e1be5 = 0x9090;
    _DAT_006e1be7 = 0x9090;
    _DAT_006e1be9 = 0x9090;
    _DAT_006e1beb = 0x9090;
    _DAT_006e1bed = 0x9090;
    _DAT_006e1bef = 0x90909090;
    _DAT_006e1bf3 = 0x90909090;
    _DAT_006e1bf7 = 0x90909090;
    _DAT_006e1bfb = 0x90909090;
    _DAT_006e1bff = 0x90909090;
    _DAT_006e1c03 = 0x90909090;
    DAT_006e1c07 = 0x90;
    VirtualProtect(&DAT_006e1c38,8,0x40,local_10);
    _DAT_006e1c38 = 0x90909090;
    _DAT_006e1c3c = 0x90909090;
    VirtualProtect(&DAT_006e1d98,0xf,0x40,local_10);
    _DAT_006e1d98 = 0x90909090;
    _DAT_006e1d9c = 0x90909090;
    _DAT_006e1da0 = 0x90909090;
    _DAT_006e1da4 = 0x9090;
    DAT_006e1da6 = 0x90;
    VirtualProtect(&DAT_006e1dbc,8,0x40,local_10);
    _DAT_006e1dbc = 0x90909090;
    _DAT_006e1dc0 = 0x90909090;
    VirtualProtect(&DAT_006e1ba0,6,0x40,local_10);
    _DAT_006e1ba0 = 0x90909090;
    _DAT_006e1ba4 = 0x9090;
    VirtualProtect(&DAT_006e1bb1,6,0x40,local_10);
    _DAT_006e1bb1 = 0x90909090;
    _DAT_006e1bb5 = 0x9090;
    VirtualProtect(&DAT_006e1bd2,7,0x40,local_10);
    _DAT_006e1bd2 = 0x90909090;
    _DAT_006e1bd6 = 0x9090;
    DAT_006e1bd8 = 0x90;
    _DAT_006e1be5 = 0x868a;
    _DAT_006e1be7 = 0x428;
    _DAT_006e1be9 = 0;
    _DAT_006e1beb = 0x40a8;
    _DAT_006e1bed = 0x2874;
    DAT_1026b130 = 1;
    _DAT_1026b134 = 1;
  }
  return;
}

/* ---- 100aa4d0 gamehooks::RelocateTable1026AD28  size=196  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::RelocateTable1026AD28(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  DWORD local_4;
  
  puVar2 = &DAT_101169b0;
  puVar3 = &DAT_1026ad28;
  for (iVar1 = 0x100; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  VirtualProtect(&DAT_0044b1c1,4,0x40,&local_4);
  _DAT_0044b1c1 = &DAT_1026ad28;
  VirtualProtect(&DAT_004c8390,4,0x40,&local_4);
  _DAT_004c8390 = &DAT_1026ad28;
  VirtualProtect(&DAT_004c8399,4,0x40,&local_4);
  _DAT_004c8399 = 0x1026ad29;
  VirtualProtect(&DAT_004c83a3,4,0x40,&local_4);
  _DAT_004c83a3 = 0x1026ad2a;
  VirtualProtect(&DAT_005817cc,4,0x40,&local_4);
  _DAT_005817cc = &DAT_1026ad28;
  VirtualProtect(&DAT_00582176,4,0x40,&local_4);
  _DAT_00582176 = &DAT_1026ad28;
  VirtualProtect(&DAT_006a6ffa,4,0x40,&local_4);
  _DAT_006a6ffa = &DAT_1026ad28;
  return;
}

/* ---- 100aa620 gamehooks::ApplyGamePatches  size=2969  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void gamehooks::ApplyGamePatches(void)

{
  undefined4 *puVar1;
  int iVar2;
  DWORD local_4;
  
  if (DAT_1026e870 == 1) {
    _DAT_10151350 = 0x7ee2a0;
    _DAT_10151354 = 0x7ee2a9;
  }
  else {
    _DAT_10151350 = 0x7ee2e0;
    _DAT_10151354 = 0x7ee2e9;
  }
  RelocateModelArrays();
  RelocatePedModelInfos();
  RelocateTable1026AD28();
  RelocateAtomicModelInfos();
  PatchPopulationLimits();
  VirtualProtect(&DAT_004df7e2,2,0x40,&local_4);
  _DAT_004df7e2 = 0x90909090;
  DAT_004df7e6 = 0x90;
  VirtualProtect(&DAT_005b8fe4,1,0x40,&local_4);
  DAT_005b8fe4 = 0x7f;
  VirtualProtect(&DAT_005720a5,5,0x40,&local_4);
  _DAT_005720a5 = 0x90909090;
  DAT_005720a9 = 0x90;
  VirtualProtect(&DAT_0053c159,5,0x40,&local_4);
  _DAT_0053c159 = 0x90909090;
  DAT_0053c15d = 0x90;
  VirtualProtect(&DAT_0053c136,5,0x40,&local_4);
  _DAT_0053c136 = 0x90909090;
  DAT_0053c13a = 0x90;
  if (DAT_1026e870 == 1) {
    VirtualProtect(&DAT_00748063,5,0x40,&local_4);
    puVar1 = (undefined4 *)&DAT_00748063;
  }
  else {
    VirtualProtect(&DAT_007480b3,5,0x40,&local_4);
    puVar1 = (undefined4 *)&DAT_007480b3;
  }
  *puVar1 = 0x90909090;
  *(undefined1 *)(puVar1 + 1) = 0x90;
  VirtualProtect(&DAT_0058fbe9,5,0x40,&local_4);
  _DAT_0058fbe9 = 0x90909090;
  DAT_0058fbed = 0x90;
  VirtualProtect(&DAT_0086d1ec,1,0x40,&local_4);
  DAT_0086d1ec = 0;
  VirtualProtect(&DAT_0053c090,5,0x40,&local_4);
  _DAT_0053c090 = 0x90909090;
  DAT_0053c094 = 0x90;
  VirtualProtect(&DAT_00440833,8,0x40,&local_4);
  _DAT_00440833 = 0x90909090;
  _DAT_00440837 = 0x90909090;
  VirtualProtect(&DAT_0053ea08,10,0x40,&local_4);
  _DAT_0053ea08 = 0x90909090;
  _DAT_0053ea0c = 0x90909090;
  _DAT_0053ea10 = 0x9090;
  VirtualProtect(&DAT_0071162c,1,0x40,&local_4);
  DAT_0071162c = 0x50;
  VirtualProtect(&DAT_00609c08,0x27,0x40,&local_4);
  puVar1 = (undefined4 *)&DAT_00609c08;
  for (iVar2 = 9; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar1 = 0x90909090;
    puVar1 = puVar1 + 1;
  }
  *(undefined2 *)puVar1 = 0x9090;
  *(undefined1 *)((int)puVar1 + 2) = 0x90;
  VirtualProtect(&DAT_0056e0fa,0x12,0x40,&local_4);
  _DAT_0056e0fa = 0x90909090;
  _DAT_0056e0fe = 0x90909090;
  _DAT_0056e102 = 0x90909090;
  _DAT_0056e106 = 0x90909090;
  _DAT_0056e10a = 0x9090;
  VirtualProtect(&DAT_006bc9eb,2,0x40,&local_4);
  _DAT_006bc9eb = 0x9090;
  VirtualProtect(&DAT_004bc6c1,3,0x40,&local_4);
  DAT_004bc6c1 = 0xb0;
  DAT_004bc6c2 = 0;
  DAT_004bc6c3 = 0x90;
  VirtualProtect(&DAT_0044ac75,5,0x40,&local_4);
  DAT_0044ac79 = 0x90;
  _DAT_0044ac75 = 0x909001b0;
  VirtualProtect(&DAT_005b47b0,1,0x40,&local_4);
  DAT_005b47b0 = 0xc3;
  VirtualProtect(&DAT_005e63a6,0x13,0x40,&local_4);
  _DAT_005e63a6 = 0x90909090;
  _DAT_005e63aa = 0x90909090;
  _DAT_005e63ae = 0x90909090;
  _DAT_005e63b2 = 0x90909090;
  _DAT_005e63b6 = 0x9090;
  DAT_005e63b8 = 0x90;
  VirtualProtect(&DAT_00621aea,0xc,0x40,&local_4);
  _DAT_00621aea = 0x90909090;
  _DAT_00621aee = 0x90909090;
  _DAT_00621af2 = 0x90909090;
  VirtualProtect(&DAT_0062d331,0xb,0x40,&local_4);
  _DAT_0062d331 = 0x90909090;
  _DAT_0062d335 = 0x90909090;
  _DAT_0062d339 = 0x9090;
  DAT_0062d33b = 0x90;
  VirtualProtect(&DAT_00741fff,0x1b,0x40,&local_4);
  _DAT_00741fff = 0x90909090;
  _DAT_00742003 = 0x90909090;
  _DAT_00742007 = 0x90909090;
  _DAT_0074200b = 0x90909090;
  _DAT_0074200f = 0x90909090;
  _DAT_00742013 = 0x90909090;
  _DAT_00742017 = 0x9090;
  DAT_00742019 = 0x90;
  VirtualProtect(&DAT_00704e8a,5,0x40,&local_4);
  _DAT_00704e8a = 0x90909090;
  DAT_00704e8e = 0x90;
  VirtualProtect(&DAT_004090a0,1,0x40,&local_4);
  DAT_004090a0 = 0xc3;
  VirtualProtect(&DAT_00441482,5,0x40,&local_4);
  _DAT_00441482 = 0x90909090;
  DAT_00441486 = 0x90;
  VirtualProtect(&DAT_00588be0,1,0x40,&local_4);
  DAT_00588be0 = 0xc3;
  VirtualProtect(&DAT_0053c06a,5,0x40,&local_4);
  _DAT_0053c06a = 0x90909090;
  DAT_0053c06e = 0x90;
  VirtualProtect(&DAT_00434272,5,0x40,&local_4);
  _DAT_00434272 = 0x90909090;
  DAT_00434276 = 0x90;
  VirtualProtect((LPVOID)0x60d64d,2,0x40,&local_4);
  DAT_0060d64e = 0x84;
  VirtualProtect(&DAT_00542485,0xb,0x40,&local_4);
  _DAT_00542485 = 0x90909090;
  _DAT_00542489 = 0x90909090;
  _DAT_0054248d = 0x9090;
  DAT_0054248f = 0x90;
  VirtualProtect(&DAT_00612710,3,0x40,&local_4);
  DAT_00612710 = 0x33;
  DAT_00612711 = 0xc0;
  DAT_00612712 = 0xc3;
  VirtualProtect(&DAT_00613ba7,5,0x40,&local_4);
  _DAT_00613ba7 = 0x90909090;
  DAT_00613bab = 0x90;
  VirtualProtect(&DAT_00609a4e,6,0x40,&local_4);
  _DAT_00609a4e = 0x90909090;
  _DAT_00609a52 = 0x9090;
  VirtualProtect(&DAT_006f8cf8,0xc,0x40,&local_4);
  _DAT_006f8cf8 = 0x90909090;
  DAT_006f8cfc = 0x90;
  _DAT_006f8cfd = DAT_101166d0;
  _DAT_006f8d01 = DAT_101166d4;
  DAT_006f8d03 = DAT_101166d6;
  VirtualProtect(&DAT_0053c1c1,5,0x40,&local_4);
  _DAT_0053c1c1 = 0x90909090;
  DAT_0053c1c5 = 0x90;
  VirtualProtect(&DAT_00540040,10,0x40,&local_4);
  _DAT_00540040 = 0x90909090;
  _DAT_00540044 = 0x9090;
  DAT_00540046 = 0x85;
  DAT_00540047 = 0xc9;
  DAT_00540048 = 0x74;
  VirtualProtect(&DAT_0056e5ad,5,0x40,&local_4);
  _DAT_0056e5ad = 0x90909090;
  DAT_0056e5b1 = 0x90;
  VirtualProtect(&DAT_00541df5,5,0x40,&local_4);
  VirtualProtect(&DAT_00609cb4,5,0x40,&local_4);
  _DAT_00609cb4 = 0x90909090;
  DAT_00609cb8 = 0x90;
  VirtualProtect(&DAT_0060f2c4,0x19,0x40,&local_4);
  _DAT_0060f2c4 = 0x90909090;
  _DAT_0060f2c8 = 0x90909090;
  _DAT_0060f2cc = 0x90909090;
  _DAT_0060f2d0 = 0x90909090;
  _DAT_0060f2d4 = 0x90909090;
  _DAT_0060f2d8 = 0x90909090;
  DAT_0060f2dc = 0x90;
  VirtualProtect(&DAT_006b18f1,5,0x40,&local_4);
  _DAT_006b18f1 = 0x90909090;
  DAT_006b18f5 = 0x90;
  VirtualProtect(&DAT_006b9298,5,0x40,&local_4);
  _DAT_006b9298 = 0x90909090;
  DAT_006b929c = 0x90;
  VirtualProtect(&DAT_006f1793,5,0x40,&local_4);
  _DAT_006f1793 = 0x90909090;
  DAT_006f1797 = 0x90;
  VirtualProtect(&DAT_006f86b6,5,0x40,&local_4);
  _DAT_006f86b6 = 0x90909090;
  DAT_006f86ba = 0x90;
  VirtualProtect(&DAT_0047c477,1,0x40,&local_4);
  DAT_0047c477 = 0xeb;
  VirtualProtect(&DAT_0053a984,2,0x40,&local_4);
  DAT_0053a984 = 0xeb;
  DAT_0053a985 = 0x77;
  VirtualProtect(&DAT_0060f289,8,0x40,&local_4);
  _DAT_0060f289 = 0x90909090;
  _DAT_0060f28d = 0x90909090;
  VirtualProtect(&DAT_0060f29d,0x13,0x40,&local_4);
  _DAT_0060f29d = 0x90909090;
  _DAT_0060f2a1 = 0x90909090;
  _DAT_0060f2a5 = 0x90909090;
  _DAT_0060f2a9 = 0x90909090;
  _DAT_0060f2ad = 0x9090;
  DAT_0060f2af = 0x90;
  VirtualProtect(&DAT_0058db5f,9,0x40,&local_4);
  DAT_0058db5f = 0xbd;
  DAT_0058db60 = 0;
  DAT_0058db61 = 0;
  DAT_0058db62 = 0;
  DAT_0058db63 = 0;
  DAT_0058db64 = 0x90;
  DAT_0058db65 = 0x90;
  DAT_0058db66 = 0x90;
  DAT_0058db67 = 0x90;
  VirtualProtect(&DAT_00575b0e,5,0x40,&local_4);
  _DAT_00575b0e = 0x90909090;
  DAT_00575b12 = 0x90;
  VirtualProtect(&DAT_0063adc8,6,0x40,&local_4);
  _DAT_0063adc8 = 0x90909090;
  _DAT_0063adcc = 0x9090;
  VirtualProtect(&DAT_0058fc2e,0x1e,0x40,&local_4);
  _DAT_0058fc2e = 0x90909090;
  _DAT_0058fc32 = 0x90909090;
  _DAT_0058fc36 = 0x90909090;
  _DAT_0058fc3a = 0x90909090;
  _DAT_0058fc3e = 0x90909090;
  _DAT_0058fc42 = 0x90909090;
  _DAT_0058fc46 = 0x90909090;
  _DAT_0058fc4a = 0x9090;
  VirtualProtect(&DAT_005e1e70,2,0x40,&local_4);
  DAT_005e1e70 = 0x33;
  DAT_005e1e71 = 0xc0;
  VirtualProtect(&DAT_006a8500,0x77,0x40,&local_4);
  puVar1 = (undefined4 *)&DAT_006a8500;
  for (iVar2 = 0x1d; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar1 = 0xc3c3c3c3;
    puVar1 = puVar1 + 1;
  }
  *(undefined2 *)puVar1 = 0xc3c3;
  *(undefined1 *)((int)puVar1 + 2) = 0xc3;
  VirtualProtect(&DAT_00593d7c,5,0x40,&local_4);
  _DAT_00593d7c = 0x90909090;
  DAT_00593d80 = 0x90;
  if (DAT_1026e870 == 1) {
    VirtualProtect(&DAT_007469af,2,0x40,&local_4);
    DAT_007469af = 0x33;
    DAT_007469b0 = 0xc0;
  }
  else {
    VirtualProtect(&DAT_007469ff,2,0x40,&local_4);
    DAT_007469ff = 0x33;
    DAT_00746a00 = 0xc0;
  }
  VirtualProtect(&DAT_0061e0c2,4,0x40,&local_4);
  _DAT_0061e0c2 = &DAT_10116700;
  VirtualProtect(&DAT_00454cc9,4,0x40,&local_4);
  _DAT_00454cc9 = &DAT_10116704;
  VirtualProtect(&DAT_005952a6,5,0x40,&local_4);
  _DAT_005952a6 = 0x90909090;
  DAT_005952aa = 0x90;
  VirtualProtect(&DAT_006884c4,6,0x40,&local_4);
  VirtualProtect(&DAT_00688200,6,0x40,&local_4);
  _DAT_006884c4 = 0x90909090;
  _DAT_006884c8 = 0x9090;
  _DAT_00688200 = 0x90909090;
  _DAT_00688204 = 0x9090;
  VirtualProtect(&DAT_00570535,0xf,0x40,&local_4);
  _DAT_00570535 = 0x90909090;
  _DAT_00570539 = 0x90909090;
  _DAT_0057053d = 0x90909090;
  _DAT_00570541 = 0x9090;
  DAT_00570543 = 0x90;
  VirtualProtect(&DAT_005e7847,0x11,0x40,&local_4);
  _DAT_005e7847 = 0x90909090;
  _DAT_005e784b = 0x90909090;
  _DAT_005e784f = 0x90909090;
  _DAT_005e7853 = 0x90909090;
  DAT_005e7857 = 0x90;
  VirtualProtect(&DAT_00570546,0xaf,0x40,&local_4);
  puVar1 = (undefined4 *)&DAT_00570546;
  for (iVar2 = 0x2b; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar1 = 0x90909090;
    puVar1 = puVar1 + 1;
  }
  *(undefined2 *)puVar1 = 0x9090;
  *(undefined1 *)((int)puVar1 + 2) = 0x90;
  VirtualProtect(&DAT_006d1874,0x18,0x40,&local_4);
  _DAT_006d1874 = 0x6d17d5;
  _DAT_006d1878 = 0x6d17d5;
  _DAT_006d187c = 0x6d17d5;
  _DAT_006d1880 = 0x6d17d5;
  _DAT_006d1884 = 0x6d17d5;
  _DAT_006d1888 = 0x6d17d5;
  VirtualProtect(&DAT_0064db49,9,0x40,&local_4);
  _DAT_0064db49 = 0x90909090;
  _DAT_0064db4d = 0x90909090;
  DAT_0064db51 = 0x90;
  VirtualProtect(&DAT_0064bc9f,9,0x40,&local_4);
  _DAT_0064bc9f = 0x90909090;
  _DAT_0064bca3 = 0x90909090;
  DAT_0064bca7 = 0x90;
  VirtualProtect(&DAT_0064b872,9,0x40,&local_4);
  _DAT_0064b872 = 0x90909090;
  _DAT_0064b876 = 0x90909090;
  DAT_0064b87a = 0x90;
  VirtualProtect(&DAT_005e7d62,5,0x40,&local_4);
  DAT_005e7d62 = 0x5e;
  DAT_005e7d63 = 0x5d;
  DAT_005e7d64 = 0xc2;
  DAT_005e7d65 = 0x1c;
  DAT_005e7d66 = 0;
  VirtualProtect(&DAT_006348f6,4,0x40,&local_4);
  _DAT_006348f6 = 0xffffffff;
  VirtualProtect(&DAT_00634de2,4,0x40,&local_4);
  _DAT_00634de2 = 0xffffffff;
  VirtualProtect((LPVOID)0x71a220,0x400,0x40,&local_4);
  DAT_0071a223 = 3;
  DAT_0071a5d5 = 3;
  DAT_0071a247 = 3;
  DAT_0071a282 = 3;
  DAT_0071a26a = 3;
  DAT_0071a2e5 = 3;
  DAT_0071a3ac = 3;
  DAT_0071a4b9 = 3;
  DAT_0071a53c = 3;
  DAT_0071a37f = 3;
  DAT_0071a518 = 3;
  DAT_0071a525 = 3;
  DAT_0071a54b = 3;
  DAT_0071a5b6 = 3;
  DAT_0071a3bb = 3;
  VirtualProtect(&DAT_007361b2,4,0x40,&local_4);
  _DAT_007361b2 = &DAT_101166dc;
  VirtualProtect(&DAT_007361cb,4,0x40,&local_4);
  _DAT_007361cb = &DAT_101166d8;
  VirtualProtect(&DAT_007361e0,4,0x40,&local_4);
  _DAT_007361e0 = &DAT_101166dc;
  VirtualProtect(&DAT_007361f5,4,0x40,&local_4);
  _DAT_007361f5 = &DAT_101166d8;
  VirtualProtect(&DAT_00524582,5,0x40,&local_4);
  _DAT_00524582 = 0x90909090;
  DAT_00524586 = 0x90;
  VirtualProtect(&DAT_00712025,1,0x40,&local_4);
  DAT_00712025 = 1;
  VirtualProtect((LPVOID)0x858b90,4,0x40,&local_4);
  VirtualProtect(&DAT_0053bf28,5,0x40,&local_4);
  _DAT_0053bf28 = 0x90909090;
  DAT_0053bf2c = 0x90;
  VirtualProtect(&DAT_00859520,8,0x40,&local_4);
  VirtualProtect(&DAT_00c17044,8,0x40,&local_4);
  VirtualProtect(&DAT_004c3a5b,10,0x40,&local_4);
  _DAT_004c3a5b = 0x90909090;
  _DAT_004c3a5f = 0x90909090;
  _DAT_004c3a63 = 0x9090;
  VirtualProtect(&DAT_0047bf54,4,0x40,&local_4);
  InstallScriptOpcodeHooks();
  return;
}

/* ---- 100ab1c0 CPlayerPed::Unk_100AB1C0  size=20  callers=0  [reversed] ----
 */
/* samp-re: reversed */

int CPlayerPed::Unk_100AB1C0(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x329) != 0) {
    return in_ECX + 0x2fd;
  }
  return 0;
}

/* ---- 100ab1e0 CPlayerPed::CPlayerPed  size=308  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::CPlayerPed(void)

{
  undefined4 uVar1;
  undefined4 *in_ECX;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  int local_10;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e4748;
  local_c = ExceptionList;
  puVar4 = in_ECX;
  ExceptionList = &local_c;
  for (iVar2 = 0xf; puVar4 = puVar4 + 1, iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = 0;
  }
  local_4 = 0;
  *in_ECX = &PTR_ScalarDelete_100ed0fc;
  in_ECX[0x11] = 1;
  uVar1 = game::FindPlayerPedGta();
  in_ECX[0xa9] = uVar1;
  uVar1 = game::FindPlayerPedGta();
  in_ECX[0x10] = uVar1;
  *(undefined1 *)(in_ECX + 0xac) = 0;
  game::SetPedSlot(0,in_ECX[0xa9]);
  game::ScriptCommand(&DAT_100ecf80,in_ECX[0x11],1);
  game::ScriptCommand(&DAT_100ece40,in_ECX[0x11],0);
  in_ECX[0xaa] = 1;
  in_ECX[0xab] = 1;
  *(undefined4 *)((int)in_ECX + 0x2cd) = 0;
  *(undefined4 *)((int)in_ECX + 0x2b9) = 0;
  *(undefined4 *)((int)in_ECX + 0x2f2) = 0;
  *(undefined4 *)((int)in_ECX + 0x2d2) = 0;
  *(undefined4 *)((int)in_ECX + 0x2de) = 0;
  *(undefined4 *)((int)in_ECX + 0x2e2) = 0;
  in_ECX[0x12] = 0;
  *(undefined4 *)((int)in_ECX + 0x2e6) = 0;
  *(undefined4 *)((int)in_ECX + 0x2c1) = 0;
  *(undefined4 *)((int)in_ECX + 0x2c5) = 0;
  *(undefined4 *)((int)in_ECX + 0x2c9) = 0;
  *(undefined1 *)((int)in_ECX + 0x2f6) = 0;
  *(undefined1 *)((int)in_ECX + 0x2f7) = 0;
  *(undefined1 *)(in_ECX + 0xbe) = 0;
  puVar4 = in_ECX + 0x1d;
  puVar3 = in_ECX + 0x9f;
  local_10 = 10;
  do {
    puVar3[-0x8c] = 0;
    *puVar3 = 0;
    puVar5 = puVar4;
    for (iVar2 = 0xd; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar5 = 0;
      puVar5 = puVar5 + 1;
    }
    puVar3 = puVar3 + 1;
    puVar4 = puVar4 + 0xd;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  *(undefined4 *)((int)in_ECX + 0x2f9) = 0;
  ExceptionList = local_c;
  return;
}

/* ---- 100ab320 CPlayerPed::Unk_100AB320  size=23  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AB320(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  uVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
  *(undefined4 *)(in_ECX + 0x2a4) = uVar1;
  *(undefined4 *)(in_ECX + 0x40) = uVar1;
  return;
}

/* ---- 100ab340 CPlayerPed::Unk_100AB340  size=29  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AB340(void)

{
  int in_ECX;
  
  (*(code *)0x60cd20)(0,*(undefined4 *)(in_ECX + 0x2a4));
  return;
}

/* ---- 100ab360 CPlayerPed::GetSpecialKey  size=39  callers=3  [reversed] ----
 */
/* samp-re: reversed */

byte CPlayerPed::GetSpecialKey(void)

{
  int iVar1;
  
  iVar1 = game::GetPadState();
  if (*(short *)(iVar1 + 0x16) != 0) {
    return 1;
  }
  if (*(short *)(iVar1 + 0x14) != 0) {
    return 2;
  }
  return (*(short *)(iVar1 + 0x12) == 0) - 1U & 3;
}

/* ---- 100ab3a0 CPlayerPed::SetCameraAim  size=21  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::SetCameraAim(undefined4 param_1)

{
  int in_ECX;
  
  game::SetCameraAim(*(undefined1 *)(in_ECX + 0x2b0),param_1);
  return;
}

/* ---- 100ab3c0 CPlayerPed::GetCurrentWeapon  size=61  callers=15  [reversed] ----
 */
/* samp-re: reversed */

undefined1 CPlayerPed::GetCurrentWeapon(void)

{
  int iVar1;
  int in_ECX;
  int local_4;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    local_4 = in_ECX;
    iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
    if (iVar1 != 0) {
      game::ScriptCommand(&DAT_100ece04,*(undefined4 *)(in_ECX + 0x44),&local_4);
      return (undefined1)local_4;
    }
  }
  return 0;
}

/* ---- 100ab400 CPlayerPed::GetVehicleRef  size=24  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::GetVehicleRef(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) == 0) {
    return;
  }
  game::GetVehicleRef(*(undefined4 *)(*(int *)(in_ECX + 0x2a4) + 0x58c));
  return;
}

/* ---- 100ab420 CPlayerPed::Unk_100AB420  size=39  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AB420(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2cd) != 0) {
    game::ScriptCommand(&DAT_100ecda0,*(int *)(in_ECX + 0x2cd));
  }
  *(undefined4 *)(in_ECX + 0x2cd) = 0;
  return;
}

/* ---- 100ab450 CPlayerPed::Unk_100AB450  size=20  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::Unk_100AB450(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    uVar1 = game::Unk_100B3930(*(int *)(in_ECX + 0x2a4));
    return uVar1;
  }
  return 0;
}

/* ---- 100ab470 CPlayerPed::Unk_100AB470  size=72  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AB470
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
               undefined4 param_5)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
    if (iVar1 != 0) {
      game::ScriptCommand(&DAT_100ece2c,*(undefined4 *)(in_ECX + 0x44),param_1,param_2,param_3,
                          param_4,param_5);
    }
  }
  return;
}

/* ---- 100ab4c0 CPlayerPed::GetHealth  size=24  callers=4  [reversed] ----
 */
/* samp-re: reversed */

float10 CPlayerPed::GetHealth(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) == 0) {
    return (float10)0.0;
  }
  return (float10)*(float *)(*(int *)(in_ECX + 0x2a4) + 0x540);
}

/* ---- 100ab4e0 CPlayerPed::SetHealth  size=23  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::SetHealth(undefined4 param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    *(undefined4 *)(*(int *)(in_ECX + 0x2a4) + 0x540) = param_1;
  }
  return;
}

/* ---- 100ab500 CPlayerPed::GetArmour  size=24  callers=3  [reversed] ----
 */
/* samp-re: reversed */

float10 CPlayerPed::GetArmour(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) == 0) {
    return (float10)0.0;
  }
  return (float10)*(float *)(*(int *)(in_ECX + 0x2a4) + 0x548);
}

/* ---- 100ab520 CPlayerPed::Unk_100AB520  size=23  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AB520(undefined4 param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    *(undefined4 *)(*(int *)(in_ECX + 0x2a4) + 0x548) = param_1;
  }
  return;
}

/* ---- 100ab540 CPlayerPed::GetPedFlags  size=18  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::GetPedFlags(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) == 0) {
    return 0;
  }
  return *(undefined4 *)(*(int *)(in_ECX + 0x2a4) + 0x46c);
}

/* ---- 100ab560 CPlayerPed::SetPedFlags  size=23  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::SetPedFlags(undefined4 param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    *(undefined4 *)(*(int *)(in_ECX + 0x2a4) + 0x46c) = param_1;
  }
  return;
}

/* ---- 100ab580 CPlayerPed::Unk_100AB580  size=38  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::Unk_100AB580(void)

{
  int in_ECX;
  
  if ((*(int *)(in_ECX + 0x2a4) != 0) && (0.0 < *(float *)(*(int *)(in_ECX + 0x2a4) + 0x540))) {
    return 0;
  }
  return 1;
}

/* ---- 100ab5b0 CPlayerPed::GetPedState  size=13  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::GetPedState(void)

{
  int in_ECX;
  
  return CONCAT31((int3)((uint)*(int *)(in_ECX + 0x2a4) >> 8),
                  *(undefined1 *)(*(int *)(in_ECX + 0x2a4) + 0x530));
}

/* ---- 100ab5c0 CPlayerPed::SetPedStateRaw  size=24  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::SetPedStateRaw(byte param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    *(uint *)(*(int *)(in_ECX + 0x2a4) + 0x530) = (uint)param_1;
  }
  return;
}

/* ---- 100ab5e0 CPlayerPed::Unk_100AB5E0  size=24  callers=27  [reversed] ----
 */
/* samp-re: reversed */

uint CPlayerPed::Unk_100AB5E0(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) == 0) {
    return 0;
  }
  return *(uint *)(*(int *)(in_ECX + 0x2a4) + 0x46c) >> 8 & 1;
}

/* ---- 100ab600 CPlayerPed::GetRotation  size=118  callers=0  [reversed] ----
 */
/* samp-re: reversed */

float10 CPlayerPed::GetRotation(void)

{
  int iVar1;
  int in_ECX;
  float10 fVar2;
  undefined1 local_40 [16];
  float local_30;
  float local_2c;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
    if (iVar1 != 0) {
      CEntity::GetMatrix(local_40);
      fVar2 = (float10)fpatan(-(float10)local_30,(float10)local_2c);
      fVar2 = fVar2 * (float10)57.295776;
      if (fVar2 < (float10)0.0) {
        return fVar2 + (float10)360.0;
      }
      if ((float10)360.0 <= fVar2) {
        fVar2 = fVar2 - (float10)360.0;
      }
      return fVar2;
    }
  }
  return (float10)0.0;
}

/* ---- 100ab680 CPlayerPed::ForceTargetRotation  size=75  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::ForceTargetRotation(undefined4 param_1)

{
  int iVar1;
  int in_ECX;
  float10 fVar2;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
    if (iVar1 != 0) {
      fVar2 = (float10)game::DegToHeading(param_1);
      *(float *)(*(int *)(in_ECX + 0x2a4) + 0x55c) = (float)fVar2;
      fVar2 = (float10)game::DegToHeading(param_1);
      *(float *)(*(int *)(in_ECX + 0x2a4) + 0x558) = (float)fVar2;
    }
  }
  return;
}

/* ---- 100ab6d0 CPlayerPed::SetRotation  size=96  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::SetRotation(float param_1)

{
  int iVar1;
  int in_ECX;
  float10 fVar2;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
    if (iVar1 != 0) {
      fVar2 = (float10)game::DegToHeading();
      *(float *)(*(int *)(in_ECX + 0x2a4) + 0x55c) = (float)fVar2;
      fVar2 = (float10)game::DegToHeading(param_1);
      *(float *)(*(int *)(in_ECX + 0x2a4) + 0x558) = (float)fVar2;
      game::ScriptCommand(&DAT_100ececc,*(undefined4 *)(in_ECX + 0x44),(double)param_1);
    }
  }
  return;
}

/* ---- 100ab730 CPlayerPed::IsAPassenger  size=60  callers=9  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::IsAPassenger(void)

{
  int iVar1;
  int iVar2;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 0x2a4);
  iVar2 = *(int *)(iVar1 + 0x58c);
  if (((iVar2 != 0) && ((*(uint *)(iVar1 + 0x46c) & 0x100) != 0)) &&
     ((*(int *)(iVar2 + 0x460) != iVar1 ||
      ((*(short *)(iVar2 + 0x22) == 0x23a || (*(short *)(iVar2 + 0x22) == 0x239)))))) {
    return 1;
  }
  return 0;
}

/* ---- 100ab770 CPlayerPed::GetGtaVehicle  size=13  callers=11  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::GetGtaVehicle(void)

{
  int in_ECX;
  
  return *(undefined4 *)(*(int *)(in_ECX + 0x2a4) + 0x58c);
}

/* ---- 100ab780 CPlayerPed::Unk_100AB780  size=66  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AB780(void)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 0x2a4);
  *DAT_10113960 = *(undefined1 *)(in_ECX + 0x2b0);
  if (iVar1 != 0) {
    (*(code *)0x5e6320)(iVar1);
    *DAT_10113960 = 0;
    return;
  }
  *DAT_10113960 = 0;
  return;
}

/* ---- 100ab7d0 CPlayerPed::SetArmedWeapon  size=174  callers=14  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::SetArmedWeapon(undefined4 param_1,char param_2)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
    if (iVar1 != 0) {
      *DAT_10113960 = *(undefined1 *)(in_ECX + 0x2b0);
      game::SaveLocalWeaponSkills();
      game::ApplyPlayerWeaponSkills(*(undefined1 *)(in_ECX + 0x2b0));
      iVar1 = *(int *)(in_ECX + 0x2a4);
      if (((iVar1 == 0) || ((*(uint *)(iVar1 + 0x46c) & 0x100) == 0)) && (param_2 == '\0')) {
        game::ScriptCommand(&DAT_100ecdf0,*(undefined4 *)(in_ECX + 0x44),param_1);
        game::RestoreLocalWeaponSkills();
        *DAT_10113960 = 0;
        return;
      }
      if (iVar1 != 0) {
        (*(code *)0x5e6280)(param_1);
      }
      game::RestoreLocalWeaponSkills();
      *DAT_10113960 = 0;
    }
  }
  return;
}

/* ---- 100ab880 CPlayerPed::Unk_100AB880  size=33  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AB880(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    (*(code *)0x5e6370)(0,*(int *)(in_ECX + 0x2a4));
  }
  return;
}

/* ---- 100ab8b0 CPlayerPed::GetCurrentWeaponSlot  size=31  callers=2  [reversed] ----
 */
/* samp-re: reversed */

int CPlayerPed::GetCurrentWeaponSlot(void)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 0x2a4);
  if (iVar1 != 0) {
    return (uint)*(byte *)(iVar1 + 0x718) * 0x1c + 0x5a0 + iVar1;
  }
  return 0;
}

/* ---- 100ab8d0 CPlayerPed::Unk_100AB8D0  size=59  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::Unk_100AB8D0(void)

{
  uint *puVar1;
  int iVar2;
  int in_ECX;
  
  iVar2 = *(int *)(in_ECX + 0x2a4);
  if ((((iVar2 != 0) &&
       (puVar1 = (uint *)((uint)*(byte *)(iVar2 + 0x718) * 0x1c + 0x5a0 + iVar2),
       puVar1 != (uint *)0x0)) && (0xf < *puVar1)) && ((*puVar1 != 0x2e && (puVar1[3] == 0)))) {
    return 0;
  }
  return 1;
}

/* ---- 100ab910 CPlayerPed::GetDistanceToVehicle  size=89  callers=1  [reversed] ----
 */
/* samp-re: reversed */

float10 CPlayerPed::GetDistanceToVehicle(void)

{
  undefined1 local_80 [48];
  float local_50;
  float local_4c;
  float local_48;
  undefined1 local_40 [48];
  float local_10;
  float local_c;
  float local_8;
  
  CEntity::GetMatrix(local_80);
  CEntity::GetMatrix(local_40);
  return SQRT(((float10)local_48 - (float10)local_8) * ((float10)local_48 - (float10)local_8) +
              ((float10)local_4c - (float10)local_c) * ((float10)local_4c - (float10)local_c) +
              ((float10)local_50 - (float10)local_10) * ((float10)local_50 - (float10)local_10));
}

/* ---- 100ab970 CPlayerPed::GetVehicleSeatID  size=138  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::GetVehicleSeatID(void)

{
  int iVar1;
  int iVar2;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 0x2a4);
  if ((*(char *)(iVar1 + 0x530) == '2') && (iVar2 = *(int *)(iVar1 + 0x58c), iVar2 != 0)) {
    if (*(int *)(iVar2 + 0x460) == iVar1) {
      return 0;
    }
    if (*(int *)(iVar2 + 0x464) == iVar1) {
      return 1;
    }
    if (*(int *)(iVar2 + 0x468) == iVar1) {
      return 2;
    }
    if (*(int *)(iVar2 + 0x46c) == iVar1) {
      return 3;
    }
    if (*(int *)(iVar2 + 0x470) == iVar1) {
      return 4;
    }
    if (*(int *)(iVar2 + 0x474) == iVar1) {
      return 5;
    }
    if (*(int *)(iVar2 + 0x478) == iVar1) {
      return 6;
    }
    if (*(int *)(iVar2 + 0x47c) == iVar1) {
      return 7;
    }
  }
  return 0xffffffff;
}

/* ---- 100aba00 CPlayerPed::PutInVehicleSeat  size=382  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::PutInVehicleSeat(undefined4 param_1,int param_2)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  undefined4 uVar5;
  int in_ECX;
  
  if (((*(int *)(in_ECX + 0x2a4) != 0) && (iVar2 = game::GetVehicleFromRef(param_1), iVar2 != 0)) &&
     (iVar2 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44)), iVar2 != 0)) {
    cVar1 = GetCurrentWeapon();
    if (cVar1 == '.') {
      SetArmedWeapon(0,0);
    }
    piVar3 = (int *)game::GetVehicleFromRef(param_1);
    if ((((float)piVar3[0x130] != 0.0) && (*piVar3 != 0x863c40)) &&
       (((iVar2 = game::GetVehicleType(piVar3), iVar2 != 1 &&
         (iVar2 = game::GetVehicleType(piVar3), iVar2 != 2)) ||
        (param_2 <= (int)(uint)*(byte *)(piVar3 + 0x122))))) {
      if (param_2 == 0) {
        if ((piVar3[0x118] != 0) && ((*(uint *)(piVar3[0x118] + 0x46c) & 0x100) != 0)) {
          return;
        }
        game::ScriptCommand(&DAT_100ece18,*(undefined4 *)(in_ECX + 0x44),param_1);
      }
      else {
        game::ScriptCommand(&DAT_100ecf1c,*(undefined4 *)(in_ECX + 0x44),param_1,param_2 + -1);
      }
      iVar2 = *(int *)(in_ECX + 0x2a4);
      iVar4 = game::FindPlayerPedGta();
      if ((iVar2 == iVar4) && ((*(uint *)(iVar2 + 0x46c) & 0x100) != 0)) {
        CCamera::Unk_1009D030();
      }
      if (g_pNetGame != 0) {
        uVar5 = CVehiclePool::FindIDFromGtaPtr(piVar3);
        if (((((ushort)uVar5 != 0xffff) && ((ushort)uVar5 < 0x7d1)) &&
            (iVar2 = CVehiclePool::GetAt(uVar5), iVar2 != 0)) &&
           ((iVar4 = CVehicle::Unk_100B6BD0(), iVar4 != 0 &&
            (iVar4 = game::FindPlayerPedGta(), *(int *)(in_ECX + 0x2a4) == iVar4)))) {
          game::ScriptCommand(&DAT_100ecd8c,*(undefined4 *)(iVar2 + 0x44),3,2);
        }
      }
    }
  }
  return;
}

/* ---- 100abb80 CPlayerPed::PutDirectlyInVehicle  size=203  callers=2  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CPlayerPed::PutDirectlyInVehicle(undefined4 param_1,int param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int in_ECX;
  
  if (((*(int *)(in_ECX + 0x2a4) != 0) && (iVar2 = game::GetVehicleFromRef(param_1), iVar2 != 0)) &&
     (iVar3 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44)), iVar3 != 0)) {
    _DAT_1015135c = 1;
    cVar1 = GetCurrentWeapon();
    if (cVar1 == '.') {
      SetArmedWeapon(0,0);
    }
    if (param_2 != 0) {
      if ((*(short *)(iVar2 + 0x22) == 0x23a) &&
         (iVar2 = game::FindPlayerPedGta(), *(int *)(in_ECX + 0x2a4) == iVar2)) {
        game::ScriptCommand(&DAT_100ecf1c,*(undefined4 *)(in_ECX + 0x44),param_1,0xffffffff);
        return;
      }
      game::ScriptCommand(&DAT_100ecea4,*(undefined4 *)(in_ECX + 0x44),param_1,3000,0xffffffff);
      return;
    }
    game::ScriptCommand(&DAT_100ece90,*(undefined4 *)(in_ECX + 0x44),param_1,3000);
  }
  return;
}

/* ---- 100abc50 CPlayerPed::RemoveFromVehicle  size=138  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::RemoveFromVehicle(void)

{
  int iVar1;
  undefined4 uVar2;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
    if (((iVar1 != 0) && (iVar1 = *(int *)(in_ECX + 0x2a4), (*(uint *)(iVar1 + 0x46c) & 0x100) != 0)
        ) && (iVar1 != 0)) {
      iVar1 = game::GetVehicleRef(*(undefined4 *)(iVar1 + 0x58c));
      if (iVar1 != 0) {
        uVar2 = 0;
        if (*(int *)(in_ECX + 0x2a4) != 0) {
          uVar2 = game::GetVehicleRef(*(undefined4 *)(*(int *)(in_ECX + 0x2a4) + 0x58c));
        }
        iVar1 = game::GetVehicleFromRef(uVar2);
        if (((iVar1 != 0) && (*(short *)(iVar1 + 0x22) != 0x23a)) &&
           (*(short *)(iVar1 + 0x22) != 0x21a)) {
          uVar2 = GetVehicleRef();
          game::ScriptCommand(&DAT_100eceb8,*(undefined4 *)(in_ECX + 0x44),uVar2);
        }
      }
    }
  }
  return;
}

/* ---- 100abce0 CPlayerPed::Unk_100ABCE0  size=84  callers=7  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100ABCE0(float param_1,float param_2,float param_3)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = game::GetPedFromRef();
  if (((iVar1 != 0) && (*(int *)(in_ECX + 0x2a4) != 0)) &&
     ((*(uint *)(*(int *)(in_ECX + 0x2a4) + 0x46c) & 0x100) != 0)) {
    game::ScriptCommand(&DAT_100ece7c,*(undefined4 *)(in_ECX + 0x44),(double)param_1,(double)param_2
                        ,(double)param_3);
  }
  return;
}

/* ---- 100abd40 CPlayerPed::IsEnteringVehicle  size=98  callers=3  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::IsEnteringVehicle(void)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
  if ((((iVar1 != 0) && (*(int *)(in_ECX + 0x2a4) != 0)) &&
      (iVar1 = *(int *)(*(int *)(in_ECX + 0x2a4) + 0x47c), iVar1 != 0)) &&
     (iVar1 = *(int *)(iVar1 + 0x10), iVar1 != 0)) {
    iVar1 = game::GetTaskType(iVar1);
    if ((iVar1 == 700) || (iVar1 == 0x2c8)) {
      return 2;
    }
    if ((iVar1 == 0x2bd) || (iVar1 == 0x2c9)) {
      return 1;
    }
  }
  return 0;
}

/* ---- 100abdb0 CPlayerPed::IsExitingVehicle  size=70  callers=4  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::IsExitingVehicle(void)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
  if ((((iVar1 != 0) && (*(int *)(in_ECX + 0x2a4) != 0)) &&
      (iVar1 = *(int *)(*(int *)(in_ECX + 0x2a4) + 0x47c), iVar1 != 0)) &&
     (iVar1 = *(int *)(iVar1 + 0x10), iVar1 != 0)) {
    iVar1 = game::GetTaskType(iVar1);
    if (iVar1 == 0x2c0) {
      return 1;
    }
  }
  return 0;
}

/* ---- 100abe00 CPlayerPed::IsDucking  size=44  callers=3  [reversed] ----
 */
/* samp-re: reversed */

uint CPlayerPed::IsDucking(void)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
  if ((iVar1 != 0) && (*(int *)(in_ECX + 0x2a4) != 0)) {
    return *(uint *)(*(int *)(in_ECX + 0x2a4) + 0x46c) >> 0x1a & 1;
  }
  return 0;
}

/* ---- 100abe30 CPlayerPed::StartDucking  size=88  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::StartDucking(void)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
  if (((iVar1 != 0) && (*(int *)(in_ECX + 0x2a4) != 0)) &&
     ((*(uint *)(*(int *)(in_ECX + 0x2a4) + 0x46c) & 0x100) == 0)) {
    iVar1 = IsDucking();
    if ((iVar1 == 0) && (*(int *)(*(int *)(in_ECX + 0x2a4) + 0x47c) != 0)) {
      (*(code *)0x601230)(0);
    }
  }
  return;
}

/* ---- 100abe90 CPlayerPed::StopDucking  size=38  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::StopDucking(void)

{
  uint *puVar1;
  int iVar2;
  int in_ECX;
  
  iVar2 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
  if ((iVar2 != 0) && (*(int *)(in_ECX + 0x2a4) != 0)) {
    puVar1 = (uint *)(*(int *)(in_ECX + 0x2a4) + 0x46c);
    *puVar1 = *puVar1 & 0xfbffffff;
  }
  return;
}

/* ---- 100abec0 CPlayerPed::SetInitialState  size=52  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::SetInitialState(float *param_1,float param_2)

{
  game::ScriptCommand(&DAT_100ecdc8,(double)*param_1,(double)param_1[1],(double)param_1[2],
                      (double)param_2,0);
  return;
}

/* ---- 100abf00 CPlayerPed::Unk_100ABF00  size=178  callers=8  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100ABF00(int param_1)

{
  int iVar1;
  int in_ECX;
  undefined1 local_40 [48];
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
  if (iVar1 != 0) {
    if (param_1 == 0) {
      game::ScriptCommand(&DAT_100ecddc,*(undefined1 *)(in_ECX + 0x2b0),0);
      game::ScriptCommand(&DAT_100ecef4,*(undefined4 *)(in_ECX + 0x44),1);
      return;
    }
    game::ScriptCommand(&DAT_100ecddc,*(undefined1 *)(in_ECX + 0x2b0),1);
    game::ScriptCommand(&DAT_100ecef4,*(undefined4 *)(in_ECX + 0x44),0);
    if ((*(int *)(in_ECX + 0x2a4) == 0) ||
       ((*(uint *)(*(int *)(in_ECX + 0x2a4) + 0x46c) & 0x100) == 0)) {
      CEntity::GetMatrix(local_40);
      CEntity::Teleport(local_10,local_c,local_8);
    }
  }
  return;
}

/* ---- 100abfc0 CPlayerPed::GetDeathInfo  size=446  callers=1  [reversed] ----
 */
/* samp-re: reversed */

byte CPlayerPed::GetDeathInfo(short *param_1)

{
  byte bVar1;
  int iVar2;
  short sVar3;
  int in_ECX;
  
  if (g_pNetGame == 0) {
    *param_1 = -1;
    return 0xff;
  }
  iVar2 = *(int *)(in_ECX + 0x2a4);
  if (iVar2 != 0) {
    bVar1 = *(byte *)(iVar2 + 0x760);
    if (((bVar1 < 0x2b) || (bVar1 == 0x32)) || (bVar1 == 0x33)) {
      if (*(int *)(iVar2 + 0x764) != 0) {
        sVar3 = CPlayerPool::FindRemotePlayerIDFromGtaPtr(*(int *)(iVar2 + 0x764));
        if (sVar3 != -1) {
LAB_100ac101:
          *param_1 = sVar3;
          return bVar1;
        }
        sVar3 = CVehiclePool::FindIDFromGtaPtr(*(undefined4 *)(*(int *)(in_ECX + 0x2a4) + 0x764));
        if (sVar3 != -1) {
          sVar3 = CPlayerPool::FindRemotePlayerIDFromGtaPtr
                            (*(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x2a4) + 0x764) + 0x460));
          if (sVar3 != -1) goto LAB_100ac101;
        }
      }
      *param_1 = -1;
      return 0xff;
    }
    if (bVar1 == 0x35) {
      *param_1 = -1;
      return 0x35;
    }
    if (bVar1 == 0x31) {
      if (*(int *)(iVar2 + 0x764) != 0) {
        sVar3 = CVehiclePool::FindIDFromGtaPtr(*(int *)(iVar2 + 0x764));
        if (sVar3 != -1) {
          sVar3 = CPlayerPool::FindRemotePlayerIDFromGtaPtr
                            (*(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x2a4) + 0x764) + 0x460));
          if (sVar3 != -1) {
            *param_1 = sVar3;
            return 0x31;
          }
        }
      }
    }
    else if ((bVar1 == 0x36) && (*(int *)(iVar2 + 0x764) != 0)) {
      sVar3 = CVehiclePool::FindIDFromGtaPtr(*(int *)(iVar2 + 0x764));
      if (sVar3 == -1) {
        *param_1 = -1;
        return 0x36;
      }
      sVar3 = CPlayerPool::FindRemotePlayerIDFromGtaPtr
                        (*(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x2a4) + 0x764) + 0x460));
      if (sVar3 != -1) {
        *param_1 = sVar3;
        return 0x36;
      }
    }
  }
  *param_1 = -1;
  return 0xff;
}

/* ---- 100ac180 CPlayerPed::GetContactEntity  size=174  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::GetContactEntity(void)

{
  int iVar1;
  int in_ECX;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  float local_44;
  undefined4 local_40;
  undefined4 local_3c;
  float local_38;
  undefined1 local_34 [52];
  
  if ((*(int *)(in_ECX + 0x2a4) != 0) &&
     ((*(uint *)(*(int *)(in_ECX + 0x2a4) + 0x46c) & 0x100) == 0)) {
    iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
    if (iVar1 != 0) {
      iVar1 = *(int *)(in_ECX + 0x2a4);
      local_4c = *(undefined4 *)(*(int *)(iVar1 + 0x14) + 0x30);
      local_48 = *(undefined4 *)(*(int *)(iVar1 + 0x14) + 0x34);
      local_44 = *(float *)(*(int *)(iVar1 + 0x14) + 0x38) - 0.25;
      local_38 = local_44 - 1.75;
      local_40 = local_4c;
      local_3c = local_48;
      game::Unk_100B3280(&local_4c,&local_40,local_34,&local_50,0,1,0,1,0,0,0,0);
      return local_50;
    }
  }
  return 0;
}

/* ---- 100ac230 CPlayerPed::Unk_100AC230  size=78  callers=2  [reversed] ----
 */
/* samp-re: reversed */

int CPlayerPed::Unk_100AC230(void)

{
  undefined4 *puVar1;
  int iVar2;
  int in_ECX;
  undefined4 local_8;
  
  iVar2 = *(int *)(in_ECX + 0x2a4);
  if (iVar2 != 0) {
    if (iVar2 == 0) {
      puVar1 = (undefined4 *)0x0;
    }
    else {
      puVar1 = (undefined4 *)((uint)*(byte *)(iVar2 + 0x718) * 0x1c + 0x5a0 + iVar2);
    }
    iVar2 = CGame::Unk_100A0CB0(*puVar1,1);
    local_8 = iVar2 + 0x24;
  }
  return local_8;
}

/* ---- 100ac280 CPlayerPed::HandsUp  size=69  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::HandsUp(void)

{
  int iVar1;
  int in_ECX;
  
  if ((*(int *)(in_ECX + 0x2a4) != 0) &&
     ((*(uint *)(*(int *)(in_ECX + 0x2a4) + 0x46c) & 0x100) == 0)) {
    iVar1 = CEntity::Unk_1009ECC0();
    if (iVar1 != 0) {
      iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
      if (iVar1 != 0) {
        game::ScriptCommand(&DAT_100ed05c,*(undefined4 *)(in_ECX + 0x44),0xfffffffe);
      }
    }
  }
  return;
}

/* ---- 100ac2d0 CPlayerPed::HasHandsUp  size=88  callers=3  [reversed] ----
 */
/* samp-re: reversed */

bool CPlayerPed::HasHandsUp(void)

{
  int *piVar1;
  int iVar2;
  int in_ECX;
  
  if ((*(int *)(in_ECX + 0x2a4) != 0) &&
     ((*(uint *)(*(int *)(in_ECX + 0x2a4) + 0x46c) & 0x100) == 0)) {
    iVar2 = CEntity::Unk_1009ECC0();
    if (iVar2 != 0) {
      iVar2 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
      if ((iVar2 != 0) &&
         (piVar1 = *(int **)(*(int *)(*(int *)(in_ECX + 0x2a4) + 0x47c) + 0x10),
         piVar1 != (int *)0x0)) {
        return *piVar1 == 0x85a29c;
      }
    }
  }
  return false;
}

/* ---- 100ac330 CPlayerPed::Unk_100AC330  size=72  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AC330(undefined4 param_1)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    iVar1 = CEntity::Unk_1009ECC0();
    if (iVar1 != 0) {
      iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
      if (iVar1 != 0) {
        (*(code *)0x5e4390)(param_1,1);
      }
    }
  }
  return;
}

/* ---- 100ac380 CPlayerPed::Unk_100AC380  size=57  callers=1  [reversed] ----
 */
/* samp-re: reversed */

bool CPlayerPed::Unk_100AC380(void)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 0x2a4);
  if (((iVar1 != 0) && ((*(uint *)(iVar1 + 0x46c) & 0x100) == 0)) &&
     (iVar1 = *(int *)(*(int *)(iVar1 + 0x47c) + 0x10), iVar1 != 0)) {
    iVar1 = game::GetTaskType(iVar1);
    return iVar1 == 0xd3;
  }
  return false;
}

/* ---- 100ac3c0 CPlayerPed::Unk_100AC3C0  size=57  callers=0  [reversed] ----
 */
/* samp-re: reversed */

bool CPlayerPed::Unk_100AC3C0(void)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 0x2a4);
  if (((iVar1 != 0) && ((*(uint *)(iVar1 + 0x46c) & 0x100) == 0)) &&
     (iVar1 = *(int *)(*(int *)(iVar1 + 0x47c) + 0x18), iVar1 != 0)) {
    iVar1 = game::GetTaskType(iVar1);
    return iVar1 == 0x3f8;
  }
  return false;
}

/* ---- 100ac400 CPlayerPed::Unk_100AC400  size=57  callers=1  [reversed] ----
 */
/* samp-re: reversed */

bool CPlayerPed::Unk_100AC400(void)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 0x2a4);
  if (((iVar1 != 0) && ((*(uint *)(iVar1 + 0x46c) & 0x100) == 0)) &&
     (iVar1 = *(int *)(*(int *)(iVar1 + 0x47c) + 4), iVar1 != 0)) {
    iVar1 = game::GetTaskType(iVar1);
    return iVar1 == 0xd0;
  }
  return false;
}

/* ---- 100ac440 CPlayerPed::Unk_100AC440  size=57  callers=1  [reversed] ----
 */
/* samp-re: reversed */

bool CPlayerPed::Unk_100AC440(void)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 0x2a4);
  if (((iVar1 != 0) && ((*(uint *)(iVar1 + 0x46c) & 0x100) == 0)) &&
     (iVar1 = *(int *)(*(int *)(iVar1 + 0x47c) + 0xc), iVar1 != 0)) {
    iVar1 = game::GetTaskType(iVar1);
    return iVar1 == 0x10c;
  }
  return false;
}

/* ---- 100ac480 CPlayerPed::StartJetpack  size=67  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::StartJetpack(void)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    *DAT_10113960 = *(undefined1 *)(in_ECX + 0x2b0);
    iVar1 = *(int *)(*(int *)(in_ECX + 0x2a4) + 0x14);
    CEntity::Teleport(*(undefined4 *)(iVar1 + 0x30),*(undefined4 *)(iVar1 + 0x34),
                      *(undefined4 *)(iVar1 + 0x38));
    (*(code *)0x439600)();
    *DAT_10113960 = 0;
  }
  return;
}

/* ---- 100ac4d0 CPlayerPed::StopJetpack  size=88  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::StopJetpack(void)

{
  int iVar1;
  int *piVar2;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 0x2a4);
  if ((((iVar1 != 0) && ((*(uint *)(iVar1 + 0x46c) & 0x100) == 0)) &&
      (piVar2 = *(int **)(*(int *)(iVar1 + 0x47c) + 0x10), piVar2 != (int *)0x0)) &&
     (*piVar2 == 0x8705c4)) {
    (*(code *)0x6801d0)(1);
    *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x2a4) + 0x47c) + 0x10) = 0;
  }
  return;
}

/* ---- 100ac530 CPlayerPed::IsUsingJetpack  size=53  callers=3  [reversed] ----
 */
/* samp-re: reversed */

bool CPlayerPed::IsUsingJetpack(void)

{
  int iVar1;
  int *piVar2;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 0x2a4);
  if (((iVar1 != 0) && ((*(uint *)(iVar1 + 0x46c) & 0x100) == 0)) &&
     (piVar2 = *(int **)(*(int *)(iVar1 + 0x47c) + 0x10), piVar2 != (int *)0x0)) {
    return *piVar2 == 0x8705c4;
  }
  return false;
}

/* ---- 100ac570 CPlayerPed::Unk_100AC570  size=39  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::Unk_100AC570(void)

{
  int in_ECX;
  
  if ((*(int *)(in_ECX + 0x2a4) != 0) &&
     ((*(int *)(*(int *)(in_ECX + 0x2a4) + 0x500) != 0 || (*(int *)(in_ECX + 0x2e6) != 0)))) {
    return 1;
  }
  return 0;
}

/* ---- 100ac5a0 CPlayerPed::Unk_100AC5A0  size=3  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::Unk_100AC5A0(void)

{
  return 0;
}

/* ---- 100ac5b0 CPlayerPed::IsCarrying  size=14  callers=5  [reversed] ----
 */
/* samp-re: reversed */

bool CPlayerPed::IsCarrying(void)

{
  int in_ECX;
  
  return *(int *)(in_ECX + 0x2e2) != 0;
}

/* ---- 100ac5c0 CPlayerPed::SetCarrying  size=60  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::SetCarrying(int param_1)

{
  int in_ECX;
  
  *(int *)(in_ECX + 0x2e2) = param_1;
  if (param_1 != 0) {
    *(undefined1 *)(in_ECX + 0x2f7) = 1;
    *(undefined1 *)(in_ECX + 0x2f6) = 1;
    *(undefined1 *)(in_ECX + 0x2f8) = 1;
    return;
  }
  *(undefined1 *)(in_ECX + 0x2f7) = 0;
  *(undefined1 *)(in_ECX + 0x2f6) = 0;
  *(undefined1 *)(in_ECX + 0x2f8) = 0;
  return;
}

/* ---- 100ac600 CPlayerPed::Unk_100AC600  size=81  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AC600(void)

{
  int iVar1;
  int in_ECX;
  int local_4;
  
  if ((*(int *)(in_ECX + 0x2e2) != 0) && (*(int *)(in_ECX + 0x2a4) != 0)) {
    local_4 = in_ECX;
    iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
    if (iVar1 != 0) {
      game::ScriptCommand(&DAT_100ece04,*(undefined4 *)(in_ECX + 0x44),&local_4);
      if ((char)local_4 != '\0') {
        SetArmedWeapon(0,0);
      }
    }
  }
  return;
}

/* ---- 100ac660 CPlayerPed::IsCuffed  size=14  callers=9  [reversed] ----
 */
/* samp-re: reversed */

bool CPlayerPed::IsCuffed(void)

{
  int in_ECX;
  
  return *(int *)(in_ECX + 0x2de) != 0;
}

/* ---- 100ac670 CPlayerPed::Unk_100AC670  size=24  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AC670(int param_1)

{
  int in_ECX;
  
  *(int *)(in_ECX + 0x2de) = param_1;
  *(bool *)(in_ECX + 0x2f8) = param_1 != 0;
  return;
}

/* ---- 100ac690 CPlayerPed::Unk_100AC690  size=107  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AC690(void)

{
  int iVar1;
  int in_ECX;
  int local_4;
  
  if (*(int *)(in_ECX + 0x2de) != 0) {
    if ((g_pObjEditA != 0) && (*(int *)(g_pObjEditA + 0x80) != 0)) {
      *(undefined1 *)(in_ECX + 0x2f8) = 0;
    }
    if (*(int *)(in_ECX + 0x2a4) != 0) {
      local_4 = in_ECX;
      iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
      if (iVar1 != 0) {
        game::ScriptCommand(&DAT_100ece04,*(undefined4 *)(in_ECX + 0x44),&local_4);
        if ((char)local_4 != '\0') {
          SetArmedWeapon(0,0);
        }
      }
    }
  }
  return;
}

/* ---- 100ac700 CPlayerPed::Unk_100AC700  size=146  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::Unk_100AC700(void)

{
  int iVar1;
  char cVar2;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 0x2a4);
  if (((iVar1 != 0) && ((*(uint *)(iVar1 + 0x46c) & 0x100) != 0)) && (*(int *)(iVar1 + 0x58c) != 0))
  {
    cVar2 = GetCurrentWeapon();
    if (cVar2 != '.') {
      SetArmedWeapon(cVar2,0);
      game::ScriptCommand(&DAT_100ecee0,*(undefined4 *)(in_ECX + 0x44),0xffffffff,0xffffffff,0,0,0,
                          0x4072c00000000000,8,1,0x14);
      return 1;
    }
    SetArmedWeapon(0,0);
  }
  return 0;
}

/* ---- 100ac7a0 CPlayerPed::Unk_100AC7A0  size=72  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::Unk_100AC7A0(void)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
    if ((iVar1 != 0) &&
       (iVar1 = *(int *)(*(int *)(*(int *)(in_ECX + 0x2a4) + 0x47c) + 0x10), iVar1 != 0)) {
      iVar1 = game::GetTaskType(iVar1);
      if (iVar1 == 0x3fe) {
        return 1;
      }
    }
  }
  return 0;
}

/* ---- 100ac7f0 CPlayerPed::Unk_100AC7F0  size=104  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AC7F0(void)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
    if (iVar1 != 0) {
      iVar1 = *(int *)(*(int *)(*(int *)(in_ECX + 0x2a4) + 0x47c) + 0x10);
      if (iVar1 != 0) {
        iVar1 = game::GetTaskType(iVar1);
        if (iVar1 == 0x3fe) {
          (*(code *)0x6275e0)(1);
          *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x2a4) + 0x47c) + 0x10) = 0;
        }
      }
    }
  }
  return;
}

/* ---- 100ac860 CPlayerPed::Unk_100AC860  size=95  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AC860(void)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    if (*(int *)(*(int *)(in_ECX + 0x2a4) + 0x730) != 0) {
      (*(code *)0x5393f0)();
    }
    if ((((*(uint *)(*(int *)(in_ECX + 0x2a4) + 0x46c) & 0x100) != 0) &&
        (iVar1 = *(int *)(*(int *)(in_ECX + 0x2a4) + 0x58c), iVar1 != 0)) &&
       (*(int *)(iVar1 + 0x490) != 0)) {
      (*(code *)0x5393f0)();
    }
  }
  return;
}

/* ---- 100ac8c0 CPlayerPed::GetCurrentWeaponAmmo  size=57  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::GetCurrentWeaponAmmo(void)

{
  uint *puVar1;
  int iVar2;
  undefined2 uVar3;
  int in_ECX;
  
  iVar2 = *(int *)(in_ECX + 0x2a4);
  if (iVar2 == 0) {
    return 0;
  }
  puVar1 = (uint *)((uint)*(byte *)(iVar2 + 0x718) * 0x1c + 0x5a0 + iVar2);
  uVar3 = (undefined2)((uint)puVar1 >> 0x10);
  if (((puVar1 != (uint *)0x0) && (0xf < *puVar1)) && (*puVar1 != 0x2e)) {
    return CONCAT22(uVar3,(short)puVar1[3]);
  }
  return CONCAT22(uVar3,0xffff);
}

/* ---- 100ac900 CPlayerPed::FindWeaponSlot  size=61  callers=2  [reversed] ----
 */
/* samp-re: reversed */

int CPlayerPed::FindWeaponSlot(int param_1)

{
  int iVar1;
  byte bVar2;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 0x2a4);
  if (iVar1 != 0) {
    bVar2 = 0;
    do {
      if (*(int *)((uint)bVar2 * 0x1c + 0x5a0 + iVar1) == param_1) {
        return (uint)bVar2 * 0x1c + 0x5a0 + iVar1;
      }
      bVar2 = bVar2 + 1;
    } while (bVar2 < 0xd);
  }
  return 0;
}

/* ---- 100ac940 CPlayerPed::Unk_100AC940  size=35  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AC940(undefined4 param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    game::ScriptCommand(&UNK_100ecf44,*(undefined4 *)(in_ECX + 0x44),param_1);
  }
  return;
}

/* ---- 100ac970 CPlayerPed::Unk_100AC970  size=45  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AC970(undefined4 param_1)

{
  int in_ECX;
  
  game::ScriptCommand(&DAT_100ecf94,*(undefined4 *)(in_ECX + 0x44),0);
  game::ScriptCommand(&DAT_100ecf94,*(undefined4 *)(in_ECX + 0x44),param_1);
  return;
}

/* ---- 100ac9a0 CPlayerPed::ApplyAnimation  size=206  callers=7  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::ApplyAnimation
               (undefined4 param_1,char *param_2,float param_3,undefined4 param_4,undefined4 param_5
               ,undefined4 param_6,undefined4 param_7,undefined4 param_8)

{
  int iVar1;
  int in_ECX;
  int iVar2;
  
  iVar2 = 0;
  if (((*(int *)(in_ECX + 0x2a4) != 0) &&
      (iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44)), iVar1 != 0)) &&
     (iVar1 = crt::stricmp(param_2,"SEX"), iVar1 != 0)) {
    iVar1 = CGame::Unk_100A0560(param_2);
    if (iVar1 == 0) {
      CGame::Unk_100A0540(param_2);
      iVar1 = CGame::Unk_100A0560(param_2);
      while (iVar1 == 0) {
        Sleep(1);
        iVar2 = iVar2 + 1;
        if (iVar2 == 0xf) {
          return;
        }
        iVar1 = CGame::Unk_100A0560(param_2);
      }
    }
    game::ScriptCommand(&DAT_100ecf58,*(undefined4 *)(in_ECX + 0x44),param_1,param_2,(double)param_3
                        ,param_4,param_5,param_6,param_7,param_8);
  }
  return;
}

/* ---- 100aca70 CPlayerPed::Unk_100ACA70  size=49  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::Unk_100ACA70(undefined4 param_1)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    iVar1 = game::ScriptCommand(&UNK_100ecf6c,*(undefined4 *)(in_ECX + 0x44),param_1);
    if (iVar1 != 0) {
      return 1;
    }
  }
  return 0;
}

/* ---- 100acab0 CPlayerPed::Unk_100ACAB0  size=150  callers=4  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100ACAB0(byte param_1,int param_2)

{
  int in_ECX;
  undefined4 unaff_EDI;
  undefined *puVar1;
  undefined8 uVar2;
  float local_10;
  float local_c;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    if (*(char *)(in_ECX + 0x2b0) == '\0') {
      uVar2 = CONCAT44(unaff_EDI,(uint)param_1);
      puVar1 = &DAT_100ecd78;
      game::ScriptCommand();
      game::ScriptCommand(&DAT_100ecfa8,*(undefined4 *)(in_ECX + 0x44),(uint)param_1,puVar1,uVar2);
      if (param_2 != 0) {
        CEntity::GetMatrix();
        game::ScriptCommand(&DAT_100ecf08,(double)local_10,(double)local_c);
        return;
      }
    }
    else {
      game::ScriptCommand();
    }
  }
  return;
}

/* ---- 100acb50 CPlayerPed::Unk_100ACB50  size=90  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100ACB50(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2b9) != 0) {
    game::ScriptCommand(&DAT_100ed00c,*(int *)(in_ECX + 0x2b9),0,0,0,0);
    game::ScriptCommand(&DAT_100ed084,*(undefined4 *)(in_ECX + 0x2b9));
    *(undefined4 *)(in_ECX + 0x2b9) = 0;
  }
  return;
}

/* ---- 100acbb0 CPlayerPed::Unk_100ACBB0  size=131  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100ACBB0(void)

{
  char cVar1;
  int iVar2;
  int in_ECX;
  
  iVar2 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
  if (iVar2 != 0) {
    iVar2 = CEntity::Unk_1009ECC0();
    if ((iVar2 != 0) && (*(int *)(in_ECX + 0x2b9) != 0)) {
      cVar1 = GetCurrentWeapon();
      if (cVar1 != '.') {
        game::ScriptCommand(&DAT_100ed00c,*(undefined4 *)(in_ECX + 0x2b9),0,0,0,0);
        game::ScriptCommand(&DAT_100ecff8,*(undefined4 *)(in_ECX + 0x2b9));
        *(undefined4 *)(in_ECX + 0x2b9) = 0;
      }
    }
  }
  return;
}

/* ---- 100acc40 CPlayerPed::CreateParachuteObject  size=327  callers=1  [reversed] ----
 * strings: 'PARACHUTE'
 */
/* samp-re: reversed */

undefined4 CPlayerPed::CreateParachuteObject(void)

{
  undefined4 *puVar1;
  int iVar2;
  int in_ECX;
  undefined1 local_48 [68];
  
  puVar1 = (undefined4 *)(in_ECX + 0x2b9);
  if (*(int *)(in_ECX + 0x2b9) == 0) {
    CEntity::GetMatrix(local_48);
    game::ScriptCommand();
    iVar2 = game::GetObjectFromHandle(*puVar1);
    if (iVar2 == 0) {
      *puVar1 = 0;
      return 0;
    }
    game::ScriptCommand(&DAT_100ecfd0,*puVar1,*(undefined4 *)(in_ECX + 0x44),0,0,0,0,0,0,0,0,0,0);
    game::ScriptCommand(&DAT_100ecfe4,*puVar1,0);
    game::ScriptCommand(&DAT_100ed020,*puVar1,0,0);
    game::ScriptCommand(&DAT_100ecfbc,*puVar1,"PARA_OPEN_O","PARACHUTE",0,0x408f4000,0,1);
    game::ScriptCommand();
    game::ScriptCommand(&DAT_100ed020,*puVar1,0,0x3ff00000);
  }
  return 1;
}

/* ---- 100acd90 CPlayerPed::ProcessParachuteAnim  size=571  callers=1  [reversed] ----
 * strings: 'PARA_OPEN'; 'PARA_OPEN'; 'PARA_DECEL'; 'PARA_DECEL'; 'PARACHUTE'; 'PARA_DECEL_O'; 'PARA_FLOAT'; 'PARA_FLOAT'
 */
/* samp-re: reversed */

void CPlayerPed::ProcessParachuteAnim(char *param_1)

{
  int iVar1;
  int in_ECX;
  char *pcVar2;
  char *pcVar3;
  bool bVar4;
  char local_4c [4];
  undefined1 local_48 [48];
  float local_18;
  float local_14;
  float local_10;
  
  if (((*(int *)(in_ECX + 0x2a4) != 0) &&
      (iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44)), iVar1 != 0)) &&
     (game::ScriptCommand(&DAT_100ece04,*(undefined4 *)(in_ECX + 0x44),local_4c), local_4c[0] == '.'
     )) {
    iVar1 = 10;
    bVar4 = true;
    pcVar2 = param_1;
    pcVar3 = "PARA_OPEN";
    do {
      if (iVar1 == 0) break;
      iVar1 = iVar1 + -1;
      bVar4 = *pcVar2 == *pcVar3;
      pcVar2 = pcVar2 + 1;
      pcVar3 = pcVar3 + 1;
    } while (bVar4);
    if (bVar4) {
      iVar1 = CreateParachuteObject();
      if (iVar1 != 0) {
        CEntity::GetMatrix(local_48);
        iVar1 = game::FindPlayerPedGta();
        if (iVar1 != 0) {
          iVar1 = game::FindPlayerPedGta();
          iVar1 = *(int *)(iVar1 + 0x14);
          game::ScriptCommand(&DAT_100ece68,
                              (double)((local_18 - *(float *)(iVar1 + 0x30)) * 0.1 +
                                      *(float *)(iVar1 + 0x30)),
                              (double)((local_14 - *(float *)(iVar1 + 0x34)) * 0.1 +
                                      *(float *)(iVar1 + 0x34)),
                              (double)((local_10 - *(float *)(iVar1 + 0x38)) * 0.1 +
                                      *(float *)(iVar1 + 0x38)),0x40f);
          return;
        }
      }
    }
    else {
      iVar1 = 0xb;
      bVar4 = true;
      pcVar2 = param_1;
      pcVar3 = "PARA_DECEL";
      do {
        if (iVar1 == 0) break;
        iVar1 = iVar1 + -1;
        bVar4 = *pcVar2 == *pcVar3;
        pcVar2 = pcVar2 + 1;
        pcVar3 = pcVar3 + 1;
      } while (bVar4);
      if (bVar4) {
        iVar1 = CreateParachuteObject();
      }
      else {
        iVar1 = 0xb;
        bVar4 = true;
        pcVar2 = param_1;
        pcVar3 = "PARA_FLOAT";
        do {
          if (iVar1 == 0) break;
          iVar1 = iVar1 + -1;
          bVar4 = *pcVar2 == *pcVar3;
          pcVar2 = pcVar2 + 1;
          pcVar3 = pcVar3 + 1;
        } while (bVar4);
        if (bVar4) {
          iVar1 = CreateParachuteObject();
        }
        else {
          iVar1 = 0xc;
          bVar4 = true;
          pcVar2 = param_1;
          pcVar3 = "PARA_STEERR";
          do {
            if (iVar1 == 0) break;
            iVar1 = iVar1 + -1;
            bVar4 = *pcVar2 == *pcVar3;
            pcVar2 = pcVar2 + 1;
            pcVar3 = pcVar3 + 1;
          } while (bVar4);
          if (bVar4) {
            iVar1 = CreateParachuteObject();
          }
          else {
            iVar1 = 0xc;
            bVar4 = true;
            pcVar2 = param_1;
            pcVar3 = "PARA_STEERL";
            do {
              if (iVar1 == 0) break;
              iVar1 = iVar1 + -1;
              bVar4 = *pcVar2 == *pcVar3;
              pcVar2 = pcVar2 + 1;
              pcVar3 = pcVar3 + 1;
            } while (bVar4);
            if (bVar4) {
              iVar1 = CreateParachuteObject();
            }
            else {
              iVar1 = 0x10;
              bVar4 = true;
              pcVar2 = "PARA_LAND_WATER";
              do {
                if (iVar1 == 0) break;
                iVar1 = iVar1 + -1;
                bVar4 = *param_1 == *pcVar2;
                param_1 = param_1 + 1;
                pcVar2 = pcVar2 + 1;
              } while (bVar4);
              if (!bVar4) {
                return;
              }
              iVar1 = CreateParachuteObject();
            }
          }
        }
      }
      if (iVar1 != 0) {
        game::ScriptCommand(&DAT_100ecfbc,*(undefined4 *)(in_ECX + 0x2b9));
      }
    }
  }
  return;
}

/* ---- 100acfd0 CPlayerPed::Unk_100ACFD0  size=28  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::Unk_100ACFD0(void)

{
  int in_ECX;
  
  if ((*(int *)(in_ECX + 0x2a4) != 0) && ((*(byte *)(*(int *)(in_ECX + 0x2a4) + 0x46c) & 3) != 0)) {
    return 1;
  }
  return 0;
}

/* ---- 100acff0 CPlayerPed::Unk_100ACFF0  size=37  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100ACFF0(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    *(undefined4 *)(*(int *)(in_ECX + 0x2a4) + 0x764) = 0;
    *(undefined4 *)(*(int *)(in_ECX + 0x2a4) + 0x760) = 0xff;
  }
  return;
}

/* ---- 100ad020 CPlayerPed::Unk_100AD020  size=62  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AD020(undefined4 param_1)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    iVar1 = CGame::Unk_100A0CB0(param_1,1);
    (*(code *)0x5e3990)(*(undefined4 *)(iVar1 + 0xc));
  }
  return;
}

/* ---- 100ad060 CPlayerPed::GetAimZ  size=54  callers=1  [reversed] ----
 */
/* samp-re: reversed */

float10 CPlayerPed::GetAimZ(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    return (float10)*(float *)(*(int *)(*(int *)(in_ECX + 0x2a4) + 0x480) + 0x54);
  }
  return (float10)0.0;
}

/* ---- 100ad0a0 CPlayerPed::SetAimZ  size=98  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::SetAimZ(float param_1)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = __isnan((double)param_1);
  if ((((iVar1 == 0) && (param_1 <= 100.0)) && (-100.0 <= param_1)) &&
     (*(int *)(in_ECX + 0x2a4) != 0)) {
    *(float *)(*(int *)(*(int *)(in_ECX + 0x2a4) + 0x480) + 0x54) = param_1;
  }
  return;
}

/* ---- 100ad110 CPlayerPed::Unk_100AD110  size=13  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::Unk_100AD110(void)

{
  int in_ECX;
  
  return *(undefined4 *)(*(int *)(in_ECX + 0x2a4) + 0x584);
}

/* ---- 100ad120 CPlayerPed::Unk_100AD120  size=13  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::Unk_100AD120(void)

{
  int in_ECX;
  
  return *(undefined4 *)(*(int *)(in_ECX + 0x2a4) + 0x568);
}

/* ---- 100ad130 CPlayerPed::Unk_100AD130  size=28  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::Unk_100AD130(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) == 0) {
    return 0xffffffff;
  }
  uVar1 = game::GetModelAnimGroup(*(undefined2 *)(*(int *)(in_ECX + 0x2a4) + 0x22));
  return uVar1;
}

/* ---- 100ad150 CPlayerPed::Unk_100AD150  size=28  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::Unk_100AD150(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) == 0) {
    return 0xffffffff;
  }
  uVar1 = game::Unk_100B38F0(*(undefined2 *)(*(int *)(in_ECX + 0x2a4) + 0x22));
  return uVar1;
}

/* ---- 100ad170 CPlayerPed::Unk_100AD170  size=52  callers=2  [reversed] ----
 */
/* samp-re: reversed */

bool CPlayerPed::Unk_100AD170(void)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    iVar1 = CEntity::Unk_1009ECC0();
    if (iVar1 != 0) {
      return *(int *)(*(int *)(*(int *)(in_ECX + 0x2a4) + 0x47c) + 0x10) != 0;
    }
  }
  return false;
}

/* ---- 100ad1b0 CPlayerPed::Unk_100AD1B0  size=140  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::Unk_100AD1B0(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x2a4);
  if (((piVar1 == (int *)0x0) || (*piVar1 == 0x863c40)) || (piVar1[6] == 0)) {
    return 0;
  }
  iVar3 = *(int *)(piVar1[0x11f] + 0x10);
  if (iVar3 != 0) {
    iVar2 = game::GetTaskType(iVar3);
    if (iVar2 == 0x191) {
      return 1;
    }
    iVar3 = game::GetSubTask(iVar3);
    if (iVar3 != 0) {
      while (iVar2 = game::GetTaskType(iVar3), iVar2 != 0x191) {
        iVar3 = game::GetSubTask(iVar3);
        if (iVar3 == 0) {
          return 0;
        }
      }
      if ((iVar3 != 0) && (iVar3 = game::GetTaskType(iVar3), iVar3 == 0x191)) {
        return 1;
      }
    }
  }
  return 0;
}

/* ---- 100ad240 CPlayerPed::StartDancing  size=79  callers=1  [reversed] ----
 * strings: 'DANCE_LOOP'
 */
/* samp-re: reversed */

void CPlayerPed::StartDancing(int param_1)

{
  int in_ECX;
  
  if ((-1 < param_1) && (param_1 < 4)) {
    *(undefined4 *)(in_ECX + 0x2d2) = 1;
    *(int *)(in_ECX + 0x2d6) = param_1;
    if (*(char *)(in_ECX + 0x2b0) == '\0') {
      ApplyAnimation(s_DANCE_LOOP_10116e00 + param_1 * 0x10,&DAT_10116dc0 + param_1 * 0x10,
                     0x41800000,1,0,0,0,0xffffffff);
    }
  }
  return;
}

/* ---- 100ad290 CPlayerPed::StopDancing  size=53  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::StopDancing(void)

{
  int in_ECX;
  undefined1 local_40 [48];
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  *(undefined4 *)(in_ECX + 0x2d2) = 0;
  CEntity::GetMatrix(local_40);
  CEntity::Teleport(local_10,local_c,local_8);
  return;
}

/* ---- 100ad2d0 CPlayerPed::IsDancing  size=14  callers=3  [reversed] ----
 */
/* samp-re: reversed */

bool CPlayerPed::IsDancing(void)

{
  int in_ECX;
  
  return *(int *)(in_ECX + 0x2d2) != 0;
}

/* ---- 100ad2e0 CPlayerPed::GetDanceMoveAnim  size=130  callers=1  [reversed] ----
 * strings: 'DANCE_B1'; 'DANCE_G1'; 'strip_A'
 */
/* samp-re: reversed */

char * CPlayerPed::GetDanceMoveAnim(int param_1)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2d2) == 0) {
    return "";
  }
  iVar1 = *(int *)(in_ECX + 0x2d6);
  if ((-1 < iVar1) && (iVar1 < 3)) {
    if (((*(int *)(in_ECX + 0x2a4) == 0) ||
        (iVar1 = game::GetModelAnimGroup(*(undefined2 *)(*(int *)(in_ECX + 0x2a4) + 0x22)),
        iVar1 != 5)) && (iVar1 = Unk_100AD130(), iVar1 != 0x16)) {
      return s_DANCE_B1_10116f40 + param_1 * 0x10;
    }
    return s_DANCE_G1_10116e40 + param_1 * 0x10;
  }
  if (iVar1 != 3) {
    return "";
  }
  return s_strip_A_10117040 + param_1 * 0x10;
}

/* ---- 100ad370 CPlayerPed::Unk_100AD370  size=141  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AD370(void)

{
  int in_ECX;
  undefined1 local_40 [48];
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  if (*(int *)(in_ECX + 0x2c5) != 0) {
    game::ScriptCommand(&DAT_100ed0e8,*(undefined4 *)(in_ECX + 0x44),*(int *)(in_ECX + 0x2c5),0,0,0,
                        6,0x10,&DAT_100ed1d0,&DAT_100ed1d0,0);
    *(undefined4 *)(in_ECX + 0x2c5) = 0;
  }
  CEntity::GetMatrix(local_40);
  CEntity::Teleport(local_10,local_c,local_8);
  *(undefined4 *)(in_ECX + 0x2c1) = 0;
  return;
}

/* ---- 100ad400 CPlayerPed::GetStuffType  size=7  callers=6  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::GetStuffType(void)

{
  int in_ECX;
  
  return *(undefined4 *)(in_ECX + 0x2c1);
}

/* ---- 100ad410 CPlayerPed::Unk_100AD410  size=333  callers=2  [reversed] ----
 * strings: 'GANGS'; 'smkcig_prtl'; 'dnk_stndM_loop'; 'dnk_stndF_loop'
 */
/* samp-re: reversed */

undefined4 CPlayerPed::Unk_100AD410(void)

{
  int iVar1;
  int iVar2;
  int in_ECX;
  char *pcVar3;
  
  if ((*(int *)(in_ECX + 0x2c1) == 0) || (*(int *)(in_ECX + 0x2a4) == 0)) {
    return 0;
  }
  iVar1 = CEntity::Unk_1009ECC0();
  if (iVar1 == 0) {
    return 0;
  }
  if (*(char *)(in_ECX + 0x2b0) == '\0') {
    iVar1 = game::GetPadState();
  }
  else {
    iVar1 = game::PadOf(*(char *)(in_ECX + 0x2b0));
  }
  SetArmedWeapon(0,0);
  if (*(char *)(in_ECX + 0x2b0) == '\0') {
    iVar2 = Unk_100AD170();
    if (iVar2 != 0) {
      return 0;
    }
    if (*(short *)(iVar1 + 0x22) != 0) {
      iVar1 = *(int *)(in_ECX + 0x2c1);
      if (((iVar1 != 1) && (iVar1 != 2)) && (iVar1 != 3)) {
        if (iVar1 != 4) {
          return 0;
        }
        ApplyAnimation("smkcig_prtl","GANGS",0x442f0000,0,0,0,0,0xabe);
        return 1;
      }
      iVar1 = Unk_100AD130();
      if ((iVar1 == 5) || (iVar1 = Unk_100AD130(), iVar1 == 0x16)) {
        pcVar3 = "dnk_stndF_loop";
      }
      else {
        pcVar3 = "dnk_stndM_loop";
      }
      ApplyAnimation(pcVar3,&DAT_100ec990,0x40800000,0,0,0,0,0xffffffff);
      if ((*(int *)(in_ECX + 0x2c1) != 3) &&
         (iVar1 = *(int *)(in_ECX + 0x2c9) + 0x4e2, *(int *)(in_ECX + 0x2c9) = iVar1, 50000 < iVar1)
         ) {
        *(undefined4 *)(in_ECX + 0x2c9) = 50000;
      }
      return 1;
    }
    return 0;
  }
  return 0;
}

/* ---- 100ad560 CPlayerPed::Unk_100AD560  size=425  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AD560(void)

{
  int iVar1;
  int iVar2;
  DWORD DVar3;
  int in_ECX;
  float10 fVar4;
  float local_8;
  
  iVar1 = *(int *)(in_ECX + 0x2c9);
  local_8 = 0.0;
  if (2000 < iVar1) {
    if (*(char *)(in_ECX + 0x2b0) == '\0') {
      iVar1 = FUN_100c7c84();
      if (iVar1 < 0xfb) {
        if (iVar1 < 5) {
          iVar1 = 0;
        }
      }
      else {
        iVar1 = 0xfa;
      }
      game::ScriptCommand(&DAT_100ed0d4,0,iVar1);
      if (((((2000 < *(int *)(in_ECX + 0x2c9)) && (iVar1 = *(int *)(in_ECX + 0x2a4), iVar1 != 0)) &&
           ((*(uint *)(iVar1 + 0x46c) & 0x100) != 0)) &&
          ((iVar2 = IsAPassenger(), iVar2 == 0 && (iVar1 = *(int *)(iVar1 + 0x58c), iVar1 != 0))))
         && ((DAT_1026b15c == 0 || (DVar3 = GetTickCount(), 200 < DVar3 - DAT_1026b15c)))) {
        iVar2 = OrigRand();
        if (0x13 < iVar2 % 0x28) {
          if (iVar2 % 0x28 < 0x1f) {
            local_8 = -0.012;
            if (4999 < *(int *)(in_ECX + 0x2c9)) {
              local_8 = -0.015;
            }
          }
          else if (*(int *)(in_ECX + 0x2c9) < 5000) {
            local_8 = 0.012;
          }
          else {
            local_8 = 0.015;
          }
        }
        fVar4 = (float10)game::FloatDifference(*(undefined4 *)(iVar1 + 0x44),0);
        if (((float10)0.05 < fVar4) ||
           (fVar4 = (float10)game::FloatDifference(*(undefined4 *)(iVar1 + 0x48),0),
           (float10)0.05 < fVar4)) {
          *(float *)(iVar1 + 0x58) = local_8 + *(float *)(iVar1 + 0x58);
        }
        DAT_1026b15c = GetTickCount();
      }
      *(int *)(in_ECX + 0x2c9) = *(int *)(in_ECX + 0x2c9) + -1;
      return;
    }
    if (2000 < iVar1) {
      return;
    }
  }
  if (*(char *)(in_ECX + 0x2b0) == '\0') {
    if (0 < iVar1) {
      *(int *)(in_ECX + 0x2c9) = iVar1 + -1;
    }
    game::ScriptCommand(&DAT_100ed0d4,0,0);
  }
  return;
}

/* ---- 100ad710 CPlayerPed::GetDrunkLevel  size=7  callers=3  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::GetDrunkLevel(void)

{
  int in_ECX;
  
  return *(undefined4 *)(in_ECX + 0x2c9);
}

/* ---- 100ad720 CPlayerPed::Unk_100AD720  size=13  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AD720(undefined4 param_1)

{
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 0x2c9) = param_1;
  return;
}

/* ---- 100ad730 CPlayerPed::Unk_100AD730  size=3  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AD730(void)

{
  return;
}

/* ---- 100ad740 CPlayerPed::TaskFollow  size=68  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::TaskFollow
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
               undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8,
               undefined4 param_9,undefined4 param_10)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    (*(code *)0x618970)(param_1,*(int *)(in_ECX + 0x2a4),param_2,param_3,param_4,param_5,param_6,
                        param_7,param_8,param_9,param_10);
  }
  return;
}

/* ---- 100ad790 CPlayerPed::Unk_100AD790  size=67  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AD790(void)

{
  int in_ECX;
  
  if ((*(int *)(in_ECX + 0x2a4) != 0) &&
     (DAT_1026b158 = *(int *)(*(int *)(*(int *)(in_ECX + 0x2a4) + 0x47c) + 0x2c), DAT_1026b158 != 0)
     ) {
    (*(code *)0x639330)(1);
    *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x2a4) + 0x47c) + 0x2c) = 0;
  }
  return;
}

/* ---- 100ad7e0 CPlayerPed::Unk_100AD7E0  size=38  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AD7E0(undefined4 param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    *(undefined4 *)(in_ECX + 0x48) = param_1;
    game::ScriptCommand(&DAT_100ed048,*(undefined4 *)(in_ECX + 0x44),param_1);
  }
  return;
}

/* ---- 100ad810 CPlayerPed::IsUsingCellphone  size=4  callers=4  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::IsUsingCellphone(void)

{
  int in_ECX;
  
  return *(undefined4 *)(in_ECX + 0x48);
}

/* ---- 100ad820 CPlayerPed::Unk_100AD820  size=19  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined1 CPlayerPed::Unk_100AD820(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) == 0) {
    return 0;
  }
  return *(undefined1 *)(*(int *)(in_ECX + 0x2a4) + 0x72d);
}

/* ---- 100ad840 CPlayerPed::SetFightingStyle  size=37  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::SetFightingStyle(undefined4 param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    game::ScriptCommand(&DAT_100ed070,*(undefined4 *)(in_ECX + 0x44),param_1,6);
  }
  return;
}

/* ---- 100ad870 CPlayerPed::StartPissing  size=210  callers=2  [reversed] ----
 * strings: 'PAULNMAC'; 'PETROLCAN'
 */
/* samp-re: reversed */

void CPlayerPed::StartPissing(void)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
    if ((iVar1 != 0) && (*(int *)(in_ECX + 0x2f2) == 0)) {
      if (*(char *)(in_ECX + 0x2b0) == '\0') {
        ApplyAnimation();
      }
      game::ScriptCommand(&DAT_100ed0ac,"PETROLCAN",*(undefined4 *)(in_ECX + 0x44),0,
                          0x3fe28f5c20000000,0xbfb47ae140000000,0,0x3f847ae140000000,0,1,
                          (undefined4 *)(in_ECX + 0x2bd));
      game::ScriptCommand(&DAT_100ed0c0,*(undefined4 *)(in_ECX + 0x2bd));
      *(undefined4 *)(in_ECX + 0x2f2) = 1;
    }
  }
  return;
}

/* ---- 100ad950 CPlayerPed::StopPissing  size=122  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::StopPissing(void)

{
  int iVar1;
  int in_ECX;
  undefined1 local_40 [48];
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
    if ((iVar1 != 0) && (*(int *)(in_ECX + 0x2f2) != 0)) {
      if (*(int *)(in_ECX + 0x2bd) != 0) {
        game::ScriptCommand(&DAT_100ed098,*(int *)(in_ECX + 0x2bd));
        *(undefined4 *)(in_ECX + 0x2bd) = 0;
      }
      CEntity::GetMatrix(local_40);
      CEntity::Teleport(local_10,local_c,local_8);
      *(undefined4 *)(in_ECX + 0x2f2) = 0;
    }
  }
  return;
}

/* ---- 100ad9d0 CPlayerPed::IsPissing  size=7  callers=4  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::IsPissing(void)

{
  int in_ECX;
  
  return *(undefined4 *)(in_ECX + 0x2f2);
}

/* ---- 100ad9e0 CPlayerPed::Unk_100AD9E0  size=107  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AD9E0(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    iVar3 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
    if (iVar3 != 0) {
      if (*(char *)(in_ECX + 0x2b0) == '\0') {
        iVar3 = game::GetPadState();
      }
      else {
        iVar3 = game::PadOf(*(char *)(in_ECX + 0x2b0));
      }
      iVar1 = *(int *)(in_ECX + 0x2a4);
      iVar2 = *(int *)(iVar1 + 0x58c);
      if (((iVar2 != 0) && ((*(uint *)(iVar1 + 0x46c) & 0x100) != 0)) &&
         (*(int *)(iVar2 + 0x460) == iVar1)) {
        *(bool *)(iVar2 + 0x514) = *(short *)(iVar3 + 0x24) != 0;
      }
    }
  }
  return;
}

/* ---- 100ada50 CPlayerPed::Unk_100ADA50  size=32  callers=1  [reversed] ----
 */
/* samp-re: reversed */

uint CPlayerPed::Unk_100ADA50(void)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) == 0) {
    return 0;
  }
  iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
  return -(uint)(iVar1 != 0) & 0xa9a7d8;
}

/* ---- 100ada70 CPlayerPed::Unk_100ADA70  size=45  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100ADA70(char *param_1)

{
  char cVar1;
  char *pcVar2;
  
  pcVar2 = param_1;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  if ((uint)((int)pcVar2 - (int)(param_1 + 1)) < 9) {
    (*(code *)0x49bbe0)(param_1);
  }
  return;
}

/* ---- 100adaa0 CPlayerPed::Unk_100ADAA0  size=79  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::Unk_100ADAA0(void)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
    if (iVar1 != 0) {
      return *(undefined4 *)(*(int *)(in_ECX + 0x2a4) + 0x78c);
    }
  }
  return 0;
}

/* ---- 100adaf0 CPlayerPed::Unk_100ADAF0  size=202  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CPlayerPed::Unk_100ADAF0(char *param_1)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  int in_ECX;
  
  if ((*(int *)(in_ECX + 0x2a4) != 0) &&
     (iVar2 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44)), iVar2 != 0)) {
    iVar2 = *(int *)(in_ECX + 0x2a4);
    if (param_1 != (char *)0x0) {
      pcVar3 = param_1;
      do {
        cVar1 = *pcVar3;
        pcVar3 = pcVar3 + 1;
      } while (cVar1 != '\0');
      if (pcVar3 != param_1 + 1) {
        pcVar3 = param_1;
        do {
          cVar1 = *pcVar3;
          pcVar3 = pcVar3 + 1;
        } while (cVar1 != '\0');
        if (0x1f < (uint)((int)pcVar3 - (int)(param_1 + 1))) {
          return;
        }
        _DAT_1026b138 = 0;
        _DAT_1026b13c = 0;
        _DAT_1026b140 = 0;
        _DAT_1026b144 = 0;
        _DAT_1026b148 = 0;
        _DAT_1026b14c = 0;
        _DAT_1026b150 = 0;
        _DAT_1026b154 = 0;
        _strncpy(&DAT_1026b138,param_1,0x20);
        *(undefined **)(iVar2 + 0x78c) = &DAT_1026b138;
        return;
      }
    }
    *(undefined1 *)(iVar2 + 0x78c) = 0;
  }
  return;
}

/* ---- 100adbc0 CPlayerPed::SetWeaponSkill  size=37  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::SetWeaponSkill(undefined4 param_1,undefined4 param_2)

{
  int in_ECX;
  
  if (*(char *)(in_ECX + 0x2b0) == '\0') {
    game::SetLocalWeaponSkill();
    return;
  }
  game::SetPlayerWeaponSkill(*(char *)(in_ECX + 0x2b0),param_1,param_2);
  return;
}

/* ---- 100adbf0 CPlayerPed::GetBonePosition  size=65  callers=5  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::GetBonePosition(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int in_ECX;
  
  if ((*(int **)(in_ECX + 0x2a4) != (int *)0x0) && (**(int **)(in_ECX + 0x2a4) != 0x863c40)) {
    uVar1 = (*(code *)0x5e4280)(param_2,param_1,0);
    return uVar1;
  }
  return 0;
}

/* ---- 100adc40 CPlayerPed::GetTransformedBonePosition  size=65  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::GetTransformedBonePosition(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int in_ECX;
  
  if ((*(int **)(in_ECX + 0x2a4) != (int *)0x0) && (**(int **)(in_ECX + 0x2a4) != 0x863c40)) {
    uVar1 = (*(code *)0x5e01c0)(param_2,param_1,0);
    return uVar1;
  }
  return 0;
}

/* ---- 100adc90 CPlayerPed::Unk_100ADC90  size=10  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CPlayerPed::Unk_100ADC90(void)

{
  _DAT_00b7cedc = 0;
  return;
}

/* ---- 100adca0 CPlayerPed::Unk_100ADCA0  size=41  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100ADCA0(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    iVar1 = CEntity::GetRwObject();
    if (iVar1 != 0) {
      rw::Unk_100B1510(iVar1,param_1,param_2);
    }
  }
  return;
}

/* ---- 100adcd0 CPlayerPed::Unk_100ADCD0  size=98  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100ADCD0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int *piVar1;
  int iVar2;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x2a4);
  if (((piVar1 != (int *)0x0) && (*piVar1 != 0x863c40)) && (iVar2 = piVar1[6], iVar2 != 0)) {
    if (param_1 == 1) {
      (*(code *)&DAT_004d3aa0)(iVar2,param_2,param_3);
      return;
    }
    if (param_1 == 2) {
      (*(code *)0x4d4610)(iVar2,param_2,param_3,param_4);
    }
  }
  return;
}

/* ---- 100add40 CPlayerPed::Unk_100ADD40  size=22  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::Unk_100ADD40(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (*(char *)(in_ECX + 0x2b0) != '\0') {
    uVar1 = game::GetPedSlotData(*(char *)(in_ECX + 0x2b0));
    return uVar1;
  }
  return 0;
}

/* ---- 100add60 CPlayerPed::EncodeAnimTask  size=176  callers=1  [reversed] ----
 */
/* samp-re: reversed */

uint CPlayerPed::EncodeAnimTask(uint param_1)

{
  uint uVar1;
  int iVar2;
  byte bVar3;
  short sVar4;
  int iVar5;
  uint uStack_4;
  
  iVar2 = param_1;
  sVar4 = game::GetAnimIndex(param_1 + 0x28,param_1 + 0x10);
  bVar3 = FUN_100c7c84();
  uVar1 = *(uint *)(param_1 + 0x5c);
  iVar5 = 0;
  uStack_4 = (uint)bVar3 << 0x18;
  if ((uVar1 & 2) != 0) {
    uStack_4 = CONCAT22(uStack_4._2_2_,0x100);
  }
  param_1 = (uint)((uVar1 & 0x40) != 0);
  iVar2 = *(int *)(iVar2 + 0x40);
  if (iVar2 < 1) {
    if (iVar2 == 0) {
      iVar5 = 0;
    }
    else if (iVar2 < 0) {
      iVar5 = 1;
    }
  }
  else {
    iVar5 = 2;
  }
  return (((((iVar5 << 1 | (uint)((uVar1 & 8) == 0)) << 1 | (uint)((char)uVar1 < '\0')) << 1 |
           param_1) << 1 | uStack_4 >> 8 & 0xff) << 8 | uStack_4 >> 0x18) << 0x10 | (int)sVar4;
}

/* ---- 100ade10 CPlayerPed::EncodeDefaultAnim  size=59  callers=1  [reversed] ----
 */
/* samp-re: reversed */

uint CPlayerPed::EncodeDefaultAnim(void)

{
  short sVar1;
  undefined4 uVar2;
  uint uVar3;
  
  uVar2 = game::Unk_100B3BA0(DAT_101513a8,DAT_101513ac);
  sVar1 = game::FindAnimByValue(uVar2);
  uVar3 = FUN_100c7c84();
  return (uVar3 & 0xff | 0xffff8000) << 0x10 | (int)sVar1;
}

/* ---- 100ade50 CPlayerPed::FindNamedAnimTask  size=164  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int CPlayerPed::FindNamedAnimTask(void)

{
  int iVar1;
  int iVar2;
  int in_ECX;
  
  iVar2 = *(int *)(*(int *)(*(int *)(in_ECX + 0x2a4) + 0x47c) + 0x10);
  if (iVar2 == 0) {
    return 0;
  }
  iVar1 = game::GetTaskType(iVar2);
  if ((iVar1 == 0x191) || (iVar1 = game::GetTaskType(iVar2), iVar1 == 0x3a6)) {
    return iVar2;
  }
  iVar2 = game::GetSubTask(iVar2);
  if (iVar2 != 0) {
    while ((iVar1 = game::GetTaskType(iVar2), iVar1 != 0x191 &&
           (iVar1 = game::GetTaskType(iVar2), iVar1 != 0x3a6))) {
      iVar2 = game::GetSubTask(iVar2);
      if (iVar2 == 0) {
        return 0;
      }
    }
    if (iVar2 != 0) {
      iVar1 = game::GetTaskType(iVar2);
      if (iVar1 == 0x191) {
        return iVar2;
      }
      iVar1 = game::GetTaskType(iVar2);
      if (iVar1 == 0x3a6) {
        return iVar2;
      }
      return 0;
    }
  }
  return 0;
}

/* ---- 100adf00 CPlayerPed::GetAnimation  size=59  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::GetAnimation(void)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x2a4);
  if (((piVar1 != (int *)0x0) && (*piVar1 != 0x863c40)) && (piVar1[6] != 0)) {
    iVar2 = FindNamedAnimTask();
    if (iVar2 != 0) {
      uVar3 = EncodeAnimTask(iVar2);
      return uVar3;
    }
    uVar3 = EncodeDefaultAnim();
    return uVar3;
  }
  return 0;
}

/* ---- 100adf40 CPlayerPed::PlayAnimationById  size=389  callers=1  [reversed] ----
 * strings: 'PARACHUTE'; 'PARACHUTE'
 */
/* WARNING: Removing unreachable block (ram,0x100adf8f) */
/* samp-re: reversed */

void CPlayerPed::PlayAnimationById(uint param_1)

{
  char cVar1;
  int *piVar2;
  byte bVar3;
  byte bVar4;
  char *pcVar5;
  char *pcVar6;
  int in_ECX;
  int iVar7;
  undefined4 uVar8;
  bool bVar9;
  char local_40 [32];
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  piVar2 = *(int **)(in_ECX + 0x2a4);
  if (((piVar2 != (int *)0x0) && (*piVar2 != 0x863c40)) && (piVar2[6] != 0)) {
    uVar8 = 0;
    bVar3 = (byte)(param_1 >> 0x18);
    bVar4 = bVar3 >> 4 & 3;
    if (bVar4 == 2) {
      uVar8 = 1;
    }
    else if (bVar4 == 1) {
      uVar8 = 0xffffffff;
    }
    else if (bVar4 == 0) {
      uVar8 = 0;
    }
    pcVar5 = (char *)game::GetAnimName(param_1);
    local_40[0] = '\0';
    local_40[1] = '\0';
    local_40[2] = '\0';
    local_40[3] = '\0';
    local_20 = 0;
    local_40[4] = '\0';
    local_40[5] = '\0';
    local_40[6] = '\0';
    local_40[7] = '\0';
    local_1c = 0;
    local_40[8] = '\0';
    local_40[9] = '\0';
    local_40[10] = '\0';
    local_40[0xb] = '\0';
    local_18 = 0;
    local_40[0xc] = '\0';
    local_40[0xd] = '\0';
    local_40[0xe] = '\0';
    local_40[0xf] = '\0';
    local_14 = 0;
    local_40[0x10] = '\0';
    local_40[0x11] = '\0';
    local_40[0x12] = '\0';
    local_40[0x13] = '\0';
    local_10 = 0;
    local_40[0x14] = '\0';
    local_40[0x15] = '\0';
    local_40[0x16] = '\0';
    local_40[0x17] = '\0';
    local_c = 0;
    local_40[0x18] = '\0';
    local_40[0x19] = '\0';
    local_40[0x1a] = '\0';
    local_40[0x1b] = '\0';
    local_8 = 0;
    local_40[0x1c] = '\0';
    local_40[0x1d] = '\0';
    local_40[0x1e] = '\0';
    local_40[0x1f] = '\0';
    local_4 = 0;
    if ((pcVar5 != (char *)0x0) && (pcVar6 = _strchr(pcVar5,0x3a), pcVar6 != (char *)0x0)) {
      _strncpy(local_40,pcVar5,(int)pcVar6 - (int)pcVar5);
      pcVar6 = pcVar6 + 1;
      iVar7 = (int)&local_20 - (int)pcVar6;
      do {
        cVar1 = *pcVar6;
        pcVar6[iVar7] = cVar1;
        pcVar6 = pcVar6 + 1;
      } while (cVar1 != '\0');
      ApplyAnimation(&local_20,local_40,(float)(param_1 >> 0x10 & 0xff),bVar3 & 1,bVar3 >> 1 & 1,
                     bVar3 >> 2 & 1,bVar3 >> 3 & 1,uVar8);
    }
    iVar7 = 10;
    bVar9 = true;
    pcVar5 = local_40;
    pcVar6 = "PARACHUTE";
    do {
      if (iVar7 == 0) break;
      iVar7 = iVar7 + -1;
      bVar9 = *pcVar5 == *pcVar6;
      pcVar5 = pcVar5 + 1;
      pcVar6 = pcVar6 + 1;
    } while (bVar9);
    if (bVar9) {
      ProcessParachuteAnim(&local_20);
    }
  }
  return;
}

/* ---- 100ae0d0 CPlayerPed::GetBoneNodeId  size=47  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::GetBoneNodeId(int param_1)

{
  int in_ECX;
  
  return *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x2a4) + 0x488 + param_1 * 4) + 0x14);
}

/* ---- 100ae100 CPlayerPed::Unk_100AE100  size=68  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::Unk_100AE100(void)

{
  int *piVar1;
  undefined4 *puVar2;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x2a4);
  if (((piVar1 != (int *)0x0) && (*piVar1 != 0x863c40)) && (piVar1[6] != 0)) {
    puVar2 = (undefined4 *)(*(code *)0x734a40)(piVar1[6]);
    return *puVar2;
  }
  return 0;
}

/* ---- 100ae150 CPlayerPed::Unk_100AE150  size=69  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::Unk_100AE150(void)

{
  int *piVar1;
  int iVar2;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x2a4);
  if (((piVar1 != (int *)0x0) && (*piVar1 != 0x863c40)) && (piVar1[6] != 0)) {
    iVar2 = (*(code *)0x734a40)(piVar1[6]);
    return *(undefined4 *)(iVar2 + 4);
  }
  return 0;
}

/* ---- 100ae1a0 CPlayerPed::Unk_100AE1A0  size=69  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::Unk_100AE1A0(void)

{
  int *piVar1;
  int iVar2;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x2a4);
  if (((piVar1 != (int *)0x0) && (*piVar1 != 0x863c40)) && (piVar1[6] != 0)) {
    iVar2 = (*(code *)0x734a40)(piVar1[6]);
    return *(undefined4 *)(iVar2 + 8);
  }
  return 0;
}

/* ---- 100ae1f0 CPlayerPed::GetNodeMatrix  size=139  callers=7  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::GetNodeMatrix(undefined4 *param_1,undefined4 param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int in_ECX;
  int iVar4;
  undefined4 *puVar5;
  code *local_8;
  
  piVar1 = *(int **)(in_ECX + 0x2a4);
  if (((piVar1 != (int *)0x0) && (*piVar1 != 0x863c40)) && (piVar1[6] != 0)) {
    local_8 = (code *)0x7c51a0;
    if (DAT_1026e870 != 1) {
      local_8 = (code *)0x7c51e0;
    }
    iVar2 = (*(code *)0x734a40)(piVar1[6]);
    iVar3 = (*local_8)(iVar2,param_2);
    puVar5 = (undefined4 *)(*(int *)(iVar2 + 8) + iVar3 * 0x40);
    for (iVar4 = 0x10; iVar4 != 0; iVar4 = iVar4 + -1) {
      *param_1 = *puVar5;
      puVar5 = puVar5 + 1;
      param_1 = param_1 + 1;
    }
  }
  return;
}

/* ---- 100ae280 CPlayerPed::SetNodeMatrix  size=152  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::SetNodeMatrix(undefined4 *param_1,undefined4 param_2)

{
  uint *puVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int in_ECX;
  undefined4 *puVar5;
  undefined4 *puVar6;
  code *local_c;
  
  piVar2 = *(int **)(in_ECX + 0x2a4);
  if (((piVar2 != (int *)0x0) && (*piVar2 != 0x863c40)) && (piVar2[6] != 0)) {
    local_c = (code *)0x7c51a0;
    if (DAT_1026e870 != 1) {
      local_c = (code *)0x7c51e0;
    }
    iVar3 = (*(code *)0x734a40)(piVar2[6]);
    iVar4 = (*local_c)(iVar3,param_2);
    puVar5 = (undefined4 *)(*(int *)(iVar3 + 8) + iVar4 * 0x40);
    puVar6 = puVar5;
    for (iVar3 = 0x10; iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar6 = *param_1;
      param_1 = param_1 + 1;
      puVar6 = puVar6 + 1;
    }
    puVar1 = puVar5 + 3;
    *puVar1 = *puVar1 & 0xfffdfffc;
  }
  return;
}

/* ---- 100ae320 CPlayerPed::GetFrameData  size=91  callers=2  [reversed] ----
 */
/* samp-re: reversed */

longlong CPlayerPed::GetFrameData(int param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int in_ECX;
  uint in_EDX;
  
  piVar1 = *(int **)(in_ECX + 0x2a4);
  if (((piVar1 != (int *)0x0) && (*piVar1 != 0x863c40)) && (iVar2 = piVar1[6], iVar2 != 0)) {
    iVar3 = (*(code *)0x734a40)();
    return CONCAT44(iVar2,*(int *)(*(int *)(iVar3 + 0x20) + 0x24) * param_1 + 0x4c +
                          *(int *)(iVar3 + 0x20));
  }
  return (ulonglong)in_EDX << 0x20;
}

/* ---- 100ae380 CPlayerPed::GetBoneMatrix  size=53  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::GetBoneMatrix(void)

{
  GetNodeMatrix();
  return;
}

/* ---- 100ae3c0 CPlayerPed::SetBoneMatrix  size=53  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::SetBoneMatrix(void)

{
  SetNodeMatrix();
  return;
}

/* ---- 100ae400 CPlayerPed::UpdateRpHAnim  size=31  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::UpdateRpHAnim(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    (*(code *)0x532b20)(*(int *)(in_ECX + 0x2a4));
  }
  return;
}

/* ---- 100ae420 CPlayerPed::ApplyHandPose  size=163  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::ApplyHandPose(void)

{
  undefined4 *puVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int in_ECX;
  undefined4 *puVar5;
  
  puVar5 = &DAT_10117144;
  do {
    piVar2 = *(int **)(in_ECX + 0x2a4);
    iVar3 = puVar5[-1];
    if (((piVar2 != (int *)0x0) && (*piVar2 != 0x863c40)) && (piVar2[6] != 0)) {
      iVar4 = (*(code *)0x734a40)(piVar2[6]);
      puVar1 = (undefined4 *)
               (*(int *)(*(int *)(iVar4 + 0x20) + 0x24) * iVar3 + 0x4c + *(int *)(iVar4 + 0x20));
      if (puVar1 != (undefined4 *)0x0) {
        *puVar1 = *puVar5;
        puVar1[1] = puVar5[1];
        puVar1[2] = puVar5[2];
        puVar1[3] = puVar5[3];
      }
    }
    puVar5 = puVar5 + 5;
  } while ((int)puVar5 < 0x10117234);
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    (*(code *)0x532b20)();
  }
  return;
}

/* ---- 100ae4d0 CPlayerPed::Unk_100AE4D0  size=201  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AE4D0(void)

{
  int in_ECX;
  int iVar1;
  undefined4 *puVar2;
  undefined4 auStack_80 [12];
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 auStack_40 [12];
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  
  puVar2 = auStack_40;
  for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = auStack_80;
  for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  GetNodeMatrix(auStack_40,*(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x2a4) + 0x49c) + 0x14));
  GetNodeMatrix(auStack_80,*(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x2a4) + 0x4a0) + 0x14));
  game::Distance3D(uStack_10,uStack_c,uStack_8,uStack_50,uStack_4c,uStack_48);
  return;
}

/* ---- 100ae5a0 CPlayerPed::Unk_100AE5A0  size=28  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::Unk_100AE5A0(void)

{
  int iVar1;
  int in_ECX;
  int *piVar2;
  
  iVar1 = 0;
  piVar2 = (int *)(in_ECX + 0x4c);
  do {
    if (*piVar2 == 1) {
      return 1;
    }
    iVar1 = iVar1 + 1;
    piVar2 = piVar2 + 1;
  } while (iVar1 < 10);
  return 0;
}

/* ---- 100ae5c0 CPlayerPed::RemoveAttachedObject  size=81  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::RemoveAttachedObject(int param_1)

{
  int in_ECX;
  int iVar1;
  undefined4 *puVar2;
  
  if (((-1 < param_1) && (param_1 < 10)) && (*(int *)(in_ECX + 0x4c + param_1 * 4) == 1)) {
    puVar2 = *(undefined4 **)(in_ECX + 0x27c + param_1 * 4);
    if (puVar2 != (undefined4 *)0x0) {
      (**(code **)*puVar2)(1);
      *(undefined4 *)(in_ECX + 0x27c + param_1 * 4) = 0;
    }
    puVar2 = (undefined4 *)(param_1 * 0x34 + 0x74 + in_ECX);
    for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar2 = 0;
      puVar2 = puVar2 + 1;
    }
    *(undefined4 *)(in_ECX + 0x4c + param_1 * 4) = 0;
  }
  return;
}

/* ---- 100ae620 CPlayerPed::IsAttachedSlotUsed  size=37  callers=1  [reversed] ----
 */
/* samp-re: reversed */

bool CPlayerPed::IsAttachedSlotUsed(int param_1)

{
  int in_ECX;
  
  if ((-1 < param_1) && (param_1 < 10)) {
    return *(int *)(in_ECX + 0x4c + param_1 * 4) == 1;
  }
  return false;
}

/* ---- 100ae650 CPlayerPed::Unk_100AE650  size=114  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AE650(int param_1)

{
  float *pfVar1;
  int in_ECX;
  
  GetNodeMatrix(param_1,*(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x2a4) + 0x490) + 0x14));
  pfVar1 = (float *)game::GetLocalCameraAim();
  *(float *)(param_1 + 0x30) = *pfVar1 * 0.04 + *(float *)(param_1 + 0x30);
  *(float *)(param_1 + 0x34) = pfVar1[1] * 0.04 + *(float *)(param_1 + 0x34);
  *(float *)(param_1 + 0x38) = *(float *)(param_1 + 0x38) + 0.08;
  return;
}

/* ---- 100ae6d0 CPlayerPed::GetTargetedEntity  size=35  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int CPlayerPed::GetTargetedEntity(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x2a4);
  if (((piVar1 != (int *)0x0) && (*piVar1 != 0x863c40)) && (piVar1[6] != 0)) {
    return piVar1[0x1e7];
  }
  return 0;
}

/* ---- 100ae700 CPlayerPed::DrawNodeIds  size=138  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::DrawNodeIds(void)

{
  int iVar1;
  undefined4 local_14c;
  undefined4 local_148;
  undefined4 local_144;
  undefined1 local_140 [48];
  undefined4 local_110;
  undefined4 local_10c;
  undefined4 local_108;
  char local_100 [256];
  
  iVar1 = 0;
  if (g_1026E8A4 != 0) {
    CLabelRenderer::Begin();
    do {
      GetNodeMatrix(local_140,iVar1);
      local_14c = local_110;
      local_148 = local_10c;
      local_144 = local_108;
      PrintStats(local_100,"%d",iVar1);
      CLabelRenderer::Draw(&local_14c,local_100,0xffffffff,1,0);
      iVar1 = iVar1 + 1;
    } while (iVar1 != 0x40);
    CLabelRenderer::End();
  }
  return;
}

/* ---- 100ae790 CPlayerPed::DrawBoneIds  size=191  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::DrawBoneIds(void)

{
  int in_ECX;
  int iVar1;
  undefined4 uStack_154;
  undefined4 uStack_150;
  undefined4 uStack_14c;
  int iStack_148;
  int iStack_144;
  undefined1 auStack_140 [48];
  undefined4 uStack_110;
  undefined4 uStack_10c;
  undefined4 uStack_108;
  char acStack_100 [256];
  
  iVar1 = 1;
  if (g_1026E8A4 != 0) {
    CLabelRenderer::Begin();
    do {
      iStack_148 = *(int *)(in_ECX + 0x2a4);
      iStack_144 = iVar1;
      GetNodeMatrix(auStack_140,*(undefined4 *)(*(int *)(iStack_148 + 0x488 + iVar1 * 4) + 0x14));
      uStack_154 = uStack_110;
      uStack_150 = uStack_10c;
      uStack_14c = uStack_108;
      PrintStats(acStack_100,"%d",iVar1);
      CLabelRenderer::Draw(&uStack_154,acStack_100,0xffffffff,1,0);
      iVar1 = iVar1 + 1;
    } while (iVar1 < 0x13);
    CLabelRenderer::End();
  }
  return;
}

/* ---- 100ae860 CPlayerPed::DrawFrameIds  size=247  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::DrawFrameIds(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  char local_16c [256];
  undefined1 local_6c [64];
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  int local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  int local_8;
  
  iVar3 = 0;
  if (g_1026E8A4 != 0) {
    CEntity::GetMatrix(local_6c);
    CLabelRenderer::Begin();
    do {
      piVar1 = *(int **)(local_1c + 0x2a4);
      if (((piVar1 != (int *)0x0) && (*piVar1 != 0x863c40)) && (iVar2 = piVar1[6], iVar2 != 0)) {
        local_8 = 0;
        local_20 = 0x734a40;
        local_c = iVar2;
        local_8 = (*(code *)0x734a40)(iVar2);
        iVar2 = *(int *)(*(int *)(local_8 + 0x20) + 0x24) * iVar3 + 0x4c + *(int *)(local_8 + 0x20);
        if (iVar2 != 0) {
          game::ProjectPoint(&local_18,local_6c,iVar2 + 0x10);
          local_2c = local_18;
          local_28 = local_14;
          local_24 = local_10;
          PrintStats(local_16c,"%d",iVar3);
          CLabelRenderer::Draw(&local_2c,local_16c,0xffffffff,1,0);
        }
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 != 0x1e);
    CLabelRenderer::End();
  }
  return;
}

/* ---- 100ae960 CPlayerPed::Unk_100AE960  size=42  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AE960(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    (*(code *)0x532b20)();
  }
  DrawNodeIds();
  return;
}

/* ---- 100ae990 CPlayerPed::Unk_100AE990  size=88  callers=0  [reversed] ----
 */
/* samp-re: reversed */

float10 CPlayerPed::Unk_100AE990(void)

{
  int iVar1;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  float local_4;
  
  iVar1 = GetFrameData(0);
  if (iVar1 == 0) {
    return (float10)0.0;
  }
  local_c = 0;
  local_8 = 0;
  local_4 = 0.0;
  local_10 = 0;
  game::Unk_100B5010(iVar1,&local_c,&local_10);
  return (float10)1.0 - (float10)local_4;
}

/* ---- 100ae9f0 CPlayerPed::ProcessBulletData  size=183  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::ProcessBulletData(BULLET_HIT_INFO *param_1)

{
  int in_ECX;
  int iVar1;
  undefined4 *puVar2;
  
  if (param_1 == (BULLET_HIT_INFO *)0x0) {
    *(undefined4 *)(in_ECX + 0x329) = 0;
    puVar2 = (undefined4 *)(in_ECX + 0x2fd);
    for (iVar1 = 0xb; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar2 = 0;
      puVar2 = puVar2 + 1;
    }
  }
  else {
    *(undefined4 *)(in_ECX + 0x329) = 1;
    *(uint8_t **)(in_ECX + 0x325) = param_1->pHitEntity;
    *(float *)(in_ECX + 0x301) = (param_1->vecOrigin).X;
    *(float *)(in_ECX + 0x305) = (param_1->vecOrigin).Y;
    *(float *)(in_ECX + 0x309) = (param_1->vecOrigin).Z;
    *(float *)(in_ECX + 0x30d) = (param_1->vecHitPos).X;
    *(float *)(in_ECX + 0x311) = (param_1->vecHitPos).Y;
    *(float *)(in_ECX + 0x315) = (param_1->vecHitPos).Z;
    *(float *)(in_ECX + 0x319) = (param_1->vecOffsets).X;
    *(float *)(in_ECX + 0x31d) = (param_1->vecOffsets).Y;
    *(float *)(in_ECX + 0x321) = (param_1->vecOffsets).Z;
    if (((*(char *)(in_ECX + 0x2b0) == '\0') && (g_pNetGame != 0)) &&
       (iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8), iVar1 != 0)) {
      CLocalPlayer::SendBulletData(*(CLocalPlayer **)(iVar1 + 0x2f3a),param_1);
      return;
    }
  }
  return;
}

/* ---- 100aeab0 CPlayerPed::SetKeys  size=655  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::SetKeys(ushort param_1,short param_2,short param_3)

{
  short sVar1;
  int iVar2;
  int *piVar3;
  short *psVar4;
  byte bVar5;
  int in_ECX;
  byte bVar6;
  
  psVar4 = (short *)game::PadOf(*(undefined1 *)(in_ECX + 0x2b0));
  if (*psVar4 == 0) {
    if (param_2 == 0) goto LAB_100aeaea;
    *psVar4 = param_2;
LAB_100aeaed:
    psVar4[0x18] = 0;
  }
  else {
    if (param_2 == 0) {
LAB_100aeaea:
      *psVar4 = 0;
      goto LAB_100aeaed;
    }
    *psVar4 = param_2;
    psVar4[0x18] = param_2;
  }
  if (psVar4[1] == 0) {
    if (param_3 == 0) goto LAB_100aeb16;
    psVar4[1] = param_3;
LAB_100aeb1a:
    psVar4[0x19] = 0;
  }
  else {
    if (param_3 == 0) {
LAB_100aeb16:
      psVar4[1] = 0;
      goto LAB_100aeb1a;
    }
    psVar4[1] = param_3;
    psVar4[0x19] = param_3;
  }
  if ((param_1 & 1) == 0) {
    psVar4[4] = 0;
LAB_100aeb41:
    psVar4[0x1c] = 0;
  }
  else {
    sVar1 = psVar4[4];
    psVar4[4] = 0xff;
    if (sVar1 == 0) goto LAB_100aeb41;
    psVar4[0x1c] = 0xff;
  }
  if (((*(int *)(in_ECX + 0x2a4) == 0) ||
      ((*(uint *)(*(int *)(in_ECX + 0x2a4) + 0x46c) & 0x100) == 0)) || ((param_1 >> 1 & 1) == 0)) {
    psVar4[0x12] = 0;
LAB_100aeb78:
    psVar4[0x2a] = 0;
  }
  else {
    sVar1 = psVar4[0x12];
    psVar4[0x12] = 0xff;
    if (sVar1 == 0) goto LAB_100aeb78;
    psVar4[0x2a] = 0xff;
  }
  if ((param_1 >> 2 & 1) == 0) {
    psVar4[0x11] = 0;
LAB_100aeb98:
    psVar4[0x29] = 0;
  }
  else {
    sVar1 = psVar4[0x11];
    psVar4[0x11] = 0xff;
    if (sVar1 == 0) goto LAB_100aeb98;
    psVar4[0x29] = 0xff;
  }
  if ((param_1 >> 3 & 1) == 0) {
    psVar4[0x10] = 0;
LAB_100aebb8:
    psVar4[0x28] = 0;
  }
  else {
    sVar1 = psVar4[0x10];
    psVar4[0x10] = 0xff;
    if (sVar1 == 0) goto LAB_100aebb8;
    psVar4[0x28] = 0xff;
  }
  if (((param_1 >> 4 & 1) == 0) ||
     (((iVar2 = *(int *)(in_ECX + 0x2a4), iVar2 != 0 && ((*(uint *)(iVar2 + 0x46c) & 0x100) == 0))
      && ((piVar3 = *(int **)(*(int *)(iVar2 + 0x47c) + 0x10), piVar3 != (int *)0x0 &&
          (*piVar3 == 0x8705c4)))))) {
    psVar4[0xf] = 0;
LAB_100aebff:
    psVar4[0x27] = 0;
  }
  else {
    sVar1 = psVar4[0xf];
    psVar4[0xf] = 0xff;
    if (sVar1 == 0) goto LAB_100aebff;
    psVar4[0x27] = 0xff;
  }
  if ((param_1 >> 5 & 1) == 0) {
    psVar4[0xe] = 0;
LAB_100aec1f:
    psVar4[0x26] = 0;
  }
  else {
    sVar1 = psVar4[0xe];
    psVar4[0xe] = 0xff;
    if (sVar1 == 0) goto LAB_100aec1f;
    psVar4[0x26] = 0xff;
  }
  if ((param_1 >> 6 & 1) == 0) {
    psVar4[7] = 0;
LAB_100aec3f:
    psVar4[0x1f] = 0;
  }
  else {
    sVar1 = psVar4[7];
    psVar4[7] = 0xff;
    if (sVar1 == 0) goto LAB_100aec3f;
    psVar4[0x1f] = 0xff;
  }
  if ((param_1 >> 7 & 1) == 0) {
    psVar4[6] = 0;
LAB_100aec5f:
    psVar4[0x1e] = 0;
  }
  else {
    sVar1 = psVar4[6];
    psVar4[6] = 0xff;
    if (sVar1 == 0) goto LAB_100aec5f;
    psVar4[0x1e] = 0xff;
  }
  if ((param_1 >> 8 & 1) == 0) {
    psVar4[5] = 0;
LAB_100aec7f:
    psVar4[0x1d] = 0;
  }
  else {
    sVar1 = psVar4[5];
    psVar4[5] = 0xff;
    if (sVar1 == 0) goto LAB_100aec7f;
    psVar4[0x1d] = 0xff;
  }
  if ((param_1 >> 9 & 1) == 0) {
    psVar4[0x13] = 0;
LAB_100aec9f:
    psVar4[0x2b] = 0;
  }
  else {
    sVar1 = psVar4[0x13];
    psVar4[0x13] = 0xff;
    if (sVar1 != 0xff) goto LAB_100aec9f;
    psVar4[0x2b] = 0xff;
  }
  if ((param_1 >> 10 & 1) == 0) {
    psVar4[0x15] = 0;
  }
  else {
    sVar1 = psVar4[0x15];
    psVar4[0x15] = 0xff;
    if (sVar1 == 0xff) {
      psVar4[0x2d] = 0xff;
      goto LAB_100aecc3;
    }
  }
  psVar4[0x2d] = 0;
LAB_100aecc3:
  bVar6 = (byte)(param_1 >> 8);
  bVar5 = bVar6 >> 3 & 3;
  if (bVar5 == 2) {
    psVar4[3] = 0x80;
    psVar4[0x1b] = 0x80;
  }
  else if (bVar5 == 1) {
    psVar4[3] = -0x80;
    psVar4[0x1b] = -0x80;
  }
  else {
    psVar4[3] = 0;
    psVar4[0x1b] = 0;
  }
  bVar6 = bVar6 >> 5 & 3;
  if (bVar6 == 2) {
    psVar4[2] = 0x80;
    psVar4[0x1a] = 0x80;
  }
  else if (bVar6 == 1) {
    psVar4[2] = -0x80;
    psVar4[0x1a] = -0x80;
  }
  else {
    psVar4[2] = 0;
    psVar4[0x1a] = 0;
  }
  game::SetPad(*(undefined1 *)(in_ECX + 0x2b0),psVar4);
  return;
}

/* ---- 100aed40 CPlayerPed::GetKeys  size=338  callers=8  [reversed] ----
 */
/* samp-re: reversed */

ushort CPlayerPed::GetKeys(undefined2 *param_1,undefined2 *param_2)

{
  uint *puVar1;
  int iVar2;
  int *piVar3;
  undefined2 *puVar4;
  int in_ECX;
  ushort uVar5;
  
  puVar4 = (undefined2 *)game::GetPadState();
  *param_1 = *puVar4;
  *param_2 = puVar4[1];
  uVar5 = (ushort)(0 < (short)puVar4[2]) << 1;
  if ((short)puVar4[2] < 0) {
    uVar5 = uVar5 | 1;
  }
  uVar5 = uVar5 << 1;
  if (0 < (short)puVar4[3]) {
    uVar5 = uVar5 | 1;
  }
  uVar5 = uVar5 << 1;
  if ((short)puVar4[3] < 0) {
    uVar5 = uVar5 | 1;
  }
  uVar5 = uVar5 << 1;
  if (puVar4[0x15] != 0) {
    uVar5 = uVar5 | 1;
  }
  uVar5 = uVar5 << 1;
  if (puVar4[0x13] != 0) {
    uVar5 = uVar5 | 1;
  }
  iVar2 = *(int *)(in_ECX + 0x2a4);
  uVar5 = uVar5 << 1;
  if (((iVar2 != 0) && ((*(uint *)(iVar2 + 0x46c) & 0x100) != 0)) && (puVar4[5] != 0)) {
    uVar5 = uVar5 | 1;
  }
  uVar5 = uVar5 << 1;
  if (puVar4[6] != 0) {
    uVar5 = uVar5 | 1;
  }
  uVar5 = uVar5 << 1;
  if (((iVar2 != 0) && ((*(uint *)(iVar2 + 0x46c) & 0x100) != 0)) && (puVar4[7] != 0)) {
    uVar5 = uVar5 | 1;
  }
  uVar5 = uVar5 << 1;
  if (puVar4[0xe] != 0) {
    uVar5 = uVar5 | 1;
  }
  uVar5 = uVar5 << 1;
  if ((((iVar2 == 0) || ((*(uint *)(iVar2 + 0x46c) & 0x100) != 0)) ||
      ((piVar3 = *(int **)(*(int *)(iVar2 + 0x47c) + 0x10), piVar3 == (int *)0x0 ||
       (*piVar3 != 0x8705c4)))) && (puVar4[0xf] != 0)) {
    uVar5 = uVar5 | 1;
  }
  uVar5 = uVar5 << 1;
  if (puVar4[0x10] != 0) {
    uVar5 = uVar5 | 1;
  }
  uVar5 = uVar5 << 1;
  if (((((iVar2 == 0) ||
        (puVar1 = (uint *)((uint)*(byte *)(*(int *)(in_ECX + 0x2a4) + 0x718) * 0x1c + 0x5a0 +
                          *(int *)(in_ECX + 0x2a4)), puVar1 == (uint *)0x0)) || (*puVar1 < 0x10)) ||
      ((*puVar1 == 0x2e || (puVar1[3] != 0)))) && (puVar4[0x11] != 0)) {
    uVar5 = uVar5 | 1;
  }
  uVar5 = uVar5 << 1;
  if (puVar4[0x12] != 0) {
    uVar5 = uVar5 | 1;
  }
  uVar5 = uVar5 << 1;
  if (puVar4[4] != 0) {
    uVar5 = uVar5 | 1;
  }
  return uVar5;
}

/* ---- 100aeea0 CPlayerPed::Unk_100AEEA0  size=96  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AEEA0(undefined4 param_1)

{
  undefined4 *puVar1;
  int in_ECX;
  
  puVar1 = (undefined4 *)(in_ECX + 0x2cd);
  if (*(int *)(in_ECX + 0x2cd) != 0) {
    game::ScriptCommand(&DAT_100ecda0,*(int *)(in_ECX + 0x2cd));
    *puVar1 = 0;
  }
  game::ScriptCommand(&DAT_100ecd3c,*(undefined4 *)(in_ECX + 0x44),puVar1);
  game::ScriptCommand(&DAT_100ecdb4,*puVar1,param_1);
  game::ScriptCommand(&DAT_100ed034,*puVar1,2);
  return;
}

/* ---- 100aef00 CPlayerPed::GiveWeapon  size=239  callers=6  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::GiveWeapon(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  int in_ECX;
  
  if (((*(int *)(in_ECX + 0x2a4) != 0) &&
      (iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44)), iVar1 != 0)) &&
     (iVar1 = game::GetWeaponModel(param_1), iVar1 != -1)) {
    iVar2 = CGame::IsModelLoaded(iVar1);
    if (iVar2 == 0) {
      CGame::RequestModel(iVar1,2);
      CGame::LoadRequestedModels();
      iVar2 = CGame::IsModelLoaded(iVar1);
      while (iVar2 == 0) {
        Sleep(1);
        iVar2 = CGame::IsModelLoaded(iVar1);
      }
    }
    *DAT_10113960 = *(undefined1 *)(in_ECX + 0x2b0);
    game::SaveLocalWeaponSkills();
    game::ApplyPlayerWeaponSkills(*(undefined1 *)(in_ECX + 0x2b0));
    (*(code *)0x5e6080)(param_1,param_2,1);
    game::RestoreLocalWeaponSkills();
    SetArmedWeapon(param_1,0);
    *DAT_10113960 = 0;
  }
  return;
}

/* ---- 100af000 CPlayerPed::GetSniperTarget  size=290  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int CPlayerPed::GetSniperTarget(undefined4 *param_1)

{
  char cVar1;
  float *pfVar2;
  int in_ECX;
  int local_9c;
  float local_98;
  float local_94;
  float local_90;
  float local_8c;
  float local_88;
  float local_84;
  float local_80;
  float local_7c;
  float local_78;
  undefined4 local_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined1 local_40 [64];
  
  local_9c = 0;
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    if (*(char *)(in_ECX + 0x2b0) == '\0') {
      cVar1 = game::GetLocalCameraMode();
    }
    else {
      cVar1 = game::GetPlayerCameraMode
                        (CONCAT31((int3)((uint)*(int *)(in_ECX + 0x2a4) >> 8),
                                  *(char *)(in_ECX + 0x2b0)));
    }
    if (cVar1 == '\x04') {
      CEntity::GetMatrix(local_40);
      pfVar2 = (float *)game::GetLocalCameraAim();
      GetBonePosition(8,&local_98);
      local_80 = *pfVar2 * 0.2 + local_98;
      local_7c = pfVar2[1] * 0.2 + local_94;
      local_78 = pfVar2[2] * 0.2 + local_90;
      local_8c = *pfVar2 * 50.0 + local_98;
      local_88 = pfVar2[1] * 50.0 + local_94;
      local_84 = pfVar2[2] * 50.0 + local_90;
      game::Unk_100B3280(&local_80,&local_8c,&local_74,&local_9c,1,1,1,1,0,1,0,1);
      if (local_9c != 0) {
        *param_1 = local_74;
        param_1[1] = uStack_70;
        param_1[2] = uStack_6c;
      }
      return local_9c;
    }
  }
  return 0;
}

/* ---- 100af130 CPlayerPed::GetWeaponFirePoint  size=174  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::GetWeaponFirePoint(int param_1,int param_2,undefined4 *param_3)

{
  undefined4 *puVar1;
  int in_ECX;
  undefined4 local_8;
  
  local_8 = 0x18;
  if (param_1 != 0) {
    local_8 = 0x22;
  }
  puVar1 = (undefined4 *)Unk_100AC230();
  *param_3 = *puVar1;
  param_3[1] = puVar1[1];
  param_3[2] = puVar1[2];
  if ((*(int **)(in_ECX + 0x2a4) != (int *)0x0) && (**(int **)(in_ECX + 0x2a4) != 0x863c40)) {
    (*(code *)0x5e4280)(param_2,local_8,0);
  }
  *(float *)(param_2 + 8) = (float)puVar1[2] + *(float *)(param_2 + 8) + 0.15;
  if ((*(int **)(in_ECX + 0x2a4) != (int *)0x0) && (**(int **)(in_ECX + 0x2a4) != 0x863c40)) {
    (*(code *)0x5e01c0)(param_3,local_8,0);
  }
  return 1;
}

/* ---- 100af1e0 CPlayerPed::Unk_100AF1E0  size=498  callers=3  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPed::Unk_100AF1E0(void)

{
  undefined1 uVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  int in_ECX;
  ushort uVar5;
  undefined1 local_1d;
  char local_1c [4];
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  if (*(char *)(in_ECX + 0x2b0) == '\0') {
    uVar5 = local_1c._0_2_;
  }
  else {
    local_1d = *DAT_1011395c;
    uVar1 = game::GetPlayerCameraMode(*(char *)(in_ECX + 0x2b0));
    *DAT_1011395c = uVar1;
    uVar5 = *DAT_10113964;
    bVar2 = game::GetPlayerCameraMode(*(undefined1 *)(in_ECX + 0x2b0));
    *DAT_10113964 = (ushort)bVar2;
    if (*DAT_10113964 == 4) {
      *DAT_10113964 = 0;
    }
    game::SaveCameraZoomAspect();
    game::ApplyPlayerZoomAspect(*(undefined1 *)(in_ECX + 0x2b0));
    game::SaveLocalCameraAim();
    game::ApplyPlayerCameraAim(*(undefined1 *)(in_ECX + 0x2b0));
    game::SaveLocalWeaponSkills();
    game::ApplyPlayerWeaponSkills(*(undefined1 *)(in_ECX + 0x2b0));
  }
  if (*(int *)(in_ECX + 0x329) == 0) {
    DAT_10151520 = 0;
  }
  else {
    DAT_10151520 = in_ECX + 0x2fd;
  }
  local_c = 0;
  local_8 = 0;
  local_4 = 0;
  local_18 = 0;
  local_14 = 0;
  local_10 = 0;
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    iVar3 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
    if (iVar3 != 0) {
      game::ScriptCommand(&DAT_100ece04,*(undefined4 *)(in_ECX + 0x44),local_1c);
      if (local_1c[0] == '\"') {
        iVar3 = *(int *)(in_ECX + 0x2a4);
        if (iVar3 == 0) {
          game::WeaponUnk_100B5C80(0,0);
        }
        else {
          game::WeaponUnk_100B5C80((uint)*(byte *)(iVar3 + 0x718) * 0x1c + 0x5a0 + iVar3,iVar3);
        }
        goto LAB_100af386;
      }
    }
  }
  GetWeaponFirePoint(0,&local_c,&local_18);
  iVar3 = *(int *)(in_ECX + 0x2a4);
  if (iVar3 == 0) {
    iVar4 = 0;
  }
  else {
    iVar4 = (uint)*(byte *)(iVar3 + 0x718) * 0x1c + 0x5a0 + iVar3;
  }
  game::WeaponFire(iVar4,iVar3,&local_c,&local_18,0,0,0,0,1);
LAB_100af386:
  DAT_1015151c = 0;
  DAT_10151520 = 0;
  if (*(char *)(in_ECX + 0x2b0) != '\0') {
    *DAT_1011395c = local_1d;
    *DAT_10113964 = uVar5;
    game::RestoreCameraZoomAspect();
    game::RestoreLocalCameraAim();
    game::RestoreLocalWeaponSkills();
  }
  return 1;
}

/* ---- 100af3e0 CPlayerPed::GetAimTarget  size=485  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::GetAimTarget(undefined4 *param_1,undefined4 *param_2)

{
  char cVar1;
  byte bVar2;
  int iVar3;
  int in_ECX;
  undefined1 local_70 [64];
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  ushort local_18;
  undefined4 local_14;
  undefined4 local_10;
  int *local_c;
  char local_5;
  
  local_30 = 0;
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  local_1c = 0;
  if (*(char *)(in_ECX + 0x2b0) != '\0') {
    local_5 = *DAT_1011395c;
    cVar1 = game::GetPlayerCameraMode(*(char *)(in_ECX + 0x2b0));
    *DAT_1011395c = cVar1;
    local_18 = *DAT_10113964;
    bVar2 = game::GetPlayerCameraMode(*(undefined1 *)(in_ECX + 0x2b0));
    *DAT_10113964 = (ushort)bVar2;
    if (*DAT_10113964 == 4) {
      *DAT_10113964 = 0;
    }
    game::SaveCameraZoomAspect();
    game::ApplyPlayerZoomAspect(*(undefined1 *)(in_ECX + 0x2b0));
    game::SaveLocalCameraAim();
    game::ApplyPlayerCameraAim(*(undefined1 *)(in_ECX + 0x2b0));
    game::SaveLocalWeaponSkills();
    game::ApplyPlayerWeaponSkills(*(undefined1 *)(in_ECX + 0x2b0));
  }
  if (*(char *)(in_ECX + 0x2b0) == '\0') {
    game::GetLocalCameraMode();
  }
  else {
    game::GetPlayerCameraMode(*(char *)(in_ECX + 0x2b0));
  }
  iVar3 = Unk_100AC230();
  if (*DAT_1011395c == '7') {
    GetNodeMatrix(local_70,*(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x2a4) + 0x4a0) + 0x14));
    game::TransformPoint(param_1,iVar3,local_70);
  }
  else {
    local_c = *(int **)(in_ECX + 0x2a4);
    if ((local_c != (int *)0x0) && (*local_c != 0x863c40)) {
      (*(code *)0x5e4280)(param_1,0x18,0);
    }
    param_1[2] = *(float *)(iVar3 + 8) + (float)param_1[2] + 0.15;
  }
  local_c = (int *)*param_1;
  local_10 = param_1[1];
  local_14 = param_1[2];
  (*(code *)0x514970)(0x43960000,local_c,local_10,local_14,&local_30,&local_24);
  *param_2 = local_24;
  param_2[1] = local_20;
  param_2[2] = local_1c;
  if (*(char *)(in_ECX + 0x2b0) != '\0') {
    *DAT_1011395c = local_5;
    *DAT_10113964 = local_18;
    game::RestoreLocalWeaponSkills();
    game::RestoreCameraZoomAspect();
    game::RestoreLocalCameraAim();
  }
  return;
}

/* ---- 100af5d0 CPlayerPed::Unk_100AF5D0  size=171  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AF5D0(void)

{
  int iVar1;
  void *pvVar2;
  int *piVar3;
  int in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e476b;
  local_c = ExceptionList;
  if ((*(int *)(in_ECX + 0x2a4) == 0) ||
     ((*(int *)(*(int *)(in_ECX + 0x2a4) + 0x500) == 0 && (*(int *)(in_ECX + 0x2e6) == 0)))) {
    ExceptionList = &local_c;
    iVar1 = FindWeaponSlot(0x2c);
    if (iVar1 == 0) {
      iVar1 = FindWeaponSlot(0x2d);
      if (iVar1 == 0) {
        GiveWeapon(0x2c,1);
      }
    }
    pvVar2 = crt::New(0x10);
    local_4 = 0;
    if (pvVar2 == (void *)0x0) {
      piVar3 = (int *)0x0;
    }
    else {
      piVar3 = (int *)CSampTask::ConstructC();
    }
    local_4 = 0xffffffff;
    (**(code **)(*piVar3 + 0xc))();
    *(undefined4 *)(in_ECX + 0x2e6) = 1;
  }
  ExceptionList = local_c;
  return;
}

/* ---- 100af680 CPlayerPed::Unk_100AF680  size=61  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AF680(void)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 0x2a4);
  if ((iVar1 != 0) && ((*(int *)(iVar1 + 0x500) != 0 || (*(int *)(in_ECX + 0x2e6) != 0)))) {
    *(undefined4 *)(in_ECX + 0x2e6) = 0;
    (*(code *)0x5e6010)(iVar1);
  }
  return;
}

/* ---- 100af6c0 CPlayerPed::SetModelIndex  size=113  callers=6  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::SetModelIndex(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 0x2a4);
  iVar2 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
  if (iVar2 != 0) {
    iVar2 = game::IsPedModel(param_1);
    if (iVar2 == 0) {
      param_1 = 0;
    }
    if (iVar1 != 0) {
      game::UnprotectMemory(&DAT_005a82c0,1);
      DAT_005a82c0 = 0xc3;
      Unk_100AD790();
      CEntity::SetModelIndex(param_1);
      (*(code *)0x4e68d0)(iVar1);
    }
  }
  return;
}

/* ---- 100af740 CPlayerPed::Unk_100AF740  size=171  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AF740(void)

{
  int iVar1;
  int *piVar2;
  int in_ECX;
  undefined1 local_40 [48];
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  if ((*(int *)(in_ECX + 0x44) != 0) && (iVar1 = *(int *)(in_ECX + 0x2a4), iVar1 != 0)) {
    if (((*(uint *)(iVar1 + 0x46c) & 0x100) == 0) &&
       ((piVar2 = *(int **)(*(int *)(iVar1 + 0x47c) + 0x10), piVar2 != (int *)0x0 &&
        (*piVar2 == 0x8705c4)))) {
      StopJetpack();
    }
    Unk_100AC860();
    CEntity::GetMatrix(local_40);
    CEntity::Teleport(local_10,local_c,local_8);
    *(undefined4 *)(*(int *)(in_ECX + 0x2a4) + 0x540) = 0;
    *DAT_10113960 = *(undefined1 *)(in_ECX + 0x2b0);
    game::ScriptCommand(&DAT_100ecf30,*(undefined4 *)(in_ECX + 0x44));
    *DAT_10113960 = 0;
  }
  return;
}

/* ---- 100af7f0 CPlayerPed::SetWeaponAmmo  size=36  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::SetWeaponAmmo(undefined1 param_1,ushort param_2)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    iVar1 = FindWeaponSlot(param_1);
    if (iVar1 != 0) {
      *(uint *)(iVar1 + 0xc) = (uint)param_2;
    }
  }
  return;
}

/* ---- 100af820 CPlayerPed::Unk_100AF820  size=539  callers=1  [reversed] ----
 * strings: 'DANCE_LOOP'
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AF820(void)

{
  short sVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2d2) == 0) {
    return;
  }
  if (*(int *)(in_ECX + 0x2a4) == 0) {
    return;
  }
  iVar4 = CEntity::Unk_1009ECC0();
  if (iVar4 == 0) {
    return;
  }
  if (*(char *)(in_ECX + 0x2b0) != '\0') {
    return;
  }
  iVar4 = game::GetPadState();
  sVar1 = *(short *)(iVar4 + 0x32);
  sVar2 = *(short *)(iVar4 + 0x30);
  iVar5 = Unk_100AD170();
  if (iVar5 == 0) {
    iVar5 = *(int *)(in_ECX + 0x2d6) * 0x10;
    ApplyAnimation(s_DANCE_LOOP_10116e00 + iVar5,&DAT_10116dc0 + iVar5,0x40800000,1,0,0,0,0);
  }
  sVar3 = *(short *)(iVar4 + 0x20);
  if (((sVar1 < 1) || (sVar2 != 0)) || (iVar4 = 0, sVar3 != 0)) {
    if (((sVar1 < 0) && (sVar2 == 0)) && (sVar3 == 0)) {
      iVar4 = 1;
    }
    else if (sVar1 == 0) {
      if ((sVar2 < 0) && (sVar3 == 0)) {
        iVar4 = 2;
      }
      else if ((sVar2 < 1) || (sVar3 != 0)) {
        if ((sVar2 < 0) && (sVar3 != 0)) {
          iVar4 = 10;
        }
        else {
          if (sVar2 < 1) {
            return;
          }
          if (sVar3 == 0) {
            return;
          }
          iVar4 = 0xb;
        }
      }
      else {
        iVar4 = 3;
      }
    }
    else {
      if (0 < sVar1) {
        if ((sVar2 < 0) && (sVar3 == 0)) {
          iVar4 = 4;
          goto LAB_100af9f5;
        }
        if ((0 < sVar2) && (sVar3 == 0)) {
          iVar4 = 5;
          goto LAB_100af9f5;
        }
      }
      if (sVar1 < 0) {
        if ((sVar2 < 0) && (sVar3 == 0)) {
          iVar4 = 6;
          goto LAB_100af9f5;
        }
        if ((0 < sVar2) && (sVar3 == 0)) {
          iVar4 = 7;
          goto LAB_100af9f5;
        }
      }
      if (((sVar1 < 1) || (sVar2 != 0)) || (sVar3 == 0)) {
        if (((sVar1 < 0) && (sVar2 == 0)) && (sVar3 != 0)) {
          iVar4 = 9;
        }
        else {
          if (0 < sVar1) {
            if ((sVar2 < 0) && (sVar3 != 0)) {
              iVar4 = 0xc;
              goto LAB_100af9f5;
            }
            if ((0 < sVar2) && (sVar3 != 0)) {
              iVar4 = 0xd;
              goto LAB_100af9f5;
            }
          }
          if (-1 < sVar1) {
            return;
          }
          if ((sVar2 < 0) && (sVar3 != 0)) {
            iVar4 = 0xe;
          }
          else {
            if (sVar2 < 1) {
              return;
            }
            if (sVar3 == 0) {
              return;
            }
            iVar4 = 0xf;
          }
        }
      }
      else {
        iVar4 = 8;
      }
    }
  }
LAB_100af9f5:
  if (iVar4 != *(int *)(in_ECX + 0x2da)) {
    *(int *)(in_ECX + 0x2da) = iVar4;
    iVar4 = GetDanceMoveAnim(iVar4);
    if (iVar4 != 0) {
      ApplyAnimation(iVar4,&DAT_10116dc0 + *(int *)(in_ECX + 0x2d6) * 0x10,0x40800000,0,0,0,0,0);
    }
  }
  return;
}

/* ---- 100afa40 CPlayerPed::GiveStuff  size=683  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::GiveStuff(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  int in_ECX;
  undefined1 local_48 [48];
  float local_18;
  float local_14;
  float local_10;
  
  puVar1 = (undefined4 *)(in_ECX + 0x2c5);
  if (*(int *)(in_ECX + 0x2c5) != 0) {
    Unk_100AD370();
  }
  CEntity::GetMatrix(local_48);
  if (param_1 == 4) {
    game::ScriptCommand(&DAT_100ece54,0x5cd,(double)local_18,(double)local_14,(double)local_10,
                        puVar1);
    iVar2 = game::GetObjectFromHandle(*puVar1);
    if (iVar2 != 0) {
      game::ScriptCommand(&DAT_100ed0e8,*(undefined4 *)(in_ECX + 0x44),*puVar1,0,0,0,6,0x10,
                          &DAT_100ed1d0,&DAT_100ed1d0,0xffffffff);
      *(undefined4 *)(in_ECX + 0x2c1) = 4;
      return;
    }
  }
  else if (param_1 == 1) {
    game::ScriptCommand(&DAT_100ece54,0x607,(double)local_18,(double)local_14,(double)local_10,
                        puVar1);
    iVar2 = game::GetObjectFromHandle(*puVar1);
    if (iVar2 != 0) {
      game::ScriptCommand(&DAT_100ed0e8,*(undefined4 *)(in_ECX + 0x44),*puVar1,0x3fa99999a0000000,
                          0x3f9eb851e0000000,0xbfd3333340000000,6,0x10,&DAT_100ed1d0,&DAT_100ed1d0,
                          0xffffffff);
      *(undefined4 *)(in_ECX + 0x2c1) = 1;
      return;
    }
  }
  else {
    if (param_1 != 2) {
      if (param_1 == 3) {
        game::ScriptCommand(&DAT_100ece54,0x60a,(double)local_18,(double)local_14,(double)local_10,
                            puVar1);
        iVar2 = game::GetObjectFromHandle(*puVar1);
        if (iVar2 == 0) goto LAB_100afc87;
        game::ScriptCommand(&DAT_100ed0e8,*(undefined4 *)(in_ECX + 0x44),*puVar1,0x3fa47ae140000000,
                            0x3fb99999a0000000,0xbf947ae140000000,6,0x10,&DAT_100ed1d0,&DAT_100ed1d0
                            ,0xffffffff);
        *(undefined4 *)(in_ECX + 0x2c1) = 3;
      }
      return;
    }
    game::ScriptCommand(&DAT_100ece54,0x5ce,(double)local_18,(double)local_14,(double)local_10,
                        puVar1);
    iVar2 = game::GetObjectFromHandle(*puVar1);
    if (iVar2 != 0) {
      game::ScriptCommand(&DAT_100ed0e8,*(undefined4 *)(in_ECX + 0x44),*puVar1,0x3fa99999a0000000,
                          0x3f9eb851e0000000,0xbfa99999a0000000,6,0x10,&DAT_100ed1d0,&DAT_100ed1d0,
                          0xffffffff);
      *(undefined4 *)(in_ECX + 0x2c1) = 2;
      return;
    }
  }
LAB_100afc87:
  *puVar1 = 0;
  return;
}

/* ---- 100afcf0 CPlayerPed::ProcessAttachedObjects  size=469  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::ProcessAttachedObjects(void)

{
  int iVar1;
  int in_ECX;
  int iVar2;
  float *pfVar3;
  undefined4 *puVar4;
  int *piVar5;
  undefined4 *puVar6;
  undefined4 auStack_c0 [12];
  undefined4 uStack_90;
  undefined4 *puStack_8c;
  undefined4 *puStack_88;
  float *pfStack_84;
  undefined4 local_74 [12];
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  int local_24;
  float local_20;
  int local_1c;
  int local_18;
  int *local_14;
  int *local_10;
  int local_c;
  char local_5;
  
  piVar5 = (int *)(in_ECX + 0x27c);
  local_5 = '\0';
  local_1c = 0;
  pfVar3 = (float *)(in_ECX + 0x88);
  local_c = in_ECX;
  do {
    iVar2 = local_1c;
    if ((((-1 < local_1c) && (local_1c < 10)) && (piVar5[-0x8c] == 1)) &&
       ((*piVar5 != 0 && (*(int *)(*piVar5 + 0x40) != 0)))) {
      pfStack_84 = (float *)0x100afd58;
      local_10 = piVar5;
      iVar1 = CEntity::Unk_1009ECC0();
      if (iVar1 == 0) {
        pfStack_84 = (float *)0x0;
        puStack_88 = (undefined4 *)0x0;
        puStack_8c = (undefined4 *)0x0;
        uStack_90 = 0x100afea8;
        CEntity::Teleport();
      }
      else {
        if (local_5 == '\0') {
          local_18 = *(int *)(local_c + 0x2a4);
          if (local_18 != 0) {
            pfStack_84 = (float *)0x100afd81;
            (*(code *)0x532b20)();
          }
          local_5 = '\x01';
        }
        local_14 = *(int **)(*piVar5 + 0x40);
        local_18 = *local_14;
        pfStack_84 = (float *)0x100afd9b;
        (**(code **)(local_18 + 0xc))();
        local_20 = pfVar3[-4];
        local_24 = *(int *)(local_c + 0x2a4);
        pfStack_84 = *(float **)(*(int *)(local_24 + 0x488 + (int)local_20 * 4) + 0x14);
        puStack_88 = local_74;
        puStack_8c = (undefined4 *)0x100afdd3;
        local_28 = pfStack_84;
        GetNodeMatrix();
        puStack_88 = local_74;
        puStack_8c = &local_34;
        uStack_90 = 0x100afde1;
        pfStack_84 = pfVar3 + -3;
        game::ProjectPoint();
        local_3c = local_2c;
        local_44 = local_34;
        local_40 = local_30;
        if (*pfVar3 != 0.0) {
          pfStack_84 = (float *)*pfVar3;
          puStack_8c = local_74;
          puStack_88 = (undefined4 *)0x0;
          uStack_90 = 0x100afe15;
          game::RotateMatrixAxis();
        }
        if (pfVar3[1] != 0.0) {
          pfStack_84 = (float *)pfVar3[1];
          puStack_8c = local_74;
          puStack_88 = (undefined4 *)0x1;
          uStack_90 = 0x100afe39;
          game::RotateMatrixAxis();
        }
        if (pfVar3[2] != 0.0) {
          pfStack_84 = (float *)pfVar3[2];
          puStack_8c = local_74;
          puStack_88 = (undefined4 *)0x2;
          uStack_90 = 0x100afe5d;
          game::RotateMatrixAxis();
        }
        pfStack_84 = pfVar3 + 3;
        puStack_88 = local_74;
        puStack_8c = (undefined4 *)0x100afe6d;
        game::MatrixScale();
        puVar4 = local_74;
        puVar6 = auStack_c0;
        for (iVar2 = 0x10; piVar5 = local_10, iVar2 != 0; iVar2 = iVar2 + -1) {
          *puVar6 = *puVar4;
          puVar4 = puVar4 + 1;
          puVar6 = puVar6 + 1;
        }
        CEntity::SetMatrix();
        pfStack_84 = (float *)0x100afe8d;
        CEntity::UpdateRwFrame();
        pfStack_84 = (float *)0x100afe96;
        (**(code **)(local_18 + 8))();
        iVar2 = local_1c;
      }
    }
    local_1c = iVar2 + 1;
    piVar5 = piVar5 + 1;
    pfVar3 = pfVar3 + 0xd;
  } while (local_1c < 10);
  return;
}

/* ---- 100afed0 CPlayerPed::Unk_100AFED0  size=842  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100AFED0(void)

{
  undefined4 *puVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int in_ECX;
  undefined4 *puVar5;
  undefined4 uVar6;
  undefined4 local_20;
  undefined4 local_1c;
  float local_18;
  int local_14;
  int local_10;
  int local_c;
  float local_8;
  
  puVar5 = &DAT_101172ac;
  do {
    piVar2 = *(int **)(in_ECX + 0x2a4);
    iVar4 = puVar5[-1];
    if (((piVar2 != (int *)0x0) && (*piVar2 != 0x863c40)) && (iVar3 = piVar2[6], iVar3 != 0)) {
      local_8 = 0.0;
      local_c = 0x734a40;
      local_10 = iVar3;
      local_8 = (float)(*(code *)0x734a40)(iVar3);
      puVar1 = (undefined4 *)
               (*(int *)(*(int *)((int)local_8 + 0x20) + 0x24) * iVar4 + 0x4c +
               *(int *)((int)local_8 + 0x20));
      if (puVar1 != (undefined4 *)0x0) {
        *puVar1 = *puVar5;
        puVar1[1] = puVar5[1];
        puVar1[2] = puVar5[2];
        puVar1[3] = puVar5[3];
      }
    }
    puVar5 = puVar5 + 5;
  } while ((int)puVar5 < 0x10117360);
  piVar2 = *(int **)(in_ECX + 0x2a4);
  if (((piVar2 == (int *)0x0) || (*piVar2 == 0x863c40)) || (iVar4 = piVar2[6], iVar4 == 0)) {
LAB_100aff92:
    local_8 = 0.0;
  }
  else {
    local_c = 0;
    local_10 = 0x734a40;
    local_14 = iVar4;
    local_c = (*(code *)0x734a40)(iVar4);
    iVar4 = *(int *)(local_c + 0x20) + 0x4c;
    if (iVar4 == 0) goto LAB_100aff92;
    local_20 = 0;
    local_1c = 0;
    local_18 = 0.0;
    local_8 = 0.0;
    game::Unk_100B5010(iVar4,&local_20,&local_8);
    local_8 = 1.0 - local_18;
  }
  if (*(int *)(in_ECX + 0x2a4) == 0) {
LAB_100afff9:
    if (*(int *)(in_ECX + 0x2a4) != 0) {
      iVar4 = game::GetModelAnimGroup(*(undefined2 *)(*(int *)(in_ECX + 0x2a4) + 0x22));
      if (iVar4 == 0x16) goto LAB_100b012e;
    }
    if (*(int *)(in_ECX + 0x2a4) != 0) {
      iVar4 = game::Unk_100B38F0(*(undefined2 *)(*(int *)(in_ECX + 0x2a4) + 0x22));
      if (iVar4 == 0x7c) {
        iVar4 = GetFrameData(9);
        if (iVar4 != 0) {
          game::RotateFrame(iVar4,1,0x41200000,1);
          game::RotateFrame(iVar4,0,0x41c80000,1);
        }
        iVar4 = GetFrameData(0xf);
        if (iVar4 == 0) goto LAB_100b01fc;
        game::RotateFrame(iVar4,1,0xc1200000,1);
        uVar6 = 0xc1c80000;
        goto LAB_100b01f1;
      }
    }
    local_8 = local_8 + 0.25;
    iVar4 = GetFrameData(9);
    if (iVar4 != 0) {
      game::RotateFrame(iVar4,1,local_8 * -5.0,1);
      game::RotateFrame(iVar4,0,local_8 * 25.0,1);
    }
    iVar4 = GetFrameData(0xf);
    if (iVar4 != 0) {
      game::RotateFrame(iVar4,1,local_8 * 5.0,1);
      game::RotateFrame(iVar4,0,local_8 * -25.0,1);
    }
  }
  else {
    iVar4 = game::GetModelAnimGroup(*(undefined2 *)(*(int *)(in_ECX + 0x2a4) + 0x22));
    if (iVar4 != 5) goto LAB_100afff9;
LAB_100b012e:
    piVar2 = *(int **)(in_ECX + 0x2a4);
    if (((piVar2 != (int *)0x0) && (*piVar2 != 0x863c40)) && (iVar4 = piVar2[6], iVar4 != 0)) {
      local_c = 0;
      local_14 = 0x734a40;
      local_10 = iVar4;
      local_c = (*(code *)0x734a40)(iVar4);
      iVar4 = *(int *)(*(int *)(local_c + 0x20) + 0x24) * 9 + 0x4c + *(int *)(local_c + 0x20);
      if (iVar4 != 0) {
        game::RotateFrame(iVar4,1,0xc0c80000,1);
        game::RotateFrame(iVar4,0,0x41480000,1);
      }
    }
    piVar2 = *(int **)(in_ECX + 0x2a4);
    if (((piVar2 == (int *)0x0) || (*piVar2 == 0x863c40)) || (iVar4 = piVar2[6], iVar4 == 0))
    goto LAB_100b01fc;
    local_c = 0;
    local_14 = 0x734a40;
    local_10 = iVar4;
    local_c = (*(code *)0x734a40)(iVar4);
    iVar4 = *(int *)(*(int *)(local_c + 0x20) + 0x24) * 0xf + 0x4c + *(int *)(local_c + 0x20);
    if (iVar4 == 0) goto LAB_100b01fc;
    game::RotateFrame(iVar4,1,0x40c80000,1);
    uVar6 = 0xc1480000;
LAB_100b01f1:
    game::RotateFrame(iVar4,0,uVar6,1);
  }
LAB_100b01fc:
  local_14 = *(int *)(in_ECX + 0x2a4);
  if (local_14 != 0) {
    (*(code *)0x532b20)();
  }
  return;
}

/* ---- 100b0220 CPlayerPed::Unk_100B0220  size=86  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100B0220(void)

{
  int in_ECX;
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  int *piVar4;
  undefined4 *puVar5;
  
  iVar2 = 0;
  piVar4 = (int *)(in_ECX + 0x4c);
  puVar3 = (undefined4 *)(in_ECX + 0x74);
  do {
    if (((-1 < iVar2) && (iVar2 < 10)) && (*piVar4 == 1)) {
      if ((undefined4 *)piVar4[0x8c] != (undefined4 *)0x0) {
        (*(code *)**(undefined4 **)piVar4[0x8c])(1);
        piVar4[0x8c] = 0;
      }
      puVar5 = puVar3;
      for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
        *puVar5 = 0;
        puVar5 = puVar5 + 1;
      }
      *piVar4 = 0;
    }
    iVar2 = iVar2 + 1;
    piVar4 = piVar4 + 1;
    puVar3 = puVar3 + 0xd;
  } while (iVar2 < 10);
  return;
}

/* ---- 100b0280 CPlayerPed::SetAttachedObject  size=454  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::SetAttachedObject(int param_1,int *param_2)

{
  char cVar1;
  int iVar2;
  void *pvVar3;
  undefined4 uVar4;
  int in_ECX;
  int iVar5;
  int *piVar6;
  int *piVar7;
  int *piVar8;
  undefined1 local_4c [48];
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e478b;
  local_c = ExceptionList;
  piVar7 = *(int **)(in_ECX + 0x2a4);
  if ((((piVar7 != (int *)0x0) && (*piVar7 != 0x863c40)) && (piVar7[6] != 0)) &&
     ((-1 < param_1 && (param_1 < 10)))) {
    if ((0 < param_2[1]) && (param_2[1] < 0x13)) {
      ExceptionList = &local_c;
      iVar2 = IsAttachedSlotUsed(param_1);
      if (iVar2 != 0) {
        RemoveAttachedObject(param_1);
      }
      CEntity::GetMatrix(local_4c);
      iVar2 = param_1 * 0x34 + in_ECX;
      piVar6 = (int *)(iVar2 + 0x74);
      piVar7 = param_2;
      piVar8 = piVar6;
      for (iVar5 = 0xd; iVar5 != 0; iVar5 = iVar5 + -1) {
        *piVar8 = *piVar7;
        piVar7 = piVar7 + 1;
        piVar8 = piVar8 + 1;
      }
      if ((*piVar6 < 0) && (g_pDownloader != 0)) {
        cVar1 = CDownloader::IsCustomModel(*piVar6);
        if (cVar1 != '\0') {
          cVar1 = CDownloader::Unk_1000CE50(*piVar6);
          if (cVar1 == '\0') {
            iVar5 = CDownloader::Unk_1000CFE0(*piVar6);
            if (iVar5 == 0) {
              *piVar6 = 0x48c7;
            }
          }
        }
      }
      pvVar3 = crt::New(0x119c);
      local_4 = 0;
      if (pvVar3 == (void *)0x0) {
        uVar4 = 0;
      }
      else {
        uVar4 = CObject::CObject(*piVar6,local_1c,local_18,local_14,*(undefined4 *)(iVar2 + 0x88),
                                 *(undefined4 *)(iVar2 + 0x8c),*(undefined4 *)(iVar2 + 0x90),
                                 0x43480000,1,0,0);
      }
      *(undefined4 *)(in_ECX + 0x27c + param_1 * 4) = uVar4;
      local_4 = 0xffffffff;
      if (param_2[0xb] != 0) {
        CObject::SetMaterial(0xffffffff,0,0,0,param_2[0xb]);
      }
      if (param_2[0xc] != 0) {
        CObject::SetMaterial(0xffffffff,1,0,0,param_2[0xc]);
      }
      CEntity::SetUsesCollision(0);
      *(undefined4 *)(in_ECX + 0x4c + param_1 * 4) = 1;
    }
  }
  ExceptionList = local_c;
  return;
}

/* ---- 100b0450 CPlayerPed::ConstructRemote  size=694  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::ConstructRemote
               (uint param_1,undefined4 param_2,float param_3,float param_4,float param_5,
               undefined4 param_6)

{
  undefined4 uVar1;
  undefined4 *in_ECX;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined **ppuVar5;
  undefined4 *puVar6;
  float10 fVar7;
  undefined *apuStack_a8 [5];
  uint *puStack_94;
  undefined4 *puStack_90;
  undefined *puStack_8c;
  uint *puStack_88;
  double local_84;
  undefined8 local_7c;
  undefined8 local_74;
  undefined4 *puStack_6c;
  undefined4 local_58;
  uint local_54 [2];
  undefined4 local_4c [12];
  float local_1c;
  float local_18;
  float local_14;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e47a8;
  local_c = ExceptionList;
  puVar4 = in_ECX;
  ExceptionList = &local_c;
  for (iVar2 = 0xf; puVar4 = puVar4 + 1, iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = 0;
  }
  local_54[0] = param_1 & 0xff;
  puStack_6c = &local_58;
  puStack_88 = local_54;
  local_74 = (double)param_5;
  local_4 = 0;
  *in_ECX = &PTR_ScalarDelete_100ed0fc;
  local_7c = (double)param_4;
  local_58 = 0;
  local_84 = (double)param_3;
  puStack_8c = &DAT_100ecd50;
  in_ECX[0xa9] = 0;
  in_ECX[0x11] = 0;
  puStack_90 = (undefined4 *)0x100b04d8;
  game::ScriptCommand();
  puStack_90 = &local_58;
  puStack_94 = local_54;
  apuStack_a8[4] = &DAT_100ecd64;
  apuStack_a8[3] = (undefined *)0x100b04ec;
  game::ScriptCommand();
  puStack_6c = (undefined4 *)local_58;
  in_ECX[0x11] = local_58;
  local_74 = (double)CONCAT44(0x100b04fc,(undefined4)local_74);
  puStack_6c = (undefined4 *)game::GetPedFromRef();
  in_ECX[0xa9] = puStack_6c;
  in_ECX[0x10] = puStack_6c;
  *(char *)(in_ECX + 0xac) = (char)param_1;
  local_74 = (double)CONCAT44(param_1,0x100b0516);
  game::SetPedSlot();
  puStack_6c = (undefined4 *)0x1;
  local_74 = (double)CONCAT44(in_ECX[0x11],&DAT_100ecf80);
  local_7c = (double)CONCAT44(0x100b052a,(undefined4)local_7c);
  game::ScriptCommand();
  puStack_8c = (undefined *)in_ECX[0x11];
  local_7c = 0.0;
  local_84 = 2.12199579096527e-314;
  puStack_88 = (uint *)0x0;
  puStack_90 = (undefined4 *)&DAT_100ece2c;
  puStack_94 = (uint *)0x100b053d;
  game::ScriptCommand();
  apuStack_a8[4] = (undefined *)in_ECX[0x11];
  puStack_94 = (uint *)0x0;
  apuStack_a8[3] = &DAT_100ece40;
  apuStack_a8[2] = (undefined *)0x100b054c;
  game::ScriptCommand();
  if (g_pNetGame != 0) {
    uVar1 = *(undefined4 *)(*(int *)(g_pNetGame + 0x3d5) + 1);
    puStack_6c = (undefined4 *)0x0;
    local_74 = (double)CONCAT44(in_ECX[0x11],&DAT_100ecf94);
    local_7c = (double)CONCAT44(0x100b0570,(undefined4)local_7c);
    game::ScriptCommand();
    local_7c = (double)CONCAT44(uVar1,in_ECX[0x11]);
    local_84 = 2.4807160992051996e-231;
    game::ScriptCommand();
  }
  puStack_6c = (undefined4 *)param_2;
  in_ECX[0xaa] = 1;
  in_ECX[0xab] = 1;
  *(undefined4 *)((int)in_ECX + 0x2cd) = 0;
  *(undefined4 *)((int)in_ECX + 0x2b9) = 0;
  in_ECX[0x12] = 0;
  *(undefined4 *)((int)in_ECX + 0x2e6) = 0;
  *(undefined4 *)((int)in_ECX + 0x2d2) = 0;
  *(undefined4 *)((int)in_ECX + 0x2f2) = 0;
  *(undefined4 *)((int)in_ECX + 0x2de) = 0;
  *(undefined4 *)((int)in_ECX + 0x2e2) = 0;
  local_74 = (double)CONCAT44(0x100b05c7,(undefined4)local_74);
  SetModelIndex();
  if (in_ECX[0xa9] != 0) {
    puStack_6c = (undefined4 *)in_ECX[0x11];
    local_74 = (double)CONCAT44(0x100b05d8,(undefined4)local_74);
    iVar2 = game::GetPedFromRef();
    if (iVar2 != 0) {
      puStack_6c = (undefined4 *)param_6;
      local_74 = (double)CONCAT44(0x100b05e9,(undefined4)local_74);
      fVar7 = (float10)game::DegToHeading();
      *(float *)(in_ECX[0xa9] + 0x55c) = (float)fVar7;
      local_74 = (double)CONCAT44(param_6,0x100b05fb);
      fVar7 = (float10)game::DegToHeading();
      *(float *)(in_ECX[0xa9] + 0x558) = (float)fVar7;
    }
  }
  puStack_6c = (undefined4 *)(uint)*(byte *)(in_ECX + 0xac);
  local_74 = (double)CONCAT44(0x100b0617,(undefined4)local_74);
  game::ClearPad();
  *(undefined4 *)((int)in_ECX + 0x2c1) = 0;
  *(undefined4 *)((int)in_ECX + 0x2c5) = 0;
  *(undefined4 *)((int)in_ECX + 0x2c9) = 0;
  *(undefined1 *)((int)in_ECX + 0x2f6) = 0;
  *(undefined1 *)((int)in_ECX + 0x2f7) = 0;
  *(undefined1 *)(in_ECX + 0xbe) = 0;
  *(undefined4 *)((int)in_ECX + 0x329) = 0;
  puVar4 = (undefined4 *)((int)in_ECX + 0x2fd);
  for (iVar2 = 0xb; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = 0;
    puVar4 = puVar4 + 1;
  }
  puStack_6c = local_4c;
  local_74 = (double)CONCAT44(0x100b065f,(undefined4)local_74);
  CEntity::GetMatrix();
  local_1c = param_3;
  local_14 = param_5 + 0.15;
  local_18 = param_4;
  puVar4 = local_4c;
  ppuVar5 = apuStack_a8;
  for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
    *ppuVar5 = (undefined *)*puVar4;
    puVar4 = puVar4 + 1;
    ppuVar5 = ppuVar5 + 1;
  }
  CEntity::SetMatrix();
  puVar4 = in_ECX + 0x1d;
  puVar3 = in_ECX + 0x9f;
  param_1 = 10;
  do {
    puVar3[-0x8c] = 0;
    *puVar3 = 0;
    puVar6 = puVar4;
    for (iVar2 = 0xd; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar6 = 0;
      puVar6 = puVar6 + 1;
    }
    puVar3 = puVar3 + 1;
    puVar4 = puVar4 + 0xd;
    param_1 = param_1 + -1;
  } while (param_1 != 0);
  *(undefined4 *)((int)in_ECX + 0x2f9) = 0;
  *(undefined4 *)((int)in_ECX + 0x329) = 0;
  puVar4 = (undefined4 *)((int)in_ECX + 0x2fd);
  for (iVar2 = 0xb; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = 0;
    puVar4 = puVar4 + 1;
  }
  ExceptionList = local_c;
  return;
}

/* ---- 100b0710 CPlayerPed::Destroy  size=312  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Destroy(void)

{
  undefined4 *puVar1;
  int iVar2;
  int in_ECX;
  
  puVar1 = *(undefined4 **)(in_ECX + 0x2a4);
  game::ClearPad(*(undefined1 *)(in_ECX + 0x2b0));
  game::SetPedSlot();
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    iVar2 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
    if ((iVar2 != 0) && (**(int **)(in_ECX + 0x2a4) != 0x863c40)) {
      if (*(int *)(in_ECX + 0x2b9) != 0) {
        game::ScriptCommand(&DAT_100ed00c,*(int *)(in_ECX + 0x2b9),0,0,0,0);
        game::ScriptCommand(&DAT_100ecff8,*(undefined4 *)(in_ECX + 0x2b9));
        *(undefined4 *)(in_ECX + 0x2b9) = 0;
      }
      iVar2 = Unk_100AE5A0();
      if (iVar2 != 0) {
        Unk_100B0220();
      }
      if (*(int *)(in_ECX + 0x2c1) != 0) {
        Unk_100AD370();
      }
      if ((*(uint *)(*(int *)(in_ECX + 0x2a4) + 0x46c) & 0x100) != 0) {
        Unk_100ABCE0(0x42c80000,0x42c80000,0x41200000);
      }
      *(undefined4 *)(puVar1[0x120] + 0x4c) = 0;
      (**(code **)*puVar1)(1);
      *(undefined4 *)(in_ECX + 0x2a4) = 0;
      *(undefined4 *)(in_ECX + 0x40) = 0;
      return;
    }
  }
  *(undefined4 *)(in_ECX + 0x2a4) = 0;
  *(undefined4 *)(in_ECX + 0x40) = 0;
  *(undefined4 *)(in_ECX + 0x44) = 0;
  return;
}

/* ---- 100b0850 CPlayerPed::GetAimEntity  size=168  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int CPlayerPed::GetAimEntity(undefined4 *param_1)

{
  char cVar1;
  int in_ECX;
  int local_50;
  undefined1 local_4c [12];
  undefined1 local_40 [12];
  undefined4 local_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  
  local_50 = 0;
  if (*(int *)(in_ECX + 0x2a4) != 0) {
    if (*(char *)(in_ECX + 0x2b0) == '\0') {
      cVar1 = game::GetLocalCameraMode();
    }
    else {
      cVar1 = game::GetPlayerCameraMode
                        (CONCAT31((int3)((uint)*(int *)(in_ECX + 0x2a4) >> 8),
                                  *(char *)(in_ECX + 0x2b0)));
    }
    if (((cVar1 == '5') || (cVar1 == '7')) || (cVar1 == 'A')) {
      GetAimTarget(local_40,local_4c);
      game::Unk_100B3280(local_40,local_4c,&local_34,&local_50,0,1,1,1,0,0,0,0);
      if (local_50 != 0) {
        *param_1 = local_34;
        param_1[1] = uStack_30;
        param_1[2] = uStack_2c;
      }
      return local_50;
    }
  }
  return 0;
}

/* ---- 100b0900 CPlayerPed::Unk_100B0900  size=218  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100B0900(void)

{
  int iVar1;
  __time32_t _Var2;
  undefined4 uVar3;
  int in_ECX;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  iVar1 = GetSniperTarget(&local_c);
  if (iVar1 != 0) {
    if (*(int *)(in_ECX + 0x2f9) == 0) {
      _Var2 = FID_conflict___time32((__time32_t *)0x0);
      FUN_100cb8a9(_Var2);
      uVar3 = CGame::NewObject(0x4b52,0,0,0,0,0,0,0x43480000,0,0);
      *(undefined4 *)(in_ECX + 0x2f9) = uVar3;
      CEntity::SetUsesCollision(0);
      (**(code **)(**(int **)(in_ECX + 0x2f9) + 4))();
    }
    CEntity::Teleport(local_c,local_8,local_4);
    return;
  }
  if (*(undefined4 **)(in_ECX + 0x2f9) != (undefined4 *)0x0) {
    (**(code **)**(undefined4 **)(in_ECX + 0x2f9))(1);
    *(undefined4 *)(in_ECX + 0x2f9) = 0;
  }
  return;
}

/* ---- 100b09e0 CPlayerPed::ProcessHandPoses  size=38  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::ProcessHandPoses(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x2de) != 0) {
    Unk_100AFED0();
  }
  if (*(int *)(in_ECX + 0x2e2) != 0) {
    ApplyHandPose();
    return;
  }
  return;
}

/* ---- 100b0a10 CPlayerPed::Destruct  size=70  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Destruct(void)

{
  undefined4 *in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e47c8;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  *in_ECX = &PTR_ScalarDelete_100ed0fc;
  local_4 = 0;
  Destroy();
  *in_ECX = &PTR_ScalarDelete_100ec28c;
  ExceptionList = local_c;
  return;
}

/* ---- 100b0a60 CPlayerPed::Unk_100B0A60  size=218  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::Unk_100B0A60(void)

{
  int iVar1;
  __time32_t _Var2;
  undefined4 uVar3;
  int in_ECX;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  iVar1 = GetAimEntity(&local_c);
  if (iVar1 != 0) {
    if (*(int *)(in_ECX + 0x2f9) == 0) {
      _Var2 = FID_conflict___time32((__time32_t *)0x0);
      FUN_100cb8a9(_Var2);
      uVar3 = CGame::NewObject(0xbf9,0,0,0,0,0,0,0x43480000,0,0);
      *(undefined4 *)(in_ECX + 0x2f9) = uVar3;
      CEntity::SetUsesCollision(0);
      (**(code **)(**(int **)(in_ECX + 0x2f9) + 4))();
    }
    CEntity::Teleport(local_c,local_8,local_4);
    return;
  }
  if (*(undefined4 **)(in_ECX + 0x2f9) != (undefined4 *)0x0) {
    (**(code **)**(undefined4 **)(in_ECX + 0x2f9))(1);
    *(undefined4 *)(in_ECX + 0x2f9) = 0;
  }
  return;
}

/* ---- 100b0b40 CPlayerPed::ScalarDelete  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerPed::ScalarDelete(byte param_1)

{
  void *in_ECX;
  
  Destruct();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 100b0b60 rw::Unk_100B0B60  size=23  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 rw::Unk_100B0B60(undefined4 param_1,undefined4 param_2)

{
  (**(code **)(_DAT_00c97b24 + 0x20))(param_1);
  return param_2;
}

/* ---- 100b0b80 rw::Unk_100B0B80  size=32  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined8 rw::Unk_100B0B80(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = (*(code *)0x7498e0)(param_1,0);
  return CONCAT44(param_1,uVar1);
}

/* ---- 100b0ba0 rw::Unk_100B0BA0  size=20  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 rw::Unk_100B0BA0(char *param_1)

{
  if ((param_1 != (char *)0x0) && (*param_1 == '\x01')) {
    return *(undefined4 *)(param_1 + 0x48);
  }
  return 0;
}

/* ---- 100b0bc0 rw::Unk_100B0BC0  size=20  callers=0  [reversed] ----
 */
/* samp-re: reversed */

char * rw::Unk_100B0BC0(char *param_1)

{
  if ((param_1 != (char *)0x0) && (*param_1 == '\x01')) {
    return param_1 + 0x7c;
  }
  return (char *)0x0;
}

/* ---- 100b0be0 rw::Unk_100B0BE0  size=22  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void rw::Unk_100B0BE0(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = game::GetModelInfo(param_1);
  if (iVar1 != 0) {
    *(undefined4 *)(iVar1 + 0x14) = 0;
  }
  return;
}

/* ---- 100b0c00 rw::Unk_100B0C00  size=47  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 rw::Unk_100B0C00(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  uVar1 = (*(code *)0x749b70)(param_1,param_2,param_3,0x749b70,0);
  return uVar1;
}

/* ---- 100b0c30 rw::ClumpForAllAtomics  size=54  callers=5  [reversed] ----
 */
/* samp-re: reversed */

undefined4 rw::ClumpForAllAtomics(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  uVar1 = (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7f1200))(param_1,param_2,param_3);
  return uVar1;
}

/* ---- 100b0c70 rw::Unk_100B0C70  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 rw::Unk_100B0C70(undefined4 param_1)

{
  (*(code *)0x74c800)();
  return param_1;
}

/* ---- 100b0c80 rw::Unk_100B0C80  size=22  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 rw::Unk_100B0C80(undefined4 param_1)

{
  (*(code *)0x74c7d0)(param_1);
  return 0xfff;
}

/* ---- 100b0ca0 rw::RasterToD3DTexture  size=50  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 rw::RasterToD3DTexture(int param_1)

{
  if (param_1 != 0) {
    return *(undefined4 *)(param_1 + 0x34);
  }
  return 0;
}

/* ---- 100b0ce0 rw::Unk_100B0CE0  size=72  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void rw::Unk_100B0CE0(int param_1)

{
  int *piVar1;
  int unaff_retaddr;
  
  if ((param_1 != 0) && (piVar1 = *(int **)(param_1 + 0x34), piVar1 != (int *)0x0)) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *(int *)(unaff_retaddr + 0x34) = param_1;
  }
  return;
}

/* ---- 100b0d30 rw::DumpAtomicMaterials  size=148  callers=0  [reversed] ----
 */
/* samp-re: reversed */

char * rw::DumpAtomicMaterials(char *param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  if ((*param_1 == '\x01') && (*(int *)(param_1 + 0x18) != 0)) {
    iVar1 = *(int *)(*(int *)(param_1 + 0x18) + 0x24);
    if (g_pChat != 0) {
      CChat::AddInfoMessage(g_pChat,"NumMaterials = %d",iVar1);
    }
    iVar5 = 0;
    iVar4 = g_pChat;
    if (0 < iVar1) {
      do {
        piVar2 = *(int **)(*(int *)(*(int *)(param_1 + 0x18) + 0x20) + iVar5 * 4);
        if (piVar2 != (int *)0x0) {
          iVar3 = *piVar2;
          if (iVar3 == 0) {
            if (iVar4 != 0) {
              CChat::AddInfoMessage(iVar4,"Material Index: %d Texture: NULL",iVar5);
              iVar4 = g_pChat;
            }
          }
          else if (iVar4 != 0) {
            CChat::AddInfoMessage(iVar4,"Material Index: %d TextureName: %s",iVar5,iVar3 + 0x10);
            iVar4 = g_pChat;
          }
        }
        iVar5 = iVar5 + 1;
      } while (iVar5 < iVar1);
    }
    return param_1;
  }
  return param_1;
}

/* ---- 100b0dd0 rw::DumpEntityMaterials  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void rw::DumpEntityMaterials(int param_1)

{
  if (*(int *)(param_1 + 4) != 0) {
    ClumpForAllAtomics(*(int *)(param_1 + 4),DumpAtomicMaterials,0);
  }
  return;
}

/* ---- 100b0df0 rw::AtomicOrNull  size=18  callers=0  [reversed] ----
 */
/* samp-re: reversed */

uint rw::AtomicOrNull(char *param_1)

{
  return (uint)param_1 & (*param_1 != '\x01') - 1;
}

/* ---- 100b0e10 rw::Unk_100B0E10  size=33  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void rw::Unk_100B0E10(int param_1)

{
  if (*(int *)(param_1 + 4) == 0) {
    return;
  }
  ClumpForAllAtomics(*(int *)(param_1 + 4),AtomicOrNull,0);
  return;
}

/* ---- 100b0e40 rw::RasterCreate  size=65  callers=6  [reversed] ----
 */
/* samp-re: reversed */

undefined8
rw::RasterCreate(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  code *pcVar1;
  undefined4 uVar2;
  
  pcVar1 = (code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7fb230);
  uVar2 = (*pcVar1)(param_1,param_2,param_3,param_4,pcVar1,0);
  return CONCAT44(param_4,uVar2);
}

/* ---- 100b0e90 rw::TextureCreate  size=53  callers=6  [reversed] ----
 */
/* samp-re: reversed */

undefined8 rw::TextureCreate(undefined4 param_1)

{
  code *pcVar1;
  undefined4 uVar2;
  
  pcVar1 = (code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7f37c0);
  uVar2 = (*pcVar1)(param_1,pcVar1,0);
  return CONCAT44(param_1,uVar2);
}

/* ---- 100b0ed0 rw::TextureDestroy  size=38  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void rw::TextureDestroy(undefined4 param_1)

{
  (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7f3820))(param_1);
  return;
}

/* ---- 100b0f00 rw::Unk_100B0F00  size=49  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 rw::Unk_100B0F00(void)

{
  code *pcVar1;
  undefined4 uVar2;
  
  pcVar1 = (code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7f0410);
  uVar2 = (*pcVar1)(pcVar1,0);
  return uVar2;
}

/* ---- 100b0f40 rw::Unk_100B0F40  size=38  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void rw::Unk_100B0F40(undefined4 param_1)

{
  (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7f05a0))(param_1);
  return;
}

/* ---- 100b0f70 rw::Unk_100B0F70  size=38  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void rw::Unk_100B0F70(undefined4 param_1)

{
  (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x50) + 0x749dc0))(param_1);
  return;
}

/* ---- 100b0fa0 rw::Unk_100B0FA0  size=49  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 rw::Unk_100B0FA0(void)

{
  code *pcVar1;
  undefined4 uVar2;
  
  pcVar1 = (code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7ee4f0);
  uVar2 = (*pcVar1)(pcVar1,0);
  return uVar2;
}

/* ---- 100b0fe0 rw::RasterDestroy  size=38  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void rw::RasterDestroy(undefined4 param_1)

{
  (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7fb020))(param_1);
  return;
}

/* ---- 100b1010 rw::Unk_100B1010  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void rw::Unk_100B1010(undefined4 param_1)

{
  (*(code *)0x705b60)(param_1);
  return;
}

/* ---- 100b1020 rw::Unk_100B1020  size=56  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void rw::Unk_100B1020(undefined4 param_1)

{
  if (_DAT_00c17038 != 0) {
    (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x50) + 0x750f20))(_DAT_00c17038,param_1);
  }
  return;
}

/* ---- 100b1060 rw::Unk_100B1060  size=46  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void rw::Unk_100B1060(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7ee340))(param_1,param_2,param_3);
  return;
}

/* ---- 100b1090 rw::Unk_100B1090  size=38  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void rw::Unk_100B1090(undefined4 param_1)

{
  (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7ee190))(param_1);
  return;
}

/* ---- 100b10c0 rw::Unk_100B10C0  size=38  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void rw::Unk_100B10C0(undefined4 param_1)

{
  (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7ee180))(param_1);
  return;
}

/* ---- 100b10f0 rw::Unk_100B10F0  size=42  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void rw::Unk_100B10F0(undefined4 param_1,undefined4 param_2)

{
  (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x804ef0))(param_1,param_2);
  return;
}

/* ---- 100b1120 rw::Unk_100B1120  size=21  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void rw::Unk_100B1120(int param_1,undefined4 param_2,undefined4 param_3)

{
  *(undefined4 *)(param_1 + 0x60) = param_2;
  *(undefined4 *)(param_1 + 100) = param_3;
  return;
}

/* ---- 100b1140 rw::Unk_100B1140  size=38  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void rw::Unk_100B1140(undefined4 param_1)

{
  (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x50) + 0x749b20))(param_1);
  return;
}

/* ---- 100b1170 rw::Unk_100B1170  size=35  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void rw::Unk_100B1170(undefined4 param_1)

{
  if (_DAT_00c17038 != 0) {
    (*(code *)0x751300)(_DAT_00c17038,param_1);
  }
  return;
}

/* ---- 100b11a0 rw::Unk_100B11A0  size=35  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void rw::Unk_100B11A0(undefined4 param_1)

{
  if (_DAT_00c17038 != 0) {
    (*(code *)0x751460)(_DAT_00c17038,param_1);
  }
  return;
}

/* ---- 100b11d0 rw::Unk_100B11D0  size=31  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void rw::Unk_100B11D0(void)

{
  if (_DAT_00c17038 != 0) {
    (*(code *)0x74f570)(_DAT_00c17038);
  }
  return;
}

/* ---- 100b11f0 rw::Unk_100B11F0  size=75  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void rw::Unk_100B11F0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 local_c;
  undefined4 local_8;
  
  if (DAT_1026e870 == 1) {
    local_c = (code *)0x7ee2a0;
    local_8 = (code *)0x7ee1d0;
  }
  else {
    local_c = (code *)0x7ee2e0;
    local_8 = (code *)0x7ee210;
  }
  (*local_c)(param_1,param_2);
  (*local_8)(param_1,param_3);
  return;
}

/* ---- 100b1240 rw::Unk_100B1240  size=42  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void rw::Unk_100B1240(undefined4 param_1,undefined4 param_2)

{
  (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7ee410))(param_1,param_2);
  return;
}

/* ---- 100b1270 rw::Unk_100B1270  size=53  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined8 rw::Unk_100B1270(undefined4 param_1)

{
  code *pcVar1;
  undefined4 uVar2;
  
  pcVar1 = (code *)((-(uint)(DAT_1026e870 != 1) & 0x50) + 0x752110);
  uVar2 = (*pcVar1)(param_1,pcVar1,0);
  return CONCAT44(param_1,uVar2);
}

/* ---- 100b12b0 rw::Unk_100B12B0  size=47  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void rw::Unk_100B12B0(undefined4 param_1,undefined4 param_2)

{
  (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x50) + 0x74a4f0))(param_1,param_2);
  return;
}

/* ---- 100b12e0 rw::Unk_100B12E0  size=42  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void rw::Unk_100B12E0(undefined4 param_1,undefined4 param_2)

{
  (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x50) + 0x751a90))(param_1,param_2);
  return;
}

/* ---- 100b1310 rw::Unk_100B1310  size=28  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void rw::Unk_100B1310(undefined4 param_1,undefined4 param_2)

{
  (*(code *)0x751a70)(param_1,param_2);
  return;
}

/* ---- 100b1330 rw::Unk_100B1330  size=56  callers=5  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void rw::Unk_100B1330(undefined4 param_1)

{
  if (_DAT_00c17038 != 0) {
    (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x50) + 0x751910))(_DAT_00c17038,param_1);
  }
  return;
}

/* ---- 100b1370 rw::Unk_100B1370  size=56  callers=5  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void rw::Unk_100B1370(undefined4 param_1)

{
  if (_DAT_00c17038 != 0) {
    (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x50) + 0x751960))(_DAT_00c17038,param_1);
  }
  return;
}

/* ---- 100b13b0 rw::Unk_100B13B0  size=16  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void rw::Unk_100B13B0(undefined4 param_1)

{
  (*(code *)0x7328c0)(param_1);
  return;
}

/* ---- 100b13c0 rw::Unk_100B13C0  size=45  callers=0  [reversed] ----
 */
/* samp-re: reversed */

longlong rw::Unk_100B13C0(int param_1)

{
  undefined4 uVar1;
  uint in_EDX;
  
  if (param_1 == 0) {
    return (ulonglong)in_EDX << 0x20;
  }
  uVar1 = (*(code *)0x749f70)(param_1,0);
  return CONCAT44(param_1,uVar1);
}

/* ---- 100b13f0 rw::Unk_100B13F0  size=53  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 rw::Unk_100B13F0(undefined4 param_1)

{
  code *pcVar1;
  undefined4 uVar2;
  
  pcVar1 = (code *)((-(uint)(DAT_1026e870 != 1) & 0x50) + 0x74a310);
  uVar2 = (*pcVar1)(param_1,pcVar1,0);
  return uVar2;
}

/* ---- 100b1430 rw::Unk_100B1430  size=42  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void rw::Unk_100B1430(undefined4 param_1,undefined4 param_2)

{
  (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7ee3a0))(param_1,param_2);
  return;
}

/* ---- 100b1460 rw::Unk_100B1460  size=46  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void rw::Unk_100B1460(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7f0e30))(param_1,param_2,param_3);
  return;
}

/* ---- 100b1490 rw::Unk_100B1490  size=67  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void rw::Unk_100B1490(undefined4 param_1,int param_2,undefined4 param_3)

{
  (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7f1010))
            (param_1,&DAT_1011736c + param_2 * 0xc,param_3,1);
  return;
}

/* ---- 100b14e0 rw::Unk_100B14E0  size=13  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 rw::Unk_100B14E0(int param_1)

{
  if (param_1 == 0) {
    return 0;
  }
  return *(undefined4 *)(param_1 + 4);
}

/* ---- 100b14f0 rw::UpdateHierarchyMatrices  size=25  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void rw::UpdateHierarchyMatrices(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = (*(code *)0x734a40)(param_1);
  (*(code *)0x7c51d0)(uVar1);
  return;
}

/* ---- 100b1510 rw::Unk_100B1510  size=24  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void rw::Unk_100B1510(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  (*(code *)0x4d34f0)(param_1,param_2,param_3);
  return;
}

/* ---- 100b1530 rw::StreamOpen  size=61  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 rw::StreamOpen(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  code *pcVar1;
  undefined4 uVar2;
  
  pcVar1 = (code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7ecef0);
  uVar2 = (*pcVar1)(param_1,param_2,param_3,pcVar1,0);
  return uVar2;
}

/* ---- 100b1570 rw::StreamClose  size=57  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 rw::StreamClose(undefined4 param_1,undefined4 param_2)

{
  code *pcVar1;
  undefined4 uVar2;
  
  pcVar1 = (code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7ece20);
  uVar2 = (*pcVar1)(param_1,param_2,pcVar1,0);
  return uVar2;
}

/* ---- 100b15b0 rw::StreamRead  size=61  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 rw::StreamRead(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  code *pcVar1;
  undefined4 uVar2;
  
  pcVar1 = (code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7ec9d0);
  uVar2 = (*pcVar1)(param_1,param_2,param_3,pcVar1,0);
  return uVar2;
}

/* ---- 100b15f0 rw::StreamFindChunk  size=65  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4
rw::StreamFindChunk(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  code *pcVar1;
  undefined4 uVar2;
  
  pcVar1 = (code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7ed2d0);
  uVar2 = (*pcVar1)(param_1,param_2,param_3,param_4,pcVar1,0);
  return uVar2;
}

/* ---- 100b1640 rw::ClumpStreamRead  size=53  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 rw::ClumpStreamRead(undefined4 param_1)

{
  code *pcVar1;
  undefined4 uVar2;
  
  pcVar1 = (code *)((-(uint)(DAT_1026e870 != 1) & 0x50) + 0x74b420);
  uVar2 = (*pcVar1)(param_1,pcVar1,0);
  return uVar2;
}

/* ---- 100b1680 rw::LoadClumpFromMemory  size=137  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 rw::LoadClumpFromMemory(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar1 = StreamOpen(2,1,param_1);
  if (iVar1 != 0) {
    game::UnprotectMemory(&DAT_0041b1d0,1);
    DAT_0041b1d0 = 0xc3;
    DAT_1015156c = 1;
    iVar2 = StreamFindChunk(iVar1,0x10,0,0);
    if (iVar2 != 0) {
      uVar3 = ClumpStreamRead(iVar1);
      StreamClose(iVar1,0);
      DAT_0041b1d0 = 100;
      DAT_1015156c = 0;
      return uVar3;
    }
    StreamClose(iVar1,0);
    DAT_0041b1d0 = 100;
    DAT_1015156c = 0;
  }
  return 0;
}

/* ---- 100b1710 rw::Unk_100B1710  size=32  callers=1  [reversed] ----
 */
/* samp-re: reversed */

ulonglong rw::Unk_100B1710(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  uVar1 = (*(code *)0x5371f0)(param_1);
  return CONCAT44(param_2,uVar1) & 0xffffffff000000ff;
}

/* ---- 100b1730 rw::LoadAtomicFromMemory  size=127  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 rw::LoadAtomicFromMemory(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = StreamOpen(2,1,param_1);
  if (iVar1 == 0) {
    return 0;
  }
  game::UnprotectMemory(&DAT_0041b1d0,1);
  DAT_0041b1d0 = 0xc3;
  DAT_1015156c = 1;
  iVar2 = Unk_100B1710(iVar1,param_2);
  if (iVar2 == 0) {
    DAT_0041b1d0 = 100;
    DAT_1015156c = 0;
    return 0;
  }
  StreamClose(iVar1,0);
  game::SetModelRefCount(param_2,0);
  DAT_0041b1d0 = 100;
  DAT_1015156c = 0;
  return 1;
}

/* ---- 100b17b0 rw::Unk_100B17B0  size=82  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 rw::Unk_100B17B0(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = game::GetModelInfo(param_1);
  if (iVar1 == 0) {
    return 0;
  }
  uVar2 = game::GetModelTxd(param_1);
  (*(code *)0x4c4d50)();
  iVar1 = game::TxdGetNumRefs(uVar2);
  if (iVar1 == 0) {
    game::TxdUnk_100B3120(uVar2);
    game::TxdUnk_100B3140(uVar2);
  }
  return 1;
}

/* ---- 100b1810 rw::Unk_100B1810  size=53  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 rw::Unk_100B1810(undefined4 param_1)

{
  code *pcVar1;
  undefined4 uVar2;
  
  pcVar1 = (code *)((-(uint)(DAT_1026e870 != 1) & 0x60) + 0x734820);
  uVar2 = (*pcVar1)(param_1,pcVar1,0);
  return uVar2;
}

/* ---- 100b1850 rw::Unk_100B1850  size=53  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 rw::Unk_100B1850(undefined4 param_1)

{
  code *pcVar1;
  undefined4 uVar2;
  
  pcVar1 = (code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7c7550);
  uVar2 = (*pcVar1)(param_1,pcVar1,0);
  return uVar2;
}

/* ---- 100b1890 rw::Unk_100B1890  size=25  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 rw::Unk_100B1890(undefined4 param_1)

{
  code *pcVar1;
  undefined4 uVar2;
  int iVar3;
  
  iVar3 = Unk_100B1810(param_1);
  pcVar1 = (code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7c7550);
  uVar2 = (*pcVar1)(*(undefined4 *)(iVar3 + 0x18),pcVar1,0);
  return uVar2;
}

/* ---- 100b18b0 rw::Unk_100B18B0  size=39  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 rw::Unk_100B18B0(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = (*(code *)0x734b10)(param_1,0x734b10,0);
  return uVar1;
}

/* ---- 100b18e0 rw::Unk_100B18E0  size=32  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined8 rw::Unk_100B18E0(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = (*(code *)0x4d60e0)(param_1,0);
  return CONCAT44(param_1,uVar1);
}

/* ---- 100b1900 rw::Unk_100B1900  size=3  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 rw::Unk_100B1900(void)

{
  return 0;
}

/* ---- 100b1910 rw::Unk_100B1910  size=89  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined8 rw::Unk_100B1910(undefined4 param_1)

{
  undefined4 uVar1;
  code *pcVar2;
  undefined4 uVar3;
  
  pcVar2 = (code *)((-(uint)(DAT_1026e870 != 1) & 0x50) + 0x74bdd0);
  _DAT_00c97b20 = 0;
  uVar3 = 0x41b1b0;
  uVar1 = (*pcVar2)(0,param_1,0x41b1a0,0x41b1c0,0x41b1b0,pcVar2,0);
  _DAT_00c97b20 = 1;
  return CONCAT44(uVar3,uVar1);
}

/* ---- 100b1970 rw::Unk_100B1970  size=84  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined8 rw::Unk_100B1970(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  code *pcVar2;
  undefined4 uVar3;
  
  pcVar2 = (code *)((-(uint)(DAT_1026e870 != 1) & 0x50) + 0x74be70);
  _DAT_00c97b20 = 0;
  uVar3 = 0x41b300;
  uVar1 = (*pcVar2)(param_1,param_2,0x41b2f0,0x41b300,pcVar2,0);
  _DAT_00c97b20 = 1;
  return CONCAT44(uVar3,uVar1);
}

/* ---- 100b19d0 rw::Unk_100B19D0  size=37  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void rw::Unk_100B19D0(void)

{
  (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7f3560))(1);
  return;
}

/* ---- 100b1a00 rw::Unk_100B1A00  size=53  callers=0  [reversed] ----
 */
/* samp-re: reversed */

int rw::Unk_100B1A00(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = Unk_100B0B80(param_1);
  if ((iVar1 != 0) && (param_2 <= iVar1)) {
    return *(int *)(param_1 + 8) + -0x40;
  }
  return 0;
}

/* ---- 100b1a40 rw::Unk_100B1A40  size=53  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 rw::Unk_100B1A40(void)

{
  DAT_1026b2b0 = 1;
  *(undefined **)(DAT_1026b2a8 + 0x14) = &DAT_1026b1a8;
  (*DAT_101173a0)();
  DAT_1026b2b0 = 0;
  return *(undefined4 *)(DAT_1026b2a8 + 0xc5);
}

/* ---- 100b1a80 game::ScriptCommand  size=488  callers=124  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 game::ScriptCommand(ushort *param_1)

{
  double dVar1;
  undefined4 *puVar2;
  void *pvVar3;
  int iVar4;
  undefined4 uVar5;
  char cVar6;
  byte bVar7;
  int iVar8;
  char *pcVar9;
  uint uVar10;
  undefined4 *puVar11;
  char *pcVar12;
  ushort uVar13;
  ushort uVar14;
  ushort *local_24;
  void *local_14;
  undefined1 *puStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  pvVar3 = ExceptionList;
  puStack_c = &DAT_100ed2d8;
  puStack_10 = &LAB_100c7d04;
  local_14 = ExceptionList;
  local_24 = param_1 + 1;
  _DAT_1026b1a8 = *param_1;
  iVar4 = 2;
  uVar14 = 0;
  uVar13 = 0;
  iVar8 = 0x3c;
  ExceptionList = &local_14;
  do {
    *(undefined4 *)(iVar8 + DAT_1026b2a8) = 0;
    iVar8 = iVar8 + 4;
  } while (iVar8 < 0x84);
  DAT_1026b2ac = (uint)*param_1;
  cVar6 = (char)*local_24;
  if (cVar6 != '\0') {
    puVar11 = &param_1;
    do {
      switch(cVar6) {
      case 'f':
        register0x00000010 = (BADSPACEBASE *)((int)register0x00000010 + 8);
        puVar11 = puVar11 + 2;
        dVar1 = *(double *)register0x00000010;
        (&DAT_1026b1a8)[iVar4] = 6;
        *(float *)(iVar4 + 0x1026b1a9) = (float)dVar1;
        iVar4 = iVar4 + 5;
        break;
      default:
        ExceptionList = pvVar3;
        return 0;
      case 'i':
        register0x00000010 = (BADSPACEBASE *)((int)register0x00000010 + 4);
        puVar11 = puVar11 + 1;
        uVar5 = *puVar11;
        (&DAT_1026b1a8)[iVar4] = 1;
        *(undefined4 *)(iVar4 + 0x1026b1a9) = uVar5;
        iVar4 = iVar4 + 5;
        break;
      case 's':
        register0x00000010 = (BADSPACEBASE *)((int)register0x00000010 + 4);
        puVar11 = puVar11 + 1;
        pcVar12 = (char *)*puVar11;
        pcVar9 = pcVar12;
        do {
          cVar6 = *pcVar9;
          pcVar9 = pcVar9 + 1;
        } while (cVar6 != '\0');
        bVar7 = (char)pcVar9 - ((char)pcVar12 + '\x01');
        (&DAT_1026b1a8)[iVar4] = 0xe;
        *(byte *)(iVar4 + 0x1026b1a9) = bVar7;
        pcVar9 = &DAT_1026b1aa + iVar4;
        for (uVar10 = (uint)(bVar7 >> 2); uVar10 != 0; uVar10 = uVar10 - 1) {
          *(undefined4 *)pcVar9 = *(undefined4 *)pcVar12;
          pcVar12 = pcVar12 + 4;
          pcVar9 = pcVar9 + 4;
        }
        for (uVar10 = bVar7 & 3; uVar10 != 0; uVar10 = uVar10 - 1) {
          *pcVar9 = *pcVar12;
          pcVar12 = pcVar12 + 1;
          pcVar9 = pcVar9 + 1;
        }
        iVar4 = iVar4 + 2 + (uint)bVar7;
        uVar14 = uVar13;
        break;
      case 'v':
        register0x00000010 = (BADSPACEBASE *)((int)register0x00000010 + 4);
        puVar11 = puVar11 + 1;
        puVar2 = (undefined4 *)*puVar11;
        (&DAT_1026b1a8)[iVar4] = 3;
        (&DAT_1026b160)[uVar14] = puVar2;
        *(undefined4 *)(DAT_1026b2a8 + 0x3c + (uint)uVar14 * 4) = *puVar2;
        *(ushort *)(iVar4 + 0x1026b1a9) = uVar13;
        iVar4 = iVar4 + 3;
        uVar13 = uVar13 + 1;
        uVar14 = uVar13;
        break;
      case 'z':
        (&DAT_1026b1a8)[iVar4] = 0;
        iVar4 = iVar4 + 1;
      }
      local_24 = (ushort *)((int)local_24 + 1);
      cVar6 = *(char *)local_24;
    } while (cVar6 != '\0');
  }
  local_8 = 0;
  uVar5 = rw::Unk_100B1A40();
  if (uVar14 != 0) {
    for (iVar4 = 0; iVar4 < (int)(uint)uVar14; iVar4 = iVar4 + 1) {
      *(undefined4 *)(&DAT_1026b160)[iVar4] = *(undefined4 *)(DAT_1026b2a8 + 0x3c + iVar4 * 4);
    }
  }
  ExceptionList = local_14;
  return uVar5;
}

/* ---- 100b1cc0 game::InitScriptThread  size=33  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::InitScriptThread(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  DAT_1026b2a8 = crt::New(0xe0);
  puVar2 = DAT_1026b2a8;
  for (iVar1 = 0x38; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  return;
}

/* ---- 100b1cf0 CSampTask::Construct  size=17  callers=6  [reversed] ----
 */
/* samp-re: reversed */

void CSampTask::Construct(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = &PTR_ScalarDelete_100ed2e4;
  in_ECX[3] = 0;
  in_ECX[2] = 0;
  return;
}

/* ---- 100b1d10 CSampTask::Destruct  size=7  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CSampTask::Destruct(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = &PTR_ScalarDelete_100ed2e4;
  return;
}

/* ---- 100b1d20 CSampTask::CreateTask  size=43  callers=6  [reversed] ----
 */
/* samp-re: reversed */

void CSampTask::CreateTask(undefined4 param_1)

{
  undefined4 uVar1;
  int in_ECX;
  
  uVar1 = (*(code *)0x61a5a0)(param_1);
  *(undefined4 *)(in_ECX + 4) = 1;
  *(undefined4 *)(in_ECX + 0xc) = uVar1;
  return;
}

/* ---- 100b1d50 CSampTask::AttachTask  size=17  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CSampTask::AttachTask(undefined4 param_1)

{
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 4) = 0;
  *(undefined4 *)(in_ECX + 0xc) = param_1;
  return;
}

/* ---- 100b1d70 CSampTask::DestroyTask  size=89  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CSampTask::DestroyTask(void)

{
  undefined4 *puVar1;
  int iVar2;
  int *in_ECX;
  
  iVar2 = (**(code **)(*in_ECX + 0x14))();
  if (iVar2 == 0) {
    puVar1 = (undefined4 *)in_ECX[3];
    if (in_ECX[1] != 0) {
      (**(code **)*puVar1)(0,puVar1);
      in_ECX[3] = 0;
      in_ECX[2] = 0;
      return;
    }
    (**(code **)*puVar1)(1,puVar1);
    in_ECX[3] = 0;
    in_ECX[2] = 0;
  }
  return;
}

/* ---- 100b1dd0 CSampTask::ApplyToPed  size=81  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CSampTask::ApplyToPed(int param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int in_ECX;
  
  *(int *)(in_ECX + 8) = param_1;
  uVar1 = *(undefined4 *)(*(int *)(param_1 + 0x2a4) + 0x47c);
  uVar2 = *(undefined4 *)(in_ECX + 0xc);
  *DAT_10113960 = *(undefined1 *)(param_1 + 0x2b0);
  (*(code *)0x681af0)(uVar2,3,0,uVar2,uVar1);
  *DAT_10113960 = 0;
  return;
}

/* ---- 100b1e30 CSampTask::GetTaskType  size=32  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CSampTask::GetTaskType(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  uVar1 = (**(code **)(**(int **)(in_ECX + 0xc) + 0x10))();
  return uVar1;
}

/* ---- 100b1e50 CSampTask::IsTaskNone  size=29  callers=0  [reversed] ----
 */
/* samp-re: reversed */

bool CSampTask::IsTaskNone(void)

{
  int in_ECX;
  
  if (*(int **)(in_ECX + 0xc) == (int *)0x0) {
    return true;
  }
  return **(int **)(in_ECX + 0xc) == 0x86d48c;
}

/* ---- 100b1e70 CSampTask::IsSimpleTask  size=35  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined1 CSampTask::IsSimpleTask(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  uVar1 = (**(code **)(**(int **)(in_ECX + 0xc) + 0xc))();
  return uVar1;
}

/* ---- 100b1ea0 CSampTask::ConstructKill  size=68  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CSampTask::ConstructKill(void)

{
  undefined4 *in_ECX;
  
  Construct();
  *in_ECX = &PTR_ScalarDeleteKill_100ed300;
  in_ECX[2] = 0;
  CreateTask(0x70);
  (*(code *)0x67b4e0)(0,0x41200000,0,0);
  return;
}

/* ---- 100b1ef0 CSampTask::ConstructKillFrom  size=37  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CSampTask::ConstructKillFrom(undefined4 param_1)

{
  undefined4 *extraout_EDX;
  undefined4 extraout_EDX_00;
  
  Construct();
  *extraout_EDX = &PTR_ScalarDeleteKill_100ed300;
  extraout_EDX[2] = 0;
  AttachTask(param_1);
  return extraout_EDX_00;
}

/* ---- 100b1f20 CSampTask::DestructKill  size=93  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CSampTask::DestructKill(void)

{
  undefined4 *in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e47e8;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  *in_ECX = &PTR_ScalarDeleteKill_100ed300;
  local_4 = 0;
  if (in_ECX[2] != 0) {
    *(undefined4 *)(*(int *)(*(int *)(in_ECX[2] + 0x2a4) + 0x47c) + 0x10) = 0;
  }
  DestroyTask();
  Destruct();
  ExceptionList = local_c;
  return;
}

/* ---- 100b1f80 CSampTask::ConstructB  size=67  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CSampTask::ConstructB(undefined4 param_1,undefined4 param_2)

{
  undefined4 *in_ECX;
  
  Construct();
  *in_ECX = &PTR_ScalarDelete_100B2180_100ed31c;
  in_ECX[2] = 0;
  CreateTask(0x18);
  (*(code *)0x6786c0)(param_1,0,param_2);
  return;
}

/* ---- 100b1fd0 CSampTask::ConstructC  size=59  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CSampTask::ConstructC(void)

{
  undefined4 *in_ECX;
  undefined4 extraout_ECX;
  
  Construct();
  *in_ECX = &PTR_ScalarDelete_100B21B0_100ed338;
  in_ECX[2] = 0;
  CreateTask(0xc);
  (*(code *)0x634ef0)(extraout_ECX);
  return;
}

/* ---- 100b2010 CSampTask::ConstructD  size=74  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CSampTask::ConstructD
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
               undefined4 param_5)

{
  undefined4 *in_ECX;
  
  Construct();
  *in_ECX = &PTR_ScalarDelete_100B21E0_100ed354;
  in_ECX[2] = 0;
  CreateTask(0x30);
  (*(code *)0x667cd0)(param_1,param_2,param_3,param_4,param_5);
  return;
}

/* ---- 100b2060 CSampTask::ConstructE  size=74  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CSampTask::ConstructE
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
               undefined4 param_5)

{
  undefined4 *in_ECX;
  
  Construct();
  *in_ECX = &PTR_ScalarDelete_100B2210_100ed370;
  in_ECX[2] = 0;
  CreateTask(0x5c);
  (*(code *)0x621190)(param_5,param_4,param_2,param_3,param_1);
  return;
}

/* ---- 100b20b0 CSampTask::ScalarDelete  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CSampTask::ScalarDelete(byte param_1)

{
  void *in_ECX;
  
  Destruct();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 100b20d0 CSampTask::ConstructSized  size=33  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CSampTask::ConstructSized(undefined4 param_1)

{
  undefined4 *in_ECX;
  
  in_ECX[3] = 0;
  in_ECX[2] = 0;
  *in_ECX = &PTR_ScalarDelete_100ed2e4;
  CreateTask(param_1);
  return;
}

/* ---- 100b2100 CSampTask::ConstructFrom  size=29  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CSampTask::ConstructFrom(undefined4 param_1)

{
  undefined4 *in_ECX;
  undefined4 extraout_ECX;
  
  in_ECX[3] = 0;
  in_ECX[2] = 0;
  *in_ECX = &PTR_ScalarDelete_100ed2e4;
  AttachTask(param_1);
  return extraout_ECX;
}

/* ---- 100b2120 CSampTask::Clone  size=58  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CSampTask::Clone(void)

{
  undefined4 uVar1;
  void *pvVar2;
  int in_ECX;
  
  uVar1 = (**(code **)(**(int **)(in_ECX + 0xc) + 4))();
  pvVar2 = crt::New(0x10);
  if (pvVar2 != (void *)0x0) {
    uVar1 = ConstructFrom(uVar1);
    return uVar1;
  }
  return 0;
}

/* ---- 100b2160 CSampTask::ScalarDeleteKill  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CSampTask::ScalarDeleteKill(byte param_1)

{
  void *in_ECX;
  
  DestructKill();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 100b2180 CSampTask::ScalarDelete_100B2180  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CSampTask::ScalarDelete_100B2180(byte param_1)

{
  void *in_ECX;
  
  Destruct_100B21A0();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 100b21b0 CSampTask::ScalarDelete_100B21B0  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CSampTask::ScalarDelete_100B21B0(byte param_1)

{
  void *in_ECX;
  
  Destruct_100B21D0();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 100b21e0 CSampTask::ScalarDelete_100B21E0  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CSampTask::ScalarDelete_100B21E0(byte param_1)

{
  void *in_ECX;
  
  Destruct_100B2200();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 100b2210 CSampTask::ScalarDelete_100B2210  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CSampTask::ScalarDelete_100B2210(byte param_1)

{
  void *in_ECX;
  
  Destruct_100B2230();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 100b2240 game::Unk_100B2240  size=7  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

float10 game::Unk_100B2240(void)

{
  return (float10)_DAT_00859524;
}

/* ---- 100b2250 game::Unk_100B2250  size=7  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

float10 game::Unk_100B2250(void)

{
  return (float10)_DAT_00859520;
}

/* ---- 100b2260 game::InitTextDrawFonts  size=34  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::InitTextDrawFonts(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = &DAT_1026b5d8;
  for (iVar1 = 200; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = &DAT_1026b2b8;
  for (iVar1 = 200; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  return 1;
}

/* ---- 100b2290 game::AllocTextDrawSlot  size=37  callers=3  [reversed] ----
 */
/* samp-re: reversed */

int game::AllocTextDrawSlot(void)

{
  int iVar1;
  
  iVar1 = 0;
  do {
    if ((&DAT_1026b5d8)[iVar1] == 0) {
      (&DAT_1026b5d8)[iVar1] = 1;
      return iVar1;
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 != 200);
  return -1;
}

/* ---- 100b22c0 game::FreeTextDrawSlot  size=57  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void game::FreeTextDrawSlot(int param_1)

{
  int iVar1;
  
  if ((-1 < param_1) && (param_1 < 200)) {
    (&DAT_1026b5d8)[param_1] = 0;
    iVar1 = (&DAT_1026b2b8)[param_1];
    if (iVar1 != 0) {
      TextureDestroy(iVar1);
    }
    (&DAT_1026b2b8)[param_1] = 0;
  }
  return;
}

/* ---- 100b2300 game::TextureLoadTxd  size=194  callers=2  [reversed] ----
 * strings: 'models\\txd'; '%s\\%s.txd'
 */
/* samp-re: reversed */

undefined4 game::TextureLoadTxd(undefined4 param_1,undefined4 param_2,char param_3)

{
  int iVar1;
  undefined4 uVar2;
  char local_c8 [4];
  undefined4 local_c4;
  undefined2 local_c0;
  undefined1 local_be;
  char local_84 [132];
  
  if (param_3 == '\0') {
    builtin_strncpy(local_c8,"mode",4);
    local_c4._0_1_ = 'l';
    local_c4._1_1_ = 's';
    local_c4._2_1_ = '\\';
    local_c4._3_1_ = 't';
    local_c0 = 0x6478;
    local_be = 0;
  }
  else {
    builtin_strncpy(local_c8,"SAMP",4);
    local_c4._0_1_ = '\\';
    local_c4._1_1_ = '\0';
  }
  iVar1 = TxdFindSlot(param_1);
  if (iVar1 == -1) {
    uVar2 = TxdAddSlot(param_1);
    PrintStats(local_84,"%s\\%s.txd",local_c8,param_2);
    iVar1 = FileExists(local_84);
    if (iVar1 == 0) {
      return 0;
    }
    TxdLoad(uVar2,local_84);
    TxdAddRef(uVar2);
  }
  return 1;
}

/* ---- 100b23d0 game::TextureRead  size=60  callers=3  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::TextureRead(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = TxdFindSlot(param_1);
  if (iVar1 == -1) {
    return 0;
  }
  TxdPushCurrent();
  TxdSetCurrent(iVar1);
  uVar2 = SpriteTextureRead(param_2);
  TxdPopCurrent();
  return uVar2;
}

/* ---- 100b2410 game::DrawSprite  size=40  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void game::DrawSprite(int param_1,undefined4 param_2,undefined4 param_3)

{
  if (param_1 != 0) {
    RwRenderStateSet(9,2);
    (*(code *)0x728350)(param_2,param_3);
  }
  return;
}

/* ---- 100b2440 CTextDraw::LoadSprite  size=630  callers=2  [reversed] ----
 * strings: 'samaps'; 'samaps'; 'samaps'; 'samaps'; 'vehicleprev'; 'vehicleprev'; 'vehicleprev'; 'vehicles128'
 */
/* samp-re: reversed */

void CTextDraw::LoadSprite(void)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  long lVar4;
  undefined4 uVar5;
  char *in_ECX;
  int iVar6;
  bool bVar7;
  char local_e0 [4];
  undefined4 local_dc;
  char local_d8 [64];
  char local_98 [72];
  char local_50 [76];
  
  pcVar2 = local_98;
  for (iVar6 = 0x10; iVar6 != 0; iVar6 = iVar6 + -1) {
    pcVar2[0] = '\0';
    pcVar2[1] = '\0';
    pcVar2[2] = '\0';
    pcVar2[3] = '\0';
    pcVar2 = pcVar2 + 4;
  }
  *pcVar2 = '\0';
  pcVar2 = local_50;
  for (iVar6 = 0x10; iVar6 != 0; iVar6 = iVar6 + -1) {
    pcVar2[0] = '\0';
    pcVar2[1] = '\0';
    pcVar2[2] = '\0';
    pcVar2[3] = '\0';
    pcVar2 = pcVar2 + 4;
  }
  *pcVar2 = '\0';
  pcVar2 = local_e0;
  for (iVar6 = 0x10; iVar6 != 0; iVar6 = iVar6 + -1) {
    pcVar2[0] = '\0';
    pcVar2[1] = '\0';
    pcVar2[2] = '\0';
    pcVar2[3] = '\0';
    pcVar2 = pcVar2 + 4;
  }
  *pcVar2 = '\0';
  pcVar2 = _strchr(in_ECX,0x3a);
  if (pcVar2 == (char *)0x0) {
    return;
  }
  pcVar3 = in_ECX;
  do {
    cVar1 = *pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '\0');
  if (0x3f < (uint)((int)pcVar3 - (int)(in_ECX + 1))) {
    return;
  }
  pcVar3 = _strchr(in_ECX,0x5c);
  if (pcVar3 != (char *)0x0) {
    return;
  }
  pcVar3 = _strchr(in_ECX,0x2f);
  if (pcVar3 != (char *)0x0) {
    return;
  }
  _strncpy(local_98,in_ECX,(int)pcVar2 - (int)in_ECX);
  pcVar2 = pcVar2 + 1;
  iVar6 = -(int)pcVar2;
  do {
    cVar1 = *pcVar2;
    pcVar2[(int)(local_50 + iVar6)] = cVar1;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  if (*(int *)(in_ECX + 0x9a3) == -1) {
    return;
  }
  iVar6 = 4;
  bVar7 = true;
  pcVar2 = local_98;
  pcVar3 = "hud";
  do {
    if (iVar6 == 0) break;
    iVar6 = iVar6 + -1;
    bVar7 = *pcVar2 == *pcVar3;
    pcVar2 = pcVar2 + 1;
    pcVar3 = pcVar3 + 1;
  } while (bVar7);
  if (bVar7) {
    builtin_strncpy(local_e0,"hud",4);
  }
  else {
    iVar6 = 7;
    bVar7 = true;
    pcVar2 = local_98;
    pcVar3 = "samaps";
    do {
      if (iVar6 == 0) break;
      iVar6 = iVar6 + -1;
      bVar7 = *pcVar2 == *pcVar3;
      pcVar2 = pcVar2 + 1;
      pcVar3 = pcVar3 + 1;
    } while (bVar7);
    if (bVar7) {
      builtin_strncpy(local_e0,"sama",4);
      local_dc._0_1_ = 'p';
      local_dc._1_1_ = 's';
      local_dc._2_1_ = '\0';
      iVar6 = game::TextureLoadTxd(local_e0,"samaps",1);
    }
    else {
      iVar6 = 0xc;
      bVar7 = true;
      pcVar2 = local_98;
      pcVar3 = "vehicleprev";
      do {
        if (iVar6 == 0) break;
        iVar6 = iVar6 + -1;
        bVar7 = *pcVar2 == *pcVar3;
        pcVar2 = pcVar2 + 1;
        pcVar3 = pcVar3 + 1;
      } while (bVar7);
      if (bVar7) {
        builtin_strncpy(local_e0,"vehi",4);
        local_dc._0_1_ = 'c';
        local_dc._1_1_ = 'l';
        local_dc._2_1_ = 'e';
        local_dc._3_1_ = 'p';
        builtin_strncpy(local_d8,"rev",4);
        iVar6 = game::TextureLoadTxd(local_e0,"vehicles128",1);
      }
      else {
        if (g_pDownloader != 0) {
          pcVar2 = local_98;
          do {
            cVar1 = *pcVar2;
            pcVar2 = pcVar2 + 1;
          } while (cVar1 != '\0');
          if (((uint)((int)pcVar2 - (int)(local_98 + 1)) < 10) &&
             (iVar6 = _strncmp(local_98,"mdl",3), iVar6 == 0)) {
            lVar4 = _atol(local_98 + 3);
            cVar1 = CDownloader::IsCustomModel(lVar4);
            if (cVar1 == '\0') {
              return;
            }
            cVar1 = CDownloader::Unk_1000CE50(lVar4);
            if ((cVar1 == '\0') && (iVar6 = CDownloader::Unk_1000CFE0(lVar4), iVar6 == 0)) {
              return;
            }
            iVar6 = FUN_1000cf40(lVar4);
            if (iVar6 == 0) {
              return;
            }
            PrintStats(local_e0,"%X",iVar6);
            goto LAB_100b268d;
          }
        }
        _strncpy(local_e0,local_98,10);
        iVar6 = game::TextureLoadTxd(local_e0,local_98,0);
      }
    }
    if (iVar6 == 0) {
      return;
    }
  }
LAB_100b268d:
  uVar5 = game::TextureRead(local_e0,local_50);
  (&DAT_1026b2b8)[*(int *)(in_ECX + 0x9a3)] = uVar5;
  return;
}

/* ---- 100b26c0 CTextDraw::Destruct  size=14  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CTextDraw::Destruct(void)

{
  int in_ECX;
  
  game::FreeTextDrawSlot(*(undefined4 *)(in_ECX + 0x9a3));
  return;
}

/* ---- 100b26d0 CTextDraw::SetText  size=298  callers=2  [reversed] ----
 * strings: 'Error: unmatched tilde'; 'Error: unmatched tilde'; "Error: can't use k-codes in long string"; "Error: can't use k-codes in long string"
 */
/* samp-re: reversed */

void CTextDraw::SetText(char *param_1)

{
  char cVar1;
  bool bVar2;
  bool bVar3;
  char *pcVar4;
  undefined4 uVar5;
  char *in_ECX;
  int iVar6;
  char *pcVar7;
  
  pcVar4 = in_ECX;
  for (iVar6 = 200; iVar6 != 0; iVar6 = iVar6 + -1) {
    pcVar4[0] = '\0';
    pcVar4[1] = '\0';
    pcVar4[2] = '\0';
    pcVar4[3] = '\0';
    pcVar4 = pcVar4 + 4;
  }
  pcVar4 = param_1;
  do {
    cVar1 = *pcVar4;
    pcVar4 = pcVar4 + 1;
  } while (cVar1 != '\0');
  if ((uint)((int)pcVar4 - (int)(param_1 + 1)) < 800) {
    _strncpy(in_ECX,param_1,800);
    in_ECX[800] = '\0';
    in_ECX[0x9c0] = '\0';
    bVar3 = false;
    iVar6 = 0;
    bVar2 = true;
    pcVar4 = in_ECX;
    if (*in_ECX != '\0') {
      do {
        if (*pcVar4 == '~') {
          if (bVar3) {
            iVar6 = 0;
            bVar3 = false;
          }
          else {
            bVar3 = true;
            if ((pcVar4[1] == 'k') || (pcVar4[1] == 'K')) {
              in_ECX[0x9c0] = '\x01';
            }
LAB_100b275a:
            iVar6 = iVar6 + 1;
            if (0x18 < iVar6) {
              bVar2 = false;
            }
          }
        }
        else if (bVar3) goto LAB_100b275a;
        pcVar7 = pcVar4 + 1;
        pcVar4 = pcVar4 + 1;
      } while (*pcVar7 != '\0');
      if ((!bVar2) || (bVar3)) {
        pcVar4 = "Error: unmatched tilde";
        pcVar7 = in_ECX;
        for (iVar6 = 5; iVar6 != 0; iVar6 = iVar6 + -1) {
          *(undefined4 *)pcVar7 = *(undefined4 *)pcVar4;
          pcVar4 = pcVar4 + 4;
          pcVar7 = pcVar7 + 4;
        }
        *(undefined2 *)pcVar7 = *(undefined2 *)pcVar4;
        pcVar7[2] = pcVar4[2];
        in_ECX[0x9c0] = '\0';
      }
    }
    if (in_ECX[0x9c0] != '\0') {
      pcVar4 = in_ECX;
      do {
        cVar1 = *pcVar4;
        pcVar4 = pcVar4 + 1;
      } while (cVar1 != '\0');
      if (0xff < (uint)((int)pcVar4 - (int)(in_ECX + 1))) {
        pcVar4 = "Error: can\'t use k-codes in long string";
        pcVar7 = in_ECX;
        for (iVar6 = 10; iVar6 != 0; iVar6 = iVar6 + -1) {
          *(undefined4 *)pcVar7 = *(undefined4 *)pcVar4;
          pcVar4 = pcVar4 + 4;
          pcVar7 = pcVar7 + 4;
        }
        in_ECX[0x9c0] = '\0';
      }
    }
    if ((*(int *)(in_ECX + 0x987) == 4) && (*(int *)(in_ECX + 0x9a3) != -1)) {
      game::FreeTextDrawSlot(*(int *)(in_ECX + 0x9a3));
      uVar5 = game::AllocTextDrawSlot();
      *(undefined4 *)(in_ECX + 0x9a3) = uVar5;
      LoadSprite();
    }
  }
  return;
}

/* ---- 100b2800 CTextDraw::DrawSpriteBox  size=272  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CTextDraw::DrawSpriteBox(void)

{
  undefined4 uVar1;
  int in_ECX;
  int iVar2;
  float local_10;
  float local_c;
  float local_8;
  float local_4;
  
  local_10 = *(float *)(in_ECX + 0x98b) * (float)_DAT_00c17044 * _DAT_00859520;
  local_4 = (float)_DAT_00c17048 * _DAT_00859524 * *(float *)(in_ECX + 0x98f);
  local_8 = (*(float *)(in_ECX + 0x98b) + *(float *)(in_ECX + 0x972)) *
            (float)_DAT_00c17044 * _DAT_00859520;
  local_c = (*(float *)(in_ECX + 0x98f) + *(float *)(in_ECX + 0x976)) *
            (float)_DAT_00c17048 * _DAT_00859524;
  if (*(char *)(in_ECX + 0x9d1) == '\0') {
    iVar2 = in_ECX + 0x96b;
    uVar1 = (&DAT_1026b2b8)[*(int *)(in_ECX + 0x9a3)];
  }
  else {
    iVar2 = in_ECX + 0x9d2;
    uVar1 = (&DAT_1026b2b8)[*(int *)(in_ECX + 0x9a3)];
  }
  game::DrawSprite(uVar1,&local_10,iVar2);
  uVar1 = FUN_100c7c84();
  *(undefined4 *)(in_ECX + 0x9c1) = uVar1;
  uVar1 = FUN_100c7c84();
  *(undefined4 *)(in_ECX + 0x9c9) = uVar1;
  uVar1 = FUN_100c7c84();
  *(undefined4 *)(in_ECX + 0x9c5) = uVar1;
  uVar1 = FUN_100c7c84();
  *(undefined4 *)(in_ECX + 0x9cd) = uVar1;
  *(undefined1 *)(in_ECX + 0x9bf) = 1;
  return;
}

/* ---- 100b2910 CTextDraw::RenderText  size=727  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CTextDraw::RenderText(void)

{
  char cVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  char *pcVar6;
  char *pcVar7;
  int iVar8;
  int iVar9;
  char *in_ECX;
  undefined4 uVar10;
  
  if (in_ECX == (char *)0x0) {
    return;
  }
  pcVar6 = in_ECX;
  do {
    cVar1 = *pcVar6;
    pcVar6 = pcVar6 + 1;
  } while (cVar1 != '\0');
  if (pcVar6 == in_ECX + 1) {
    return;
  }
  pcVar6 = in_ECX + 0x321;
  pcVar7 = in_ECX;
  do {
    cVar1 = *pcVar7;
    pcVar7[0x321] = cVar1;
    fVar5 = _DAT_00859524;
    fVar4 = _DAT_00859520;
    pcVar7 = pcVar7 + 1;
  } while (cVar1 != '\0');
  fVar2 = (float)_DAT_00c17048;
  fVar3 = (float)_DAT_00c17044;
  font::SetScale(fVar3 * *(float *)(in_ECX + 0x963) * _DAT_00859520,
                 fVar2 * *(float *)(in_ECX + 0x967) * _DAT_00859524 * 0.5);
  if (in_ECX[0x9d1] == '\0') {
    uVar10 = *(undefined4 *)(in_ECX + 0x96b);
  }
  else {
    uVar10 = *(undefined4 *)(in_ECX + 0x9d2);
  }
  font::SetColor(uVar10);
  font::SetJustify(0);
  if (in_ECX[0x986] == '\0') {
    if (in_ECX[0x970] == '\0') {
      uVar10 = 1;
    }
    else {
      uVar10 = 0;
    }
  }
  else {
    uVar10 = 2;
  }
  font::SetOrientation(uVar10);
  font::SetWrapx(fVar3 * *(float *)(in_ECX + 0x972) * fVar4);
  font::SetCentreSize(fVar3 * *(float *)(in_ECX + 0x976) * fVar4);
  font::SetBackground(in_ECX[0x971],0);
  font::SetBackgroundColor(*(undefined4 *)(in_ECX + 0x97a));
  font::SetProportional(in_ECX[0x97e]);
  font::SetDropColor(*(undefined4 *)(in_ECX + 0x97f));
  if (in_ECX[0x984] == '\0') {
    font::SetDropShadowPosition(in_ECX[0x983]);
  }
  else {
    font::SetEdge(in_ECX[0x984]);
  }
  font::SetFontStyle(*(undefined4 *)(in_ECX + 0x987));
  font::InsertNumbers(pcVar6,0xffffffff,0xffffffff,0xffffffff,0xffffffff,0xffffffff,0xffffffff,
                      pcVar6);
  if (in_ECX[0x9c0] != '\0') {
    font::InsertControlKeys(pcVar6);
  }
  font::PrintString(fVar3 - fVar3 * fVar4 * (640.0 - *(float *)(in_ECX + 0x98b)),
                    fVar2 - fVar2 * fVar5 * (448.0 - *(float *)(in_ECX + 0x98f)),pcVar6);
  font::SetEdge(0);
  if (in_ECX[0x986] == '\0') {
    if (in_ECX[0x970] != '\0') {
      iVar8 = FUN_100c7c84();
      *(int *)(in_ECX + 0x9c1) = iVar8;
      iVar9 = FUN_100c7c84();
      *(int *)(in_ECX + 0x9c9) = iVar9 + iVar8;
      uVar10 = FUN_100c7c84();
      goto LAB_100b2bc9;
    }
    uVar10 = FUN_100c7c84();
  }
  else {
    uVar10 = FUN_100c7c84();
  }
  *(undefined4 *)(in_ECX + 0x9c1) = uVar10;
  uVar10 = FUN_100c7c84();
  *(undefined4 *)(in_ECX + 0x9c9) = uVar10;
  uVar10 = FUN_100c7c84();
LAB_100b2bc9:
  *(undefined4 *)(in_ECX + 0x9c5) = uVar10;
  uVar10 = FUN_100c7c84();
  *(undefined4 *)(in_ECX + 0x9cd) = uVar10;
  in_ECX[0x9bf] = '\x01';
  return;
}

/* ---- 100b2bf0 CTextDraw::Draw  size=19  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CTextDraw::Draw(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x9a3) != -1) {
    DrawSpriteBox();
    return;
  }
  RenderText();
  return;
}

/* ---- 100b2c10 CTextDraw::CreatePreview  size=513  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CTextDraw::CreatePreview(void)

{
  short sVar1;
  char cVar2;
  int iVar3;
  int in_ECX;
  undefined8 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  
  if ((*(int *)(in_ECX + 0x987) == 5) && (*(int *)(in_ECX + 0x9a3) == -1)) {
    if (g_pDownloader != 0) {
      cVar2 = FUN_1000cdd0((int)*(short *)(in_ECX + 0x9a8));
      if (cVar2 == '\0') {
        cVar2 = CDownloader::IsCustomModel((int)*(short *)(in_ECX + 0x9a8));
        if (((cVar2 != '\0') &&
            (cVar2 = CDownloader::Unk_1000CE50((int)*(short *)(in_ECX + 0x9a8)), cVar2 == '\0')) &&
           (iVar3 = CDownloader::Unk_1000CFE0((int)*(short *)(in_ECX + 0x9a8)), iVar3 == 0)) {
          *(undefined2 *)(in_ECX + 0x9a8) = 0x48c7;
        }
      }
      else {
        iVar3 = game::IsPedModel((int)*(short *)(in_ECX + 0x9a8));
        if ((iVar3 == 0) && (iVar3 = FUN_1000cf80((int)*(short *)(in_ECX + 0x9a8)), iVar3 == 0)) {
          *(undefined2 *)(in_ECX + 0x9a8) = 0;
        }
      }
    }
    iVar3 = game::IsPedModel((int)*(short *)(in_ECX + 0x9a8));
    if (iVar3 == 0) {
      sVar1 = *(short *)(in_ECX + 0x9a8);
      if ((sVar1 < 400) || (0x263 < sVar1)) {
        if (((sVar1 < 0x141) || (0x175 < sVar1)) && (sVar1 < 0x267)) {
          if (-1 < sVar1) {
            return;
          }
          iVar3 = game::IsValidModel((int)sVar1);
          if (iVar3 == 0) {
            *(undefined2 *)(in_ECX + 0x9a8) = 0x48c7;
          }
          uVar6 = *(undefined4 *)(in_ECX + 0x9b6);
          uVar5 = *(undefined4 *)(in_ECX + 0x97f);
          sVar1 = *(short *)(in_ECX + 0x9a8);
        }
        else {
          iVar3 = game::IsModelInfoPresent((int)sVar1);
          if (iVar3 == 0) {
            *(undefined2 *)(in_ECX + 0x9a8) = 0x48c7;
          }
          uVar6 = *(undefined4 *)(in_ECX + 0x9b6);
          uVar5 = *(undefined4 *)(in_ECX + 0x97f);
          sVar1 = *(short *)(in_ECX + 0x9a8);
        }
        iVar3 = CSnapshot::CreateObjectSnapshot((int)sVar1,uVar5,in_ECX + 0x9aa,uVar6);
      }
      else {
        iVar3 = CSnapshot::CreateVehicleSnapshot
                          ((int)sVar1,*(undefined4 *)(in_ECX + 0x97f),in_ECX + 0x9aa,
                           *(undefined4 *)(in_ECX + 0x9b6),(int)*(short *)(in_ECX + 0x9ba),
                           (int)*(short *)(in_ECX + 0x9bc));
      }
    }
    else {
      iVar3 = game::IsModelInfoPresent((int)*(short *)(in_ECX + 0x9a8));
      if (iVar3 == 0) {
        *(undefined2 *)(in_ECX + 0x9a8) = 0;
      }
      iVar3 = CSnapshot::CreatePedSnapshot
                        ((int)*(short *)(in_ECX + 0x9a8),*(undefined4 *)(in_ECX + 0x97f),
                         in_ECX + 0x9aa,*(undefined4 *)(in_ECX + 0x9b6));
    }
    if (iVar3 != 0) {
      uVar4 = game::AllocTextDrawSlot();
      *(int *)(in_ECX + 0x9a3) = (int)uVar4;
      (&DAT_1026b2b8)[(int)uVar4] = (int)((ulonglong)uVar4 >> 0x20);
    }
  }
  return;
}

/* ---- 100b2e20 CTextDraw::DestroyPreview  size=44  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CTextDraw::DestroyPreview(void)

{
  int in_ECX;
  
  if ((*(int *)(in_ECX + 0x987) == 5) && (*(int *)(in_ECX + 0x9a3) != -1)) {
    game::FreeTextDrawSlot(*(int *)(in_ECX + 0x9a3));
    *(undefined4 *)(in_ECX + 0x9a3) = 0xffffffff;
  }
  return;
}

/* ---- 100b2e50 CTextDraw::Construct  size=402  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CTextDraw::Construct(byte *param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int in_ECX;
  int iVar2;
  undefined4 *puVar3;
  
  puVar3 = (undefined4 *)(in_ECX + 0x963);
  for (iVar2 = 0x16; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  *(undefined2 *)puVar3 = 0;
  *(undefined1 *)((int)puVar3 + 2) = 0;
  *(undefined4 *)(in_ECX + 0x963) = *(undefined4 *)(param_1 + 1);
  *(undefined4 *)(in_ECX + 0x967) = *(undefined4 *)(param_1 + 5);
  *(undefined4 *)(in_ECX + 0x96b) = *(undefined4 *)(param_1 + 9);
  *(undefined1 *)(in_ECX + 0x96f) = 0;
  *(byte *)(in_ECX + 0x970) = *param_1 >> 3 & 1;
  *(byte *)(in_ECX + 0x971) = *param_1 & 1;
  *(undefined4 *)(in_ECX + 0x972) = *(undefined4 *)(param_1 + 0xd);
  *(undefined4 *)(in_ECX + 0x976) = *(undefined4 *)(param_1 + 0x11);
  *(undefined4 *)(in_ECX + 0x97a) = *(undefined4 *)(param_1 + 0x15);
  *(byte *)(in_ECX + 0x97e) = *param_1 >> 4 & 1;
  *(undefined4 *)(in_ECX + 0x97f) = *(undefined4 *)(param_1 + 0x1b);
  *(byte *)(in_ECX + 0x983) = param_1[0x19];
  *(byte *)(in_ECX + 0x984) = param_1[0x1a];
  *(byte *)(in_ECX + 0x985) = *param_1 >> 1 & 1;
  *(byte *)(in_ECX + 0x986) = *param_1 >> 2 & 1;
  *(uint *)(in_ECX + 0x987) = (uint)param_1[0x1f];
  *(undefined4 *)(in_ECX + 0x98b) = *(undefined4 *)(param_1 + 0x21);
  *(undefined4 *)(in_ECX + 0x98f) = *(undefined4 *)(param_1 + 0x25);
  *(undefined4 *)(in_ECX + 0x99b) = 0xffffffff;
  *(undefined4 *)(in_ECX + 0x99f) = 0xffffffff;
  *(byte *)(in_ECX + 0x9a7) = param_1[0x20];
  *(undefined2 *)(in_ECX + 0x9a8) = *(undefined2 *)(param_1 + 0x29);
  *(undefined4 *)(in_ECX + 0x9aa) = *(undefined4 *)(param_1 + 0x2b);
  *(undefined4 *)(in_ECX + 0x9ae) = *(undefined4 *)(param_1 + 0x2f);
  *(undefined4 *)(in_ECX + 0x9b2) = *(undefined4 *)(param_1 + 0x33);
  *(undefined4 *)(in_ECX + 0x9b6) = *(undefined4 *)(param_1 + 0x37);
  *(undefined2 *)(in_ECX + 0x9ba) = *(undefined2 *)(param_1 + 0x3b);
  *(undefined2 *)(in_ECX + 0x9bc) = *(undefined2 *)(param_1 + 0x3d);
  *(undefined1 *)(in_ECX + 0x9c0) = 0;
  *(undefined4 *)(in_ECX + 0x9a3) = 0xffffffff;
  SetText(param_2);
  if (*(int *)(in_ECX + 0x987) == 4) {
    uVar1 = game::AllocTextDrawSlot();
    *(undefined4 *)(in_ECX + 0x9a3) = uVar1;
    LoadSprite();
  }
  *(undefined1 *)(in_ECX + 0x9bf) = 0;
  *(undefined4 *)(in_ECX + 0x9c1) = 0;
  *(undefined4 *)(in_ECX + 0x9c9) = 0;
  *(undefined4 *)(in_ECX + 0x9c5) = 0;
  *(undefined4 *)(in_ECX + 0x9cd) = 0;
  *(undefined1 *)(in_ECX + 0x9d1) = 0;
  *(undefined4 *)(in_ECX + 0x9d2) = 0;
  return;
}

/* ---- 100b2ff0 game::TxdFindSlot  size=25  callers=4  [reversed] ----
 */
/* samp-re: reversed */

undefined8 game::TxdFindSlot(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = (*(code *)0x731850)();
  return CONCAT44(param_1,uVar1);
}

/* ---- 100b3010 game::TxdAddSlot  size=25  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined8 game::TxdAddSlot(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = (*(code *)0x731c80)();
  return CONCAT44(param_1,uVar1);
}

/* ---- 100b3030 game::TxdLoad  size=36  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined8 game::TxdLoad(undefined4 param_1,undefined4 param_2)

{
  byte bVar1;
  
  bVar1 = (*(code *)0x7320b0)(param_1);
  return CONCAT44(param_2,(uint)bVar1);
}

/* ---- 100b3060 game::TxdAddRef  size=16  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::TxdAddRef(undefined4 param_1)

{
  (*(code *)0x731a00)(param_1);
  return;
}

/* ---- 100b3070 game::TxdRemoveRef  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::TxdRemoveRef(undefined4 param_1)

{
  (*(code *)0x731a30)(param_1);
  return;
}

/* ---- 100b3080 game::TxdPushCurrent  size=8  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void game::TxdPushCurrent(void)

{
  (*(code *)0x7316a0)();
  return;
}

/* ---- 100b3090 game::TxdPopCurrent  size=8  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::TxdPopCurrent(void)

{
  (*(code *)0x7316b0)();
  return;
}

/* ---- 100b30a0 game::TxdSetCurrent  size=16  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void game::TxdSetCurrent(undefined4 param_1)

{
  (*(code *)0x7319c0)(param_1);
  return;
}

/* ---- 100b30b0 game::SpriteTextureRead  size=31  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::SpriteTextureRead(undefined4 param_1)

{
  (*(code *)0x727270)(param_1);
  return 0;
}

/* ---- 100b30d0 game::TextureDestroy  size=21  callers=4  [reversed] ----
 */
/* samp-re: reversed */

void game::TextureDestroy(void)

{
  (*(code *)0x7281e0)();
  return;
}

/* ---- 100b30f0 game::TxdRemoveByName  size=39  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::TxdRemoveByName(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = TxdFindSlot(param_1);
  if (iVar1 != -1) {
    (*(code *)0x731cd0)(iVar1);
  }
  return;
}

/* ---- 100b3120 game::TxdUnk_100B3120  size=22  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::TxdUnk_100B3120(int param_1)

{
  if (param_1 != -1) {
    (*(code *)0x731e90)(param_1);
  }
  return;
}

/* ---- 100b3140 game::TxdUnk_100B3140  size=22  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::TxdUnk_100B3140(int param_1)

{
  if (param_1 != -1) {
    (*(code *)0x731cd0)(param_1);
  }
  return;
}

/* ---- 100b3160 game::TxdGetNumRefs  size=38  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::TxdGetNumRefs(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0xffffffff;
  if (param_1 != -1) {
    uVar1 = (*(code *)0x731aa0)(param_1,0xffffffff);
  }
  return uVar1;
}

/* ---- 100b3190 game::Asin  size=10  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::Asin(void)

{
  FUN_100cbdb0();
  return;
}

/* ---- 100b31a0 CMemReader::Construct  size=38  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CMemReader::Construct(undefined4 param_1,undefined4 param_2)

{
  undefined4 *in_ECX;
  
  *in_ECX = param_1;
  in_ECX[2] = param_2;
  in_ECX[1] = 0;
  *(undefined1 *)(in_ECX + 3) = 0;
  *(undefined1 *)((int)in_ECX + 0xd) = 0;
  *(undefined1 *)((int)in_ECX + 0x16) = 0;
  *(undefined4 *)((int)in_ECX + 0x12) = 0;
  *(undefined4 *)((int)in_ECX + 0xe) = 0;
  return;
}

/* ---- 100b31d0 CMemReader::ReadFloat  size=26  callers=0  [reversed] ----
 */
/* samp-re: reversed */

float10 CMemReader::ReadFloat(void)

{
  float fStack_4;
  
  fStack_4 = 0.0;
  MemReader::Read(&fStack_4,4);
  return (float10)fStack_4;
}

/* ---- 100b31f0 CMemReader::ReadInt  size=26  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CMemReader::ReadInt(void)

{
  undefined4 uStack_4;
  
  uStack_4 = 0;
  MemReader::Read(&uStack_4,4);
  return uStack_4;
}

/* ---- 100b3210 CMemReader::ReadByte  size=24  callers=1  [reversed] ----
 */
/* samp-re: reversed */

uint CMemReader::ReadByte(void)

{
  uint3 in_ECX;
  undefined4 uStack_4;
  
  uStack_4 = (uint)in_ECX;
  MemReader::Read((int)&uStack_4 + 3,1);
  return uStack_4 >> 0x18;
}

/* ---- 100b3230 CMemReader::Skip  size=34  callers=2  [reversed] ----
 */
/* samp-re: reversed */

uint CMemReader::Skip(int param_1)

{
  uint uVar1;
  uint uVar2;
  int in_ECX;
  
  uVar2 = *(int *)(in_ECX + 4) + param_1;
  uVar1 = *(uint *)(in_ECX + 8);
  if (uVar2 < uVar1) {
    *(uint *)(in_ECX + 4) = uVar2;
    return uVar2;
  }
  *(uint *)(in_ECX + 4) = uVar1;
  *(undefined1 *)(in_ECX + 0xc) = 1;
  return uVar1;
}

/* ---- 100b3260 CMemReader::Reset  size=9  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CMemReader::Reset(void)

{
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 4) = 0;
  *(undefined1 *)(in_ECX + 0xc) = 0;
  return;
}

/* ---- 100b3270 CMemReader::IsEnd  size=4  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined1 CMemReader::IsEnd(void)

{
  int in_ECX;
  
  return *(undefined1 *)(in_ECX + 0xc);
}

/* ---- 100b3280 game::Unk_100B3280  size=7  callers=8  [reversed] ----
 */
/* samp-re: reversed */

void game::Unk_100B3280(void)

{
  (*(code *)0x56ba00)();
  return;
}

/* ---- 100b3290 game::WorldAdd  size=20  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void game::WorldAdd(undefined4 param_1)

{
  (*(code *)0x563220)(param_1);
  return;
}

/* ---- 100b32b0 game::WorldRemove  size=20  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void game::WorldRemove(undefined4 param_1)

{
  (*(code *)0x563280)(param_1);
  return;
}

/* ---- 100b32d0 game::Unk_100B32D0  size=1  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::Unk_100B32D0(void)

{
  return;
}

/* ---- 100b32e0 game::GetPedFromRef  size=35  callers=43  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 game::GetPedFromRef(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = (*(code *)0x404910)(param_1);
  return uVar1;
}

/* ---- 100b3310 game::Unk_100B3310  size=35  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 game::Unk_100B3310(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = (*(code *)0x4442d0)(param_1);
  return uVar1;
}

/* ---- 100b3340 game::GetVehicleFromRef  size=35  callers=28  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 game::GetVehicleFromRef(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = (*(code *)0x4048e0)(param_1);
  return uVar1;
}

/* ---- 100b3370 game::GetVehicleRef  size=40  callers=6  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 game::GetVehicleRef(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = (*(code *)0x424160)(param_1,0);
  return uVar1;
}

/* ---- 100b33a0 game::GetObjectFromHandle  size=35  callers=5  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 game::GetObjectFromHandle(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = (*(code *)0x465040)(param_1);
  return uVar1;
}

/* ---- 100b33d0 game::FindPlayerPedGta  size=6  callers=21  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 game::FindPlayerPedGta(void)

{
  return _DAT_00b7cd98;
}

/* ---- 100b33e0 game::PoolObjects_B74498  size=18  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 game::PoolObjects_B74498(void)

{
  return *_DAT_00b74498;
}

/* ---- 100b3400 game::PoolObjects_B744A0  size=18  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 game::PoolObjects_B744A0(void)

{
  return *_DAT_00b744a0;
}

/* ---- 100b3420 game::PoolObjects_B7449C  size=18  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 game::PoolObjects_B7449C(void)

{
  return *_DAT_00b7449c;
}

/* ---- 100b3440 game::Unk_100B3440  size=37  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

int game::Unk_100B3440(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  iVar2 = 0;
  if (0 < *(int *)(_DAT_00b7449c + 8)) {
    do {
      if (*(char *)(_DAT_00b7449c + 4 + iVar2) != '\0') {
        iVar1 = iVar1 + 1;
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < *(int *)(_DAT_00b7449c + 8));
  }
  return iVar1;
}

/* ---- 100b3470 game::Unk_100B3470  size=37  callers=0  [reversed] ----
 */
/* samp-re: reversed */

int game::Unk_100B3470(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  iVar2 = 0;
  if (0 < *(int *)(iRam00c8800c + 8)) {
    do {
      if (*(char *)(iRam00c8800c + 4 + iVar2) != '\0') {
        iVar1 = iVar1 + 1;
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < *(int *)(iRam00c8800c + 8));
  }
  return iVar1;
}

/* ---- 100b34a0 game::IsObjectModelUsed  size=82  callers=2  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

uint game::IsObjectModelUsed(uint param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)*_DAT_00b7449c;
  iVar2 = 0;
  while ((((piVar1 == (int *)0x0 || (*piVar1 == 0)) || (*piVar1 == 0x863c40)) ||
         (*(ushort *)((int)piVar1 + 0x22) != param_1))) {
    iVar2 = iVar2 + 1;
    piVar1 = piVar1 + 0x67;
    if (iVar2 == 3000) {
      return (uint)piVar1 & 0xffffff00;
    }
  }
  return CONCAT31((int3)((uint)piVar1 >> 8),1);
}

/* ---- 100b3500 game::Unk_100B3500  size=18  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::Unk_100B3500(undefined4 param_1,undefined4 param_2)

{
  (*(code *)0x403ec0)(param_2);
  return;
}

/* ---- 100b3520 game::IsModelInfoPresent  size=19  callers=2  [reversed] ----
 */
/* samp-re: reversed */

bool game::IsModelInfoPresent(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = GetModelInfo(param_1);
  return iVar1 != 0;
}

/* ---- 100b3540 game::IsPedModel  size=46  callers=5  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::IsPedModel(int param_1)

{
  int *piVar1;
  
  if ((-1 < param_1) && (param_1 < 0x7531)) {
    piVar1 = (int *)GetModelInfo(param_1);
    if ((piVar1 != (int *)0x0) && (*piVar1 == 0x85bdc0)) {
      return 1;
    }
  }
  return 0;
}

/* ---- 100b3570 game::FreeIdeSlots  size=25  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int game::FreeIdeSlots(void)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = 0;
  piVar2 = (int *)&DAT_00a9c068;
  do {
    if (*piVar2 == 0) {
      iVar1 = iVar1 + 1;
    }
    piVar2 = piVar2 + 1;
  } while (piVar2 != (int *)0xaae948);
  return iVar1;
}

/* ---- 100b3590 game::GetWeaponModel  size=371  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::GetWeaponModel(undefined4 param_1)

{
  switch(param_1) {
  case 1:
    return 0x14b;
  case 2:
    return 0x14d;
  case 3:
    return 0x14e;
  case 4:
    return 0x14f;
  case 5:
    return 0x150;
  case 6:
    return 0x151;
  case 7:
    return 0x152;
  case 8:
    return 0x153;
  case 9:
    return 0x155;
  case 10:
    return 0x141;
  case 0xb:
    return 0x142;
  case 0xc:
    return 0x143;
  case 0xd:
    return 0x144;
  case 0xe:
    return 0x145;
  case 0xf:
    return 0x146;
  case 0x10:
    return 0x156;
  case 0x11:
    return 0x157;
  case 0x12:
    return 0x158;
  default:
    return 0xffffffff;
  case 0x16:
    return 0x15a;
  case 0x17:
    return 0x15b;
  case 0x18:
    return 0x15c;
  case 0x19:
    return 0x15d;
  case 0x1a:
    return 0x15e;
  case 0x1b:
    return 0x15f;
  case 0x1c:
    return 0x160;
  case 0x1d:
    return 0x161;
  case 0x1e:
    return 0x163;
  case 0x1f:
    return 0x164;
  case 0x20:
    return 0x174;
  case 0x21:
    return 0x165;
  case 0x22:
    return 0x166;
  case 0x23:
    return 0x167;
  case 0x24:
    return 0x168;
  case 0x25:
    return 0x169;
  case 0x26:
    return 0x16a;
  case 0x27:
    return 0x16b;
  case 0x28:
    return 0x16c;
  case 0x29:
    return 0x16d;
  case 0x2a:
    return 0x16e;
  case 0x2b:
    return 0x16f;
  case 0x2c:
    return 0x170;
  case 0x2d:
    return 0x171;
  case 0x2e:
    return 0x173;
  }
}

/* ---- 100b37c0 game::GetSubTask  size=74  callers=2  [reversed] ----
 */
/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* samp-re: reversed */

longlong game::GetSubTask(uint *param_1)

{
  undefined4 uVar1;
  uint in_EDX;
  
  if (((param_1 != (uint *)0x0) && (0x7fffff < *param_1)) && (*param_1 < 0x900001)) {
    uVar1 = (**(code **)(*param_1 + 8))();
    return CONCAT44(in_EDX,uVar1);
  }
  return (ulonglong)in_EDX << 0x20;
}

/* ---- 100b3810 game::GetTaskType  size=74  callers=10  [reversed] ----
 */
/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* samp-re: reversed */

longlong game::GetTaskType(uint *param_1)

{
  undefined4 uVar1;
  uint in_EDX;
  
  if (((param_1 != (uint *)0x0) && (0x7fffff < *param_1)) && (*param_1 < 0x900001)) {
    uVar1 = (**(code **)(*param_1 + 0x10))();
    return CONCAT44(in_EDX,uVar1);
  }
  return (ulonglong)in_EDX << 0x20;
}

/* ---- 100b3860 game::Unk_100B3860  size=6  callers=0  [reversed] ----
 */
/* samp-re: reversed */

char * game::Unk_100B3860(void)

{
  return "None";
}

/* ---- 100b3870 game::GetModelAnimGroup  size=52  callers=3  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::GetModelAnimGroup(int param_1)

{
  int *piVar1;
  
  if ((-1 < param_1) && (param_1 < 0x7531)) {
    piVar1 = (int *)GetModelInfo(param_1);
    if ((piVar1 != (int *)0x0) && (*piVar1 == 0x85bdc0)) {
      piVar1 = (int *)GetModelInfo(param_1);
      return *(undefined4 *)(*piVar1 + 0x28);
    }
  }
  return 0;
}

/* ---- 100b38b0 game::Unk_100B38B0  size=52  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::Unk_100B38B0(int param_1)

{
  int *piVar1;
  
  if ((-1 < param_1) && (param_1 < 0x7531)) {
    piVar1 = (int *)GetModelInfo(param_1);
    if ((piVar1 != (int *)0x0) && (*piVar1 == 0x85bdc0)) {
      piVar1 = (int *)GetModelInfo(param_1);
      return *(undefined4 *)(*piVar1 + 0x2c);
    }
  }
  return 0;
}

/* ---- 100b38f0 game::Unk_100B38F0  size=52  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::Unk_100B38F0(int param_1)

{
  int *piVar1;
  
  if ((-1 < param_1) && (param_1 < 0x7531)) {
    piVar1 = (int *)GetModelInfo(param_1);
    if ((piVar1 != (int *)0x0) && (*piVar1 == 0x85bdc0)) {
      piVar1 = (int *)GetModelInfo(param_1);
      return *(undefined4 *)(*piVar1 + 0x24);
    }
  }
  return 0;
}

/* ---- 100b3930 game::Unk_100B3930  size=40  callers=1  [reversed] ----
 */
/* samp-re: reversed */

bool game::Unk_100B3930(void)

{
  int iVar1;
  
  iVar1 = (*(code *)0x534540)(0);
  return iVar1 != 0;
}

/* ---- 100b3960 game::Unk_100B3960  size=73  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

longlong game::Unk_100B3960(undefined4 param_1)

{
  undefined4 uVar1;
  uint in_EDX;
  
  if (_DAT_00c1703c == 0) {
    return (ulonglong)in_EDX << 0x20;
  }
  uVar1 = (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7ee2d0))(_DAT_00c1703c);
  return CONCAT44(param_1,uVar1);
}

/* ---- 100b39b0 game::IsSphereVisible  size=109  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

longlong game::IsSphereVisible(undefined4 *param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 *local_c;
  int local_8;
  
  local_1c = *param_1;
  local_18 = param_1[1];
  local_14 = param_1[2];
  local_10 = param_2;
  local_8 = _DAT_00c1703c;
  if (_DAT_00c1703c == 0) {
    return ZEXT48(&local_1c) << 0x20;
  }
  local_c = &local_1c;
  uVar1 = (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7ee2d0))(_DAT_00c1703c);
  return CONCAT44(&local_1c,uVar1);
}

/* ---- 100b3a20 game::Unk_100B3A20  size=65  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::Unk_100B3A20(int param_1)

{
  undefined4 *puVar1;
  
  if ((((param_1 != 0) && (puVar1 = *(undefined4 **)(param_1 + 0x460), puVar1 != (undefined4 *)0x0))
      && (puVar1[0x166] != 0)) && (puVar1[0x166] != 1)) {
    (**(code **)*puVar1)(1);
    *(undefined4 *)(param_1 + 0x460) = 0;
  }
  return;
}

/* ---- 100b3a70 game::ClearPedSlots  size=29  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::ClearPedSlots(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = &DAT_1026bc60;
  for (iVar1 = 0xd2; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = (undefined4 *)&DAT_1026bfa8;
  for (iVar1 = 0x348; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  return;
}

/* ---- 100b3a90 game::SetPedSlot  size=40  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void game::SetPedSlot(byte param_1,undefined4 param_2)

{
  int iVar1;
  
  (&DAT_1026bc60)[param_1] = param_2;
  iVar1 = (uint)param_1 * 0x10;
  *(undefined4 *)(&DAT_1026bfa8 + iVar1) = 0;
  *(undefined4 *)(&DAT_1026bfac + iVar1) = 0;
  *(undefined4 *)(&DAT_1026bfb0 + iVar1) = 0;
  *(undefined4 *)(&DAT_1026bfb4 + iVar1) = 0;
  return;
}

/* ---- 100b3ac0 game::GetPedSlot  size=15  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::GetPedSlot(byte param_1)

{
  return (&DAT_1026bc60)[param_1];
}

/* ---- 100b3ad0 game::FindPedSlot  size=31  callers=6  [reversed] ----
 */
/* samp-re: reversed */

byte game::FindPedSlot(int param_1)

{
  byte bVar1;
  
  bVar1 = 0;
  do {
    if ((&DAT_1026bc60)[bVar1] == param_1) {
      return bVar1;
    }
    bVar1 = bVar1 + 1;
  } while (bVar1 != 0xd2);
  return 0;
}

/* ---- 100b3b00 game::SetPedSlotData  size=57  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::SetPedSlotData
               (byte param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
               undefined4 param_5)

{
  int iVar1;
  
  if (param_1 < 0xd2) {
    iVar1 = (uint)param_1 * 0x10;
    *(undefined4 *)(&DAT_1026bfa8 + iVar1) = param_2;
    *(undefined4 *)(&DAT_1026bfac + iVar1) = param_3;
    *(undefined4 *)(&DAT_1026bfb0 + iVar1) = param_4;
    *(undefined4 *)(&DAT_1026bfb4 + iVar1) = param_5;
  }
  return;
}

/* ---- 100b3b40 game::GetPedSlotData  size=27  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined * game::GetPedSlotData(byte param_1)

{
  if (param_1 < 0xd2) {
    return &DAT_1026bfa8 + (uint)param_1 * 0x10;
  }
  return (undefined *)0x0;
}

/* ---- 100b3b60 game::FindPedSlotByRwObject  size=44  callers=0  [reversed] ----
 */
/* samp-re: reversed */

byte game::FindPedSlotByRwObject(int param_1)

{
  int iVar1;
  byte bVar2;
  
  bVar2 = 0;
  while ((((&DAT_1026bc60)[bVar2] == 0 ||
          (iVar1 = *(int *)((&DAT_1026bc60)[bVar2] + 0x18), iVar1 == 0)) || (iVar1 != param_1))) {
    bVar2 = bVar2 + 1;
    if (bVar2 == 0xd2) {
      return 0;
    }
  }
  return bVar2;
}

/* ---- 100b3ba0 game::Unk_100B3BA0  size=65  callers=2  [reversed] ----
 */
/* samp-re: reversed */

longlong game::Unk_100B3BA0(undefined4 param_1,uint param_2)

{
  int iVar1;
  
  iVar1 = (*(code *)0x4d3a60)(param_1);
  if (iVar1 != 0) {
    return CONCAT44(*(undefined4 **)(iVar1 + 0x10),**(undefined4 **)(iVar1 + 0x10));
  }
  return (ulonglong)param_2 << 0x20;
}

/* ---- 100b3bf0 game::Unk_100B3BF0  size=34  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined8 game::Unk_100B3BF0(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = (*(code *)0x53cf30)(param_1,0);
  return CONCAT44(param_1,uVar1);
}

/* ---- 100b3c20 game::GetSlotValue_B908  size=15  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::GetSlotValue_B908(byte param_1)

{
  return *(undefined4 *)(&DAT_1026b908 + (uint)param_1 * 4);
}

/* ---- 100b3c30 game::SetSlotValue_B908  size=19  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::SetSlotValue_B908(byte param_1,undefined4 param_2)

{
  *(undefined4 *)(&DAT_1026b908 + (uint)param_1 * 4) = param_2;
  return;
}

/* ---- 100b3c50 game::ModelHasDrawDist  size=58  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::ModelHasDrawDist(int *param_1)

{
  int iVar1;
  
  if ((param_1 != (int *)0x0) &&
     ((((iVar1 = *param_1, iVar1 == 0x85bbf0 || (iVar1 == 0x85bc30)) || (iVar1 == 0x85bc70)) ||
      ((iVar1 == 0x85bcb0 || (iVar1 == 0x85bcf0)))))) {
    return 1;
  }
  return 0;
}

/* ---- 100b3c90 game::Unk_100B3C90  size=9  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::Unk_100B3C90(undefined4 *param_1)

{
  return *param_1;
}

/* ---- 100b3ca0 game::Unk_100B3CA0  size=25  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::Unk_100B3CA0(int *param_1)

{
  if ((param_1 != (int *)0x0) && (*param_1 == 0x85bbf0)) {
    *param_1 = 0x85bd30;
  }
  return;
}

/* ---- 100b3cc0 game::SetModelDrawDist  size=14  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::SetModelDrawDist(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x18) = param_2;
  return;
}

/* ---- 100b3cd0 game::GetModelDrawDist  size=10  callers=1  [reversed] ----
 */
/* samp-re: reversed */

float10 game::GetModelDrawDist(int param_1)

{
  return (float10)*(float *)(param_1 + 0x18);
}

/* ---- 100b3ce0 game::IsValidModel  size=34  callers=4  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::IsValidModel(undefined4 param_1)

{
  int *piVar1;
  
  piVar1 = (int *)GetModelInfo(param_1);
  if ((piVar1 != (int *)0x0) && (*piVar1 != -0x14)) {
    return 1;
  }
  return 0;
}

/* ---- 100b3d10 game::GetModelInfoChecked  size=40  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::GetModelInfoChecked(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = GetModelInfo(param_1);
  return *(undefined4 *)(iVar1 + 0x1c);
}

/* ---- 100b3d40 game::Unk_100B3D40  size=36  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::Unk_100B3D40(undefined4 param_1,int param_2)

{
  int *piVar1;
  
  piVar1 = (int *)GetModelInfo(param_1);
  piVar1[7] = param_2;
  (**(code **)(*piVar1 + 0x40))(param_2);
  return;
}

/* ---- 100b3d70 game::Unk_100B3D70  size=36  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::Unk_100B3D70(undefined4 param_1,int param_2)

{
  int *piVar1;
  
  piVar1 = (int *)GetModelInfo(param_1);
  piVar1[7] = param_2;
  (**(code **)(*piVar1 + 0x3c))(param_2);
  return;
}

/* ---- 100b3da0 game::Unk_100B3DA0  size=34  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::Unk_100B3DA0(undefined4 param_1,undefined4 param_2)

{
  GetModelInfo(param_1);
  (*(code *)0x4c4bc0)(param_2,0);
  return;
}

/* ---- 100b3dd0 game::SetModelTxd  size=29  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::SetModelTxd(undefined4 param_1,undefined2 param_2)

{
  int iVar1;
  
  iVar1 = GetModelInfo(param_1);
  *(undefined2 *)(iVar1 + 10) = param_2;
  return;
}

/* ---- 100b3df0 game::GetModelTxd  size=57  callers=1  [reversed] ----
 */
/* samp-re: reversed */

uint game::GetModelTxd(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = GetModelInfo(param_1);
  if (iVar1 != 0) {
    return (uint)*(ushort *)(iVar1 + 10);
  }
  return 0xffffffff;
}

/* ---- 100b3e30 game::Unk_100B3E30  size=10  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void game::Unk_100B3E30(undefined4 param_1)

{
  _DAT_009689e0 = param_1;
  return;
}

/* ---- 100b3e40 game::GetModelColInfo  size=40  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::GetModelColInfo(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = GetModelInfo(param_1);
  return *(undefined4 *)(iVar1 + 0x14);
}

/* ---- 100b3e70 game::GetModelRefCount  size=47  callers=7  [reversed] ----
 */
/* samp-re: reversed */

undefined2 game::GetModelRefCount(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = GetModelInfo(param_1);
  return *(undefined2 *)(iVar1 + 8);
}

/* ---- 100b3ea0 game::SetModelRefCount  size=36  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::SetModelRefCount(undefined4 param_1,undefined2 param_2)

{
  int iVar1;
  
  iVar1 = GetModelInfo(param_1);
  if (iVar1 != 0) {
    *(undefined2 *)(iVar1 + 8) = param_2;
  }
  return;
}

/* ---- 100b3ed0 game::ReplaceBuildingModel  size=144  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void game::ReplaceBuildingModel(uint param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 local_50 [15];
  int local_14;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e4808;
  local_c = ExceptionList;
  puVar2 = local_50;
  for (iVar1 = 0xf; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  local_4 = 0;
  iVar1 = *(int *)(_DAT_00b74498 + 4);
  iVar3 = 14000;
  ExceptionList = &local_c;
  do {
    if ((iVar1 != 0) && (param_1 == *(ushort *)(iVar1 + 0x22))) {
      local_14 = iVar1;
      CEntity::RemoveFromWorld();
      CEntity::SetModelIndex(param_2);
    }
    iVar1 = iVar1 + 0x38;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  ExceptionList = local_c;
  return;
}

/* ---- 100b3f60 game::Unk_100B3F60  size=32  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined1 game::Unk_100B3F60(undefined4 param_1)

{
  undefined1 uVar1;
  
  uVar1 = (*(code *)0x410ce0)(param_1,0);
  return uVar1;
}

/* ---- 100b3f80 game::IsTrainModel  size=65  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 game::IsTrainModel(int param_1)

{
  if (param_1 != 0) {
    _DAT_1026b8fc = (uint)*(ushort *)(param_1 + 0x22);
    if ((((_DAT_1026b8fc == 0x21a) || (_DAT_1026b8fc == 0x23a)) || (_DAT_1026b8fc == 0x219)) ||
       ((_DAT_1026b8fc == 0x239 || (_DAT_1026b8fc == 0x1c1)))) {
      return 1;
    }
  }
  return 0;
}

/* ---- 100b3fd0 game::Unk_100B3FD0  size=57  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 game::Unk_100B3FD0(int param_1)

{
  int iVar1;
  
  if ((param_1 != 0) && (iVar1 = *(int *)(param_1 + 0x4c4), iVar1 != 0)) {
    _DAT_1026b900 = iVar1;
    if ((*(int *)(iVar1 + 0x460) != 0) &&
       ((*(uint *)(*(int *)(iVar1 + 0x460) + 0x46c) & 0x100) != 0)) {
      return 1;
    }
  }
  return 0;
}

/* ---- 100b4010 game::FloatSub  size=9  callers=0  [reversed] ----
 */
/* samp-re: reversed */

float10 game::FloatSub(float param_1,float param_2)

{
  return (float10)param_1 - (float10)param_2;
}

/* ---- 100b4020 game::FloatDifference  size=33  callers=9  [reversed] ----
 */
/* samp-re: reversed */

float10 game::FloatDifference(float param_1,float param_2)

{
  if (param_2 <= param_1) {
    return (float10)param_1 - (float10)param_2;
  }
  return (float10)param_2 - (float10)param_1;
}

/* ---- 100b4050 game::NormalizeAngle  size=43  callers=4  [reversed] ----
 */
/* samp-re: reversed */

float10 game::NormalizeAngle(float param_1)

{
  float10 fVar1;
  
  fVar1 = (float10)param_1;
  if ((float10)180.0 < fVar1) {
    fVar1 = fVar1 - (float10)360.0;
  }
  if (fVar1 < (float10)-180.0) {
    fVar1 = fVar1 + (float10)360.0;
  }
  return fVar1;
}

/* ---- 100b4080 game::Distance2DSq  size=33  callers=0  [reversed] ----
 */
/* samp-re: reversed */

float10 game::Distance2DSq(float param_1,float param_2,float param_3,float param_4)

{
  return ((float10)param_1 - (float10)param_3) * ((float10)param_1 - (float10)param_3) +
         ((float10)param_2 - (float10)param_4) * ((float10)param_2 - (float10)param_4);
}

/* ---- 100b40b0 game::Distance2D  size=35  callers=0  [reversed] ----
 */
/* samp-re: reversed */

float10 game::Distance2D(float param_1,float param_2,float param_3,float param_4)

{
  return SQRT(((float10)param_1 - (float10)param_3) * ((float10)param_1 - (float10)param_3) +
              ((float10)param_2 - (float10)param_4) * ((float10)param_2 - (float10)param_4));
}

/* ---- 100b40e0 game::Distance3D  size=51  callers=4  [reversed] ----
 */
/* samp-re: reversed */

float10 game::Distance3D(float param_1,float param_2,float param_3,float param_4,float param_5,
                        float param_6)

{
  return SQRT(((float10)param_1 - (float10)param_4) * ((float10)param_1 - (float10)param_4) +
              ((float10)param_2 - (float10)param_5) * ((float10)param_2 - (float10)param_5) +
              ((float10)param_3 - (float10)param_6) * ((float10)param_3 - (float10)param_6));
}

/* ---- 100b4120 game::Distance3DSq  size=49  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::Distance3DSq(void)

{
  return;
}

/* ---- 100b4160 game::VecDistanceSq  size=49  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::VecDistanceSq(void)

{
  return;
}

/* ---- 100b41a0 game::VecNormaliseGta  size=15  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::VecNormaliseGta(void)

{
  (*(code *)0x59c910)();
  return;
}

/* ---- 100b41b0 game::VecLengthSq  size=35  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::VecLengthSq(void)

{
  return;
}

/* ---- 100b41e0 game::IsValidNormal  size=104  callers=1  [reversed] ----
 */
/* samp-re: reversed */

ushort game::IsValidNormal(float *param_1)

{
  float fVar1;
  ushort uVar2;
  
  fVar1 = *param_1;
  uVar2 = (ushort)(fVar1 < 1.0) << 8 | (ushort)NAN(fVar1) << 10 | (ushort)(fVar1 == 1.0) << 0xe;
  if (fVar1 < 1.0 != (fVar1 == 1.0)) {
    fVar1 = *param_1;
    uVar2 = (ushort)(fVar1 < -1.0) << 8 | (ushort)NAN(fVar1) << 10 | (ushort)(fVar1 == -1.0) << 0xe;
    if (fVar1 >= -1.0) {
      fVar1 = param_1[1];
      uVar2 = (ushort)(fVar1 < 1.0) << 8 | (ushort)NAN(fVar1) << 10 | (ushort)(fVar1 == 1.0) << 0xe;
      if (fVar1 < 1.0 != (fVar1 == 1.0)) {
        fVar1 = param_1[1];
        uVar2 = (ushort)(fVar1 < -1.0) << 8 | (ushort)NAN(fVar1) << 10 |
                (ushort)(fVar1 == -1.0) << 0xe;
        if (fVar1 >= -1.0) {
          fVar1 = param_1[2];
          uVar2 = (ushort)(fVar1 < 1.0) << 8 | (ushort)NAN(fVar1) << 10 |
                  (ushort)(fVar1 == 1.0) << 0xe;
          if (fVar1 < 1.0 != (fVar1 == 1.0)) {
            fVar1 = param_1[2];
            uVar2 = (ushort)(fVar1 < -1.0) << 8 | (ushort)NAN(fVar1) << 10 |
                    (ushort)(fVar1 == -1.0) << 0xe;
            if (fVar1 >= -1.0) {
              return CONCAT11((char)(uVar2 >> 8),1);
            }
          }
        }
      }
    }
  }
  return uVar2;
}

/* ---- 100b4250 game::IsValidSpeed  size=104  callers=1  [reversed] ----
 */
/* samp-re: reversed */

ushort game::IsValidSpeed(float *param_1)

{
  float fVar1;
  ushort uVar2;
  
  fVar1 = *param_1;
  uVar2 = (ushort)(fVar1 < 100.0) << 8 | (ushort)NAN(fVar1) << 10 | (ushort)(fVar1 == 100.0) << 0xe;
  if (fVar1 < 100.0) {
    fVar1 = *param_1;
    uVar2 = (ushort)(fVar1 < -100.0) << 8 | (ushort)NAN(fVar1) << 10 |
            (ushort)(fVar1 == -100.0) << 0xe;
    if (fVar1 >= -100.0 && (fVar1 == -100.0) == 0) {
      fVar1 = param_1[1];
      uVar2 = (ushort)(fVar1 < 100.0) << 8 | (ushort)NAN(fVar1) << 10 |
              (ushort)(fVar1 == 100.0) << 0xe;
      if (fVar1 < 100.0) {
        fVar1 = param_1[1];
        uVar2 = (ushort)(fVar1 < -100.0) << 8 | (ushort)NAN(fVar1) << 10 |
                (ushort)(fVar1 == -100.0) << 0xe;
        if (fVar1 >= -100.0 && (fVar1 == -100.0) == 0) {
          fVar1 = param_1[2];
          uVar2 = (ushort)(fVar1 < 100.0) << 8 | (ushort)NAN(fVar1) << 10 |
                  (ushort)(fVar1 == 100.0) << 0xe;
          if (fVar1 < 100.0) {
            fVar1 = param_1[2];
            uVar2 = (ushort)(fVar1 < -100.0) << 8 | (ushort)NAN(fVar1) << 10 |
                    (ushort)(fVar1 == -100.0) << 0xe;
            if (fVar1 >= -100.0 && (fVar1 == -100.0) == 0) {
              return CONCAT11((char)(uVar2 >> 8),1);
            }
          }
        }
      }
    }
  }
  return uVar2;
}

/* ---- 100b42c0 game::IsValidPosition  size=104  callers=3  [reversed] ----
 */
/* samp-re: reversed */

ushort game::IsValidPosition(float *param_1)

{
  float fVar1;
  ushort uVar2;
  
  fVar1 = *param_1;
  uVar2 = (ushort)(fVar1 < 20000.0) << 8 | (ushort)NAN(fVar1) << 10 |
          (ushort)(fVar1 == 20000.0) << 0xe;
  if (fVar1 < 20000.0) {
    fVar1 = *param_1;
    uVar2 = (ushort)(fVar1 < -20000.0) << 8 | (ushort)NAN(fVar1) << 10 |
            (ushort)(fVar1 == -20000.0) << 0xe;
    if (fVar1 >= -20000.0 && (fVar1 == -20000.0) == 0) {
      fVar1 = param_1[1];
      uVar2 = (ushort)(fVar1 < 20000.0) << 8 | (ushort)NAN(fVar1) << 10 |
              (ushort)(fVar1 == 20000.0) << 0xe;
      if (fVar1 < 20000.0) {
        fVar1 = param_1[1];
        uVar2 = (ushort)(fVar1 < -20000.0) << 8 | (ushort)NAN(fVar1) << 10 |
                (ushort)(fVar1 == -20000.0) << 0xe;
        if (fVar1 >= -20000.0 && (fVar1 == -20000.0) == 0) {
          fVar1 = param_1[2];
          uVar2 = (ushort)(fVar1 < 100000.0) << 8 | (ushort)NAN(fVar1) << 10 |
                  (ushort)(fVar1 == 100000.0) << 0xe;
          if (fVar1 < 100000.0) {
            fVar1 = param_1[2];
            uVar2 = (ushort)(fVar1 < -10000.0) << 8 | (ushort)NAN(fVar1) << 10 |
                    (ushort)(fVar1 == -10000.0) << 0xe;
            if (fVar1 >= -10000.0 && (fVar1 == -10000.0) == 0) {
              return CONCAT11((char)(uVar2 >> 8),1);
            }
          }
        }
      }
    }
  }
  return uVar2;
}

/* ---- 100b4330 game::Unk_100B4330  size=24  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::Unk_100B4330(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  (*(code *)0x59c730)(param_1,param_2,param_3);
  return;
}

/* ---- 100b4350 game::Unk_100B4350  size=21  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::Unk_100B4350(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  (*(code *)0x59c790)(param_1,param_2,param_3);
  return;
}

/* ---- 100b4370 game::Unk_100B4370  size=24  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::Unk_100B4370(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  (*(code *)0x59c810)(param_1,param_2,param_3);
  return;
}

/* ---- 100b4390 game::CrossProduct  size=59  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::CrossProduct(float *param_1,float *param_2,float *param_3)

{
  *param_1 = param_3[2] * param_2[1] - param_3[1] * param_2[2];
  param_1[1] = *param_3 * param_2[2] - param_3[2] * *param_2;
  param_1[2] = param_3[1] * *param_2 - *param_3 * param_2[1];
  return;
}

/* ---- 100b43d0 game::VecLength  size=37  callers=0  [reversed] ----
 */
/* samp-re: reversed */

float10 game::VecLength(float *param_1)

{
  return SQRT((float10)param_1[2] * (float10)param_1[2] +
              (float10)param_1[1] * (float10)param_1[1] + (float10)*param_1 * (float10)*param_1);
}

/* ---- 100b4400 game::VecLengthSq2  size=35  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::VecLengthSq2(void)

{
  return;
}

/* ---- 100b4430 game::VecNormalize  size=67  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::VecNormalize(float *param_1,float *param_2)

{
  float fVar1;
  
  fVar1 = 1.0 / SQRT(param_2[2] * param_2[2] + param_2[1] * param_2[1] + *param_2 * *param_2);
  *param_1 = fVar1 * *param_2;
  param_1[1] = fVar1 * param_2[1];
  param_1[2] = fVar1 * param_2[2];
  return;
}

/* ---- 100b4480 game::ProjectPoint  size=92  callers=12  [reversed] ----
 */
/* samp-re: reversed */

void game::ProjectPoint(float *param_1,float *param_2,float *param_3)

{
  *param_1 = *param_2 * *param_3 + param_2[4] * param_3[1] + param_2[8] * param_3[2] + param_2[0xc];
  param_1[1] = param_2[1] * *param_3 + param_2[5] * param_3[1] + param_2[9] * param_3[2] +
               param_2[0xd];
  param_1[2] = param_2[2] * *param_3 + param_2[6] * param_3[1] + param_2[10] * param_3[2] +
               param_2[0xe];
  return;
}

/* ---- 100b44e0 game::MatrixToQuaternionRaw  size=405  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void game::MatrixToQuaternionRaw
               (float param_1,float param_2,float param_3,float param_4,float param_5,float param_6,
               float param_7,float param_8,float param_9,float *param_10,float *param_11,
               float *param_12,float *param_13)

{
  float fVar1;
  float fVar2;
  float fVar3;
  double dVar4;
  double dVar5;
  double dVar6;
  undefined4 local_4;
  
  fVar1 = param_1 + param_5 + param_9 + 1.0;
  if (fVar1 < 0.0) {
    fVar1 = 0.0;
  }
  local_4 = SQRT(fVar1) * 0.5;
  fVar1 = ((param_1 + 1.0) - param_5) - param_9;
  if (fVar1 < 0.0) {
    fVar1 = 0.0;
  }
  fVar1 = SQRT(fVar1) * 0.5;
  fVar2 = 1.0 - param_1;
  fVar3 = (param_5 + fVar2) - param_9;
  if (fVar3 < 0.0) {
    fVar3 = 0.0;
  }
  param_1 = SQRT(fVar3) * 0.5;
  param_9 = (fVar2 - param_5) + param_9;
  if (param_9 < 0.0) {
    param_9 = 0.0;
  }
  param_5 = SQRT(param_9) * 0.5;
  if (local_4 < 0.0) {
    local_4 = 0.0;
  }
  if (fVar1 < 0.0) {
    fVar1 = 0.0;
  }
  if (param_1 < 0.0) {
    param_1 = 0.0;
  }
  if (param_5 < 0.0) {
    param_5 = 0.0;
  }
  dVar4 = __copysign((double)fVar1,(double)(param_8 - param_6));
  dVar5 = __copysign((double)param_1,(double)(param_3 - param_7));
  dVar6 = __copysign((double)param_5,(double)(param_4 - param_2));
  *param_10 = local_4;
  *param_11 = (float)dVar4;
  *param_12 = (float)dVar5;
  *param_13 = (float)dVar6;
  return;
}

/* ---- 100b4680 game::QuaternionToMatrixRaw  size=205  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void game::QuaternionToMatrixRaw
               (float param_1,float param_2,float param_3,float param_4,float *param_5,
               float *param_6,float *param_7,float *param_8,float *param_9,float *param_10,
               float *param_11,float *param_12,float *param_13)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  fVar1 = param_1 * param_1;
  fVar3 = param_2 * param_2;
  fVar2 = param_3 * param_3;
  fVar4 = param_4 * param_4;
  *param_5 = ((fVar3 - fVar2) - fVar4) + fVar1;
  *param_9 = ((fVar2 - fVar3) - fVar4) + fVar1;
  *param_13 = (fVar4 - (fVar2 + fVar3)) + fVar1;
  fVar1 = param_1 * param_4 + param_2 * param_3;
  *param_8 = fVar1 + fVar1;
  fVar1 = param_2 * param_3 - param_1 * param_4;
  *param_6 = fVar1 + fVar1;
  fVar1 = param_2 * param_4 - param_1 * param_3;
  *param_11 = fVar1 + fVar1;
  fVar1 = param_1 * param_3 + param_2 * param_4;
  *param_7 = fVar1 + fVar1;
  fVar1 = param_1 * param_2 + param_3 * param_4;
  *param_12 = fVar1 + fVar1;
  fVar1 = param_3 * param_4 - param_1 * param_2;
  *param_10 = fVar1 + fVar1;
  return;
}

/* ---- 100b4750 game::SumOfSquares  size=29  callers=0  [reversed] ----
 */
/* samp-re: reversed */

float10 game::SumOfSquares(float param_1,float param_2,float param_3)

{
  return (float10)param_3 * (float10)param_3 +
         (float10)param_2 * (float10)param_2 + (float10)param_1 * (float10)param_1;
}

/* ---- 100b4770 game::DotProduct  size=29  callers=0  [reversed] ----
 */
/* samp-re: reversed */

float10 game::DotProduct(float *param_1,float *param_2)

{
  return (float10)*param_1 * (float10)*param_2 +
         (float10)param_1[1] * (float10)param_2[1] + (float10)param_1[2] * (float10)param_2[2];
}

/* ---- 100b4790 game::QuaternionFromVectors  size=346  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::QuaternionFromVectors(float *param_1,float *param_2,float *param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float local_8;
  float local_4;
  
  fVar1 = *param_2;
  fVar2 = param_2[1];
  fVar3 = param_2[2];
  fVar4 = *param_3;
  fVar5 = param_3[1];
  fVar6 = param_3[2];
  fVar7 = fVar6 * fVar2 - fVar5 * fVar3;
  param_3 = (float *)(fVar4 * fVar1 + fVar5 * fVar2 + fVar6 * fVar3 +
                     SQRT((fVar1 * fVar1 + fVar2 * fVar2 + fVar3 * fVar3) *
                          (fVar4 * fVar4 + fVar5 * fVar5 + fVar6 * fVar6)));
  local_8 = fVar4 * fVar3 - fVar6 * fVar1;
  local_4 = fVar5 * fVar1 - fVar4 * fVar2;
  if ((float)param_3 < 0.0001) {
    fVar7 = -fVar3;
    param_3 = (float *)0x0;
    local_8 = fVar2;
    local_4 = fVar1;
  }
  fVar1 = 1.0 / SQRT(fVar7 * fVar7 +
                     local_8 * local_8 + local_4 * local_4 + (float)param_3 * (float)param_3);
  param_1[1] = fVar1 * fVar7;
  param_1[2] = fVar1 * local_8;
  param_1[3] = fVar1 * local_4;
  *param_1 = fVar1 * (float)param_3;
  return;
}

/* ---- 100b48f0 game::QuaternionLengthSq  size=46  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::QuaternionLengthSq(void)

{
  return;
}

/* ---- 100b4920 game::VecScale  size=37  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::VecScale(float *param_1,float *param_2,float param_3)

{
  *param_1 = param_3 * *param_2;
  param_1[1] = param_3 * param_2[1];
  param_1[2] = param_3 * param_2[2];
  return;
}

/* ---- 100b4950 game::Unk_100B4950  size=42  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::Unk_100B4950(undefined4 param_1,undefined4 param_2)

{
  (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7eb5c0))(param_1,param_2);
  return;
}

/* ---- 100b4980 game::MatrixToQuaternion2  size=78  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void game::MatrixToQuaternion2(undefined4 param_1,undefined4 *param_2)

{
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 *local_c;
  code *local_8;
  
  local_c = &local_1c;
  local_8 = (code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7eb5c0);
  (*local_8)(local_c,param_1);
  *param_2 = local_10;
  param_2[1] = local_1c;
  param_2[2] = local_18;
  param_2[3] = local_14;
  return;
}

/* ---- 100b49d0 game::MatrixToQuaternion3  size=65  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::MatrixToQuaternion3(undefined4 *param_1,int param_2)

{
  MatrixToQuaternionRaw
            (*param_1,param_1[1],param_1[2],param_1[4],param_1[5],param_1[6],param_1[8],param_1[9],
             param_1[10],param_2,param_2 + 4,param_2 + 8,param_2 + 0xc);
  return;
}

/* ---- 100b4a20 game::MatrixToQuaternion  size=65  callers=4  [reversed] ----
 */
/* samp-re: reversed */

void game::MatrixToQuaternion(undefined4 *param_1,int param_2)

{
  MatrixToQuaternionRaw
            (*param_1,param_1[1],param_1[2],param_1[4],param_1[5],param_1[6],param_1[8],param_1[9],
             param_1[10],param_2,param_2 + 4,param_2 + 8,param_2 + 0xc);
  return;
}

/* ---- 100b4a70 game::QuaternionToMatrixN  size=280  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::QuaternionToMatrixN(float *param_1,float *param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  
  fVar1 = param_1[1];
  fVar2 = param_1[2];
  fVar3 = param_1[3];
  fVar7 = 2.0 / (*param_1 * *param_1 +
                param_1[3] * param_1[3] + param_1[2] * param_1[2] + param_1[1] * param_1[1]);
  fVar5 = fVar7 * fVar1;
  fVar6 = fVar7 * fVar2;
  fVar7 = fVar7 * fVar3;
  fVar4 = *param_1;
  *param_2 = 1.0 - (fVar7 * fVar3 + fVar6 * fVar2);
  param_2[1] = fVar4 * fVar7 + fVar6 * fVar1;
  param_2[2] = fVar5 * fVar3 - fVar6 * fVar4;
  param_2[4] = fVar6 * fVar1 - fVar4 * fVar7;
  param_2[5] = 1.0 - (fVar7 * fVar3 + fVar5 * fVar1);
  param_2[6] = fVar4 * fVar5 + fVar7 * fVar2;
  param_2[8] = fVar6 * fVar4 + fVar5 * fVar3;
  param_2[9] = fVar7 * fVar2 - fVar4 * fVar5;
  param_2[10] = 1.0 - (fVar6 * fVar2 + fVar5 * fVar1);
  return;
}

/* ---- 100b4b90 game::QuaternionToMatrix3  size=65  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::QuaternionToMatrix3(undefined4 *param_1,int param_2)

{
  QuaternionToMatrixRaw
            (*param_1,param_1[1],param_1[2],param_1[3],param_2,param_2 + 4,param_2 + 8,
             param_2 + 0x10,param_2 + 0x14,param_2 + 0x18,param_2 + 0x20,param_2 + 0x24,
             param_2 + 0x28);
  return;
}

/* ---- 100b4bf0 game::Slerp  size=124  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void game::Slerp(undefined4 param_1,undefined4 *param_2,undefined4 *param_3,undefined4 param_4)

{
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined1 local_10 [4];
  undefined4 *puStack_c;
  
  local_14 = *param_2;
  local_20 = param_2[1];
  local_1c = param_2[2];
  local_18 = param_2[3];
  local_24 = *param_3;
  local_30 = param_3[1];
  local_2c = param_3[2];
  local_28 = param_3[3];
  DxSlerp(local_10,&local_20,&local_30,param_4);
  *puStack_c = local_14;
  puStack_c[1] = local_20;
  puStack_c[2] = local_1c;
  puStack_c[3] = local_18;
  return;
}

/* ---- 100b4c70 game::NormalizeQuaternion  size=82  callers=8  [reversed] ----
 */
/* samp-re: reversed */

void game::NormalizeQuaternion(undefined4 *param_1)

{
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 uStack_c;
  
  local_20 = param_1[1];
  local_1c = param_1[2];
  local_14 = *param_1;
  local_18 = param_1[3];
  DxNormalize(&local_10,&local_20);
  *param_1 = uStack_c;
  param_1[1] = local_18;
  param_1[2] = local_14;
  param_1[3] = local_10;
  return;
}

/* ---- 100b4cd0 game::EulerToQuaternion  size=183  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::EulerToQuaternion(float *param_1,float *param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float10 fVar5;
  float10 fVar6;
  
  fVar5 = (float10)fcos((float10)param_1[2] * (float10)0.5);
  fVar6 = (float10)fcos((float10)param_1[1] * (float10)0.5);
  fVar1 = (float)fVar6;
  fVar6 = (float10)fcos((float10)*param_1 * (float10)0.5);
  fVar2 = (float)fVar6;
  fVar6 = (float10)fsin((float10)param_1[2] * (float10)0.5);
  fVar3 = (float)fVar6;
  fVar6 = (float10)fsin((float10)param_1[1] * (float10)0.5);
  fVar4 = (float)fVar6;
  fVar6 = (float10)fsin((float10)*param_1 * (float10)0.5);
  *param_2 = (float)((float10)(float)((float10)fVar4 * fVar6) * (float10)fVar3 +
                    (float10)fVar2 * (float10)fVar1 * fVar5);
  param_2[1] = (float)((float10)fVar1 * fVar6 * fVar5 -
                      (float10)fVar4 * (float10)fVar3 * (float10)fVar2);
  param_2[2] = (float)((float10)fVar4 * (float10)fVar2 * fVar5 +
                      fVar6 * (float10)fVar3 * (float10)fVar1);
  param_2[3] = (float)((float10)fVar3 * (float10)fVar2 * (float10)fVar1 -
                      (float10)(float)((float10)fVar4 * fVar6) * fVar5);
  return;
}

/* ---- 100b4d90 game::QuaternionToEuler  size=168  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::QuaternionToEuler(float *param_1,float *param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float10 fVar5;
  
  fVar1 = *param_1 * *param_1;
  fVar2 = param_1[1] * param_1[1];
  fVar3 = param_1[2] * param_1[2];
  fVar4 = param_1[3] * param_1[3];
  fVar5 = (float10)param_1[3] * (float10)*param_1 + (float10)param_1[2] * (float10)param_1[1];
  fVar5 = (float10)fpatan(fVar5 + fVar5,
                          (((float10)fVar2 - (float10)fVar3) - (float10)fVar4) + (float10)fVar1);
  *param_2 = (float)fVar5;
  fVar5 = (float10)FUN_100cbdb0();
  param_2[1] = (float)fVar5;
  fVar5 = (float10)param_1[1] * (float10)*param_1 + (float10)param_1[3] * (float10)param_1[2];
  fVar5 = (float10)fpatan(fVar5 + fVar5,
                          ((float10)fVar4 - ((float10)fVar3 + (float10)fVar2)) + (float10)fVar1);
  param_2[2] = (float)fVar5;
  return;
}

/* ---- 100b4e40 game::Unk_100B4E40  size=24  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::Unk_100B4E40(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  (*(code *)0x7eddc0)(param_1,param_2,param_3);
  return;
}

/* ---- 100b4e60 game::TransformPoint  size=47  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::TransformPoint(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  if (DAT_1026e870 == 2) {
    DAT_101173e4 = (code *)0x7eddd0;
  }
  (*DAT_101173e4)(param_1,param_2,1,param_3);
  return;
}

/* ---- 100b4e90 game::RepeatMatrixCall  size=31  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined8 game::RepeatMatrixCall(void)

{
  undefined4 in_EAX;
  undefined4 in_EDX;
  
  (*DAT_1026dcd8)(DAT_1026dcd4,DAT_1026dcd0);
  return CONCAT44(in_EDX,in_EAX);
}

/* ---- 100b4eb0 game::InvertMatrix  size=76  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined8 game::InvertMatrix(undefined4 param_1,undefined4 param_2)

{
  code *pcVar1;
  
  pcVar1 = (code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7f2070);
  DAT_1026dcd0 = param_2;
  DAT_1026dcd4 = param_1;
  DAT_1026dcd8 = pcVar1;
  (*pcVar1)(param_1,param_2);
  return CONCAT44(param_1,pcVar1);
}

/* ---- 100b4f00 game::RotateMatrixAxis  size=72  callers=7  [reversed] ----
 */
/* samp-re: reversed */

void game::RotateMatrixAxis(undefined4 param_1,int param_2,undefined4 param_3)

{
  DAT_1011740c = (code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7f1fd0);
  (*DAT_1011740c)(param_1,&DAT_101173e8 + param_2 * 0xc,param_3,1);
  return;
}

/* ---- 100b4f50 game::RotateFrame  size=68  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::RotateFrame(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7eb7c0))
            (param_1,&DAT_101173e8 + param_2 * 0xc,param_3,param_4);
  return;
}

/* ---- 100b4fa0 game::MatrixComponentToAngle  size=110  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void game::MatrixComponentToAngle(undefined4 param_1,int param_2,undefined4 *param_3)

{
  param_2 = param_2 * 0xc;
  _DAT_1026dcec = *(undefined4 *)(&DAT_101173e8 + param_2);
  _DAT_1026dcf0 = *(undefined4 *)(&DAT_101173ec + param_2);
  _DAT_1026dcf4 = *(undefined4 *)(&DAT_101173f0 + param_2);
  (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7f2720))
            (param_1,&DAT_1026dcec,&DAT_1026cccc,&DAT_1026dce0);
  *param_3 = _DAT_1026cccc;
  return;
}

/* ---- 100b5010 game::Unk_100B5010  size=46  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void game::Unk_100B5010(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7eba80))(param_1,param_2,param_3);
  return;
}

/* ---- 100b5040 game::MatrixRotate  size=57  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::MatrixRotate(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7f1fd0))(param_1,param_2,param_3,1);
  return;
}

/* ---- 100b5080 game::Unk_100B5080  size=42  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::Unk_100B5080(undefined4 param_1,undefined4 param_2)

{
  (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7f1920))(param_1,param_2);
  return;
}

/* ---- 100b50b0 game::MatrixScale  size=45  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::MatrixScale(undefined4 param_1,undefined4 param_2)

{
  (*(code *)((-(uint)(DAT_1026e870 != 1) & 0x40) + 0x7f22c0))(param_1,param_2,1);
  return;
}

/* ---- 100b50e0 game::DegToHeading  size=102  callers=4  [reversed] ----
 */
/* samp-re: reversed */

float10 game::DegToHeading(float param_1)

{
  if ((param_1 <= 360.0) && (0.0 <= param_1)) {
    if (180.0 < param_1) {
      return -((float10)3.1415927 -
              ((float10)param_1 - (float10)180.0) * (float10)3.1415927 * (float10)0.0055555557);
    }
    return (float10)param_1 * (float10)3.1415927 * (float10)0.0055555557;
  }
  return (float10)0.0;
}

/* ---- 100b5150 game::DegToHeadingNeg  size=114  callers=0  [reversed] ----
 */
/* samp-re: reversed */

float10 game::DegToHeadingNeg(float param_1)

{
  if ((param_1 <= 360.0) && (0.0 <= param_1)) {
    if (180.0 < param_1) {
      return -((float10)3.1415927 -
              ((float10)param_1 - (float10)180.0) * (float10)3.1415927 * (float10)0.0055555557) *
             (float10)-1.0;
    }
    return (float10)param_1 * (float10)3.1415927 * (float10)0.0055555557 * (float10)-1.0;
  }
  return (float10)0.0;
}

/* ---- 100b51d0 game::FastSqrt  size=52  callers=0  [reversed] ----
 */
/* samp-re: reversed */

float10 game::FastSqrt(float param_1)

{
  float fVar1;
  
  fVar1 = (float)(0x5f3759d5 - ((int)param_1 >> 1));
  return ((float10)1.5 - (float10)param_1 * (float10)0.5 * (float10)fVar1 * (float10)fVar1) *
         (float10)fVar1 * (float10)param_1;
}

/* ---- 100b5210 game::IsNumeric  size=38  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined1 game::IsNumeric(char *param_1)

{
  char cVar1;
  
  cVar1 = *param_1;
  while( true ) {
    if (cVar1 == '\0') {
      return 1;
    }
    if ((cVar1 < '0') || ('9' < cVar1)) break;
    cVar1 = param_1[1];
    param_1 = param_1 + 1;
  }
  return 0;
}

/* ---- 100b5240 game::Unk_100B5240  size=119  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void game::Unk_100B5240(void)

{
  DAT_1026dcf8 = _DAT_00c402d8;
  _DAT_1026dcfc = (*(code *)0x7f37c0)(_DAT_00c402d8);
  if (_DAT_1026dcfc == 0) {
    CChat::AddInfoMessage(g_pChat,"No texture!");
  }
  _DAT_00b4e690 = _DAT_1026dcfc;
  _DAT_00b4e68c = _DAT_1026dcfc;
  _DAT_00b4e47c = _DAT_1026dcfc;
  _DAT_00b4e3ec = _DAT_1026dcfc;
  _DAT_008a7780 = 0x40000000;
  return;
}

/* ---- 100b52c0 game::SaveRasterBmp  size=102  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::SaveRasterBmp(undefined4 param_1,undefined4 param_2)

{
  DAT_1026ccc8 = (*(code *)0x8026e0)(DAT_1026bc54,DAT_1026b8f8,DAT_1026bc50);
  (*(code *)0x8027a0)(DAT_1026ccc8);
  (*(code *)0x804250)(DAT_1026ccc8,param_1);
  (*(code *)0x7ce990)(DAT_1026ccc8,param_2);
  (*(code *)0x802740)(DAT_1026ccc8);
  return;
}

/* ---- 100b5330 game::DumpRasters  size=206  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void game::DumpRasters(void)

{
  DAT_1026dcf8 = _DAT_00c402d8;
  DAT_1026bc50 = *(undefined4 *)(_DAT_00c402d8 + 0x14);
  DAT_1026b8f8 = *(undefined4 *)(_DAT_00c402d8 + 0x10);
  DAT_1026bc54 = *(undefined4 *)(_DAT_00c402d8 + 0xc);
  if (_DAT_00c402d8 != 0) {
    SaveRasterBmp(_DAT_00c402d8,"Raster1.bmp");
    CChat::AddInfoMessage
              (g_pChat,"Width %u Height: %u Depth: %u",DAT_1026bc54,DAT_1026b8f8,DAT_1026bc50);
  }
  if (DAT_1026dd00 != 0) {
    DAT_1026bc50 = *(undefined4 *)(DAT_1026dd00 + 0x14);
    DAT_1026b8f8 = *(undefined4 *)(DAT_1026dd00 + 0x10);
    DAT_1026bc54 = *(undefined4 *)(DAT_1026dd00 + 0xc);
    if (DAT_1026dd00 != 0) {
      SaveRasterBmp(DAT_1026dd00,"Raster2.bmp");
      CChat::AddInfoMessage
                (g_pChat,"Width %u Height: %u Depth: %u",DAT_1026bc54,DAT_1026b8f8,DAT_1026bc50);
    }
  }
  return;
}

/* ---- 100b5400 game::CreateRasters  size=132  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void game::CreateRasters(void)

{
  if ((DAT_1026dd00 == 0) && (DAT_1026dd04 == 0)) {
    DAT_1026dcf8 = _DAT_00c402d8;
    DAT_1026bc50 = *(undefined4 *)(_DAT_00c402d8 + 0x14);
    DAT_1026b8f8 = *(undefined4 *)(_DAT_00c402d8 + 0x10);
    DAT_1026bc54 = *(undefined4 *)(_DAT_00c402d8 + 0xc);
    DAT_1026dd00 = (*(code *)0x7fb230)(0x800,0x400,DAT_1026bc50,5);
    DAT_1026dd04 = (*(code *)0x7fb230)(0x800,0x400,DAT_1026bc50,1);
  }
  return;
}

/* ---- 100b5490 game::RenderToRasters  size=117  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined8 game::RenderToRasters(void)

{
  int iVar1;
  undefined4 in_EAX;
  undefined4 in_EDX;
  
  CreateRasters();
  iVar1 = *DAT_10117410;
  DAT_1026dd08 = *(undefined4 *)(iVar1 + 0x60);
  DAT_1026dd0c = *(undefined4 *)(iVar1 + 100);
  _DAT_00c9bcc0 = iVar1;
  *(undefined4 *)(iVar1 + 0x60) = DAT_1026dd00;
  *(undefined4 *)(iVar1 + 100) = DAT_1026dd04;
  (*(code *)0x734650)();
  (*(code *)0x53df40)();
  (*(code *)0x732f30)();
  *(undefined4 *)(iVar1 + 0x60) = DAT_1026dd08;
  *(undefined4 *)(iVar1 + 100) = DAT_1026dd0c;
  return CONCAT44(in_EDX,in_EAX);
}

/* ---- 100b5510 game::Unk_100B5510  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::Unk_100B5510(undefined4 param_1,undefined4 param_2)

{
  (*(code *)0x53fb70)(0);
  (*(code *)0x541a70)(param_1,param_2);
  return;
}

/* ---- 100b5530 game::FileExists  size=26  callers=9  [reversed] ----
 */
/* samp-re: reversed */

bool game::FileExists(undefined4 param_1)

{
  int iVar1;
  undefined1 local_24 [36];
  
  iVar1 = __stat(param_1,local_24);
  return iVar1 == 0;
}

/* ---- 100b5550 game::SanitizeText  size=40  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::SanitizeText(byte *param_1)

{
  byte *pbVar1;
  byte bVar2;
  
  bVar2 = *param_1;
  while (bVar2 != 0) {
    if ((0x7f < *param_1) || (*param_1 < 0x20)) {
      *param_1 = 0x20;
    }
    pbVar1 = param_1 + 1;
    param_1 = param_1 + 1;
    bVar2 = *pbVar1;
  }
  return;
}

/* ---- 100b5580 game::IsHexChar  size=37  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::IsHexChar(char param_1)

{
  if ((((param_1 < '0') || ('9' < param_1)) && ((param_1 < 'A' || ('F' < param_1)))) &&
     ((param_1 < 'a' || ('f' < param_1)))) {
    return 0;
  }
  return 1;
}

/* ---- 100b55b0 game::IsHexWChar  size=50  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::IsHexWChar(ushort param_1)

{
  if ((((param_1 < 0x30) || (0x39 < param_1)) && ((param_1 < 0x41 || (0x46 < param_1)))) &&
     ((param_1 < 0x61 || (0x66 < param_1)))) {
    return 0;
  }
  return 1;
}

/* ---- 100b55f0 game::ParseColorCode  size=271  callers=1  [reversed] ----
 */
/* samp-re: reversed */

ulong game::ParseColorCode(char *param_1)

{
  char cVar1;
  int iVar2;
  ulong uVar3;
  int extraout_ECX;
  int extraout_ECX_00;
  int extraout_ECX_01;
  int extraout_ECX_02;
  int extraout_ECX_03;
  undefined8 uVar4;
  char local_14 [20];
  
  if (((((*param_1 != '\0') && (*param_1 == '{')) && (cVar1 = param_1[1], cVar1 != '\0')) &&
      (((('/' < cVar1 && (cVar1 < ':')) || (('@' < cVar1 && (cVar1 < 'G')))) ||
       (('`' < cVar1 && (cVar1 < 'g')))))) && (param_1[2] != '\0')) {
    iVar2 = IsHexChar(param_1[2]);
    if ((iVar2 != 0) && (*(char *)(extraout_ECX + 3) != '\0')) {
      iVar2 = IsHexChar(*(char *)(extraout_ECX + 3));
      if ((iVar2 != 0) && (*(char *)(extraout_ECX_00 + 4) != '\0')) {
        iVar2 = IsHexChar(*(char *)(extraout_ECX_00 + 4));
        if ((iVar2 != 0) && (*(char *)(extraout_ECX_01 + 5) != '\0')) {
          iVar2 = IsHexChar(*(char *)(extraout_ECX_01 + 5));
          if ((iVar2 != 0) && (*(char *)(extraout_ECX_02 + 6) != '\0')) {
            uVar4 = IsHexChar(*(char *)(extraout_ECX_02 + 6));
            if ((((int)uVar4 != 0) && (*(char *)(extraout_ECX_03 + 7) != '\0')) &&
               (*(char *)(extraout_ECX_03 + 7) == '}')) {
              local_14[0] = '\0';
              local_14[1] = '\0';
              local_14[2] = '\0';
              local_14[3] = '\0';
              local_14[4] = '\0';
              local_14[5] = '\0';
              local_14[6] = '\0';
              local_14[7] = '\0';
              local_14[8] = '\0';
              local_14[9] = '\0';
              local_14[10] = '\0';
              local_14[0xb] = '\0';
              local_14[0xc] = '\0';
              local_14[0xd] = '\0';
              local_14[0xe] = '\0';
              local_14[0xf] = '\0';
              local_14[0x10] = 0;
              _strncpy(local_14,(char *)((ulonglong)uVar4 >> 0x20),6);
              uVar3 = _strtoul(local_14,(char **)0x0,0x10);
              return uVar3;
            }
          }
        }
      }
    }
  }
  return 0xffffffff;
}

/* ---- 100b5700 game::ParseColorCodeW  size=301  callers=1  [reversed] ----
 */
/* samp-re: reversed */

ulong game::ParseColorCodeW(short *param_1)

{
  int iVar1;
  ulong uVar2;
  int extraout_ECX;
  int extraout_ECX_00;
  int extraout_ECX_01;
  int extraout_ECX_02;
  int extraout_ECX_03;
  int extraout_ECX_04;
  undefined8 uVar3;
  wchar_t local_24 [18];
  
  if (((*param_1 != 0) && (*param_1 == 0x7b)) && (param_1[1] != 0)) {
    iVar1 = IsHexWChar(param_1[1]);
    if ((iVar1 != 0) && (*(short *)(extraout_ECX + 4) != 0)) {
      iVar1 = IsHexWChar(*(short *)(extraout_ECX + 4));
      if ((iVar1 != 0) && (*(short *)(extraout_ECX_00 + 6) != 0)) {
        iVar1 = IsHexWChar(*(short *)(extraout_ECX_00 + 6));
        if ((iVar1 != 0) && (*(short *)(extraout_ECX_01 + 8) != 0)) {
          iVar1 = IsHexWChar(*(short *)(extraout_ECX_01 + 8));
          if ((iVar1 != 0) && (*(short *)(extraout_ECX_02 + 10) != 0)) {
            iVar1 = IsHexWChar(*(short *)(extraout_ECX_02 + 10));
            if ((iVar1 != 0) && (*(short *)(extraout_ECX_03 + 0xc) != 0)) {
              uVar3 = IsHexWChar(*(short *)(extraout_ECX_03 + 0xc));
              if (((int)uVar3 != 0) &&
                 ((*(short *)(extraout_ECX_04 + 0xe) != 0 &&
                  (*(short *)(extraout_ECX_04 + 0xe) == 0x7d)))) {
                local_24[0] = L'\0';
                local_24[1] = L'\0';
                local_24[2] = L'\0';
                local_24[3] = L'\0';
                local_24[4] = L'\0';
                local_24[5] = L'\0';
                local_24[6] = L'\0';
                local_24[7] = L'\0';
                local_24[8] = L'\0';
                local_24[9] = L'\0';
                local_24[10] = L'\0';
                local_24[0xb] = L'\0';
                local_24[0xc] = L'\0';
                local_24[0xd] = L'\0';
                local_24[0xe] = L'\0';
                local_24[0xf] = L'\0';
                local_24[0x10] = 0;
                FUN_100cc2ec(local_24,(int)((ulonglong)uVar3 >> 0x20),6);
                uVar2 = _wcstoul(local_24,(wchar_t **)0x0,0x10);
                return uVar2;
              }
            }
          }
        }
      }
    }
  }
  return 0xffffffff;
}

/* ---- 100b5830 game::StripColorCodes  size=61  callers=9  [reversed] ----
 */
/* samp-re: reversed */

void game::StripColorCodes(char *param_1)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  char *pcVar4;
  
  if (*param_1 != '\0') {
    pcVar4 = param_1 + 8;
    do {
      iVar2 = ParseColorCode(param_1);
      if (iVar2 == -1) {
        param_1 = param_1 + 1;
        pcVar4 = pcVar4 + 1;
      }
      else {
        pcVar3 = pcVar4;
        do {
          cVar1 = *pcVar3;
          pcVar3[(int)param_1 - (int)pcVar4] = cVar1;
          pcVar3 = pcVar3 + 1;
        } while (cVar1 != '\0');
      }
    } while (*param_1 != '\0');
  }
  *param_1 = '\0';
  return;
}

/* ---- 100b5870 game::InsertControlKeys  size=199  callers=2  [reversed] ----
 */
/* samp-re: reversed */

int game::InsertControlKeys(char *param_1,int param_2)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  char local_808 [2052];
  
  pcVar2 = local_808;
  for (iVar3 = 0x200; iVar3 != 0; iVar3 = iVar3 + -1) {
    pcVar2[0] = '\0';
    pcVar2[1] = '\0';
    pcVar2[2] = '\0';
    pcVar2[3] = '\0';
    pcVar2 = pcVar2 + 4;
  }
  *pcVar2 = '\0';
  if (param_1 != (char *)0x0) {
    pcVar2 = param_1;
    do {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    if ((uint)((int)pcVar2 - (int)(param_1 + 1)) < 400) {
      pcVar2 = _strstr(param_1,"~k~");
      if (pcVar2 != (char *)0x0) {
        pcVar2 = param_1;
        do {
          cVar1 = *pcVar2;
          pcVar2[(int)(local_808 + -(int)param_1)] = cVar1;
          pcVar2 = pcVar2 + 1;
        } while (cVar1 != '\0');
        (*(code *)0x69e160)(local_808);
        pcVar2 = local_808;
        do {
          cVar1 = *pcVar2;
          pcVar2 = pcVar2 + 1;
        } while (cVar1 != '\0');
        if ((int)pcVar2 - (int)(local_808 + 1) <= param_2) {
          pcVar2 = local_808;
          iVar3 = (int)param_1 - (int)pcVar2;
          do {
            cVar1 = *pcVar2;
            pcVar2[iVar3] = cVar1;
            pcVar2 = pcVar2 + 1;
          } while (cVar1 != '\0');
          pcVar2 = local_808;
          do {
            cVar1 = *pcVar2;
            pcVar2 = pcVar2 + 1;
          } while (cVar1 != '\0');
          return (int)pcVar2 - (int)(local_808 + 1);
        }
      }
    }
  }
  return 0;
}

/* ---- 100b5940 game::Unk_100B5940  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::Unk_100B5940(undefined4 param_1)

{
  (*(code *)0x745c70)(param_1);
  return;
}

/* ---- 100b5950 game::GetVehicleType  size=106  callers=16  [reversed] ----
 */
/* samp-re: reversed */

byte game::GetVehicleType(int *param_1)

{
  int iVar1;
  
  if (param_1 == (int *)0x0) {
    return 0;
  }
  iVar1 = *param_1;
  if (iVar1 == 0x871120) {
    return 1;
  }
  if (iVar1 == 0x8721a0) {
    return 4;
  }
  if (iVar1 == 0x871360) {
    return 2;
  }
  if (iVar1 == 0x871948) {
    return 5;
  }
  if (iVar1 == 0x871680) {
    return 3;
  }
  if (iVar1 == 0x871528) {
    return 6;
  }
  return (iVar1 != 0x872370) - 1U & 7;
}

/* ---- 100b59c0 game::Unk_100B59C0  size=81  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::Unk_100B59C0(undefined4 param_1)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  
  if (g_pGame != 0) {
    iVar1 = GetModelInfo(param_1);
    if (iVar1 != 0) {
      piVar2 = (int *)GetModelInfo(param_1);
      if (piVar2 != (int *)0x0) {
        uVar3 = (**(code **)(*piVar2 + 0x2c))();
        return uVar3;
      }
    }
  }
  return 0;
}

/* ---- 100b5a20 game::DestroyRwObject  size=57  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::DestroyRwObject(char *param_1)

{
  int iVar1;
  
  if (param_1 != (char *)0x0) {
    if (*param_1 == '\x01') {
      iVar1 = *(int *)(param_1 + 4);
      rw::Unk_100B0F70(param_1);
      if (iVar1 != 0) {
        rw::Unk_100B0F40(iVar1);
      }
    }
    else if (*param_1 == '\x02') {
      rw::Unk_100B13F0();
      return;
    }
  }
  return;
}

/* ---- 100b5a60 game::RenderAtomic  size=59  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::RenderAtomic(char *param_1)

{
  code *pcVar1;
  
  if ((param_1 != (char *)0x0) && (*param_1 == '\x01')) {
    pcVar1 = (code *)rw::Unk_100B0BA0(param_1);
    (*pcVar1)(param_1);
    return 1;
  }
  return 0;
}

/* ---- 100b5aa0 game::RenderRwObject  size=37  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void game::RenderRwObject(char *param_1)

{
  if (param_1 != (char *)0x0) {
    if (*param_1 == '\x01') {
      RenderAtomic();
      return;
    }
    if (*param_1 == '\x02') {
      rw::Unk_100B1140(param_1);
    }
  }
  return;
}

/* ---- 100b5ad0 game::GetModelColRadius  size=74  callers=5  [reversed] ----
 */
/* samp-re: reversed */

float10 game::GetModelColRadius(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = GetModelInfo(param_1);
  if (iVar1 != 0) {
    iVar1 = GetModelInfo(param_1);
    if (*(int *)(iVar1 + 0x14) != 0) {
      return (float10)*(float *)(*(int *)(iVar1 + 0x14) + 0x24);
    }
  }
  return (float10)0.0;
}

/* ---- 100b5b20 game::SetModelColRadius  size=82  callers=0  [reversed] ----
 */
/* samp-re: reversed */

float10 game::SetModelColRadius(undefined4 param_1,float param_2)

{
  int iVar1;
  
  iVar1 = GetModelInfo(param_1);
  if (iVar1 != 0) {
    iVar1 = GetModelInfo(param_1);
    if (*(int *)(iVar1 + 0x14) != 0) {
      *(float *)(*(int *)(iVar1 + 0x14) + 0x24) = param_2;
      return (float10)param_2;
    }
  }
  return (float10)0.0;
}

/* ---- 100b5b80 game::GetModelBoundCenter  size=93  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::GetModelBoundCenter(undefined4 param_1,undefined4 *param_2)

{
  int iVar1;
  
  iVar1 = GetModelInfo(param_1);
  if (iVar1 != 0) {
    iVar1 = GetModelInfo(param_1);
    iVar1 = *(int *)(iVar1 + 0x14);
    if (iVar1 != 0) {
      *param_2 = *(undefined4 *)(iVar1 + 0x18);
      param_2[1] = *(undefined4 *)(iVar1 + 0x1c);
      param_2[2] = *(undefined4 *)(iVar1 + 0x20);
      return 1;
    }
  }
  return 0;
}

/* ---- 100b5be0 game::Unk_100B5BE0  size=41  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined2 game::Unk_100B5BE0(int param_1)

{
  undefined4 in_stack_00000014;
  
  if (param_1 == 0) {
    return 0;
  }
  return in_stack_00000014._2_2_;
}

/* ---- 100b5c10 game::GetModelFlags  size=27  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined1 game::GetModelFlags(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = GetModelInfo(param_1);
  if (iVar1 != 0) {
    return *(undefined1 *)(iVar1 + 0x12);
  }
  return 0;
}

/* ---- 100b5c30 game::GetModelFlags16  size=29  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined2 game::GetModelFlags16(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = GetModelInfo(param_1);
  if (iVar1 != 0) {
    return *(undefined2 *)(iVar1 + 0x12);
  }
  return 0;
}

/* ---- 100b5c50 game::WeaponFire  size=41  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::WeaponFire(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                     undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8,
                     undefined4 param_9)

{
  (*(code *)0x73fb10)(param_2,param_3,param_4,param_5,param_6,param_7,param_8,param_9);
  return;
}

/* ---- 100b5c80 game::WeaponUnk_100B5C80  size=24  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::WeaponUnk_100B5C80(undefined4 param_1,undefined4 param_2)

{
  (*(code *)0x73aac0)(param_2,0,0);
  return;
}

/* ---- 100b5ca0 game::ProcessLineOfSight1  size=27  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::ProcessLineOfSight1(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  (*DAT_10117414)(param_1,param_2,param_3);
  return;
}

/* ---- 100b5cc0 game::ProcessLineOfSight2  size=69  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined1 game::ProcessLineOfSight2(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  DAT_1026dd14 = *DAT_10117418;
  *DAT_10117418 = &DAT_1026ccd0;
  DAT_1026dd18 = (*DAT_10117414)(param_1,param_2,param_3);
  *DAT_10117418 = DAT_1026dd14;
  return DAT_1026dd18;
}

/* ---- 100b5d10 game::Unk_100B5D10  size=36  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined8 game::Unk_100B5D10(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  uVar1 = (*(code *)0x411e70)(param_1,param_2,0);
  return CONCAT44(param_2,uVar1);
}

/* ---- 100b5d40 game::IsLineOfSightClear  size=332  callers=4  [reversed] ----
 */
/* samp-re: reversed */

ulonglong game::IsLineOfSightClear
                    (float *param_1,float *param_2,int param_3,float *param_4,float param_5,
                    char param_6)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 in_EDX;
  undefined8 uVar3;
  undefined4 *puVar4;
  float local_50;
  float local_4c;
  float local_48;
  undefined4 local_44;
  float local_40;
  float local_3c;
  float local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  float local_24;
  float local_1c;
  float local_18;
  float local_14;
  undefined4 local_10;
  float *local_c;
  int local_8;
  
  if ((param_3 == 0) || (*(int *)(param_3 + 0x14) == 0)) {
LAB_100b5e82:
    return CONCAT44(in_EDX,param_3) & 0xffffffffffffff00;
  }
  local_50 = 0.0;
  local_4c = 0.0;
  local_48 = 0.0;
  local_44 = 0;
  local_40 = 0.0;
  local_3c = 0.0;
  local_c = &local_50;
  local_38 = 0.0;
  local_34 = 0;
  param_3 = GetModelInfo(*(undefined2 *)(param_3 + 0x22));
  iVar1 = *(int *)(param_3 + 0x14);
  in_EDX = 0;
  if (iVar1 == 0) goto LAB_100b5e82;
  local_8 = param_3;
  if (param_6 != '\0') {
    local_18 = param_4[1];
    local_1c = *param_4;
    local_14 = param_4[2];
    local_10 = *(undefined4 *)(iVar1 + 0x24);
    uVar3 = Unk_100B3960(&local_1c);
    in_EDX = (undefined4)((ulonglong)uVar3 >> 0x20);
    param_3 = 0;
    if ((int)uVar3 == 0) goto LAB_100b5e82;
  }
  local_30 = 0;
  local_50 = *param_1 - *param_4;
  local_2c = 0;
  local_28 = 0;
  puVar4 = &local_30;
  local_4c = param_1[1] - param_4[1];
  local_48 = param_1[2] - param_4[2];
  local_40 = *param_2 - *param_4;
  local_3c = param_2[1] - param_4[1];
  local_38 = param_2[2] - param_4[2];
  local_24 = *(float *)(iVar1 + 0x24);
  if (0.5 <= local_24) {
    if (1.0 <= local_24) goto LAB_100b5e5b;
  }
  else {
    local_24 = 0.5;
  }
  local_24 = local_24 * 1.5;
LAB_100b5e5b:
  local_24 = local_24 * param_5;
  uVar2 = (*(code *)0x417470)(local_c);
  DAT_1026dd10 = (char)uVar2;
  return CONCAT44(puVar4,uVar2);
}

/* ---- 100b5e90 game::GetEntityPosHeading  size=140  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::GetEntityPosHeading(int param_1,undefined4 *param_2,float *param_3)

{
  float10 fVar1;
  
  if (*(int *)(param_1 + 0x14) == 0) {
    *param_2 = *(undefined4 *)(param_1 + 4);
    param_2[1] = *(undefined4 *)(param_1 + 8);
    param_2[2] = *(undefined4 *)(param_1 + 0xc);
    *param_3 = *(float *)(param_1 + 0x10);
    return;
  }
  *param_2 = *(undefined4 *)(*(int *)(param_1 + 0x14) + 0x30);
  param_2[1] = *(undefined4 *)(*(int *)(param_1 + 0x14) + 0x34);
  param_2[2] = *(undefined4 *)(*(int *)(param_1 + 0x14) + 0x38);
  fVar1 = (float10)fpatan(-(float10)*(float *)(*(int *)(param_1 + 0x14) + 0x10),
                          (float10)*(float *)(*(int *)(param_1 + 0x14) + 0x14));
  fVar1 = fVar1 * (float10)57.295776;
  if (fVar1 < (float10)0.0) {
    *param_3 = (float)(fVar1 + (float10)360.0);
    return;
  }
  if ((float10)360.0 <= fVar1) {
    fVar1 = fVar1 - (float10)360.0;
  }
  *param_3 = (float)fVar1;
  return;
}

/* ---- 100b5f20 game::GetBoneMatrix  size=147  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::GetBoneMatrix(code *param_1,undefined4 *param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  
  if (((param_1 != (code *)0x0) && (*(int *)param_1 != 0x863c40)) &&
     (piVar1 = (int *)((int)param_1 + 0x18), *piVar1 != 0)) {
    param_1 = (code *)0x7c51a0;
    if (DAT_1026e870 != 1) {
      param_1 = (code *)0x7c51e0;
    }
    iVar2 = (*(code *)0x734a40)(*piVar1);
    iVar3 = (*param_1)(iVar2,param_3);
    puVar5 = (undefined4 *)(*(int *)(iVar2 + 8) + iVar3 * 0x40);
    for (iVar4 = 0x10; iVar4 != 0; iVar4 = iVar4 + -1) {
      *param_2 = *puVar5;
      puVar5 = puVar5 + 1;
      param_2 = param_2 + 1;
    }
    return 1;
  }
  return 0;
}

/* ---- 100b5fc0 game::Unk_100B5FC0  size=40  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::Unk_100B5FC0(void)

{
  undefined4 uVar1;
  
  uVar1 = (*(code *)0x40fc30)(0x30,0);
  (*(code *)0x40fb60)();
  return uVar1;
}

/* ---- 100b5ff0 game::Unk_100B5FF0  size=57  callers=1  [reversed] ----
 */
/* samp-re: reversed */

longlong game::Unk_100B5FF0(int param_1,uint param_2,undefined4 param_3)

{
  uint in_EDX;
  
  if (param_2 < *(uint *)(param_1 + 4)) {
    return (ulonglong)in_EDX << 0x20;
  }
  (*(code *)0x537ce0)(param_1 + 0x20,*(uint *)(param_1 + 4) - 0x18,param_3);
  return 1;
}

/* ---- 100b6030 CMemReader::ScalarDelete  size=53  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CMemReader::ScalarDelete(byte param_1)

{
  undefined4 *in_ECX;
  
  if ((*(char *)((int)in_ECX + 0xd) != '\0') && ((void *)*in_ECX != (void *)0x0)) {
    crt::free((void *)*in_ECX);
    *in_ECX = 0;
  }
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 100b6070 game::CalcCameraUp  size=80  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void game::CalcCameraUp(float *param_1,float *param_2)

{
  float10 fVar1;
  float10 fVar2;
  
  fVar2 = (float10)fpatan((float10)*param_1,(float10)param_1[1]);
  fVar1 = (float10)fsin(fVar2 - (float10)1.5707963705062866);
  fVar2 = (float10)fcos(fVar2 - (float10)1.5707963705062866);
  *param_2 = (float)((float10)param_1[1] * (float10)0.0 - fVar2 * (float10)param_1[2]);
  param_2[1] = (float)(fVar1 * (float10)param_1[2] - (float10)*param_1 * (float10)0.0);
  param_2[2] = (float)(fVar2 * (float10)*param_1 - fVar1 * (float10)param_1[1]);
  return;
}

/* ---- 100b60c0 game::IsNearPlayer  size=145  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

longlong game::IsNearPlayer(int param_1)

{
  float fVar1;
  float fVar2;
  char cVar3;
  float in_EDX;
  
  _DAT_1026bc58 = *(int *)(_DAT_00b7cd98 + 0x14);
  _DAT_1026bc5c = *(int *)(param_1 + 0x14);
  if ((_DAT_1026bc58 != 0) && (_DAT_1026bc5c != 0)) {
    in_EDX = *(float *)(_DAT_1026bc58 + 0x34);
    fVar2 = *(float *)(_DAT_1026bc58 + 0x30) - *(float *)(_DAT_1026bc5c + 0x30);
    fVar1 = in_EDX - *(float *)(_DAT_1026bc5c + 0x34);
    _DAT_1026b904 = fVar2 * fVar2 + fVar1 * fVar1;
    if (_DAT_1026b904 < 40000.0 != (_DAT_1026b904 == 40000.0)) {
      cVar3 = (*(code *)0x410ce0)(_DAT_1026bc5c + 0x30);
      in_EDX = 0.0;
      if (cVar3 != '\0') {
        return 1;
      }
    }
  }
  return (ulonglong)(uint)in_EDX << 0x20;
}

/* ---- 100b6160 game::QuaternionFromVectorsHalf  size=142  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::QuaternionFromVectorsHalf(float *param_1,float *param_2,float *param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  
  fVar1 = *param_3;
  fVar2 = param_2[2];
  fVar3 = param_3[2];
  fVar4 = *param_2;
  fVar5 = param_3[1];
  fVar6 = *param_2;
  fVar7 = *param_3;
  fVar8 = param_2[1];
  fVar9 = *param_2;
  fVar10 = *param_3;
  fVar11 = param_3[2];
  fVar12 = param_2[2];
  fVar13 = param_3[1];
  fVar14 = param_2[1];
  param_1[1] = (param_3[2] * param_2[1] - param_3[1] * param_2[2]) * 0.5;
  param_1[2] = (fVar1 * fVar2 - fVar3 * fVar4) * 0.5;
  param_1[3] = (fVar5 * fVar6 - fVar7 * fVar8) * 0.5;
  *param_1 = (fVar13 * fVar14 + fVar11 * fVar12 + fVar9 * fVar10 + 1.0) * 0.5;
  NormalizeQuaternion(param_1);
  return;
}

/* ---- 100b61f0 game::QuaternionToMatrix  size=65  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void game::QuaternionToMatrix(undefined4 *param_1,int param_2)

{
  QuaternionToMatrixRaw
            (*param_1,param_1[1],param_1[2],param_1[3],param_2,param_2 + 4,param_2 + 8,
             param_2 + 0x10,param_2 + 0x14,param_2 + 0x18,param_2 + 0x20,param_2 + 0x24,
             param_2 + 0x28);
  return;
}

/* ---- 100b6240 game::Load2dEffects  size=1469  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::Load2dEffects(undefined4 param_1,undefined4 param_2,int param_3)

{
  char cVar1;
  byte bVar2;
  undefined4 *_Memory;
  uint *puVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint *puVar9;
  bool bVar10;
  byte local_12e;
  byte local_12d;
  int local_12c;
  uint local_128;
  uint *local_124;
  uint local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  undefined4 local_110;
  int local_10c;
  uint *local_108;
  uint local_104;
  undefined4 local_100;
  undefined4 local_fc;
  uint local_f8 [5];
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  short local_d4;
  byte local_d2;
  byte local_d1;
  byte local_d0;
  byte local_cf;
  byte local_ce;
  byte local_cd;
  byte local_cc;
  byte local_cb;
  undefined4 local_c8;
  undefined4 local_c4;
  uint local_c0 [4];
  undefined1 local_b0 [12];
  undefined1 local_a4 [12];
  undefined1 local_98 [12];
  undefined1 local_8c;
  char local_88 [68];
  char local_44 [68];
  
  _Memory = crt::New(0x17);
  if (_Memory == (undefined4 *)0x0) {
    _Memory = (undefined4 *)0x0;
  }
  else {
    *_Memory = param_1;
    _Memory[2] = param_2;
    _Memory[1] = 0;
    *(undefined1 *)(_Memory + 3) = 0;
    *(undefined1 *)((int)_Memory + 0xd) = 0;
    *(undefined1 *)((int)_Memory + 0x16) = 0;
    *(undefined4 *)((int)_Memory + 0x12) = 0;
    *(undefined4 *)((int)_Memory + 0xe) = 0;
  }
  uVar7 = 0;
  local_128 = 0;
  MemReader::Read(&local_128,4);
  if ((local_128 == 0) || (uVar8 = local_128, 0x80 < local_128)) {
    if (_Memory != (undefined4 *)0x0) {
      if ((*(char *)((int)_Memory + 0xd) != '\0') && ((void *)*_Memory != (void *)0x0)) {
        crt::free((void *)*_Memory);
        *_Memory = 0;
      }
      crt::Delete(_Memory);
      return;
    }
  }
  else {
    do {
      if (*(char *)(_Memory + 3) != '\0') break;
      MemReader::Read(&local_104,0xc);
      local_128 = 0;
      MemReader::Read(&local_128,4);
      local_124 = (uint *)0x0;
      MemReader::Read(&local_124,4);
      if (local_128 == 0) {
        if (local_124 != (uint *)0x50) {
          bVar10 = local_124 == (uint *)0x4c;
LAB_100b630b:
          if (!bVar10) goto LAB_100b630e;
        }
        uVar7 = uVar7 + 1;
      }
      else if (local_128 == 10) {
        bVar10 = local_124 == (uint *)0x28;
        goto LAB_100b630b;
      }
LAB_100b630e:
      if ((uint)(_Memory[1] + (int)local_124) < (uint)_Memory[2]) {
        _Memory[1] = _Memory[1] + (int)local_124;
      }
      else {
        _Memory[1] = _Memory[2];
        *(undefined1 *)(_Memory + 3) = 1;
      }
      uVar8 = uVar8 - 1;
    } while (uVar8 != 0);
    if (uVar7 != 0) {
      local_128 = uVar7;
      puVar3 = SampCalloc(1,uVar7 * 0x40 + 4);
      *puVar3 = uVar7;
      local_120 = 0;
      _Memory[1] = 0;
      *(undefined1 *)(_Memory + 3) = 0;
      local_11c = 0;
      local_108 = puVar3;
      MemReader::Read(&local_11c,4);
      local_124 = puVar3 + 1;
      do {
        if (*(char *)(_Memory + 3) != '\0') break;
        MemReader::Read(&local_104,0xc);
        local_10c = 0;
        MemReader::Read(&local_10c,4);
        local_12c = 0;
        MemReader::Read(&local_12c,4);
        iVar6 = local_12c;
        if (local_10c == 0) {
          if ((local_12c != 0x50) && (local_12c != 0x4c)) goto LAB_100b675d;
          puVar3 = local_f8;
          for (iVar5 = 0xe; iVar5 != 0; iVar5 = iVar5 + -1) {
            *puVar3 = 0;
            puVar3 = puVar3 + 1;
          }
          local_f8[0] = local_104;
          local_f8[1] = local_100;
          local_f8[2] = local_fc;
          local_f8[3] = 0;
          local_12c = 0;
          MemReader::Read(&local_12c,4);
          local_f8[4] = local_12c;
          local_110 = 0;
          MemReader::Read(&local_110,4);
          local_e4 = local_110;
          local_118 = 0;
          MemReader::Read(&local_118,4);
          local_e0 = local_118;
          local_114 = 0;
          MemReader::Read(&local_114,4);
          local_dc = local_114;
          local_11c = 0;
          MemReader::Read(&local_11c,4);
          local_d8 = local_11c;
          local_12d = 0;
          MemReader::Read(&local_12d,1);
          local_d2 = local_12d;
          local_12d = 0;
          MemReader::Read(&local_12d,1);
          local_d1 = local_12d;
          local_12d = 0;
          MemReader::Read(&local_12d,1);
          local_d0 = local_12d;
          local_12d = 0;
          MemReader::Read(&local_12d,1);
          local_cf = local_12d;
          local_12e = 0;
          MemReader::Read(&local_12e,1);
          pcVar4 = local_88;
          for (iVar5 = 0x10; iVar5 != 0; iVar5 = iVar5 + -1) {
            pcVar4[0] = '\0';
            pcVar4[1] = '\0';
            pcVar4[2] = '\0';
            pcVar4[3] = '\0';
            pcVar4 = pcVar4 + 4;
          }
          *pcVar4 = '\0';
          pcVar4 = local_44;
          for (iVar5 = 0x10; iVar5 != 0; iVar5 = iVar5 + -1) {
            pcVar4[0] = '\0';
            pcVar4[1] = '\0';
            pcVar4[2] = '\0';
            pcVar4[3] = '\0';
            pcVar4 = pcVar4 + 4;
          }
          *pcVar4 = '\0';
          MemReader::Read(local_88,0x18);
          MemReader::Read(local_44,0x18);
          local_12d = 0;
          MemReader::Read(&local_12d,1);
          local_ce = local_12d;
          local_12d = 0;
          MemReader::Read(&local_12d,1);
          bVar2 = local_12e;
          local_12e = 0;
          local_d4 = (ushort)local_12d * 0x100 + (ushort)bVar2;
          if (iVar6 == 0x50) {
            MemReader::Read(&local_12e,1);
            local_cd = local_12e;
            local_12e = 0;
            MemReader::Read(&local_12e,1);
            local_cc = local_12e;
            local_12e = 0;
            MemReader::Read(&local_12e,1);
            local_cb = local_12e;
            local_12e = 0;
            MemReader::Read(&local_12e,1);
          }
          else {
            local_cd = 0;
            local_cc = 0;
            local_cb = 100;
          }
          local_12e = 0;
          MemReader::Read(&local_12e,1);
          pcVar4 = local_88;
          do {
            cVar1 = *pcVar4;
            pcVar4 = pcVar4 + 1;
          } while (cVar1 != '\0');
          local_12c = (int)pcVar4 - (int)(local_88 + 1);
          if (local_12c != 0) {
            local_c8 = TextureRead("particle",local_88);
          }
          pcVar4 = local_44;
          do {
            cVar1 = *pcVar4;
            pcVar4 = pcVar4 + 1;
          } while (cVar1 != '\0');
          local_12c = (int)pcVar4 - (int)(local_44 + 1);
          if (local_12c != 0) {
            local_c4 = TextureRead("particle",local_44);
          }
          puVar3 = local_f8;
          puVar9 = local_124;
          for (iVar6 = 0xe; iVar6 != 0; iVar6 = iVar6 + -1) {
            *puVar9 = *puVar3;
            puVar3 = puVar3 + 1;
            puVar9 = puVar9 + 1;
          }
LAB_100b668b:
          local_120 = local_120 + 1;
          local_124 = local_124 + 0x10;
          puVar3 = local_108;
        }
        else {
          if ((local_10c == 10) && (local_12c == 0x28)) {
            puVar3 = local_c0;
            for (iVar6 = 0xd; iVar6 != 0; iVar6 = iVar6 + -1) {
              *puVar3 = 0;
              puVar3 = puVar3 + 1;
            }
            *(undefined1 *)puVar3 = 0;
            local_c0[0] = local_104;
            local_c0[1] = local_100;
            local_c0[2] = local_fc;
            local_c0[3] = 10;
            MemReader::Read(local_b0,0xc);
            MemReader::Read(local_a4,0xc);
            MemReader::Read(local_98,0xc);
            local_12c = 0;
            MemReader::Read(&local_12c,4);
            local_8c = (undefined1)local_12c;
            puVar3 = local_c0;
            puVar9 = local_124;
            for (iVar6 = 0xd; iVar6 != 0; iVar6 = iVar6 + -1) {
              *puVar9 = *puVar3;
              puVar3 = puVar3 + 1;
              puVar9 = puVar9 + 1;
            }
            *(char *)puVar9 = (char)*puVar3;
            goto LAB_100b668b;
          }
LAB_100b675d:
          if ((uint)(_Memory[1] + local_12c) < (uint)_Memory[2]) {
            _Memory[1] = _Memory[1] + local_12c;
          }
          else {
            _Memory[1] = _Memory[2];
            *(undefined1 *)(_Memory + 3) = 1;
          }
        }
      } while (local_120 != local_128);
      if (local_120 == 0) {
        crt::free(puVar3);
      }
      else {
        *puVar3 = local_120;
        *(uint **)(param_3 + 0x78) = puVar3;
      }
      if ((*(char *)((int)_Memory + 0xd) != '\0') && ((void *)*_Memory != (void *)0x0)) {
        crt::free((void *)*_Memory);
        *_Memory = 0;
      }
      crt::Delete(_Memory);
    }
  }
  return;
}

/* ---- 100b6800 CVehicle::LinkToInterior  size=42  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::LinkToInterior(undefined4 param_1)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = game::GetVehicleFromRef(*(undefined4 *)(in_ECX + 0x44));
  if (iVar1 != 0) {
    game::ScriptCommand(&DAT_100ed660,*(undefined4 *)(in_ECX + 0x44),param_1);
  }
  return;
}

/* ---- 100b6830 CVehicle::RefreshGtaVehicle  size=27  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::RefreshGtaVehicle(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    uVar1 = game::GetVehicleFromRef(*(undefined4 *)(in_ECX + 0x44));
    *(undefined4 *)(in_ECX + 0x4c) = uVar1;
    *(undefined4 *)(in_ECX + 0x40) = uVar1;
  }
  return;
}

/* ---- 100b6850 CVehicle::Unk_100B6850  size=72  callers=4  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehicle::Unk_100B6850(void)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar1 = game::GetVehicleFromRef(*(undefined4 *)(in_ECX + 0x44));
    if ((((iVar1 != 0) && (*(int *)(in_ECX + 0x4c) != 0)) &&
        (iVar1 = *(int *)(*(int *)(in_ECX + 0x4c) + 0x460), iVar1 != 0)) &&
       (((*(uint *)(iVar1 + 0x46c) & 0x100) != 0 && (*(int *)(iVar1 + 0x598) == 0)))) {
      return 1;
    }
  }
  return 0;
}

/* ---- 100b68a0 CVehicle::HasOccupants  size=96  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehicle::HasOccupants(void)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 0x4c);
  if ((iVar1 != 0) &&
     (((((*(int *)(iVar1 + 0x460) != 0 || (*(int *)(iVar1 + 0x464) != 0)) ||
        (*(int *)(iVar1 + 0x468) != 0)) ||
       ((*(int *)(iVar1 + 0x46c) != 0 || (*(int *)(iVar1 + 0x470) != 0)))) ||
      ((*(int *)(iVar1 + 0x474) != 0 ||
       ((*(int *)(iVar1 + 0x478) != 0 || (*(int *)(iVar1 + 0x47c) != 0)))))))) {
    return 1;
  }
  return 0;
}

/* ---- 100b6900 CVehicle::Unk_100B6900  size=154  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::Unk_100B6900(int param_1)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar1 = game::GetVehicleFromRef(*(undefined4 *)(in_ECX + 0x44));
    if ((iVar1 != 0) && (**(int **)(in_ECX + 0x4c) != 0x863c40)) {
      if (param_1 != 0) {
        game::ScriptCommand(&DAT_100ed55c,*(undefined4 *)(in_ECX + 0x44),1,1,1,1,1);
        game::ScriptCommand(&DAT_100ed64c,*(undefined4 *)(in_ECX + 0x44),0);
        *(undefined4 *)(in_ECX + 0x58) = 1;
        return;
      }
      game::ScriptCommand(&DAT_100ed55c,*(undefined4 *)(in_ECX + 0x44),0,0,0,0,0);
      game::ScriptCommand(&DAT_100ed64c,*(undefined4 *)(in_ECX + 0x44),1);
      *(undefined4 *)(in_ECX + 0x58) = 0;
    }
  }
  return;
}

/* ---- 100b69a0 CVehicle::SetPositionLocked  size=59  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::SetPositionLocked(int param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    if (param_1 != 0) {
      game::ScriptCommand(&UNK_100ed5c0,*(undefined4 *)(in_ECX + 0x44),1);
      return;
    }
    game::ScriptCommand(&UNK_100ed5c0,*(undefined4 *)(in_ECX + 0x44),0);
  }
  return;
}

/* ---- 100b69e0 CVehicle::SetFlag428_20  size=46  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::SetFlag428_20(int param_1)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar1 = *(int *)(in_ECX + 0x4c);
    if (param_1 == 0) {
      *(byte *)(iVar1 + 0x428) = *(byte *)(iVar1 + 0x428) & 0xdf;
      return;
    }
    *(byte *)(iVar1 + 0x428) = *(byte *)(iVar1 + 0x428) | 0x20;
  }
  return;
}

/* ---- 100b6a10 CVehicle::GetHealth  size=21  callers=5  [reversed] ----
 */
/* samp-re: reversed */

float10 CVehicle::GetHealth(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    return (float10)*(float *)(*(int *)(in_ECX + 0x4c) + 0x4c0);
  }
  return (float10)0.0;
}

/* ---- 100b6a30 CVehicle::SetHealth  size=20  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::SetHealth(undefined4 param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    *(undefined4 *)(*(int *)(in_ECX + 0x4c) + 0x4c0) = param_1;
  }
  return;
}

/* ---- 100b6a50 CVehicle::SetColor  size=72  callers=6  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::SetColor(undefined1 param_1,undefined1 param_2)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar1 = game::GetVehicleFromRef(*(undefined4 *)(in_ECX + 0x44));
    if (iVar1 != 0) {
      *(undefined1 *)(*(int *)(in_ECX + 0x4c) + 0x434) = param_1;
      *(undefined1 *)(*(int *)(in_ECX + 0x4c) + 0x435) = param_2;
    }
  }
  *(undefined1 *)(in_ECX + 0x7a) = param_2;
  *(undefined1 *)(in_ECX + 0x79) = param_1;
  *(undefined4 *)(in_ECX + 0x7b) = 1;
  return;
}

/* ---- 100b6aa0 CVehicle::Unk_100B6AA0  size=85  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::Unk_100B6AA0(void)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar1 = game::GetVehicleFromRef(*(undefined4 *)(in_ECX + 0x44));
    if (((iVar1 != 0) && (*(int *)(in_ECX + 0x7b) != 0)) && (*(int *)(in_ECX + 0x71) == 0)) {
      if ((*(char *)(in_ECX + 0x79) != *(char *)(*(int *)(in_ECX + 0x4c) + 0x434)) ||
         (*(char *)(in_ECX + 0x7a) != *(char *)(*(int *)(in_ECX + 0x4c) + 0x435))) {
        *(char *)(*(int *)(in_ECX + 0x4c) + 0x434) = *(char *)(in_ECX + 0x79);
        *(undefined1 *)(*(int *)(in_ECX + 0x4c) + 0x435) = *(undefined1 *)(in_ECX + 0x7a);
      }
    }
  }
  return;
}

/* ---- 100b6b00 CVehicle::GetVehicleSubtype  size=20  callers=8  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehicle::GetVehicleSubtype(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    uVar1 = game::GetVehicleType(*(int *)(in_ECX + 0x4c));
    return uVar1;
  }
  return 0;
}

/* ---- 100b6b20 CVehicle::Unk_100B6B20  size=28  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehicle::Unk_100B6B20(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) == 0) {
    return 0;
  }
  uVar1 = game::ScriptCommand(&DAT_100ed534,*(undefined4 *)(in_ECX + 0x44));
  return uVar1;
}

/* ---- 100b6b40 CVehicle::IsWrecked  size=28  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehicle::IsWrecked(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) == 0) {
    return 0;
  }
  uVar1 = game::ScriptCommand(&UNK_100ed548,*(undefined4 *)(in_ECX + 0x44));
  return uVar1;
}

/* ---- 100b6b60 CVehicle::Unk_100B6B60  size=37  callers=3  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehicle::Unk_100B6B60(void)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar1 = game::FindPlayerPedGta();
    if (*(int *)(*(int *)(in_ECX + 0x4c) + 0x460) == iVar1) {
      return 1;
    }
  }
  return 0;
}

/* ---- 100b6b90 CVehicle::Unk_100B6B90  size=52  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehicle::Unk_100B6B90(void)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar1 = game::FindPlayerPedGta();
    if (((iVar1 != 0) && ((*(uint *)(iVar1 + 0x46c) & 0x100) != 0)) &&
       (*(int *)(in_ECX + 0x4c) == *(int *)(iVar1 + 0x58c))) {
      return 1;
    }
  }
  return 0;
}

/* ---- 100b6bd0 CVehicle::Unk_100B6BD0  size=55  callers=6  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehicle::Unk_100B6BD0(void)

{
  short sVar1;
  int in_ECX;
  
  if ((*(int *)(in_ECX + 0x4c) != 0) &&
     ((((sVar1 = *(short *)(*(int *)(in_ECX + 0x4c) + 0x22), sVar1 == 0x21a || (sVar1 == 0x23a)) ||
       (sVar1 == 0x219)) || ((sVar1 == 0x239 || (sVar1 == 0x1c1)))))) {
    return 1;
  }
  return 0;
}

/* ---- 100b6c10 CVehicle::Unk_100B6C10  size=42  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehicle::Unk_100B6C10(void)

{
  int iVar1;
  
  iVar1 = CEntity::GetModelIndex();
  if ((((iVar1 != 0x1b0) && (iVar1 != 0x234)) && (iVar1 != 0x197)) && (iVar1 != 0x259)) {
    return 0;
  }
  return 1;
}

/* ---- 100b6c40 CVehicle::SetHornFlags  size=112  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::SetHornFlags(undefined1 param_1)

{
  int iVar1;
  int in_ECX;
  
  if ((*(int *)(in_ECX + 0x4c) != 0) &&
     (iVar1 = game::GetVehicleFromRef(*(undefined4 *)(in_ECX + 0x44)), iVar1 != 0)) {
    if ((*(int *)(in_ECX + 0x4c) != 0) &&
       (iVar1 = game::GetVehicleType(*(int *)(in_ECX + 0x4c)), iVar1 == 4)) {
      return;
    }
    if ((*(int *)(in_ECX + 0x4c) != 0) &&
       (iVar1 = game::GetVehicleType(*(int *)(in_ECX + 0x4c)), iVar1 == 5)) {
      return;
    }
    if ((*(int *)(in_ECX + 0x4c) != 0) &&
       (iVar1 = game::GetVehicleType(*(int *)(in_ECX + 0x4c)), iVar1 == 3)) {
      return;
    }
    *(undefined1 *)(*(int *)(in_ECX + 0x4c) + 0x1f6) = param_1;
    *(undefined1 *)(*(int *)(in_ECX + 0x4c) + 0x514) = param_1;
  }
  return;
}

/* ---- 100b6cb0 CVehicle::SetSirenOn  size=30  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::SetSirenOn(char param_1)

{
  int in_ECX;
  
  *(byte *)(*(int *)(in_ECX + 0x4c) + 0x42d) =
       *(byte *)(*(int *)(in_ECX + 0x4c) + 0x42d) & 0x7f | param_1 << 7;
  return;
}

/* ---- 100b6cd0 CVehicle::IsSirenOn  size=19  callers=1  [reversed] ----
 */
/* samp-re: reversed */

bool CVehicle::IsSirenOn(void)

{
  int in_ECX;
  
  return (*(byte *)(*(int *)(in_ECX + 0x4c) + 0x42d) & 0x80) == 0x80;
}

/* ---- 100b6cf0 CVehicle::SetField45C  size=18  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::SetField45C(undefined2 param_1)

{
  int in_ECX;
  
  *(undefined2 *)(*(int *)(in_ECX + 0x4c) + 0x45c) = param_1;
  return;
}

/* ---- 100b6d10 CVehicle::SetLandingGearState  size=137  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::SetLandingGearState(int param_1)

{
  float fVar1;
  int iVar2;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar2 = game::GetVehicleType(*(int *)(in_ECX + 0x4c));
    if (iVar2 == 5) {
      fVar1 = *(float *)(*(int *)(in_ECX + 0x4c) + 0x9cc);
      if (param_1 == 1) {
        if (fVar1 == 0.0) {
          (*(code *)0x6cac20)();
          return;
        }
      }
      else if ((param_1 == 0) && (fVar1 == 1.0)) {
        (*(code *)0x6cac70)();
      }
    }
  }
  return;
}

/* ---- 100b6da0 CVehicle::GetLandingGearState  size=92  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehicle::GetLandingGearState(void)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar1 = game::GetVehicleType(*(int *)(in_ECX + 0x4c));
    if (iVar1 == 5) {
      if (*(float *)(*(int *)(in_ECX + 0x4c) + 0x9cc) != 0.0) {
        return 1;
      }
    }
  }
  return 0;
}

/* ---- 100b6e00 CVehicle::Unk_100B6E00  size=3  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehicle::Unk_100B6E00(void)

{
  return 0;
}

/* ---- 100b6e10 CVehicle::SetHydraThrusters  size=20  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::SetHydraThrusters(undefined4 param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    *(undefined4 *)(*(int *)(in_ECX + 0x4c) + 0x86c) = param_1;
  }
  return;
}

/* ---- 100b6e30 CVehicle::GetHydraThrusterAngle  size=17  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehicle::GetHydraThrusterAngle(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    return *(undefined4 *)(*(int *)(in_ECX + 0x4c) + 0x86c);
  }
  return 0;
}

/* ---- 100b6e50 CVehicle::Unk_100B6E50  size=337  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::Unk_100B6E50(void)

{
  undefined4 *puVar1;
  int iVar2;
  int in_ECX;
  float10 fVar3;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    if (*(char *)(in_ECX + 100) == '\0') {
      if ((*(int *)(in_ECX + 0x65) != 0) && (*(int *)(in_ECX + 0xb4) != 0)) {
        game::ScriptCommand(&DAT_100ed4f8,*(int *)(in_ECX + 0xb4));
        *(undefined4 *)(in_ECX + 0x65) = 0;
        *(undefined4 *)(in_ECX + 0xb4) = 0;
      }
      fVar3 = (float10)CEntity::GetDistanceFromCamera();
      if (((float10)200.0 <= fVar3) || (iVar2 = HasOccupants(), iVar2 != 0)) {
        iVar2 = HasOccupants();
        if (((iVar2 != 0) ||
            (fVar3 = (float10)CEntity::GetDistanceFromCamera(), (float10)200.0 <= fVar3)) &&
           (*(int *)(in_ECX + 0xb4) != 0)) {
          game::ScriptCommand(&DAT_100ed4f8,*(int *)(in_ECX + 0xb4));
          *(undefined4 *)(in_ECX + 0xb4) = 0;
        }
      }
      else if (*(int *)(in_ECX + 0xb4) == 0) {
        game::ScriptCommand(&DAT_100ed4e4,*(undefined4 *)(in_ECX + 0x44),1,2,
                            (undefined4 *)(in_ECX + 0xb4));
        game::ScriptCommand(&DAT_100ed50c,*(undefined4 *)(in_ECX + 0xb4),0x3ec);
        return;
      }
    }
    else if (*(int *)(in_ECX + 0x65) == 0) {
      puVar1 = (undefined4 *)(in_ECX + 0xb4);
      if (*(int *)(in_ECX + 0xb4) != 0) {
        game::ScriptCommand(&DAT_100ed4f8,*(int *)(in_ECX + 0xb4));
        *puVar1 = 0;
      }
      game::ScriptCommand(&DAT_100ed4e4,*(undefined4 *)(in_ECX + 0x44),1,3,puVar1);
      game::ScriptCommand(&DAT_100ed50c,*puVar1,0x3ee);
      game::ScriptCommand(&DAT_100ed520,*puVar1,3);
      *(undefined4 *)(in_ECX + 0x65) = 1;
      return;
    }
  }
  return;
}

/* ---- 100b6fb0 CVehicle::SetDoorsLocked  size=48  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::SetDoorsLocked(int param_1)

{
  int in_ECX;
  
  if (param_1 != 0) {
    *(undefined4 *)(*(int *)(in_ECX + 0x4c) + 0x4f8) = 2;
    *(undefined4 *)(in_ECX + 0x60) = 1;
    return;
  }
  *(undefined4 *)(*(int *)(in_ECX + 0x4c) + 0x4f8) = 0;
  *(undefined4 *)(in_ECX + 0x60) = 0;
  return;
}

/* ---- 100b6fe0 CVehicle::StartDriverTimer  size=47  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehicle::StartDriverTimer(void)

{
  DWORD DVar1;
  int in_ECX;
  
  if ((*(int *)(in_ECX + 0x4c) != 0) && (*(int *)(*(int *)(in_ECX + 0x4c) + 0x460) != 0)) {
    *(undefined4 *)(in_ECX + 0x6d) = 1;
    DVar1 = GetTickCount();
    *(DWORD *)(in_ECX + 0x69) = DVar1;
    return 1;
  }
  return 0;
}

/* ---- 100b7010 CVehicle::SetField94C  size=29  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::SetField94C(undefined4 param_1,undefined4 param_2)

{
  int in_ECX;
  
  *(undefined4 *)(*(int *)(in_ECX + 0x4c) + 0x94c) = param_1;
  *(undefined4 *)(*(int *)(in_ECX + 0x4c) + 0x950) = param_2;
  return;
}

/* ---- 100b7030 CVehicle::GetField94C  size=10  callers=0  [reversed] ----
 */
/* samp-re: reversed */

float10 CVehicle::GetField94C(void)

{
  int in_ECX;
  
  return (float10)*(float *)(*(int *)(in_ECX + 0x4c) + 0x94c);
}

/* ---- 100b7040 CVehicle::GetField950  size=10  callers=0  [reversed] ----
 */
/* samp-re: reversed */

float10 CVehicle::GetField950(void)

{
  int in_ECX;
  
  return (float10)*(float *)(*(int *)(in_ECX + 0x4c) + 0x950);
}

/* ---- 100b7050 CVehicle::GetTrainSpeed  size=30  callers=1  [reversed] ----
 */
/* samp-re: reversed */

float10 CVehicle::GetTrainSpeed(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) == 0) {
    return (float10)0.0;
  }
  return (float10)*(float *)(*(int *)(in_ECX + 0x4c) + 0x5a4);
}

/* ---- 100b7070 CVehicle::SetTrainSpeed  size=54  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::SetTrainSpeed(float param_1)

{
  int in_ECX;
  
  if (((param_1 <= 100.0) && (-100.0 <= param_1)) && (*(int *)(in_ECX + 0x4c) != 0)) {
    *(float *)(*(int *)(in_ECX + 0x4c) + 0x5a4) = param_1;
  }
  return;
}

/* ---- 100b70b0 CVehicle::SetTireDamageStatus  size=232  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::SetTireDamageStatus(byte param_1)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar1 = game::GetVehicleType(*(int *)(in_ECX + 0x4c));
    if (iVar1 == 1) {
      if ((param_1 & 1) == 0) {
        *(undefined1 *)(*(int *)(in_ECX + 0x4c) + 0x5a8) = 0;
      }
      else {
        *(undefined1 *)(*(int *)(in_ECX + 0x4c) + 0x5a8) = 1;
      }
      if ((param_1 >> 1 & 1) == 0) {
        *(undefined1 *)(*(int *)(in_ECX + 0x4c) + 0x5a7) = 0;
      }
      else {
        *(undefined1 *)(*(int *)(in_ECX + 0x4c) + 0x5a7) = 1;
      }
      if ((param_1 >> 2 & 1) == 0) {
        *(undefined1 *)(*(int *)(in_ECX + 0x4c) + 0x5a6) = 0;
      }
      else {
        *(undefined1 *)(*(int *)(in_ECX + 0x4c) + 0x5a6) = 1;
      }
      if ((param_1 >> 2 & 2) != 0) {
        *(undefined1 *)(*(int *)(in_ECX + 0x4c) + 0x5a5) = 1;
        return;
      }
      *(undefined1 *)(*(int *)(in_ECX + 0x4c) + 0x5a5) = 0;
      return;
    }
  }
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar1 = game::GetVehicleType(*(int *)(in_ECX + 0x4c));
    if (iVar1 == 2) {
      if ((param_1 & 1) == 0) {
        *(undefined1 *)(*(int *)(in_ECX + 0x4c) + 0x65d) = 0;
      }
      else {
        *(undefined1 *)(*(int *)(in_ECX + 0x4c) + 0x65d) = 1;
      }
      if ((param_1 & 2) != 0) {
        *(undefined1 *)(*(int *)(in_ECX + 0x4c) + 0x65c) = 1;
        return;
      }
      *(undefined1 *)(*(int *)(in_ECX + 0x4c) + 0x65c) = 0;
    }
  }
  return;
}

/* ---- 100b71a0 CVehicle::GetTireDamageStatus  size=141  callers=1  [reversed] ----
 */
/* samp-re: reversed */

byte CVehicle::GetTireDamageStatus(void)

{
  char cVar1;
  int iVar2;
  int in_ECX;
  byte bVar3;
  
  if (*(int *)(in_ECX + 0x4c) == 0) {
    return 0;
  }
  iVar2 = game::GetVehicleType(*(int *)(in_ECX + 0x4c));
  if (iVar2 == 1) {
    iVar2 = *(int *)(in_ECX + 0x4c);
    bVar3 = (*(char *)(iVar2 + 0x5a5) != '\0') << 1;
    if (*(char *)(iVar2 + 0x5a6) != '\0') {
      bVar3 = bVar3 | 1;
    }
    bVar3 = bVar3 << 1;
    if (*(char *)(iVar2 + 0x5a7) != '\0') {
      bVar3 = bVar3 | 1;
    }
    cVar1 = *(char *)(iVar2 + 0x5a8);
  }
  else {
    if (*(int *)(in_ECX + 0x4c) == 0) {
      return 0;
    }
    iVar2 = game::GetVehicleType(*(int *)(in_ECX + 0x4c));
    if (iVar2 != 2) {
      return 0;
    }
    bVar3 = *(char *)(*(int *)(in_ECX + 0x4c) + 0x65c) != '\0';
    cVar1 = *(char *)(*(int *)(in_ECX + 0x4c) + 0x65d);
  }
  bVar3 = bVar3 << 1;
  if (cVar1 != '\0') {
    bVar3 = bVar3 | 1;
  }
  return bVar3;
}

/* ---- 100b7230 CVehicle::UpdateDamageStatus  size=185  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::UpdateDamageStatus(int param_1,int param_2,byte param_3)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) == 0) {
    return;
  }
  iVar1 = game::GetVehicleType(*(int *)(in_ECX + 0x4c));
  if (iVar1 != 1) {
    if (*(int *)(in_ECX + 0x4c) == 0) {
      return;
    }
    iVar1 = game::GetVehicleType(*(int *)(in_ECX + 0x4c));
    if (iVar1 != 5) {
      return;
    }
  }
  if ((((param_1 == 0) && (param_2 == 0)) && (param_3 == 0)) &&
     (((iVar1 = *(int *)(in_ECX + 0x4c), *(int *)(iVar1 + 0x5b4) != 0 ||
       (*(int *)(iVar1 + 0x5a9) != 0)) || (*(int *)(iVar1 + 0x5b0) != 0)))) {
    (*(code *)0x6a3440)();
    return;
  }
  *(int *)(*(int *)(in_ECX + 0x4c) + 0x5b4) = param_1;
  *(int *)(*(int *)(in_ECX + 0x4c) + 0x5a9) = param_2;
  *(uint *)(*(int *)(in_ECX + 0x4c) + 0x5b0) = (uint)param_3;
  (*(code *)0x6b3e90)();
  return;
}

/* ---- 100b72f0 CVehicle::GetPanelDamageStatus  size=39  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehicle::GetPanelDamageStatus(void)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar1 = game::GetVehicleType(*(int *)(in_ECX + 0x4c));
    if (iVar1 == 1) {
      return *(undefined4 *)(*(int *)(in_ECX + 0x4c) + 0x5b4);
    }
  }
  return 0;
}

/* ---- 100b7320 CVehicle::GetDoorDamageStatus  size=39  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehicle::GetDoorDamageStatus(void)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar1 = game::GetVehicleType(*(int *)(in_ECX + 0x4c));
    if (iVar1 == 1) {
      return *(undefined4 *)(*(int *)(in_ECX + 0x4c) + 0x5a9);
    }
  }
  return 0;
}

/* ---- 100b7350 CVehicle::GetLightDamageStatus  size=39  callers=1  [reversed] ----
 */
/* samp-re: reversed */

uint CVehicle::GetLightDamageStatus(void)

{
  uint uVar1;
  int in_ECX;
  
  uVar1 = 0;
  if (*(int *)(in_ECX + 0x4c) != 0) {
    uVar1 = game::GetVehicleType(*(int *)(in_ECX + 0x4c));
    if (uVar1 == 1) {
      return CONCAT31((int3)((uint)*(int *)(in_ECX + 0x4c) >> 8),
                      *(undefined1 *)(*(int *)(in_ECX + 0x4c) + 0x5b0));
    }
  }
  return uVar1 & 0xffffff00;
}

/* ---- 100b7380 CVehicle::Unk_100B7380  size=29  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::Unk_100B7380(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x48) != 0) {
    game::ScriptCommand(&DAT_100ed674,*(undefined4 *)(*(int *)(in_ECX + 0x48) + 0x44),
                        *(undefined4 *)(in_ECX + 0x44));
  }
  return;
}

/* ---- 100b73a0 CVehicle::Unk_100B73A0  size=78  callers=4  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::Unk_100B73A0(void)

{
  int iVar1;
  int in_ECX;
  
  DAT_10151494 = 1;
  if ((*(int *)(in_ECX + 0x48) != 0) &&
     (iVar1 = *(int *)(*(int *)(in_ECX + 0x48) + 0x44), iVar1 != 0)) {
    iVar1 = game::GetVehicleFromRef(iVar1);
    if ((iVar1 != 0) && (*(int *)(*(int *)(in_ECX + 0x48) + 0x4c) != 0)) {
      game::ScriptCommand(&DAT_100ed688,*(undefined4 *)(*(int *)(in_ECX + 0x48) + 0x44),
                          *(undefined4 *)(in_ECX + 0x44));
    }
  }
  DAT_10151494 = 0;
  return;
}

/* ---- 100b73f0 CVehicle::SetTrailer  size=10  callers=6  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::SetTrailer(undefined4 param_1)

{
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 0x48) = param_1;
  return;
}

/* ---- 100b7400 CVehicle::GetTrailer  size=84  callers=5  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehicle::GetTrailer(void)

{
  undefined4 uVar1;
  int iVar2;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) == 0) {
    return 0;
  }
  iVar2 = *(int *)(*(int *)(in_ECX + 0x4c) + 0x4c8);
  if ((iVar2 != 0) && (g_pNetGame != 0)) {
    uVar1 = CVehiclePool::FindIDFromGtaPtr(iVar2);
    if ((short)uVar1 != -1) {
      iVar2 = CVehiclePool::GetSlotState(uVar1);
      if (iVar2 != 0) {
        uVar1 = CVehiclePool::GetAt(uVar1);
        return uVar1;
      }
    }
  }
  return 0;
}

/* ---- 100b7460 CVehicle::GetTractor  size=121  callers=4  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehicle::GetTractor(void)

{
  int iVar1;
  undefined4 uVar2;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar1 = game::GetVehicleType(*(int *)(in_ECX + 0x4c));
    if ((((iVar1 != 2) && (iVar1 != 4)) && (iVar1 != 7)) && (iVar1 != 6)) {
      iVar1 = *(int *)(*(int *)(in_ECX + 0x4c) + 0x4c4);
      if ((iVar1 != 0) && (g_pNetGame != 0)) {
        uVar2 = CVehiclePool::FindIDFromGtaPtr(iVar1);
        if ((short)uVar2 != -1) {
          iVar1 = CVehiclePool::GetSlotState(uVar2);
          if (iVar1 != 0) {
            uVar2 = CVehiclePool::GetAt(uVar2);
            return uVar2;
          }
        }
      }
      return 0;
    }
  }
  return 0;
}

/* ---- 100b74e0 CVehicle::Unk_100B74E0  size=95  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehicle::Unk_100B74E0(void)

{
  short sVar1;
  int iVar2;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar2 = game::GetVehicleFromRef(*(undefined4 *)(in_ECX + 0x44));
    if ((iVar2 != 0) &&
       ((((((sVar1 = *(short *)(*(int *)(in_ECX + 0x4c) + 0x22), sVar1 == 0x1b3 || (sVar1 == 0x1c2))
           || (sVar1 == 0x248)) || ((sVar1 == 0x24f || (sVar1 == 0x25e)))) ||
         ((sVar1 == 0x25f || ((sVar1 == 0x260 || (sVar1 == 0x262)))))) || (sVar1 == 0x263)))) {
      return 1;
    }
  }
  return 0;
}

/* ---- 100b7540 CVehicle::Unk_100B7540  size=43  callers=1  [reversed] ----
 */
/* samp-re: reversed */

bool CVehicle::Unk_100B7540(void)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar1 = game::GetVehicleFromRef(*(undefined4 *)(in_ECX + 0x44));
    if (iVar1 != 0) {
      return *(short *)(*(int *)(in_ECX + 0x4c) + 0x22) == 0x20d;
    }
  }
  return false;
}

/* ---- 100b7570 CVehicle::Unk_100B7570  size=77  callers=5  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehicle::Unk_100B7570(void)

{
  short sVar1;
  int iVar2;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar2 = game::GetVehicleFromRef(*(undefined4 *)(in_ECX + 0x44));
    if ((iVar2 != 0) &&
       ((((sVar1 = *(short *)(*(int *)(in_ECX + 0x4c) + 0x22), sVar1 == 0x1b9 || (sVar1 == 0x1d0))
         || (sVar1 == 0x1d1)) || (((sVar1 == 0x252 || (sVar1 == 0x1f5)) || (sVar1 == 0x234)))))) {
      return 1;
    }
  }
  return 0;
}

/* ---- 100b75c0 CVehicle::SetLightsState  size=86  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::SetLightsState(char param_1)

{
  byte *pbVar1;
  int iVar2;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar2 = game::GetVehicleFromRef(*(undefined4 *)(in_ECX + 0x44));
    if (iVar2 != 0) {
      iVar2 = *(int *)(in_ECX + 0x4c);
      if (param_1 == '\0') {
        *(byte *)(iVar2 + 0x4a8) = *(byte *)(iVar2 + 0x4a8) | 8;
        pbVar1 = (byte *)(*(int *)(in_ECX + 0x4c) + 0x428);
        *pbVar1 = *pbVar1 & 0xbf;
        return;
      }
      *(byte *)(iVar2 + 0x4a8) = *(byte *)(iVar2 + 0x4a8) & 0xf7;
      pbVar1 = (byte *)(*(int *)(in_ECX + 0x4c) + 0x428);
      *pbVar1 = *pbVar1 | 0x40;
    }
  }
  return;
}

/* ---- 100b7620 CVehicle::AreLightsOff  size=43  callers=0  [reversed] ----
 */
/* samp-re: reversed */

uint CVehicle::AreLightsOff(void)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar1 = game::GetVehicleFromRef(*(undefined4 *)(in_ECX + 0x44));
    if (iVar1 != 0) {
      return CONCAT31((int3)((uint)iVar1 >> 8),*(byte *)(*(int *)(in_ECX + 0x4c) + 0x4a8) >> 3) &
             0xffffff01;
    }
  }
  return 1;
}

/* ---- 100b7650 CVehicle::EjectOccupants  size=223  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::EjectOccupants(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  undefined4 uVar5;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar4 = game::GetVehicleFromRef();
    if (iVar4 != 0) {
      iVar4 = *(int *)(*(int *)(in_ECX + 0x4c) + 0x14);
      fVar1 = *(float *)(iVar4 + 0x30);
      fVar2 = *(float *)(iVar4 + 0x34);
      fVar3 = *(float *)(iVar4 + 0x38);
      if (*(int *)(*(int *)(in_ECX + 0x4c) + 0x460) != 0) {
        uVar5 = game::Unk_100B3310();
        game::ScriptCommand(&DAT_100ed570,uVar5,(double)fVar1,(double)fVar2,(double)(fVar3 + 2.0));
      }
      iVar4 = 0x464;
      do {
        if (*(int *)(iVar4 + *(int *)(in_ECX + 0x4c)) != 0) {
          uVar5 = game::Unk_100B3310();
          game::ScriptCommand(&DAT_100ed570,uVar5,(double)fVar1,(double)fVar2,(double)(fVar3 + 2.0))
          ;
        }
        iVar4 = iVar4 + 4;
      } while (iVar4 < 0x480);
    }
  }
  return;
}

/* ---- 100b7730 CVehicle::AddComponent  size=215  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehicle::AddComponent(undefined2 param_1)

{
  int iVar1;
  int iVar2;
  int in_ECX;
  undefined1 local_4 [4];
  
  if ((((*(int *)(in_ECX + 0x4c) == 0) ||
       (iVar1 = game::GetVehicleFromRef(*(undefined4 *)(in_ECX + 0x44)), iVar1 == 0)) ||
      (*(int *)(in_ECX + 0x4c) == 0)) ||
     (iVar1 = game::GetVehicleType(*(int *)(in_ECX + 0x4c)), iVar1 != 1)) {
    return 0;
  }
  iVar1 = game::ScriptCommand(&DAT_100ed610,param_1);
  if (iVar1 == 0) {
    CGame::RequestModel(param_1,2);
    CGame::LoadRequestedModels();
    game::ScriptCommand(&DAT_100ed624,param_1);
    iVar1 = 0x14;
    do {
      iVar2 = game::ScriptCommand(&DAT_100ed610,param_1);
      if (iVar2 != 0) break;
      Sleep(1);
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  iVar1 = game::ScriptCommand(&DAT_100ed610,param_1);
  if (iVar1 == 0) {
    return 0;
  }
  game::ScriptCommand(&DAT_100ed5fc,*(undefined4 *)(in_ECX + 0x44),param_1,local_4);
  return 1;
}

/* ---- 100b7810 CVehicle::RemoveComponent  size=61  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehicle::RemoveComponent(undefined2 param_1)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar1 = game::GetVehicleFromRef(*(undefined4 *)(in_ECX + 0x44));
    if (iVar1 != 0) {
      game::ScriptCommand(&DAT_100ed638,*(undefined4 *)(in_ECX + 0x44),param_1);
      return 1;
    }
  }
  return 0;
}

/* ---- 100b7850 CVehicle::SetPaintjob  size=77  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::SetPaintjob(byte param_1)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar1 = game::GetVehicleFromRef(*(undefined4 *)(in_ECX + 0x44));
    if ((iVar1 != 0) && (*(int *)(in_ECX + 0x4c) != 0)) {
      iVar1 = game::GetVehicleType(*(int *)(in_ECX + 0x4c));
      if ((iVar1 == 1) && (param_1 < 4)) {
        game::ScriptCommand(&DAT_100ed5e8,*(undefined4 *)(in_ECX + 0x44),param_1);
      }
    }
  }
  return;
}

/* ---- 100b78a0 CVehicle::Unk_100B78A0  size=16  callers=1  [reversed] ----
 */
/* samp-re: reversed */

bool CVehicle::Unk_100B78A0(void)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = game::GetVehicleFromRef(*(undefined4 *)(in_ECX + 0x44));
  return iVar1 != 0;
}

/* ---- 100b78b0 CVehicle::SetNumberPlate  size=25  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::SetNumberPlate(char *param_1)

{
  int in_ECX;
  
  _strncpy((char *)(in_ECX + 0x93),param_1,0x20);
  return;
}

/* ---- 100b78d0 CVehicle::SetZAngle  size=47  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::SetZAngle(float param_1)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = game::GetVehicleFromRef();
  if (iVar1 != 0) {
    game::ScriptCommand(&DAT_100ed4d0,*(undefined4 *)(in_ECX + 0x44),(double)param_1);
  }
  return;
}

/* ---- 100b7900 CVehicle::Unk_100B7900  size=69  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::Unk_100B7900(void)

{
  char cVar1;
  char *pcVar2;
  undefined4 uVar3;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x8f) == 0) {
    pcVar2 = (char *)(in_ECX + 0x93);
    do {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    if (pcVar2 != (char *)(in_ECX + 0x94)) {
      uVar3 = CLicensePlate::Create((char *)(in_ECX + 0x93));
      *(undefined4 *)(in_ECX + 0x8f) = uVar3;
    }
  }
  return;
}

/* ---- 100b7950 CVehicle::Unk_100B7950  size=31  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::Unk_100B7950(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x8f);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *(undefined4 *)(in_ECX + 0x8f) = 0;
  }
  return;
}

/* ---- 100b7970 CVehicle::SetEngineParam  size=10  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::SetEngineParam(undefined4 param_1)

{
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 0x50) = param_1;
  return;
}

/* ---- 100b7980 CVehicle::GetEngineState  size=4  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehicle::GetEngineState(void)

{
  int in_ECX;
  
  return *(undefined4 *)(in_ECX + 0x50);
}

/* ---- 100b7990 CVehicle::SetLightsParam  size=10  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::SetLightsParam(undefined4 param_1)

{
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 0x54) = param_1;
  return;
}

/* ---- 100b79a0 CVehicle::GetLightsState  size=4  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CVehicle::GetLightsState(void)

{
  int in_ECX;
  
  return *(undefined4 *)(in_ECX + 0x54);
}

/* ---- 100b79b0 CVehicle::Unk_100B79B0  size=84  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::Unk_100B79B0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar1 = game::GetVehicleType(*(int *)(in_ECX + 0x4c));
    if (iVar1 == 1) {
      (*(code *)0x6a6ae0)(0,param_2,param_1,param_3,1);
    }
  }
  return;
}

/* ---- 100b7a10 CVehicle::GetBikeLean  size=42  callers=1  [reversed] ----
 */
/* samp-re: reversed */

float10 CVehicle::GetBikeLean(void)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar1 = game::GetVehicleFromRef(*(undefined4 *)(in_ECX + 0x44));
    if (iVar1 != 0) {
      return (float10)*(float *)(*(int *)(in_ECX + 0x4c) + 0x648);
    }
  }
  return (float10)0.0;
}

/* ---- 100b7a40 CVehicle::SetBikeLean  size=74  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::SetBikeLean(float param_1)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar1 = game::GetVehicleFromRef(*(undefined4 *)(in_ECX + 0x44));
    if (((iVar1 != 0) && (param_1 <= 1.0)) && (-1.0 <= param_1)) {
      *(float *)(*(int *)(in_ECX + 0x4c) + 0x64c) = param_1;
    }
  }
  return;
}

/* ---- 100b7a90 CVehicle::HasField8B  size=14  callers=1  [reversed] ----
 */
/* samp-re: reversed */

bool CVehicle::HasField8B(void)

{
  int in_ECX;
  
  return *(int *)(in_ECX + 0x8b) != 0;
}

/* ---- 100b7aa0 CVehicle::GetField488  size=38  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined1 CVehicle::GetField488(void)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    iVar1 = game::GetVehicleFromRef(*(undefined4 *)(in_ECX + 0x44));
    if (iVar1 != 0) {
      return *(undefined1 *)(*(int *)(in_ECX + 0x4c) + 0x488);
    }
  }
  return 0;
}

/* ---- 100b7ad0 CVehicle::Unk_100B7AD0  size=36  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::Unk_100B7AD0(undefined1 param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    (*(code *)0x6d3080)(param_1,*(int *)(in_ECX + 0x4c));
  }
  return;
}

/* ---- 100b7b00 CVehicle::Unk_100B7B00  size=36  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::Unk_100B7B00(undefined1 param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x4c) != 0) {
    (*(code *)0x6d30b0)(param_1,*(int *)(in_ECX + 0x4c));
  }
  return;
}

/* ---- 100b7b30 CVehicle::Construct  size=1296  callers=4  [reversed] ----
 * strings: "Warning: couldn't create vehicle type: %u"; 'Warning: bad train carriages'
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CVehicle::Construct(uint param_1,float param_2,float param_3,float param_4,float param_5,
                        undefined4 param_6,int param_7)

{
  DWORD DVar1;
  undefined4 *in_ECX;
  int iVar2;
  undefined4 *puVar3;
  undefined **ppuVar4;
  undefined4 uVar5;
  undefined *apuStackY_a4 [4];
  undefined4 uStackY_94;
  undefined4 uStackY_90;
  undefined *puStackY_8c;
  undefined *puStackY_88;
  undefined1 auStackY_84 [8];
  undefined1 auStackY_7c [8];
  undefined1 auStackY_74 [8];
  char *pcStackY_6c;
  undefined4 local_4c [12];
  float local_1c;
  float local_18;
  float local_14;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e4828;
  local_c = ExceptionList;
  puVar3 = in_ECX;
  ExceptionList = &local_c;
  for (iVar2 = 0xf; puVar3 = puVar3 + 1, iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
  }
  local_4 = 0;
  *in_ECX = &PTR_ScalarDelete_100ed6e8;
  in_ECX[0x13] = 0;
  in_ECX[0x11] = 0;
  in_ECX[0x12] = 0;
  if (param_1 == 0x21a) {
    uVar5 = 5;
  }
  else if (param_1 == 0x219) {
    uVar5 = 3;
  }
  else {
    if ((param_1 == 0x23a) || (param_1 == 0x239)) {
      if (param_1 != 0x1c1) {
        if ((param_1 == 0x23a) || (param_1 == 0x239)) {
          if (DAT_1026dd1c != 0) {
            iVar2 = *(int *)(DAT_1026dd1c + 0x5d4);
            in_ECX[0x13] = iVar2;
            if (iVar2 != 0) {
              pcStackY_6c = (char *)0x100b7dcc;
              _DAT_1026dd20 = game::GetVehicleRef();
              in_ECX[0x11] = _DAT_1026dd20;
              in_ECX[0x10] = in_ECX[0x13];
              DAT_1026dd1c = in_ECX[0x13];
              goto LAB_100b7fdd;
            }
            pcStackY_6c = (char *)g_pChat;
            auStackY_74._4_4_ = 0x100b7db2;
            CChat::AddInfoMessage();
          }
          in_ECX[0x10] = 0;
          in_ECX[0x13] = 0;
          DAT_1026dd1c = 0;
          ExceptionList = local_c;
          return;
        }
        goto LAB_100b7fdd;
      }
    }
    else if (param_1 != 0x1c1) {
      pcStackY_6c = (char *)0x100b7bc4;
      iVar2 = CGame::IsModelLoaded();
      if (iVar2 == 0) {
        pcStackY_6c = (char *)param_1;
        auStackY_74._4_4_ = 0x100b7bd6;
        CGame::RequestModel();
        CGame::LoadRequestedModels();
        pcStackY_6c = (char *)0x100b7bed;
        iVar2 = CGame::IsModelLoaded();
        while (iVar2 == 0) {
          pcStackY_6c = (char *)0x100b7bfa;
          Sleep(0);
          pcStackY_6c = (char *)0x100b7c06;
          iVar2 = CGame::IsModelLoaded();
        }
      }
      if (param_7 == 0) {
        *(undefined4 *)((int)in_ECX + 0x8b) = 0;
      }
      else {
        DAT_1015155c = 1;
        *(undefined4 *)((int)in_ECX + 0x8b) = 1;
      }
      unique0x0000aa00 = (double)param_4;
      unique0x0000aa00 = (double)param_3;
      unique0x0000aa00 = (double)param_2;
      auStackY_84._0_4_ = param_1;
      puStackY_88 = &DAT_100ed4a8;
      puStackY_8c = (undefined *)0x100b7c5b;
      game::ScriptCommand();
      pcStackY_6c = SUB84((double)param_5,0);
      auStackY_74._4_4_ = 0;
      auStackY_74._0_4_ = &DAT_100ed4d0;
      auStackY_7c._4_4_ = 0x100b7c78;
      game::ScriptCommand();
      auStackY_7c._4_4_ = 0;
      auStackY_7c._0_4_ = 0;
      auStackY_84._4_4_ = &DAT_100ed5ac;
      auStackY_84._0_4_ = 0x100b7c88;
      game::ScriptCommand();
      auStackY_84._0_4_ = 0;
      puStackY_88 = (undefined *)0x0;
      puStackY_8c = &DAT_100ed5d4;
      uStackY_90 = 0x100b7c98;
      game::ScriptCommand();
      uStackY_90 = 0;
      uStackY_94 = 0;
      apuStackY_a4[3] = &DAT_100ed64c;
      apuStackY_a4[2] = (undefined *)0x100b7ca8;
      game::ScriptCommand();
      pcStackY_6c = (char *)0x100b7cb5;
      iVar2 = game::GetVehicleFromRef();
      in_ECX[0x13] = iVar2;
      in_ECX[0x10] = iVar2;
      in_ECX[0x11] = 0;
      if (iVar2 == 0) {
        pcStackY_6c = "Warning: couldn\'t create vehicle type: %u";
        auStackY_74._4_4_ = g_pChat;
        auStackY_74._0_4_ = 0x100b7cd7;
        CChat::AddInfoMessage();
        ExceptionList = local_c;
        return;
      }
      _DAT_1026dd20 = 0;
      *(undefined4 *)(in_ECX[0x13] + 0x4f8) = 0;
      *(undefined4 *)(in_ECX[0x13] + 0x4b0) = 0;
      in_ECX[0x17] = 0;
      pcStackY_6c = (char *)0x100b7d06;
      CEntity::GetMatrix();
      iVar2 = GetVehicleSubtype();
      if ((iVar2 != 2) && (iVar2 = GetVehicleSubtype(), iVar2 != 6)) {
        param_4 = param_4 + 0.25;
      }
      local_14 = param_4;
      local_1c = param_2;
      local_18 = param_3;
      puVar3 = local_4c;
      ppuVar4 = apuStackY_a4;
      for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
        *ppuVar4 = (undefined *)*puVar3;
        puVar3 = puVar3 + 1;
        ppuVar4 = ppuVar4 + 1;
      }
      CEntity::SetMatrix();
      *(undefined4 *)((int)in_ECX + 0x87) = param_6;
      goto LAB_100b7fdd;
    }
    uVar5 = 9;
  }
  param_1 = (uint)(180.0 < param_5);
  pcStackY_6c = (char *)0x21a;
  auStackY_74._4_4_ = 0x100b7e2d;
  CGame::RequestModel();
  pcStackY_6c = (char *)0x23a;
  auStackY_74._4_4_ = 0x100b7e3f;
  CGame::RequestModel();
  pcStackY_6c = (char *)0x219;
  auStackY_74._4_4_ = 0x100b7e51;
  CGame::RequestModel();
  pcStackY_6c = (char *)0x239;
  auStackY_74._4_4_ = 0x100b7e63;
  CGame::RequestModel();
  pcStackY_6c = (char *)0x1c1;
  auStackY_74._4_4_ = 0x100b7e75;
  CGame::RequestModel();
  CGame::LoadRequestedModels();
  pcStackY_6c = (char *)0x100b7e90;
  iVar2 = CGame::IsModelLoaded();
  while (iVar2 == 0) {
    pcStackY_6c = (char *)0x100b7ea3;
    Sleep(0);
    pcStackY_6c = (char *)0x100b7eb3;
    iVar2 = CGame::IsModelLoaded();
  }
  pcStackY_6c = (char *)0x100b7ec7;
  iVar2 = CGame::IsModelLoaded();
  while (iVar2 == 0) {
    pcStackY_6c = (char *)0x100b7ed3;
    Sleep(0);
    pcStackY_6c = (char *)0x100b7ee3;
    iVar2 = CGame::IsModelLoaded();
  }
  pcStackY_6c = (char *)0x100b7ef7;
  iVar2 = CGame::IsModelLoaded();
  while (iVar2 == 0) {
    pcStackY_6c = (char *)0x100b7f03;
    Sleep(0);
    pcStackY_6c = (char *)0x100b7f13;
    iVar2 = CGame::IsModelLoaded();
  }
  pcStackY_6c = (char *)0x100b7f27;
  iVar2 = CGame::IsModelLoaded();
  while (iVar2 == 0) {
    pcStackY_6c = (char *)0x100b7f33;
    Sleep(0);
    pcStackY_6c = (char *)0x100b7f43;
    iVar2 = CGame::IsModelLoaded();
  }
  pcStackY_6c = (char *)0x100b7f57;
  iVar2 = CGame::IsModelLoaded();
  while (iVar2 == 0) {
    pcStackY_6c = (char *)0x100b7f63;
    Sleep(0);
    pcStackY_6c = (char *)0x100b7f73;
    iVar2 = CGame::IsModelLoaded();
  }
  pcStackY_6c = (char *)param_1;
  auStackY_74 = (undefined1  [8])(double)param_4;
  auStackY_7c = (undefined1  [8])(double)param_3;
  auStackY_84 = (undefined1  [8])(double)param_2;
  puStackY_8c = &DAT_100ed584;
  uStackY_90 = 0x100b7fac;
  puStackY_88 = (undefined *)uVar5;
  game::ScriptCommand();
  pcStackY_6c = (char *)0x100b7fb9;
  uVar5 = game::GetVehicleFromRef();
  in_ECX[0x13] = uVar5;
  in_ECX[0x10] = uVar5;
  in_ECX[0x11] = 0;
  _DAT_1026dd20 = 0;
  DAT_1026dd1c = in_ECX[0x13];
  pcStackY_6c = (char *)0x100b7fdd;
  game::Unk_100B3A20();
LAB_100b7fdd:
  in_ECX[0x16] = 0;
  *(undefined1 *)(in_ECX + 0x19) = 0;
  *(undefined4 *)((int)in_ECX + 0x65) = 0;
  in_ECX[0x2d] = 0;
  *(undefined4 *)((int)in_ECX + 0x6d) = 0;
  DVar1 = GetTickCount();
  *(DWORD *)((int)in_ECX + 0x69) = DVar1;
  in_ECX[0x14] = 0xffffffff;
  in_ECX[0x15] = 0xffffffff;
  in_ECX[0x18] = 0;
  *(undefined4 *)((int)in_ECX + 0x7b) = 0;
  *(undefined4 *)((int)in_ECX + 0x71) = 0;
  *(undefined4 *)((int)in_ECX + 0x75) = 0;
  *(undefined4 *)((int)in_ECX + 0x8f) = 0;
  *(undefined4 *)((int)in_ECX + 0x93) = 0;
  *(undefined4 *)((int)in_ECX + 0x97) = 0;
  *(undefined4 *)((int)in_ECX + 0x9b) = 0;
  *(undefined4 *)((int)in_ECX + 0x9f) = 0;
  *(undefined4 *)((int)in_ECX + 0xa3) = 0;
  *(undefined4 *)((int)in_ECX + 0xa7) = 0;
  *(undefined4 *)((int)in_ECX + 0xab) = 0;
  *(undefined4 *)((int)in_ECX + 0xaf) = 0;
  *(undefined1 *)((int)in_ECX + 0xb3) = 0;
  ExceptionList = local_c;
  return;
}

/* ---- 100b8050 CVehicle::Destruct  size=286  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::Destruct(void)

{
  short sVar1;
  int *piVar2;
  short sVar3;
  int iVar4;
  undefined4 *in_ECX;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_100e4848;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  *in_ECX = &PTR_ScalarDelete_100ed6e8;
  local_8 = 0;
  iVar4 = game::GetVehicleFromRef(in_ECX[0x11]);
  in_ECX[0x13] = iVar4;
  if (iVar4 != 0) {
    if (in_ECX[0x2d] != 0) {
      game::ScriptCommand(&DAT_100ed4f8,in_ECX[0x2d]);
      in_ECX[0x2d] = 0;
    }
    EjectOccupants();
    if (in_ECX[0x12] != 0) {
      Unk_100B73A0();
      in_ECX[0x12] = 0;
    }
    piVar2 = *(int **)((int)in_ECX + 0x8f);
    if (piVar2 != (int *)0x0) {
      (**(code **)(*piVar2 + 8))(piVar2);
      *(undefined4 *)((int)in_ECX + 0x8f) = 0;
    }
    sVar1 = *(short *)(in_ECX[0x13] + 0x22);
    if ((sVar1 == 0x21a) || (sVar1 == 0x219)) {
      game::ScriptCommand(&DAT_100ed598,in_ECX[0x11]);
    }
    else {
      game::ScriptCommand(&DAT_100ed4bc,in_ECX[0x11]);
      sVar3 = game::GetModelRefCount(sVar1);
      if ((sVar3 == 0) && (*(int *)((int)in_ECX + 0x87) == 0)) {
        iVar4 = CGame::GetLoadedVehicleModelCount();
        if (0x50 < iVar4) {
          iVar4 = CGame::IsModelLoaded(sVar1);
          if (iVar4 != 0) {
            (*(code *)0x4089a0)(sVar1);
          }
        }
      }
    }
  }
  *in_ECX = &PTR_ScalarDelete_100ec28c;
  ExceptionList = local_10;
  return;
}

/* ---- 100b8170 CVehicle::Add  size=40  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::Add(void)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = CEntity::Unk_1009ECC0();
  if (iVar1 == 0) {
    CEntity::AddToWorld();
    piVar2 = (int *)GetTrailer();
    if (piVar2 != (int *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x100b8193. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(*piVar2 + 4))();
      return;
    }
  }
  return;
}

/* ---- 100b81a0 CVehicle::Remove  size=40  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::Remove(void)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = CEntity::Unk_1009ECC0();
  if (iVar1 != 0) {
    piVar2 = (int *)GetTrailer();
    if (piVar2 != (int *)0x0) {
      (**(code **)(*piVar2 + 8))();
    }
    CEntity::RemoveFromWorld();
    return;
  }
  return;
}

/* ---- 100b81d0 CVehicle::SetEngineState  size=220  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CVehicle::SetEngineState(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  int in_ECX;
  
  iVar2 = *(int *)(in_ECX + 0x4c);
  if (iVar2 != 0) {
    if (param_1 == 0) {
      *(byte *)(iVar2 + 0x428) = *(byte *)(iVar2 + 0x428) & 0xef;
      if (*(int *)(in_ECX + 0x4c) != 0) {
        iVar2 = game::GetVehicleType(*(int *)(in_ECX + 0x4c));
        uVar1 = _DAT_00b6b990;
        if ((iVar2 == 3) && (*(int *)(in_ECX + 0x75) != 0)) {
          if ((*(int *)(in_ECX + 0x4c) != 0) && (0.0 < *(float *)(*(int *)(in_ECX + 0x4c) + 0x4c0)))
          {
            (*(code *)0x4fcf40)();
          }
          _DAT_00b6b990 = uVar1;
          *(undefined4 *)(in_ECX + 0x75) = 0;
          return;
        }
      }
    }
    else {
      *(byte *)(iVar2 + 0x428) = *(byte *)(iVar2 + 0x428) | 0x10;
      if (*(int *)(in_ECX + 0x4c) != 0) {
        iVar2 = game::GetVehicleType(*(int *)(in_ECX + 0x4c));
        if (iVar2 == 3) {
          iVar2 = Unk_100B6850();
          if (iVar2 != 0) {
            iVar2 = Unk_100B6B60();
            if (iVar2 == 0) {
              *(undefined4 *)(in_ECX + 0x75) = 1;
            }
          }
        }
      }
    }
  }
  return;
}

/* ---- 100b82b0 CVehicle::ScalarDelete  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CVehicle::ScalarDelete(byte param_1)

{
  void *in_ECX;
  
  Destruct();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 100b82f0 FUN_100b82f0  size=30  callers=0  [todo] ----
 */
void FUN_100b82f0(byte param_1)

{
  void *in_ECX;
  
  FUN_100b9490();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 100b8310 FUN_100b8310  size=13  callers=1  [todo] ----
 */
undefined4 FUN_100b8310(void)

{
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 4) = 0x74;
  return 1;
}

/* ---- 100b8320 FUN_100b8320  size=246  callers=2  [todo] ----
 */
undefined4 FUN_100b8320(int param_1,float *param_2,float *param_3)

{
  int iVar1;
  int iVar2;
  
  *param_2 = 100000.0;
  param_2[1] = 100000.0;
  param_2[2] = 100000.0;
  *param_3 = -100000.0;
  param_3[1] = -100000.0;
  param_3[2] = -100000.0;
  if (*(int *)(param_1 + 0x44) != 0) {
    iVar2 = 0;
    if (*(int *)(param_1 + 0x12) != 0) {
      iVar1 = 0;
      do {
        if (*(float *)(*(int *)(param_1 + 0x44) + iVar1) < *param_2) {
          *param_2 = *(float *)(*(int *)(param_1 + 0x44) + iVar1);
        }
        if (*(float *)(*(int *)(param_1 + 0x44) + 4 + iVar1) < param_2[1]) {
          param_2[1] = *(float *)(*(int *)(param_1 + 0x44) + 4 + iVar1);
        }
        if (*(float *)(*(int *)(param_1 + 0x44) + 8 + iVar1) < param_2[2]) {
          param_2[2] = *(float *)(*(int *)(param_1 + 0x44) + 8 + iVar1);
        }
        if (*param_3 < *(float *)(*(int *)(param_1 + 0x44) + iVar1)) {
          *param_3 = *(float *)(*(int *)(param_1 + 0x44) + iVar1);
        }
        if (param_3[1] < *(float *)(*(int *)(param_1 + 0x44) + 4 + iVar1)) {
          param_3[1] = *(float *)(*(int *)(param_1 + 0x44) + 4 + iVar1);
        }
        if (param_3[2] < *(float *)(*(int *)(param_1 + 0x44) + 8 + iVar1)) {
          param_3[2] = *(float *)(*(int *)(param_1 + 0x44) + 8 + iVar1);
        }
        iVar2 = iVar2 + 1;
        iVar1 = iVar1 + 0xc;
      } while (iVar2 != *(int *)(param_1 + 0x12));
    }
    return 1;
  }
  return 0;
}

/* ---- 100b8420 FUN_100b8420  size=40  callers=0  [todo] ----
 */
undefined4 FUN_100b8420(int param_1)

{
  int in_ECX;
  
  FUN_100b8320(param_1,in_ECX + 0x20,in_ECX + 0x2c);
  *(undefined4 *)(in_ECX + 0x44) = *(undefined4 *)(param_1 + 0x38);
  return 1;
}

/* ---- 100b8450 FUN_100b8450  size=392  callers=0  [todo] ----
 */
undefined4 FUN_100b8450(int param_1)

{
  int *piVar1;
  int iVar2;
  undefined2 uVar3;
  void *pvVar4;
  int iVar5;
  int in_ECX;
  
  iVar2 = param_1;
  FUN_100b8320(param_1,in_ECX + 0x20,in_ECX + 0x2c);
  *(undefined4 *)(in_ECX + 0x44) = *(undefined4 *)(param_1 + 0x38);
  if (*(int *)(param_1 + 0x3c) == 0) {
    return 0;
  }
  if (*(void **)(in_ECX + 0x88) != (void *)0x0) {
    crt::free(*(void **)(in_ECX + 0x88));
    *(undefined4 *)(in_ECX + 0x88) = 0;
  }
  pvVar4 = SampCalloc(*(size_t *)(param_1 + 0xe),8);
  *(void **)(in_ECX + 0x88) = pvVar4;
  *(undefined4 *)(in_ECX + 0x8c) = *(undefined4 *)(param_1 + 0xe);
  iVar5 = 0;
  if (*(int *)(param_1 + 0xe) != 0) {
    do {
      *(undefined2 *)(*(int *)(in_ECX + 0x88) + iVar5 * 8) =
           *(undefined2 *)(*(int *)(param_1 + 0x28) + 6 + iVar5 * 8);
      *(undefined2 *)(*(int *)(in_ECX + 0x88) + 2 + iVar5 * 8) =
           *(undefined2 *)(*(int *)(param_1 + 0x28) + iVar5 * 8);
      *(undefined2 *)(*(int *)(in_ECX + 0x88) + 4 + iVar5 * 8) =
           *(undefined2 *)(*(int *)(param_1 + 0x28) + 2 + iVar5 * 8);
      *(undefined1 *)(*(int *)(in_ECX + 0x88) + 6 + iVar5 * 8) = 0;
      *(undefined1 *)(*(int *)(in_ECX + 0x88) + 7 + iVar5 * 8) = 0xff;
      iVar5 = iVar5 + 1;
    } while (iVar5 != *(int *)(param_1 + 0xe));
  }
  if (*(void **)(in_ECX + 0x90) != (void *)0x0) {
    crt::free(*(void **)(in_ECX + 0x90));
    *(undefined4 *)(in_ECX + 0x90) = 0;
  }
  pvVar4 = SampCalloc(*(size_t *)(param_1 + 0x12),6);
  *(void **)(in_ECX + 0x90) = pvVar4;
  *(undefined4 *)(in_ECX + 0x94) = *(undefined4 *)(param_1 + 0x12);
  piVar1 = (int *)(param_1 + 0x12);
  param_1 = 0;
  if (*piVar1 != 0) {
    iVar5 = 0;
    do {
      uVar3 = FUN_100c7c84();
      *(undefined2 *)(*(int *)(in_ECX + 0x90) + iVar5) = uVar3;
      uVar3 = FUN_100c7c84();
      *(undefined2 *)(*(int *)(in_ECX + 0x90) + 2 + iVar5) = uVar3;
      uVar3 = FUN_100c7c84();
      *(undefined2 *)(*(int *)(in_ECX + 0x90) + 4 + iVar5) = uVar3;
      param_1 = param_1 + 1;
      iVar5 = iVar5 + 6;
    } while (param_1 != *(int *)(iVar2 + 0x12));
  }
  return 1;
}

/* ---- 100b85e0 FUN_100b85e0  size=167  callers=1  [todo] ----
 */
undefined4 FUN_100b85e0(short *param_1,float *param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  undefined4 uVar5;
  short sVar6;
  
  fVar2 = (float)(int)*param_1 * 0.0078125;
  fVar3 = (float)(int)param_1[1] * 0.0078125;
  fVar4 = (float)(int)param_1[2] * 0.0078125;
  fVar1 = *param_2;
  sVar6 = param_1[2] >> 0xf;
  uVar5 = CONCAT22(sVar6,(ushort)(fVar2 < fVar1) << 8 | (ushort)(NAN(fVar2) || NAN(fVar1)) << 10 |
                         (ushort)(fVar2 == fVar1) << 0xe);
  if (fVar2 >= fVar1) {
    fVar1 = param_2[3];
    uVar5 = CONCAT22(sVar6,(ushort)(fVar2 < fVar1) << 8 | (ushort)(NAN(fVar2) || NAN(fVar1)) << 10 |
                           (ushort)(fVar2 == fVar1) << 0xe);
    if (fVar2 < fVar1 != (fVar2 == fVar1)) {
      fVar1 = param_2[1];
      uVar5 = CONCAT22(sVar6,(ushort)(fVar3 < fVar1) << 8 | (ushort)(NAN(fVar3) || NAN(fVar1)) << 10
                             | (ushort)(fVar3 == fVar1) << 0xe);
      if (fVar3 >= fVar1) {
        fVar1 = param_2[4];
        uVar5 = CONCAT22(sVar6,(ushort)(fVar3 < fVar1) << 8 |
                               (ushort)(NAN(fVar3) || NAN(fVar1)) << 10 |
                               (ushort)(fVar3 == fVar1) << 0xe);
        if (fVar3 < fVar1 != (fVar3 == fVar1)) {
          fVar1 = param_2[2];
          uVar5 = CONCAT22(sVar6,(ushort)(fVar4 < fVar1) << 8 |
                                 (ushort)(NAN(fVar4) || NAN(fVar1)) << 10 |
                                 (ushort)(fVar4 == fVar1) << 0xe);
          if (fVar4 >= fVar1) {
            fVar1 = param_2[5];
            uVar5 = CONCAT22(sVar6,(ushort)(fVar4 < fVar1) << 8 |
                                   (ushort)(NAN(fVar4) || NAN(fVar1)) << 10 |
                                   (ushort)(fVar4 == fVar1) << 0xe);
            if (fVar4 < fVar1 != (fVar4 == fVar1)) {
              return CONCAT31((int3)((uint)uVar5 >> 8),1);
            }
          }
        }
      }
    }
  }
  return uVar5;
}

/* ---- 100b8690 FUN_100b8690  size=105  callers=1  [todo] ----
 */
undefined1 FUN_100b8690(ushort *param_1,undefined4 param_2)

{
  int iVar1;
  char cVar2;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 0x90);
  cVar2 = FUN_100b85e0(iVar1 + (uint)*param_1 * 6,param_2);
  if (cVar2 == '\0') {
    cVar2 = FUN_100b85e0(iVar1 + (uint)param_1[1] * 6,param_2);
    if (cVar2 == '\0') {
      cVar2 = FUN_100b85e0(iVar1 + (uint)param_1[2] * 6,param_2);
      if (cVar2 == '\0') {
        return 0;
      }
    }
  }
  return 1;
}

/* ---- 100b8700 FUN_100b8700  size=50  callers=1  [todo] ----
 */
void FUN_100b8700(short *param_1,short *param_2)

{
  if (*param_2 < *param_1) {
    *param_1 = *param_2;
  }
  if (param_2[1] < param_1[1]) {
    param_1[1] = param_2[1];
  }
  if (param_2[2] < param_1[2]) {
    param_1[2] = param_2[2];
  }
  return;
}

/* ---- 100b8740 FUN_100b8740  size=50  callers=1  [todo] ----
 */
void FUN_100b8740(short *param_1,short *param_2)

{
  if (*param_1 < *param_2) {
    *param_1 = *param_2;
  }
  if (param_1[1] < param_2[1]) {
    param_1[1] = param_2[1];
  }
  if (param_1[2] < param_2[2]) {
    param_1[2] = param_2[2];
  }
  return;
}

/* ---- 100b88b0 FUN_100b88b0  size=106  callers=1  [todo] ----
 */
undefined4 FUN_100b88b0(uint param_1)

{
  void *pvVar1;
  uint uVar2;
  int *in_ECX;
  
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[1] = 0;
    return 1;
  }
  pvVar1 = crt::Realloc((void *)*in_ECX,param_1 * 4);
  if (pvVar1 == (void *)0x0) {
    return 0;
  }
  *in_ECX = (int)pvVar1;
  uVar2 = in_ECX[1];
  if (uVar2 < param_1) {
    do {
      *(undefined4 *)(*in_ECX + uVar2 * 4) = 0;
      uVar2 = uVar2 + 1;
    } while (uVar2 != param_1);
  }
  in_ECX[1] = param_1;
  return 1;
}

/* ---- 100b8920 FUN_100b8920  size=106  callers=1  [todo] ----
 */
undefined4 FUN_100b8920(uint param_1)

{
  void *pvVar1;
  uint uVar2;
  int *in_ECX;
  
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[1] = 0;
    return 1;
  }
  pvVar1 = crt::Realloc((void *)*in_ECX,param_1 * 4);
  if (pvVar1 == (void *)0x0) {
    return 0;
  }
  *in_ECX = (int)pvVar1;
  uVar2 = in_ECX[1];
  if (uVar2 < param_1) {
    do {
      *(undefined4 *)(*in_ECX + uVar2 * 4) = 0;
      uVar2 = uVar2 + 1;
    } while (uVar2 != param_1);
  }
  in_ECX[1] = param_1;
  return 1;
}

/* ---- 100b8990 FUN_100b8990  size=36  callers=1  [todo] ----
 */
void FUN_100b8990(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  for (; param_1 != param_2; param_1 = param_1 + 2) {
    *param_1 = *param_3;
    param_1[1] = param_3[1];
  }
  return;
}

/* ---- 100b8a50 FUN_100b8a50  size=58  callers=2  [todo] ----
 */
void FUN_100b8a50(int *param_1)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 0x1c);
  while (iVar1 != 0) {
    FUN_100b8a50(param_1);
    in_ECX = *(int *)(in_ECX + 0x20);
    iVar1 = *(int *)(in_ECX + 0x1c);
  }
  if ((*(int *)(in_ECX + 0x28) != 0) &&
     (*(int *)(in_ECX + 0x2c) - *(int *)(in_ECX + 0x28) >> 3 != 0)) {
    *param_1 = *param_1 + 1;
  }
  return;
}

/* ---- 100b8a90 FUN_100b8a90  size=602  callers=0  [todo] ----
 */
/* WARNING: Removing unreachable block (ram,0x100b8cbf) */
/* WARNING: Removing unreachable block (ram,0x100b8cc7) */

undefined4 FUN_100b8a90(undefined4 param_1,char *param_2)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  int in_ECX;
  uint uVar4;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e4868;
  local_c = ExceptionList;
  uVar4 = 0;
  local_4 = 0;
  ExceptionList = &local_c;
  _strncpy((char *)(in_ECX + 8),param_2,0x14);
  FUN_100b8310();
  FUN_100bafd0(in_ECX,0x78);
  uVar1 = *(uint *)(in_ECX + 0x84);
  if (uVar1 != 0) {
    *(short *)(in_ECX + 0x48) = (short)uVar1;
    do {
      if ((uVar4 < *(uint *)(in_ECX + 0x84)) && (*(int *)(*(int *)(in_ECX + 0x80) + uVar4 * 4) != 0)
         ) {
        if (uVar4 < *(uint *)(in_ECX + 0x84)) {
          uVar3 = *(undefined4 *)(*(int *)(in_ECX + 0x80) + uVar4 * 4);
        }
        else {
          uVar3 = 0;
        }
        FUN_100bafd0(uVar3,0x14);
      }
      uVar4 = uVar4 + 1;
    } while (uVar4 != uVar1);
    *(undefined4 *)(in_ECX + 4) = *(undefined4 *)(in_ECX + 4);
    *(undefined4 *)(in_ECX + 0x54) = 0xfffffffc;
  }
  uVar4 = 0;
  uVar1 = *(uint *)(in_ECX + 0x7c);
  if (uVar1 != 0) {
    *(short *)(in_ECX + 0x4a) = (short)uVar1;
    do {
      if ((uVar4 < *(uint *)(in_ECX + 0x7c)) && (*(int *)(*(int *)(in_ECX + 0x78) + uVar4 * 4) != 0)
         ) {
        if (uVar4 < *(uint *)(in_ECX + 0x7c)) {
          uVar3 = *(undefined4 *)(*(int *)(in_ECX + 0x78) + uVar4 * 4);
        }
        else {
          uVar3 = 0;
        }
        FUN_100bafd0(uVar3,0x1c);
      }
      uVar4 = uVar4 + 1;
    } while (uVar4 != uVar1);
    *(undefined4 *)(in_ECX + 4) = *(undefined4 *)(in_ECX + 4);
    *(undefined4 *)(in_ECX + 0x58) = 0xfffffffc;
  }
  if (*(int *)(in_ECX + 0x9c) != 0) {
    *(uint *)(in_ECX + 0x50) = *(uint *)(in_ECX + 0x50) | 8;
    FUN_100bafd0(*(undefined4 *)(in_ECX + 0x98),*(int *)(in_ECX + 0x9c) * 0x1c);
    param_2 = *(char **)(in_ECX + 0x9c);
    *(undefined4 *)(in_ECX + 4) = *(undefined4 *)(in_ECX + 4);
    FUN_100bafd0(&param_2,4);
    *(int *)(in_ECX + 4) = *(int *)(in_ECX + 4) + 4;
  }
  iVar2 = *(int *)(in_ECX + 0x8c);
  if (iVar2 != 0) {
    *(short *)(in_ECX + 0x4c) = (short)iVar2;
    FUN_100bafd0(*(undefined4 *)(in_ECX + 0x88),iVar2 * 8);
    *(undefined4 *)(in_ECX + 100) = 0xfffffffc;
    *(undefined4 *)(in_ECX + 4) = *(undefined4 *)(in_ECX + 4);
  }
  if (*(int *)(in_ECX + 0x94) != 0) {
    FUN_100bafd0(*(undefined4 *)(in_ECX + 0x90),*(int *)(in_ECX + 0x94) * 6);
    *(undefined4 *)(in_ECX + 0x60) = 0xfffffffc;
    *(undefined4 *)(in_ECX + 4) = *(undefined4 *)(in_ECX + 4);
  }
  FUN_100bafd0(in_ECX,0x78);
  FUN_100baf40(param_1);
  ExceptionList = local_c;
  return 1;
}

/* ---- 100b8d80 FUN_100b8d80  size=85  callers=0  [todo] ----
 */
int FUN_100b8d80(int param_1)

{
  int iVar1;
  char cVar2;
  int iVar3;
  int *in_ECX;
  int *piVar4;
  
  iVar1 = in_ECX[1];
  iVar3 = 0;
  if (iVar1 != 0) {
    piVar4 = (int *)*in_ECX;
    do {
      if (*piVar4 == 0) {
        if (-1 < iVar3) {
          ((int *)*in_ECX)[iVar3] = param_1;
          return iVar3;
        }
        break;
      }
      iVar3 = iVar3 + 1;
      piVar4 = piVar4 + 1;
    } while (iVar3 != iVar1);
  }
  cVar2 = FUN_100b88b0(iVar1 + 1);
  if (cVar2 == '\0') {
    return -1;
  }
  *(int *)(*in_ECX + iVar1 * 4) = param_1;
  return iVar1;
}

/* ---- 100b8de0 FUN_100b8de0  size=85  callers=0  [todo] ----
 */
int FUN_100b8de0(int param_1)

{
  int iVar1;
  char cVar2;
  int iVar3;
  int *in_ECX;
  int *piVar4;
  
  iVar1 = in_ECX[1];
  iVar3 = 0;
  if (iVar1 != 0) {
    piVar4 = (int *)*in_ECX;
    do {
      if (*piVar4 == 0) {
        if (-1 < iVar3) {
          ((int *)*in_ECX)[iVar3] = param_1;
          return iVar3;
        }
        break;
      }
      iVar3 = iVar3 + 1;
      piVar4 = piVar4 + 1;
    } while (iVar3 != iVar1);
  }
  cVar2 = FUN_100b8920(iVar1 + 1);
  if (cVar2 == '\0') {
    return -1;
  }
  *(int *)(*in_ECX + iVar1 * 4) = param_1;
  return iVar1;
}

/* ---- 100b8e40 FUN_100b8e40  size=40  callers=1  [todo] ----
 */
void FUN_100b8e40(int param_1,int param_2,undefined4 *param_3)

{
  for (; param_1 != param_2; param_2 = param_2 + -8) {
    param_3[-2] = *(undefined4 *)(param_2 + -8);
    param_3[-1] = *(undefined4 *)(param_2 + -4);
    param_3 = param_3 + -2;
  }
  return;
}

/* ---- 100b8ea0 FUN_100b8ea0  size=43  callers=1  [todo] ----
 */
void FUN_100b8ea0(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  for (; param_1 != param_2; param_1 = param_1 + 2) {
    if (param_3 != (undefined4 *)0x0) {
      *param_3 = *param_1;
      param_3[1] = param_1[1];
    }
    param_3 = param_3 + 2;
  }
  return;
}

/* ---- 100b8f10 FUN_100b8f10  size=41  callers=5  [todo] ----
 */
void FUN_100b8f10(undefined4 *param_1,int param_2,undefined4 *param_3)

{
  for (; param_2 != 0; param_2 = param_2 + -1) {
    if (param_1 != (undefined4 *)0x0) {
      *param_1 = *param_3;
      param_1[1] = param_3[1];
    }
    param_1 = param_1 + 2;
  }
  return;
}

/* ---- 100b9060 FUN_100b9060  size=723  callers=2  [todo] ----
 */
void FUN_100b9060(uint param_1)

{
  undefined4 *puVar1;
  int iVar2;
  short sVar3;
  int in_ECX;
  int iVar4;
  int iVar5;
  ushort *puVar6;
  undefined4 local_10;
  short local_c;
  undefined4 local_8;
  short local_4;
  
  iVar2 = param_1;
  iVar5 = *(int *)(in_ECX + 0x1c);
  while (iVar5 != 0) {
    FUN_100b9060(param_1);
    in_ECX = *(int *)(in_ECX + 0x20);
    iVar5 = *(int *)(in_ECX + 0x1c);
  }
  if ((*(int *)(in_ECX + 0x28) != 0) &&
     (*(int *)(in_ECX + 0x2c) - *(int *)(in_ECX + 0x28) >> 3 != 0)) {
    *(undefined2 *)(*(int *)(param_1 + 0x9c) * 0x1c + 0x18 + *(int *)(param_1 + 0x98)) =
         *(undefined2 *)(param_1 + 0x8c);
    if (*(int *)(in_ECX + 0x28) == 0) {
      sVar3 = 0;
    }
    else {
      sVar3 = (short)(*(int *)(in_ECX + 0x2c) - *(int *)(in_ECX + 0x28) >> 3);
    }
    *(short *)(*(int *)(param_1 + 0x9c) * 0x1c + 0x1a + *(int *)(param_1 + 0x98)) =
         *(short *)(param_1 + 0x8c) + sVar3 + -1;
    puVar6 = *(ushort **)(in_ECX + 0x28);
    puVar1 = (undefined4 *)(*(int *)(param_1 + 0x90) + (uint)*puVar6 * 6);
    local_10 = *puVar1;
    local_c = *(short *)(puVar1 + 1);
    puVar1 = (undefined4 *)(*(int *)(param_1 + 0x90) + (uint)*puVar6 * 6);
    local_8 = *puVar1;
    local_4 = *(short *)(puVar1 + 1);
    for (param_1 = 0;
        (*(int *)(in_ECX + 0x28) != 0 &&
        (param_1 < (uint)(*(int *)(in_ECX + 0x2c) - *(int *)(in_ECX + 0x28) >> 3)));
        param_1 = param_1 + 1) {
      iVar5 = *(int *)(iVar2 + 0x88);
      iVar4 = *(int *)(iVar2 + 0x8c) + param_1;
      *(undefined4 *)(iVar5 + iVar4 * 8) = *(undefined4 *)(puVar6 + param_1 * 4);
      *(undefined4 *)(iVar5 + 4 + iVar4 * 8) = *(undefined4 *)(puVar6 + param_1 * 4 + 2);
      puVar6 = *(ushort **)(in_ECX + 0x28);
      iVar5 = *(int *)(iVar2 + 0x90);
      FUN_100b8700(&local_10,iVar5 + (uint)puVar6[param_1 * 4] * 6);
      FUN_100b8700(&local_10,iVar5 + (uint)puVar6[param_1 * 4 + 1] * 6);
      FUN_100b8700(&local_10,iVar5 + (uint)puVar6[param_1 * 4 + 2] * 6);
      FUN_100b8740(&local_8,iVar5 + (uint)puVar6[param_1 * 4] * 6);
      FUN_100b8740(&local_8,iVar5 + (uint)puVar6[param_1 * 4 + 1] * 6);
      FUN_100b8740(&local_8,iVar5 + (uint)puVar6[param_1 * 4 + 2] * 6);
    }
    *(float *)(*(int *)(iVar2 + 0x9c) * 0x1c + *(int *)(iVar2 + 0x98)) =
         (float)(int)(short)local_10 * 0.0078125;
    *(float *)(*(int *)(iVar2 + 0x9c) * 0x1c + 4 + *(int *)(iVar2 + 0x98)) =
         (float)(int)local_10._2_2_ * 0.0078125;
    *(float *)(*(int *)(iVar2 + 0x9c) * 0x1c + 8 + *(int *)(iVar2 + 0x98)) =
         (float)(int)local_c * 0.0078125;
    *(float *)(*(int *)(iVar2 + 0x9c) * 0x1c + 0xc + *(int *)(iVar2 + 0x98)) =
         (float)(int)(short)local_8 * 0.0078125;
    *(float *)(*(int *)(iVar2 + 0x9c) * 0x1c + 0x10 + *(int *)(iVar2 + 0x98)) =
         (float)(int)local_8._2_2_ * 0.0078125;
    *(float *)(*(int *)(iVar2 + 0x9c) * 0x1c + 0x14 + *(int *)(iVar2 + 0x98)) =
         (float)(int)local_4 * 0.0078125;
    *(int *)(iVar2 + 0x9c) = *(int *)(iVar2 + 0x9c) + 1;
    if (*(int *)(in_ECX + 0x28) == 0) {
      iVar5 = 0;
    }
    else {
      iVar5 = *(int *)(in_ECX + 0x2c) - *(int *)(in_ECX + 0x28) >> 3;
    }
    *(int *)(iVar2 + 0x8c) = *(int *)(iVar2 + 0x8c) + iVar5;
  }
  return;
}

/* ---- 100b9340 FUN_100b9340  size=39  callers=1  [todo] ----
 */
int FUN_100b9340(int param_1,int param_2,undefined4 param_3)

{
  FUN_100b8f10(param_1,param_2,param_3);
  return param_1 + param_2 * 8;
}

/* ---- 100b9380 FUN_100b9380  size=42  callers=0  [todo] ----
 */
void FUN_100b9380(void)

{
  int in_ECX;
  
  if (*(void **)(in_ECX + 4) != (void *)0x0) {
    crt::Delete(*(void **)(in_ECX + 4));
  }
  *(undefined4 *)(in_ECX + 4) = 0;
  *(undefined4 *)(in_ECX + 8) = 0;
  *(undefined4 *)(in_ECX + 0xc) = 0;
  return;
}

/* ---- 100b93d0 FUN_100b93d0  size=30  callers=0  [todo] ----
 */
void FUN_100b93d0(byte param_1)

{
  void *in_ECX;
  
  FUN_100b93f0();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 100b93f0 FUN_100b93f0  size=50  callers=1  [todo] ----
 */
void FUN_100b93f0(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = &PTR_ScalarDelete_100f0228;
  if (0xf < (uint)in_ECX[9]) {
    crt::Delete((void *)in_ECX[4]);
  }
  in_ECX[9] = 0xf;
  in_ECX[8] = 0;
  *(undefined1 *)(in_ECX + 4) = 0;
  ExceptionDestruct(in_ECX);
  return;
}

/* ---- 100b9430 FUN_100b9430  size=42  callers=1  [todo] ----
 */
void FUN_100b9430(void)

{
  int in_ECX;
  
  if (*(void **)(in_ECX + 4) != (void *)0x0) {
    crt::Delete(*(void **)(in_ECX + 4));
  }
  *(undefined4 *)(in_ECX + 4) = 0;
  *(undefined4 *)(in_ECX + 8) = 0;
  *(undefined4 *)(in_ECX + 0xc) = 0;
  return;
}

/* ---- 100b9460 FUN_100b9460  size=42  callers=0  [todo] ----
 */
void FUN_100b9460(void)

{
  int in_ECX;
  
  if (*(void **)(in_ECX + 4) != (void *)0x0) {
    crt::Delete(*(void **)(in_ECX + 4));
  }
  *(undefined4 *)(in_ECX + 4) = 0;
  *(undefined4 *)(in_ECX + 8) = 0;
  *(undefined4 *)(in_ECX + 0xc) = 0;
  return;
}

/* ---- 100b9490 FUN_100b9490  size=126  callers=4  [todo] ----
 */
void FUN_100b9490(void)

{
  void *pvVar1;
  int in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e488b;
  local_c = ExceptionList;
  pvVar1 = *(void **)(in_ECX + 0x1c);
  local_4 = 0;
  ExceptionList = &local_c;
  if (pvVar1 != (void *)0x0) {
    ExceptionList = &local_c;
    FUN_100b9490();
    crt::Delete(pvVar1);
  }
  pvVar1 = *(void **)(in_ECX + 0x20);
  if (pvVar1 != (void *)0x0) {
    FUN_100b9490();
    crt::Delete(pvVar1);
  }
  if (*(void **)(in_ECX + 0x28) != (void *)0x0) {
    crt::Delete(*(void **)(in_ECX + 0x28));
  }
  *(undefined4 *)(in_ECX + 0x28) = 0;
  *(undefined4 *)(in_ECX + 0x2c) = 0;
  *(undefined4 *)(in_ECX + 0x30) = 0;
  ExceptionList = local_c;
  return;
}

/* ---- 100b9510 FUN_100b9510  size=105  callers=1  [todo] ----
 */
void FUN_100b9510(void)

{
  undefined1 local_50 [4];
  undefined1 local_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined **local_34 [10];
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e48a8;
  pvStack_c = ExceptionList;
  local_38 = 0xf;
  local_3c = 0;
  local_4c = 0;
  ExceptionList = &pvStack_c;
  std::string::assign("vector<T> too long",0x12);
  local_4 = 0;
  std::logic_error::logic_error(local_50);
  local_34[0] = &PTR_FUN_100f0234;
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_34,&DAT_100fbfbc);
}

/* ---- 100b95f0 FUN_100b95f0  size=558  callers=3  [todo] ----
 */
void FUN_100b95f0(int param_1,uint param_2,undefined4 *param_3)

{
  void *_Memory;
  undefined1 *puVar1;
  uint uVar2;
  int iVar3;
  void *pvVar4;
  undefined4 uVar5;
  int in_ECX;
  int extraout_ECX;
  int iVar6;
  int iVar7;
  undefined4 local_20;
  undefined4 local_1c;
  void *local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_100e48c0;
  local_10 = ExceptionList;
  local_1c = param_3[1];
  local_20 = *param_3;
  iVar3 = *(int *)(in_ECX + 4);
  local_14 = &stack0xffffffd4;
  if (iVar3 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = *(int *)(in_ECX + 0xc) - iVar3 >> 3;
  }
  if (param_2 != 0) {
    if (iVar3 == 0) {
      iVar6 = 0;
    }
    else {
      iVar6 = *(int *)(in_ECX + 8) - iVar3 >> 3;
    }
    ExceptionList = &local_10;
    puVar1 = &stack0xffffffd4;
    if (0x1fffffffU - iVar6 < param_2) {
      ExceptionList = &local_10;
      uVar2 = FUN_100b9510();
      iVar3 = extraout_ECX;
      puVar1 = local_14;
    }
    local_14 = puVar1;
    if (iVar3 == 0) {
      iVar6 = 0;
    }
    else {
      iVar6 = *(int *)(in_ECX + 8) - iVar3 >> 3;
    }
    if (uVar2 < iVar6 + param_2) {
      if (0x1fffffff - (uVar2 >> 1) < uVar2) {
        uVar2 = 0;
      }
      else {
        uVar2 = uVar2 + (uVar2 >> 1);
      }
      if (iVar3 == 0) {
        iVar6 = 0;
      }
      else {
        iVar6 = *(int *)(in_ECX + 8) - iVar3 >> 3;
      }
      if (uVar2 < iVar6 + param_2) {
        if (iVar3 == 0) {
          iVar3 = 0;
        }
        else {
          iVar3 = *(int *)(in_ECX + 8) - iVar3 >> 3;
        }
        uVar2 = iVar3 + param_2;
      }
      pvVar4 = crt::New(uVar2 * 8);
      local_8 = 0;
      local_18 = pvVar4;
      iVar3 = FUN_100b8ea0(*(undefined4 *)(in_ECX + 4),param_1,pvVar4);
      FUN_100b8f10(iVar3,param_2,&local_20);
      FUN_100b8ea0(param_1,*(undefined4 *)(in_ECX + 8),iVar3 + param_2 * 8);
      _Memory = *(void **)(in_ECX + 4);
      if (_Memory == (void *)0x0) {
        iVar3 = 0;
      }
      else {
        iVar3 = *(int *)(in_ECX + 8) - (int)_Memory >> 3;
      }
      if (_Memory != (void *)0x0) {
        crt::Delete(_Memory);
      }
      *(void **)(in_ECX + 0xc) = (void *)(uVar2 * 8 + (int)pvVar4);
      *(void **)(in_ECX + 8) = (void *)((int)pvVar4 + (param_2 + iVar3) * 8);
      *(void **)(in_ECX + 4) = pvVar4;
      ExceptionList = local_10;
      return;
    }
    iVar6 = *(int *)(in_ECX + 8);
    iVar3 = param_2 * 8;
    if ((uint)(iVar6 - param_1 >> 3) < param_2) {
      FUN_100b8ea0(param_1,iVar6,iVar3 + param_1);
      local_8 = 2;
      FUN_100b9340(*(int *)(in_ECX + 8),param_2 - (*(int *)(in_ECX + 8) - param_1 >> 3),&local_20);
      iVar3 = *(int *)(in_ECX + 8) + iVar3;
      *(int *)(in_ECX + 8) = iVar3;
      FUN_100b8990(param_1,iVar3 + param_2 * -8,&local_20);
      ExceptionList = local_10;
      return;
    }
    iVar7 = iVar6 + param_2 * -8;
    uVar5 = FUN_100b8ea0(iVar7,iVar6,iVar6);
    *(undefined4 *)(in_ECX + 8) = uVar5;
    FUN_100b8e40(param_1,iVar7,iVar6);
    FUN_100b8990(param_1,iVar3 + param_1,&local_20);
  }
  ExceptionList = local_10;
  return;
}

/* ---- 100b975e Catch@100b975e  size=12  callers=0  [library] ----
 */
void Catch_100b975e(void)

{
  int unaff_EBP;
  
  crt::Delete(*(void **)(unaff_EBP + -0x14));
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

/* ---- 100b976a Catch@100b976a  size=9  callers=0  [library] ----
 */
void Catch_100b976a(void)

{
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(0,0);
}

/* ---- 100b98c0 FUN_100b98c0  size=97  callers=0  [todo] ----
 */
void FUN_100b98c0(undefined4 param_1)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 4);
  if ((iVar1 != 0) &&
     ((uint)(*(int *)(in_ECX + 8) - iVar1 >> 3) < (uint)(*(int *)(in_ECX + 0xc) - iVar1 >> 3))) {
    iVar1 = *(int *)(in_ECX + 8);
    FUN_100b8f10(iVar1,1,param_1);
    *(int *)(in_ECX + 8) = iVar1 + 8;
    return;
  }
  FUN_100b95f0(*(undefined4 *)(in_ECX + 8),1,param_1);
  return;
}

/* ---- 100b9930 FUN_100b9930  size=709  callers=2  [todo] ----
 */
void FUN_100b9930(undefined4 param_1)

{
  int iVar1;
  float *pfVar2;
  float fVar3;
  float *pfVar4;
  float fVar5;
  int iVar6;
  float fVar7;
  char cVar8;
  void *pvVar9;
  float *in_ECX;
  int iVar10;
  uint local_1c;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e48e6;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  pvVar9 = crt::New(0x34);
  if (pvVar9 == (void *)0x0) {
    pvVar9 = (void *)0x0;
  }
  else {
    *(undefined4 *)((int)pvVar9 + 0x28) = 0;
    *(undefined4 *)((int)pvVar9 + 0x2c) = 0;
    *(undefined4 *)((int)pvVar9 + 0x30) = 0;
    *(undefined4 *)((int)pvVar9 + 0x20) = 0;
    *(undefined4 *)((int)pvVar9 + 0x1c) = 0;
  }
  local_4 = 0xffffffff;
  in_ECX[7] = (float)pvVar9;
  pvVar9 = crt::New(0x34);
  if (pvVar9 == (void *)0x0) {
    pvVar9 = (void *)0x0;
  }
  else {
    *(undefined4 *)((int)pvVar9 + 0x28) = 0;
    *(undefined4 *)((int)pvVar9 + 0x2c) = 0;
    *(undefined4 *)((int)pvVar9 + 0x30) = 0;
    *(undefined4 *)((int)pvVar9 + 0x20) = 0;
    *(undefined4 *)((int)pvVar9 + 0x1c) = 0;
  }
  pfVar2 = (float *)in_ECX[7];
  in_ECX[8] = (float)pvVar9;
  *pfVar2 = *in_ECX;
  pfVar2[1] = in_ECX[1];
  pfVar2[2] = in_ECX[2];
  fVar3 = in_ECX[7];
  pfVar2 = in_ECX + 3;
  local_4 = 0xffffffff;
  *(float *)((int)fVar3 + 0xc) = *pfVar2;
  *(float *)((int)fVar3 + 0x10) = in_ECX[4];
  *(float *)((int)fVar3 + 0x14) = in_ECX[5];
  pfVar4 = (float *)in_ECX[8];
  *pfVar4 = *in_ECX;
  pfVar4[1] = in_ECX[1];
  pfVar4[2] = in_ECX[2];
  fVar3 = in_ECX[8];
  *(float *)((int)fVar3 + 0xc) = *pfVar2;
  *(float *)((int)fVar3 + 0x10) = in_ECX[4];
  *(float *)((int)fVar3 + 0x14) = in_ECX[5];
  fVar3 = *pfVar2 - *in_ECX;
  fVar5 = in_ECX[4] - in_ECX[1];
  fVar7 = in_ECX[5] - in_ECX[2];
  if ((fVar3 <= fVar5) || (fVar3 <= fVar7)) {
    if (fVar5 <= fVar7) {
      *(float *)((int)in_ECX[7] + 0x14) = fVar7 * 0.5 + in_ECX[2];
      *(float *)((int)in_ECX[8] + 8) = fVar7 * 0.5 + in_ECX[2];
    }
    else {
      *(float *)((int)in_ECX[7] + 0x10) = fVar5 * 0.5 + in_ECX[1];
      *(float *)((int)in_ECX[8] + 4) = fVar5 * 0.5 + in_ECX[1];
    }
  }
  else {
    *(float *)((int)in_ECX[7] + 0xc) = fVar3 * 0.5 + *in_ECX;
    *(float *)in_ECX[8] = fVar3 * 0.5 + *in_ECX;
  }
  local_1c = 0;
  do {
    while( true ) {
      fVar3 = in_ECX[10];
      if ((fVar3 == 0.0) || ((uint)((int)in_ECX[0xb] - (int)fVar3 >> 3) <= local_1c)) {
        if ((void *)in_ECX[10] != (void *)0x0) {
          crt::Delete((void *)in_ECX[10]);
        }
        in_ECX[10] = 0.0;
        in_ECX[0xb] = 0.0;
        in_ECX[0xc] = 0.0;
        iVar1 = *(int *)((int)in_ECX[7] + 0x28);
        if ((iVar1 != 0) && (0x50 < (uint)(*(int *)((int)in_ECX[7] + 0x2c) - iVar1 >> 3))) {
          FUN_100b9930(param_1);
        }
        iVar1 = *(int *)((int)in_ECX[8] + 0x28);
        if ((iVar1 != 0) && (0x50 < (uint)(*(int *)((int)in_ECX[8] + 0x2c) - iVar1 >> 3))) {
          FUN_100b9930(param_1);
        }
        ExceptionList = local_c;
        return;
      }
      fVar5 = in_ECX[7];
      iVar1 = (int)fVar3 + local_1c * 8;
      cVar8 = FUN_100b8690(iVar1,fVar5);
      if (cVar8 != '\0') break;
      fVar3 = in_ECX[8];
      iVar6 = *(int *)((int)fVar3 + 0x28);
      iVar10 = (int)fVar3 + 0x24;
      if ((iVar6 != 0) &&
         ((uint)(*(int *)((int)fVar3 + 0x2c) - iVar6 >> 3) <
          (uint)(*(int *)((int)fVar3 + 0x30) - iVar6 >> 3))) goto LAB_100b9b3d;
LAB_100b9b65:
      FUN_100b95f0(*(undefined4 *)(iVar10 + 8),1,iVar1);
      local_1c = local_1c + 1;
    }
    iVar6 = *(int *)((int)fVar5 + 0x28);
    iVar10 = (int)fVar5 + 0x24;
    if ((iVar6 == 0) ||
       ((uint)(*(int *)((int)fVar5 + 0x30) - iVar6 >> 3) <=
        (uint)(*(int *)((int)fVar5 + 0x2c) - iVar6 >> 3))) goto LAB_100b9b65;
LAB_100b9b3d:
    iVar6 = *(int *)(iVar10 + 8);
    FUN_100b8f10(iVar6,1,iVar1,iVar10,param_1);
    *(int *)(iVar10 + 8) = iVar6 + 8;
    local_1c = local_1c + 1;
  } while( true );
}

/* ---- 100b9c00 FUN_100b9c00  size=382  callers=0  [todo] ----
 */
size_t FUN_100b9c00(void)

{
  int iVar1;
  size_t sVar2;
  int iVar3;
  void **ppvVar4;
  void *pvVar5;
  int in_ECX;
  uint uVar6;
  size_t local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  int local_24;
  undefined4 local_20;
  undefined1 local_1c [4];
  int local_18;
  int local_14;
  int local_10;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e48f8;
  local_c = ExceptionList;
  local_18 = 0;
  local_14 = 0;
  local_10 = 0;
  local_20 = 0;
  local_24 = 0;
  uVar6 = 0;
  local_4 = 0;
  ExceptionList = &local_c;
  ppvVar4 = &local_c;
  if (*(int *)(in_ECX + 0x8c) != 0) {
    do {
      iVar3 = local_14;
      iVar1 = *(int *)(in_ECX + 0x88) + uVar6 * 8;
      if ((local_18 == 0) || ((uint)(local_10 - local_18 >> 3) <= (uint)(local_14 - local_18 >> 3)))
      {
        FUN_100b95f0(local_14,1,iVar1);
      }
      else {
        FUN_100b8f10(local_14,1,iVar1,local_1c,local_44);
        local_14 = iVar3 + 8;
      }
      uVar6 = uVar6 + 1;
      ppvVar4 = ExceptionList;
    } while (uVar6 < *(uint *)(in_ECX + 0x8c));
  }
  ExceptionList = ppvVar4;
  local_34 = *(undefined4 *)(in_ECX + 0x2c);
  local_30 = *(undefined4 *)(in_ECX + 0x30);
  local_2c = *(undefined4 *)(in_ECX + 0x34);
  local_40 = *(undefined4 *)(in_ECX + 0x20);
  local_3c = *(undefined4 *)(in_ECX + 0x24);
  local_38 = *(undefined4 *)(in_ECX + 0x28);
  FUN_100b9930(in_ECX);
  local_44 = 0;
  if (local_24 == 0) {
    if ((local_18 != 0) && (local_14 - local_18 >> 3 != 0)) {
      local_44 = 1;
    }
  }
  else {
    FUN_100b8a50(&local_44);
    FUN_100b8a50(&local_44);
  }
  pvVar5 = SampCalloc(local_44,0x1c);
  *(void **)(in_ECX + 0x98) = pvVar5;
  *(undefined4 *)(in_ECX + 0x9c) = 0;
  *(undefined4 *)(in_ECX + 0x8c) = 0;
  FUN_100b9060(in_ECX);
  sVar2 = local_44;
  local_4 = 0xffffffff;
  FUN_100b9490();
  ExceptionList = local_c;
  return sVar2;
}

/* ---- 100b9df0 FUN_100b9df0  size=46  callers=1  [todo] ----
 */
void FUN_100b9df0(void)

{
  undefined4 *in_ECX;
  
  in_ECX[3] = 0;
  in_ECX[5] = 0;
  in_ECX[4] = 0;
  *(undefined1 *)(in_ECX + 6) = 0;
  *(undefined1 *)((int)in_ECX + 0x19) = 0;
  *(undefined1 *)((int)in_ECX + 0x22) = 0;
  *(undefined4 *)((int)in_ECX + 0x1e) = 0;
  *(undefined4 *)((int)in_ECX + 0x1a) = 0;
  *in_ECX = 0;
  in_ECX[1] = 0;
  *(undefined2 *)(in_ECX + 2) = 0xffff;
  *(undefined2 *)((int)in_ECX + 10) = 0x1803;
  return;
}

/* ---- 100b9eb0 FUN_100b9eb0  size=258  callers=4  [todo] ----
 */
undefined4 * FUN_100b9eb0(int *param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined4 *puVar4;
  
  piVar3 = param_1;
  if ((param_1[2] == 0) || ((char)param_1[3] != '\0')) {
    return (undefined4 *)0x0;
  }
  puVar4 = crt::New(0x23);
  if (puVar4 == (undefined4 *)0x0) {
    puVar4 = (undefined4 *)0x0;
  }
  else {
    puVar4[3] = 0;
    puVar4[5] = 0;
    puVar4[4] = 0;
    *(undefined1 *)(puVar4 + 6) = 0;
    *(undefined1 *)((int)puVar4 + 0x19) = 0;
    *(undefined1 *)((int)puVar4 + 0x22) = 0;
    *(undefined4 *)((int)puVar4 + 0x1e) = 0;
    *(undefined4 *)((int)puVar4 + 0x1a) = 0;
    *puVar4 = 0;
    puVar4[1] = 0;
    *(undefined2 *)(puVar4 + 2) = 0xffff;
    *(undefined2 *)((int)puVar4 + 10) = 0x1803;
  }
  param_1 = (int *)0x0;
  MemReader::Read(&param_1,4);
  *puVar4 = param_1;
  param_1 = (int *)0x0;
  MemReader::Read(&param_1,4);
  puVar4[1] = param_1;
  param_1 = (int *)0x0;
  MemReader::Read(&param_1,2);
  *(undefined2 *)(puVar4 + 2) = param_1._0_2_;
  param_1 = (int *)0x0;
  MemReader::Read(&param_1,2);
  *(undefined2 *)((int)puVar4 + 10) = param_1._0_2_;
  iVar1 = *piVar3;
  iVar2 = piVar3[1];
  puVar4[5] = puVar4[1];
  puVar4[3] = iVar2 + iVar1;
  puVar4[4] = 0;
  *(undefined1 *)(puVar4 + 6) = 0;
  *(undefined1 *)((int)puVar4 + 0x19) = 0;
  if ((uint)(puVar4[1] + piVar3[1]) < (uint)piVar3[2]) {
    piVar3[1] = puVar4[1] + piVar3[1];
    return puVar4;
  }
  piVar3[1] = piVar3[2];
  *(undefined1 *)(piVar3 + 3) = 1;
  return puVar4;
}

/* ---- 100b9fc0 FUN_100b9fc0  size=27  callers=1  [todo] ----
 */
undefined4 FUN_100b9fc0(undefined4 param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x34) == 0) {
    *(undefined4 *)(in_ECX + 0x34) = param_1;
    return 1;
  }
  return 0;
}

/* ---- 100b9fe0 FUN_100b9fe0  size=27  callers=1  [todo] ----
 */
undefined4 FUN_100b9fe0(undefined4 param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x38) == 0) {
    *(undefined4 *)(in_ECX + 0x38) = param_1;
    return 1;
  }
  return 0;
}

/* ---- 100ba000 FUN_100ba000  size=27  callers=1  [todo] ----
 */
undefined4 FUN_100ba000(undefined4 param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x3c) == 0) {
    *(undefined4 *)(in_ECX + 0x3c) = param_1;
    return 1;
  }
  return 0;
}

/* ---- 100ba020 FUN_100ba020  size=27  callers=1  [todo] ----
 */
undefined4 FUN_100ba020(undefined4 param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x30) == 0) {
    *(undefined4 *)(in_ECX + 0x30) = param_1;
    return 1;
  }
  return 0;
}

/* ---- 100ba040 FUN_100ba040  size=27  callers=1  [todo] ----
 */
undefined4 FUN_100ba040(undefined4 param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x40) == 0) {
    *(undefined4 *)(in_ECX + 0x40) = param_1;
    return 1;
  }
  return 0;
}

/* ---- 100ba060 FUN_100ba060  size=260  callers=1  [todo] ----
 */
undefined4 FUN_100ba060(int param_1)

{
  undefined4 *_Memory;
  int iVar1;
  int *in_ECX;
  
  _Memory = (undefined4 *)FUN_100b9eb0(param_1 + 0xc);
  do {
    if (_Memory == (undefined4 *)0x0) {
      return 1;
    }
    switch(*_Memory) {
    case 1:
      iVar1 = FUN_100ba020(_Memory);
      goto LAB_100ba096;
    default:
      goto switchD_100ba087_caseD_2;
    case 3:
      iVar1 = FUN_100ba040(_Memory);
LAB_100ba096:
      if (iVar1 == 0) {
switchD_100ba087_caseD_2:
        FUN_1000b830();
        crt::Delete(_Memory);
      }
      break;
    case 0xe:
      iVar1 = FUN_100b9fc0(_Memory);
      if (iVar1 == 0) {
        FUN_1000b830();
        crt::Delete(_Memory);
        if (*in_ECX == 0) {
          *in_ECX = 0xabf0;
        }
        return 0;
      }
      break;
    case 0x14:
      iVar1 = FUN_100ba000(_Memory);
      if (iVar1 == 0) {
        FUN_1000b830();
        crt::Delete(_Memory);
        if (*in_ECX == 0) {
          *in_ECX = 0xabf1;
        }
        return 0;
      }
      break;
    case 0x1a:
      iVar1 = FUN_100b9fe0(_Memory);
      if (iVar1 == 0) {
        FUN_1000b830();
        crt::Delete(_Memory);
        if (*in_ECX == 0) {
          *in_ECX = 0xabef;
        }
        return 0;
      }
    }
    _Memory = (undefined4 *)FUN_100b9eb0(param_1 + 0xc);
  } while( true );
}

/* ---- 100ba1a0 FUN_100ba1a0  size=185  callers=1  [todo] ----
 */
undefined4 FUN_100ba1a0(undefined4 param_1)

{
  int iVar1;
  int *piVar2;
  int *in_ECX;
  
  iVar1 = FUN_100bb210(param_1);
  if (iVar1 == 0) {
    return 0xffffffff;
  }
  *(int *)((int)in_ECX + 0x1f) = in_ECX[4];
  piVar2 = (int *)FUN_100b9eb0(in_ECX + 2);
  in_ECX[0xb] = (int)piVar2;
  if (piVar2 == (int *)0x0) {
    return 1;
  }
  if (*piVar2 == 0x2b) {
    FUN_1000b830();
    crt::Delete(piVar2);
    in_ECX[0xb] = 0;
    iVar1 = FUN_100b9eb0(in_ECX + 2);
    in_ECX[0xb] = iVar1;
  }
  if (*(int *)in_ECX[0xb] == 0x10) {
    iVar1 = FUN_100ba060((int *)in_ECX[0xb]);
    if (iVar1 != 0) {
      iVar1 = in_ECX[0x10];
      if (iVar1 == 0) {
        return 1;
      }
      if (*(int *)(iVar1 + 4) == 0) {
        return 1;
      }
      piVar2 = (int *)FUN_100b9eb0(iVar1 + 0xc);
      if (piVar2 == (int *)0x0) {
        return 1;
      }
      if (*piVar2 != 0x253f2ff) {
        return 1;
      }
      *(undefined1 *)((int)in_ECX + 0x23) = 1;
      return 1;
    }
  }
  else if (*in_ECX == 0) {
    *in_ECX = 44000;
  }
  return 0;
}

/* ---- 100ba2e0 FUN_100ba2e0  size=157  callers=0  [todo] ----
 */
/* WARNING: Removing unreachable block (ram,0x100ba357) */
/* WARNING: Removing unreachable block (ram,0x100ba35f) */

undefined4 FUN_100ba2e0(int param_1,undefined4 param_2)

{
  undefined4 uVar1;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e4918;
  local_c = ExceptionList;
  local_4 = 0;
  ExceptionList = &local_c;
  FUN_100bafd0(param_1,0xc);
  FUN_100bafd0(*(undefined4 *)(param_1 + 0xc),*(undefined4 *)(param_1 + 0x14));
  uVar1 = FUN_100baf40(param_2);
  ExceptionList = local_c;
  return uVar1;
}

/* ---- 100ba380 FUN_100ba380  size=470  callers=0  [todo] ----
 */
undefined4 FUN_100ba380(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  int in_ECX;
  undefined4 local_28;
  void *local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined1 local_18;
  char local_17;
  undefined4 local_16;
  undefined4 local_12;
  undefined1 local_e;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e4938;
  local_c = ExceptionList;
  local_24 = (void *)0x0;
  local_1c = 0;
  local_20 = 0;
  local_18 = 0;
  local_17 = '\0';
  local_e = 0;
  local_12 = 0;
  local_16 = 0;
  local_4 = 0;
  if (*(int *)(in_ECX + 0x2c) == 0) {
    return 0;
  }
  ExceptionList = &local_c;
  *(int *)(*(int *)(in_ECX + 0x2c) + 4) =
       *(int *)(*(int *)(in_ECX + 0x38) + 4) + *(int *)(*(int *)(in_ECX + 0x40) + 4) +
       *(int *)(*(int *)(in_ECX + 0x34) + 4) + *(int *)(*(int *)(in_ECX + 0x30) + 4) + 0x3c +
       *(int *)(*(int *)(in_ECX + 0x3c) + 4);
  FUN_100bafd0(*(undefined4 *)(in_ECX + 0x2c),0xc);
  *(undefined4 *)(*(int *)(in_ECX + 0x30) + 4) = 0xc;
  FUN_100bafd0(*(undefined4 *)(in_ECX + 0x30),0xc);
  iVar1 = *(int *)(in_ECX + 0x30);
  *(undefined4 *)(iVar1 + 0x10) = 0;
  *(undefined1 *)(iVar1 + 0x18) = 0;
  local_28 = 0;
  MemReader::Read(&local_28,4);
  FUN_100bafd0(&local_28,4);
  local_28 = 0;
  FUN_100bafd0(&local_28,4);
  local_28 = 0;
  FUN_100bafd0(&local_28,4);
  FUN_100bafd0(*(undefined4 *)(in_ECX + 0x34),0xc);
  FUN_100bafd0(*(undefined4 *)(*(int *)(in_ECX + 0x34) + 0xc),
               *(undefined4 *)(*(int *)(in_ECX + 0x34) + 0x14));
  FUN_100bafd0(*(undefined4 *)(in_ECX + 0x38),0xc);
  FUN_100bafd0(*(undefined4 *)(*(int *)(in_ECX + 0x38) + 0xc),
               *(undefined4 *)(*(int *)(in_ECX + 0x38) + 0x14));
  FUN_100bafd0(*(undefined4 *)(in_ECX + 0x3c),0xc);
  FUN_100bafd0(*(undefined4 *)(*(int *)(in_ECX + 0x3c) + 0xc),
               *(undefined4 *)(*(int *)(in_ECX + 0x3c) + 0x14));
  FUN_100bafd0(*(undefined4 *)(in_ECX + 0x40),0xc);
  FUN_100bafd0(*(undefined4 *)(*(int *)(in_ECX + 0x40) + 0xc),
               *(undefined4 *)(*(int *)(in_ECX + 0x40) + 0x14));
  uVar2 = FUN_100baf40(param_1);
  if ((local_17 != '\0') && (local_24 != (void *)0x0)) {
    crt::free(local_24);
  }
  ExceptionList = local_c;
  return uVar2;
}

/* ---- 100ba560 FUN_100ba560  size=280  callers=0  [todo] ----
 */
undefined4 FUN_100ba560(undefined4 param_1)

{
  undefined4 uVar1;
  int in_ECX;
  undefined1 local_2c [4];
  undefined4 local_28;
  void *local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined1 local_18;
  char local_17;
  undefined4 local_16;
  undefined4 local_12;
  undefined1 local_e;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e4958;
  local_c = ExceptionList;
  local_24 = (void *)0x0;
  local_1c = 0;
  local_20 = 0;
  local_18 = 0;
  local_17 = '\0';
  local_e = 0;
  local_12 = 0;
  local_16 = 0;
  local_4 = 0;
  if (*(int *)(in_ECX + 0x2c) == 0) {
    return 0;
  }
  local_28 = 0x504d4153;
  ExceptionList = &local_c;
  FUN_100bafd0(&local_28,4);
  local_2c[0] = 1;
  FUN_100bafd0(local_2c,1);
  local_28 = *(undefined4 *)(*(int *)(in_ECX + 0x2c) + 0x14);
  FUN_100bafd0(&local_28,4);
  FUN_100bb0d0();
  local_28 = *(undefined4 *)(*(int *)(in_ECX + 0x2c) + 0x14);
  FUN_100bafd0(&local_28,4);
  FUN_100bafd0(*(undefined4 *)(*(int *)(in_ECX + 0x2c) + 0xc),
               *(undefined4 *)(*(int *)(in_ECX + 0x2c) + 0x14));
  uVar1 = FUN_100baf40(param_1);
  if ((local_17 != '\0') && (local_24 != (void *)0x0)) {
    crt::free(local_24);
  }
  ExceptionList = local_c;
  return uVar1;
}

/* ---- 100ba680 FUN_100ba680  size=79  callers=2  [todo] ----
 */
undefined4 FUN_100ba680(int param_1,int param_2)

{
  if ((param_1 != 0) && (param_2 != 0)) {
    FUN_100bafd0(param_2,0xc);
    FUN_100bafd0(*(undefined4 *)(param_2 + 0xc),*(undefined4 *)(param_2 + 0x14));
    *(int *)(param_1 + 4) = *(int *)(param_1 + 4) + *(int *)(param_2 + 0x14) + 0xc;
    return 1;
  }
  return 0;
}

/* ---- 100ba6d0 FUN_100ba6d0  size=271  callers=0  [todo] ----
 */
undefined4 FUN_100ba6d0(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  int in_ECX;
  undefined4 local_30;
  undefined4 local_2c;
  undefined2 local_28;
  undefined2 local_26;
  void *local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined1 local_18;
  char local_17;
  undefined4 local_16;
  undefined4 local_12;
  undefined1 local_e;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e4978;
  local_c = ExceptionList;
  local_24 = (void *)0x0;
  local_1c = 0;
  local_20 = 0;
  local_18 = 0;
  local_17 = '\0';
  local_e = 0;
  local_12 = 0;
  local_16 = 0;
  local_30 = 0;
  local_2c = 0;
  local_28 = 0xffff;
  local_26 = 0x1803;
  local_4 = 0;
  if ((*(int *)(in_ECX + 0x2c) != 0) && (*(int *)(in_ECX + 0x40) != 0)) {
    ExceptionList = &local_c;
    iVar1 = FUN_100bb210(param_1);
    if (iVar1 == 0) {
      if ((local_17 != '\0') && (local_24 != (void *)0x0)) {
        crt::free(local_24);
      }
      ExceptionList = local_c;
      return 0xfffffffe;
    }
    local_2c = local_1c;
    local_30 = 0x253f2ff;
    uVar2 = FUN_100ba680(*(undefined4 *)(in_ECX + 0x40),&local_30);
    if ((local_17 != '\0') && (local_24 != (void *)0x0)) {
      crt::free(local_24);
    }
    ExceptionList = local_c;
    return uVar2;
  }
  return 0xffffffff;
}

/* ---- 100ba7e0 FUN_100ba7e0  size=129  callers=1  [todo] ----
 */
undefined4 FUN_100ba7e0(int param_1)

{
  char cVar1;
  uint uVar2;
  int local_c;
  uint local_8;
  
  cVar1 = *(char *)(param_1 + 0x18);
  while( true ) {
    if (cVar1 != '\0') {
      return 1;
    }
    MemReader::Read(&local_c,0xc);
    if (((local_c != 0x11e) && (local_c == 0x253f2fe)) && (0x17 < local_8)) break;
    uVar2 = *(int *)(param_1 + 0x10) + local_8;
    if (uVar2 < *(uint *)(param_1 + 0x14)) {
      *(uint *)(param_1 + 0x10) = uVar2;
    }
    else {
      *(uint *)(param_1 + 0x10) = *(uint *)(param_1 + 0x14);
      *(undefined1 *)(param_1 + 0x18) = 1;
    }
    cVar1 = *(char *)(param_1 + 0x18);
  }
  return 0;
}

/* ---- 100ba870 FUN_100ba870  size=299  callers=1  [todo] ----
 */
undefined4 FUN_100ba870(void)

{
  uint uVar1;
  void *pvVar2;
  int *_Memory;
  int iVar3;
  int *in_ECX;
  uint local_10;
  int local_c [3];
  
  iVar3 = in_ECX[0xd];
  if (iVar3 != 0) {
    *(undefined4 *)(iVar3 + 0x10) = 0;
    *(undefined1 *)(iVar3 + 0x18) = 0;
    MemReader::Read(local_c,0xc);
    if (local_c[0] == 1) {
      local_10 = 0;
      MemReader::Read(&local_10,4);
      uVar1 = local_10;
      if (0xff < local_10) {
        if (*in_ECX == 0) {
          *in_ECX = 0xabec;
        }
        in_ECX[1] = local_10;
        return 0;
      }
      pvVar2 = SampCalloc(local_10,0x38);
      in_ECX[0x12] = (int)pvVar2;
      MemReader::Read(pvVar2,uVar1 * 0x38);
      _Memory = (int *)FUN_100b9eb0(in_ECX[0xd] + 0xc);
      while( true ) {
        if (_Memory == (int *)0x0) {
          return 1;
        }
        if (((*_Memory == 3) && (_Memory[1] != 0)) && (iVar3 = FUN_100ba7e0(_Memory), iVar3 == 0))
        break;
        FUN_1000b830();
        crt::Delete(_Memory);
        _Memory = (int *)FUN_100b9eb0(in_ECX[0xd] + 0xc);
      }
      FUN_1000b830();
      crt::Delete(_Memory);
      if (*in_ECX == 0) {
        *in_ECX = 0xabee;
      }
      return 0;
    }
    if (*in_ECX == 0) {
      *in_ECX = 0xabe7;
    }
    in_ECX[1] = 1;
  }
  return 0;
}

/* ---- 100baa00 FUN_100baa00  size=350  callers=0  [todo] ----
 */
undefined4 FUN_100baa00(void)

{
  char *pcVar1;
  void *_Memory;
  void *pvVar2;
  int in_ECX;
  undefined4 *_Memory_00;
  undefined4 *local_8;
  undefined4 local_4;
  
  _Memory_00 = (undefined4 *)0x0;
  if (*(int *)(in_ECX + 0x28) == 0) {
    return 0;
  }
  if (*(int *)(in_ECX + 0x28) != 0) {
    pcVar1 = (char *)**(undefined4 **)(in_ECX + 0x24);
    if ((pcVar1 != (char *)0x0) && ((*pcVar1 != '\0' || (pcVar1[1] != '\0')))) {
      pvVar2 = crt::New(0x23);
      if (pvVar2 == (void *)0x0) {
        local_8 = (undefined4 *)0x0;
      }
      else {
        local_8 = (undefined4 *)FUN_100b9df0();
      }
      pvVar2 = crt::New(0x23);
      if (pvVar2 != (void *)0x0) {
        _Memory_00 = (undefined4 *)FUN_100b9df0();
      }
      *local_8 = 0x1a;
      *_Memory_00 = 1;
      local_4 = 1;
      FUN_100bafd0(&local_4,4);
      _Memory_00[1] = _Memory_00[5];
      pvVar2 = (void *)FUN_100bbdf0();
      FUN_100ba680(local_8,_Memory_00);
      FUN_100ba680(local_8,pvVar2);
      if ((*(char *)((int)_Memory_00 + 0x19) != '\0') &&
         (_Memory = (void *)_Memory_00[3], _Memory != (void *)0x0)) {
        crt::free(_Memory);
        _Memory_00[3] = 0;
      }
      crt::Delete(_Memory_00);
      if (pvVar2 != (void *)0x0) {
        if ((*(char *)((int)pvVar2 + 0x19) != '\0') &&
           (*(void **)((int)pvVar2 + 0xc) != (void *)0x0)) {
          crt::free(*(void **)((int)pvVar2 + 0xc));
          *(undefined4 *)((int)pvVar2 + 0xc) = 0;
        }
        crt::Delete(pvVar2);
      }
      pvVar2 = *(void **)(in_ECX + 0x38);
      if (pvVar2 != (void *)0x0) {
        if ((*(char *)((int)pvVar2 + 0x19) != '\0') &&
           (*(void **)((int)pvVar2 + 0xc) != (void *)0x0)) {
          crt::free(*(void **)((int)pvVar2 + 0xc));
          *(undefined4 *)((int)pvVar2 + 0xc) = 0;
        }
        crt::Delete(pvVar2);
        *(undefined4 *)(in_ECX + 0x38) = 0;
      }
      *(undefined4 **)(in_ECX + 0x38) = local_8;
      return 1;
    }
  }
  return 0;
}

/* ---- 100bab60 FUN_100bab60  size=85  callers=1  [todo] ----
 */
int FUN_100bab60(int param_1)

{
  int iVar1;
  char cVar2;
  int iVar3;
  int *in_ECX;
  int *piVar4;
  
  iVar1 = in_ECX[1];
  iVar3 = 0;
  if (iVar1 != 0) {
    piVar4 = (int *)*in_ECX;
    do {
      if (*piVar4 == 0) {
        if (-1 < iVar3) {
          ((int *)*in_ECX)[iVar3] = param_1;
          return iVar3;
        }
        break;
      }
      iVar3 = iVar3 + 1;
      piVar4 = piVar4 + 1;
    } while (iVar3 != iVar1);
  }
  cVar2 = FUN_1000c780(iVar1 + 1);
  if (cVar2 == '\0') {
    return -1;
  }
  *(int *)(*in_ECX + iVar1 * 4) = param_1;
  return iVar1;
}

/* ---- 100babc0 FUN_100babc0  size=128  callers=1  [todo] ----
 */
void FUN_100babc0(void)

{
  undefined1 *in_ECX;
  int iVar1;
  undefined4 *puVar2;
  
  *(undefined4 *)(in_ECX + 0x58) = 0;
  *(undefined4 *)(in_ECX + 0x5c) = 0;
  *(undefined4 *)(in_ECX + 0x6d) = 0;
  *(undefined4 *)(in_ECX + 0x71) = 0;
  *(undefined4 *)(in_ECX + 2) = 0;
  *(undefined4 *)(in_ECX + 6) = 0;
  *(undefined2 *)(in_ECX + 10) = 0;
  *(undefined2 *)(in_ECX + 0xc) = 0;
  *(undefined4 *)(in_ECX + 0xe) = 0;
  *(undefined4 *)(in_ECX + 0x12) = 0;
  *(undefined4 *)(in_ECX + 0x16) = 0;
  in_ECX[0x1a] = 0;
  *(undefined4 *)(in_ECX + 0x1c) = 0;
  in_ECX[0x1b] = 0;
  *(undefined4 *)(in_ECX + 0x20) = 0;
  *(undefined4 *)(in_ECX + 0x24) = 0;
  *(undefined4 *)(in_ECX + 0x28) = 0;
  *(undefined4 *)(in_ECX + 0x2c) = 0;
  *(undefined4 *)(in_ECX + 0x30) = 0;
  *(undefined4 *)(in_ECX + 0x34) = 0;
  *(undefined4 *)(in_ECX + 0x38) = 0;
  *(undefined4 *)(in_ECX + 0x3c) = 0;
  *(undefined4 *)(in_ECX + 0x40) = 0;
  *(undefined4 *)(in_ECX + 0x44) = 0;
  *(undefined4 *)(in_ECX + 0x48) = 0;
  *(undefined4 *)(in_ECX + 0x54) = 0;
  in_ECX[0x60] = 0;
  *(undefined4 *)(in_ECX + 0x61) = 0;
  *(undefined4 *)(in_ECX + 0x65) = 0;
  *(undefined4 *)(in_ECX + 0x69) = 0;
  *in_ECX = 0;
  in_ECX[1] = 0;
  puVar2 = (undefined4 *)(in_ECX + 0x75);
  for (iVar1 = 0xb; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined4 *)(in_ECX + 0x4c) = 0;
  *(undefined4 *)(in_ECX + 0x50) = 0;
  return;
}

/* ---- 100bac40 FUN_100bac40  size=379  callers=1  [todo] ----
 * strings: '[geometry:info] Geometry list contains %u geometries\n'; '[geometry:error] Only a clump with 1 geometry is supported\n'; '[info] Read geometry failed error = %u\n'
 */
undefined4 FUN_100bac40(void)

{
  int iVar1;
  char cVar2;
  int *_Memory;
  void *pvVar3;
  int *in_ECX;
  void *_Memory_00;
  int local_10;
  int local_c;
  int local_8;
  
  iVar1 = in_ECX[0xe];
  _Memory_00 = (void *)0x0;
  if (iVar1 != 0) {
    *(undefined4 *)(iVar1 + 0x10) = 0;
    *(undefined1 *)(iVar1 + 0x18) = 0;
    MemReader::Read(&local_c,0xc);
    if ((local_c == 1) && (local_8 == 4)) {
      local_10 = 0;
      MemReader::Read(&local_10,4);
      iVar1 = local_10;
      _printf("[geometry:info] Geometry list contains %u geometries\n",local_10);
      if (iVar1 != 1) {
        _printf("[geometry:error] Only a clump with 1 geometry is supported\n");
        if (*in_ECX == 0) {
          *in_ECX = 0xabe6;
        }
        return 0;
      }
      _Memory = (int *)FUN_100b9eb0(in_ECX[0xe] + 0xc);
      if (_Memory != (int *)0x0) {
        if (*_Memory == 0xf) {
          MemReader::Read(&local_c,0xc);
          if (local_c == 1) {
            pvVar3 = crt::New(0xa1);
            if (pvVar3 != (void *)0x0) {
              _Memory_00 = (void *)FUN_100babc0();
            }
            cVar2 = FUN_100bc8b0(_Memory + 3,*(undefined2 *)((int)_Memory + 10));
            if (cVar2 == '\0') {
              _printf("[info] Read geometry failed error = %u\n",
                      *(undefined4 *)((int)_Memory_00 + 2));
              if (*in_ECX == 0) {
                *in_ECX = *(int *)((int)_Memory_00 + 2);
              }
              in_ECX[1] = *(int *)((int)_Memory_00 + 6);
              FUN_1000d870();
              crt::Delete(_Memory_00);
              return 0;
            }
            FUN_100bab60(_Memory_00);
          }
        }
        if ((*(char *)((int)_Memory + 0x19) != '\0') && ((void *)_Memory[3] != (void *)0x0)) {
          crt::free((void *)_Memory[3]);
          _Memory[3] = 0;
        }
        crt::Delete(_Memory);
      }
      return 1;
    }
    if (*in_ECX == 0) {
      *in_ECX = 0xabe7;
    }
  }
  return 0;
}

/* ---- 100badc0 FUN_100badc0  size=29  callers=1  [todo] ----
 */
float10 FUN_100badc0(float *param_1,float *param_2)

{
  return (float10)*param_1 * (float10)*param_2 +
         (float10)param_1[1] * (float10)param_2[1] + (float10)param_1[2] * (float10)param_2[2];
}

/* ---- 100bade0 FUN_100bade0  size=59  callers=1  [todo] ----
 */
void FUN_100bade0(float *param_1,float *param_2,float *param_3)

{
  *param_1 = param_3[2] * param_2[1] - param_3[1] * param_2[2];
  param_1[1] = *param_3 * param_2[2] - param_3[2] * *param_2;
  param_1[2] = param_3[1] * *param_2 - *param_3 * param_2[1];
  return;
}

/* ---- 100bae20 FUN_100bae20  size=37  callers=1  [todo] ----
 */
void FUN_100bae20(float *param_1,float *param_2,float *param_3)

{
  *param_1 = *param_2 - *param_3;
  param_1[1] = param_2[1] - param_3[1];
  param_1[2] = param_2[2] - param_3[2];
  return;
}

/* ---- 100bae50 FUN_100bae50  size=37  callers=1  [todo] ----
 */
void FUN_100bae50(float *param_1,float *param_2,float *param_3)

{
  *param_1 = *param_2 + *param_3;
  param_1[1] = param_2[1] + param_3[1];
  param_1[2] = param_2[2] + param_3[2];
  return;
}

/* ---- 100bae80 FUN_100bae80  size=37  callers=1  [todo] ----
 */
float10 FUN_100bae80(float *param_1)

{
  return SQRT((float10)param_1[2] * (float10)param_1[2] +
              (float10)param_1[1] * (float10)param_1[1] + (float10)*param_1 * (float10)*param_1);
}

/* ---- 100baeb0 FUN_100baeb0  size=44  callers=1  [todo] ----
 */
void FUN_100baeb0(float *param_1,undefined4 param_2)

{
  float *extraout_ECX;
  float10 fVar1;
  
  fVar1 = (float10)FUN_100bae80(param_2);
  fVar1 = (float10)1.0 / fVar1;
  *param_1 = (float)(fVar1 * (float10)*extraout_ECX);
  param_1[1] = (float)(fVar1 * (float10)extraout_ECX[1]);
  param_1[2] = (float)(fVar1 * (float10)extraout_ECX[2]);
  return;
}

/* ---- 100baee0 FUN_100baee0  size=87  callers=1  [todo] ----
 */
int FUN_100baee0(FILE *param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int *in_ECX;
  uint uVar4;
  
  uVar4 = in_ECX[2];
  iVar1 = *in_ECX;
  uVar2 = 0;
  if (uVar4 != 0) {
    do {
      uVar3 = uVar2 + 0x400;
      if (uVar3 < uVar4) {
        crt::fwrite((void *)(uVar2 + iVar1),1,0x400,param_1);
      }
      else {
        crt::fwrite((void *)(uVar2 + iVar1),1,uVar4 - uVar2,param_1);
        uVar3 = in_ECX[2];
      }
      uVar4 = in_ECX[2];
      uVar2 = uVar3;
    } while (uVar3 < uVar4);
  }
  return in_ECX[2];
}

/* ---- 100baf40 FUN_100baf40  size=58  callers=4  [todo] ----
 */
undefined4 FUN_100baf40(undefined4 param_1)

{
  FILE *_File;
  int in_ECX;
  
  _File = (FILE *)crt::fopen(param_1,&DAT_100e5d34);
  if (_File == (FILE *)0x0) {
    return 0;
  }
  FUN_100baee0(_File);
  crt::fclose(_File);
  return *(undefined4 *)(in_ECX + 8);
}

/* ---- 100baf90 FUN_100baf90  size=57  callers=1  [todo] ----
 */
undefined4 FUN_100baf90(void)

{
  undefined4 *puVar1;
  undefined4 *in_ECX;
  uint uVar2;
  uint uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  
  puVar1 = crt::malloc(in_ECX[2]);
  if (puVar1 == (undefined4 *)0x0) {
    return 0;
  }
  uVar3 = in_ECX[2];
  puVar4 = (undefined4 *)*in_ECX;
  puVar5 = puVar1;
  for (uVar2 = uVar3 >> 2; uVar2 != 0; uVar2 = uVar2 - 1) {
    *puVar5 = *puVar4;
    puVar4 = puVar4 + 1;
    puVar5 = puVar5 + 1;
  }
  for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
    *(undefined1 *)puVar5 = *(undefined1 *)puVar4;
    puVar4 = (undefined4 *)((int)puVar4 + 1);
    puVar5 = (undefined4 *)((int)puVar5 + 1);
  }
  *in_ECX = puVar1;
  *(undefined1 *)((int)in_ECX + 0xd) = 1;
  return 1;
}

/* ---- 100bafd0 FUN_100bafd0  size=116  callers=11  [todo] ----
 */
uint FUN_100bafd0(undefined4 *param_1,uint param_2)

{
  void *pvVar1;
  int *in_ECX;
  uint uVar2;
  int iVar3;
  undefined4 *puVar4;
  
  if ((uint)in_ECX[2] < in_ECX[1] + param_2) {
    if (*(char *)((int)in_ECX + 0xd) == '\0') {
      FUN_100baf90();
    }
    iVar3 = (param_2 - in_ECX[2]) + in_ECX[1];
    pvVar1 = crt::Realloc((void *)*in_ECX,in_ECX[2] + iVar3);
    *in_ECX = (int)pvVar1;
    in_ECX[2] = in_ECX[2] + iVar3;
  }
  puVar4 = (undefined4 *)(*in_ECX + in_ECX[1]);
  for (uVar2 = param_2 >> 2; uVar2 != 0; uVar2 = uVar2 - 1) {
    *puVar4 = *param_1;
    param_1 = param_1 + 1;
    puVar4 = puVar4 + 1;
  }
  for (uVar2 = param_2 & 3; uVar2 != 0; uVar2 = uVar2 - 1) {
    *(undefined1 *)puVar4 = *(undefined1 *)param_1;
    param_1 = (undefined4 *)((int)param_1 + 1);
    puVar4 = (undefined4 *)((int)puVar4 + 1);
  }
  in_ECX[1] = in_ECX[1] + param_2;
  return param_2;
}

/* ---- 100bb050 MemReader::Read  size=126  callers=20  [todo] ----
 */
/* samp-re wrapper */

uint MemReader::Read(undefined4 *param_1,uint param_2)

{
  int iVar1;
  int *in_ECX;
  uint uVar2;
  undefined4 *puVar3;
  
  puVar3 = param_1;
  for (uVar2 = param_2 >> 2; uVar2 != 0; uVar2 = uVar2 - 1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  for (uVar2 = param_2 & 3; uVar2 != 0; uVar2 = uVar2 - 1) {
    *(undefined1 *)puVar3 = 0;
    puVar3 = (undefined4 *)((int)puVar3 + 1);
  }
  iVar1 = in_ECX[1];
  if ((uint)in_ECX[2] < iVar1 + param_2) {
    param_2 = in_ECX[2] - iVar1;
  }
  if (param_2 == 0) {
    return 0;
  }
  puVar3 = (undefined4 *)(*in_ECX + iVar1);
  for (uVar2 = param_2 >> 2; uVar2 != 0; uVar2 = uVar2 - 1) {
    *param_1 = *puVar3;
    puVar3 = puVar3 + 1;
    param_1 = param_1 + 1;
  }
  for (uVar2 = param_2 & 3; uVar2 != 0; uVar2 = uVar2 - 1) {
    *(undefined1 *)param_1 = *(undefined1 *)puVar3;
    puVar3 = (undefined4 *)((int)puVar3 + 1);
    param_1 = (undefined4 *)((int)param_1 + 1);
  }
  if (in_ECX[1] + param_2 < (uint)in_ECX[2]) {
    in_ECX[1] = in_ECX[1] + param_2;
    return param_2;
  }
  in_ECX[1] = in_ECX[2];
  *(undefined1 *)(in_ECX + 3) = 1;
  return param_2;
}

/* ---- 100bb0d0 FUN_100bb0d0  size=171  callers=1  [todo] ----
 */
int FUN_100bb0d0(void)

{
  size_t *psVar1;
  size_t _Size;
  void *pvVar2;
  int iVar3;
  undefined4 *in_ECX;
  undefined4 local_c;
  undefined1 local_8 [8];
  
  _Size = in_ECX[2];
  psVar1 = (size_t *)((int)in_ECX + 0x12);
  local_c = 5;
  *psVar1 = _Size;
  if (*(char *)((int)in_ECX + 0x16) != '\0') {
    return -1;
  }
  pvVar2 = crt::malloc(_Size);
  *(void **)((int)in_ECX + 0xe) = pvVar2;
  iVar3 = FUN_100c41f0(pvVar2,psVar1,*in_ECX,_Size,local_8,&local_c,1,0x10000,3,0,2,0x20,1);
  if (iVar3 == 0) {
    if (*(char *)((int)in_ECX + 0xd) != '\0') {
      crt::free((void *)*in_ECX);
    }
    *in_ECX = *(undefined4 *)((int)in_ECX + 0xe);
    *(undefined1 *)((int)in_ECX + 0xd) = 1;
    in_ECX[2] = *psVar1;
    *(undefined1 *)((int)in_ECX + 0x16) = 1;
    return 0;
  }
  crt::free(*(void **)((int)in_ECX + 0xe));
  *(undefined1 *)((int)in_ECX + 0x16) = 0;
  return iVar3;
}

/* ---- 100bb180 FUN_100bb180  size=137  callers=0  [todo] ----
 */
int FUN_100bb180(size_t param_1)

{
  void *pvVar1;
  int iVar2;
  undefined4 *in_ECX;
  
  if (*(char *)((int)in_ECX + 0x16) == '\0') {
    return -1;
  }
  pvVar1 = crt::malloc(param_1);
  *(void **)((int)in_ECX + 0xe) = pvVar1;
  iVar2 = FUN_100c4280(pvVar1,&param_1,*in_ECX,in_ECX + 2,&DAT_10117460,5);
  if (iVar2 == 0) {
    if (*(char *)((int)in_ECX + 0xd) != '\0') {
      crt::free((void *)*in_ECX);
    }
    in_ECX[2] = param_1;
    *(undefined1 *)((int)in_ECX + 0xd) = 1;
    *in_ECX = *(undefined4 *)((int)in_ECX + 0xe);
    *(undefined1 *)((int)in_ECX + 0x16) = 0;
    return 0;
  }
  crt::free(*(void **)((int)in_ECX + 0xe));
  *(undefined1 *)((int)in_ECX + 0x16) = 1;
  return iVar2;
}

/* ---- 100bb210 FUN_100bb210  size=187  callers=3  [todo] ----
 */
undefined4 FUN_100bb210(undefined4 param_1)

{
  byte bVar1;
  FILE *_File;
  void *pvVar2;
  size_t sVar3;
  undefined4 *in_ECX;
  undefined1 local_800 [2048];
  
  in_ECX[1] = 0;
  if ((*(char *)((int)in_ECX + 0xd) != '\0') && ((void *)*in_ECX != (void *)0x0)) {
    crt::free((void *)*in_ECX);
    *in_ECX = 0;
  }
  _File = (FILE *)crt::fopen(param_1,&DAT_100e6d8c);
  if (_File != (FILE *)0x0) {
    *(undefined1 *)((int)in_ECX + 0xd) = 1;
    pvVar2 = crt::malloc(1);
    *in_ECX = pvVar2;
    in_ECX[2] = 1;
    bVar1 = (byte)_File->_flag;
    while ((bVar1 & 0x10) == 0) {
      sVar3 = crt::fread(local_800,1,0x800,_File);
      FUN_100bafd0(local_800,sVar3);
      bVar1 = (byte)_File->_flag;
    }
    crt::fclose(_File);
    in_ECX[1] = 0;
    *(undefined1 *)(in_ECX + 3) = 0;
    return in_ECX[2];
  }
  return 0;
}

/* ---- 100bb2f0 FUN_100bb2f0  size=26  callers=1  [todo] ----
 */
undefined4 FUN_100bb2f0(void)

{
  undefined4 local_4;
  
  local_4 = 0;
  MemReader::Read(&local_4,4);
  return local_4;
}

/* ---- 100bb390 FUN_100bb390  size=241  callers=1  [todo] ----
 */
void FUN_100bb390(undefined1 *param_1,undefined1 *param_2,undefined4 param_3,float *param_4)

{
  undefined1 uVar1;
  float10 fVar2;
  
  if (((*param_4 == 0.0) && (param_4[1] == 0.0)) && (param_4[2] == 0.0)) {
    *param_1 = *param_2;
    param_1[1] = param_2[1];
    param_1[2] = param_2[2];
    return;
  }
  fVar2 = (float10)FUN_100badc0(param_3,param_4);
  if ((float10)0.0 < fVar2) {
    FUN_100badc0(param_3,param_4);
  }
  uVar1 = FUN_100c7c84();
  *param_1 = uVar1;
  uVar1 = FUN_100c7c84();
  param_1[1] = uVar1;
  uVar1 = FUN_100c7c84();
  param_1[2] = uVar1;
  return;
}

/* ---- 100bb490 FUN_100bb490  size=254  callers=1  [todo] ----
 */
void FUN_100bb490(void)

{
  ushort *puVar1;
  ushort uVar2;
  int iVar3;
  int in_ECX;
  int iVar4;
  int iVar5;
  undefined1 local_24 [12];
  undefined1 local_18 [12];
  undefined1 local_c [12];
  
  iVar5 = 0;
  if (*(int *)(in_ECX + 0xe) != 0) {
    do {
      iVar3 = *(int *)(in_ECX + 0x44);
      puVar1 = (ushort *)(*(int *)(in_ECX + 0x28) + iVar5 * 8);
      iVar4 = iVar3 + (uint)*(ushort *)(*(int *)(in_ECX + 0x28) + 2 + iVar5 * 8) * 0xc;
      uVar2 = puVar1[3];
      FUN_100bae20(local_c,iVar3 + (uint)*puVar1 * 0xc,iVar4);
      FUN_100bae20(local_18,iVar3 + (uint)uVar2 * 0xc,iVar4);
      FUN_100bade0(local_24,local_c,local_18);
      iVar4 = *(int *)(in_ECX + 0x48) + (uint)*(ushort *)(*(int *)(in_ECX + 0x28) + iVar5 * 8) * 0xc
      ;
      FUN_100bae50(iVar4,iVar4,local_24);
      iVar4 = *(int *)(in_ECX + 0x48) +
              (uint)*(ushort *)(*(int *)(in_ECX + 0x28) + 2 + iVar5 * 8) * 0xc;
      FUN_100bae50(iVar4,iVar4,local_24);
      iVar4 = *(int *)(in_ECX + 0x48) +
              (uint)*(ushort *)(*(int *)(in_ECX + 0x28) + 6 + iVar5 * 8) * 0xc;
      FUN_100bae50(iVar4,iVar4,local_24);
      iVar5 = iVar5 + 1;
    } while (iVar5 != *(int *)(in_ECX + 0xe));
  }
  iVar5 = 0;
  if (*(int *)(in_ECX + 0x12) != 0) {
    iVar4 = 0;
    do {
      iVar3 = iVar4 + *(int *)(in_ECX + 0x48);
      FUN_100baeb0(iVar3,iVar3);
      iVar5 = iVar5 + 1;
      iVar4 = iVar4 + 0xc;
    } while (iVar5 != *(int *)(in_ECX + 0x12));
  }
  return;
}

/* ---- 100bb5a0 FUN_100bb5a0  size=74  callers=0  [todo] ----
 */
undefined4 FUN_100bb5a0(void)

{
  void *pvVar1;
  int in_ECX;
  
  if ((((*(ushort *)(in_ECX + 10) & 0x10) == 0) && (*(int *)(in_ECX + 0x40) == 0)) &&
     (*(int *)(in_ECX + 0x48) == 0)) {
    *(ushort *)(in_ECX + 10) = *(ushort *)(in_ECX + 10) | 0x10;
    *(undefined4 *)(in_ECX + 0x40) = 1;
    pvVar1 = SampCalloc(*(size_t *)(in_ECX + 0x12),0xc);
    *(void **)(in_ECX + 0x48) = pvVar1;
    FUN_100bb490();
    return 1;
  }
  return 0;
}

/* ---- 100bb5f0 FUN_100bb5f0  size=436  callers=0  [todo] ----
 */
undefined4
FUN_100bb5f0(undefined1 *param_1,undefined1 *param_2,int param_3,int param_4,undefined4 param_5,
            undefined4 param_6)

{
  int iVar1;
  void *pvVar2;
  int iVar3;
  undefined1 *in_ECX;
  int iVar4;
  int iVar5;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  iVar4 = 0;
  *in_ECX = 1;
  *(ushort *)(in_ECX + 10) = *(ushort *)(in_ECX + 10) & 0xffdf | 8;
  if (*(void **)(in_ECX + 0x1c) != (void *)0x0) {
    crt::free(*(void **)(in_ECX + 0x1c));
    *(undefined4 *)(in_ECX + 0x1c) = 0;
  }
  if (*(void **)(in_ECX + 0x20) != (void *)0x0) {
    crt::free(*(void **)(in_ECX + 0x20));
    *(undefined4 *)(in_ECX + 0x20) = 0;
  }
  in_ECX[0x1a] = 1;
  in_ECX[0x1b] = 1;
  pvVar2 = SampCalloc(*(size_t *)(in_ECX + 0x12),4);
  *(void **)(in_ECX + 0x1c) = pvVar2;
  pvVar2 = SampCalloc(*(size_t *)(in_ECX + 0x12),4);
  *(void **)(in_ECX + 0x20) = pvVar2;
  iVar5 = 0;
  if (*(int *)(in_ECX + 0x12) != 0) {
    do {
      iVar1 = iVar5 * 4;
      *(undefined1 *)(iVar1 + *(int *)(in_ECX + 0x1c)) = *param_1;
      *(undefined1 *)(*(int *)(in_ECX + 0x1c) + 1 + iVar1) = param_1[1];
      *(undefined1 *)(*(int *)(in_ECX + 0x1c) + 2 + iVar1) = param_1[2];
      *(undefined1 *)(*(int *)(in_ECX + 0x1c) + 3 + iVar1) = param_1[3];
      if ((*(int *)(in_ECX + 0x40) != 0) && (param_3 != 0)) {
        local_c = *(undefined4 *)(*(int *)(in_ECX + 0x48) + iVar4);
        iVar3 = *(int *)(in_ECX + 0x48) + iVar4;
        local_8 = *(undefined4 *)(iVar3 + 4);
        local_4 = *(undefined4 *)(iVar3 + 8);
        FUN_100bb390(*(int *)(in_ECX + 0x1c) + iVar1,param_1,&local_c,param_3,param_5,param_6);
      }
      iVar5 = iVar5 + 1;
      iVar4 = iVar4 + 0xc;
    } while (iVar5 != *(int *)(in_ECX + 0x12));
  }
  iVar4 = 0;
  if (*(int *)(in_ECX + 0x12) != 0) {
    iVar5 = 0;
    do {
      iVar1 = iVar4 * 4;
      *(undefined1 *)(iVar1 + *(int *)(in_ECX + 0x20)) = *param_2;
      *(undefined1 *)(*(int *)(in_ECX + 0x20) + 1 + iVar1) = param_2[1];
      *(undefined1 *)(*(int *)(in_ECX + 0x20) + 2 + iVar1) = param_2[2];
      *(undefined1 *)(*(int *)(in_ECX + 0x20) + 3 + iVar1) = param_2[3];
      if ((*(int *)(in_ECX + 0x40) != 0) && (param_4 != 0)) {
        local_c = *(undefined4 *)(*(int *)(in_ECX + 0x48) + iVar5);
        iVar3 = *(int *)(in_ECX + 0x48) + iVar5;
        local_8 = *(undefined4 *)(iVar3 + 4);
        local_4 = *(undefined4 *)(iVar3 + 8);
        FUN_100bb390(*(int *)(in_ECX + 0x20) + iVar1,param_2,&local_c,param_4,param_5,param_6);
      }
      iVar4 = iVar4 + 1;
      iVar5 = iVar5 + 0xc;
    } while (iVar4 != *(int *)(in_ECX + 0x12));
  }
  return 1;
}

/* ---- 100bb7b0 FUN_100bb7b0  size=258  callers=2  [todo] ----
 */
undefined4 * FUN_100bb7b0(int *param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined4 *puVar4;
  
  piVar3 = param_1;
  if ((param_1[2] == 0) || ((char)param_1[3] != '\0')) {
    return (undefined4 *)0x0;
  }
  puVar4 = crt::New(0x23);
  if (puVar4 == (undefined4 *)0x0) {
    puVar4 = (undefined4 *)0x0;
  }
  else {
    puVar4[3] = 0;
    puVar4[5] = 0;
    puVar4[4] = 0;
    *(undefined1 *)(puVar4 + 6) = 0;
    *(undefined1 *)((int)puVar4 + 0x19) = 0;
    *(undefined1 *)((int)puVar4 + 0x22) = 0;
    *(undefined4 *)((int)puVar4 + 0x1e) = 0;
    *(undefined4 *)((int)puVar4 + 0x1a) = 0;
    *puVar4 = 0;
    puVar4[1] = 0;
    *(undefined2 *)(puVar4 + 2) = 0xffff;
    *(undefined2 *)((int)puVar4 + 10) = 0x1803;
  }
  param_1 = (int *)0x0;
  MemReader::Read(&param_1,4);
  *puVar4 = param_1;
  param_1 = (int *)0x0;
  MemReader::Read(&param_1,4);
  puVar4[1] = param_1;
  param_1 = (int *)0x0;
  MemReader::Read(&param_1,2);
  *(undefined2 *)(puVar4 + 2) = param_1._0_2_;
  param_1 = (int *)0x0;
  MemReader::Read(&param_1,2);
  *(undefined2 *)((int)puVar4 + 10) = param_1._0_2_;
  iVar1 = *piVar3;
  iVar2 = piVar3[1];
  puVar4[5] = puVar4[1];
  puVar4[3] = iVar2 + iVar1;
  puVar4[4] = 0;
  *(undefined1 *)(puVar4 + 6) = 0;
  *(undefined1 *)((int)puVar4 + 0x19) = 0;
  if ((uint)(puVar4[1] + piVar3[1]) < (uint)piVar3[2]) {
    piVar3[1] = puVar4[1] + piVar3[1];
    return puVar4;
  }
  piVar3[1] = piVar3[2];
  *(undefined1 *)(piVar3 + 3) = 1;
  return puVar4;
}

/* ---- 100bb8c0 FUN_100bb8c0  size=79  callers=1  [todo] ----
 */
undefined4 FUN_100bb8c0(int param_1,int param_2)

{
  if ((param_1 != 0) && (param_2 != 0)) {
    FUN_100bafd0(param_2,0xc);
    FUN_100bafd0(*(undefined4 *)(param_2 + 0xc),*(undefined4 *)(param_2 + 0x14));
    *(int *)(param_1 + 4) = *(int *)(param_1 + 4) + *(int *)(param_2 + 0x14) + 0xc;
    return 1;
  }
  return 0;
}

/* ---- 100bb910 FUN_100bb910  size=406  callers=1  [todo] ----
 */
uint FUN_100bb910(uint param_1)

{
  byte bVar1;
  uint uVar2;
  void *pvVar3;
  uint in_ECX;
  undefined4 uStack_4;
  
  if ((int)*(uint *)(in_ECX + 0x12) < 1) {
    return *(uint *)(in_ECX + 0x12) & 0xffffff00;
  }
  uStack_4 = in_ECX & 0xffffff;
  MemReader::Read((int)&uStack_4 + 3,1);
  *(undefined1 *)(in_ECX + 0x75) = uStack_4._3_1_;
  param_1 = param_1 & 0xffffff00;
  MemReader::Read(&param_1,1);
  *(undefined1 *)(in_ECX + 0x76) = (undefined1)param_1;
  param_1 = param_1 & 0xffffff00;
  MemReader::Read(&param_1,1);
  *(undefined1 *)(in_ECX + 0x77) = (undefined1)param_1;
  param_1 = param_1 & 0xffffff00;
  uVar2 = MemReader::Read(&param_1,1);
  *(undefined1 *)(in_ECX + 0x78) = (undefined1)param_1;
  if (*(byte *)(in_ECX + 0x75) < 0x40) {
    bVar1 = *(byte *)(in_ECX + 0x76);
    uVar2 = CONCAT31((int3)(uVar2 >> 8),bVar1);
    if (bVar1 <= *(byte *)(in_ECX + 0x75)) {
      pvVar3 = SampCalloc((uint)bVar1,1);
      *(void **)(in_ECX + 0x79) = pvVar3;
      MemReader::Read(pvVar3,*(undefined1 *)(in_ECX + 0x76));
      pvVar3 = SampCalloc(*(size_t *)(in_ECX + 0x12),4);
      *(void **)(in_ECX + 0x7d) = pvVar3;
      MemReader::Read(pvVar3,*(int *)(in_ECX + 0x12) << 2);
      pvVar3 = SampCalloc(*(size_t *)(in_ECX + 0x12),0x10);
      *(void **)(in_ECX + 0x81) = pvVar3;
      MemReader::Read(pvVar3,*(int *)(in_ECX + 0x12) << 4);
      pvVar3 = SampCalloc((uint)*(byte *)(in_ECX + 0x75),0x40);
      *(void **)(in_ECX + 0x85) = pvVar3;
      MemReader::Read(pvVar3,(uint)*(byte *)(in_ECX + 0x75) << 6);
      param_1 = 0;
      MemReader::Read(&param_1,4);
      *(uint *)(in_ECX + 0x89) = param_1;
      param_1 = 0;
      MemReader::Read(&param_1,4);
      *(uint *)(in_ECX + 0x8d) = param_1;
      param_1 = 0;
      MemReader::Read(&param_1,4);
      *(uint *)(in_ECX + 0x91) = param_1;
      uVar2 = param_1;
      if (((*(int *)(in_ECX + 0x89) == 0) && (*(int *)(in_ECX + 0x8d) == 0)) && (param_1 == 0)) {
        return 1;
      }
    }
  }
  return uVar2 & 0xffffff00;
}

/* ---- 100bbab0 FUN_100bbab0  size=392  callers=1  [todo] ----
 */
undefined4 * FUN_100bbab0(void)

{
  undefined4 *puVar1;
  int in_ECX;
  uint local_4;
  
  puVar1 = crt::New(0x23);
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1[3] = 0;
    puVar1[5] = 0;
    puVar1[4] = 0;
    *(undefined1 *)(puVar1 + 6) = 0;
    *(undefined1 *)((int)puVar1 + 0x19) = 0;
    *(undefined1 *)((int)puVar1 + 0x22) = 0;
    *(undefined4 *)((int)puVar1 + 0x1e) = 0;
    *(undefined4 *)((int)puVar1 + 0x1a) = 0;
    *puVar1 = 0;
    puVar1[1] = 0;
    *(undefined2 *)(puVar1 + 2) = 0xffff;
    *(undefined2 *)((int)puVar1 + 10) = 0x1803;
  }
  *puVar1 = 1;
  local_4 = (uint)*(ushort *)(in_ECX + 10);
  FUN_100bafd0(&local_4,2);
  local_4 = (uint)*(ushort *)(in_ECX + 0xc);
  FUN_100bafd0(&local_4,2);
  local_4 = *(uint *)(in_ECX + 0xe);
  FUN_100bafd0(&local_4,4);
  local_4 = *(uint *)(in_ECX + 0x12);
  FUN_100bafd0(&local_4,4);
  local_4 = *(uint *)(in_ECX + 0x16);
  FUN_100bafd0(&local_4,4);
  if (((*(byte *)(in_ECX + 10) & 8) != 0) && (*(char *)(in_ECX + 0x1a) != '\0')) {
    FUN_100bafd0(*(undefined4 *)(in_ECX + 0x1c),*(int *)(in_ECX + 0x12) << 2);
  }
  if ((*(byte *)(in_ECX + 10) & 0x84) != 0) {
    FUN_100bafd0(*(undefined4 *)(in_ECX + 0x24),*(int *)(in_ECX + 0x12) << 3);
  }
  FUN_100bafd0(*(undefined4 *)(in_ECX + 0x28),*(int *)(in_ECX + 0xe) << 3);
  FUN_100bafd0(in_ECX + 0x2c,0x10);
  local_4 = *(uint *)(in_ECX + 0x3c);
  FUN_100bafd0(&local_4,4);
  local_4 = *(uint *)(in_ECX + 0x40);
  FUN_100bafd0(&local_4,4);
  if ((*(int *)(in_ECX + 0x3c) != 0) && (*(int *)(in_ECX + 0x44) != 0)) {
    FUN_100bafd0(*(int *)(in_ECX + 0x44),*(int *)(in_ECX + 0x12) * 0xc);
  }
  if (((*(byte *)(in_ECX + 10) & 0x10) != 0) && (*(int *)(in_ECX + 0x48) != 0)) {
    FUN_100bafd0(*(int *)(in_ECX + 0x48),*(int *)(in_ECX + 0x12) * 0xc);
  }
  puVar1[1] = puVar1[5];
  return puVar1;
}

/* ---- 100bbc40 FUN_100bbc40  size=298  callers=1  [todo] ----
 */
undefined4 FUN_100bbc40(int param_1)

{
  int iVar1;
  void *_Memory;
  undefined4 *puVar2;
  int in_ECX;
  uint uVar3;
  int local_c;
  int local_8;
  
  puVar2 = crt::New(0x23);
  if (puVar2 == (undefined4 *)0x0) {
    puVar2 = (undefined4 *)0x0;
  }
  else {
    puVar2[3] = 0;
    puVar2[5] = 0;
    puVar2[4] = 0;
    *(undefined1 *)(puVar2 + 6) = 0;
    *(undefined1 *)((int)puVar2 + 0x19) = 0;
    *(undefined1 *)((int)puVar2 + 0x22) = 0;
    *(undefined4 *)((int)puVar2 + 0x1e) = 0;
    *(undefined4 *)((int)puVar2 + 0x1a) = 0;
    *puVar2 = 0;
    puVar2[1] = 0;
    *(undefined2 *)(puVar2 + 2) = 0xffff;
    *(undefined2 *)((int)puVar2 + 10) = 0x1803;
  }
  *puVar2 = 3;
  iVar1 = *(int *)(in_ECX + 0x50);
  *(undefined4 *)(iVar1 + 0x10) = 0;
  *(undefined1 *)(iVar1 + 0x18) = 0;
  uVar3 = *(int *)(*(int *)(in_ECX + 0x50) + 0x14) - *(int *)(*(int *)(in_ECX + 0x50) + 0x10);
  while (0xb < uVar3) {
    MemReader::Read(&local_c,0xc);
    if (local_c != param_1) {
      FUN_100bafd0(&local_c,0xc);
      FUN_100bafd0(*(int *)(*(int *)(in_ECX + 0x50) + 0x10) +
                   *(int *)(*(int *)(in_ECX + 0x50) + 0xc),local_8);
    }
    iVar1 = *(int *)(in_ECX + 0x50);
    uVar3 = *(int *)(iVar1 + 0x10) + local_8;
    if (uVar3 < *(uint *)(iVar1 + 0x14)) {
      *(uint *)(iVar1 + 0x10) = uVar3;
    }
    else {
      *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x14);
      *(undefined1 *)(iVar1 + 0x18) = 1;
    }
    uVar3 = *(int *)(*(int *)(in_ECX + 0x50) + 0x14) - *(int *)(*(int *)(in_ECX + 0x50) + 0x10);
  }
  puVar2[1] = puVar2[5];
  _Memory = *(void **)(in_ECX + 0x50);
  if (_Memory != (void *)0x0) {
    if ((*(char *)((int)_Memory + 0x19) != '\0') && (*(void **)((int)_Memory + 0xc) != (void *)0x0))
    {
      crt::free(*(void **)((int)_Memory + 0xc));
      *(undefined4 *)((int)_Memory + 0xc) = 0;
    }
    crt::Delete(_Memory);
    *(undefined4 *)(in_ECX + 0x50) = 0;
  }
  *(undefined4 **)(in_ECX + 0x50) = puVar2;
  return 1;
}

/* ---- 100bbdf0 FUN_100bbdf0  size=362  callers=1  [todo] ----
 */
undefined4 * FUN_100bbdf0(void)

{
  void *pvVar1;
  undefined4 *_Memory;
  int in_ECX;
  undefined4 *local_8;
  undefined4 local_4;
  
  local_8 = crt::New(0x23);
  if (local_8 == (undefined4 *)0x0) {
    local_8 = (undefined4 *)0x0;
  }
  else {
    local_8[3] = 0;
    local_8[5] = 0;
    local_8[4] = 0;
    *(undefined1 *)(local_8 + 6) = 0;
    *(undefined1 *)((int)local_8 + 0x19) = 0;
    *(undefined1 *)((int)local_8 + 0x22) = 0;
    *(undefined4 *)((int)local_8 + 0x1e) = 0;
    *(undefined4 *)((int)local_8 + 0x1a) = 0;
    *local_8 = 0;
    local_8[1] = 0;
    *(undefined2 *)(local_8 + 2) = 0xffff;
    *(undefined2 *)((int)local_8 + 10) = 0x1803;
  }
  pvVar1 = (void *)FUN_100bbab0();
  *local_8 = 0xf;
  FUN_100bb8c0(local_8,pvVar1);
  if (pvVar1 != (void *)0x0) {
    if ((*(char *)((int)pvVar1 + 0x19) != '\0') && (*(void **)((int)pvVar1 + 0xc) != (void *)0x0)) {
      crt::free(*(void **)((int)pvVar1 + 0xc));
      *(undefined4 *)((int)pvVar1 + 0xc) = 0;
    }
    crt::Delete(pvVar1);
  }
  FUN_100bb8c0(local_8,*(undefined4 *)(in_ECX + 0x4c));
  if (*(int *)(in_ECX + 0x20) != 0) {
    _Memory = crt::New(0x23);
    if (_Memory == (undefined4 *)0x0) {
      _Memory = (undefined4 *)0x0;
    }
    else {
      _Memory[3] = 0;
      _Memory[5] = 0;
      _Memory[4] = 0;
      *(undefined1 *)(_Memory + 6) = 0;
      *(undefined1 *)((int)_Memory + 0x19) = 0;
      *(undefined1 *)((int)_Memory + 0x22) = 0;
      *(undefined4 *)((int)_Memory + 0x1e) = 0;
      *(undefined4 *)((int)_Memory + 0x1a) = 0;
      *_Memory = 0;
      _Memory[1] = 0;
      *(undefined2 *)(_Memory + 2) = 0xffff;
      *(undefined2 *)((int)_Memory + 10) = 0x1803;
    }
    *_Memory = 0x253f2f9;
    local_4 = 0x37505050;
    FUN_100bafd0(&local_4,4);
    FUN_100bafd0(*(undefined4 *)(in_ECX + 0x20),*(int *)(in_ECX + 0x12) << 2);
    _Memory[1] = _Memory[5];
    FUN_100bbc40(0x253f2f9);
    FUN_100bb8c0(*(undefined4 *)(in_ECX + 0x50),_Memory);
    if ((*(char *)((int)_Memory + 0x19) != '\0') &&
       (pvVar1 = (void *)_Memory[3], pvVar1 != (void *)0x0)) {
      crt::free(pvVar1);
      _Memory[3] = 0;
    }
    crt::Delete(_Memory);
  }
  FUN_100bb8c0(local_8,*(undefined4 *)(in_ECX + 0x50));
  return local_8;
}

/* ---- 100bbf60 FUN_100bbf60  size=85  callers=1  [todo] ----
 */
int FUN_100bbf60(int param_1)

{
  int iVar1;
  char cVar2;
  int iVar3;
  int *in_ECX;
  int *piVar4;
  
  iVar1 = in_ECX[1];
  iVar3 = 0;
  if (iVar1 != 0) {
    piVar4 = (int *)*in_ECX;
    do {
      if (*piVar4 == 0) {
        if (-1 < iVar3) {
          ((int *)*in_ECX)[iVar3] = param_1;
          return iVar3;
        }
        break;
      }
      iVar3 = iVar3 + 1;
      piVar4 = piVar4 + 1;
    } while (iVar3 != iVar1);
  }
  cVar2 = FUN_1000c6a0(iVar1 + 1);
  if (cVar2 == '\0') {
    return -1;
  }
  *(int *)(*in_ECX + iVar1 * 4) = param_1;
  return iVar1;
}

/* ---- 100bbfc0 FUN_100bbfc0  size=85  callers=1  [todo] ----
 */
int FUN_100bbfc0(int param_1)

{
  int iVar1;
  char cVar2;
  int iVar3;
  int *in_ECX;
  int *piVar4;
  
  iVar1 = in_ECX[1];
  iVar3 = 0;
  if (iVar1 != 0) {
    piVar4 = (int *)*in_ECX;
    do {
      if (*piVar4 == 0) {
        if (-1 < iVar3) {
          ((int *)*in_ECX)[iVar3] = param_1;
          return iVar3;
        }
        break;
      }
      iVar3 = iVar3 + 1;
      piVar4 = piVar4 + 1;
    } while (iVar3 != iVar1);
  }
  cVar2 = FUN_1000c710(iVar1 + 1);
  if (cVar2 == '\0') {
    return -1;
  }
  *(int *)(*in_ECX + iVar1 * 4) = param_1;
  return iVar1;
}

/* ---- 100bc020 FUN_100bc020  size=776  callers=1  [todo] ----
 */
undefined4 FUN_100bc020(size_t param_1)

{
  int iVar1;
  char cVar2;
  int *piVar3;
  size_t *psVar4;
  void *pvVar5;
  int in_ECX;
  uint uVar6;
  uint local_c;
  int local_8;
  
  piVar3 = (int *)FUN_100bb7b0(param_1);
  *(int **)(in_ECX + 0x50) = piVar3;
  if (*piVar3 != 3) {
    if (*(int *)(in_ECX + 2) == 0) {
      *(undefined4 *)(in_ECX + 2) = 0xabf2;
    }
    *(undefined4 *)(in_ECX + 6) = 0;
    return 0;
  }
  uVar6 = piVar3[5] - piVar3[4];
  do {
    if (uVar6 < 0xd) {
      return 1;
    }
    MemReader::Read(&local_c,0xc);
    if (local_c == 0x50e) {
      uVar6 = 0;
      *(undefined1 *)(in_ECX + 0x60) = 1;
      param_1 = 0;
      MemReader::Read(&param_1,4);
      *(size_t *)(in_ECX + 0x61) = param_1;
      param_1 = 0;
      MemReader::Read(&param_1,4);
      *(size_t *)(in_ECX + 0x65) = param_1;
      param_1 = 0;
      MemReader::Read(&param_1,4);
      *(size_t *)(in_ECX + 0x69) = param_1;
      if (99999 < *(uint *)(in_ECX + 0x65)) {
        if (*(int *)(in_ECX + 2) != 0) {
          return 0;
        }
        *(undefined4 *)(in_ECX + 2) = 0xabe5;
        return 0;
      }
      if (*(uint *)(in_ECX + 0x65) != 0) {
        do {
          psVar4 = SampCalloc(1,0xc);
          param_1 = 0;
          MemReader::Read(&param_1,4);
          *psVar4 = param_1;
          param_1 = 0;
          MemReader::Read(&param_1,4);
          psVar4[1] = param_1;
          pvVar5 = SampCalloc(*psVar4,4);
          psVar4[2] = (size_t)pvVar5;
          MemReader::Read(pvVar5,*psVar4 << 2);
          FUN_100bbfc0(psVar4);
          uVar6 = uVar6 + 1;
        } while (uVar6 < *(uint *)(in_ECX + 0x65));
      }
    }
    else if (local_c == 0x253f2fd) {
      iVar1 = *(int *)(in_ECX + 0x50);
      uVar6 = *(int *)(iVar1 + 0x10) + local_8;
      if (uVar6 < *(uint *)(iVar1 + 0x14)) {
        *(uint *)(iVar1 + 0x10) = uVar6;
      }
      else {
        *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x14);
        *(undefined1 *)(iVar1 + 0x18) = 1;
      }
    }
    else if (local_c == 0x253f2f9) {
      if (local_8 - 4U >> 2 == *(uint *)(in_ECX + 0x12)) {
        iVar1 = *(int *)(in_ECX + 0x50);
        *(undefined1 *)(in_ECX + 0x1b) = 1;
        uVar6 = *(int *)(iVar1 + 0x10) + 4;
        if (uVar6 < *(uint *)(iVar1 + 0x14)) {
          *(uint *)(iVar1 + 0x10) = uVar6;
        }
        else {
          *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x14);
          *(undefined1 *)(iVar1 + 0x18) = 1;
        }
        pvVar5 = SampCalloc(*(size_t *)(in_ECX + 0x12),4);
        *(void **)(in_ECX + 0x20) = pvVar5;
        if ((pvVar5 == (void *)0x0) ||
           (uVar6 = *(int *)(in_ECX + 0x12) << 2,
           (uint)(*(int *)(*(int *)(in_ECX + 0x50) + 0x14) -
                 *(int *)(*(int *)(in_ECX + 0x50) + 0x10)) < uVar6)) {
          if (*(int *)(in_ECX + 2) == 0) {
            *(undefined4 *)(in_ECX + 2) = 0xabe1;
          }
          *(undefined4 *)(in_ECX + 6) = 0x253f2f9;
          return 0;
        }
        MemReader::Read(pvVar5,uVar6);
      }
    }
    else if (local_c == 0x116) {
      iVar1 = *(int *)(*(int *)(in_ECX + 0x50) + 0x10);
      cVar2 = FUN_100bb910(*(int *)(in_ECX + 0x50) + 0xc);
      if ((cVar2 == '\0') || (local_8 != *(int *)(*(int *)(in_ECX + 0x50) + 0x10) - iVar1)) {
        if (*(int *)(in_ECX + 2) == 0) {
          *(undefined4 *)(in_ECX + 2) = 0xabe7;
        }
        *(undefined4 *)(in_ECX + 6) = 0x116;
        return 0;
      }
    }
    else {
      if ((local_c != 0x105) && (local_c != 0x253f2f8)) {
        if (*(int *)(in_ECX + 2) == 0) {
          *(undefined4 *)(in_ECX + 2) = 0xabe2;
        }
        *(uint *)(in_ECX + 6) = local_c;
        return 0;
      }
      CMemReader::Skip(local_8);
    }
    uVar6 = *(int *)(*(int *)(in_ECX + 0x50) + 0x14) - *(int *)(*(int *)(in_ECX + 0x50) + 0x10);
  } while( true );
}

/* ---- 100bc330 FUN_100bc330  size=1123  callers=1  [todo] ----
 */
undefined4 FUN_100bc330(int param_1)

{
  int iVar1;
  undefined4 *_Memory;
  uint uVar2;
  int in_ECX;
  uint uVar3;
  int iVar4;
  undefined4 *puVar5;
  int local_48;
  int local_44;
  int local_3c;
  uint local_38;
  int local_30;
  int local_2c;
  int local_24;
  int local_20;
  int local_18;
  int local_14;
  int local_c [3];
  
  _Memory = SampCalloc(1,0xa4);
  iVar1 = param_1;
  MemReader::Read(&local_24,0xc);
  if ((local_24 != 1) || (local_20 != 0x1c)) {
    if (*(int *)(in_ECX + 2) == 0) {
      *(undefined4 *)(in_ECX + 2) = 0xabe7;
    }
    *(undefined4 *)(in_ECX + 6) = 9;
    if (_Memory != (undefined4 *)0x0) {
      crt::free(_Memory);
    }
    return 0;
  }
  param_1 = 0;
  MemReader::Read(&param_1,4);
  *_Memory = param_1;
  param_1 = 0;
  MemReader::Read(&param_1,4);
  _Memory[1] = param_1;
  param_1 = 0;
  MemReader::Read(&param_1,4);
  _Memory[2] = param_1;
  param_1 = 0;
  MemReader::Read(&param_1,4);
  _Memory[3] = param_1;
  param_1 = 0;
  MemReader::Read(&param_1,4);
  _Memory[4] = param_1;
  param_1 = 0;
  MemReader::Read(&param_1,4);
  _Memory[5] = param_1;
  param_1 = 0;
  MemReader::Read(&param_1,4);
  _Memory[6] = param_1;
  if ((uint)_Memory[3] < 3) {
    iVar4 = 0;
    if (_Memory[3] != 0) {
      puVar5 = _Memory + 8;
      do {
        MemReader::Read(local_c,0xc);
        if (local_c[0] == 6) {
          MemReader::Read(&local_18,0xc);
          if ((local_18 != 1) || (local_14 != 4)) {
            if (*(int *)(in_ECX + 2) == 0) {
              *(undefined4 *)(in_ECX + 2) = 0xabe7;
            }
            *(undefined4 *)(in_ECX + 6) = 4;
            crt::free(_Memory);
            return 0;
          }
          param_1 = 0;
          MemReader::Read(&param_1,4);
          puVar5[-1] = param_1;
          MemReader::Read(&local_3c,0xc);
          if ((local_3c != 2) || (0x20 < local_38)) {
            if (*(int *)(in_ECX + 2) == 0) {
              *(undefined4 *)(in_ECX + 2) = 0xabe7;
            }
            *(undefined4 *)(in_ECX + 6) = 5;
            crt::free(_Memory);
            return 0;
          }
          MemReader::Read(puVar5,local_38);
          MemReader::Read(&local_3c,0xc);
          if ((local_3c != 2) || (0x20 < local_38)) {
            if (*(int *)(in_ECX + 2) == 0) {
              *(undefined4 *)(in_ECX + 2) = 0xabe7;
            }
            *(undefined4 *)(in_ECX + 6) = 6;
            crt::free(_Memory);
            return 0;
          }
          MemReader::Read(puVar5 + 8,local_38);
          MemReader::Read(&local_48,0xc);
          if (local_48 == 3) {
            if (local_44 != 0) {
              CMemReader::Skip(local_44);
            }
          }
          else if (local_44 != 0) {
            if (*(int *)(in_ECX + 2) == 0) {
              *(undefined4 *)(in_ECX + 2) = 0xabe7;
            }
            *(undefined4 *)(in_ECX + 6) = 7;
            crt::free(_Memory);
            return 0;
          }
        }
        iVar4 = iVar4 + 1;
        puVar5 = puVar5 + 0x11;
      } while (iVar4 != _Memory[3]);
    }
    MemReader::Read(&local_48,0xc);
    iVar4 = local_44;
    if (local_48 == 3) {
      do {
        if (iVar4 == 0) {
          FUN_100bbf60(_Memory);
          return 1;
        }
        MemReader::Read(&local_30,0xc);
        if (local_30 == 0x253f2fc) {
          uVar3 = *(uint *)(iVar1 + 8);
          uVar2 = *(int *)(iVar1 + 4) + local_2c;
          if (uVar3 <= uVar2) goto LAB_100bc6ec;
          *(uint *)(iVar1 + 4) = uVar2;
        }
        else if (local_30 == 0x253f2f6) {
          uVar3 = *(uint *)(iVar1 + 8);
          uVar2 = *(int *)(iVar1 + 4) + local_2c;
          if (uVar3 <= uVar2) goto LAB_100bc6ec;
          *(uint *)(iVar1 + 4) = uVar2;
        }
        else if (local_30 == 0x120) {
          uVar3 = *(uint *)(iVar1 + 8);
          uVar2 = *(int *)(iVar1 + 4) + local_2c;
          if (uVar2 < uVar3) {
            *(uint *)(iVar1 + 4) = uVar2;
          }
          else {
LAB_100bc6ec:
            *(undefined1 *)(iVar1 + 0xc) = 1;
            *(uint *)(iVar1 + 4) = uVar3;
          }
        }
        else {
          if (local_30 != 0x135) {
            if (*(int *)(in_ECX + 2) == 0) {
              *(undefined4 *)(in_ECX + 2) = 0xabe2;
            }
            *(int *)(in_ECX + 6) = local_30;
            crt::free(_Memory);
            return 0;
          }
          uVar3 = *(uint *)(iVar1 + 8);
          uVar2 = *(int *)(iVar1 + 4) + local_2c;
          if (uVar3 <= uVar2) goto LAB_100bc6ec;
          *(uint *)(iVar1 + 4) = uVar2;
        }
        iVar4 = (iVar4 + -0xc) - local_2c;
      } while( true );
    }
    if (*(int *)(in_ECX + 2) == 0) {
      *(undefined4 *)(in_ECX + 2) = 0xabe7;
    }
    *(undefined4 *)(in_ECX + 6) = 8;
  }
  else {
    if (*(int *)(in_ECX + 2) == 0) {
      *(undefined4 *)(in_ECX + 2) = 0xabe8;
    }
    *(undefined4 *)(in_ECX + 6) = _Memory[3];
  }
  crt::free(_Memory);
  return 0;
}

/* ---- 100bc7a0 FUN_100bc7a0  size=257  callers=1  [todo] ----
 */
undefined4 FUN_100bc7a0(undefined4 param_1)

{
  uint uVar1;
  int iVar2;
  char cVar3;
  int *piVar4;
  int in_ECX;
  int iVar5;
  int local_18;
  int local_14;
  int local_c [3];
  
  piVar4 = (int *)FUN_100bb7b0(param_1);
  *(int **)(in_ECX + 0x4c) = piVar4;
  if (*piVar4 != 8) {
    if (*(int *)(in_ECX + 2) == 0) {
      *(undefined4 *)(in_ECX + 2) = 0xabf3;
    }
    return 0;
  }
  MemReader::Read(&local_18,0xc);
  if (local_18 == 1) {
    iVar5 = 0;
    param_1 = 0;
    MemReader::Read(&param_1,4);
    *(undefined4 *)(in_ECX + 0x54) = param_1;
    iVar2 = *(int *)(in_ECX + 0x4c);
    uVar1 = *(int *)(iVar2 + 0x10) + -4 + local_14;
    if (uVar1 < *(uint *)(iVar2 + 0x14)) {
      *(uint *)(iVar2 + 0x10) = uVar1;
    }
    else {
      *(uint *)(iVar2 + 0x10) = *(uint *)(iVar2 + 0x14);
      *(undefined1 *)(iVar2 + 0x18) = 1;
    }
    iVar2 = *(int *)(in_ECX + 0x54);
    if ((iVar2 < 1) || (0xff < iVar2)) {
      iVar2 = *(int *)(in_ECX + 2);
LAB_100bc872:
      if (iVar2 == 0) {
        *(undefined4 *)(in_ECX + 2) = 0xabe9;
      }
      return 0;
    }
    if (0 < iVar2) {
      do {
        MemReader::Read(local_c,0xc);
        if ((local_c[0] == 7) &&
           (cVar3 = FUN_100bc330(*(int *)(in_ECX + 0x4c) + 0xc), cVar3 == '\0')) {
          iVar2 = *(int *)(in_ECX + 2);
          goto LAB_100bc872;
        }
        iVar5 = iVar5 + 1;
      } while (iVar5 < *(int *)(in_ECX + 0x54));
    }
  }
  return 1;
}

/* ---- 100bc8b0 FUN_100bc8b0  size=768  callers=1  [todo] ----
 */
undefined4 FUN_100bc8b0(int param_1,undefined4 param_2)

{
  size_t _Count;
  int iVar1;
  char cVar2;
  void *pvVar3;
  undefined4 uVar4;
  int in_ECX;
  uint uVar5;
  undefined4 local_4;
  
  iVar1 = param_1;
  local_4 = 0;
  MemReader::Read(&local_4,2);
  *(undefined2 *)(in_ECX + 10) = (undefined2)local_4;
  param_1 = 0;
  MemReader::Read(&param_1,2);
  *(undefined2 *)(in_ECX + 0xc) = (undefined2)param_1;
  param_1 = 0;
  MemReader::Read(&param_1,4);
  *(int *)(in_ECX + 0xe) = param_1;
  param_1 = 0;
  MemReader::Read(&param_1,4);
  *(int *)(in_ECX + 0x12) = param_1;
  param_1 = 0;
  MemReader::Read(&param_1,4);
  *(int *)(in_ECX + 0x16) = param_1;
  if ((ushort)(((ushort)param_2 >> 6) + 0x300) < 0x340) {
    param_2 = 0;
    MemReader::Read(&param_2,4);
    param_2 = 0;
    MemReader::Read(&param_2,4);
    param_2 = 0;
    MemReader::Read(&param_2,4);
  }
  if (*(char *)(iVar1 + 0xc) != '\0') {
    if (*(int *)(in_ECX + 2) == 0) {
      *(undefined4 *)(in_ECX + 2) = 0xabe1;
    }
    return 0;
  }
  if ((*(int *)(in_ECX + 0xe) < 0) || (100000 < *(int *)(in_ECX + 0xe))) {
    if (*(int *)(in_ECX + 2) == 0) {
      *(undefined4 *)(in_ECX + 2) = 0xabe5;
    }
    return 0;
  }
  _Count = *(size_t *)(in_ECX + 0x12);
  if (((int)_Count < 0) || (200000 < (int)_Count)) {
    if (*(int *)(in_ECX + 2) == 0) {
      *(undefined4 *)(in_ECX + 2) = 0xabe4;
    }
    return 0;
  }
  if ((*(byte *)(in_ECX + 10) & 8) != 0) {
    *(undefined1 *)(in_ECX + 0x1a) = 1;
    pvVar3 = SampCalloc(_Count,4);
    *(void **)(in_ECX + 0x1c) = pvVar3;
    if ((pvVar3 == (void *)0x0) ||
       (uVar5 = *(int *)(in_ECX + 0x12) << 2,
       (uint)(*(int *)(iVar1 + 8) - *(int *)(iVar1 + 4)) < uVar5)) goto LAB_100bcb44;
    MemReader::Read(pvVar3,uVar5);
  }
  if ((*(byte *)(in_ECX + 10) & 0x84) != 0) {
    pvVar3 = SampCalloc(*(size_t *)(in_ECX + 0x12),8);
    *(void **)(in_ECX + 0x24) = pvVar3;
    if ((pvVar3 == (void *)0x0) ||
       (uVar5 = *(int *)(in_ECX + 0x12) << 3,
       (uint)(*(int *)(iVar1 + 8) - *(int *)(iVar1 + 4)) < uVar5)) goto LAB_100bcb44;
    MemReader::Read(pvVar3,uVar5);
  }
  pvVar3 = SampCalloc(*(size_t *)(in_ECX + 0xe),8);
  *(void **)(in_ECX + 0x28) = pvVar3;
  if (((pvVar3 != (void *)0x0) &&
      (uVar5 = *(int *)(in_ECX + 0xe) << 3,
      uVar5 <= (uint)(*(int *)(iVar1 + 8) - *(int *)(iVar1 + 4)))) &&
     (MemReader::Read(pvVar3,uVar5), *(char *)(iVar1 + 0xc) == '\0')) {
    MemReader::Read(in_ECX + 0x2c,0x10);
    uVar4 = FUN_100bb2f0();
    *(undefined4 *)(in_ECX + 0x3c) = uVar4;
    uVar4 = FUN_100bb2f0();
    *(undefined4 *)(in_ECX + 0x40) = uVar4;
    if (*(int *)(in_ECX + 0x3c) != 0) {
      pvVar3 = SampCalloc(*(size_t *)(in_ECX + 0x12),0xc);
      *(void **)(in_ECX + 0x44) = pvVar3;
      if ((pvVar3 == (void *)0x0) ||
         (uVar5 = *(int *)(in_ECX + 0x12) * 0xc,
         (uint)(*(int *)(iVar1 + 8) - *(int *)(iVar1 + 4)) < uVar5)) goto LAB_100bcb44;
      MemReader::Read(pvVar3,uVar5);
    }
    if ((*(byte *)(in_ECX + 10) & 0x10) != 0) {
      pvVar3 = SampCalloc(*(size_t *)(in_ECX + 0x12),0xc);
      *(void **)(in_ECX + 0x48) = pvVar3;
      if ((pvVar3 == (void *)0x0) ||
         (uVar5 = *(int *)(in_ECX + 0x12) * 0xc,
         (uint)(*(int *)(iVar1 + 8) - *(int *)(iVar1 + 4)) < uVar5)) goto LAB_100bcb44;
      MemReader::Read(pvVar3,uVar5);
    }
    cVar2 = FUN_100bc7a0(iVar1);
    if (cVar2 == '\0') {
      if (*(int *)(in_ECX + 2) != 0) {
        return 0;
      }
      *(undefined4 *)(in_ECX + 2) = 0xabea;
      return 0;
    }
    cVar2 = FUN_100bc020(iVar1);
    if (cVar2 != '\0') {
      return 1;
    }
    if (*(int *)(in_ECX + 2) != 0) {
      return 0;
    }
    *(undefined4 *)(in_ECX + 2) = 0xabeb;
    return 0;
  }
LAB_100bcb44:
  if (*(int *)(in_ECX + 2) != 0) {
    return 0;
  }
  *(undefined4 *)(in_ECX + 2) = 0xabe1;
  return 0;
}

/* ---- 100bcbc0 FUN_100bcbc0  size=258  callers=2  [todo] ----
 */
undefined4 * FUN_100bcbc0(int *param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined4 *puVar4;
  
  piVar3 = param_1;
  if ((param_1[2] == 0) || ((char)param_1[3] != '\0')) {
    return (undefined4 *)0x0;
  }
  puVar4 = crt::New(0x23);
  if (puVar4 == (undefined4 *)0x0) {
    puVar4 = (undefined4 *)0x0;
  }
  else {
    puVar4[3] = 0;
    puVar4[5] = 0;
    puVar4[4] = 0;
    *(undefined1 *)(puVar4 + 6) = 0;
    *(undefined1 *)((int)puVar4 + 0x19) = 0;
    *(undefined1 *)((int)puVar4 + 0x22) = 0;
    *(undefined4 *)((int)puVar4 + 0x1e) = 0;
    *(undefined4 *)((int)puVar4 + 0x1a) = 0;
    *puVar4 = 0;
    puVar4[1] = 0;
    *(undefined2 *)(puVar4 + 2) = 0xffff;
    *(undefined2 *)((int)puVar4 + 10) = 0x1803;
  }
  param_1 = (int *)0x0;
  MemReader::Read(&param_1,4);
  *puVar4 = param_1;
  param_1 = (int *)0x0;
  MemReader::Read(&param_1,4);
  puVar4[1] = param_1;
  param_1 = (int *)0x0;
  MemReader::Read(&param_1,2);
  *(undefined2 *)(puVar4 + 2) = param_1._0_2_;
  param_1 = (int *)0x0;
  MemReader::Read(&param_1,2);
  *(undefined2 *)((int)puVar4 + 10) = param_1._0_2_;
  iVar1 = *piVar3;
  iVar2 = piVar3[1];
  puVar4[5] = puVar4[1];
  puVar4[3] = iVar2 + iVar1;
  puVar4[4] = 0;
  *(undefined1 *)(puVar4 + 6) = 0;
  *(undefined1 *)((int)puVar4 + 0x19) = 0;
  if ((uint)(puVar4[1] + piVar3[1]) < (uint)piVar3[2]) {
    piVar3[1] = puVar4[1] + piVar3[1];
    return puVar4;
  }
  piVar3[1] = piVar3[2];
  *(undefined1 *)(piVar3 + 3) = 1;
  return puVar4;
}

/* ---- 100bccd0 FUN_100bccd0  size=64  callers=1  [todo] ----
 */
undefined4 FUN_100bccd0(undefined4 param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x23) == 0) {
    *(undefined4 *)(in_ECX + 0x23) = param_1;
    param_1 = 0;
    MemReader::Read(&param_1,2);
    *(undefined2 *)(in_ECX + 0x27) = (undefined2)param_1;
    return 1;
  }
  return 0;
}

/* ---- 100bcd10 FUN_100bcd10  size=544  callers=1  [todo] ----
 */
undefined4 FUN_100bcd10(void)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  int *piVar4;
  int local_104;
  int *local_100;
  int local_fc [3];
  int local_f0 [2];
  char local_e8 [32];
  char local_c8 [32];
  int local_a8;
  int local_a4;
  ushort local_a0;
  ushort local_9e;
  undefined1 local_9c;
  undefined1 local_9b;
  undefined1 local_9a;
  char local_98 [72];
  char local_50 [76];
  
  MemReader::Read(local_fc,0xc);
  if (local_fc[0] == 1) {
    piVar4 = local_f0;
    for (iVar3 = 0x16; iVar3 != 0; iVar3 = iVar3 + -1) {
      *piVar4 = 0;
      piVar4 = piVar4 + 1;
    }
    local_104 = 0;
    MemReader::Read(&local_104,4);
    local_f0[0] = local_104;
    if ((local_104 == 8) || (local_104 == 9)) {
      local_104 = 0;
      MemReader::Read(&local_104,4);
      local_f0[1] = local_104;
      pcVar2 = local_50;
      for (iVar3 = 0x10; iVar3 != 0; iVar3 = iVar3 + -1) {
        pcVar2[0] = '\0';
        pcVar2[1] = '\0';
        pcVar2[2] = '\0';
        pcVar2[3] = '\0';
        pcVar2 = pcVar2 + 4;
      }
      *pcVar2 = '\0';
      pcVar2 = local_98;
      for (iVar3 = 0x10; iVar3 != 0; iVar3 = iVar3 + -1) {
        pcVar2[0] = '\0';
        pcVar2[1] = '\0';
        pcVar2[2] = '\0';
        pcVar2[3] = '\0';
        pcVar2 = pcVar2 + 4;
      }
      *pcVar2 = '\0';
      MemReader::Read(local_50,0x20);
      pcVar2 = local_50;
      do {
        cVar1 = *pcVar2;
        pcVar2 = pcVar2 + 1;
      } while (cVar1 != '\0');
      if ((uint)((int)pcVar2 - (int)(local_50 + 1)) < 0x20) {
        _strncpy(local_e8,local_50,0x1f);
        MemReader::Read(local_98,0x20);
        pcVar2 = local_98;
        do {
          cVar1 = *pcVar2;
          pcVar2 = pcVar2 + 1;
        } while (cVar1 != '\0');
        if ((uint)((int)pcVar2 - (int)(local_98 + 1)) < 0x20) {
          _strncpy(local_c8,local_98,0x1f);
          local_104 = 0;
          MemReader::Read(&local_104,4);
          local_a8 = local_104;
          local_104 = 0;
          MemReader::Read(&local_104,4);
          local_a4 = local_104;
          local_104 = 0;
          MemReader::Read(&local_104,2);
          local_a0 = (ushort)local_104;
          local_104 = 0;
          MemReader::Read(&local_104,2);
          local_9e = (ushort)local_104;
          if ((local_a0 < 0x801) && (local_9e < 0x801)) {
            local_9c = CMemReader::ReadByte();
            local_9b = CMemReader::ReadByte();
            local_9a = CMemReader::ReadByte();
            CMemReader::ReadByte();
            *(short *)((int)local_100 + 0x29) = *(short *)((int)local_100 + 0x29) + 1;
            return 1;
          }
          if (*local_100 != 0) {
            return 0;
          }
          *local_100 = 0xd2f7;
          return 0;
        }
      }
      if (*local_100 == 0) {
        *local_100 = 0xd2f5;
        return 0;
      }
    }
    else if (*local_100 == 0) {
      *local_100 = 0xd2f6;
      return 0;
    }
  }
  return 0;
}

/* ---- 100bcf30 FUN_100bcf30  size=135  callers=1  [todo] ----
 */
undefined4 FUN_100bcf30(int param_1)

{
  int *_Memory;
  int iVar1;
  int *in_ECX;
  
  _Memory = (int *)FUN_100bcbc0(param_1 + 0xc);
  do {
    if (_Memory == (int *)0x0) {
      return 1;
    }
    if (*_Memory == 1) {
      iVar1 = FUN_100bccd0(_Memory);
      if (iVar1 == 0) goto LAB_100bcf8e;
    }
    else if (*_Memory == 0x15) {
      iVar1 = FUN_100bcd10(_Memory);
      if (iVar1 == 0) {
        FUN_1000b830();
        crt::Delete(_Memory);
        if (*in_ECX == 0) {
          *in_ECX = 0xd2f2;
        }
        return 0;
      }
    }
    else {
LAB_100bcf8e:
      FUN_1000b830();
      crt::Delete(_Memory);
    }
    _Memory = (int *)FUN_100bcbc0(param_1 + 0xc);
  } while( true );
}

/* ---- 100bcfc0 FUN_100bcfc0  size=121  callers=1  [todo] ----
 */
undefined4 FUN_100bcfc0(undefined4 param_1)

{
  int iVar1;
  int *piVar2;
  int *in_ECX;
  
  iVar1 = FUN_100bb210(param_1);
  if (iVar1 == 0) {
    return 0xffffffff;
  }
  *(int *)((int)in_ECX + 0x1b) = in_ECX[3];
  piVar2 = (int *)FUN_100bcbc0(in_ECX + 1);
  *(int **)((int)in_ECX + 0x1f) = piVar2;
  if (piVar2 != (int *)0x0) {
    if (*piVar2 != 0x16) {
      if (*in_ECX == 0) {
        *in_ECX = 54000;
      }
      return 0;
    }
    FUN_100bcf30(piVar2);
    if (*(short *)((int)in_ECX + 0x27) != *(short *)((int)in_ECX + 0x29)) {
      if (*in_ECX == 0) {
        *in_ECX = 0xd2f2;
      }
      return 0;
    }
  }
  return 1;
}

/* ---- 100bd040 FUN_100bd040  size=18  callers=0  [todo] ----
 */
void FUN_100bd040(size_t param_1)

{
  if (param_1 == 0) {
    return;
  }
  crt::malloc(param_1);
  return;
}

/* ---- 100bd0c0 FUN_100bd0c0  size=26  callers=0  [todo] ----
 */
void FUN_100bd0c0(SIZE_T param_1)

{
  if (param_1 == 0) {
    return;
  }
  VirtualAlloc((LPVOID)0x0,param_1,0x1000,4);
  return;
}

/* ---- 100bd0e0 FUN_100bd0e0  size=23  callers=0  [todo] ----
 */
void FUN_100bd0e0(LPVOID param_1)

{
  if (param_1 != (LPVOID)0x0) {
    VirtualFree(param_1,0,0x8000);
  }
  return;
}

/* ---- 100bd140 FUN_100bd140  size=26  callers=2  [todo] ----
 */
void FUN_100bd140(void)

{
  int in_EAX;
  int unaff_ESI;
  
  if (*(char *)(unaff_ESI + 0x1f) == '\0') {
    (**(code **)(in_EAX + 4))();
    *(undefined4 *)(unaff_ESI + 0x34) = 0;
  }
  return;
}

/* ---- 100bd160 FUN_100bd160  size=77  callers=1  [todo] ----
 */
bool FUN_100bd160(void)

{
  int in_EAX;
  undefined4 uVar1;
  int in_ECX;
  undefined4 *unaff_EBX;
  int iVar2;
  
  iVar2 = *(int *)(in_EAX + 0x44) + *(int *)(in_EAX + 0x40) + in_ECX;
  if (*(char *)(in_EAX + 0x1f) != '\0') {
    *(int *)(in_EAX + 0x3c) = iVar2;
    return true;
  }
  if ((*(int *)(in_EAX + 0x34) == 0) || (*(int *)(in_EAX + 0x3c) != iVar2)) {
    FUN_100bd140();
    *(int *)(in_EAX + 0x3c) = iVar2;
    uVar1 = (*(code *)*unaff_EBX)();
    *(undefined4 *)(in_EAX + 0x34) = uVar1;
  }
  return *(int *)(in_EAX + 0x34) != 0;
}

/* ---- 100bd1d0 FUN_100bd1d0  size=18  callers=1  [todo] ----
 */
void FUN_100bd1d0(int param_1,int param_2)

{
  *(int *)(param_1 + 8) = *(int *)(param_1 + 8) - param_2;
  *(int *)(param_1 + 4) = *(int *)(param_1 + 4) - param_2;
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) - param_2;
  return;
}

/* ---- 100bd1f0 FUN_100bd1f0  size=172  callers=2  [todo] ----
 */
void FUN_100bd1f0(void)

{
  uint uVar1;
  int iVar2;
  int *unaff_ESI;
  int local_4;
  
  if (((char)unaff_ESI[7] == '\0') && (unaff_ESI[0x17] == 0)) {
    if (*(char *)((int)unaff_ESI + 0x1f) == '\0') {
      iVar2 = (*unaff_ESI - unaff_ESI[1]) + unaff_ESI[3];
      local_4 = (unaff_ESI[0xf] - iVar2) + unaff_ESI[0xd];
      if (local_4 != 0) {
        while( true ) {
          iVar2 = (**(code **)unaff_ESI[0xe])((undefined4 *)unaff_ESI[0xe],iVar2,&local_4);
          unaff_ESI[0x17] = iVar2;
          if (iVar2 != 0) break;
          if (local_4 == 0) goto LAB_100bd228;
          iVar2 = unaff_ESI[3];
          unaff_ESI[3] = iVar2 + local_4;
          if ((uint)unaff_ESI[0x11] < (uint)((iVar2 + local_4) - unaff_ESI[1])) {
            return;
          }
          iVar2 = (*unaff_ESI - unaff_ESI[1]) + unaff_ESI[3];
          local_4 = (unaff_ESI[0xf] - iVar2) + unaff_ESI[0xd];
          if (local_4 == 0) {
            return;
          }
        }
      }
    }
    else {
      uVar1 = (unaff_ESI[1] - unaff_ESI[3]) - 1;
      if ((uint)unaff_ESI[0x13] < uVar1) {
        uVar1 = unaff_ESI[0x13];
      }
      iVar2 = unaff_ESI[0x13];
      unaff_ESI[0x13] = iVar2 - uVar1;
      unaff_ESI[3] = unaff_ESI[3] + uVar1;
      if (iVar2 - uVar1 == 0) {
LAB_100bd228:
        *(undefined1 *)(unaff_ESI + 7) = 1;
      }
    }
  }
  return;
}

/* ---- 100bd2a0 FUN_100bd2a0  size=46  callers=1  [todo] ----
 */
void FUN_100bd2a0(int *param_1)

{
  _memmove((void *)param_1[0xd],(void *)(*param_1 - param_1[0x10]),
           (param_1[3] - param_1[1]) + param_1[0x10]);
  *param_1 = param_1[0xd] + param_1[0x10];
  return;
}

/* ---- 100bd2d0 FUN_100bd2d0  size=31  callers=1  [todo] ----
 */
bool FUN_100bd2d0(int *param_1)

{
  if (*(char *)((int)param_1 + 0x1f) != '\0') {
    return false;
  }
  return (uint)((param_1[0xf] + param_1[0xd]) - *param_1) <= (uint)param_1[0x11];
}

/* ---- 100bd320 FUN_100bd320  size=32  callers=1  [todo] ----
 */
void FUN_100bd320(void)

{
  int iVar1;
  
  iVar1 = FUN_100bd2d0();
  if (iVar1 != 0) {
    FUN_100bd2a0();
  }
  FUN_100bd1f0();
  return;
}

/* ---- 100bd340 FUN_100bd340  size=23  callers=1  [todo] ----
 */
void FUN_100bd340(void)

{
  int in_EAX;
  
  *(undefined4 *)(in_EAX + 0x30) = 0x20;
  *(undefined1 *)(in_EAX + 0x1d) = 1;
  *(undefined4 *)(in_EAX + 0x48) = 4;
  *(undefined1 *)(in_EAX + 0x1e) = 0;
  return;
}

/* ---- 100bd360 FUN_100bd360  size=186  callers=1  [todo] ----
 */
void FUN_100bd360(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint *puVar3;
  undefined8 uVar4;
  
  *(undefined4 *)(param_1 + 0x34) = 0;
  *(undefined1 *)(param_1 + 0x1f) = 0;
  *(undefined4 *)(param_1 + 0x24) = 0;
  uVar4 = FUN_100bd340();
  uVar2 = (uint)((ulonglong)uVar4 >> 0x20);
  puVar3 = (uint *)((int)uVar4 + 0x60);
  do {
    uVar1 = ~((uVar2 & 1) - 1) & 0xedb88320 ^ uVar2 >> 1;
    uVar1 = ~((uVar1 & 1) - 1) & 0xedb88320 ^ uVar1 >> 1;
    uVar1 = ~((uVar1 & 1) - 1) & 0xedb88320 ^ uVar1 >> 1;
    uVar1 = ~((uVar1 & 1) - 1) & 0xedb88320 ^ uVar1 >> 1;
    uVar1 = ~((uVar1 & 1) - 1) & 0xedb88320 ^ uVar1 >> 1;
    uVar1 = ~((uVar1 & 1) - 1) & 0xedb88320 ^ uVar1 >> 1;
    uVar1 = ~((uVar1 & 1) - 1) & 0xedb88320 ^ uVar1 >> 1;
    *puVar3 = ~((uVar1 & 1) - 1) & 0xedb88320 ^ uVar1 >> 1;
    uVar2 = uVar2 + 1;
    puVar3 = puVar3 + 1;
  } while (uVar2 < 0x100);
  return;
}

/* ---- 100bd420 FUN_100bd420  size=19  callers=2  [todo] ----
 */
void FUN_100bd420(void)

{
  int in_EAX;
  int unaff_ESI;
  
  (**(code **)(in_EAX + 4))();
  *(undefined4 *)(unaff_ESI + 0x24) = 0;
  return;
}

/* ---- 100bd440 FUN_100bd440  size=27  callers=2  [todo] ----
 */
void FUN_100bd440(void)

{
  FUN_100bd420();
  FUN_100bd140();
  return;
}

/* ---- 100bd460 FUN_100bd460  size=29  callers=1  [todo] ----
 */
undefined4 FUN_100bd460(void)

{
  undefined4 uVar1;
  uint in_ECX;
  undefined4 *in_EDX;
  
  if ((in_ECX & 0x3fffffff) != in_ECX) {
    return 0;
  }
  uVar1 = (*(code *)*in_EDX)();
  return uVar1;
}

/* ---- 100bd480 FUN_100bd480  size=374  callers=1  [todo] ----
 */
undefined4
FUN_100bd480(int param_1,uint param_2,int param_3,int param_4,int param_5,undefined4 param_6)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  
  if (0xe0000000 < param_2) {
    FUN_100bd440(param_1,param_6);
    return 0;
  }
  *(uint *)(param_1 + 0x40) = param_2 + 1 + param_3;
  *(int *)(param_1 + 0x44) = param_5 + param_4;
  iVar2 = FUN_100bd160();
  if (iVar2 == 0) {
LAB_100bd5e5:
    FUN_100bd440(param_1,param_6);
    return 0;
  }
  uVar1 = *(uint *)(param_1 + 0x48);
  iVar2 = param_2 + 1;
  *(int *)(param_1 + 0x20) = param_4;
  *(undefined4 *)(param_1 + 0x54) = 0;
  if (uVar1 == 2) {
    uVar3 = 0xffff;
  }
  else {
    uVar5 = param_2 - 1 | param_2 - 1 >> 1;
    uVar5 = uVar5 | uVar5 >> 2;
    uVar5 = uVar5 | uVar5 >> 4;
    uVar5 = (uVar5 | 0x1fffe00) >> 8 | uVar5;
    uVar3 = uVar5 >> 1;
    if (0x1000000 < uVar3) {
      if (uVar1 == 3) {
        uVar3 = 0xffffff;
      }
      else {
        uVar3 = uVar5 >> 2;
      }
    }
  }
  *(uint *)(param_1 + 0x2c) = uVar3;
  if (2 < uVar1) {
    *(undefined4 *)(param_1 + 0x54) = 0x400;
  }
  if (3 < uVar1) {
    *(int *)(param_1 + 0x54) = *(int *)(param_1 + 0x54) + 0x10000;
  }
  if (4 < uVar1) {
    *(int *)(param_1 + 0x54) = *(int *)(param_1 + 0x54) + 0x100000;
  }
  iVar4 = uVar3 + 1 + *(int *)(param_1 + 0x54);
  *(uint *)(param_1 + 0x50) = param_2;
  *(int *)(param_1 + 0x58) = iVar4;
  *(int *)(param_1 + 0x18) = iVar2;
  if (*(char *)(param_1 + 0x1d) != '\0') {
    iVar2 = iVar2 * 2;
  }
  iVar2 = iVar2 + iVar4;
  if ((*(int *)(param_1 + 0x24) == 0) || (*(int *)(param_1 + 0x460) != iVar2)) {
    FUN_100bd420();
    *(int *)(param_1 + 0x460) = iVar2;
    iVar2 = FUN_100bd460();
    *(int *)(param_1 + 0x24) = iVar2;
    if (iVar2 == 0) goto LAB_100bd5e5;
    *(int *)(param_1 + 0x28) = iVar2 + *(int *)(param_1 + 0x58) * 4;
  }
  return 1;
}

/* ---- 100bd600 FUN_100bd600  size=79  callers=2  [todo] ----
 */
void FUN_100bd600(void)

{
  int iVar1;
  int in_EAX;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  iVar1 = *(int *)(in_EAX + 4);
  uVar3 = *(int *)(in_EAX + 0x18) - *(int *)(in_EAX + 0x14);
  uVar2 = -iVar1 - 1U;
  if (uVar3 < -iVar1 - 1U) {
    uVar2 = uVar3;
  }
  uVar3 = *(int *)(in_EAX + 0xc) - iVar1;
  if (*(uint *)(in_EAX + 0x44) < uVar3) {
    uVar4 = uVar3 - *(uint *)(in_EAX + 0x44);
  }
  else {
    uVar4 = uVar3;
    if (uVar3 != 0) {
      uVar4 = 1;
    }
  }
  if (uVar4 < uVar2) {
    uVar2 = uVar4;
  }
  if (*(uint *)(in_EAX + 0x20) < uVar3) {
    uVar3 = *(uint *)(in_EAX + 0x20);
  }
  *(uint *)(in_EAX + 0x10) = uVar3;
  *(uint *)(in_EAX + 8) = iVar1 + uVar2;
  return;
}

/* ---- 100bd650 FUN_100bd650  size=65  callers=0  [todo] ----
 */
void FUN_100bd650(undefined4 *param_1,int param_2)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = param_1[0x16];
  puVar2 = (undefined4 *)param_1[9];
  if (iVar1 != 0) {
    for (; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar2 = 0;
      puVar2 = puVar2 + 1;
    }
  }
  *param_1 = param_1[0xd];
  param_1[3] = param_1[6];
  param_1[1] = param_1[6];
  param_1[5] = 0;
  param_1[0x17] = 0;
  *(undefined1 *)(param_1 + 7) = 0;
  if (param_2 != 0) {
    FUN_100bd1f0();
  }
  FUN_100bd600();
  return;
}

/* ---- 100bd6b0 FUN_100bd6b0  size=13  callers=1  [todo] ----
 */
uint FUN_100bd6b0(void)

{
  int in_ECX;
  
  return (*(int *)(in_ECX + 4) - *(int *)(in_ECX + 0x50)) - 1U & 0xfffffc00;
}

/* ---- 100bd6c0 FUN_100bd6c0  size=44  callers=1  [todo] ----
 */
void FUN_100bd6c0(uint param_1,int param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = 0;
  if (param_3 != 0) {
    do {
      uVar1 = *(uint *)(param_2 + uVar3 * 4);
      if (param_1 < uVar1) {
        iVar2 = uVar1 - param_1;
      }
      else {
        iVar2 = 0;
      }
      *(int *)(param_2 + uVar3 * 4) = iVar2;
      uVar3 = uVar3 + 1;
    } while (uVar3 < param_3);
  }
  return;
}

/* ---- 100bd6f0 FUN_100bd6f0  size=39  callers=1  [todo] ----
 */
void FUN_100bd6f0(void)

{
  undefined4 uVar1;
  int unaff_ESI;
  
  uVar1 = FUN_100bd6b0();
  FUN_100bd6c0(uVar1,*(undefined4 *)(unaff_ESI + 0x24),*(undefined4 *)(unaff_ESI + 0x460));
  FUN_100bd1d0();
  return;
}

/* ---- 100bd720 FUN_100bd720  size=66  callers=8  [todo] ----
 */
void FUN_100bd720(void)

{
  int in_EAX;
  
  if (*(int *)(in_EAX + 4) == -1) {
    FUN_100bd6f0();
  }
  if ((*(char *)(in_EAX + 0x1c) == '\0') &&
     (*(int *)(in_EAX + 0x44) == *(int *)(in_EAX + 0xc) - *(int *)(in_EAX + 4))) {
    FUN_100bd320();
  }
  if (*(int *)(in_EAX + 0x14) == *(int *)(in_EAX + 0x18)) {
    *(undefined4 *)(in_EAX + 0x14) = 0;
  }
  FUN_100bd600();
  return;
}

/* ---- 100bd770 FUN_100bd770  size=227  callers=1  [todo] ----
 */
uint * FUN_100bd770(uint param_1,int param_2,int param_3,char *param_4,int param_5,uint param_6,
                   uint param_7,int param_8,uint *param_9)

{
  uint in_EAX;
  uint uVar1;
  char *pcVar2;
  uint uVar3;
  char *pcVar4;
  
  *(int *)(param_5 + param_6 * 4) = param_2;
  do {
    do {
      if (param_8 == 0) {
        return param_9;
      }
      uVar1 = param_3 - param_2;
      param_8 = param_8 + -1;
      if (param_7 <= uVar1) {
        return param_9;
      }
      pcVar2 = param_4 + -uVar1;
      param_2 = *(int *)(param_5 + (((-(uint)(param_6 < uVar1) & param_7) - uVar1) + param_6) * 4);
    } while ((pcVar2[in_EAX] != param_4[in_EAX]) || (*pcVar2 != *param_4));
    uVar3 = 1;
    if (param_1 != 1) {
      pcVar4 = param_4;
      do {
        pcVar4 = pcVar4 + 1;
        if (pcVar4[(int)pcVar2 - (int)param_4] != *pcVar4) break;
        uVar3 = uVar3 + 1;
      } while (uVar3 != param_1);
    }
    if (in_EAX < uVar3) {
      *param_9 = uVar3;
      param_9[1] = uVar1 - 1;
      param_9 = param_9 + 2;
      in_EAX = uVar3;
      if (uVar3 == param_1) {
        return param_9;
      }
    }
  } while( true );
}

/* ---- 100bd860 FUN_100bd860  size=373  callers=3  [todo] ----
 */
uint * FUN_100bd860(uint param_1,int param_2,int param_3,int param_4,int param_5,uint param_6,
                   uint param_7,int param_8,uint *param_9,uint param_10)

{
  int *piVar1;
  int *piVar2;
  int *piVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  char *pcVar8;
  uint local_8;
  uint local_4;
  
  piVar1 = (int *)(param_5 + param_6 * 8);
  local_8 = 0;
  local_4 = 0;
  piVar3 = piVar1 + 1;
  while (param_8 != 0) {
    uVar6 = param_3 - param_2;
    param_8 = param_8 + -1;
    if (param_7 <= uVar6) break;
    piVar2 = (int *)(param_5 + (((-(uint)(param_6 < uVar6) & param_7) - uVar6) + param_6) * 8);
    iVar7 = param_4 - uVar6;
    uVar4 = local_8;
    if (local_4 <= local_8) {
      uVar4 = local_4;
    }
    uVar5 = uVar4;
    if (*(char *)(uVar4 + iVar7) == *(char *)(uVar4 + param_4)) {
      uVar5 = uVar4 + 1;
      if (((uVar5 != param_1) && (*(char *)(uVar5 + iVar7) == *(char *)(uVar5 + param_4))) &&
         (uVar5 = uVar4 + 2, uVar5 != param_1)) {
        pcVar8 = (char *)(uVar5 + param_4);
        do {
          if (pcVar8[iVar7 - param_4] != *pcVar8) break;
          uVar5 = uVar5 + 1;
          pcVar8 = pcVar8 + 1;
        } while (uVar5 != param_1);
      }
      if (param_10 < uVar5) {
        *param_9 = uVar5;
        param_9[1] = uVar6 - 1;
        param_9 = param_9 + 2;
        param_10 = uVar5;
        if (uVar5 == param_1) {
          *piVar1 = *piVar2;
          *piVar3 = piVar2[1];
          return param_9;
        }
      }
    }
    if (*(byte *)(uVar5 + iVar7) < *(byte *)(uVar5 + param_4)) {
      *piVar1 = param_2;
      piVar1 = piVar2 + 1;
      param_2 = *piVar1;
      local_4 = uVar5;
    }
    else {
      *piVar3 = param_2;
      param_2 = *piVar2;
      piVar3 = piVar2;
      local_8 = uVar5;
    }
  }
  *piVar1 = 0;
  *piVar3 = 0;
  return param_9;
}

/* ---- 100bd9e0 FUN_100bd9e0  size=301  callers=4  [todo] ----
 */
void FUN_100bd9e0(uint param_1,int param_2,int param_3,int param_4,int param_5,uint param_6,
                 uint param_7,int param_8)

{
  int *piVar1;
  int *piVar2;
  int *piVar3;
  uint uVar4;
  int iVar5;
  char *pcVar6;
  uint uVar7;
  uint local_8;
  uint local_4;
  
  piVar1 = (int *)(param_5 + param_6 * 8);
  local_8 = 0;
  local_4 = 0;
  piVar3 = piVar1 + 1;
  uVar7 = 0;
  while (param_8 != 0) {
    uVar4 = param_3 - param_2;
    param_8 = param_8 + -1;
    if (param_7 <= uVar4) break;
    piVar2 = (int *)(param_5 + (((-(uint)(param_6 < uVar4) & param_7) - uVar4) + param_6) * 8);
    iVar5 = param_4 - uVar4;
    uVar4 = uVar7;
    if (local_4 <= uVar7) {
      uVar4 = local_4;
    }
    if (*(char *)(uVar4 + iVar5) == *(char *)(uVar4 + param_4)) {
      uVar4 = uVar4 + 1;
      if (uVar4 == param_1) {
LAB_100bda81:
        *piVar1 = *piVar2;
        *piVar3 = piVar2[1];
        return;
      }
      pcVar6 = (char *)(uVar4 + param_4);
      while (pcVar6[iVar5 - param_4] == *pcVar6) {
        uVar4 = uVar4 + 1;
        pcVar6 = pcVar6 + 1;
        if (uVar4 == param_1) goto LAB_100bda81;
      }
      uVar7 = local_8;
      if (uVar4 == param_1) goto LAB_100bda81;
    }
    if (*(byte *)(uVar4 + iVar5) < *(byte *)(uVar4 + param_4)) {
      *piVar1 = param_2;
      param_2 = piVar2[1];
      piVar1 = piVar2 + 1;
      local_4 = uVar4;
    }
    else {
      *piVar3 = param_2;
      param_2 = *piVar2;
      piVar3 = piVar2;
      uVar7 = uVar4;
      local_8 = uVar4;
    }
  }
  *piVar1 = 0;
  *piVar3 = 0;
  return;
}

/* ---- 100bdb10 FUN_100bdb10  size=32  callers=7  [todo] ----
 */
void FUN_100bdb10(void)

{
  int iVar1;
  int *in_EAX;
  
  in_EAX[5] = in_EAX[5] + 1;
  iVar1 = in_EAX[1];
  *in_EAX = *in_EAX + 1;
  in_EAX[1] = iVar1 + 1;
  if (iVar1 + 1 == in_EAX[2]) {
    FUN_100bd720();
    return;
  }
  return;
}

/* ---- 100bdb30 FUN_100bdb30  size=138  callers=0  [todo] ----
 */
int FUN_100bdb30(int *param_1,int param_2)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  uVar2 = param_1[4];
  if (uVar2 < 2) {
    FUN_100bdb10();
    return 0;
  }
  piVar1 = (int *)(param_1[9] + (uint)*(ushort *)*param_1 * 4);
  iVar3 = *piVar1;
  *piVar1 = param_1[1];
  iVar4 = FUN_100bd860(uVar2,iVar3,param_1[1],*param_1,param_1[10],param_1[5],param_1[6],
                       param_1[0xc],param_2,1);
  iVar3 = param_1[1];
  param_1[5] = param_1[5] + 1;
  *param_1 = *param_1 + 1;
  param_1[1] = iVar3 + 1;
  if (iVar3 + 1 == param_1[2]) {
    FUN_100bd720();
  }
  return iVar4 - param_2 >> 2;
}

/* ---- 100bdc60 FUN_100bdc60  size=396  callers=0  [todo] ----
 */
int FUN_100bdc60(int *param_1,uint *param_2)

{
  uint uVar1;
  byte *pbVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  byte *pbVar9;
  
  uVar1 = param_1[4];
  if (uVar1 < 3) {
    FUN_100bdb10();
    return 0;
  }
  pbVar2 = (byte *)*param_1;
  uVar8 = ((uint)pbVar2[1] ^ param_1[*pbVar2 + 0x18]) & 0x3ff;
  iVar7 = param_1[9];
  uVar5 = ((uint)pbVar2[2] << 8 ^ (uint)pbVar2[1] ^ param_1[*pbVar2 + 0x18]) & param_1[0xb];
  iVar4 = param_1[1];
  uVar3 = *(undefined4 *)(iVar7 + 0x1000 + uVar5 * 4);
  uVar6 = iVar4 - *(int *)(iVar7 + uVar8 * 4);
  *(int *)(iVar7 + uVar8 * 4) = iVar4;
  *(int *)(iVar7 + 0x1000 + uVar5 * 4) = iVar4;
  iVar7 = 0;
  uVar5 = 2;
  if ((uVar6 < (uint)param_1[6]) && (pbVar2[-uVar6] == *pbVar2)) {
    for (pbVar9 = pbVar2 + 2; (pbVar9 != pbVar2 + uVar1 && (pbVar9[-uVar6] == *pbVar9));
        pbVar9 = pbVar9 + 1) {
    }
    uVar5 = (int)pbVar9 - (int)pbVar2;
    *param_2 = uVar5;
    param_2[1] = uVar6 - 1;
    iVar7 = 2;
    if (uVar5 == uVar1) {
      FUN_100bd9e0(uVar1,uVar3,param_1[1],*param_1,param_1[10],param_1[5],param_1[6],param_1[0xc]);
      iVar7 = param_1[1];
      param_1[5] = param_1[5] + 1;
      *param_1 = *param_1 + 1;
      param_1[1] = iVar7 + 1;
      if (iVar7 + 1 == param_1[2]) {
        FUN_100bd720();
      }
      return 2;
    }
  }
  iVar4 = FUN_100bd860(uVar1,uVar3,param_1[1],*param_1,param_1[10],param_1[5],param_1[6],
                       param_1[0xc],param_2 + iVar7,uVar5);
  iVar7 = param_1[1];
  param_1[5] = param_1[5] + 1;
  *param_1 = *param_1 + 1;
  param_1[1] = iVar7 + 1;
  if (iVar7 + 1 == param_1[2]) {
    FUN_100bd720();
  }
  return iVar4 - (int)param_2 >> 2;
}

/* ---- 100bddf0 FUN_100bddf0  size=446  callers=0  [todo] ----
 */
int FUN_100bddf0(int *param_1,undefined4 *param_2)

{
  uint uVar1;
  byte *pbVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  byte *pbVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  
  uVar1 = param_1[4];
  if (uVar1 < 4) {
    FUN_100bdb10();
    return 0;
  }
  pbVar2 = (byte *)*param_1;
  iVar11 = param_1[1];
  uVar5 = (uint)pbVar2[1] ^ param_1[*pbVar2 + 0x18] ^ (uint)pbVar2[2] << 8;
  uVar9 = ((uint)pbVar2[1] ^ param_1[*pbVar2 + 0x18]) & 0x3ff;
  uVar7 = (param_1[pbVar2[3] + 0x18] << 5 ^ uVar5) & param_1[0xb];
  iVar3 = param_1[9];
  uVar8 = iVar11 - *(int *)(iVar3 + uVar9 * 4);
  uVar5 = uVar5 & 0xffff;
  uVar10 = iVar11 - *(int *)(iVar3 + 0x1000 + uVar5 * 4);
  uVar4 = *(undefined4 *)(iVar3 + 0x41000 + uVar7 * 4);
  *(int *)(iVar3 + uVar9 * 4) = iVar11;
  *(int *)(iVar3 + 0x1000 + uVar5 * 4) = iVar11;
  *(int *)(iVar3 + 0x41000 + uVar7 * 4) = iVar11;
  uVar5 = 0;
  iVar11 = 0;
  if ((uVar8 < (uint)param_1[6]) && (pbVar2[-uVar8] == *pbVar2)) {
    uVar5 = 2;
    *param_2 = 2;
    param_2[1] = uVar8 - 1;
    iVar11 = 2;
  }
  if (((uVar8 != uVar10) && (uVar10 < (uint)param_1[6])) && (pbVar2[-uVar10] == *pbVar2)) {
    param_2[iVar11 + 1] = uVar10 - 1;
    uVar5 = 3;
    iVar11 = iVar11 + 2;
    uVar8 = uVar10;
  }
  if (iVar11 != 0) {
    for (pbVar6 = pbVar2 + uVar5; (pbVar6 != pbVar2 + uVar1 && (pbVar6[-uVar8] == *pbVar6));
        pbVar6 = pbVar6 + 1) {
    }
    uVar5 = (int)pbVar6 - (int)pbVar2;
    param_2[iVar11 + -2] = uVar5;
    if (uVar5 == uVar1) {
      FUN_100bd9e0(uVar1,uVar4,param_1[1],*param_1,param_1[10],param_1[5],param_1[6],param_1[0xc]);
      goto LAB_100bdf81;
    }
  }
  if (uVar5 < 3) {
    uVar5 = 3;
  }
  iVar11 = FUN_100bd860(uVar1,uVar4,param_1[1],*param_1,param_1[10],param_1[5],param_1[6],
                        param_1[0xc],param_2 + iVar11,uVar5);
  iVar11 = iVar11 - (int)param_2 >> 2;
LAB_100bdf81:
  iVar3 = param_1[1];
  param_1[1] = iVar3 + 1;
  param_1[5] = param_1[5] + 1;
  *param_1 = *param_1 + 1;
  if (iVar3 + 1 == param_1[2]) {
    FUN_100bd720();
  }
  return iVar11;
}

/* ---- 100bdfb0 FUN_100bdfb0  size=425  callers=0  [todo] ----
 */
int FUN_100bdfb0(int *param_1,undefined4 *param_2)

{
  uint uVar1;
  byte *pbVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  byte *pbVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  
  uVar1 = param_1[4];
  if (uVar1 < 4) {
    FUN_100bdb10();
    return 0;
  }
  pbVar2 = (byte *)*param_1;
  iVar5 = param_1[1];
  uVar4 = (uint)pbVar2[1] ^ param_1[*pbVar2 + 0x18] ^ (uint)pbVar2[2] << 8;
  uVar9 = ((uint)pbVar2[1] ^ param_1[*pbVar2 + 0x18]) & 0x3ff;
  uVar7 = (param_1[pbVar2[3] + 0x18] << 5 ^ uVar4) & param_1[0xb];
  iVar11 = param_1[9];
  uVar8 = iVar5 - *(int *)(iVar11 + uVar9 * 4);
  uVar4 = uVar4 & 0xffff;
  uVar10 = iVar5 - *(int *)(iVar11 + 0x1000 + uVar4 * 4);
  uVar3 = *(undefined4 *)(iVar11 + 0x41000 + uVar7 * 4);
  *(int *)(iVar11 + uVar9 * 4) = iVar5;
  *(int *)(iVar11 + 0x1000 + uVar4 * 4) = iVar5;
  *(int *)(iVar11 + 0x41000 + uVar7 * 4) = iVar5;
  iVar5 = 0;
  iVar11 = 0;
  if ((uVar8 < (uint)param_1[6]) && (pbVar2[-uVar8] == *pbVar2)) {
    iVar5 = 2;
    *param_2 = 2;
    param_2[1] = uVar8 - 1;
    iVar11 = 2;
  }
  if (((uVar8 != uVar10) && (uVar10 < (uint)param_1[6])) && (pbVar2[-uVar10] == *pbVar2)) {
    param_2[iVar11 + 1] = uVar10 - 1;
    iVar5 = 3;
    iVar11 = iVar11 + 2;
    uVar8 = uVar10;
  }
  if (iVar11 != 0) {
    for (pbVar6 = pbVar2 + iVar5; (pbVar6 != pbVar2 + uVar1 && (pbVar6[-uVar8] == *pbVar6));
        pbVar6 = pbVar6 + 1) {
    }
    param_2[iVar11 + -2] = (int)pbVar6 - (int)pbVar2;
    if ((int)pbVar6 - (int)pbVar2 == uVar1) {
      *(undefined4 *)(param_1[10] + param_1[5] * 4) = uVar3;
      goto LAB_100be12c;
    }
  }
  iVar5 = FUN_100bd770(uVar1,uVar3,param_1[1],*param_1,param_1[10],param_1[5],param_1[6],
                       param_1[0xc],param_2 + iVar11);
  iVar11 = iVar5 - (int)param_2 >> 2;
LAB_100be12c:
  iVar5 = param_1[1];
  param_1[1] = iVar5 + 1;
  param_1[5] = param_1[5] + 1;
  *param_1 = *param_1 + 1;
  if (iVar5 + 1 == param_1[2]) {
    FUN_100bd720();
  }
  return iVar11;
}

/* ---- 100be330 FUN_100be330  size=163  callers=0  [todo] ----
 */
void FUN_100be330(int *param_1,int param_2)

{
  byte bVar1;
  uint uVar2;
  byte *pbVar3;
  uint uVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  uint uVar8;
  
  do {
    uVar2 = param_1[4];
    if (uVar2 < 3) {
      FUN_100bdb10();
    }
    else {
      pbVar3 = (byte *)*param_1;
      uVar4 = param_1[*pbVar3 + 0x18];
      bVar1 = pbVar3[1];
      iVar5 = param_1[9];
      uVar8 = ((uint)pbVar3[2] << 8 ^ bVar1 ^ uVar4) & param_1[0xb];
      uVar6 = *(undefined4 *)(iVar5 + 0x1000 + uVar8 * 4);
      iVar7 = param_1[1];
      *(int *)(iVar5 + 0x1000 + uVar8 * 4) = iVar7;
      *(int *)(iVar5 + ((bVar1 ^ uVar4) & 0x3ff) * 4) = iVar7;
      FUN_100bd9e0(uVar2,uVar6,param_1[1],*param_1,param_1[10],param_1[5],param_1[6],param_1[0xc]);
      iVar5 = param_1[1];
      param_1[5] = param_1[5] + 1;
      *param_1 = *param_1 + 1;
      param_1[1] = iVar5 + 1;
      if (iVar5 + 1 == param_1[2]) {
        FUN_100bd720();
      }
    }
    param_2 = param_2 + -1;
  } while (param_2 != 0);
  return;
}

/* ---- 100be3e0 FUN_100be3e0  size=207  callers=0  [todo] ----
 */
void FUN_100be3e0(int *param_1,int param_2)

{
  byte bVar1;
  uint uVar2;
  byte *pbVar3;
  uint uVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  
  do {
    uVar2 = param_1[4];
    if (uVar2 < 4) {
      FUN_100bdb10();
    }
    else {
      pbVar3 = (byte *)*param_1;
      uVar4 = param_1[*pbVar3 + 0x18];
      bVar1 = pbVar3[1];
      uVar8 = bVar1 ^ uVar4 ^ (uint)pbVar3[2] << 8;
      iVar5 = param_1[9];
      uVar9 = (param_1[pbVar3[3] + 0x18] << 5 ^ uVar8) & param_1[0xb];
      uVar6 = *(undefined4 *)(iVar5 + 0x41000 + uVar9 * 4);
      iVar7 = param_1[1];
      *(int *)(iVar5 + 0x41000 + uVar9 * 4) = iVar7;
      *(int *)(iVar5 + 0x1000 + (uVar8 & 0xffff) * 4) = iVar7;
      *(int *)(iVar5 + ((bVar1 ^ uVar4) & 0x3ff) * 4) = iVar7;
      FUN_100bd9e0(uVar2,uVar6,param_1[1],*param_1,param_1[10],param_1[5],param_1[6],param_1[0xc]);
      iVar5 = param_1[1];
      param_1[5] = param_1[5] + 1;
      *param_1 = *param_1 + 1;
      param_1[1] = iVar5 + 1;
      if (iVar5 + 1 == param_1[2]) {
        FUN_100bd720();
      }
    }
    param_2 = param_2 + -1;
  } while (param_2 != 0);
  return;
}

/* ---- 100be4c0 FUN_100be4c0  size=171  callers=0  [todo] ----
 */
void FUN_100be4c0(int *param_1,int param_2)

{
  byte bVar1;
  byte *pbVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  uint uVar7;
  uint uVar8;
  
  do {
    if ((uint)param_1[4] < 4) {
      FUN_100bdb10();
    }
    else {
      pbVar2 = (byte *)*param_1;
      uVar3 = param_1[*pbVar2 + 0x18];
      bVar1 = pbVar2[1];
      iVar4 = param_1[1];
      uVar7 = bVar1 ^ uVar3 ^ (uint)pbVar2[2] << 8;
      uVar8 = (param_1[pbVar2[3] + 0x18] << 5 ^ uVar7) & param_1[0xb];
      iVar5 = param_1[9];
      uVar6 = *(undefined4 *)(iVar5 + 0x41000 + uVar8 * 4);
      *(int *)(iVar5 + 0x41000 + uVar8 * 4) = iVar4;
      *(int *)(iVar5 + 0x1000 + (uVar7 & 0xffff) * 4) = iVar4;
      *(int *)(iVar5 + ((bVar1 ^ uVar3) & 0x3ff) * 4) = iVar4;
      *(undefined4 *)(param_1[10] + param_1[5] * 4) = uVar6;
      iVar4 = param_1[1];
      param_1[5] = param_1[5] + 1;
      *param_1 = *param_1 + 1;
      param_1[1] = iVar4 + 1;
      if (iVar4 + 1 == param_1[2]) {
        FUN_100bd720();
      }
    }
    param_2 = param_2 + -1;
  } while (param_2 != 0);
  return;
}

/* ---- 100be5f0 FUN_100be5f0  size=108  callers=1  [todo] ----
 */
void FUN_100be5f0(int param_1,undefined4 *param_2)

{
  *param_2 = &LAB_100bd6a0;
  param_2[1] = &LAB_100bd1c0;
  param_2[2] = &LAB_100bd1b0;
  if (*(char *)(param_1 + 0x1d) == '\0') {
    param_2[3] = FUN_100bdfb0;
    param_2[4] = FUN_100be4c0;
    return;
  }
  if (*(int *)(param_1 + 0x48) == 2) {
    param_2[3] = FUN_100bdb30;
    param_2[4] = &LAB_100be200;
    return;
  }
  if (*(int *)(param_1 + 0x48) == 3) {
    param_2[3] = FUN_100bdc60;
    param_2[4] = FUN_100be330;
    return;
  }
  param_2[3] = FUN_100bddf0;
  param_2[4] = FUN_100be3e0;
  return;
}

/* ---- 100be660 FUN_100be660  size=5270  callers=1  [todo] ----
 */
undefined4 FUN_100be660(undefined4 *param_1,uint param_2,byte *param_3)

{
  short *psVar1;
  undefined1 *puVar2;
  ushort uVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  undefined4 uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  int iVar12;
  uint uVar13;
  int iVar14;
  ushort *puVar15;
  undefined1 *puVar16;
  uint uVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  int iVar22;
  byte *local_4c;
  int local_40;
  uint local_3c;
  uint local_38;
  uint local_34;
  int local_2c;
  uint local_28;
  uint local_1c;
  uint local_18;
  uint local_14;
  byte local_c;
  
  local_28 = param_1[0xe];
  iVar4 = param_1[4];
  local_1c = param_1[0xf];
  local_18 = param_1[0x10];
  local_14 = param_1[0x11];
  uVar5 = param_1[2];
  uVar6 = param_1[1];
  iVar7 = param_1[5];
  local_38 = param_1[9];
  uVar8 = *param_1;
  uVar9 = param_1[10];
  local_34 = param_1[0xb];
  local_4c = (byte *)param_1[6];
  local_3c = param_1[0xd];
  uVar10 = param_1[0xc];
  uVar11 = param_1[7];
  uVar21 = param_1[8];
  local_2c = 0;
  do {
    uVar18 = local_14;
    uVar17 = local_34 & (1 << ((byte)uVar5 & 0x1f)) - 1U;
    puVar15 = (ushort *)(iVar4 + (local_3c * 0x10 + uVar17) * 2);
    uVar3 = *puVar15;
    if (uVar11 < 0x1000000) {
      uVar21 = uVar21 << 8 | (uint)*local_4c;
      uVar11 = uVar11 << 8;
      local_4c = local_4c + 1;
    }
    uVar19 = (uVar11 >> 0xb) * (uint)uVar3;
    if (uVar21 < uVar19) {
      *puVar15 = (short)(0x800 - uVar3 >> 5) + uVar3;
      iVar22 = iVar4 + 0xe6c;
      if ((local_34 != 0) || (uVar10 != 0)) {
        uVar11 = local_38;
        if (local_38 == 0) {
          uVar11 = uVar9;
        }
        local_c = (byte)uVar8;
        iVar22 = iVar22 + ((uint)(*(byte *)((uVar11 - 1) + iVar7) >> (8 - local_c & 0x1f)) +
                          ((local_34 & (1 << ((byte)uVar6 & 0x1f)) - 1U) << (local_c & 0x1f))) *
                          0x600;
      }
      local_34 = local_34 + 1;
      if (local_3c < 7) {
        uVar11 = local_3c;
        if (3 < local_3c) {
          uVar11 = 3;
        }
        local_3c = local_3c - uVar11;
        uVar3 = *(ushort *)(iVar22 + 2);
        if (uVar19 < 0x1000000) {
          uVar19 = uVar19 * 0x100;
          uVar21 = uVar21 << 8 | (uint)*local_4c;
          local_4c = local_4c + 1;
        }
        uVar11 = (uVar19 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar11) {
          *(ushort *)(iVar22 + 2) = (short)(0x800 - uVar3 >> 5) + uVar3;
          iVar12 = 2;
          uVar19 = uVar11;
        }
        else {
          uVar19 = uVar19 - uVar11;
          uVar21 = uVar21 - uVar11;
          *(ushort *)(iVar22 + 2) = uVar3 - (uVar3 >> 5);
          iVar12 = 3;
        }
        iVar12 = iVar12 * 2;
        uVar3 = *(ushort *)(iVar22 + iVar12);
        if (uVar19 < 0x1000000) {
          uVar19 = uVar19 << 8;
          uVar21 = uVar21 << 8 | (uint)*local_4c;
          local_4c = local_4c + 1;
        }
        uVar11 = (uVar19 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar11) {
          *(ushort *)(iVar22 + iVar12) = (short)(0x800 - uVar3 >> 5) + uVar3;
          uVar19 = uVar11;
        }
        else {
          uVar19 = uVar19 - uVar11;
          uVar21 = uVar21 - uVar11;
          *(ushort *)(iVar22 + iVar12) = uVar3 - (uVar3 >> 5);
          iVar12 = iVar12 + 1;
        }
        iVar12 = iVar12 * 2;
        uVar3 = *(ushort *)(iVar22 + iVar12);
        if (uVar19 < 0x1000000) {
          uVar19 = uVar19 << 8;
          uVar21 = uVar21 << 8 | (uint)*local_4c;
          local_4c = local_4c + 1;
        }
        uVar11 = (uVar19 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar11) {
          *(ushort *)(iVar22 + iVar12) = (short)(0x800 - uVar3 >> 5) + uVar3;
          uVar19 = uVar11;
        }
        else {
          uVar19 = uVar19 - uVar11;
          uVar21 = uVar21 - uVar11;
          *(ushort *)(iVar22 + iVar12) = uVar3 - (uVar3 >> 5);
          iVar12 = iVar12 + 1;
        }
        iVar12 = iVar12 * 2;
        uVar3 = *(ushort *)(iVar22 + iVar12);
        if (uVar19 < 0x1000000) {
          uVar19 = uVar19 << 8;
          uVar21 = uVar21 << 8 | (uint)*local_4c;
          local_4c = local_4c + 1;
        }
        uVar11 = (uVar19 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar11) {
          *(ushort *)(iVar22 + iVar12) = (short)(0x800 - uVar3 >> 5) + uVar3;
          uVar19 = uVar11;
        }
        else {
          uVar19 = uVar19 - uVar11;
          uVar21 = uVar21 - uVar11;
          *(ushort *)(iVar22 + iVar12) = uVar3 - (uVar3 >> 5);
          iVar12 = iVar12 + 1;
        }
        iVar12 = iVar12 * 2;
        uVar3 = *(ushort *)(iVar22 + iVar12);
        if (uVar19 < 0x1000000) {
          uVar19 = uVar19 << 8;
          uVar21 = uVar21 << 8 | (uint)*local_4c;
          local_4c = local_4c + 1;
        }
        uVar11 = (uVar19 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar11) {
          *(ushort *)(iVar22 + iVar12) = (short)(0x800 - uVar3 >> 5) + uVar3;
          uVar19 = uVar11;
        }
        else {
          uVar19 = uVar19 - uVar11;
          uVar21 = uVar21 - uVar11;
          *(ushort *)(iVar22 + iVar12) = uVar3 - (uVar3 >> 5);
          iVar12 = iVar12 + 1;
        }
        iVar12 = iVar12 * 2;
        uVar3 = *(ushort *)(iVar22 + iVar12);
        if (uVar19 < 0x1000000) {
          uVar19 = uVar19 << 8;
          uVar21 = uVar21 << 8 | (uint)*local_4c;
          local_4c = local_4c + 1;
        }
        uVar11 = (uVar19 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar11) {
          *(ushort *)(iVar22 + iVar12) = (short)(0x800 - uVar3 >> 5) + uVar3;
          uVar19 = uVar11;
        }
        else {
          uVar19 = uVar19 - uVar11;
          uVar21 = uVar21 - uVar11;
          *(ushort *)(iVar22 + iVar12) = uVar3 - (uVar3 >> 5);
          iVar12 = iVar12 + 1;
        }
        iVar12 = iVar12 * 2;
        uVar3 = *(ushort *)(iVar22 + iVar12);
        if (uVar19 < 0x1000000) {
          uVar19 = uVar19 << 8;
          uVar21 = uVar21 << 8 | (uint)*local_4c;
          local_4c = local_4c + 1;
        }
        uVar11 = (uVar19 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar11) {
          *(ushort *)(iVar22 + iVar12) = (short)(0x800 - uVar3 >> 5) + uVar3;
          uVar19 = uVar11;
        }
        else {
          uVar19 = uVar19 - uVar11;
          uVar21 = uVar21 - uVar11;
          *(ushort *)(iVar22 + iVar12) = uVar3 - (uVar3 >> 5);
          iVar12 = iVar12 + 1;
        }
        iVar12 = iVar12 * 2;
        uVar3 = *(ushort *)(iVar22 + iVar12);
        if (uVar19 < 0x1000000) {
          uVar19 = uVar19 << 8;
          uVar21 = uVar21 << 8 | (uint)*local_4c;
          local_4c = local_4c + 1;
        }
        uVar11 = (uVar19 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar11) {
          *(ushort *)(iVar22 + iVar12) = (short)(0x800 - uVar3 >> 5) + uVar3;
          *(char *)(local_38 + iVar7) = (char)iVar12;
          local_38 = local_38 + 1;
        }
        else {
          uVar21 = uVar21 - uVar11;
          *(ushort *)(iVar22 + iVar12) = uVar3 - (uVar3 >> 5);
          *(char *)(local_38 + iVar7) = (char)iVar12 + '\x01';
          local_38 = local_38 + 1;
          uVar11 = uVar19 - uVar11;
        }
      }
      else {
        local_3c = local_3c - ((-(uint)(local_3c < 10) & 0xfffffffd) + 6);
        uVar13 = (uint)*(byte *)(((-(uint)(local_38 < local_28) & uVar9) - local_28) + local_38 +
                                iVar7);
        uVar18 = uVar13 & 0x80;
        uVar17 = uVar18 * 2;
        uVar3 = *(ushort *)(iVar22 + 0x202 + uVar18 * 4);
        if (uVar19 < 0x1000000) {
          uVar19 = uVar19 * 0x100;
          uVar21 = uVar21 << 8 | (uint)*local_4c;
          local_4c = local_4c + 1;
        }
        uVar20 = (uVar19 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar20) {
          *(ushort *)(iVar22 + 0x202 + uVar18 * 4) = (short)(0x800 - uVar3 >> 5) + uVar3;
          iVar12 = 2;
          uVar17 = ~uVar17;
          uVar11 = uVar20;
        }
        else {
          uVar11 = uVar19 - uVar20;
          uVar21 = uVar21 - uVar20;
          *(ushort *)(iVar22 + 0x202 + uVar18 * 4) = uVar3 - (uVar3 >> 5);
          iVar12 = 3;
        }
        uVar17 = uVar17 & 0x100;
        uVar18 = uVar17 & uVar13 << 2;
        puVar15 = (ushort *)(iVar22 + (uVar18 + uVar17 + iVar12) * 2);
        uVar3 = *puVar15;
        if (uVar11 < 0x1000000) {
          uVar21 = uVar21 << 8 | (uint)*local_4c;
          uVar11 = uVar11 << 8;
          local_4c = local_4c + 1;
        }
        uVar19 = (uVar11 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar19) {
          *puVar15 = (short)(0x800 - uVar3 >> 5) + uVar3;
          iVar12 = iVar12 * 2;
          uVar18 = ~uVar18;
          uVar11 = uVar19;
        }
        else {
          uVar11 = uVar11 - uVar19;
          uVar21 = uVar21 - uVar19;
          *puVar15 = uVar3 - (uVar3 >> 5);
          iVar12 = iVar12 * 2 + 1;
        }
        uVar17 = uVar17 & uVar18;
        uVar18 = uVar17 & uVar13 << 3;
        puVar15 = (ushort *)(iVar22 + (uVar18 + uVar17 + iVar12) * 2);
        uVar3 = *puVar15;
        if (uVar11 < 0x1000000) {
          uVar21 = uVar21 << 8 | (uint)*local_4c;
          uVar11 = uVar11 << 8;
          local_4c = local_4c + 1;
        }
        uVar19 = (uVar11 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar19) {
          *puVar15 = (short)(0x800 - uVar3 >> 5) + uVar3;
          iVar12 = iVar12 * 2;
          uVar18 = ~uVar18;
          uVar11 = uVar19;
        }
        else {
          uVar11 = uVar11 - uVar19;
          uVar21 = uVar21 - uVar19;
          *puVar15 = uVar3 - (uVar3 >> 5);
          iVar12 = iVar12 * 2 + 1;
        }
        uVar17 = uVar17 & uVar18;
        uVar18 = uVar17 & uVar13 << 4;
        puVar15 = (ushort *)(iVar22 + (uVar18 + uVar17 + iVar12) * 2);
        uVar3 = *puVar15;
        if (uVar11 < 0x1000000) {
          uVar21 = uVar21 << 8 | (uint)*local_4c;
          uVar11 = uVar11 << 8;
          local_4c = local_4c + 1;
        }
        uVar19 = (uVar11 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar19) {
          *puVar15 = (short)(0x800 - uVar3 >> 5) + uVar3;
          iVar12 = iVar12 * 2;
          uVar18 = ~uVar18;
          uVar11 = uVar19;
        }
        else {
          uVar11 = uVar11 - uVar19;
          uVar21 = uVar21 - uVar19;
          *puVar15 = uVar3 - (uVar3 >> 5);
          iVar12 = iVar12 * 2 + 1;
        }
        uVar17 = uVar17 & uVar18;
        uVar18 = uVar17 & uVar13 << 5;
        puVar15 = (ushort *)(iVar22 + (uVar18 + uVar17 + iVar12) * 2);
        uVar3 = *puVar15;
        if (uVar11 < 0x1000000) {
          uVar21 = uVar21 << 8 | (uint)*local_4c;
          uVar11 = uVar11 << 8;
          local_4c = local_4c + 1;
        }
        uVar19 = (uVar11 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar19) {
          *puVar15 = (short)(0x800 - uVar3 >> 5) + uVar3;
          iVar12 = iVar12 * 2;
          uVar18 = ~uVar18;
          uVar11 = uVar19;
        }
        else {
          uVar11 = uVar11 - uVar19;
          uVar21 = uVar21 - uVar19;
          *puVar15 = uVar3 - (uVar3 >> 5);
          iVar12 = iVar12 * 2 + 1;
        }
        uVar17 = uVar17 & uVar18;
        uVar18 = uVar17 & uVar13 << 6;
        puVar15 = (ushort *)(iVar22 + (uVar18 + uVar17 + iVar12) * 2);
        uVar3 = *puVar15;
        if (uVar11 < 0x1000000) {
          uVar21 = uVar21 << 8 | (uint)*local_4c;
          uVar11 = uVar11 << 8;
          local_4c = local_4c + 1;
        }
        uVar19 = (uVar11 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar19) {
          *puVar15 = (short)(0x800 - uVar3 >> 5) + uVar3;
          iVar12 = iVar12 * 2;
          uVar18 = ~uVar18;
          uVar11 = uVar19;
        }
        else {
          uVar11 = uVar11 - uVar19;
          uVar21 = uVar21 - uVar19;
          *puVar15 = uVar3 - (uVar3 >> 5);
          iVar12 = iVar12 * 2 + 1;
        }
        uVar17 = uVar17 & uVar18;
        uVar18 = uVar17 & uVar13 * 0x80;
        puVar15 = (ushort *)(iVar22 + (uVar18 + uVar17 + iVar12) * 2);
        uVar3 = *puVar15;
        if (uVar11 < 0x1000000) {
          uVar21 = uVar21 << 8 | (uint)*local_4c;
          uVar11 = uVar11 << 8;
          local_4c = local_4c + 1;
        }
        uVar19 = (uVar11 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar19) {
          *puVar15 = (short)(0x800 - uVar3 >> 5) + uVar3;
          iVar12 = iVar12 * 2;
          uVar18 = ~uVar18;
          uVar11 = uVar19;
        }
        else {
          uVar11 = uVar11 - uVar19;
          uVar21 = uVar21 - uVar19;
          *puVar15 = uVar3 - (uVar3 >> 5);
          iVar12 = iVar12 * 2 + 1;
        }
        iVar14 = (uVar13 * 0x100 & uVar17 & uVar18) + (uVar17 & uVar18) + iVar12;
        uVar3 = *(ushort *)(iVar22 + iVar14 * 2);
        psVar1 = (short *)(iVar22 + iVar14 * 2);
        if (uVar11 < 0x1000000) {
          uVar11 = uVar11 << 8;
          uVar21 = uVar21 << 8 | (uint)*local_4c;
          local_4c = local_4c + 1;
        }
        uVar18 = (uVar11 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar18) {
          *psVar1 = (short)(0x800 - uVar3 >> 5) + uVar3;
          *(char *)(local_38 + iVar7) = (char)iVar12 * '\x02';
          local_38 = local_38 + 1;
          uVar11 = uVar18;
        }
        else {
          uVar11 = uVar11 - uVar18;
          uVar21 = uVar21 - uVar18;
          *psVar1 = uVar3 - (uVar3 >> 5);
          *(char *)(local_38 + iVar7) = (char)iVar12 * '\x02' + '\x01';
          local_38 = local_38 + 1;
        }
      }
    }
    else {
      uVar11 = uVar11 - uVar19;
      uVar21 = uVar21 - uVar19;
      *puVar15 = uVar3 - (uVar3 >> 5);
      uVar3 = *(ushort *)(iVar4 + 0x180 + local_3c * 2);
      if (uVar11 < 0x1000000) {
        uVar11 = uVar11 * 0x100;
        uVar21 = uVar21 * 0x100 | (uint)*local_4c;
        local_4c = local_4c + 1;
      }
      uVar19 = (uVar11 >> 0xb) * (uint)uVar3;
      if (uVar21 < uVar19) {
        *(ushort *)(iVar4 + 0x180 + local_3c * 2) = (short)(0x800 - uVar3 >> 5) + uVar3;
        local_3c = local_3c + 0xc;
        puVar15 = (ushort *)(iVar4 + 0x664);
      }
      else {
        uVar11 = uVar11 - uVar19;
        uVar21 = uVar21 - uVar19;
        *(ushort *)(iVar4 + 0x180 + local_3c * 2) = uVar3 - (uVar3 >> 5);
        if ((uVar10 == 0) && (local_34 == 0)) {
          return 1;
        }
        uVar3 = *(ushort *)(iVar4 + 0x198 + local_3c * 2);
        if (uVar11 < 0x1000000) {
          uVar21 = uVar21 * 0x100 | (uint)*local_4c;
          uVar11 = uVar11 * 0x100;
          local_4c = local_4c + 1;
        }
        uVar19 = (uVar11 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar19) {
          *(ushort *)(iVar4 + 0x198 + local_3c * 2) = (short)(0x800 - uVar3 >> 5) + uVar3;
          puVar15 = (ushort *)(iVar4 + ((local_3c + 0xf) * 0x10 + uVar17) * 2);
          uVar3 = *puVar15;
          if (uVar19 < 0x1000000) {
            uVar19 = uVar19 * 0x100;
            uVar21 = uVar21 << 8 | (uint)*local_4c;
            local_4c = local_4c + 1;
          }
          uVar11 = (uVar19 >> 0xb) * (uint)uVar3;
          if (uVar21 < uVar11) {
            *puVar15 = (short)(0x800 - uVar3 >> 5) + uVar3;
            *(undefined1 *)(local_38 + iVar7) =
                 *(undefined1 *)
                  (((-(uint)(local_38 < local_28) & uVar9) - local_28) + local_38 + iVar7);
            local_38 = local_38 + 1;
            local_34 = local_34 + 1;
            local_3c = (-(uint)(local_3c < 7) & 0xfffffffe) + 0xb;
            goto LAB_100bfa2c;
          }
          uVar19 = uVar19 - uVar11;
          uVar21 = uVar21 - uVar11;
          *puVar15 = uVar3 - (uVar3 >> 5);
        }
        else {
          uVar11 = uVar11 - uVar19;
          uVar21 = uVar21 - uVar19;
          *(ushort *)(iVar4 + 0x198 + local_3c * 2) = uVar3 - (uVar3 >> 5);
          uVar3 = *(ushort *)(iVar4 + 0x1b0 + local_3c * 2);
          if (uVar11 < 0x1000000) {
            uVar21 = uVar21 * 0x100 | (uint)*local_4c;
            uVar11 = uVar11 * 0x100;
            local_4c = local_4c + 1;
          }
          uVar19 = (uVar11 >> 0xb) * (uint)uVar3;
          if (uVar21 < uVar19) {
            *(ushort *)(iVar4 + 0x1b0 + local_3c * 2) = (short)(0x800 - uVar3 >> 5) + uVar3;
            uVar18 = local_1c;
          }
          else {
            uVar11 = uVar11 - uVar19;
            uVar21 = uVar21 - uVar19;
            *(ushort *)(iVar4 + 0x1b0 + local_3c * 2) = uVar3 - (uVar3 >> 5);
            uVar3 = *(ushort *)(iVar4 + 0x1c8 + local_3c * 2);
            if (uVar11 < 0x1000000) {
              uVar21 = uVar21 * 0x100 | (uint)*local_4c;
              uVar11 = uVar11 * 0x100;
              local_4c = local_4c + 1;
            }
            uVar13 = (uVar11 >> 0xb) * (uint)uVar3;
            if (uVar21 < uVar13) {
              *(ushort *)(iVar4 + 0x1c8 + local_3c * 2) = (short)(0x800 - uVar3 >> 5) + uVar3;
              uVar19 = uVar13;
              uVar18 = local_18;
            }
            else {
              uVar19 = uVar11 - uVar13;
              uVar21 = uVar21 - uVar13;
              *(ushort *)(iVar4 + 0x1c8 + local_3c * 2) = uVar3 - (uVar3 >> 5);
              local_14 = local_18;
            }
            local_18 = local_1c;
          }
          local_1c = local_28;
          local_28 = uVar18;
        }
        local_3c = (-(uint)(local_3c < 7) & 0xfffffffd) + 0xb;
        puVar15 = (ushort *)(iVar4 + 0xa68);
      }
      uVar18 = local_1c;
      uVar3 = *puVar15;
      if (uVar19 < 0x1000000) {
        uVar19 = uVar19 << 8;
        uVar21 = uVar21 << 8 | (uint)*local_4c;
        local_4c = local_4c + 1;
      }
      uVar11 = (uVar19 >> 0xb) * (uint)uVar3;
      if (uVar21 < uVar11) {
        *puVar15 = (short)(0x800 - uVar3 >> 5) + uVar3;
        uVar3 = puVar15[uVar17 * 8 + 3];
        if (uVar11 < 0x1000000) {
          uVar11 = uVar11 * 0x100;
          uVar21 = uVar21 << 8 | (uint)*local_4c;
          local_4c = local_4c + 1;
        }
        uVar19 = (uVar11 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar19) {
          puVar15[uVar17 * 8 + 3] = (short)(0x800 - uVar3 >> 5) + uVar3;
          iVar22 = 2;
          uVar11 = uVar19;
        }
        else {
          uVar11 = uVar11 - uVar19;
          uVar21 = uVar21 - uVar19;
          puVar15[uVar17 * 8 + 3] = uVar3 - (uVar3 >> 5);
          iVar22 = 3;
        }
        iVar12 = iVar22 * 2;
        uVar3 = puVar15[uVar17 * 8 + iVar22 + 2];
        if (uVar11 < 0x1000000) {
          uVar11 = uVar11 << 8;
          uVar21 = uVar21 << 8 | (uint)*local_4c;
          local_4c = local_4c + 1;
        }
        uVar19 = (uVar11 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar19) {
          puVar15[uVar17 * 8 + iVar22 + 2] = (short)(0x800 - uVar3 >> 5) + uVar3;
          uVar11 = uVar19;
        }
        else {
          uVar11 = uVar11 - uVar19;
          uVar21 = uVar21 - uVar19;
          puVar15[uVar17 * 8 + iVar22 + 2] = uVar3 - (uVar3 >> 5);
          iVar12 = iVar12 + 1;
        }
        uVar3 = puVar15[uVar17 * 8 + iVar12 + 2];
        if (uVar11 < 0x1000000) {
          uVar11 = uVar11 << 8;
          uVar21 = uVar21 << 8 | (uint)*local_4c;
          local_4c = local_4c + 1;
        }
        uVar13 = (uVar11 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar13) {
          puVar15[uVar17 * 8 + iVar12 + 2] = (short)(0x800 - uVar3 >> 5) + uVar3;
          uVar19 = iVar12 * 2 - 8;
          uVar11 = uVar13;
        }
        else {
          uVar11 = uVar11 - uVar13;
          uVar21 = uVar21 - uVar13;
          puVar15[uVar17 * 8 + iVar12 + 2] = uVar3 - (uVar3 >> 5);
          uVar19 = iVar12 * 2 - 7;
        }
      }
      else {
        uVar19 = uVar19 - uVar11;
        uVar21 = uVar21 - uVar11;
        *puVar15 = uVar3 - (uVar3 >> 5);
        uVar3 = puVar15[1];
        if (uVar19 < 0x1000000) {
          uVar19 = uVar19 * 0x100;
          uVar21 = uVar21 * 0x100 | (uint)*local_4c;
          local_4c = local_4c + 1;
        }
        uVar13 = (uVar19 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar13) {
          puVar15[1] = (short)(0x800 - uVar3 >> 5) + uVar3;
          uVar3 = puVar15[uVar17 * 8 + 0x83];
          if (uVar13 < 0x1000000) {
            uVar13 = uVar13 * 0x100;
            uVar21 = uVar21 << 8 | (uint)*local_4c;
            local_4c = local_4c + 1;
          }
          uVar11 = (uVar13 >> 0xb) * (uint)uVar3;
          if (uVar21 < uVar11) {
            puVar15[uVar17 * 8 + 0x83] = (short)(0x800 - uVar3 >> 5) + uVar3;
            iVar22 = 2;
            uVar13 = uVar11;
          }
          else {
            uVar13 = uVar13 - uVar11;
            uVar21 = uVar21 - uVar11;
            puVar15[uVar17 * 8 + 0x83] = uVar3 - (uVar3 >> 5);
            iVar22 = 3;
          }
          iVar12 = iVar22 * 2;
          uVar3 = puVar15[uVar17 * 8 + iVar22 + 0x82];
          if (uVar13 < 0x1000000) {
            uVar13 = uVar13 << 8;
            uVar21 = uVar21 << 8 | (uint)*local_4c;
            local_4c = local_4c + 1;
          }
          uVar11 = (uVar13 >> 0xb) * (uint)uVar3;
          if (uVar21 < uVar11) {
            puVar15[uVar17 * 8 + iVar22 + 0x82] = (short)(0x800 - uVar3 >> 5) + uVar3;
            uVar13 = uVar11;
          }
          else {
            uVar13 = uVar13 - uVar11;
            uVar21 = uVar21 - uVar11;
            puVar15[uVar17 * 8 + iVar22 + 0x82] = uVar3 - (uVar3 >> 5);
            iVar12 = iVar12 + 1;
          }
          uVar19 = iVar12 * 2;
          uVar3 = puVar15[uVar17 * 8 + iVar12 + 0x82];
          if (uVar13 < 0x1000000) {
            uVar13 = uVar13 << 8;
            uVar21 = uVar21 << 8 | (uint)*local_4c;
            local_4c = local_4c + 1;
          }
          uVar11 = (uVar13 >> 0xb) * (uint)uVar3;
          if (uVar21 < uVar11) {
            puVar15[uVar17 * 8 + iVar12 + 0x82] = (short)(0x800 - uVar3 >> 5) + uVar3;
          }
          else {
            uVar21 = uVar21 - uVar11;
            puVar15[uVar17 * 8 + iVar12 + 0x82] = uVar3 - (uVar3 >> 5);
            uVar19 = uVar19 + 1;
            uVar11 = uVar13 - uVar11;
          }
        }
        else {
          uVar11 = uVar19 - uVar13;
          uVar21 = uVar21 - uVar13;
          puVar15[1] = uVar3 - (uVar3 >> 5);
          uVar17 = 1;
          do {
            uVar19 = uVar17 * 2;
            uVar3 = puVar15[uVar17 + 0x102];
            if (uVar11 < 0x1000000) {
              uVar11 = uVar11 << 8;
              uVar21 = uVar21 << 8 | (uint)*local_4c;
              local_4c = local_4c + 1;
            }
            uVar13 = (uVar11 >> 0xb) * (uint)uVar3;
            if (uVar21 < uVar13) {
              puVar15[uVar17 + 0x102] = (short)(0x800 - uVar3 >> 5) + uVar3;
              uVar11 = uVar13;
            }
            else {
              uVar11 = uVar11 - uVar13;
              uVar21 = uVar21 - uVar13;
              puVar15[uVar17 + 0x102] = uVar3 - (uVar3 >> 5);
              uVar19 = uVar19 + 1;
            }
            uVar17 = uVar19;
          } while (uVar19 < 0x100);
          uVar19 = uVar19 - 0xf0;
        }
      }
      if (0xb < local_3c) {
        uVar17 = uVar19;
        if (3 < uVar19) {
          uVar17 = 3;
        }
        iVar22 = uVar17 * 0x80 + 0x360 + iVar4;
        uVar3 = *(ushort *)(iVar22 + 2);
        if (uVar11 < 0x1000000) {
          uVar11 = uVar11 << 8;
          uVar21 = uVar21 << 8 | (uint)*local_4c;
          local_4c = local_4c + 1;
        }
        uVar17 = (uVar11 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar17) {
          *(ushort *)(iVar22 + 2) = (short)(0x800 - uVar3 >> 5) + uVar3;
          iVar12 = 2;
          uVar11 = uVar17;
        }
        else {
          uVar11 = uVar11 - uVar17;
          uVar21 = uVar21 - uVar17;
          *(ushort *)(iVar22 + 2) = uVar3 - (uVar3 >> 5);
          iVar12 = 3;
        }
        iVar12 = iVar12 * 2;
        uVar3 = *(ushort *)(iVar22 + iVar12);
        if (uVar11 < 0x1000000) {
          uVar11 = uVar11 << 8;
          uVar21 = uVar21 << 8 | (uint)*local_4c;
          local_4c = local_4c + 1;
        }
        uVar17 = (uVar11 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar17) {
          *(ushort *)(iVar22 + iVar12) = (short)(0x800 - uVar3 >> 5) + uVar3;
          uVar11 = uVar17;
        }
        else {
          uVar11 = uVar11 - uVar17;
          uVar21 = uVar21 - uVar17;
          *(ushort *)(iVar22 + iVar12) = uVar3 - (uVar3 >> 5);
          iVar12 = iVar12 + 1;
        }
        iVar12 = iVar12 * 2;
        uVar3 = *(ushort *)(iVar22 + iVar12);
        if (uVar11 < 0x1000000) {
          uVar11 = uVar11 << 8;
          uVar21 = uVar21 << 8 | (uint)*local_4c;
          local_4c = local_4c + 1;
        }
        uVar17 = (uVar11 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar17) {
          *(ushort *)(iVar22 + iVar12) = (short)(0x800 - uVar3 >> 5) + uVar3;
          uVar11 = uVar17;
        }
        else {
          uVar11 = uVar11 - uVar17;
          uVar21 = uVar21 - uVar17;
          *(ushort *)(iVar22 + iVar12) = uVar3 - (uVar3 >> 5);
          iVar12 = iVar12 + 1;
        }
        iVar12 = iVar12 * 2;
        uVar3 = *(ushort *)(iVar22 + iVar12);
        if (uVar11 < 0x1000000) {
          uVar11 = uVar11 << 8;
          uVar21 = uVar21 << 8 | (uint)*local_4c;
          local_4c = local_4c + 1;
        }
        uVar17 = (uVar11 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar17) {
          *(ushort *)(iVar22 + iVar12) = (short)(0x800 - uVar3 >> 5) + uVar3;
          uVar11 = uVar17;
        }
        else {
          uVar11 = uVar11 - uVar17;
          uVar21 = uVar21 - uVar17;
          *(ushort *)(iVar22 + iVar12) = uVar3 - (uVar3 >> 5);
          iVar12 = iVar12 + 1;
        }
        iVar12 = iVar12 * 2;
        uVar3 = *(ushort *)(iVar22 + iVar12);
        if (uVar11 < 0x1000000) {
          uVar11 = uVar11 << 8;
          uVar21 = uVar21 << 8 | (uint)*local_4c;
          local_4c = local_4c + 1;
        }
        uVar17 = (uVar11 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar17) {
          *(ushort *)(iVar22 + iVar12) = (short)(0x800 - uVar3 >> 5) + uVar3;
          uVar11 = uVar17;
        }
        else {
          uVar11 = uVar11 - uVar17;
          uVar21 = uVar21 - uVar17;
          *(ushort *)(iVar22 + iVar12) = uVar3 - (uVar3 >> 5);
          iVar12 = iVar12 + 1;
        }
        iVar12 = iVar12 * 2;
        uVar3 = *(ushort *)(iVar22 + iVar12);
        if (uVar11 < 0x1000000) {
          uVar11 = uVar11 << 8;
          uVar21 = uVar21 << 8 | (uint)*local_4c;
          local_4c = local_4c + 1;
        }
        uVar17 = (uVar11 >> 0xb) * (uint)uVar3;
        if (uVar21 < uVar17) {
          *(ushort *)(iVar22 + iVar12) = (short)(0x800 - uVar3 >> 5) + uVar3;
          uVar11 = uVar17;
        }
        else {
          uVar11 = uVar11 - uVar17;
          uVar21 = uVar21 - uVar17;
          *(ushort *)(iVar22 + iVar12) = uVar3 - (uVar3 >> 5);
          iVar12 = iVar12 + 1;
        }
        uVar17 = iVar12 - 0x40;
        if (3 < uVar17) {
          local_40 = (uVar17 >> 1) - 1;
          uVar13 = uVar17 & 1 | 2;
          if (uVar17 < 0xe) {
            uVar13 = uVar13 << ((byte)local_40 & 0x1f);
            iVar22 = 1;
            iVar12 = iVar4 + 0x55e + (uVar13 - uVar17) * 2;
            local_14 = 1;
            uVar17 = uVar13;
            do {
              uVar3 = *(ushort *)(iVar12 + iVar22 * 2);
              if (uVar11 < 0x1000000) {
                uVar21 = uVar21 << 8 | (uint)*local_4c;
                uVar11 = uVar11 << 8;
                local_4c = local_4c + 1;
              }
              uVar13 = (uVar11 >> 0xb) * (uint)uVar3;
              if (uVar21 < uVar13) {
                *(ushort *)(iVar12 + iVar22 * 2) = (short)(0x800 - uVar3 >> 5) + uVar3;
                iVar22 = iVar22 * 2;
                uVar11 = uVar13;
              }
              else {
                uVar11 = uVar11 - uVar13;
                uVar21 = uVar21 - uVar13;
                *(ushort *)(iVar12 + iVar22 * 2) = uVar3 - (uVar3 >> 5);
                iVar22 = iVar22 * 2 + 1;
                uVar17 = uVar17 | local_14;
              }
              local_14 = local_14 << 1;
              local_40 = local_40 + -1;
            } while (local_40 != 0);
          }
          else {
            iVar22 = (uVar17 >> 1) - 5;
            do {
              if (uVar11 < 0x1000000) {
                uVar11 = uVar11 << 8;
                uVar21 = uVar21 << 8 | (uint)*local_4c;
                local_4c = local_4c + 1;
              }
              uVar11 = uVar11 >> 1;
              uVar17 = (int)(uVar21 - uVar11) >> 0x1f;
              uVar13 = uVar17 + 1 + uVar13 * 2;
              uVar21 = (uVar21 - uVar11) + (uVar17 & uVar11);
              iVar22 = iVar22 + -1;
            } while (iVar22 != 0);
            uVar3 = *(ushort *)(iVar4 + 0x646);
            uVar17 = uVar13 * 0x10;
            if (uVar11 < 0x1000000) {
              uVar11 = uVar11 << 8;
              uVar21 = uVar21 * 0x100 | (uint)*local_4c;
              local_4c = local_4c + 1;
            }
            uVar13 = (uVar11 >> 0xb) * (uint)uVar3;
            if (uVar21 < uVar13) {
              *(ushort *)(iVar4 + 0x646) = (short)(0x800 - uVar3 >> 5) + uVar3;
              iVar22 = 2;
              uVar11 = uVar13;
            }
            else {
              uVar11 = uVar11 - uVar13;
              uVar21 = uVar21 - uVar13;
              *(ushort *)(iVar4 + 0x646) = uVar3 - (uVar3 >> 5);
              iVar22 = 3;
              uVar17 = uVar17 | 1;
            }
            iVar22 = iVar22 * 2;
            uVar3 = *(ushort *)(iVar22 + 0x644 + iVar4);
            if (uVar11 < 0x1000000) {
              uVar21 = uVar21 << 8 | (uint)*local_4c;
              uVar11 = uVar11 << 8;
              local_4c = local_4c + 1;
            }
            uVar13 = (uVar11 >> 0xb) * (uint)uVar3;
            if (uVar21 < uVar13) {
              *(ushort *)(iVar22 + 0x644 + iVar4) = (short)(0x800 - uVar3 >> 5) + uVar3;
              uVar11 = uVar13;
            }
            else {
              uVar11 = uVar11 - uVar13;
              uVar21 = uVar21 - uVar13;
              *(ushort *)(iVar22 + 0x644 + iVar4) = uVar3 - (uVar3 >> 5);
              iVar22 = iVar22 + 1;
              uVar17 = uVar17 | 2;
            }
            iVar22 = iVar22 * 2;
            uVar3 = *(ushort *)(iVar22 + 0x644 + iVar4);
            if (uVar11 < 0x1000000) {
              uVar21 = uVar21 << 8 | (uint)*local_4c;
              uVar11 = uVar11 << 8;
              local_4c = local_4c + 1;
            }
            uVar13 = (uVar11 >> 0xb) * (uint)uVar3;
            if (uVar21 < uVar13) {
              *(ushort *)(iVar22 + 0x644 + iVar4) = (short)(0x800 - uVar3 >> 5) + uVar3;
              uVar11 = uVar13;
            }
            else {
              uVar11 = uVar11 - uVar13;
              uVar21 = uVar21 - uVar13;
              *(ushort *)(iVar22 + 0x644 + iVar4) = uVar3 - (uVar3 >> 5);
              iVar22 = iVar22 + 1;
              uVar17 = uVar17 | 4;
            }
            uVar3 = *(ushort *)(iVar4 + 0x644 + iVar22 * 2);
            if (uVar11 < 0x1000000) {
              uVar21 = uVar21 << 8 | (uint)*local_4c;
              uVar11 = uVar11 << 8;
              local_4c = local_4c + 1;
            }
            uVar13 = (uVar11 >> 0xb) * (uint)uVar3;
            if (uVar21 < uVar13) {
              *(ushort *)(iVar4 + 0x644 + iVar22 * 2) = (short)(0x800 - uVar3 >> 5) + uVar3;
              uVar11 = uVar13;
            }
            else {
              uVar11 = uVar11 - uVar13;
              uVar21 = uVar21 - uVar13;
              *(ushort *)(iVar4 + 0x644 + iVar22 * 2) = uVar3 - (uVar3 >> 5);
              uVar17 = uVar17 | 8;
            }
            if (uVar17 == 0xffffffff) {
              local_2c = uVar19 + 0x112;
              local_3c = local_3c - 0xc;
LAB_100bfa66:
              if (uVar11 < 0x1000000) {
                uVar11 = uVar11 << 8;
                uVar21 = uVar21 << 8 | (uint)*local_4c;
                local_4c = local_4c + 1;
              }
              param_1[7] = uVar11;
              param_1[6] = local_4c;
              param_1[9] = local_38;
              param_1[0x12] = local_2c;
              param_1[0xe] = local_28;
              param_1[0xb] = local_34;
              param_1[8] = uVar21;
              param_1[0x10] = local_18;
              param_1[0xf] = local_1c;
              param_1[0xd] = local_3c;
              param_1[0x11] = local_14;
              return 0;
            }
          }
        }
        local_14 = local_18;
        local_1c = local_28;
        local_18 = uVar18;
        local_28 = uVar17 + 1;
        if (uVar10 == 0) {
          if (local_34 <= uVar17) {
            param_1[9] = local_38;
            return 1;
          }
        }
        else if (uVar10 <= uVar17) {
          param_1[9] = local_38;
          return 1;
        }
        local_3c = (-(uint)(local_3c < 0x13) & 0xfffffffd) + 10;
      }
      uVar19 = uVar19 + 2;
      uVar18 = param_2 - local_38;
      if (uVar18 == 0) {
        param_1[9] = local_38;
        return 1;
      }
      if (uVar19 <= uVar18) {
        uVar18 = uVar19;
      }
      local_34 = local_34 + uVar18;
      uVar17 = ((-(uint)(local_38 < local_28) & uVar9) - local_28) + local_38;
      local_2c = uVar19 - uVar18;
      if (uVar9 - uVar17 < uVar18) {
        do {
          *(undefined1 *)(local_38 + iVar7) = *(undefined1 *)(uVar17 + iVar7);
          local_38 = local_38 + 1;
          uVar17 = uVar17 + 1;
          if (uVar17 == uVar9) {
            uVar17 = 0;
          }
          uVar18 = uVar18 - 1;
        } while (uVar18 != 0);
      }
      else {
        iVar22 = uVar17 - local_38;
        puVar16 = (undefined1 *)(iVar7 + local_38);
        local_38 = local_38 + uVar18;
        puVar2 = puVar16 + uVar18;
        do {
          *puVar16 = puVar16[iVar22];
          puVar16 = puVar16 + 1;
        } while (puVar16 != puVar2);
      }
    }
LAB_100bfa2c:
    if ((param_2 <= local_38) || (param_3 <= local_4c)) goto LAB_100bfa66;
  } while( true );
}

/* ---- 100bfb00 FUN_100bfb00  size=125  callers=2  [todo] ----
 */
void FUN_100bfb00(void)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int in_EAX;
  int in_ECX;
  uint uVar5;
  uint uVar6;
  
  uVar1 = *(uint *)(in_EAX + 0x48);
  if ((uVar1 != 0) && (uVar1 < 0x112)) {
    uVar2 = *(uint *)(in_EAX + 0x28);
    uVar5 = *(uint *)(in_EAX + 0x24);
    uVar3 = *(uint *)(in_EAX + 0x38);
    iVar4 = *(int *)(in_EAX + 0x14);
    uVar6 = uVar1;
    if (in_ECX - uVar5 < uVar1) {
      uVar6 = in_ECX - uVar5;
    }
    if ((*(int *)(in_EAX + 0x30) == 0) &&
       ((uint)(*(int *)(in_EAX + 0xc) - *(int *)(in_EAX + 0x2c)) <= uVar6)) {
      *(undefined4 *)(in_EAX + 0x30) = *(undefined4 *)(in_EAX + 0xc);
    }
    *(uint *)(in_EAX + 0x2c) = *(int *)(in_EAX + 0x2c) + uVar6;
    *(uint *)(in_EAX + 0x48) = uVar1 - uVar6;
    for (; uVar6 != 0; uVar6 = uVar6 - 1) {
      *(undefined1 *)(uVar5 + iVar4) =
           *(undefined1 *)(((-(uint)(uVar5 < uVar3) & uVar2) - uVar3) + uVar5 + iVar4);
      uVar5 = uVar5 + 1;
    }
    *(uint *)(in_EAX + 0x24) = uVar5;
  }
  return;
}

/* ---- 100bfb80 FUN_100bfb80  size=112  callers=1  [todo] ----
 */
int FUN_100bfb80(void)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint unaff_EBX;
  int unaff_ESI;
  uint unaff_EDI;
  
  while( true ) {
    uVar3 = unaff_EDI;
    if (*(int *)(unaff_ESI + 0x30) == 0) {
      uVar1 = *(int *)(unaff_ESI + 0xc) - *(int *)(unaff_ESI + 0x2c);
      if (uVar1 < unaff_EDI - *(int *)(unaff_ESI + 0x24)) {
        uVar3 = *(int *)(unaff_ESI + 0x24) + uVar1;
      }
    }
    iVar2 = FUN_100be660(unaff_ESI,uVar3,unaff_EBX);
    if (iVar2 != 0) break;
    if ((*(int *)(unaff_ESI + 0x30) == 0) &&
       (*(uint *)(unaff_ESI + 0xc) <= *(uint *)(unaff_ESI + 0x2c))) {
      *(uint *)(unaff_ESI + 0x30) = *(uint *)(unaff_ESI + 0xc);
    }
    FUN_100bfb00();
    if (((unaff_EDI <= *(uint *)(unaff_ESI + 0x24)) || (unaff_EBX <= *(uint *)(unaff_ESI + 0x18)))
       || (0x111 < *(uint *)(unaff_ESI + 0x48))) {
      if (0x112 < *(uint *)(unaff_ESI + 0x48)) {
        *(undefined4 *)(unaff_ESI + 0x48) = 0x112;
      }
      return 0;
    }
  }
  return iVar2;
}

/* ---- 100bfbf0 FUN_100bfbf0  size=1547  callers=1  [todo] ----
 */
undefined4 FUN_100bfbf0(byte *param_1)

{
  int in_EAX;
  uint uVar1;
  int iVar2;
  undefined4 *in_ECX;
  byte *pbVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  ushort *puVar11;
  int local_10;
  uint local_c;
  uint local_8;
  undefined4 local_4;
  
  local_10 = in_ECX[4];
  uVar6 = in_ECX[7];
  uVar10 = in_ECX[8];
  pbVar3 = param_1 + in_EAX;
  uVar1 = in_ECX[0xd];
  uVar8 = in_ECX[0xb];
  uVar7 = (1 << ((byte)in_ECX[2] & 0x1f)) - 1U & uVar8;
  if (uVar6 < 0x1000000) {
    if (pbVar3 <= param_1) {
      return 0;
    }
    uVar6 = uVar6 << 8;
    uVar10 = uVar10 << 8 | (uint)*param_1;
    param_1 = param_1 + 1;
  }
  uVar4 = (uVar6 >> 0xb) * (uint)*(ushort *)(local_10 + (uVar1 * 0x10 + uVar7) * 2);
  if (uVar10 < uVar4) {
    local_10 = local_10 + 0xe6c;
    if ((in_ECX[0xc] != 0) || (uVar8 != 0)) {
      iVar2 = in_ECX[9];
      if (iVar2 == 0) {
        iVar2 = in_ECX[10];
      }
      local_10 = local_10 +
                 ((uint)(*(byte *)(iVar2 + -1 + in_ECX[5]) >> (8U - (char)*in_ECX & 0x1f)) +
                 (((1 << ((byte)in_ECX[1] & 0x1f)) - 1U & uVar8) << ((byte)*in_ECX & 0x1f))) * 0x600
      ;
    }
    if (uVar1 < 7) {
      uVar6 = 1;
      do {
        if (uVar4 < 0x1000000) {
          if (pbVar3 <= param_1) {
            return 0;
          }
          uVar4 = uVar4 << 8;
          uVar10 = uVar10 << 8 | (uint)*param_1;
          param_1 = param_1 + 1;
        }
        uVar1 = (uVar4 >> 0xb) * (uint)*(ushort *)(local_10 + uVar6 * 2);
        if (uVar10 < uVar1) {
          uVar6 = uVar6 * 2;
          uVar4 = uVar1;
        }
        else {
          uVar4 = uVar4 - uVar1;
          uVar10 = uVar10 - uVar1;
          uVar6 = uVar6 * 2 + 1;
        }
      } while (uVar6 < 0x100);
    }
    else {
      if ((uint)in_ECX[9] < (uint)in_ECX[0xe]) {
        iVar2 = in_ECX[10];
      }
      else {
        iVar2 = 0;
      }
      uVar1 = (uint)*(byte *)((in_ECX[5] - in_ECX[0xe]) + in_ECX[9] + iVar2);
      uVar8 = 0x100;
      uVar6 = 1;
      do {
        uVar1 = uVar1 << 1;
        uVar7 = uVar8 & uVar1;
        if (uVar4 < 0x1000000) {
          if (pbVar3 <= param_1) {
            return 0;
          }
          uVar4 = uVar4 << 8;
          uVar10 = uVar10 << 8 | (uint)*param_1;
          param_1 = param_1 + 1;
        }
        uVar5 = (uVar4 >> 0xb) * (uint)*(ushort *)(local_10 + (uVar7 + uVar6 + uVar8) * 2);
        if (uVar10 < uVar5) {
          uVar6 = uVar6 * 2;
          uVar7 = ~uVar7;
          uVar4 = uVar5;
        }
        else {
          uVar4 = uVar4 - uVar5;
          uVar10 = uVar10 - uVar5;
          uVar6 = uVar6 * 2 + 1;
        }
        uVar8 = uVar8 & uVar7;
      } while (uVar6 < 0x100);
    }
    local_4 = 1;
    goto LAB_100c01e9;
  }
  uVar6 = uVar6 - uVar4;
  uVar10 = uVar10 - uVar4;
  if (uVar6 < 0x1000000) {
    if (pbVar3 <= param_1) {
      return 0;
    }
    uVar6 = uVar6 * 0x100;
    uVar10 = uVar10 * 0x100 | (uint)*param_1;
    param_1 = param_1 + 1;
  }
  uVar8 = (uVar6 >> 0xb) * (uint)*(ushort *)(local_10 + 0x180 + uVar1 * 2);
  if (uVar10 < uVar8) {
    local_c = 0;
    puVar11 = (ushort *)(local_10 + 0x664);
    local_4 = 2;
  }
  else {
    uVar6 = uVar6 - uVar8;
    uVar10 = uVar10 - uVar8;
    local_4 = 3;
    if (uVar6 < 0x1000000) {
      if (pbVar3 <= param_1) {
        return 0;
      }
      uVar6 = uVar6 * 0x100;
      uVar10 = uVar10 * 0x100 | (uint)*param_1;
      param_1 = param_1 + 1;
    }
    uVar4 = (uVar6 >> 0xb) * (uint)*(ushort *)(local_10 + 0x198 + uVar1 * 2);
    if (uVar10 < uVar4) {
      if (uVar4 < 0x1000000) {
        if (pbVar3 <= param_1) {
          return 0;
        }
        uVar4 = uVar4 * 0x100;
        uVar10 = uVar10 << 8 | (uint)*param_1;
        param_1 = param_1 + 1;
      }
      uVar8 = (uVar4 >> 0xb) * (uint)*(ushort *)(local_10 + ((uVar1 + 0xf) * 0x10 + uVar7) * 2);
      if (uVar10 < uVar8) {
        if ((uVar8 < 0x1000000) && (pbVar3 <= param_1)) {
          return 0;
        }
        return 3;
      }
LAB_100bff72:
      uVar10 = uVar10 - uVar8;
      uVar8 = uVar4 - uVar8;
    }
    else {
      uVar6 = uVar6 - uVar4;
      uVar10 = uVar10 - uVar4;
      if (uVar6 < 0x1000000) {
        if (pbVar3 <= param_1) {
          return 0;
        }
        uVar6 = uVar6 * 0x100;
        uVar10 = uVar10 * 0x100 | (uint)*param_1;
        param_1 = param_1 + 1;
      }
      uVar8 = (uVar6 >> 0xb) * (uint)*(ushort *)(local_10 + 0x1b0 + uVar1 * 2);
      if (uVar8 <= uVar10) {
        uVar4 = uVar6 - uVar8;
        uVar10 = uVar10 - uVar8;
        if (uVar4 < 0x1000000) {
          if (pbVar3 <= param_1) {
            return 0;
          }
          uVar4 = uVar4 * 0x100;
          uVar10 = uVar10 * 0x100 | (uint)*param_1;
          param_1 = param_1 + 1;
        }
        uVar8 = (uVar4 >> 0xb) * (uint)*(ushort *)(local_10 + 0x1c8 + uVar1 * 2);
        if (uVar8 <= uVar10) goto LAB_100bff72;
      }
    }
    local_c = 0xc;
    puVar11 = (ushort *)(local_10 + 0xa68);
  }
  if (uVar8 < 0x1000000) {
    if (pbVar3 <= param_1) {
      return 0;
    }
    uVar8 = uVar8 << 8;
    uVar10 = uVar10 << 8 | (uint)*param_1;
    param_1 = param_1 + 1;
  }
  uVar4 = (uVar8 >> 0xb) * (uint)*puVar11;
  if (uVar10 < uVar4) {
    puVar11 = puVar11 + uVar7 * 8 + 2;
    iVar2 = 0;
    local_8 = 8;
  }
  else {
    uVar8 = uVar8 - uVar4;
    uVar10 = uVar10 - uVar4;
    if (uVar8 < 0x1000000) {
      if (pbVar3 <= param_1) {
        return 0;
      }
      uVar8 = uVar8 * 0x100;
      uVar10 = uVar10 * 0x100 | (uint)*param_1;
      param_1 = param_1 + 1;
    }
    uVar6 = (uVar8 >> 0xb) * (uint)puVar11[1];
    if (uVar10 < uVar6) {
      iVar2 = 8;
      puVar11 = puVar11 + uVar7 * 8 + 0x82;
      local_8 = 8;
      uVar4 = uVar6;
    }
    else {
      uVar4 = uVar8 - uVar6;
      uVar10 = uVar10 - uVar6;
      puVar11 = puVar11 + 0x102;
      iVar2 = 0x10;
      local_8 = 0x100;
    }
  }
  uVar6 = 1;
  do {
    if (uVar4 < 0x1000000) {
      if (pbVar3 <= param_1) {
        return 0;
      }
      uVar4 = uVar4 << 8;
      uVar10 = uVar10 << 8 | (uint)*param_1;
      param_1 = param_1 + 1;
    }
    uVar1 = (uVar4 >> 0xb) * (uint)puVar11[uVar6];
    if (uVar10 < uVar1) {
      uVar6 = uVar6 * 2;
      uVar4 = uVar1;
    }
    else {
      uVar4 = uVar4 - uVar1;
      uVar10 = uVar10 - uVar1;
      uVar6 = uVar6 * 2 + 1;
    }
  } while (uVar6 < local_8);
  uVar6 = uVar6 + (iVar2 - local_8);
  if (local_c < 4) {
    if (3 < uVar6) {
      uVar6 = 3;
    }
    uVar1 = 1;
    do {
      if (uVar4 < 0x1000000) {
        if (pbVar3 <= param_1) {
          return 0;
        }
        uVar4 = uVar4 << 8;
        uVar10 = uVar10 << 8 | (uint)*param_1;
        param_1 = param_1 + 1;
      }
      uVar8 = (uVar4 >> 0xb) * (uint)*(ushort *)(uVar6 * 0x80 + 0x360 + local_10 + uVar1 * 2);
      if (uVar10 < uVar8) {
        uVar1 = uVar1 * 2;
        uVar4 = uVar8;
      }
      else {
        uVar4 = uVar4 - uVar8;
        uVar10 = uVar10 - uVar8;
        uVar1 = uVar1 * 2 + 1;
      }
    } while (uVar1 < 0x40);
    uVar1 = uVar1 - 0x40;
    if (3 < uVar1) {
      iVar2 = (uVar1 >> 1) - 1;
      if (uVar1 < 0xe) {
        local_10 = local_10 + 0x55e + (((uVar1 & 1 | 2) << ((byte)iVar2 & 0x1f)) - uVar1) * 2;
      }
      else {
        iVar2 = (uVar1 >> 1) - 5;
        do {
          if (uVar4 < 0x1000000) {
            if (pbVar3 <= param_1) {
              return 0;
            }
            uVar4 = uVar4 << 8;
            uVar10 = uVar10 << 8 | (uint)*param_1;
            param_1 = param_1 + 1;
          }
          uVar4 = uVar4 >> 1;
          uVar10 = uVar10 - (0xffffffffU - ((int)(uVar10 - uVar4) >> 0x1f) & uVar4);
          iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
        local_10 = local_10 + 0x644;
        iVar2 = 4;
      }
      iVar9 = 1;
      do {
        if (uVar4 < 0x1000000) {
          if (pbVar3 <= param_1) {
            return 0;
          }
          uVar10 = uVar10 << 8 | (uint)*param_1;
          uVar4 = uVar4 << 8;
          param_1 = param_1 + 1;
        }
        uVar6 = (uVar4 >> 0xb) * (uint)*(ushort *)(local_10 + iVar9 * 2);
        if (uVar10 < uVar6) {
          iVar9 = iVar9 * 2;
          uVar4 = uVar6;
        }
        else {
          uVar4 = uVar4 - uVar6;
          uVar10 = uVar10 - uVar6;
          iVar9 = iVar9 * 2 + 1;
        }
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
  }
LAB_100c01e9:
  if ((uVar4 < 0x1000000) && (pbVar3 <= param_1)) {
    return 0;
  }
  return local_4;
}

/* ---- 100c0210 FUN_100c0210  size=45  callers=1  [todo] ----
 */
void FUN_100c0210(int param_1,int param_2,int param_3)

{
  *(undefined4 *)(param_1 + 0x4c) = 1;
  *(undefined4 *)(param_1 + 0x48) = 0;
  *(undefined4 *)(param_1 + 0x58) = 0;
  if (param_2 != 0) {
    *(undefined4 *)(param_1 + 0x2c) = 0;
    *(undefined4 *)(param_1 + 0x30) = 0;
    *(undefined4 *)(param_1 + 0x50) = 1;
  }
  if (param_3 != 0) {
    *(undefined4 *)(param_1 + 0x50) = 1;
  }
  return;
}

/* ---- 100c0240 FUN_100c0240  size=25  callers=1  [todo] ----
 */
void FUN_100c0240(int param_1)

{
  *(undefined4 *)(param_1 + 0x24) = 0;
  FUN_100c0210(param_1,1,1);
  return;
}

/* ---- 100c0260 FUN_100c0260  size=68  callers=1  [todo] ----
 */
void FUN_100c0260(void)

{
  uint uVar1;
  uint uVar2;
  undefined4 *in_EDX;
  undefined4 *puVar3;
  
  uVar1 = (0x300 << ((char)in_EDX[1] + (char)*in_EDX & 0x1fU)) + 0x736;
  if (uVar1 != 0) {
    puVar3 = (undefined4 *)in_EDX[4];
    for (uVar2 = uVar1 >> 1; uVar2 != 0; uVar2 = uVar2 - 1) {
      *puVar3 = 0x4000400;
      puVar3 = puVar3 + 1;
    }
    for (uVar1 = (uint)((uVar1 & 1) != 0); uVar1 != 0; uVar1 = uVar1 - 1) {
      *(undefined2 *)puVar3 = 0x400;
      puVar3 = (undefined4 *)((int)puVar3 + 2);
    }
  }
  in_EDX[0x11] = 1;
  in_EDX[0x10] = 1;
  in_EDX[0xf] = 1;
  in_EDX[0xe] = 1;
  in_EDX[0xd] = 0;
  in_EDX[0x14] = 0;
  return;
}

/* ---- 100c02b0 FUN_100c02b0  size=816  callers=1  [todo] ----
 */
bool FUN_100c02b0(int param_1,uint param_2,undefined4 *param_3,uint *param_4,int param_5,
                 undefined4 *param_6)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  undefined4 *puVar6;
  uint local_8;
  
  local_8 = *param_4;
  *param_4 = 0;
  FUN_100bfb00();
  *param_6 = 0;
  iVar2 = *(int *)(param_1 + 0x48);
  do {
    if (iVar2 == 0x112) {
      if (*(int *)(param_1 + 0x20) == 0) {
        *param_6 = 1;
      }
      return *(int *)(param_1 + 0x20) != 0;
    }
    if (*(int *)(param_1 + 0x4c) != 0) {
      while ((local_8 != 0 && (*(uint *)(param_1 + 0x58) < 5))) {
        *(undefined1 *)(*(uint *)(param_1 + 0x58) + 0x5c + param_1) = *(undefined1 *)param_3;
        param_3 = (undefined4 *)((int)param_3 + 1);
        *(int *)(param_1 + 0x58) = *(int *)(param_1 + 0x58) + 1;
        local_8 = local_8 - 1;
        *param_4 = *param_4 + 1;
      }
      if (*(uint *)(param_1 + 0x58) < 5) {
        *param_6 = 3;
        return false;
      }
      if (*(char *)(param_1 + 0x5c) != '\0') {
        return true;
      }
      *(undefined4 *)(param_1 + 0x1c) = 0xffffffff;
      *(uint *)(param_1 + 0x20) =
           CONCAT31(CONCAT21(CONCAT11(*(undefined1 *)(param_1 + 0x5d),
                                      *(undefined1 *)(param_1 + 0x5e)),
                             *(undefined1 *)(param_1 + 0x5f)),*(undefined1 *)(param_1 + 0x60));
      *(undefined4 *)(param_1 + 0x4c) = 0;
      *(undefined4 *)(param_1 + 0x58) = 0;
    }
    uVar5 = 0;
    bVar1 = false;
    if (param_2 <= *(uint *)(param_1 + 0x24)) {
      if ((*(int *)(param_1 + 0x48) == 0) && (*(int *)(param_1 + 0x20) == 0)) {
        *param_6 = 4;
        return false;
      }
      if (param_5 == 0) {
        *param_6 = 2;
        return false;
      }
      if (*(int *)(param_1 + 0x48) != 0) goto LAB_100c0587;
      bVar1 = true;
    }
    if (*(int *)(param_1 + 0x50) != 0) {
      FUN_100c0260();
    }
    uVar3 = *(uint *)(param_1 + 0x58);
    if (uVar3 == 0) {
      if ((local_8 < 0x14) || (bVar1)) {
        iVar2 = FUN_100bfbf0(param_3);
        if (iVar2 == 0) {
          puVar6 = (undefined4 *)(param_1 + 0x5c);
          for (uVar5 = local_8 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
            *puVar6 = *param_3;
            param_3 = param_3 + 1;
            puVar6 = puVar6 + 1;
          }
          for (uVar5 = local_8 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
            *(undefined1 *)puVar6 = *(undefined1 *)param_3;
            param_3 = (undefined4 *)((int)param_3 + 1);
            puVar6 = (undefined4 *)((int)puVar6 + 1);
          }
          *(uint *)(param_1 + 0x58) = local_8;
          *param_4 = *param_4 + local_8;
          *param_6 = 3;
          return false;
        }
        if ((bVar1) && (iVar2 != 2)) {
LAB_100c0587:
          *param_6 = 2;
          return true;
        }
      }
      *(undefined4 **)(param_1 + 0x18) = param_3;
      iVar2 = FUN_100bfb80();
      if (iVar2 != 0) {
        return true;
      }
      iVar2 = *(int *)(param_1 + 0x18) - (int)param_3;
      *param_4 = *param_4 + iVar2;
    }
    else {
      for (; (uVar3 < 0x14 && (uVar5 < local_8)); uVar5 = uVar5 + 1) {
        *(undefined1 *)(uVar3 + 0x5c + param_1) = *(undefined1 *)(uVar5 + (int)param_3);
        uVar3 = uVar3 + 1;
      }
      *(uint *)(param_1 + 0x58) = uVar3;
      if ((uVar3 < 0x14) || (bVar1)) {
        iVar2 = FUN_100bfbf0(param_1 + 0x5c);
        if (iVar2 == 0) {
          *param_4 = *param_4 + uVar5;
          *param_6 = 3;
          return false;
        }
        if ((bVar1) && (iVar2 != 2)) {
          *param_6 = 2;
          return true;
        }
      }
      *(int *)(param_1 + 0x18) = param_1 + 0x5c;
      iVar2 = FUN_100bfb80();
      if (iVar2 != 0) {
        return true;
      }
      uVar4 = (*(int *)(param_1 + 0x18) - param_1) - 0x5c;
      if ((uVar3 < uVar4) || (uVar3 = uVar3 - uVar4, uVar5 < uVar3)) {
        return (bool)0xb;
      }
      iVar2 = uVar5 - uVar3;
      *param_4 = *param_4 + iVar2;
      *(undefined4 *)(param_1 + 0x58) = 0;
    }
    param_3 = (undefined4 *)((int)param_3 + iVar2);
    local_8 = local_8 - iVar2;
    iVar2 = *(int *)(param_1 + 0x48);
  } while( true );
}

/* ---- 100c06d0 FUN_100c06d0  size=29  callers=2  [todo] ----
 */
void FUN_100c06d0(int param_1,int param_2)

{
  (**(code **)(param_2 + 4))(param_2,*(undefined4 *)(param_1 + 0x10));
  *(undefined4 *)(param_1 + 0x10) = 0;
  return;
}

/* ---- 100c0730 FUN_100c0730  size=104  callers=1  [todo] ----
 */
undefined4 FUN_100c0730(uint *param_1,byte *param_2,uint param_3)

{
  byte bVar1;
  uint uVar2;
  
  if (4 < param_3) {
    uVar2 = *(uint *)(param_2 + 1);
    if (uVar2 < 0x1000) {
      uVar2 = 0x1000;
    }
    param_1[3] = uVar2;
    bVar1 = *param_2;
    if (bVar1 < 0xe1) {
      uVar2 = bVar1 / 9;
      *param_1 = (uint)bVar1 % 9;
      param_1[2] = uVar2 / 5;
      param_1[1] = uVar2 % 5;
      return 0;
    }
  }
  return 4;
}

/* ---- 100c07a0 FUN_100c07a0  size=71  callers=1  [todo] ----
 */
undefined4 FUN_100c07a0(void)

{
  undefined4 *in_EAX;
  int iVar1;
  undefined4 *unaff_EBX;
  int iVar2;
  int unaff_EDI;
  
  iVar2 = (0x300 << ((char)in_EAX[1] + (char)*in_EAX & 0x1fU)) + 0x736;
  if ((*(int *)(unaff_EDI + 0x10) == 0) || (iVar2 != *(int *)(unaff_EDI + 0x54))) {
    FUN_100c06d0();
    iVar1 = (*(code *)*unaff_EBX)();
    *(int *)(unaff_EDI + 0x10) = iVar1;
    *(int *)(unaff_EDI + 0x54) = iVar2;
    if (iVar1 == 0) {
      return 2;
    }
  }
  return 0;
}

/* ---- 100c07f0 FUN_100c07f0  size=88  callers=1  [todo] ----
 */
int FUN_100c07f0(undefined4 *param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  iVar1 = FUN_100c0730(&local_10,param_2,param_3);
  if ((iVar1 == 0) && (iVar1 = FUN_100c07a0(), iVar1 == 0)) {
    *param_1 = local_10;
    param_1[1] = local_c;
    param_1[2] = local_8;
    param_1[3] = local_4;
    iVar1 = 0;
  }
  return iVar1;
}

/* ---- 100c0920 FUN_100c0920  size=221  callers=1  [todo] ----
 */
int FUN_100c0920(undefined4 param_1,undefined4 *param_2,undefined4 param_3,uint *param_4,
                undefined4 param_5,undefined4 param_6,undefined4 param_7,int *param_8,
                undefined4 param_9)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  undefined1 local_70 [16];
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_4c;
  undefined4 local_48;
  
  uVar1 = *param_4;
  uVar2 = *param_2;
  *param_4 = 0;
  *param_2 = 0;
  *param_8 = 0;
  if (uVar1 < 5) {
    return 6;
  }
  local_5c = 0;
  local_60 = 0;
  iVar3 = FUN_100c07f0(local_70,param_5,param_6,param_9);
  if (iVar3 == 0) {
    local_5c = param_1;
    local_48 = uVar2;
    FUN_100c0240(local_70);
    *param_4 = uVar1;
    iVar3 = FUN_100c02b0(local_70,uVar2,param_3,param_4,param_7,param_8);
    *param_2 = local_4c;
    if ((iVar3 == 0) && (*param_8 == 3)) {
      iVar3 = 6;
    }
    FUN_100c06d0(local_70,param_9);
  }
  return iVar3;
}

/* ---- 100c0a00 FUN_100c0a00  size=55  callers=2  [todo] ----
 */
void FUN_100c0a00(undefined4 *param_1)

{
  *param_1 = 5;
  param_1[0xb] = 0;
  param_1[1] = 0;
  param_1[2] = 0xffffffff;
  param_1[3] = 0xffffffff;
  param_1[0xd] = 0xffffffff;
  param_1[10] = 0xffffffff;
  param_1[9] = 0xffffffff;
  param_1[8] = 0xffffffff;
  param_1[7] = 0xffffffff;
  param_1[6] = 0xffffffff;
  param_1[5] = 0xffffffff;
  param_1[4] = 0xffffffff;
  param_1[0xc] = 0;
  return;
}

/* ---- 100c0a40 FUN_100c0a40  size=309  callers=2  [todo] ----
 */
void FUN_100c0a40(int *param_1)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = *param_1;
  if (iVar4 < 0) {
    iVar4 = 5;
  }
  *param_1 = iVar4;
  if (param_1[1] == 0) {
    if (iVar4 < 6) {
      iVar3 = 1 << ((char)iVar4 * '\x02' + 0xeU & 0x1f);
    }
    else {
      iVar3 = ((iVar4 != 6) - 1 & 0xfe000000) + 0x4000000;
    }
    param_1[1] = iVar3;
  }
  if ((param_1[3] == 0) && ((uint)param_1[2] < (uint)param_1[1])) {
    uVar2 = 0xb;
    do {
      bVar1 = (byte)uVar2;
      if ((uint)param_1[2] <= (uint)(2 << (bVar1 & 0x1f))) {
        iVar3 = 2;
LAB_100c0aca:
        param_1[1] = iVar3 << (bVar1 & 0x1f);
        break;
      }
      if ((uint)param_1[2] <= (uint)(3 << (bVar1 & 0x1f))) {
        iVar3 = 3;
        goto LAB_100c0aca;
      }
      uVar2 = uVar2 + 1;
    } while (uVar2 < 0x1f);
  }
  if (param_1[4] < 0) {
    param_1[4] = 3;
  }
  if (param_1[5] < 0) {
    param_1[5] = 0;
  }
  if (param_1[6] < 0) {
    param_1[6] = 2;
  }
  if (param_1[7] < 0) {
    param_1[7] = (uint)(4 < iVar4);
  }
  if (param_1[8] < 0) {
    param_1[8] = ((6 < iVar4) - 1 & 0xffffffe0) + 0x40;
  }
  if (param_1[9] < 0) {
    param_1[9] = (uint)(param_1[7] != 0);
  }
  if (param_1[10] < 0) {
    param_1[10] = 4;
  }
  if (param_1[0xb] == 0) {
    param_1[0xb] = (param_1[8] >> 1) + 0x10 >> (param_1[9] == 0);
  }
  if (param_1[0xd] < 0) {
    param_1[0xd] = 1;
  }
  return;
}

/* ---- 100c0b80 FUN_100c0b80  size=43  callers=0  [todo] ----
 */
undefined4 FUN_100c0b80(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 local_38 [14];
  
  puVar2 = local_38;
  for (iVar1 = 0xe; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = *param_1;
    param_1 = param_1 + 1;
    puVar2 = puVar2 + 1;
  }
  FUN_100c0a40(local_38);
  return local_38[1];
}

/* ---- 100c0bb0 FUN_100c0bb0  size=102  callers=1  [todo] ----
 */
void FUN_100c0bb0(undefined1 *param_1)

{
  uint uVar1;
  undefined1 uVar2;
  uint uVar3;
  uint uVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  
  *param_1 = 0;
  param_1[1] = 1;
  puVar5 = (undefined4 *)(param_1 + 2);
  uVar3 = 2;
  do {
    uVar4 = 1 << ((char)(uVar3 >> 1) - 1U & 0x1f);
    if (uVar4 != 0) {
      uVar2 = (undefined1)uVar3;
      puVar6 = puVar5;
      for (uVar1 = uVar4 >> 2; uVar1 != 0; uVar1 = uVar1 - 1) {
        *puVar6 = CONCAT22(CONCAT11(uVar2,uVar2),CONCAT11(uVar2,uVar2));
        puVar6 = puVar6 + 1;
      }
      for (uVar1 = uVar4 & 3; uVar1 != 0; uVar1 = uVar1 - 1) {
        *(undefined1 *)puVar6 = uVar2;
        puVar6 = (undefined4 *)((int)puVar6 + 1);
      }
    }
    puVar5 = (undefined4 *)((int)puVar5 + uVar4);
    uVar3 = uVar3 + 1;
  } while (uVar3 < 0x16);
  return;
}

/* ---- 100c1000 FUN_100c1000  size=254  callers=2  [todo] ----
 */
undefined4 FUN_100c1000(int param_1,uint *param_2)

{
  int iVar1;
  uint *puVar2;
  uint local_38 [4];
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  uint local_18;
  int local_14;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puVar2 = local_38;
  for (iVar1 = 0xe; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = *param_2;
    param_2 = param_2 + 1;
    puVar2 = puVar2 + 1;
  }
  FUN_100c0a40(local_38);
  if ((((local_28 < 9) && (local_24 < 5)) && (local_20 < 5)) &&
     ((local_38[1] < 0x8000001 && (local_38[1] < 0x60000001)))) {
    *(uint *)(param_1 + 0x8c) = local_38[1];
    if (local_18 < 5) {
      local_18 = 5;
    }
    else if (0x111 < local_18) {
      local_18 = 0x111;
    }
    *(int *)(param_1 + 0x50) = local_20;
    *(uint *)(param_1 + 0x2c) = local_18;
    *(int *)(param_1 + 0x48) = local_28;
    *(int *)(param_1 + 0x4c) = local_24;
    *(uint *)(param_1 + 100) = (uint)(local_1c == 0);
    *(bool *)(param_1 + 0xe2) = local_14 != 0;
    iVar1 = 4;
    if (local_14 != 0) {
      if (local_10 < 2) {
        iVar1 = 2;
      }
      else if (local_10 < 4) {
        iVar1 = local_10;
      }
    }
    *(int *)(param_1 + 0x10d) = iVar1;
    *(undefined4 *)(param_1 + 0xf5) = local_c;
    *(undefined4 *)(param_1 + 0x68) = local_8;
    return 0;
  }
  return 5;
}

/* ---- 100c1100 FUN_100c1100  size=9  callers=1  [todo] ----
 */
void FUN_100c1100(void)

{
  int in_EAX;
  
  *(undefined4 *)(in_EAX + 0x21) = 0;
  *(undefined4 *)(in_EAX + 0x1d) = 0;
  return;
}

/* ---- 100c1110 FUN_100c1110  size=40  callers=1  [todo] ----
 */
undefined4 FUN_100c1110(void)

{
  undefined4 *in_EAX;
  int iVar1;
  int unaff_ESI;
  
  if (*(int *)(unaff_ESI + 0x1d) == 0) {
    iVar1 = (*(code *)*in_EAX)();
    *(int *)(unaff_ESI + 0x1d) = iVar1;
    if (iVar1 == 0) {
      return 0;
    }
    *(int *)(unaff_ESI + 0x19) = iVar1 + 0x10000;
  }
  return 1;
}

/* ---- 100c1140 FUN_100c1140  size=19  callers=1  [todo] ----
 */
void FUN_100c1140(void)

{
  int in_EAX;
  int unaff_ESI;
  
  (**(code **)(in_EAX + 4))();
  *(undefined4 *)(unaff_ESI + 0x1d) = 0;
  return;
}

/* ---- 100c1160 FUN_100c1160  size=43  callers=2  [todo] ----
 */
void FUN_100c1160(void)

{
  undefined4 *in_EAX;
  
  *(undefined4 *)((int)in_EAX + 5) = 0;
  *(undefined4 *)((int)in_EAX + 9) = 0;
  *in_EAX = 0xffffffff;
  *(undefined4 *)((int)in_EAX + 0xd) = 1;
  *(undefined4 *)((int)in_EAX + 0x11) = 0;
  *(undefined1 *)(in_EAX + 1) = 0;
  *(undefined4 *)((int)in_EAX + 0x15) = *(undefined4 *)((int)in_EAX + 0x1d);
  *(undefined4 *)((int)in_EAX + 0x25) = 0;
  *(undefined4 *)((int)in_EAX + 0x29) = 0;
  *(undefined4 *)((int)in_EAX + 0x2d) = 0;
  return;
}

/* ---- 100c1190 FUN_100c1190  size=63  callers=2  [todo] ----
 */
void FUN_100c1190(void)

{
  uint uVar1;
  int unaff_ESI;
  uint uVar2;
  
  if (*(int *)(unaff_ESI + 0x2d) == 0) {
    uVar2 = *(int *)(unaff_ESI + 0x15) - *(int *)(unaff_ESI + 0x1d);
    uVar1 = (*(code *)**(undefined4 **)(unaff_ESI + 0x21))
                      (*(undefined4 **)(unaff_ESI + 0x21),*(int *)(unaff_ESI + 0x1d),uVar2);
    if (uVar2 != uVar1) {
      *(undefined4 *)(unaff_ESI + 0x2d) = 9;
    }
    *(uint *)(unaff_ESI + 0x29) =
         *(int *)(unaff_ESI + 0x29) + (uint)CARRY4(*(uint *)(unaff_ESI + 0x25),uVar2);
    *(uint *)(unaff_ESI + 0x25) = *(uint *)(unaff_ESI + 0x25) + uVar2;
    *(undefined4 *)(unaff_ESI + 0x15) = *(undefined4 *)(unaff_ESI + 0x1d);
  }
  return;
}

/* ---- 100c11d0 FUN_100c11d0  size=149  callers=3  [todo] ----
 */
void FUN_100c11d0(void)

{
  uint uVar1;
  char cVar2;
  int in_EAX;
  int iVar3;
  char cVar4;
  char *pcVar5;
  int iVar6;
  uint uVar7;
  
  uVar7 = *(uint *)(in_EAX + 5);
  if (0xfeffffff < uVar7) {
    iVar3 = __aullshr();
    if (iVar3 == 0) goto LAB_100c1242;
  }
  cVar4 = *(char *)(in_EAX + 4);
  do {
    pcVar5 = *(char **)(in_EAX + 0x15);
    cVar2 = __aullshr();
    *pcVar5 = cVar2 + cVar4;
    pcVar5 = pcVar5 + 1;
    *(char **)(in_EAX + 0x15) = pcVar5;
    if (pcVar5 == *(char **)(in_EAX + 0x19)) {
      FUN_100c1190();
    }
    cVar4 = -1;
    iVar6 = *(int *)(in_EAX + 0xd) + -1;
    iVar3 = *(int *)(in_EAX + 0x11) + -1 + (uint)(*(int *)(in_EAX + 0xd) != 0);
    *(int *)(in_EAX + 0xd) = iVar6;
    *(int *)(in_EAX + 0x11) = iVar3;
  } while (iVar6 != 0 || iVar3 != 0);
  uVar7 = *(uint *)(in_EAX + 5);
  *(char *)(in_EAX + 4) = (char)(uVar7 >> 0x18);
LAB_100c1242:
  uVar1 = *(uint *)(in_EAX + 0xd);
  *(uint *)(in_EAX + 5) = uVar7 << 8;
  *(uint *)(in_EAX + 0xd) = uVar1 + 1;
  *(uint *)(in_EAX + 0x11) = *(int *)(in_EAX + 0x11) + (uint)(0xfffffffe < uVar1);
  *(undefined4 *)(in_EAX + 9) = 0;
  return;
}

/* ---- 100c1270 FUN_100c1270  size=18  callers=1  [todo] ----
 */
void FUN_100c1270(void)

{
  int iVar1;
  
  iVar1 = 5;
  do {
    FUN_100c11d0();
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  return;
}

/* ---- 100c1290 FUN_100c1290  size=65  callers=2  [todo] ----
 */
void FUN_100c1290(void)

{
  uint uVar1;
  int in_EAX;
  uint uVar2;
  uint uVar3;
  uint unaff_EBX;
  uint *unaff_ESI;
  
  do {
    uVar2 = *unaff_ESI >> 1;
    in_EAX = in_EAX + -1;
    uVar1 = *(uint *)((int)unaff_ESI + 5);
    *unaff_ESI = uVar2;
    uVar3 = -(unaff_EBX >> ((byte)in_EAX & 0x1f) & 1) & uVar2;
    *(uint *)((int)unaff_ESI + 5) = uVar1 + uVar3;
    *(uint *)((int)unaff_ESI + 9) = *(int *)((int)unaff_ESI + 9) + (uint)CARRY4(uVar1,uVar3);
    if (uVar2 < 0x1000000) {
      *unaff_ESI = uVar2 << 8;
      FUN_100c11d0();
    }
  } while (in_EAX != 0);
  return;
}

/* ---- 100c12e0 FUN_100c12e0  size=88  callers=7  [todo] ----
 */
void FUN_100c12e0(int param_1)

{
  uint *puVar1;
  uint uVar2;
  ushort uVar3;
  short sVar4;
  uint *in_EAX;
  uint uVar5;
  ushort *unaff_EDI;
  
  uVar3 = *unaff_EDI;
  uVar5 = (*in_EAX >> 0xb) * (uint)uVar3;
  if (param_1 == 0) {
    *in_EAX = uVar5;
    sVar4 = (short)(0x800 - uVar3 >> 5);
  }
  else {
    puVar1 = (uint *)((int)in_EAX + 5);
    uVar2 = *puVar1;
    *puVar1 = *puVar1 + uVar5;
    *(uint *)((int)in_EAX + 9) = *(int *)((int)in_EAX + 9) + (uint)CARRY4(uVar2,uVar5);
    *in_EAX = *in_EAX - uVar5;
    sVar4 = -(uVar3 >> 5);
  }
  *unaff_EDI = uVar3 + sVar4;
  if (*in_EAX < 0x1000000) {
    *in_EAX = *in_EAX << 8;
    FUN_100c11d0();
    return;
  }
  return;
}

/* ---- 100c1340 FUN_100c1340  size=57  callers=1  [todo] ----
 */
void FUN_100c1340(void)

{
  uint in_EAX;
  uint uVar1;
  
  uVar1 = in_EAX | 0x100;
  do {
    FUN_100c12e0(uVar1 >> 7 & 1);
    uVar1 = uVar1 << 1;
  } while (uVar1 < 0x10000);
  return;
}

/* ---- 100c1380 FUN_100c1380  size=83  callers=1  [todo] ----
 */
void FUN_100c1380(void)

{
  uint in_EAX;
  uint uVar1;
  
  uVar1 = in_EAX | 0x100;
  do {
    FUN_100c12e0(uVar1 >> 7 & 1);
    uVar1 = uVar1 << 1;
  } while (uVar1 < 0x10000);
  return;
}

/* ---- 100c13e0 FUN_100c13e0  size=74  callers=1  [todo] ----
 */
void FUN_100c13e0(void)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int unaff_EDI;
  
  uVar3 = 8;
  do {
    iVar2 = 0;
    iVar4 = 4;
    uVar1 = uVar3;
    do {
      iVar2 = iVar2 << 1;
      for (uVar1 = uVar1 * uVar1; 0xffff < uVar1; uVar1 = uVar1 >> 1) {
        iVar2 = iVar2 + 1;
      }
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
    uVar1 = uVar3 >> 4;
    uVar3 = uVar3 + 0x10;
    *(int *)(unaff_EDI + uVar1 * 4) = 0xa1 - iVar2;
  } while (uVar3 < 0x800);
  return;
}

/* ---- 100c1430 FUN_100c1430  size=64  callers=1  [todo] ----
 */
int FUN_100c1430(void)

{
  int iVar1;
  uint in_ECX;
  uint uVar2;
  int in_EDX;
  uint uVar3;
  int unaff_ESI;
  uint uVar4;
  
  iVar1 = 0;
  uVar2 = in_ECX | 0x100;
  do {
    uVar3 = uVar2 >> 7;
    uVar4 = uVar2 >> 8;
    uVar2 = uVar2 << 1;
    iVar1 = iVar1 + *(int *)(in_EDX + ((uint)(*(ushort *)(unaff_ESI + uVar4 * 2) >> 4) ^
                                      (int)-(uVar3 & 1) >> 4 & 0x7fU) * 4);
  } while (uVar2 < 0x10000);
  return iVar1;
}

/* ---- 100c1470 FUN_100c1470  size=87  callers=1  [todo] ----
 */
int FUN_100c1470(int param_1)

{
  uint in_EAX;
  int iVar1;
  uint in_ECX;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int unaff_EDI;
  
  uVar4 = 0x100;
  iVar1 = 0;
  uVar2 = in_ECX | 0x100;
  do {
    uVar3 = uVar2 << 1;
    iVar1 = iVar1 + *(int *)(unaff_EDI +
                            ((uint)(*(ushort *)
                                     (param_1 + ((uVar2 >> 8) + (uVar4 & in_EAX << 1) + uVar4) * 2)
                                   >> 4) ^ (int)-(uVar2 >> 7 & 1) >> 4 & 0x7fU) * 4);
    uVar4 = uVar4 & ~((uVar2 ^ in_EAX) << 1);
    uVar2 = uVar3;
    in_EAX = in_EAX << 1;
  } while (uVar3 < 0x10000);
  return iVar1;
}

/* ---- 100c14d0 FUN_100c14d0  size=61  callers=3  [todo] ----
 */
void FUN_100c14d0(undefined4 param_1,undefined4 param_2,uint param_3)

{
  int in_EAX;
  
  while (in_EAX != 0) {
    in_EAX = in_EAX + -1;
    FUN_100c12e0(param_3 >> ((byte)in_EAX & 0x1f) & 1);
  }
  return;
}

/* ---- 100c1510 FUN_100c1510  size=70  callers=2  [todo] ----
 */
void FUN_100c1510(undefined4 param_1,undefined4 param_2,uint param_3)

{
  int in_EAX;
  undefined4 local_4;
  
  local_4 = in_EAX;
  if (0 < in_EAX) {
    do {
      FUN_100c12e0(param_3 & 1);
      param_3 = param_3 >> 1;
      local_4 = local_4 + -1;
    } while (local_4 != 0);
  }
  return;
}

/* ---- 100c1560 FUN_100c1560  size=53  callers=2  [todo] ----
 */
int FUN_100c1560(void)

{
  int iVar1;
  byte in_CL;
  uint in_EDX;
  uint uVar2;
  uint uVar3;
  int unaff_ESI;
  int unaff_EDI;
  
  iVar1 = 0;
  uVar2 = in_EDX | 1 << (in_CL & 0x1f);
  while (uVar2 != 1) {
    uVar3 = uVar2 & 1;
    uVar2 = uVar2 >> 1;
    iVar1 = iVar1 + *(int *)(unaff_ESI +
                            ((uint)(*(ushort *)(unaff_EDI + uVar2 * 2) >> 4) ^
                            (int)-uVar3 >> 4 & 0x7fU) * 4);
  }
  return iVar1;
}

/* ---- 100c15a0 FUN_100c15a0  size=69  callers=2  [todo] ----
 */
int FUN_100c15a0(int param_1,int param_2)

{
  uint in_EAX;
  int iVar1;
  int in_ECX;
  uint uVar2;
  uint uVar3;
  
  iVar1 = 0;
  uVar3 = 1;
  for (; in_ECX != 0; in_ECX = in_ECX + -1) {
    uVar2 = in_EAX & 1;
    iVar1 = iVar1 + *(int *)(param_2 +
                            ((uint)(*(ushort *)(param_1 + uVar3 * 2) >> 4) ^
                            (int)-uVar2 >> 4 & 0x7fU) * 4);
    in_EAX = in_EAX >> 1;
    uVar3 = uVar3 * 2 | uVar2;
  }
  return iVar1;
}

/* ---- 100c15f0 FUN_100c15f0  size=55  callers=1  [todo] ----
 */
void FUN_100c15f0(void)

{
  int iVar1;
  undefined4 *in_EDX;
  undefined4 *puVar2;
  
  *(undefined2 *)((int)in_EDX + 2) = 0x400;
  *(undefined2 *)in_EDX = 0x400;
  puVar2 = in_EDX;
  for (iVar1 = 0x40; puVar2 = puVar2 + 1, iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0x4000400;
  }
  puVar2 = in_EDX + 0x41;
  for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0x4000400;
    puVar2 = puVar2 + 1;
  }
  puVar2 = in_EDX + 0x81;
  for (iVar1 = 0x80; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0x4000400;
    puVar2 = puVar2 + 1;
  }
  return;
}

/* ---- 100c1630 FUN_100c1630  size=168  callers=1  [todo] ----
 */
void FUN_100c1630(uint param_1)

{
  if (param_1 < 8) {
    FUN_100c12e0(0);
    FUN_100c14d0();
    return;
  }
  FUN_100c12e0(1);
  if (param_1 < 0x10) {
    FUN_100c12e0(0);
    FUN_100c14d0();
    return;
  }
  FUN_100c12e0(1);
  FUN_100c14d0();
  return;
}

/* ---- 100c16e0 FUN_100c16e0  size=261  callers=1  [todo] ----
 */
void FUN_100c16e0(ushort *param_1,undefined4 param_2,uint param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int in_EAX;
  int iVar4;
  int iVar5;
  uint uVar6;
  
  iVar5 = *(int *)(in_EAX + (uint)(*param_1 >> 4) * 4);
  iVar1 = *(int *)(in_EAX + ((param_1[1] ^ 0x7f0) >> 4) * 4);
  iVar2 = *(int *)(in_EAX + ((*param_1 ^ 0x7f0) >> 4) * 4);
  iVar3 = *(int *)(in_EAX + (uint)(param_1[1] >> 4) * 4);
  uVar6 = 0;
  do {
    if (param_3 <= uVar6) {
      return;
    }
    iVar4 = FUN_100c1560();
    *(int *)(param_4 + uVar6 * 4) = iVar4 + iVar5;
    uVar6 = uVar6 + 1;
  } while (uVar6 < 8);
  while( true ) {
    if (0xf < uVar6) {
      for (; uVar6 < param_3; uVar6 = uVar6 + 1) {
        iVar5 = FUN_100c1560();
        *(int *)(param_4 + uVar6 * 4) = iVar5 + iVar1 + iVar2;
      }
      return;
    }
    if (param_3 <= uVar6) break;
    iVar5 = FUN_100c1560();
    *(int *)(param_4 + uVar6 * 4) = iVar5 + iVar3 + iVar2;
    uVar6 = uVar6 + 1;
  }
  return;
}

/* ---- 100c17f0 FUN_100c17f0  size=53  callers=2  [todo] ----
 */
void FUN_100c17f0(void)

{
  int unaff_ESI;
  int unaff_EDI;
  
  FUN_100c16e0();
  *(undefined4 *)(unaff_ESI + 0x4808 + unaff_EDI * 4) = *(undefined4 *)(unaff_ESI + 0x404);
  return;
}

/* ---- 100c1830 FUN_100c1830  size=31  callers=1  [todo] ----
 */
void FUN_100c1830(undefined4 param_1)

{
  uint unaff_EBX;
  uint uVar1;
  
  uVar1 = 0;
  if (unaff_EBX != 0) {
    do {
      FUN_100c17f0(param_1);
      uVar1 = uVar1 + 1;
    } while (uVar1 < unaff_EBX);
  }
  return;
}

/* ---- 100c1850 FUN_100c1850  size=52  callers=2  [todo] ----
 */
void FUN_100c1850(undefined4 param_1,int param_2,undefined4 param_3)

{
  int *piVar1;
  int in_ECX;
  int unaff_EBX;
  
  FUN_100c1630();
  if (param_2 != 0) {
    piVar1 = (int *)(unaff_EBX + 0x4808 + in_ECX * 4);
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      FUN_100c17f0(param_3);
    }
  }
  return;
}

/* ---- 100c1890 FUN_100c1890  size=23  callers=2  [todo] ----
 */
void FUN_100c1890(void)

{
  undefined4 *in_EAX;
  int in_ECX;
  
  if (in_ECX != 0) {
    in_EAX[0xc] = in_EAX[0xc] + in_ECX;
    (*(code *)in_EAX[5])(*in_EAX);
  }
  return;
}

/* ---- 100c18b0 FUN_100c18b0  size=127  callers=3  [todo] ----
 */
int FUN_100c18b0(int *param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  uint uVar5;
  undefined4 *unaff_ESI;
  int iVar6;
  
  iVar6 = 0;
  uVar1 = (*(code *)unaff_ESI[2])(*unaff_ESI);
  unaff_ESI[10] = uVar1;
  iVar2 = (*(code *)unaff_ESI[4])(*unaff_ESI,(int)unaff_ESI + 0x30f29);
  if ((iVar2 != 0) &&
     (iVar6 = *(int *)((int)unaff_ESI + iVar2 * 4 + 0x30f21), iVar6 == unaff_ESI[0xb])) {
    uVar5 = unaff_ESI[10];
    if (0x111 < uVar5) {
      uVar5 = 0x111;
    }
    iVar3 = (*(code *)unaff_ESI[3])(*unaff_ESI);
    iVar3 = iVar3 + -1;
    for (pcVar4 = (char *)(iVar3 + iVar6);
        (pcVar4 != (char *)(uVar5 + iVar3) &&
        (*pcVar4 == pcVar4[-1 - *(int *)((int)unaff_ESI + iVar2 * 4 + 0x30f25)]));
        pcVar4 = pcVar4 + 1) {
    }
    iVar6 = (int)pcVar4 - iVar3;
  }
  unaff_ESI[0xc] = unaff_ESI[0xc] + 1;
  *param_1 = iVar2;
  return iVar6;
}

/* ---- 100c1930 FUN_100c1930  size=50  callers=1  [todo] ----
 */
int FUN_100c1930(int param_1)

{
  int in_EAX;
  int in_ECX;
  
  return *(int *)(in_ECX + 0x30d29 +
                 (uint)(*(ushort *)(in_ECX + 0x325dd + (in_EAX * 0x10 + param_1) * 2) >> 4) * 4) +
         *(int *)(in_ECX + 0x30d29 + (uint)(*(ushort *)(in_ECX + 0x32595 + in_EAX * 2) >> 4) * 4);
}

/* ---- 100c1970 FUN_100c1970  size=180  callers=2  [todo] ----
 */
int FUN_100c1970(int param_1)

{
  int iVar1;
  int in_EAX;
  int in_ECX;
  int in_EDX;
  
  if (in_EAX == 0) {
    return *(int *)(in_ECX + 0x30d29 +
                   ((*(ushort *)(in_ECX + 0x325dd + (in_EDX * 0x10 + param_1) * 2) ^ 0x7f0) >> 4) *
                   4) +
           *(int *)(in_ECX + 0x30d29 + (uint)(*(ushort *)(in_ECX + 0x32595 + in_EDX * 2) >> 4) * 4);
  }
  iVar1 = *(int *)(in_ECX + 0x30d29 +
                  ((*(ushort *)(in_ECX + 0x32595 + in_EDX * 2) ^ 0x7f0) >> 4) * 4);
  if (in_EAX == 1) {
    return iVar1 + *(int *)(in_ECX + 0x30d29 +
                           (uint)(*(ushort *)(in_ECX + 0x325ad + in_EDX * 2) >> 4) * 4);
  }
  return iVar1 + *(int *)(in_ECX + 0x30d29 +
                         ((uint)(*(ushort *)(in_ECX + 0x325c5 + in_EDX * 2) >> 4) ^
                         2 - in_EAX >> 4 & 0x7fU) * 4) +
                 *(int *)(in_ECX + 0x30d29 +
                         ((*(ushort *)(in_ECX + 0x325ad + in_EDX * 2) ^ 0x7f0) >> 4) * 4);
}

/* ---- 100c1a30 FUN_100c1a30  size=35  callers=1  [todo] ----
 */
int FUN_100c1a30(int param_1,int param_2)

{
  int iVar1;
  int extraout_ECX;
  
  iVar1 = FUN_100c1970(param_2);
  return iVar1 + *(int *)(extraout_ECX + 0x376a9 + (param_2 * 0x110 + param_1) * 4);
}

/* ---- 100c1a60 FUN_100c1a60  size=206  callers=1  [todo] ----
 */
void FUN_100c1a60(undefined4 *param_1)

{
  int iVar1;
  undefined4 uVar2;
  int in_EAX;
  int iVar3;
  int in_ECX;
  int iVar4;
  undefined4 uVar5;
  
  iVar1 = *(int *)(in_EAX * 0x30 + 0x541 + in_ECX);
  uVar5 = *(undefined4 *)(in_EAX * 0x30 + 0x545 + in_ECX);
  *(int *)(in_ECX + 0x18) = in_EAX;
  do {
    iVar4 = iVar1;
    iVar1 = in_EAX * 0x30 + in_ECX;
    if (*(int *)(iVar1 + 0x531) != 0) {
      iVar3 = iVar4 * 0x30 + in_ECX;
      *(undefined4 *)(iVar3 + 0x545) = 0xffffffff;
      *(undefined4 *)(iVar3 + 0x531) = 0;
      *(int *)(iVar3 + 0x541) = iVar4 + -1;
      if (*(int *)(iVar1 + 0x535) != 0) {
        *(undefined4 *)(iVar3 + 0x501) = 0;
        *(undefined4 *)(iVar3 + 0x511) = *(undefined4 *)(iVar1 + 0x539);
        *(undefined4 *)(iVar3 + 0x515) = *(undefined4 *)(iVar1 + 0x53d);
      }
    }
    iVar3 = iVar4 * 0x30;
    iVar1 = *(int *)(iVar3 + 0x541 + in_ECX);
    uVar2 = *(undefined4 *)(iVar3 + 0x545 + in_ECX);
    *(int *)(iVar3 + 0x541 + in_ECX) = in_EAX;
    *(undefined4 *)(iVar3 + 0x545 + in_ECX) = uVar5;
    uVar5 = uVar2;
    in_EAX = iVar4;
  } while (iVar4 != 0);
  *param_1 = *(undefined4 *)(in_ECX + 0x545);
  *(undefined4 *)(in_ECX + 0x1c) = *(undefined4 *)(in_ECX + 0x541);
  return;
}

/* ---- 100c1b30 FUN_100c1b30  size=4523  callers=1  [todo] ----
 */
ushort * FUN_100c1b30(ushort *param_1,uint param_2,int *param_3)

{
  char cVar1;
  char cVar2;
  undefined4 *puVar3;
  int iVar4;
  char *pcVar5;
  int *piVar6;
  int iVar7;
  ushort *puVar8;
  int iVar9;
  int iVar10;
  char *pcVar11;
  int iVar12;
  ushort *puVar13;
  undefined4 *puVar14;
  uint *puVar15;
  ushort *puVar16;
  char *pcVar17;
  uint uVar18;
  char *pcVar19;
  ushort *puVar20;
  uint uVar21;
  uint *puVar22;
  int *piVar23;
  int iVar24;
  ushort *puVar25;
  ushort *local_68;
  ushort *puStack_64;
  int *piStack_60;
  ushort *local_5c;
  ushort *puStack_58;
  int *local_54;
  char *pcStack_50;
  ushort *puStack_4c;
  ushort *puStack_48;
  int *piStack_44;
  ushort *puStack_40;
  ushort *puStack_3c;
  ushort *puStack_38;
  int iStack_34;
  ushort *puStack_30;
  ushort *puStack_2c;
  ushort *puStack_28;
  int iStack_24;
  uint auStack_20 [8];
  
  puVar3 = (undefined4 *)param_1;
  iVar7 = *(int *)((int)param_1 + 0x1c);
  if (*(int *)((int)param_1 + 0x18) != iVar7) {
    iVar4 = iVar7 * 0x30;
    iVar12 = *(int *)((int)param_1 + iVar4 + 0x541);
    *param_3 = *(int *)((int)param_1 + iVar4 + 0x545);
    *(undefined4 *)((int)param_1 + 0x1c) = *(undefined4 *)((int)param_1 + iVar4 + 0x541);
    return (ushort *)(iVar12 - iVar7);
  }
  *(undefined4 *)((int)param_1 + 0x18) = 0;
  *(undefined4 *)((int)param_1 + 0x1c) = 0;
  if (*(int *)((int)param_1 + 0x30) == 0) {
    local_5c = (ushort *)FUN_100c18b0(&local_68);
  }
  else {
    local_5c = *(ushort **)((int)param_1 + 0x20);
    local_68 = *(ushort **)((int)param_1 + 0x24);
  }
  local_54 = *(int **)((int)param_1 + 0x28);
  if (local_54 < (int *)0x2) {
    *param_3 = -1;
    return (ushort *)0x1;
  }
  if ((int *)0x111 < local_54) {
    local_54 = (int *)0x111;
  }
  pcVar5 = (char *)(**(code **)((int)param_1 + 0xc))(*(undefined4 *)param_1);
  puVar20 = local_5c;
  cVar1 = pcVar5[-1];
  pcVar19 = pcVar5 + -1;
  piStack_60 = (int *)((int)param_1 + 0x34);
  puStack_48 = (ushort *)0x0;
  puStack_58 = (ushort *)0x0;
  piVar6 = (int *)0x0;
  piStack_44 = (int *)0x0;
  do {
    pcVar11 = pcVar19 + -*piStack_60;
    *(int *)((int)auStack_20 + (int)piVar6) = *piStack_60;
    if ((cVar1 == pcVar11[-1]) && (*pcVar5 == *pcVar11)) {
      piVar23 = (int *)0x2;
      if ((int *)0x2 < local_54) {
        pcVar17 = pcVar5;
        do {
          pcVar17 = pcVar17 + 1;
          if (*pcVar17 != pcVar17[(int)(pcVar11 + -1) - (int)pcVar19]) break;
          piVar23 = (int *)((int)piVar23 + 1);
        } while (piVar23 < local_54);
      }
      *(int **)((int)(auStack_20 + 4) + (int)piVar6) = piVar23;
      if (*(int **)((int)(auStack_20 + 4) + (int)piStack_44) < piVar23) {
        puStack_48 = puStack_58;
        piStack_44 = piVar6;
      }
    }
    else {
      *(undefined4 *)((int)(auStack_20 + 4) + (int)piVar6) = 0;
    }
    puStack_58 = (ushort *)((int)puStack_58 + 1);
    piVar6 = piVar6 + 1;
    piStack_60 = piStack_60 + 1;
  } while (piVar6 < (int *)0x10);
  puVar8 = (ushort *)auStack_20[(int)(puStack_48 + 2)];
  puStack_38 = puVar8;
  if (*(ushort **)((int)param_1 + 0x2c) <= puVar8) {
    *param_3 = (int)puStack_48;
    FUN_100c1890();
    return puVar8;
  }
  if (*(ushort **)((int)param_1 + 0x2c) <= local_5c) {
    *param_3 = *(int *)((int)param_1 + (int)local_68 * 4 + 0x30f25) + 4;
    FUN_100c1890();
    return puVar20;
  }
  cVar2 = pcVar19[-1 - auStack_20[0]];
  if (((local_5c < (ushort *)0x2) && (cVar1 != cVar2)) && (puVar8 < (ushort *)0x2)) {
    *param_3 = -1;
    return (ushort *)0x1;
  }
  uVar18 = *(uint *)((int)param_1 + 0x44);
  piStack_60 = (int *)(param_2 & *(uint *)((int)param_1 + 0x58));
  *(uint *)((int)param_1 + 0x52d) = uVar18;
  if (uVar18 < 7) {
    iVar7 = FUN_100c1430();
  }
  else {
    iVar7 = FUN_100c1470(((uint)((byte)pcVar5[-2] >>
                                (8 - (byte)*(undefined4 *)((int)param_1 + 0x48) & 0x1f)) +
                         ((*(uint *)((int)param_1 + 0x54) & param_2) <<
                         ((byte)*(undefined4 *)((int)param_1 + 0x48) & 0x1f))) * 0x600 +
                         *(int *)((int)param_1 + 0x60));
  }
  iVar12 = uVar18 * 0x10 + (int)piStack_60;
  *(int *)((int)param_1 + 0x559) =
       *(int *)((int)param_1 +
               (uint)(*(ushort *)((int)param_1 + iVar12 * 2 + 0x323fd) >> 4) * 4 + 0x30d29) + iVar7;
  *(undefined4 *)((int)param_1 + 0x575) = 0xffffffff;
  *(undefined4 *)((int)param_1 + 0x561) = 0;
  puStack_40 = *(ushort **)
                ((int)param_1 +
                ((*(ushort *)((int)param_1 + iVar12 * 2 + 0x323fd) ^ 0x7f0) >> 4) * 4 + 0x30d29);
  puVar20 = (ushort *)
            (*(int *)((int)param_1 +
                     ((*(ushort *)((int)param_1 + uVar18 * 2 + 0x3257d) ^ 0x7f0) >> 4) * 4 + 0x30d29
                     ) + (int)puStack_40);
  puStack_3c = puVar20;
  if (cVar2 == cVar1) {
    iVar7 = FUN_100c1930(piStack_60);
    if ((char *)(iVar7 + (int)puVar20) < *(char **)((int)param_1 + 0x559)) {
      *(char **)((int)param_1 + 0x559) = (char *)(iVar7 + (int)puVar20);
      *(undefined4 *)((int)param_1 + 0x575) = 0;
      *(undefined4 *)((int)param_1 + 0x561) = 0;
    }
  }
  puStack_64 = puStack_38;
  if (puStack_38 <= local_5c) {
    puStack_64 = local_5c;
  }
  if (puStack_64 < (ushort *)0x2) {
    *param_3 = *(int *)((int)param_1 + 0x575);
    return (ushort *)0x1;
  }
  *(undefined4 *)((int)param_1 + 0x571) = 0;
  *(uint *)((int)param_1 + 0x549) = auStack_20[0];
  *(uint *)((int)param_1 + 0x551) = auStack_20[2];
  *(uint *)((int)param_1 + 0x54d) = auStack_20[1];
  *(uint *)((int)param_1 + 0x555) = auStack_20[3];
  puVar14 = (undefined4 *)((int)puStack_64 * 0x30 + 0x529 + (int)param_1);
  puVar20 = puStack_64;
  do {
    *puVar14 = 0x40000000;
    puVar20 = (ushort *)((int)puVar20 + -1);
    puVar14 = puVar14 + -0xc;
  } while ((ushort *)0x1 < puVar20);
  uVar18 = 0;
  do {
    uVar21 = auStack_20[uVar18 + 4];
    if (1 < uVar21) {
      iVar7 = FUN_100c1970(piStack_60);
      puVar15 = (uint *)(uVar21 * 0x30 + 0x545 + (int)param_1);
      piVar6 = (int *)((int)param_1 + ((int)piStack_60 * 0x110 + uVar21) * 4 + 0x376a9);
      do {
        pcVar5 = (char *)((int)puStack_3c + *piVar6 + iVar7);
        if (pcVar5 < (char *)puVar15[-7]) {
          puVar15[-7] = (uint)pcVar5;
          puVar15[-1] = 0;
          *puVar15 = uVar18;
          puVar15[-5] = 0;
        }
        uVar21 = uVar21 - 1;
        piVar6 = piVar6 + -1;
        puVar15 = puVar15 + -0xc;
      } while (1 < uVar21);
    }
    uVar18 = uVar18 + 1;
  } while (uVar18 < 4);
  puStack_38 = (ushort *)
               (*(int *)((int)param_1 +
                        (uint)(*(ushort *)
                                ((int)param_1 + *(int *)((int)param_1 + 0x44) * 2 + 0x3257d) >> 4) *
                        4 + 0x30d29) + (int)puStack_40);
  puVar20 = (ushort *)(auStack_20[4] + 1);
  if (auStack_20[4] < 2) {
    puVar20 = (ushort *)0x2;
  }
  if (puVar20 <= local_5c) {
    puVar13 = (ushort *)0x0;
    puVar8 = *(ushort **)((int)param_1 + 0x30f29);
    while (puVar8 < puVar20) {
      iVar7 = (int)puVar13 * 4;
      puVar13 = puVar13 + 1;
      puVar8 = *(ushort **)((int)param_1 + iVar7 + 0x30f31);
    }
    local_54 = (int *)((int)param_1 + (int)(puVar20 + (int)piStack_60 * 0x88) * 4 + 0x32e61);
    piStack_44 = (int *)((int)puVar20 * 0x30 + 0x545 + (int)param_1);
    param_1 = puVar13;
    while( true ) {
      uVar18 = *(uint *)((int)puVar3 + (int)puVar13 * 4 + 0x30f2d);
      puVar8 = puVar20 + -1;
      if ((ushort *)0x4 < puVar20) {
        puVar8 = (ushort *)0x3;
      }
      if (uVar18 < 0x80) {
        iVar7 = *(int *)((int)puVar3 + ((int)puVar8 * 0x80 + uVar18) * 4 + 0x31bbd);
      }
      else {
        iVar7 = (-(uint)(uVar18 < 0x20000) & 0xfffffff6) + 0x10;
        iVar7 = *(int *)((int)puVar3 +
                        ((uint)*(byte *)((uVar18 >> ((byte)iVar7 & 0x1f)) + 0x30529 + (int)puVar3) +
                        ((int)puVar8 * 0x20 + iVar7) * 2) * 4 + 0x317bd) +
                *(int *)((int)puVar3 + (uVar18 & 0xf) * 4 + 0x323bd);
        puVar13 = param_1;
      }
      pcVar5 = (char *)((int)puStack_38 + iVar7 + *local_54);
      if (pcVar5 < (char *)piStack_44[-7]) {
        piStack_44[-7] = (int)pcVar5;
        piStack_44[-1] = 0;
        *piStack_44 = uVar18 + 4;
        piStack_44[-5] = 0;
      }
      if ((puVar20 == *(ushort **)((int)puVar3 + (int)puVar13 * 4 + 0x30f29)) &&
         (puVar13 = puVar13 + 1, param_1 = puVar13, puVar13 == local_68)) break;
      local_54 = local_54 + 1;
      puVar20 = (ushort *)((int)puVar20 + 1);
      piStack_44 = piStack_44 + 0xc;
    }
  }
  local_68 = (ushort *)0x1;
  if (puStack_64 != (ushort *)0x1) {
    do {
      puStack_28 = (ushort *)FUN_100c18b0(&piStack_44);
      if ((ushort *)puVar3[0xb] <= puStack_28) {
        puVar3[9] = piStack_44;
        puVar3[8] = puStack_28;
        break;
      }
      uVar18 = param_2 + 1;
      iVar12 = (int)local_68 * 0x30;
      iVar7 = *(int *)(iVar12 + 0x531 + (int)puVar3);
      pcVar5 = *(char **)(iVar12 + 0x541 + (int)puVar3);
      if (iVar7 == 0) {
        iVar4 = *(int *)((int)pcVar5 * 0x30 + 0x52d + (int)puVar3);
      }
      else {
        pcVar5 = pcVar5 + -1;
        if (*(int *)((int)puVar3 + iVar12 + 0x535) == 0) {
          iVar4 = *(int *)(&DAT_100ed7ac + *(int *)((int)pcVar5 * 0x30 + 0x52d + (int)puVar3) * 4);
        }
        else {
          iVar4 = *(int *)(*(int *)((int)puVar3 + iVar12 + 0x539) * 0x30 + 0x52d + (int)puVar3);
          if (*(uint *)((int)puVar3 + iVar12 + 0x53d) < 4) {
            iVar4 = *(int *)(&DAT_100ed7ac + *(int *)(&DAT_100ed80c + iVar4 * 4) * 4);
          }
          else {
            iVar4 = *(int *)(&DAT_100ed7ac + *(int *)(&DAT_100ed7dc + iVar4 * 4) * 4);
          }
        }
      }
      if (pcVar5 == (char *)((int)local_68 + -1)) {
        if (*(int *)((int)puVar3 + iVar12 + 0x545) == 0) {
          piStack_60 = *(int **)(&DAT_100ed83c + iVar4 * 4);
        }
        else {
          piStack_60 = *(int **)(&DAT_100ed7ac + iVar4 * 4);
        }
      }
      else {
        if ((iVar7 == 0) || (*(int *)((int)puVar3 + iVar12 + 0x535) == 0)) {
          param_1 = *(ushort **)((int)puVar3 + iVar12 + 0x545);
          if (param_1 < 4) {
            piStack_60 = *(int **)(&DAT_100ed80c + iVar4 * 4);
          }
          else {
            piStack_60 = *(int **)(&DAT_100ed7dc + iVar4 * 4);
          }
        }
        else {
          param_1 = *(ushort **)((int)puVar3 + iVar12 + 0x53d);
          pcVar5 = *(char **)((int)puVar3 + iVar12 + 0x539);
          piStack_60 = *(int **)(&DAT_100ed80c + iVar4 * 4);
        }
        iVar7 = (int)pcVar5 * 0x30;
        if (param_1 < 4) {
          auStack_20[0] = *(uint *)((int)puVar3 + (int)param_1 * 4 + iVar7 + 0x549);
          uVar21 = 1;
          if (param_1 != (ushort *)0x0) {
            uVar21 = (int)param_1 + 1;
            puVar15 = auStack_20;
            puVar22 = (uint *)((int)puVar3 + iVar7 + 0x549);
            for (; puVar15 = puVar15 + 1, param_1 != (ushort *)0x0;
                param_1 = (ushort *)((int)param_1 - 1)) {
              *puVar15 = *puVar22;
              puVar22 = puVar22 + 1;
            }
            if (3 < uVar21) goto LAB_100c2253;
          }
          puVar15 = (uint *)((int)puVar3 + uVar21 * 4 + iVar7 + 0x549);
          puVar22 = auStack_20 + uVar21;
          for (iVar4 = 4 - uVar21; iVar4 != 0; iVar4 = iVar4 + -1) {
            *puVar22 = *puVar15;
            puVar15 = puVar15 + 1;
            puVar22 = puVar22 + 1;
          }
        }
        else {
          auStack_20[2] = *(undefined4 *)((int)puVar3 + iVar7 + 0x54d);
          auStack_20[0] = (int)param_1 - 4;
          auStack_20[1] = *(undefined4 *)((int)puVar3 + iVar7 + 0x549);
          auStack_20[3] = *(undefined4 *)((int)puVar3 + iVar7 + 0x551);
        }
      }
LAB_100c2253:
      uVar21 = auStack_20[0];
      *(int **)((int)puVar3 + iVar12 + 0x52d) = piStack_60;
      *(uint *)((int)puVar3 + iVar12 + 0x54d) = auStack_20[1];
      puStack_48 = *(ushort **)((int)puVar3 + iVar12 + 0x529);
      *(uint *)((int)puVar3 + iVar12 + 0x549) = auStack_20[0];
      *(uint *)((int)puVar3 + iVar12 + 0x551) = auStack_20[2];
      *(uint *)((int)puVar3 + iVar12 + 0x555) = auStack_20[3];
      puStack_58 = (ushort *)0x0;
      iVar7 = (*(code *)puVar3[3])(*puVar3);
      cVar1 = *(char *)(iVar7 + -1);
      local_5c = (ushort *)(iVar7 + -1);
      cVar2 = *(char *)((int)local_5c + (-1 - uVar21));
      puStack_3c = (ushort *)((int)local_5c + (-1 - uVar21));
      piVar6 = (int *)(uVar18 & puVar3[0x16]);
      puStack_38 = (ushort *)((int)puVar3 + (int)(piVar6 + (int)piStack_60 * 4) * 2 + 0x323fd);
      pcStack_50 = (char *)(*(int *)((int)puVar3 + (uint)(*puStack_38 >> 4) * 4 + 0x30d29) +
                           (int)puStack_48);
      local_54 = piVar6;
      if (piStack_60 < 7) {
        iVar7 = FUN_100c1430();
        piVar6 = local_54;
      }
      else {
        iVar7 = FUN_100c1470(((uint)(*(byte *)(iVar7 + -2) >> (8 - (byte)puVar3[0x12] & 0x1f)) +
                             ((puVar3[0x15] & uVar18) << ((byte)puVar3[0x12] & 0x1f))) * 0x600 +
                             puVar3[0x18]);
      }
      pcStack_50 = (char *)((int)pcStack_50 + iVar7);
      if (pcStack_50 < *(char **)((int)puVar3 + iVar12 + 0x559)) {
        *(char **)((int)puVar3 + iVar12 + 0x559) = pcStack_50;
        *(ushort **)((int)puVar3 + iVar12 + 0x571) = local_68;
        *(undefined4 *)((int)puVar3 + iVar12 + 0x575) = 0xffffffff;
        *(undefined4 *)((int)puVar3 + iVar12 + 0x561) = 0;
        puStack_58 = (ushort *)0x1;
      }
      iStack_24 = *(int *)((int)puVar3 + ((*puStack_38 ^ 0x7f0) >> 4) * 4 + 0x30d29) +
                  (int)puStack_48;
      iVar7 = *(int *)((int)puVar3 +
                      ((*(ushort *)((int)puVar3 + (int)piStack_60 * 2 + 0x3257d) ^ 0x7f0) >> 4) * 4
                      + 0x30d29) + iStack_24;
      iStack_34 = iVar7;
      if ((cVar2 == cVar1) &&
         ((local_68 <= *(ushort **)((int)puVar3 + iVar12 + 0x571) ||
          (*(int *)((int)puVar3 + iVar12 + 0x575) != 0)))) {
        iVar4 = FUN_100c1930(piVar6);
        if ((uint)(iVar4 + iVar7) <= *(uint *)((int)puVar3 + iVar12 + 0x559)) {
          *(int *)((int)puVar3 + iVar12 + 0x559) = iVar4 + iVar7;
          *(ushort **)((int)puVar3 + iVar12 + 0x571) = local_68;
          *(undefined4 *)((int)puVar3 + iVar12 + 0x575) = 0;
          *(undefined4 *)((int)puVar3 + iVar12 + 0x561) = 0;
          puStack_58 = (ushort *)0x1;
        }
      }
      pcVar5 = pcStack_50;
      puStack_48 = (ushort *)puVar3[10];
      if ((ushort *)(0xfff - (int)local_68) < (ushort *)puVar3[10]) {
        puStack_48 = (ushort *)(0xfff - (int)local_68);
      }
      if ((ushort *)0x1 < puStack_48) {
        puVar20 = (ushort *)puVar3[0xb];
        puStack_4c = puStack_48;
        if (puVar20 < puStack_48) {
          puStack_4c = puVar20;
        }
        if ((puStack_58 == (ushort *)0x0) && (cVar2 != cVar1)) {
          puVar8 = (ushort *)((int)puVar20 + 1);
          if (puStack_48 < (ushort *)((int)puVar20 + 1)) {
            puVar8 = puStack_48;
          }
          puVar20 = (ushort *)0x1;
          if ((ushort *)0x1 < puVar8) {
            puVar13 = local_5c;
            do {
              puVar13 = (ushort *)((int)puVar13 + 1);
              if (*(char *)puVar13 != *(char *)(((int)puStack_3c - (int)local_5c) + (int)puVar13))
              break;
              puVar20 = (ushort *)((int)puVar20 + 1);
            } while (puVar20 < puVar8);
          }
          puStack_38 = (ushort *)((int)puVar20 + -1);
          if ((ushort *)0x1 < puStack_38) {
            uVar21 = param_2 + 2 & puVar3[0x16];
            iVar7 = *(int *)((int)puVar3 +
                            ((*(ushort *)
                               ((int)puVar3 +
                               (*(int *)(&DAT_100ed7ac + (int)piStack_60 * 4) * 0x10 + uVar21) * 2 +
                               0x323fd) ^ 0x7f0) >> 4) * 4 + 0x30d29);
            iVar12 = *(int *)((int)puVar3 +
                             ((*(ushort *)
                                ((int)puVar3 +
                                *(int *)(&DAT_100ed7ac + (int)piStack_60 * 4) * 2 + 0x3257d) ^ 0x7f0
                              ) >> 4) * 4 + 0x30d29);
            puVar20 = (ushort *)((int)puVar20 + (int)local_68);
            if (puStack_64 < puVar20) {
              puVar14 = (undefined4 *)((int)puStack_64 * 0x30 + 0x529 + (int)puVar3);
              iVar4 = (int)puVar20 - (int)puStack_64;
              puStack_64 = (ushort *)((int)puStack_64 + iVar4);
              do {
                puVar14 = puVar14 + 0xc;
                iVar4 = iVar4 + -1;
                *puVar14 = 0x40000000;
              } while (iVar4 != 0);
            }
            iVar4 = FUN_100c1a30(puStack_38,uVar21);
            puVar14 = (undefined4 *)((int)puVar20 * 0x30 + 0x529 + (int)puVar3);
            if (pcVar5 + iVar4 + iVar7 + iVar12 < (char *)*puVar14) {
              *puVar14 = pcVar5 + iVar4 + iVar7 + iVar12;
              puVar14[6] = (char *)((int)local_68 + 1);
              puVar14[7] = 0;
              puVar14[2] = 1;
              puVar14[3] = 0;
            }
          }
        }
        puStack_40 = (ushort *)0x2;
        param_1 = (ushort *)0x0;
        do {
          pcVar5 = (char *)((int)local_5c - auStack_20[(int)param_1]);
          puStack_58 = (ushort *)(pcVar5 + -1);
          if (((char)*local_5c == pcVar5[-1]) && (*(char *)((int)local_5c + 1) == *pcVar5)) {
            puVar20 = (ushort *)0x2;
            if ((ushort *)0x2 < puStack_4c) {
              puVar8 = local_5c + 1;
              do {
                if ((char)*puVar8 != *(char *)(((int)puStack_58 - (int)local_5c) + (int)puVar8))
                break;
                puVar20 = (ushort *)((int)puVar20 + 1);
                puVar8 = (ushort *)((int)puVar8 + 1);
              } while (puVar20 < puStack_4c);
            }
            puVar8 = (ushort *)((int)puVar20 + (int)local_68);
            if (puStack_64 < puVar8) {
              iVar12 = (int)puStack_64 * 0x30;
              iVar7 = (int)puVar8 - (int)puStack_64;
              puStack_64 = (ushort *)((int)puStack_64 + iVar7);
              puVar14 = (undefined4 *)(iVar12 + 0x529 + (int)puVar3);
              do {
                puVar14 = puVar14 + 0xc;
                iVar7 = iVar7 + -1;
                *puVar14 = 0x40000000;
              } while (iVar7 != 0);
            }
            puStack_2c = puVar20;
            iVar7 = FUN_100c1970(local_54);
            puStack_30 = (ushort *)(iVar7 + iStack_34);
            puStack_3c = puVar20 + (int)local_54 * 0x88;
            piVar6 = (int *)((int)puVar3 + (int)puStack_3c * 4 + 0x376a9);
            puVar15 = (uint *)((int)puVar8 * 0x30 + 0x545 + (int)puVar3);
            puVar8 = puVar20;
            do {
              if ((char *)(*piVar6 + (int)puStack_30) < (char *)puVar15[-7]) {
                puVar15[-7] = (uint)(*piVar6 + (int)puStack_30);
                puVar15[-1] = (uint)local_68;
                *puVar15 = (uint)param_1;
                puVar15[-5] = 0;
              }
              puVar8 = (ushort *)((int)puVar8 + -1);
              piVar6 = piVar6 + -1;
              puVar15 = puVar15 + -0xc;
            } while ((ushort *)0x1 < puVar8);
            if (param_1 == (ushort *)0x0) {
              puStack_40 = (ushort *)((int)puVar20 + 1);
            }
            puVar8 = (ushort *)((int)puVar20 + 1);
            puVar13 = (ushort *)(puVar3[0xb] + (int)puVar8);
            if (puStack_48 < (ushort *)(puVar3[0xb] + (int)puVar8)) {
              puVar13 = puStack_48;
            }
            if (puVar8 < puVar13) {
              pcVar5 = (char *)((int)puVar8 + (int)local_5c);
              do {
                if (*pcVar5 != pcVar5[(int)puStack_58 - (int)local_5c]) break;
                puVar8 = (ushort *)((int)puVar8 + 1);
                pcVar5 = pcVar5 + 1;
              } while (puVar8 < puVar13);
            }
            pcStack_50 = (char *)((int)puVar8 + (-1 - (int)puVar20));
            if ((char *)0x1 < pcStack_50) {
              puStack_38 = (ushort *)((int)puVar20 + uVar18 & puVar3[0x15]);
              iVar9 = FUN_100c1470(((uint)((byte)((char *)((int)local_5c + -1))[(int)puVar20] >>
                                          (8 - (byte)puVar3[0x12] & 0x1f)) +
                                   ((int)puStack_38 << ((byte)puVar3[0x12] & 0x1f))) * 0x600 +
                                   puVar3[0x18]);
              puVar13 = puStack_2c;
              puVar8 = puStack_30;
              iVar7 = *(int *)((int)puVar3 +
                              (uint)(*(ushort *)
                                      ((int)puVar3 +
                                      (((uint)((int)puVar20 + uVar18) & puVar3[0x16]) +
                                      *(int *)(&DAT_100ed80c + (int)piStack_60 * 4) * 0x10) * 2 +
                                      0x323fd) >> 4) * 4 + 0x30d29);
              iVar12 = *(int *)((int)puVar3 + (int)puStack_3c * 4 + 0x376a9);
              uVar21 = (uint)((int)puStack_2c + param_2 + 2) & puVar3[0x16];
              iVar4 = *(int *)((int)puVar3 +
                              ((*(ushort *)
                                 ((int)puVar3 +
                                 (*(int *)(&DAT_100ed7ac +
                                          *(int *)(&DAT_100ed80c + (int)piStack_60 * 4) * 4) * 0x10
                                 + uVar21) * 2 + 0x323fd) ^ 0x7f0) >> 4) * 4 + 0x30d29);
              iVar10 = *(int *)((int)puVar3 +
                               ((*(ushort *)
                                  ((int)puVar3 +
                                  *(int *)(&DAT_100ed7ac +
                                          *(int *)(&DAT_100ed80c + (int)piStack_60 * 4) * 4) * 2 +
                                  0x3257d) ^ 0x7f0) >> 4) * 4 + 0x30d29);
              puVar20 = (ushort *)(pcStack_50 + (int)puStack_2c + 1 + (int)local_68);
              if (puStack_64 < puVar20) {
                puStack_2c = (ushort *)((int)puStack_64 * 0x30 + 0x529 + (int)puVar3);
                iVar24 = (int)puVar20 - (int)puStack_64;
                puStack_64 = (ushort *)((int)puStack_64 + iVar24);
                puVar16 = puStack_2c;
                do {
                  puVar16 = puVar16 + 0x18;
                  iVar24 = iVar24 + -1;
                  puVar16[0] = 0;
                  puVar16[1] = 0x4000;
                } while (iVar24 != 0);
              }
              puStack_30 = puVar20;
              iVar24 = FUN_100c1a30(pcStack_50,uVar21);
              puVar14 = (undefined4 *)((int)puVar20 * 0x30 + 0x529 + (int)puVar3);
              pcVar5 = (char *)((int)puVar8 + iVar24 + iVar4 + iVar10 + iVar9 + iVar7 + iVar12);
              if (pcVar5 < (char *)*puVar14) {
                *puVar14 = pcVar5;
                puVar14[6] = (char *)((int)puVar13 + 1) + (int)local_68;
                puVar14[4] = local_68;
                puVar14[7] = 0;
                puVar14[2] = 1;
                puVar14[3] = 1;
                puVar14[5] = param_1;
              }
            }
          }
          param_1 = (ushort *)((int)param_1 + 1);
        } while (param_1 < 4);
        puVar20 = puStack_28;
        if (puStack_4c < puStack_28) {
          iVar7 = 0;
          puVar20 = *(ushort **)((int)puVar3 + 0x30f29);
          while (puVar20 < puStack_4c) {
            iVar12 = iVar7 * 4;
            iVar7 = iVar7 + 2;
            puVar20 = *(ushort **)((int)puVar3 + iVar12 + 0x30f31);
          }
          *(ushort **)((int)puVar3 + iVar7 * 4 + 0x30f29) = puStack_4c;
          piStack_44 = (int *)(iVar7 + 2);
          puVar20 = puStack_4c;
        }
        if (puStack_40 <= puVar20) {
          iStack_24 = *(int *)((int)puVar3 +
                              (uint)(*(ushort *)((int)puVar3 + (int)piStack_60 * 2 + 0x3257d) >> 4)
                              * 4 + 0x30d29) + iStack_24;
          if (puStack_64 < (ushort *)((int)puVar20 + (int)local_68)) {
            iVar12 = (int)puStack_64 * 0x30;
            iVar7 = ((int)puVar20 + (int)local_68) - (int)puStack_64;
            puStack_64 = (ushort *)((int)puStack_64 + iVar7);
            puVar14 = (undefined4 *)(iVar12 + 0x529 + (int)puVar3);
            do {
              puVar14 = puVar14 + 0xc;
              iVar7 = iVar7 + -1;
              *puVar14 = 0x40000000;
            } while (iVar7 != 0);
          }
          param_1 = (ushort *)0x0;
          puVar20 = *(ushort **)((int)puVar3 + 0x30f29);
          while (puVar20 < puStack_40) {
            iVar7 = (int)param_1 * 4;
            param_1 = (ushort *)((int)param_1 + 2);
            puVar20 = *(ushort **)((int)puVar3 + iVar7 + 0x30f31);
          }
          puVar20 = *(ushort **)((int)puVar3 + (int)param_1 * 4 + 0x30f2d);
          iVar7 = (-(uint)(puVar20 < (ushort *)0x20000) & 0xfffffff6) + 0x10;
          puStack_3c = (ushort *)
                       ((uint)*(byte *)(((uint)puVar20 >> ((byte)iVar7 & 0x1f)) + 0x30529 +
                                       (int)puVar3) + iVar7 * 2);
          puStack_4c = (ushort *)
                       ((int)puVar3 + (int)(puStack_40 + (int)local_54 * 0x88) * 4 + 0x32e61);
          local_54 = (int *)((int)((int)puStack_40 + (int)local_68) * 0x30 + 0x545 + (int)puVar3);
          puVar13 = local_5c;
          puVar8 = puStack_40;
          puStack_58 = puVar20;
          do {
            puVar25 = (ushort *)((int)puVar8 + 1);
            puVar16 = puVar8 + -1;
            if ((ushort *)0x4 < puVar8) {
              puVar16 = (ushort *)0x3;
            }
            if (puVar20 < (ushort *)0x80) {
              iVar7 = *(int *)((int)puVar3 + (int)(puVar20 + (int)puVar16 * 0x40) * 4 + 0x31bbd);
            }
            else {
              iVar7 = *(int *)((int)puVar3 + (int)(puStack_3c + (int)puVar16 * 0x20) * 4 + 0x317bd)
                      + *(int *)((int)puVar3 + ((uint)puVar20 & 0xf) * 4 + 0x323bd);
            }
            puStack_40 = (ushort *)(*(int *)puStack_4c + iStack_24 + iVar7);
            if (puStack_40 < (ushort *)local_54[-7]) {
              local_54[-7] = (int)puStack_40;
              local_54[-1] = (int)local_68;
              *local_54 = (int)(puVar20 + 2);
              local_54[-5] = 0;
            }
            if (puVar8 == *(ushort **)((int)puVar3 + (int)param_1 * 4 + 0x30f29)) {
              pcVar5 = (char *)((int)puVar13 + (-1 - (int)puVar20));
              puVar20 = (ushort *)(puVar3[0xb] + (int)puVar25);
              if (puStack_48 < (ushort *)(puVar3[0xb] + (int)puVar25)) {
                puVar20 = puStack_48;
              }
              puVar16 = puVar25;
              if (puVar25 < puVar20) {
                puStack_28 = (ushort *)((int)puVar13 - (int)pcVar5);
                pcVar5 = pcVar5 + (int)puVar25;
                do {
                  puVar13 = local_5c;
                  if (*(char *)((int)puStack_28 + (int)pcVar5) != *pcVar5) break;
                  puVar16 = (ushort *)((int)puVar16 + 1);
                  pcVar5 = pcVar5 + 1;
                } while (puVar16 < puVar20);
              }
              pcStack_50 = (char *)((int)puVar16 + (-1 - (int)puVar8));
              puStack_38 = puVar25;
              if ((char *)0x1 < pcStack_50) {
                puStack_2c = (ushort *)(param_2 + (int)puVar25 & puVar3[0x16]);
                puStack_28 = (ushort *)(uint)(byte)((char *)((int)puVar13 + -1))[(int)puVar25];
                iVar10 = FUN_100c1470(((uint)(*(byte *)((int)(puVar13 + -1) + (int)puVar25) >>
                                             (8 - (byte)puVar3[0x12] & 0x1f)) +
                                      (((uint)(param_2 + (int)puVar25) & puVar3[0x15]) <<
                                      ((byte)puVar3[0x12] & 0x1f))) * 0x600 + puVar3[0x18]);
                puVar25 = puStack_38;
                puVar8 = puStack_40;
                iVar7 = *(int *)((int)puVar3 +
                                (uint)(*(ushort *)
                                        ((int)puVar3 +
                                        (*(int *)(&DAT_100ed7dc + (int)piStack_60 * 4) * 0x10 +
                                        (int)puStack_2c) * 2 + 0x323fd) >> 4) * 4 + 0x30d29);
                uVar21 = (int)puStack_2c + 1U & puVar3[0x16];
                iVar12 = *(int *)((int)puVar3 +
                                 ((*(ushort *)
                                    ((int)puVar3 +
                                    (*(int *)(&DAT_100ed7ac +
                                             *(int *)(&DAT_100ed7dc + (int)piStack_60 * 4) * 4) *
                                     0x10 + uVar21) * 2 + 0x323fd) ^ 0x7f0) >> 4) * 4 + 0x30d29);
                iVar4 = *(int *)((int)puVar3 +
                                ((*(ushort *)
                                   ((int)puVar3 +
                                   *(int *)(&DAT_100ed7ac +
                                           *(int *)(&DAT_100ed7dc + (int)piStack_60 * 4) * 4) * 2 +
                                   0x3257d) ^ 0x7f0) >> 4) * 4 + 0x30d29);
                puVar20 = (ushort *)((char *)((int)puStack_38 + (int)pcStack_50) + (int)local_68);
                if (puStack_64 < puVar20) {
                  puStack_28 = (ushort *)((int)puStack_64 * 0x30 + 0x529 + (int)puVar3);
                  iVar9 = (int)puVar20 - (int)puStack_64;
                  puStack_64 = (ushort *)((int)puStack_64 + iVar9);
                  puVar13 = puStack_28;
                  do {
                    puVar13 = puVar13 + 0x18;
                    iVar9 = iVar9 + -1;
                    puVar13[0] = 0;
                    puVar13[1] = 0x4000;
                  } while (iVar9 != 0);
                }
                puStack_2c = puVar20;
                iVar9 = FUN_100c1a30(pcStack_50,uVar21);
                puVar14 = (undefined4 *)((int)puVar20 * 0x30 + 0x529 + (int)puVar3);
                pcVar5 = (char *)((int)puVar8 + iVar9 + iVar12 + iVar4 + iVar10 + iVar7);
                puVar13 = local_5c;
                if (pcVar5 < (char *)*puVar14) {
                  *puVar14 = pcVar5;
                  puVar14[4] = local_68;
                  puVar14[6] = (char *)((int)puVar25 + (int)local_68);
                  puVar14[7] = 0;
                  puVar14[2] = 1;
                  puVar14[3] = 1;
                  puVar14[5] = puStack_58 + 2;
                }
              }
              param_1 = (ushort *)((int)param_1 + 2);
              if (param_1 == (ushort *)piStack_44) break;
              puVar20 = *(ushort **)((int)puVar3 + (int)param_1 * 4 + 0x30f2d);
              puStack_58 = puVar20;
              if ((ushort *)0x7f < puVar20) {
                iVar7 = (-(uint)(puVar20 < (ushort *)0x20000) & 0xfffffff6) + 0x10;
                puStack_3c = (ushort *)
                             ((uint)*(byte *)(((uint)puVar20 >> ((byte)iVar7 & 0x1f)) + 0x30529 +
                                             (int)puVar3) + iVar7 * 2);
              }
            }
            puStack_4c = puStack_4c + 2;
            local_54 = local_54 + 0xc;
            puVar8 = puVar25;
          } while( true );
        }
      }
      local_68 = (ushort *)((int)local_68 + 1);
      param_2 = uVar18;
    } while (local_68 != puStack_64);
  }
  puVar20 = (ushort *)FUN_100c1a60(param_3);
  return puVar20;
}

/* ---- 100c2d00 FUN_100c2d00  size=762  callers=1  [todo] ----
 */
uint FUN_100c2d00(uint *param_1)

{
  int *piVar1;
  char *pcVar2;
  char *pcVar3;
  uint *puVar4;
  char *pcVar5;
  char *pcVar6;
  undefined4 *unaff_EBX;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint local_18;
  uint local_14;
  uint local_10;
  int *piStack_c;
  int *piStack_8;
  uint uStack_4;
  
  uVar7 = 0;
  if (unaff_EBX[0xc] == 0) {
    local_14 = FUN_100c18b0(&local_18);
  }
  else {
    local_14 = unaff_EBX[8];
    local_18 = unaff_EBX[9];
  }
  uVar8 = local_18;
  local_10 = unaff_EBX[10];
  *param_1 = 0xffffffff;
  if (local_10 < 2) {
    return 1;
  }
  if (0x111 < local_10) {
    local_10 = 0x111;
  }
  pcVar2 = (char *)(*(code *)unaff_EBX[3])(*unaff_EBX);
  uVar10 = local_14;
  piStack_c = unaff_EBX + 0xd;
  pcVar3 = pcVar2 + -1;
  uStack_4 = 0;
  piStack_8 = (int *)0x0;
  do {
    pcVar5 = pcVar3 + -*piStack_c;
    if ((*pcVar3 == pcVar5[-1]) && (*pcVar2 == *pcVar5)) {
      uVar9 = 2;
      if (2 < local_10) {
        pcVar6 = pcVar2;
        do {
          pcVar6 = pcVar6 + 1;
          uVar8 = local_18;
          if (*pcVar6 != pcVar6[(int)(pcVar5 + -1) - (int)pcVar3]) break;
          uVar9 = uVar9 + 1;
        } while (uVar9 < local_10);
      }
      if ((uint)unaff_EBX[0xb] <= uVar9) {
        *param_1 = uVar7;
        FUN_100c1890();
        return uVar9;
      }
      if (piStack_8 < uVar9) {
        piStack_8 = (int *)uVar9;
        uStack_4 = uVar7;
      }
    }
    piVar1 = piStack_8;
    uVar7 = uVar7 + 1;
    piStack_c = piStack_c + 1;
  } while (uVar7 < 4);
  if ((uint)unaff_EBX[0xb] <= local_14) {
    *param_1 = *(int *)((int)unaff_EBX + uVar8 * 4 + 0x30f25) + 4;
    FUN_100c1890();
    return uVar10;
  }
  local_18 = 0;
  if (1 < local_14) {
    local_18 = *(uint *)((int)unaff_EBX + uVar8 * 4 + 0x30f25);
    if (2 < uVar8) {
      puVar4 = (uint *)((int)unaff_EBX + uVar8 * 4 + 0x30f1d);
      do {
        if ((local_14 != puVar4[-1] + 1) || (local_18 >> 7 <= *puVar4)) break;
        local_14 = puVar4[-1];
        local_18 = *puVar4;
        puVar4 = puVar4 + -2;
        uVar8 = uVar8 - 2;
      } while (2 < uVar8);
    }
    if ((local_14 == 2) && (0x7f < local_18)) {
      local_14 = 1;
    }
  }
  uVar7 = local_14;
  if ((1 < piStack_8) &&
     (((local_14 <= (int)piStack_8 + 1U || ((local_14 <= (int)piStack_8 + 2U && (0x1ff < local_18)))
       ) || ((local_14 <= (int)piStack_8 + 3U && (0x7fff < local_18)))))) {
    *param_1 = uStack_4;
    FUN_100c1890();
    return (uint)piVar1;
  }
  if ((1 < local_14) && (2 < local_10)) {
    uVar8 = FUN_100c18b0(unaff_EBX + 9);
    unaff_EBX[8] = uVar8;
    if ((uVar8 < 2) ||
       (((((uVar10 = *(uint *)((int)unaff_EBX + unaff_EBX[9] * 4 + 0x30f25), uVar8 < uVar7 ||
           (local_18 <= uVar10)) && ((uVar8 != uVar7 + 1 || (local_18 < uVar10 >> 7)))) &&
         (uVar8 <= uVar7 + 1)) &&
        (((uVar8 + 1 < uVar7 || (uVar7 < 3)) || (local_18 >> 7 <= uVar10)))))) {
      pcVar2 = (char *)(*(code *)unaff_EBX[3])(*unaff_EBX);
      uVar7 = local_14;
      piStack_8 = unaff_EBX + 0xd;
      pcVar3 = pcVar2 + -1;
      uStack_4 = 0;
      do {
        pcVar5 = pcVar3 + -*piStack_8;
        if ((*pcVar3 == pcVar5[-1]) && (*pcVar2 == *pcVar5)) {
          uVar8 = local_14 - 1;
          if (uVar8 < 3) {
            return 1;
          }
          uVar10 = 2;
          pcVar6 = pcVar2;
          while (pcVar6 = pcVar6 + 1, *pcVar6 == pcVar6[(int)(pcVar5 + -1) - (int)pcVar3]) {
            uVar10 = uVar10 + 1;
            if (uVar8 <= uVar10) {
              return 1;
            }
          }
          if (uVar8 <= uVar10) {
            return 1;
          }
        }
        uStack_4 = uStack_4 + 1;
        piStack_8 = piStack_8 + 1;
        if (3 < uStack_4) {
          *param_1 = local_18 + 4;
          FUN_100c1890();
          return uVar7;
        }
      } while( true );
    }
  }
  return 1;
}

/* ---- 100c3000 FUN_100c3000  size=173  callers=1  [todo] ----
 */
void FUN_100c3000(int param_1)

{
  int iVar1;
  
  iVar1 = param_1 + 0x94;
  FUN_100c12e0(1);
  FUN_100c12e0(0);
  *(undefined4 *)(param_1 + 0x44) = *(undefined4 *)(&DAT_100ed7dc + *(int *)(param_1 + 0x44) * 4);
  FUN_100c1850(iVar1,*(int *)(param_1 + 100) == 0,param_1 + 0x30d29);
  FUN_100c14d0(iVar1,param_1 + 0x3275d,0x3f);
  FUN_100c1290();
  FUN_100c1510(iVar1,param_1 + 0x32a41,0xf);
  return;
}

/* ---- 100c30b0 FUN_100c30b0  size=68  callers=2  [todo] ----
 */
void FUN_100c30b0(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x90) == 0) {
    if (*(int *)(in_ECX + 0xc1) != 0) {
      *(undefined4 *)(in_ECX + 0x90) = 9;
    }
    if (*(int *)(in_ECX + 0x121) != 0) {
      *(undefined4 *)(in_ECX + 0x90) = 8;
    }
    if (*(int *)(in_ECX + 0x90) != 0) {
      *(undefined4 *)(in_ECX + 0x6c) = 1;
    }
  }
  return;
}

/* ---- 100c3100 FUN_100c3100  size=58  callers=1  [todo] ----
 */
void FUN_100c3100(void)

{
  int unaff_EBX;
  
  *(undefined4 *)(unaff_EBX + 0x6c) = 1;
  if (*(int *)(unaff_EBX + 0x68) != 0) {
    FUN_100c3000();
  }
  FUN_100c1270();
  FUN_100c1190();
  FUN_100c30b0();
  return;
}

/* ---- 100c3140 FUN_100c3140  size=79  callers=2  [todo] ----
 */
void FUN_100c3140(int param_1)

{
  undefined4 uVar1;
  uint uVar2;
  undefined4 *puVar3;
  
  uVar2 = 0;
  puVar3 = (undefined4 *)(param_1 + 0x323bd);
  do {
    uVar1 = FUN_100c15a0(param_1 + 0x32a41,param_1 + 0x30d29);
    *puVar3 = uVar1;
    uVar2 = uVar2 + 1;
    puVar3 = puVar3 + 1;
  } while (uVar2 < 0x10);
  *(undefined4 *)(param_1 + 0x84) = 0;
  return;
}

/* ---- 100c3190 FUN_100c3190  size=395  callers=2  [todo] ----
 */
void FUN_100c3190(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined1 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  uint uVar7;
  undefined1 auStack_31dbd [203673];
  uint local_214;
  int local_208;
  undefined4 local_200 [4];
  undefined4 auStack_1f0 [124];
  
  uVar7 = 4;
  do {
    uVar2 = FUN_100c15a0();
    local_200[uVar7] = uVar2;
    uVar7 = uVar7 + 1;
  } while (uVar7 < 0x80);
  puVar6 = (undefined4 *)(param_1 + 0x31bc5);
  puVar4 = auStack_31dbd + -param_1;
  puVar5 = (undefined4 *)(param_1 + 0x317bd);
  local_208 = 4;
  do {
    local_214 = 0;
    if (*(int *)(param_1 + 0x88) != 0) {
      do {
        uVar2 = FUN_100c1560();
        puVar5[local_214] = uVar2;
        local_214 = local_214 + 1;
      } while (local_214 < *(uint *)(param_1 + 0x88));
    }
    uVar7 = 0xe;
    if (0xe < *(uint *)(param_1 + 0x88)) {
      do {
        puVar5[uVar7] = puVar5[uVar7] + ((uVar7 >> 1) - 5) * 0x10;
        uVar7 = uVar7 + 1;
      } while (uVar7 < *(uint *)(param_1 + 0x88));
    }
    puVar6[-2] = *puVar5;
    puVar6[-1] = puVar5[1];
    *puVar6 = puVar5[2];
    puVar6[1] = puVar5[3];
    uVar7 = 4;
    piVar3 = puVar6 + 2;
    do {
      iVar1 = uVar7 + 0x30529;
      uVar7 = uVar7 + 1;
      *piVar3 = puVar5[*(byte *)(iVar1 + param_1)] + *(int *)(puVar4 + (int)piVar3);
      piVar3 = piVar3 + 1;
    } while (uVar7 < 0x80);
    puVar4 = puVar4 + -0x200;
    puVar6 = puVar6 + 0x80;
    puVar5 = puVar5 + 0x40;
    local_208 = local_208 + -1;
  } while (local_208 != 0);
  *(undefined4 *)(param_1 + 0x80) = 0;
  return;
}

/* ---- 100c3330 FUN_100c3330  size=96  callers=1  [todo] ----
 */
void FUN_100c3330(int param_1)

{
  undefined1 local_38 [56];
  
  FUN_100c1100();
  FUN_100bd360(param_1 + 0xc5);
  FUN_100c0a00(local_38);
  FUN_100c1000(param_1,local_38);
  FUN_100c0bb0(param_1 + 0x30529);
  FUN_100c13e0();
  *(undefined4 *)(param_1 + 0x60) = 0;
  *(undefined4 *)(param_1 + 0x3baf1) = 0;
  return;
}

/* ---- 100c3390 FUN_100c3390  size=35  callers=1  [todo] ----
 */
int FUN_100c3390(undefined4 *param_1)

{
  int iVar1;
  
  iVar1 = (*(code *)*param_1)(param_1,0x451fd);
  if (iVar1 != 0) {
    FUN_100c3330(iVar1);
  }
  return iVar1;
}

/* ---- 100c33c0 FUN_100c33c0  size=46  callers=2  [todo] ----
 */
void FUN_100c33c0(int param_1,int param_2)

{
  (**(code **)(param_2 + 4))(param_2,*(undefined4 *)(param_1 + 0x60));
  (**(code **)(param_2 + 4))(param_2,*(undefined4 *)(param_1 + 0x3baf1));
  *(undefined4 *)(param_1 + 0x60) = 0;
  *(undefined4 *)(param_1 + 0x3baf1) = 0;
  return;
}

/* ---- 100c33f0 FUN_100c33f0  size=53  callers=1  [todo] ----
 */
void FUN_100c33f0(int param_1,undefined4 param_2,undefined4 param_3)

{
  FUN_100bd440(param_1 + 0xc5,param_3);
  FUN_100c33c0(param_1,param_2);
  FUN_100c1140();
  return;
}

/* ---- 100c3430 FUN_100c3430  size=33  callers=1  [todo] ----
 */
void FUN_100c3430(undefined4 param_1,int param_2,undefined4 param_3)

{
  FUN_100c33f0(param_1,param_2,param_3);
  (**(code **)(param_2 + 4))(param_2,param_1);
  return;
}

/* ---- 100c3460 FUN_100c3460  size=1452  callers=2  [todo] ----
 */
int FUN_100c3460(undefined4 *param_1,int param_2,uint param_3,uint param_4)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined1 *puVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uStack_14;
  uint uStack_10;
  uint uStack_c;
  uint uStack_8;
  int iStack_4;
  
  puVar3 = param_1;
  if (param_1[0x1d] != 0) {
    (*(code *)param_1[1])(*param_1);
    puVar3[0x1d] = 0;
  }
  if (puVar3[0x1b] != 0) {
    return puVar3[0x24];
  }
  iVar4 = FUN_100c30b0();
  if (iVar4 != 0) {
    return iVar4;
  }
  uStack_14 = puVar3[0x1e];
  uStack_8 = uStack_14;
  if (uStack_14 == 0 && puVar3[0x1f] == 0) {
    iVar4 = (*(code *)puVar3[2])(*puVar3);
    if (iVar4 == 0) goto LAB_100c39c6;
    FUN_100c18b0(&param_1);
    FUN_100c12e0(0);
    puVar3[0x11] = *(undefined4 *)(&DAT_100ed7ac + puVar3[0x11] * 4);
    (*(code *)puVar3[3])(*puVar3);
    FUN_100c1340(puVar3 + 0x25);
    uStack_14 = uStack_14 + 1;
    puVar3[0xc] = puVar3[0xc] + -1;
  }
  iVar4 = (*(code *)puVar3[2])(*puVar3);
  if (iVar4 != 0) {
    while( true ) {
      do {
        if (puVar3[0x19] == 0) {
          uStack_c = FUN_100c1b30(puVar3,uStack_14,&uStack_10);
        }
        else {
          uStack_c = FUN_100c2d00(&uStack_10);
        }
        param_1 = (undefined4 *)(puVar3[0x16] & uStack_14);
        if ((uStack_c == 1) && (uStack_10 == 0xffffffff)) {
          FUN_100c12e0(0);
          iVar4 = (*(code *)puVar3[3])(*puVar3);
          puVar5 = (undefined1 *)(iVar4 - puVar3[0xc]);
          param_1 = (undefined4 *)CONCAT31(param_1._1_3_,*puVar5);
          if ((uint)puVar3[0x11] < 7) {
            FUN_100c1340(puVar3 + 0x25);
            puVar3[0x11] = *(undefined4 *)(&DAT_100ed7ac + puVar3[0x11] * 4);
          }
          else {
            FUN_100c1380(puVar3 + 0x25,
                         ((uint)((byte)puVar5[-1] >> (8 - (byte)puVar3[0x12] & 0x1f)) +
                         ((puVar3[0x15] & uStack_14) << ((byte)puVar3[0x12] & 0x1f))) * 0x600 +
                         puVar3[0x18],puVar5[-1 - puVar3[0xd]]);
            puVar3[0x11] = *(undefined4 *)(&DAT_100ed7ac + puVar3[0x11] * 4);
          }
        }
        else {
          puVar1 = puVar3 + 0x25;
          FUN_100c12e0(1);
          if (uStack_10 < 4) {
            FUN_100c12e0(1);
            if (uStack_10 == 0) {
              FUN_100c12e0(0);
              FUN_100c12e0(uStack_c != 1);
            }
            else {
              iStack_4 = puVar3[uStack_10 + 0xd];
              FUN_100c12e0(1);
              uVar6 = uStack_10;
              if (uStack_10 == 1) {
                FUN_100c12e0(0);
              }
              else {
                FUN_100c12e0(1);
                FUN_100c12e0(uVar6 - 2);
                if (uVar6 == 3) {
                  puVar3[0x10] = puVar3[0xf];
                }
                puVar3[0xf] = puVar3[0xe];
              }
              puVar3[0xe] = puVar3[0xd];
              puVar3[0xd] = iStack_4;
            }
            if (uStack_c == 1) {
              puVar3[0x11] = *(undefined4 *)(&DAT_100ed83c + puVar3[0x11] * 4);
            }
            else {
              FUN_100c1850(puVar1,puVar3[0x19] == 0,(int)puVar3 + 0x30d29);
              puVar3[0x11] = *(undefined4 *)(&DAT_100ed80c + puVar3[0x11] * 4);
            }
          }
          else {
            FUN_100c12e0(0);
            puVar3[0x11] = *(undefined4 *)(&DAT_100ed7dc + puVar3[0x11] * 4);
            iStack_4 = uStack_c - 2;
            FUN_100c1850(puVar1,puVar3[0x19] == 0,(int)puVar3 + 0x30d29);
            uVar6 = uStack_10 - 4;
            if (uVar6 < 0x80) {
              uVar7 = (uint)*(byte *)(uStack_10 + 0x30525 + (int)puVar3);
            }
            else {
              iVar4 = (-(uint)(uVar6 < 0x20000) & 0xfffffff6) + 0x10;
              uVar7 = (uint)*(byte *)((uVar6 >> ((byte)iVar4 & 0x1f)) + 0x30529 + (int)puVar3) +
                      iVar4 * 2;
            }
            iVar4 = iStack_4;
            if (4 < uStack_c) {
              iVar4 = 3;
            }
            uStack_10 = uVar6;
            FUN_100c14d0(puVar1,iVar4 * 0x80 + 0x3275d + (int)puVar3,uVar7);
            if (3 < uVar7) {
              iVar4 = (uVar7 & 1 | 2) << ((char)(uVar7 >> 1) - 1U & 0x1f);
              uVar6 = uVar6 - iVar4;
              if (uVar7 < 0xe) {
                FUN_100c1510(puVar1,(int)puVar3 + (iVar4 - uVar7) * 2 + 0x3295b,uVar6);
                uVar6 = uStack_10;
              }
              else {
                FUN_100c1290();
                FUN_100c1510(puVar1,(int)puVar3 + 0x32a41,uVar6 & 0xf);
                puVar3[0x21] = puVar3[0x21] + 1;
                uVar6 = uStack_10;
              }
            }
            uVar2 = puVar3[0xe];
            puVar3[0xe] = puVar3[0xd];
            puVar3[0x10] = puVar3[0xf];
            puVar3[0xf] = uVar2;
            puVar3[0xd] = uVar6;
            puVar3[0x20] = puVar3[0x20] + 1;
          }
        }
        iVar4 = puVar3[0xc];
        uStack_14 = uStack_14 + uStack_c;
        puVar3[0xc] = iVar4 - uStack_c;
      } while (iVar4 - uStack_c != 0);
      if (puVar3[0x19] == 0) {
        if (0x7f < (uint)puVar3[0x20]) {
          FUN_100c3190(puVar3);
        }
        if (0xf < (uint)puVar3[0x21]) {
          FUN_100c3140(puVar3);
        }
      }
      iVar4 = (*(code *)puVar3[2])(*puVar3);
      if (iVar4 == 0) break;
      if (param_2 == 0) {
        if (0x1ffff < uStack_14 - uStack_8) {
          uVar6 = puVar3[0x1e];
          puVar3[0x1e] = uVar6 + (uStack_14 - uStack_8);
          puVar3[0x1f] = puVar3[0x1f] + (uint)CARRY4(uVar6,uStack_14 - uStack_8);
          iVar4 = FUN_100c30b0();
          return iVar4;
        }
      }
      else {
        if (param_4 <= (uStack_14 - uStack_8) + 0x112c) break;
        uVar6 = *(int *)((int)puVar3 + 0xa9) - *(int *)((int)puVar3 + 0xb1);
        uVar7 = uVar6 + *(uint *)((int)puVar3 + 0xb9);
        uVar8 = uVar7 + *(uint *)((int)puVar3 + 0xa1);
        if ((((int)uVar6 >> 0x1f) + *(int *)((int)puVar3 + 0xbd) +
             (uint)CARRY4(uVar6,*(uint *)((int)puVar3 + 0xb9)) + *(int *)((int)puVar3 + 0xa5) +
             (uint)CARRY4(uVar7,*(uint *)((int)puVar3 + 0xa1)) + (uint)(0xffffdfff < uVar8) != 0) ||
           (param_3 <= uVar8 + 0x2000)) break;
      }
    }
  }
  uVar6 = puVar3[0x1e];
  puVar3[0x1e] = uVar6 + (uStack_14 - uStack_8);
  puVar3[0x1f] = puVar3[0x1f] + (uint)CARRY4(uVar6,uStack_14 - uStack_8);
LAB_100c39c6:
  iVar4 = FUN_100c3100();
  return iVar4;
}

/* ---- 100c3a10 FUN_100c3a10  size=241  callers=1  [todo] ----
 */
undefined4 FUN_100c3a10(uint param_1,undefined4 param_2)

{
  int iVar1;
  uint uVar2;
  int *in_EAX;
  int iVar3;
  int iVar4;
  undefined4 *unaff_EBX;
  
  iVar3 = FUN_100c1110();
  if (iVar3 == 0) {
    return 2;
  }
  iVar3 = in_EAX[0x12];
  iVar1 = in_EAX[0x13];
  if (((in_EAX[0x18] == 0) || (*(int *)((int)in_EAX + 0x3baf1) == 0)) ||
     (in_EAX[0x17] != iVar1 + iVar3)) {
    FUN_100c33c0();
    iVar4 = (*(code *)*unaff_EBX)();
    in_EAX[0x18] = iVar4;
    iVar4 = (*(code *)*unaff_EBX)();
    *(int *)((int)in_EAX + 0x3baf1) = iVar4;
    if ((in_EAX[0x18] == 0) || (iVar4 == 0)) {
      FUN_100c33c0();
      return 2;
    }
    in_EAX[0x17] = iVar1 + iVar3;
  }
  uVar2 = in_EAX[0x23];
  *(bool *)((int)in_EAX + 0xe3) = 0x1000000 < uVar2;
  if (uVar2 + 0x1000 < param_1) {
    iVar3 = param_1 - uVar2;
  }
  else {
    iVar3 = 0x1000;
  }
  iVar1 = (int)in_EAX + 0xc5;
  iVar3 = FUN_100bd480(iVar1,uVar2,iVar3,in_EAX[0xb],0x111,param_2);
  if (iVar3 == 0) {
    return 2;
  }
  *in_EAX = iVar1;
  FUN_100be5f0(iVar1,in_EAX + 1);
  return 0;
}

/* ---- 100c3b10 FUN_100c3b10  size=294  callers=2  [todo] ----
 */
void FUN_100c3b10(int param_1)

{
  undefined2 *puVar1;
  uint uVar2;
  undefined2 *puVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  undefined4 *puVar7;
  
  *(undefined4 *)(param_1 + 0x44) = 0;
  *(undefined4 *)(param_1 + 0x34) = 0;
  *(undefined4 *)(param_1 + 0x38) = 0;
  *(undefined4 *)(param_1 + 0x3c) = 0;
  *(undefined4 *)(param_1 + 0x40) = 0;
  FUN_100c1160();
  puVar3 = (undefined2 *)(param_1 + 0x32595);
  puVar1 = (undefined2 *)(param_1 + 0x325dd);
  iVar6 = 0xc;
  do {
    iVar5 = 0x10;
    do {
      puVar1[-0xf0] = 0x400;
      *puVar1 = 0x400;
      puVar1 = puVar1 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
    puVar3[-0xc] = 0x400;
    *puVar3 = 0x400;
    puVar3[0xc] = 0x400;
    puVar3[0x18] = 0x400;
    puVar3 = puVar3 + 1;
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  uVar2 = 0x300 << ((char)*(undefined4 *)(param_1 + 0x48) + (char)*(undefined4 *)(param_1 + 0x4c) &
                   0x1fU);
  if (uVar2 != 0) {
    puVar7 = *(undefined4 **)(param_1 + 0x60);
    for (uVar4 = uVar2 >> 1; uVar4 != 0; uVar4 = uVar4 - 1) {
      *puVar7 = 0x4000400;
      puVar7 = puVar7 + 1;
    }
    for (uVar2 = (uint)((uVar2 & 1) != 0); uVar2 != 0; uVar2 = uVar2 - 1) {
      *(undefined2 *)puVar7 = 0x400;
      puVar7 = (undefined4 *)((int)puVar7 + 2);
    }
  }
  puVar7 = (undefined4 *)(param_1 + 0x3275d);
  for (iVar6 = 0x80; iVar6 != 0; iVar6 = iVar6 + -1) {
    *puVar7 = 0x4000400;
    puVar7 = puVar7 + 1;
  }
  puVar7 = (undefined4 *)(param_1 + 0x3295d);
  for (iVar6 = 0x39; iVar6 != 0; iVar6 = iVar6 + -1) {
    *puVar7 = 0x4000400;
    puVar7 = puVar7 + 1;
  }
  FUN_100c15f0();
  FUN_100c15f0();
  *(undefined4 *)(param_1 + 0x32a41) = 0x4000400;
  *(undefined4 *)(param_1 + 0x32a45) = 0x4000400;
  *(undefined4 *)(param_1 + 0x32a49) = 0x4000400;
  *(undefined4 *)(param_1 + 0x32a4d) = 0x4000400;
  *(undefined4 *)(param_1 + 0x32a51) = 0x4000400;
  *(undefined4 *)(param_1 + 0x32a55) = 0x4000400;
  *(undefined4 *)(param_1 + 0x32a59) = 0x4000400;
  *(undefined4 *)(param_1 + 0x32a5d) = 0x4000400;
  *(undefined4 *)(param_1 + 0x18) = 0;
  *(undefined4 *)(param_1 + 0x1c) = 0;
  *(undefined4 *)(param_1 + 0x30) = 0;
  *(int *)(param_1 + 0x58) = (1 << ((byte)*(undefined4 *)(param_1 + 0x50) & 0x1f)) + -1;
  *(int *)(param_1 + 0x54) = (1 << ((byte)*(undefined4 *)(param_1 + 0x4c) & 0x1f)) + -1;
  return;
}

/* ---- 100c3c40 FUN_100c3c40  size=102  callers=2  [todo] ----
 */
void FUN_100c3c40(int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 100) == 0) {
    FUN_100c3190(param_1);
    FUN_100c3140(param_1);
  }
  iVar1 = *(int *)(param_1 + 0x2c) + -1;
  *(int *)(param_1 + 0x376ad) = iVar1;
  *(int *)(param_1 + 0x32e65) = iVar1;
  FUN_100c1830(param_1 + 0x30d29);
  FUN_100c1830(param_1 + 0x30d29);
  return;
}

/* ---- 100c3cb0 FUN_100c3cb0  size=147  callers=1  [todo] ----
 */
int FUN_100c3cb0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  byte bVar4;
  int unaff_ESI;
  
  uVar1 = *(uint *)(unaff_ESI + 0x8c);
  uVar2 = 0;
  do {
    bVar4 = (byte)uVar2;
    if (uVar1 <= (uint)(1 << (bVar4 & 0x1f))) break;
    if (uVar1 <= (uint)(1 << (bVar4 + 1 & 0x1f))) {
      uVar2 = uVar2 + 1;
      break;
    }
    if (uVar1 <= (uint)(1 << (bVar4 + 2 & 0x1f))) {
      uVar2 = uVar2 + 2;
      break;
    }
    uVar2 = uVar2 + 3;
  } while (uVar2 < 0x1b);
  *(uint *)(unaff_ESI + 0x88) = uVar2 * 2;
  *(undefined4 *)(unaff_ESI + 0x6c) = 0;
  *(undefined4 *)(unaff_ESI + 0x90) = 0;
  iVar3 = FUN_100c3a10(param_1,param_3);
  if (iVar3 == 0) {
    FUN_100c3b10();
    FUN_100c3c40();
    *(undefined4 *)(unaff_ESI + 0x78) = 0;
    *(undefined4 *)(unaff_ESI + 0x7c) = 0;
    iVar3 = 0;
  }
  return iVar3;
}

/* ---- 100c3db0 FUN_100c3db0  size=20  callers=1  [todo] ----
 */
void FUN_100c3db0(void)

{
  int in_EAX;
  undefined4 in_ECX;
  undefined4 in_EDX;
  
  *(undefined1 *)(in_EAX + 0xe4) = 1;
  *(undefined4 *)(in_EAX + 0xf9) = in_ECX;
  *(undefined4 *)(in_EAX + 0x111) = in_EDX;
  return;
}

/* ---- 100c3dd0 FUN_100c3dd0  size=52  callers=1  [todo] ----
 */
void FUN_100c3dd0(void)

{
  int iVar1;
  undefined4 in_stack_00000010;
  undefined4 in_stack_00000014;
  undefined4 in_stack_00000018;
  
  iVar1 = FUN_100c3db0();
  *(undefined4 *)(iVar1 + 0x74) = 1;
  FUN_100c3cb0(in_stack_00000010,in_stack_00000014,in_stack_00000018);
  return;
}

/* ---- 100c3ea0 FUN_100c3ea0  size=170  callers=0  [todo] ----
 */
undefined4
FUN_100c3ea0(int param_1,int param_2,undefined4 param_3,int *param_4,undefined4 param_5,int *param_6
            )

{
  int iVar1;
  undefined4 uVar2;
  undefined1 *local_10;
  undefined4 local_c;
  int local_8;
  int local_4;
  
  local_8 = *param_4;
  local_c = param_3;
  local_10 = &LAB_100c3e20;
  local_4 = 0;
  *(undefined4 *)(param_1 + 0x68) = 0;
  *(undefined4 *)(param_1 + 0x6c) = 0;
  *(undefined4 *)(param_1 + 0x90) = 0;
  if (param_2 != 0) {
    FUN_100c3b10(param_1);
  }
  FUN_100c3c40(param_1);
  iVar1 = *(int *)(param_1 + 0x78);
  FUN_100c1160();
  *(undefined1 ***)(param_1 + 0xb5) = &local_10;
  uVar2 = FUN_100c3460(param_1,1,param_5,*param_6);
  *param_6 = *(int *)(param_1 + 0x78) - iVar1;
  *param_4 = *param_4 - local_8;
  if (local_4 != 0) {
    uVar2 = 7;
  }
  return uVar2;
}

/* ---- 100c3f50 FUN_100c3f50  size=117  callers=1  [todo] ----
 */
int FUN_100c3f50(void)

{
  int iVar1;
  int iVar2;
  int unaff_ESI;
  undefined4 *unaff_EDI;
  
  iVar1 = FUN_100c3460();
  if (iVar1 == 0) {
    while (*(int *)(unaff_ESI + 0x6c) == 0) {
      if ((unaff_EDI != (undefined4 *)0x0) && (iVar1 = (*(code *)*unaff_EDI)(), iVar1 != 0)) {
        return 10;
      }
      iVar2 = FUN_100c3460();
      iVar1 = 0;
      if (iVar2 != 0) {
        return iVar2;
      }
    }
  }
  return iVar1;
}

/* ---- 100c4000 FUN_100c4000  size=169  callers=1  [todo] ----
 */
undefined4 FUN_100c4000(int param_1,char *param_2,uint *param_3)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  uVar3 = *(uint *)(param_1 + 0x8c);
  if (*param_3 < 5) {
    return 5;
  }
  *param_3 = 5;
  *param_2 = (*(char *)(param_1 + 0x50) * '\x05' + *(char *)(param_1 + 0x4c)) * '\t' +
             *(char *)(param_1 + 0x48);
  if (uVar3 < 0x400000) {
    uVar2 = 0xb;
    do {
      bVar1 = (byte)uVar2;
      if (uVar3 <= (uint)(2 << (bVar1 & 0x1f))) {
        iVar4 = 2;
LAB_100c408a:
        uVar3 = iVar4 << (bVar1 & 0x1f);
        break;
      }
      if (uVar3 <= (uint)(3 << (bVar1 & 0x1f))) {
        iVar4 = 3;
        goto LAB_100c408a;
      }
      uVar2 = uVar2 + 1;
    } while (uVar2 < 0x1f);
  }
  else if (uVar3 < 0xfff00000) {
    uVar3 = uVar3 + 0xfffff & 0xfff00000;
  }
  param_2[2] = (char)(uVar3 >> 8);
  param_2[1] = (char)uVar3;
  param_2[3] = (char)(uVar3 >> 0x10);
  param_2[4] = (char)(uVar3 >> 0x18);
  return 0;
}

/* ---- 100c40b0 FUN_100c40b0  size=165  callers=1  [todo] ----
 */
int FUN_100c40b0(int param_1,undefined4 param_2,int *param_3,undefined4 param_4,int param_5,
                undefined4 param_6,undefined4 param_7,undefined4 param_8,undefined4 param_9)

{
  int iVar1;
  undefined1 *local_10;
  undefined4 local_c;
  int local_8;
  int local_4;
  
  local_8 = *param_3;
  *(undefined4 *)(param_1 + 0x68) = param_6;
  local_c = param_2;
  *(undefined1 ***)(param_1 + 0xb5) = &local_10;
  local_10 = &LAB_100c3e20;
  local_4 = 0;
  iVar1 = FUN_100c3dd0(param_1,param_4,param_5,0,param_8,param_9);
  if (iVar1 == 0) {
    iVar1 = FUN_100c3f50();
    if ((iVar1 == 0) && ((*(int *)(param_1 + 0x78) != param_5 || (*(int *)(param_1 + 0x7c) != 0))))
    {
      iVar1 = 0xb;
    }
  }
  *param_3 = *param_3 - local_8;
  if (local_4 != 0) {
    iVar1 = 7;
  }
  return iVar1;
}

/* ---- 100c4160 FUN_100c4160  size=141  callers=1  [todo] ----
 */
int FUN_100c4160(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8,
                undefined4 param_9,undefined4 param_10,undefined4 param_11)

{
  int iVar1;
  int iVar2;
  
  iVar1 = FUN_100c3390(param_10);
  if (iVar1 == 0) {
    return 2;
  }
  iVar2 = FUN_100c1000(iVar1,param_5);
  if (iVar2 == 0) {
    iVar2 = FUN_100c4000(iVar1,param_6,param_7);
    if (iVar2 == 0) {
      iVar2 = FUN_100c40b0(iVar1,param_1,param_2,param_3,param_4,param_8,param_9,param_10,param_11);
    }
  }
  FUN_100c3430(iVar1,param_10,param_11);
  return iVar2;
}

/* ---- 100c41f0 FUN_100c41f0  size=131  callers=1  [todo] ----
 */
void FUN_100c41f0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8,
                 undefined4 param_9,undefined4 param_10,undefined4 param_11,undefined4 param_12,
                 undefined4 param_13)

{
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_18;
  undefined4 local_4;
  
  FUN_100c0a00(&local_38);
  local_34 = param_8;
  local_38 = param_7;
  local_28 = param_9;
  local_20 = param_11;
  local_24 = param_10;
  local_18 = param_12;
  local_4 = param_13;
  FUN_100c4160(param_1,param_2,param_3,param_4,&local_38,param_5,param_6,0,0,&PTR_LAB_10117468,
               &PTR_LAB_10117468);
  return;
}

/* ---- 100c4280 FUN_100c4280  size=53  callers=2  [todo] ----
 */
void FUN_100c4280(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6)

{
  FUN_100c0920(param_1,param_2,param_3,param_4,param_5,param_6,0,&param_6,&PTR_LAB_10117468);
  return;
}

/* ---- 100c4300 game::StartupThread  size=70  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void game::StartupThread(void)

{
  if (g_pGame != 0) {
    CGame::Unk_100A0180();
  }
  while (_DAT_00c8d4c0 != 7) {
    Sleep(5);
  }
  SetFlag1014FAF4();
  CGame::Unk_100A01D0();
                    /* WARNING: Subroutine does not return */
  ExitThread(0);
}

/* ---- 100c4350 game::UserFilesDir  size=6  callers=3  [reversed] ----
 */
/* samp-re: reversed */

undefined4 * game::UserFilesDir(void)

{
  return &DAT_1026e660;
}

/* ---- 100c4360 FUN_100c4360  size=6  callers=1  [todo] ----
 */
undefined4 * FUN_100c4360(void)

{
  return &DAT_1026e768;
}

