/*
 * Module: gui/Unknown_6D240 (own)
 * Range: 0x1006D240-0x1006E2C0
 * Notes: ctors 0x1006D240/0x1006D290 (Label/ObjectSelection?)
 * Functions: 19
 */

/* ---- 1006d240 CLicensePlate::CLicensePlate  size=34  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CLicensePlate::CLicensePlate(undefined4 param_1)

{
  undefined4 *in_ECX;
  
  in_ECX[8] = 0;
  in_ECX[3] = 0;
  in_ECX[2] = 0;
  in_ECX[1] = 0;
  *in_ECX = param_1;
  Init();
  return;
}

/* ---- 1006d290 CObjectSelection::CObjectSelection  size=15  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObjectSelection::CObjectSelection(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = 0;
  *(undefined2 *)(in_ECX + 1) = 0xffff;
  return;
}

/* ---- 1006d2a0 CObjectSelection::GetObjectUnderCursor  size=80  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CObjectSelection::GetObjectUnderCursor(void)

{
  undefined4 uVar1;
  undefined1 local_18 [12];
  undefined1 local_c [12];
  
  if (g_pNetGame == 0) {
    return 0xffff;
  }
  GetCursorRay(0x43160000,local_c,local_18);
  uVar1 = CObjectPool::FindAlongRay(0x43160000,local_c,local_18);
  return uVar1;
}

/* ---- 1006d2f0 CObjectSelection::DrawHovered  size=287  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObjectSelection::DrawHovered(void)

{
  ushort uVar1;
  int iVar2;
  undefined4 uVar3;
  int in_ECX;
  float10 fVar4;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined1 local_144 [48];
  undefined4 local_114;
  undefined4 local_110;
  undefined4 local_10c;
  char local_104 [260];
  
  if (g_pNetGame != 0) {
    iVar2 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14);
    uVar1 = *(ushort *)(in_ECX + 4);
    if ((((uVar1 < 0x3e9) && (*(int *)(iVar2 + 4 + (uint)uVar1 * 4) != 0)) && (uVar1 < 0x3e9)) &&
       (((*(int *)(iVar2 + 4 + (uint)uVar1 * 4) != 0 &&
         (*(int *)(iVar2 + 0xfa4 + (uint)uVar1 * 4) != 0)) &&
        (fVar4 = (float10)CEntity::GetDistanceFromLocalPlayerPed(),
        fVar4 < (float10)150.0 != (fVar4 == (float10)150.0))))) {
      CEntity::GetMatrix();
      local_150 = local_114;
      local_14c = local_110;
      local_148 = local_10c;
      CObjectEdit::DrawAxes(local_144,0x3f800000);
      fVar4 = (float10)CEntity::GetDistanceFromLocalPlayerPed();
      uVar3 = CEntity::GetModelIndex((double)fVar4);
      PrintStats(local_104,"[id: %d, type: %d]\nDistance: %.2fm\n",(uint)*(ushort *)(in_ECX + 4),
                 uVar3);
      CLabelRenderer::Begin();
      CLabelRenderer::Draw(&local_150,local_104,0xffd47b75,1,0);
      CLabelRenderer::End();
    }
  }
  return;
}

/* ---- 1006d410 CObjectSelection::Enable  size=117  callers=6  [reversed] ----
 */
/* samp-re: reversed */

void CObjectSelection::Enable(int param_1)

{
  int *in_ECX;
  
  if (*in_ECX != 0) {
    if (param_1 == 0) {
      CGame::Unk_1009FFE0(0,1);
      if (*(int *)(g_pInput + 0x14e0) != 0) {
        CInput::Close();
        CInput::Open();
      }
    }
    if (*in_ECX != 0) goto LAB_1006d47e;
  }
  if (param_1 != 0) {
    CGame::Unk_1009FFE0(0,1);
    *(undefined4 *)(g_pGame + 0x65) = 0;
    CGame::Unk_1009FEC0();
  }
LAB_1006d47e:
  *in_ECX = param_1;
  return;
}

/* ---- 1006d490 CObjectSelection::Render  size=194  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObjectSelection::Render(void)

{
  uint uVar1;
  int iVar2;
  int *in_ECX;
  ushort uVar3;
  bool bVar4;
  float10 fVar5;
  undefined1 *puVar6;
  undefined4 uVar7;
  undefined1 *puVar8;
  undefined1 local_8 [4];
  undefined1 local_4 [4];
  
  puVar8 = local_8;
  if (*in_ECX != 0) {
    puVar6 = local_4;
    CGame::FindPlayerPed(puVar6,local_8);
    uVar1 = CPlayerPed::GetKeys(puVar6,puVar8);
    bVar4 = (uVar1 & 8) == 0;
    if (bVar4) {
      (**(code **)(*g_pD3DDevice + 0x30))(g_pD3DDevice,1);
      uVar7 = 3;
    }
    else {
      uVar7 = 0;
    }
    CGame::Unk_1009FFE0(uVar7,!bVar4);
    *(undefined2 *)(in_ECX + 1) = 0xffff;
    if (*(int *)(g_pGame + 0x61) != 0) {
      uVar1 = GetObjectUnderCursor();
      uVar3 = (ushort)uVar1;
      if ((((uVar3 != 0xffff) && (uVar3 < 0x3e9)) &&
          (*(int *)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14) + 4 + (uVar1 & 0xffff) * 4) != 0))
         && ((iVar2 = CObjectPool::GetAt(uVar1), iVar2 != 0 &&
             (fVar5 = (float10)CEntity::GetDistanceFromLocalPlayerPed(),
             fVar5 < (float10)150.0 != (fVar5 == (float10)150.0))))) {
        *(ushort *)(in_ECX + 1) = uVar3;
        DrawHovered();
      }
    }
  }
  return;
}

/* ---- 1006d560 CObjectSelection::SendSelection  size=357  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObjectSelection::SendSelection(void)

{
  ushort uVar1;
  int iVar2;
  int in_ECX;
  uint uStack_164;
  undefined1 auStack_160 [48];
  uint uStack_130;
  uint uStack_12c;
  uint uStack_128;
  undefined1 auStack_120 [276];
  void *pvStack_c;
  undefined *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &UNK_100e421b;
  pvStack_c = ExceptionList;
  uVar1 = *(ushort *)(in_ECX + 4);
  iVar2 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14);
  if (((uVar1 < 0x3e9) && (*(int *)(iVar2 + 4 + (uint)uVar1 * 4) != 0)) &&
     (*(int *)(iVar2 + 0xfa4 + (uint)uVar1 * 4) != 0)) {
    ExceptionList = &pvStack_c;
    CEntity::GetMatrix(auStack_160);
    BitStream::BitStream();
    uStack_4 = 0;
    uStack_164 = 0;
    BitStream::WriteBits(&uStack_164,0x20,1);
    uStack_164 = (uint)*(ushort *)(in_ECX + 4);
    BitStream::WriteBits(&uStack_164,0x10,1);
    uStack_164 = CEntity::GetModelIndex();
    BitStream::WriteBits(&uStack_164,0x20,1);
    uStack_164 = uStack_130;
    BitStream::WriteBits(&uStack_164,0x20,1);
    uStack_164 = uStack_12c;
    BitStream::WriteBits(&uStack_164,0x20,1);
    uStack_164 = uStack_128;
    BitStream::WriteBits(&uStack_164,0x20,1);
    (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e5e9c,auStack_120,1,9,0,0);
    uStack_4 = 0xffffffff;
    BitStream::~BitStream();
  }
  ExceptionList = pvStack_c;
  return;
}

/* ---- 1006d6d0 CObjectSelection::OnMouseMessage  size=33  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CObjectSelection::OnMouseMessage(int param_1)

{
  int *in_ECX;
  
  if ((*in_ECX != 0) && (param_1 == 0x202)) {
    SendSelection();
    return 1;
  }
  return 0;
}

/* ---- 1006d760 FUN_1006d760  size=59  callers=0  [todo] ----
 */
void FUN_1006d760(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 4);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
  }
  piVar1 = *(int **)(in_ECX + 8);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
  }
  piVar1 = *(int **)(in_ECX + 0xc);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
  }
  piVar1 = *(int **)(in_ECX + 0x10);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
  }
  return;
}

/* ---- 1006d7a0 FUN_1006d7a0  size=304  callers=0  [todo] ----
 */
void FUN_1006d7a0(char param_1,float param_2,float param_3,float *param_4)

{
  float fVar1;
  byte bVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  uint uVar7;
  int in_ECX;
  uint uVar8;
  
  uVar7 = (uint)param_1;
  bVar2 = (&DAT_10102a58)[uVar7];
  uVar8 = uVar7 & 0x8000000f;
  fVar3 = (float)bVar2 * *(float *)(in_ECX + 0x1c) + param_2;
  fVar4 = *(float *)(in_ECX + 0x18) * *(float *)(in_ECX + 0x1c) + param_3;
  if ((int)uVar8 < 0) {
    uVar8 = (uVar8 - 1 | 0xfffffff0) + 1;
  }
  fVar5 = (float)(int)uVar8 * 0.0625;
  fVar1 = *(float *)(in_ECX + 0x14);
  param_4[1] = param_3;
  param_4[2] = 0.0;
  fVar1 = ((float)bVar2 / fVar1) * 0.0625 + fVar5;
  fVar6 = (float)(int)(uVar7 - uVar8) * 0.00390625;
  *param_4 = param_2;
  param_4[3] = fVar5;
  param_4[4] = fVar6 + 0.0625;
  param_4[5] = param_2;
  param_4[9] = fVar6;
  param_4[6] = fVar4;
  param_4[8] = fVar5;
  param_4[7] = 0.0;
  param_4[0xd] = fVar1;
  param_4[10] = fVar3;
  param_4[0xe] = fVar6;
  param_4[0xc] = 0.0;
  param_4[0xb] = fVar4;
  param_4[0xf] = *param_4;
  param_4[0x10] = param_4[1];
  param_4[0x11] = param_4[2];
  param_4[0x12] = param_4[3];
  param_4[0x13] = param_4[4];
  param_4[0x14] = param_4[10];
  param_4[0x15] = param_4[0xb];
  param_4[0x16] = param_4[0xc];
  param_4[0x17] = param_4[0xd];
  param_4[0x18] = param_4[0xe];
  param_4[0x19] = fVar3;
  param_4[0x1a] = param_3;
  param_4[0x1b] = 0.0;
  param_4[0x1c] = fVar1;
  param_4[0x1d] = fVar6 + 0.0625;
  return;
}

/* ---- 1006d8d0 FUN_1006d8d0  size=65  callers=0  [todo] ----
 */
void FUN_1006d8d0(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 8);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *(undefined4 *)(in_ECX + 8) = 0;
  }
  piVar1 = *(int **)(in_ECX + 0xc);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *(undefined4 *)(in_ECX + 0xc) = 0;
  }
  piVar1 = *(int **)(in_ECX + 0x10);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *(undefined4 *)(in_ECX + 0x10) = 0;
  }
  return;
}

/* ---- 1006d920 FUN_1006d920  size=1082  callers=2  [todo] ----
 */
void FUN_1006d920(void)

{
  undefined4 *puVar1;
  float fVar2;
  int iVar3;
  undefined4 *in_ECX;
  undefined4 uStack_14c;
  int *piStack_148;
  undefined4 *puStack_144;
  int *piStack_140;
  undefined4 uStack_13c;
  int *piStack_138;
  undefined4 uStack_134;
  int *piStack_130;
  undefined4 uStack_12c;
  int *piStack_128;
  undefined4 uStack_124;
  int *piStack_120;
  undefined4 uStack_11c;
  int *piStack_118;
  undefined4 uStack_114;
  int *piStack_110;
  undefined4 uStack_10c;
  int *piStack_108;
  undefined4 uStack_104;
  int *piStack_100;
  undefined4 uStack_fc;
  int *piStack_f8;
  undefined4 uStack_f4;
  int *piStack_f0;
  int *piStack_ec;
  undefined4 uStack_e8;
  undefined4 uStack_e4;
  int *piStack_e0;
  undefined4 uStack_dc;
  undefined4 uStack_d8;
  int *piStack_d4;
  undefined4 uStack_d0;
  undefined4 uStack_cc;
  int *piStack_c8;
  undefined4 uStack_c4;
  undefined4 uStack_c0;
  int *piStack_bc;
  undefined4 uStack_b8;
  undefined4 uStack_b4;
  int *piStack_b0;
  undefined4 uStack_ac;
  undefined4 uStack_a8;
  int *piStack_a4;
  undefined4 uStack_a0;
  undefined4 uStack_9c;
  int *piStack_98;
  undefined4 uStack_94;
  undefined4 uStack_90;
  int *piStack_8c;
  undefined4 uStack_88;
  undefined4 uStack_84;
  int *piStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  int *piStack_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  int *piStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  int *piStack_5c;
  int *piStack_58;
  undefined4 *puStack_54;
  int *piStack_50;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 uStack_2c;
  int local_28;
  int local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 uStack_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 uStack_4;
  
  puVar1 = in_ECX + 1;
  if (in_ECX[1] == 0) {
    puStack_54 = (undefined4 *)0x0;
    uStack_84 = *in_ECX;
    piStack_58 = (int *)0x0;
    piStack_5c = (int *)0x0;
    uStack_60 = 0xffffffff;
    uStack_64 = 0xffffffff;
    piStack_68 = (int *)0x1;
    uStack_6c = 0x15;
    uStack_70 = 0;
    piStack_74 = (int *)0x1;
    uStack_78 = 0xffffffff;
    uStack_7c = 0xffffffff;
    piStack_80 = (int *)0x100ea63c;
    uStack_88 = 0x1006d955;
    piStack_50 = puVar1;
    iVar3 = D3DXCreateTextureFromFileExA();
    if (iVar3 < 0) {
      *puVar1 = 0;
    }
    else {
      piStack_58 = (int *)*puVar1;
      piStack_50 = &local_40;
      puStack_54 = (undefined4 *)0x0;
      piStack_5c = (int *)0x1006d970;
      (**(code **)(*piStack_58 + 0x44))();
      fVar2 = (float)local_28;
      if (local_28 < 0) {
        fVar2 = fVar2 + 4.2949673e+09;
      }
      in_ECX[5] = fVar2 * 0.0625;
      fVar2 = (float)local_24;
      if (local_24 < 0) {
        fVar2 = fVar2 + 4.2949673e+09;
      }
      in_ECX[6] = fVar2 * 0.0625;
    }
  }
  if (in_ECX[2] == 0) {
    piStack_68 = (int *)*in_ECX;
    piStack_50 = (int *)0x0;
    piStack_58 = (int *)0x0;
    piStack_5c = (int *)0x102;
    uStack_60 = 0x208;
    uStack_64 = 0x2594;
    uStack_6c = 0x1006d9cc;
    puStack_54 = in_ECX + 2;
    iVar3 = (**(code **)(*piStack_68 + 0x68))();
    if (iVar3 < 0) {
      in_ECX[2] = 0;
    }
  }
  if (in_ECX[3] == 0) {
    piStack_50 = (int *)*in_ECX;
    local_8 = 0;
    local_c = 0;
    local_10 = 0;
    local_14 = 0;
    local_1c = 0;
    local_20 = 0;
    local_24 = 0;
    local_28 = 0;
    local_30 = 0;
    local_34 = 0;
    local_38 = 0;
    local_3c = 0;
    uStack_4 = 0x3f800000;
    uStack_18 = 0x3f800000;
    uStack_2c = 0x3f800000;
    local_40 = 0x3f800000;
    puStack_54 = (undefined4 *)0x1006da6f;
    (**(code **)(*piStack_50 + 0xf0))();
    piStack_5c = (int *)*in_ECX;
    puStack_54 = (undefined4 *)0x0;
    piStack_58 = (int *)0x89;
    uStack_60 = 0x1006da81;
    (**(code **)(*piStack_5c + 0xe4))();
    piStack_68 = (int *)*in_ECX;
    uStack_60 = 0;
    uStack_64 = 0x1c;
    uStack_6c = 0x1006da90;
    (**(code **)(*piStack_68 + 0xe4))();
    piStack_74 = (int *)*in_ECX;
    uStack_6c = 0;
    uStack_70 = 7;
    uStack_78 = 0x1006da9f;
    (**(code **)(*piStack_74 + 0xe4))();
    piStack_80 = (int *)*in_ECX;
    uStack_78 = 3;
    uStack_7c = 8;
    uStack_84 = 0x1006daae;
    (**(code **)(*piStack_80 + 0xe4))();
    piStack_8c = (int *)*in_ECX;
    uStack_84 = 1;
    uStack_88 = 0x16;
    uStack_90 = 0x1006dabd;
    (**(code **)(*piStack_8c + 0xe4))();
    piStack_98 = (int *)*in_ECX;
    uStack_90 = 1;
    uStack_94 = 0x88;
    uStack_9c = 0x1006dacf;
    (**(code **)(*piStack_98 + 0xe4))();
    piStack_a4 = (int *)*in_ECX;
    uStack_9c = 0;
    uStack_a0 = 0x97;
    uStack_a8 = 0x1006dae1;
    (**(code **)(*piStack_a4 + 0xe4))();
    piStack_b0 = (int *)*in_ECX;
    uStack_a8 = 0;
    uStack_ac = 0x98;
    uStack_b4 = 0x1006daf3;
    (**(code **)(*piStack_b0 + 0xe4))();
    piStack_bc = (int *)*in_ECX;
    uStack_b4 = 0;
    uStack_b8 = 0xa7;
    uStack_c0 = 0x1006db05;
    (**(code **)(*piStack_bc + 0xe4))();
    piStack_c8 = (int *)*in_ECX;
    uStack_c0 = 1;
    uStack_c4 = 0x1b;
    uStack_cc = 0x1006db14;
    (**(code **)(*piStack_c8 + 0xe4))();
    piStack_d4 = (int *)*in_ECX;
    uStack_cc = 5;
    uStack_d0 = 0x13;
    uStack_d8 = 0x1006db23;
    (**(code **)(*piStack_d4 + 0xe4))();
    piStack_e0 = (int *)*in_ECX;
    uStack_d8 = 6;
    uStack_dc = 0x14;
    uStack_e4 = 0x1006db32;
    (**(code **)(*piStack_e0 + 0xe4))();
    piStack_ec = (int *)*in_ECX;
    uStack_e4 = 2;
    uStack_e8 = 9;
    piStack_f0 = (int *)0x1006db41;
    (**(code **)(*piStack_ec + 0xe4))();
    piStack_f8 = (int *)*in_ECX;
    piStack_f0 = (int *)0xffffffff;
    uStack_f4 = 0x3c;
    uStack_fc = 0x1006db50;
    (**(code **)(*piStack_f8 + 0xe4))();
    piStack_108 = (int *)*in_ECX;
    uStack_fc = 4;
    piStack_100 = (int *)0x1;
    uStack_104 = 0;
    uStack_10c = 0x1006db61;
    (**(code **)(*piStack_108 + 0x10c))();
    piStack_118 = (int *)*in_ECX;
    uStack_10c = 2;
    piStack_110 = (int *)0x2;
    uStack_114 = 0;
    uStack_11c = 0x1006db72;
    (**(code **)(*piStack_118 + 0x10c))();
    piStack_128 = (int *)*in_ECX;
    uStack_11c = 3;
    piStack_120 = (int *)0x3;
    uStack_124 = 0;
    uStack_12c = 0x1006db83;
    (**(code **)(*piStack_128 + 0x10c))();
    piStack_138 = (int *)*in_ECX;
    uStack_12c = 2;
    piStack_130 = (int *)0x5;
    uStack_134 = 0;
    uStack_13c = 0x1006db94;
    (**(code **)(*piStack_138 + 0x10c))();
    piStack_148 = (int *)*in_ECX;
    uStack_13c = 3;
    piStack_140 = (int *)0x6;
    puStack_144 = (undefined4 *)0x0;
    uStack_14c = 0x1006dba5;
    (**(code **)(*piStack_148 + 0x10c))();
    uStack_14c = 4;
    (**(code **)(*(int *)*in_ECX + 0x10c))((int *)*in_ECX,0,4);
    (**(code **)(*(int *)*in_ECX + 0xb0))((int *)*in_ECX,0x100,&uStack_14c);
    (**(code **)(*(int *)*in_ECX + 400))((int *)*in_ECX,0,0,0,0);
    (**(code **)(*(int *)*in_ECX + 0x104))((int *)*in_ECX,0,0);
    (**(code **)(*(int *)*in_ECX + 0x164))((int *)*in_ECX,0);
    (**(code **)(*(int *)*in_ECX + 0xf4))((int *)*in_ECX,in_ECX + 3);
  }
  if (in_ECX[4] == 0) {
    piStack_50 = (int *)*in_ECX;
    puStack_54 = (undefined4 *)0x1006dc1f;
    (**(code **)(*piStack_50 + 0xf0))();
    piStack_5c = (int *)*in_ECX;
    puStack_54 = (undefined4 *)0x0;
    piStack_58 = (int *)0x89;
    uStack_60 = 0x1006dc31;
    (**(code **)(*piStack_5c + 0xe4))();
    piStack_68 = (int *)*in_ECX;
    uStack_60 = 0;
    uStack_64 = 0x1c;
    uStack_6c = 0x1006dc40;
    (**(code **)(*piStack_68 + 0xe4))();
    piStack_74 = (int *)*in_ECX;
    uStack_6c = 1;
    uStack_70 = 7;
    uStack_78 = 0x1006dc4f;
    (**(code **)(*piStack_74 + 0xe4))();
    piStack_80 = (int *)*in_ECX;
    uStack_78 = 3;
    uStack_7c = 8;
    uStack_84 = 0x1006dc5e;
    (**(code **)(*piStack_80 + 0xe4))();
    piStack_8c = (int *)*in_ECX;
    uStack_84 = 1;
    uStack_88 = 0x16;
    uStack_90 = 0x1006dc6d;
    (**(code **)(*piStack_8c + 0xe4))();
    piStack_98 = (int *)*in_ECX;
    uStack_90 = 1;
    uStack_94 = 0x88;
    uStack_9c = 0x1006dc7f;
    (**(code **)(*piStack_98 + 0xe4))();
    piStack_a4 = (int *)*in_ECX;
    uStack_9c = 0;
    uStack_a0 = 0x97;
    uStack_a8 = 0x1006dc91;
    (**(code **)(*piStack_a4 + 0xe4))();
    piStack_b0 = (int *)*in_ECX;
    uStack_a8 = 0;
    uStack_ac = 0x98;
    uStack_b4 = 0x1006dca3;
    (**(code **)(*piStack_b0 + 0xe4))();
    piStack_bc = (int *)*in_ECX;
    uStack_b4 = 0;
    uStack_b8 = 0xa7;
    uStack_c0 = 0x1006dcb5;
    (**(code **)(*piStack_bc + 0xe4))();
    piStack_c8 = (int *)*in_ECX;
    uStack_c0 = 5;
    uStack_c4 = 0x13;
    uStack_cc = 0x1006dcc4;
    (**(code **)(*piStack_c8 + 0xe4))();
    piStack_d4 = (int *)*in_ECX;
    uStack_cc = 6;
    uStack_d0 = 0x14;
    uStack_d8 = 0x1006dcd3;
    (**(code **)(*piStack_d4 + 0xe4))();
    piStack_e0 = (int *)*in_ECX;
    uStack_d8 = 2;
    uStack_dc = 9;
    uStack_e4 = 0x1006dce2;
    (**(code **)(*piStack_e0 + 0xe4))();
    piStack_f0 = (int *)*in_ECX;
    uStack_e4 = 4;
    uStack_e8 = 1;
    piStack_ec = (int *)0x0;
    uStack_f4 = 0x1006dcf3;
    (**(code **)(*piStack_f0 + 0x10c))();
    piStack_100 = (int *)*in_ECX;
    uStack_f4 = 2;
    piStack_f8 = (int *)0x2;
    uStack_fc = 0;
    uStack_104 = 0x1006dd04;
    (**(code **)(*piStack_100 + 0x10c))();
    piStack_110 = (int *)*in_ECX;
    uStack_104 = 3;
    piStack_108 = (int *)0x3;
    uStack_10c = 0;
    uStack_114 = 0x1006dd15;
    (**(code **)(*piStack_110 + 0x10c))();
    piStack_120 = (int *)*in_ECX;
    uStack_114 = 2;
    piStack_118 = (int *)0x5;
    uStack_11c = 0;
    uStack_124 = 0x1006dd26;
    (**(code **)(*piStack_120 + 0x10c))();
    piStack_130 = (int *)*in_ECX;
    uStack_124 = 3;
    piStack_128 = (int *)0x6;
    uStack_12c = 0;
    uStack_134 = 0x1006dd37;
    (**(code **)(*piStack_130 + 0x10c))();
    piStack_140 = (int *)*in_ECX;
    uStack_134 = 4;
    piStack_138 = (int *)0x4;
    uStack_13c = 0;
    puStack_144 = (undefined4 *)0x1006dd48;
    (**(code **)(*piStack_140 + 0x10c))();
    piStack_148 = (int *)*in_ECX;
    uStack_14c = 0x1006dd54;
    puStack_144 = in_ECX + 4;
    (**(code **)(*piStack_148 + 0xf4))();
  }
  return;
}

/* ---- 1006dd60 FUN_1006dd60  size=58  callers=0  [todo] ----
 */
void FUN_1006dd60(void)

{
  int in_ECX;
  
  if ((*(int *)(in_ECX + 0xc) == 0) || (*(int *)(in_ECX + 0x10) == 0)) {
    FUN_1006d920();
    if (*(int *)(in_ECX + 0xc) == 0) {
      return;
    }
    if (*(int *)(in_ECX + 0x10) == 0) {
      return;
    }
  }
  (**(code **)(**(int **)(in_ECX + 0xc) + 0x10))(*(int **)(in_ECX + 0xc));
  (**(code **)(**(int **)(in_ECX + 0x10) + 0x14))(*(int **)(in_ECX + 0x10));
  return;
}

/* ---- 1006dda0 FUN_1006dda0  size=33  callers=0  [todo] ----
 */
void FUN_1006dda0(void)

{
  int in_ECX;
  
  if ((*(int *)(in_ECX + 0xc) == 0) && (FUN_1006d920(), *(int *)(in_ECX + 0xc) == 0)) {
    return;
  }
  (**(code **)(**(int **)(in_ECX + 0xc) + 0x14))(*(int **)(in_ECX + 0xc));
  return;
}

/* ---- 1006e0e0 CPlayerPool::GetScore  size=33  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPool::GetScore(ushort param_1)

{
  int iVar1;
  int in_ECX;
  
  if ((param_1 < 0x3ed) && (iVar1 = *(int *)(in_ECX + 4 + (uint)param_1 * 4), iVar1 != 0)) {
    return *(undefined4 *)(iVar1 + 0x24);
  }
  return 0;
}

/* ---- 1006e110 CPlayerPool::GetPing  size=33  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPlayerPool::GetPing(ushort param_1)

{
  int iVar1;
  int in_ECX;
  
  if ((param_1 < 0x3ed) && (iVar1 = *(int *)(in_ECX + 4 + (uint)param_1 * 4), iVar1 != 0)) {
    return *(undefined4 *)(iVar1 + 4);
  }
  return 0;
}

/* ---- 1006e1c0 CScoreboard::Recalc  size=84  callers=3  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CScoreboard::Recalc(void)

{
  int in_ECX;
  tagRECT local_10;
  
  GetClientRect(_DAT_00c97c1c,&local_10);
  *(undefined4 *)(in_ECX + 0x10) = 0x3f800000;
  *(float *)(in_ECX + 8) = (float)local_10.right * 0.5 - *(float *)(in_ECX + 0x14) * 0.5;
  *(float *)(in_ECX + 0xc) = (float)local_10.bottom * 0.5 - *(float *)(in_ECX + 0x18) * 0.5;
  return;
}

/* ---- 1006e220 CScoreboard::GetRect  size=66  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CScoreboard::GetRect(int *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = FUN_100c7c84();
  *param_1 = iVar1;
  iVar2 = FUN_100c7c84();
  param_1[2] = iVar2 + iVar1;
  iVar1 = FUN_100c7c84();
  param_1[1] = iVar1;
  iVar2 = FUN_100c7c84();
  param_1[3] = iVar2 + iVar1;
  return;
}

/* ---- 1006e270 CScoreboard::Close  size=72  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CScoreboard::Close(void)

{
  int *in_ECX;
  char unaff_SI;
  
  if ((*in_ECX != 0) && (in_ECX[0xd] != 0)) {
    *(undefined1 *)(in_ECX[0xd] + 0x13) = 0;
    (**(code **)(*(int *)in_ECX[0xe] + 0x38))(0);
    (**(code **)(*(int *)in_ECX[0xe] + 0x40))(0);
    if (unaff_SI != '\0') {
      CGame::Unk_1009FFE0(0,0);
    }
    *in_ECX = 0;
  }
  return;
}

