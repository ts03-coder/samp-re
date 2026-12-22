/*
 * Module: gui/ObjectEdit (own)
 * Range: 0x10071470-0x10074C30
 * Notes: ctor 0x10071470, RPC EditObject
 * Functions: 182
 */

/* ---- 10071470 CObjectEdit::CObjectEdit  size=185  callers=1  [reversed] ----
 * strings: 'SAMPAUX3'; 'SAMPAUX3'
 */
/* samp-re: reversed */

void CObjectEdit::CObjectEdit(undefined4 param_1)

{
  DWORD DVar1;
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 0x103) = param_1;
  *(undefined4 *)(in_ECX + 0x7c) = 0;
  *(undefined4 *)(in_ECX + 0x113) = 0xffffffff;
  *(undefined4 *)(in_ECX + 0x80) = 0;
  *(undefined4 *)(in_ECX + 0x84) = 0;
  *(undefined4 *)(in_ECX + 0x78) = 0;
  *(undefined1 *)(in_ECX + 0xa3) = 0;
  *(undefined1 *)(in_ECX + 0xa4) = 0;
  *(undefined1 *)(in_ECX + 0xa5) = 0;
  *(undefined1 *)(in_ECX + 0xa6) = 0;
  *(undefined1 *)(in_ECX + 0xa2) = 0;
  *(undefined2 *)(in_ECX + 0x88) = 0xffff;
  DVar1 = GetTickCount();
  *(DWORD *)(in_ECX + 0x9e) = DVar1;
  CreateLine(param_1,in_ECX + 0x107);
  D3DXCreateFontA(param_1,0x16,0,400,1,0,2,0,0,0,"SAMPAUX3",in_ECX + 0x10b);
  D3DXCreateFontA(param_1,0x1c,0,400,1,0,2,0,0,0,"SAMPAUX3",in_ECX + 0x10f);
  return;
}

/* ---- 10071530 CObjectEdit::WorldToScreen  size=242  callers=2  [reversed] ----
 */
/* samp-re: reversed */

float10 CObjectEdit::WorldToScreen(undefined4 *param_1)

{
  int in_ECX;
  int *piStack_78;
  undefined1 *puStack_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 auStack_60 [8];
  undefined1 local_58 [16];
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 *puStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  local_70 = *param_1;
  local_6c = param_1[1];
  local_68 = param_1[2];
  piStack_78 = *(int **)(in_ECX + 0x103);
  puStack_74 = local_58;
  (**(code **)(*piStack_78 + 0xc0))();
  uStack_10 = 0;
  uStack_14 = 0;
  puStack_18 = (undefined4 *)0x0;
  uStack_1c = 0;
  uStack_24 = 0;
  uStack_28 = 0;
  uStack_2c = 0;
  uStack_30 = 0;
  uStack_38 = 0;
  uStack_3c = 0;
  uStack_40 = 0;
  uStack_44 = 0;
  uStack_c = 0x3f800000;
  uStack_20 = 0x3f800000;
  uStack_34 = 0x3f800000;
  uStack_48 = 0x3f800000;
  Vec3Project(&local_6c,&piStack_78,auStack_60);
  *puStack_18 = &DAT_10140b00;
  puStack_18[1] = &DAT_10140ac0;
  return (float10)(float)&uStack_48;
}

/* ---- 10071630 CObjectEdit::DrawAxes  size=623  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CObjectEdit::DrawAxes(void)

{
  undefined1 *puVar1;
  int in_ECX;
  float10 fVar2;
  float unaff_retaddr;
  undefined4 *puStack_60;
  int **ppiStack_5c;
  int **ppiStack_58;
  undefined4 **ppuStack_54;
  int *piStack_50;
  int *piStack_4c;
  undefined4 *puStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  int *piStack_3c;
  int *piStack_38;
  undefined4 uStack_34;
  undefined4 *puStack_28;
  undefined1 auStack_24 [8];
  undefined4 uStack_1c;
  int aiStack_18 [2];
  int aiStack_10 [3];
  undefined1 *puStack_4;
  
  if (*(int *)(in_ECX + 0x107) == 0) {
    return 0;
  }
  piStack_38 = *(int **)(in_ECX + 0x107);
  uStack_34 = 1;
  piStack_3c = (int *)0x10071658;
  (**(code **)(*piStack_38 + 0x34))();
  puVar1 = puStack_4;
  piStack_3c = (int *)&stack0xffffffd0;
  puStack_44 = auStack_24;
  puStack_40 = puStack_4;
  puStack_28 = (undefined4 *)0x0;
  puStack_48 = (undefined4 *)0x10071684;
  game::ProjectPoint();
  piStack_3c = aiStack_18;
  puStack_40 = auStack_24;
  puStack_44 = (undefined1 *)0x10071698;
  fVar2 = (float10)WorldToScreen();
  if (fVar2 <= (float10)1.0) {
    piStack_3c = (int *)&stack0xffffffd0;
    puStack_44 = auStack_24;
    puStack_40 = puStack_4;
    puStack_48 = (undefined4 *)0x100716cd;
    puStack_4 = (undefined1 *)-unaff_retaddr;
    game::ProjectPoint();
    piStack_3c = aiStack_10;
    puStack_40 = auStack_24;
    puStack_44 = (undefined1 *)0x100716e1;
    fVar2 = (float10)WorldToScreen();
    if (fVar2 <= (float10)1.0) {
      piStack_3c = *(int **)(in_ECX + 0x107);
      puStack_40 = (undefined1 *)0x100716fa;
      (**(code **)(*piStack_3c + 0x10))();
      piStack_4c = *(int **)(in_ECX + 0x107);
      puStack_40 = (undefined1 *)0xffcc9999;
      puStack_44 = (undefined1 *)0x2;
      puStack_48 = &uStack_1c;
      piStack_50 = (int *)0x10071712;
      (**(code **)(*piStack_4c + 0x14))();
      piStack_50 = *(int **)(in_ECX + 0x107);
      ppuStack_54 = (undefined4 **)0x1007171e;
      (**(code **)(*piStack_50 + 0x44))();
      ppuStack_54 = &puStack_48;
      ppiStack_5c = &piStack_3c;
      ppiStack_58 = (int **)puVar1;
      puStack_48 = (undefined4 *)0x0;
      puStack_44 = (undefined1 *)aiStack_18[0];
      puStack_40 = (undefined1 *)0x0;
      puStack_60 = (undefined4 *)0x10071746;
      game::ProjectPoint();
      ppuStack_54 = (undefined4 **)&stack0xffffffd0;
      ppiStack_58 = &piStack_3c;
      ppiStack_5c = (int **)0x1007175a;
      fVar2 = (float10)WorldToScreen();
      if (fVar2 <= (float10)1.0) {
        ppuStack_54 = &puStack_48;
        ppiStack_5c = &piStack_3c;
        ppiStack_58 = (int **)puVar1;
        puStack_44 = (undefined1 *)uStack_1c;
        puStack_60 = (undefined4 *)0x10071783;
        game::ProjectPoint();
        ppuStack_54 = &puStack_28;
        ppiStack_58 = &piStack_3c;
        ppiStack_5c = (int **)0x10071797;
        fVar2 = (float10)WorldToScreen();
        if (fVar2 <= (float10)1.0) {
          ppuStack_54 = *(undefined4 ***)(in_ECX + 0x107);
          ppiStack_58 = (int **)0x100717b4;
          (*(code *)(*ppuStack_54)[4])();
          ppiStack_58 = (int **)0xffcc9999;
          ppiStack_5c = (int **)0x2;
          puStack_60 = &uStack_34;
          (**(code **)(**(int **)(in_ECX + 0x107) + 0x14))(*(int **)(in_ECX + 0x107));
          (**(code **)(**(int **)(in_ECX + 0x107) + 0x44))(*(int **)(in_ECX + 0x107));
          puStack_60 = (undefined4 *)0x0;
          ppiStack_5c = (int **)0x0;
          ppiStack_58 = (int **)-unaff_retaddr;
          game::ProjectPoint(&ppuStack_54,puVar1,&puStack_60);
          fVar2 = (float10)WorldToScreen(&ppuStack_54,&puStack_48);
          if (fVar2 <= (float10)1.0) {
            ppiStack_58 = (int **)uStack_34;
            game::ProjectPoint(&ppuStack_54,puVar1,&puStack_60);
            fVar2 = (float10)WorldToScreen(&ppuStack_54,&puStack_40);
            if (fVar2 <= (float10)1.0) {
              (**(code **)(**(int **)(in_ECX + 0x107) + 0x10))(*(int **)(in_ECX + 0x107));
              (**(code **)(**(int **)(in_ECX + 0x107) + 0x14))
                        (*(int **)(in_ECX + 0x107),&piStack_4c,2,0xffcc9999);
              (**(code **)(**(int **)(in_ECX + 0x107) + 0x44))(*(int **)(in_ECX + 0x107));
              return 1;
            }
          }
        }
      }
    }
  }
  return 0;
}

/* ---- 100718a0 CObjectEdit::GetButtonBackground  size=6  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined * CObjectEdit::GetButtonBackground(void)

{
  return &DAT_100e62f8;
}

/* ---- 100718b0 CObjectEdit::GetAxisIcon  size=146  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined * CObjectEdit::GetAxisIcon(int param_1)

{
  int iVar1;
  int in_ECX;
  
  if (param_1 == 0) {
    iVar1 = *(int *)(in_ECX + 0x7c);
    if (iVar1 == 0) {
      return &DAT_100ea2c0;
    }
    if (iVar1 == 1) {
      return &DAT_100ea2bc;
    }
    if (iVar1 == 2) {
      return &DAT_100e6304;
    }
  }
  else if (param_1 == 1) {
    iVar1 = *(int *)(in_ECX + 0x7c);
    if (iVar1 == 0) {
      return &DAT_100e6274;
    }
    if (iVar1 == 1) {
      return &DAT_100e5810;
    }
    if (iVar1 == 2) {
      return &DAT_100e6278;
    }
  }
  else if (param_1 == 2) {
    iVar1 = *(int *)(in_ECX + 0x7c);
    if (iVar1 == 0) {
      return &DAT_100e6350;
    }
    if (iVar1 == 1) {
      return &DAT_100e58e0;
    }
    if (iVar1 == 2) {
      return &DAT_100e6430;
    }
  }
  return &DAT_100e6248;
}

/* ---- 10071950 CObjectEdit::CenterRect  size=63  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObjectEdit::CenterRect(int *param_1,int *param_2)

{
  int iVar1;
  int *in_ECX;
  
  iVar1 = *param_2 - *in_ECX / 2;
  *param_1 = iVar1;
  param_1[2] = *in_ECX + iVar1;
  iVar1 = param_2[1] - in_ECX[1] / 2;
  param_1[1] = iVar1;
  param_1[3] = in_ECX[1] + iVar1;
  return;
}

/* ---- 10071990 CObjectEdit::ClearRect  size=20  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObjectEdit::ClearRect(undefined4 *param_1)

{
  *param_1 = 0;
  param_1[2] = 0;
  param_1[1] = 0;
  param_1[3] = 0;
  return;
}

/* ---- 100719b0 CObjectEdit::UpdateHover  size=331  callers=2  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CObjectEdit::UpdateHover(void)

{
  POINT pt;
  POINT pt_00;
  POINT pt_01;
  POINT pt_02;
  POINT pt_03;
  POINT pt_04;
  POINT pt_05;
  BOOL BVar1;
  int in_ECX;
  tagPOINT local_8;
  
  GetCursorPos(&local_8);
  ScreenToClient(_DAT_00c97c1c,&local_8);
  if ((*(int *)(in_ECX + 0x84) == 0) || (*(int *)(g_pGame + 0x61) == 0)) {
    *(undefined4 *)(in_ECX + 0x113) = 0xffffffff;
    return;
  }
  pt.y = local_8.y;
  pt.x = local_8.x;
  BVar1 = PtInRect((RECT *)(in_ECX + 8),pt);
  if (BVar1 != 0) {
    *(undefined4 *)(in_ECX + 0x113) = 0;
    return;
  }
  pt_00.y = local_8.y;
  pt_00.x = local_8.x;
  BVar1 = PtInRect((RECT *)(in_ECX + 0x18),pt_00);
  if (BVar1 != 0) {
    *(undefined4 *)(in_ECX + 0x113) = 1;
    return;
  }
  pt_01.y = local_8.y;
  pt_01.x = local_8.x;
  BVar1 = PtInRect((RECT *)(in_ECX + 0x28),pt_01);
  if (BVar1 != 0) {
    *(undefined4 *)(in_ECX + 0x113) = 2;
    return;
  }
  pt_02.y = local_8.y;
  pt_02.x = local_8.x;
  BVar1 = PtInRect((RECT *)(in_ECX + 0x38),pt_02);
  if (BVar1 != 0) {
    *(undefined4 *)(in_ECX + 0x113) = 3;
    return;
  }
  pt_03.y = local_8.y;
  pt_03.x = local_8.x;
  BVar1 = PtInRect((RECT *)(in_ECX + 0x48),pt_03);
  if (BVar1 != 0) {
    *(undefined4 *)(in_ECX + 0x113) = 4;
    return;
  }
  pt_04.y = local_8.y;
  pt_04.x = local_8.x;
  BVar1 = PtInRect((RECT *)(in_ECX + 0x58),pt_04);
  if (BVar1 != 0) {
    *(undefined4 *)(in_ECX + 0x113) = 5;
    return;
  }
  pt_05.y = local_8.y;
  pt_05.x = local_8.x;
  BVar1 = PtInRect((RECT *)(in_ECX + 0x68),pt_05);
  *(uint *)(in_ECX + 0x113) = (-(uint)(BVar1 != 0) & 0xb) - 1;
  return;
}

/* ---- 10071b00 CObjectEdit::SetMode  size=23  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CObjectEdit::SetMode(int param_1)

{
  int in_ECX;
  
  if ((*(int *)(in_ECX + 0x78) == 1) && (param_1 == 2)) {
    param_1 = 0;
  }
  *(int *)(in_ECX + 0x7c) = param_1;
  return;
}

/* ---- 10071b20 CObjectEdit::MoveAttached  size=419  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObjectEdit::MoveAttached(int param_1,float param_2)

{
  int iVar1;
  float fVar2;
  int iVar3;
  int in_ECX;
  float10 fVar4;
  
  iVar1 = *(int *)(in_ECX + 0x8a);
  iVar3 = CGame::FindPlayerPed();
  if ((((-1 < iVar1) && (iVar1 < 10)) && (*(int *)(iVar3 + 0x4c + iVar1 * 4) != 0)) &&
     (iVar3 = iVar1 * 0x34 + 0x74 + iVar3, iVar3 != 0)) {
    if (param_1 == 0) {
      iVar1 = *(int *)(in_ECX + 0x7c);
      if (iVar1 == 0) {
        *(float *)(iVar3 + 8) = param_2 * 0.1 + *(float *)(iVar3 + 8);
        return;
      }
      if (iVar1 == 1) {
        fVar4 = (float10)game::NormalizeAngle(param_2 * 10.0 + *(float *)(iVar3 + 0x14));
        *(float *)(iVar3 + 0x14) = (float)fVar4;
        return;
      }
      if ((iVar1 == 2) &&
         (fVar2 = param_2 * 0.1 + *(float *)(iVar3 + 0x20), *(float *)(iVar3 + 0x20) = fVar2,
         fVar2 < 0.0)) {
        *(undefined4 *)(iVar3 + 0x20) = 0;
        return;
      }
    }
    else if (param_1 == 1) {
      iVar1 = *(int *)(in_ECX + 0x7c);
      if (iVar1 == 0) {
        *(float *)(iVar3 + 0xc) = param_2 * 0.1 + *(float *)(iVar3 + 0xc);
        return;
      }
      if (iVar1 == 1) {
        fVar4 = (float10)game::NormalizeAngle(param_2 * 10.0 + *(float *)(iVar3 + 0x18));
        *(float *)(iVar3 + 0x18) = (float)fVar4;
        return;
      }
      if ((iVar1 == 2) &&
         (fVar2 = param_2 * 0.1 + *(float *)(iVar3 + 0x24), *(float *)(iVar3 + 0x24) = fVar2,
         fVar2 < 0.0)) {
        *(undefined4 *)(iVar3 + 0x24) = 0;
        return;
      }
    }
    else if (param_1 == 2) {
      iVar1 = *(int *)(in_ECX + 0x7c);
      if (iVar1 == 0) {
        *(float *)(iVar3 + 0x10) = param_2 * 0.1 + *(float *)(iVar3 + 0x10);
        return;
      }
      if (iVar1 == 1) {
        fVar4 = (float10)game::NormalizeAngle(param_2 * 10.0 + *(float *)(iVar3 + 0x1c));
        *(float *)(iVar3 + 0x1c) = (float)fVar4;
        return;
      }
      if ((iVar1 == 2) &&
         (fVar2 = param_2 * 0.1 + *(float *)(iVar3 + 0x28), *(float *)(iVar3 + 0x28) = fVar2,
         fVar2 < 0.0)) {
        *(undefined4 *)(iVar3 + 0x28) = 0;
      }
    }
  }
  return;
}

/* ---- 10071cd0 CObjectEdit::CenterCursor  size=81  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CObjectEdit::CenterCursor(void)

{
  int Y;
  int in_ECX;
  int X;
  tagRECT local_10;
  
  GetClientRect(_DAT_00c97c1c,&local_10);
  Y = (local_10.bottom - local_10.top) / 2;
  X = (local_10.right - local_10.left) / 2;
  *(int *)(in_ECX + 0xa7) = X;
  *(int *)(in_ECX + 0xab) = Y;
  SetCursorPos(X,Y);
  return;
}

/* ---- 10071d30 CObjectEdit::EditObject  size=180  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObjectEdit::EditObject(ushort param_1,undefined4 param_2)

{
  int iVar1;
  int in_ECX;
  undefined4 extraout_EDX;
  
  *(undefined4 *)(in_ECX + 0x80) = 1;
  *(undefined4 *)(in_ECX + 0x78) = 1;
  SetMode(0);
  *(ushort *)(in_ECX + 0x88) = param_1;
  *(undefined4 *)(in_ECX + 0x8e) = param_2;
  *(undefined1 *)(in_ECX + 0xa2) = 0;
  CGame::Unk_1009FFE0(0,extraout_EDX);
  *(undefined4 *)(g_pGame + 0x65) = 0;
  CGame::Unk_1009FEC0();
  if ((((g_pNetGame != 0) &&
       (iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14), param_1 < 0x3e9)) &&
      (*(int *)(iVar1 + 4 + (uint)param_1 * 4) != 0)) &&
     (iVar1 = *(int *)(iVar1 + 0xfa4 + (uint)param_1 * 4), iVar1 != 0)) {
    *(undefined4 *)(in_ECX + 0x92) = *(undefined4 *)(iVar1 + 0xad);
    *(undefined4 *)(in_ECX + 0x96) = *(undefined4 *)(iVar1 + 0xb1);
    *(undefined4 *)(in_ECX + 0x9a) = *(undefined4 *)(iVar1 + 0xb5);
  }
  return;
}

/* ---- 10071df0 CObjectEdit::EditAttachedObject  size=91  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObjectEdit::EditAttachedObject(undefined4 param_1)

{
  int in_ECX;
  int extraout_ECX;
  undefined4 extraout_EDX;
  
  *(undefined4 *)(in_ECX + 0x80) = 1;
  *(undefined4 *)(in_ECX + 0x78) = 2;
  SetMode(0);
  *(undefined4 *)(extraout_ECX + 0x8a) = param_1;
  *(undefined2 *)(extraout_ECX + 0x88) = 0xffff;
  *(char *)(extraout_ECX + 0xa2) = (char)extraout_EDX;
  CGame::Unk_1009FFE0(0,extraout_EDX);
  *(undefined4 *)(g_pGame + 0x65) = 0;
  CGame::Unk_1009FEC0();
  return;
}

/* ---- 10071e50 CObjectEdit::DrawButton  size=866  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObjectEdit::DrawButton(int param_1)

{
  int iVar1;
  int in_ECX;
  undefined8 uVar2;
  undefined4 uVar3;
  undefined1 **ppuVar4;
  undefined1 **ppuStack_30;
  undefined4 uStack_2c;
  int *piStack_28;
  int *piStack_24;
  undefined *puStack_20;
  undefined *puStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  int iStack_10;
  
  iStack_10 = -0x66ddddde;
  if (param_1 == 0) {
    piStack_24 = *(int **)(in_ECX + 0x10f);
    iStack_10 = 0x105;
    puStack_14 = &stack0x00000008;
    puStack_18 = (undefined1 *)0x1;
    puStack_1c = &DAT_100e62f8;
    puStack_20 = (undefined *)0x0;
    piStack_28 = (int *)0x10071e9f;
    (**(code **)(*piStack_24 + 0x38))();
    iVar1 = **(int **)(in_ECX + 0x10b);
    piStack_28 = (int *)0xff9999cc;
    uStack_2c = 0x105;
    ppuStack_30 = &puStack_14;
    uVar3 = 1;
    uVar2 = GetAxisIcon(0);
    (**(code **)(iVar1 + 0x38))((int)((ulonglong)uVar2 >> 0x20),0,(int)uVar2,uVar3);
    CenterRect(in_ECX + 8,&ppuStack_30);
    return;
  }
  if (param_1 == 1) {
    piStack_24 = *(int **)(in_ECX + 0x10f);
    iStack_10 = 0x105;
    puStack_14 = &stack0x00000008;
    puStack_18 = (undefined1 *)0x1;
    puStack_1c = &DAT_100e62f8;
    puStack_20 = (undefined *)0x0;
    piStack_28 = (int *)0x10071f1f;
    (**(code **)(*piStack_24 + 0x38))();
    iVar1 = **(int **)(in_ECX + 0x10b);
    piStack_28 = (int *)0xffcc9999;
    uStack_2c = 0x105;
    ppuStack_30 = &puStack_14;
    uVar3 = 1;
    uVar2 = GetAxisIcon(1);
    (**(code **)(iVar1 + 0x38))((int)((ulonglong)uVar2 >> 0x20),0,(int)uVar2,uVar3);
    CenterRect(in_ECX + 0x18,&ppuStack_30);
    return;
  }
  if (param_1 == 2) {
    if (*(int *)(in_ECX + 0x113) == 2) {
      iStack_10 = (-(uint)(*(char *)(in_ECX + 0xa3) != '\0') & 0xffcc999a) - 0x555556;
    }
    piStack_28 = *(int **)(in_ECX + 0x10f);
    puStack_14 = (undefined1 *)0x105;
    puStack_18 = &stack0x00000008;
    puStack_1c = (undefined *)0x1;
    puStack_20 = &DAT_100e62f8;
    piStack_24 = (int *)0x0;
    uStack_2c = 0x10071fa3;
    (**(code **)(*piStack_28 + 0x38))();
    iVar1 = **(int **)(in_ECX + 0x10b);
    uStack_2c = 0xff99cc99;
    ppuStack_30 = (undefined1 **)0x105;
    ppuVar4 = &puStack_14;
    uVar3 = 1;
    uVar2 = GetAxisIcon(2);
    (**(code **)(iVar1 + 0x38))((int)((ulonglong)uVar2 >> 0x20),0,(int)uVar2,uVar3,ppuVar4);
    CenterRect(in_ECX + 0x28,&ppuStack_30);
    return;
  }
  if (param_1 == 3) {
    piStack_24 = *(int **)(in_ECX + 0x10f);
    iStack_10 = 0x105;
    puStack_14 = &stack0x00000008;
    puStack_18 = (undefined1 *)0x1;
    puStack_1c = &DAT_100e62f8;
    puStack_20 = (undefined *)0x0;
    piStack_28 = (int *)0x10072020;
    (**(code **)(*piStack_24 + 0x38))();
    piStack_28 = (int *)0xff999999;
    uStack_2c = 0x105;
    ppuStack_30 = &puStack_14;
    (**(code **)(**(int **)(in_ECX + 0x10b) + 0x38))(*(int **)(in_ECX + 0x10b),0,&DAT_100ea290,1);
    CenterRect(in_ECX + 0x38,&ppuStack_30);
    return;
  }
  if (param_1 == 4) {
    piStack_24 = *(int **)(in_ECX + 0x10f);
    iStack_10 = 0x105;
    puStack_14 = &stack0x00000008;
    puStack_18 = (undefined1 *)0x1;
    puStack_1c = &DAT_100e62f8;
    puStack_20 = (undefined *)0x0;
    piStack_28 = (int *)0x10072097;
    (**(code **)(*piStack_24 + 0x38))();
    piStack_28 = (int *)0xff999999;
    uStack_2c = 0x105;
    ppuStack_30 = &puStack_14;
    (**(code **)(**(int **)(in_ECX + 0x10b) + 0x38))(*(int **)(in_ECX + 0x10b),0,&DAT_100e6248,1);
    CenterRect(in_ECX + 0x48,&ppuStack_30);
    return;
  }
  if (param_1 == 5) {
    piStack_24 = *(int **)(in_ECX + 0x10f);
    iStack_10 = 0x105;
    puStack_14 = &stack0x00000008;
    puStack_18 = (undefined1 *)0x1;
    puStack_1c = &DAT_100e62f8;
    puStack_20 = (undefined *)0x0;
    piStack_28 = (int *)0x1007210d;
    (**(code **)(*piStack_24 + 0x38))();
    piStack_28 = (int *)0xff999999;
    uStack_2c = 0x105;
    ppuStack_30 = &puStack_14;
    (**(code **)(**(int **)(in_ECX + 0x10b) + 0x38))(*(int **)(in_ECX + 0x10b),0,&DAT_100ea2c4,1);
    CenterRect(in_ECX + 0x58,&ppuStack_30);
    return;
  }
  if (param_1 == 10) {
    piStack_24 = *(int **)(in_ECX + 0x10f);
    iStack_10 = 0x105;
    puStack_14 = &stack0x00000008;
    puStack_18 = (undefined1 *)0x1;
    puStack_1c = &DAT_100e62f8;
    puStack_20 = (undefined *)0x0;
    piStack_28 = (int *)0x10072179;
    (**(code **)(*piStack_24 + 0x38))();
    piStack_28 = (int *)0xff999999;
    uStack_2c = 0x105;
    ppuStack_30 = &puStack_14;
    (**(code **)(**(int **)(in_ECX + 0x10b) + 0x38))(*(int **)(in_ECX + 0x10b),0,&DAT_100e62c0,1);
    CenterRect(in_ECX + 0x68,&ppuStack_30);
  }
  return;
}

/* ---- 100721c0 CObjectEdit::SendObjectEdit  size=514  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CObjectEdit::SendObjectEdit(uint param_1)

{
  ushort uVar1;
  int iVar2;
  DWORD DVar3;
  int in_ECX;
  uint local_170;
  undefined4 local_16c;
  undefined4 local_168;
  uint local_164;
  undefined1 local_160 [48];
  uint local_130;
  uint local_12c;
  uint local_128;
  undefined1 local_120 [276];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e42db;
  local_c = ExceptionList;
  uVar1 = *(ushort *)(in_ECX + 0x88);
  iVar2 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14);
  if ((((uVar1 < 0x3e9) && (*(int *)(iVar2 + 4 + (uint)uVar1 * 4) != 0)) &&
      (*(int *)(iVar2 + 0xfa4 + (uint)uVar1 * 4) != 0)) &&
     ((ExceptionList = &local_c, param_1 != 2 ||
      (ExceptionList = &local_c, DVar3 = GetTickCount(),
      0xf9 < (int)(DVar3 - *(int *)(in_ECX + 0x9e)))))) {
    DVar3 = GetTickCount();
    local_168 = *(undefined4 *)(in_ECX + 0x92);
    local_164 = *(uint *)(in_ECX + 0x9a);
    *(DWORD *)(in_ECX + 0x9e) = DVar3;
    local_16c = *(undefined4 *)(in_ECX + 0x96);
    CEntity::GetMatrix(local_160);
    BitStream::BitStream();
    local_4 = 0;
    if (*(int *)(in_ECX + 0x8e) == 0) {
      BitStream::Write0();
    }
    else {
      BitStream::Write1();
    }
    local_170 = (uint)*(ushort *)(in_ECX + 0x88);
    BitStream::WriteBits(&local_170,0x10,1);
    local_170 = param_1;
    BitStream::WriteBits(&local_170,0x20,1);
    local_170 = local_130;
    BitStream::WriteBits(&local_170,0x20,1);
    local_170 = local_12c;
    BitStream::WriteBits(&local_170,0x20,1);
    local_170 = local_128;
    BitStream::WriteBits(&local_170,0x20,1);
    BitStream::WriteBits(&local_168,0x20,1);
    BitStream::WriteBits(&local_16c,0x20,1);
    local_170 = local_164;
    BitStream::WriteBits(&local_170,0x20,1);
    (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e5ea0,local_120,1,9,0,0);
    local_4 = 0xffffffff;
    BitStream::~BitStream();
  }
  ExceptionList = local_c;
  return;
}

/* ---- 100723d0 CObjectEdit::SendAttachedEdit  size=242  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObjectEdit::SendAttachedEdit(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int in_ECX;
  undefined4 local_124;
  undefined1 local_120 [252];
  void *pvStack_24;
  undefined4 uStack_1c;
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e42fb;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  BitStream::BitStream();
  iVar1 = *(int *)(in_ECX + 0x8a);
  local_4 = 0;
  iVar2 = CGame::FindPlayerPed();
  if (((iVar1 < 0) || (9 < iVar1)) || (*(int *)(iVar2 + 0x4c + iVar1 * 4) == 0)) {
    iVar2 = 0;
  }
  else {
    iVar2 = iVar1 * 0x34 + 0x74 + iVar2;
  }
  local_124 = param_1;
  BitStream::WriteBits(&local_124,0x20,1);
  local_124 = *(undefined4 *)(in_ECX + 0x8a);
  BitStream::WriteBits(&local_124,0x20,1);
  BitStream::Write(iVar2,0x34);
  (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e5ea4,local_120,1,9,0,0);
  uStack_1c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = pvStack_24;
  return;
}

/* ---- 100724d0 CObjectEdit::Stop  size=109  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void CObjectEdit::Stop(int param_1)

{
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 0x80) = 0;
  CGame::Unk_1009FFE0(0,1);
  if (*(int *)(g_pInput + 0x14e0) != 0) {
    CInput::Close();
    CInput::Open();
  }
  if (*(int *)(in_ECX + 0x78) == 2) {
    SendAttachedEdit(param_1 != 0);
  }
  if (*(int *)(in_ECX + 0x78) == 1) {
    SendObjectEdit(param_1 != 0);
  }
  return;
}

/* ---- 10072540 CObjectEdit::DrawGizmo  size=1483  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CObjectEdit::DrawGizmo(void)

{
  float fVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int *in_ECX;
  float10 fVar7;
  undefined8 uVar8;
  float unaff_retaddr;
  float *pfStack_80;
  undefined4 **ppuStack_7c;
  int *piStack_78;
  int *piStack_74;
  undefined1 *puStack_70;
  float *pfStack_6c;
  float *pfStack_68;
  int *piStack_64;
  int *piStack_60;
  float fStack_5c;
  float fStack_48;
  float afStack_44 [2];
  undefined1 auStack_3c [4];
  undefined1 auStack_38 [4];
  float fStack_34;
  undefined4 auStack_30 [4];
  int local_20;
  float local_1c;
  int local_18;
  int local_14;
  undefined4 *puStack_4;
  
  if (*(int *)((int)in_ECX + 0x107) != 0) {
    if (*(int **)((int)in_ECX + 0x10f) != (int *)0x0) {
      iVar3 = **(int **)((int)in_ECX + 0x10f);
      fStack_5c = -1.7014118e+38;
      piStack_60 = (int *)0x505;
      piStack_64 = &local_20;
      pfStack_68 = (float *)0xffffffff;
      pfStack_6c = (float *)0x10072579;
      uVar8 = GetButtonBackground();
      piStack_74 = (int *)((ulonglong)uVar8 >> 0x20);
      pfStack_6c = (float *)uVar8;
      puStack_70 = (undefined1 *)0x0;
      piStack_78 = (int *)0x10072580;
      (**(code **)(iVar3 + 0x38))();
    }
    piStack_60 = *(int **)((int)in_ECX + 0x107);
    fStack_5c = 1.4013e-45;
    *in_ECX = local_18 - local_20;
    in_ECX[1] = local_14 - (int)local_1c;
    piStack_64 = (int *)0x100725a7;
    (**(code **)(*piStack_60 + 0x34))();
    puVar2 = puStack_4;
    piStack_64 = (int *)&stack0xffffffb0;
    pfStack_6c = afStack_44;
    pfStack_68 = (float *)puStack_4;
    fStack_48 = 0.0;
    puStack_70 = (undefined1 *)0x100725d3;
    game::ProjectPoint();
    piStack_64 = (int *)auStack_38;
    pfStack_68 = afStack_44;
    pfStack_6c = (float *)0x100725e7;
    fVar7 = (float10)WorldToScreen();
    if (fVar7 <= (float10)1.0) {
      piStack_64 = (int *)&stack0xffffffb0;
      fVar1 = -unaff_retaddr;
      pfStack_6c = afStack_44;
      pfStack_68 = (float *)puStack_4;
      puStack_70 = (undefined1 *)0x10072616;
      puStack_4 = (undefined4 *)fVar1;
      game::ProjectPoint();
      piStack_64 = auStack_30;
      pfStack_68 = afStack_44;
      pfStack_6c = (float *)0x1007262a;
      fVar7 = (float10)WorldToScreen();
      if (fVar7 <= (float10)1.0) {
        piStack_64 = *(int **)((int)in_ECX + 0x107);
        pfStack_68 = (float *)0x10072647;
        (**(code **)(*piStack_64 + 0x10))();
        piStack_74 = *(int **)((int)in_ECX + 0x107);
        pfStack_68 = (float *)0xff9999cc;
        pfStack_6c = (float *)0x2;
        puStack_70 = auStack_3c;
        piStack_78 = (int *)0x1007265f;
        (**(code **)(*piStack_74 + 0x14))();
        piStack_78 = *(int **)((int)in_ECX + 0x107);
        ppuStack_7c = (undefined4 **)0x1007266b;
        (**(code **)(*piStack_78 + 0x44))();
        if (*(char *)((int)in_ECX + 0xa3) == '\0') {
          if (ABS(fVar1 - fStack_48) <= ABS(0.0 - afStack_44[0])) {
            if (afStack_44[0] <= 0.0) {
              *(undefined1 *)(in_ECX + 0x29) = 0;
            }
            else {
              *(undefined1 *)(in_ECX + 0x29) = 1;
            }
            *(undefined4 *)((int)in_ECX + 0xb7) = 1;
          }
          else if (fStack_48 <= fVar1) {
            *(undefined1 *)(in_ECX + 0x29) = 0;
            *(undefined4 *)((int)in_ECX + 0xb7) = 0;
          }
          else {
            *(undefined1 *)(in_ECX + 0x29) = 1;
            *(undefined4 *)((int)in_ECX + 0xb7) = 0;
          }
        }
        ppuStack_7c = (undefined4 **)0x100726fd;
        iVar3 = FUN_100c7c84();
        ppuStack_7c = (undefined4 **)0x10072708;
        iVar4 = FUN_100c7c84();
        pfStack_80 = (float *)(iVar3 + 1);
        ppuStack_7c = (undefined4 **)(iVar4 + 1);
        DrawButton(0,iVar3,iVar4);
        ppuStack_7c = &pfStack_68;
        pfStack_80 = (float *)puVar2;
        pfStack_68 = (float *)0x0;
        piStack_64 = (int *)local_18;
        piStack_60 = (int *)0x0;
        game::ProjectPoint(&fStack_5c);
        ppuStack_7c = (undefined4 **)&stack0xffffffb0;
        pfStack_80 = &fStack_5c;
        fVar7 = (float10)WorldToScreen();
        if (fVar7 <= (float10)1.0) {
          ppuStack_7c = &pfStack_68;
          pfStack_80 = (float *)puVar2;
          piStack_64 = (int *)local_1c;
          game::ProjectPoint(&fStack_5c);
          ppuStack_7c = (undefined4 **)&fStack_48;
          pfStack_80 = &fStack_5c;
          fVar7 = (float10)WorldToScreen();
          if (fVar7 <= (float10)1.0) {
            ppuStack_7c = *(undefined4 ***)((int)in_ECX + 0x107);
            pfStack_80 = (float *)0x100727be;
            (**(code **)((int)*ppuStack_7c + 0x10))();
            pfStack_80 = (float *)0xffcc9999;
            (**(code **)(**(int **)((int)in_ECX + 0x107) + 0x14))
                      (*(int **)((int)in_ECX + 0x107),&stack0xffffffac,2);
            (**(code **)(**(int **)((int)in_ECX + 0x107) + 0x44))(*(int **)((int)in_ECX + 0x107));
            if (*(char *)((int)in_ECX + 0xa3) == '\0') {
              if (ABS((float)pfStack_68 - (float)piStack_60) <= ABS((float)piStack_64 - fStack_5c))
              {
                if (fStack_5c <= (float)piStack_64) {
                  *(undefined1 *)((int)in_ECX + 0xa5) = 0;
                }
                else {
                  *(undefined1 *)((int)in_ECX + 0xa5) = 1;
                }
                *(undefined4 *)((int)in_ECX + 0xbb) = 1;
              }
              else if ((float)piStack_60 <= (float)pfStack_68) {
                *(undefined1 *)((int)in_ECX + 0xa5) = 0;
                *(undefined4 *)((int)in_ECX + 0xbb) = 0;
              }
              else {
                *(undefined1 *)((int)in_ECX + 0xa5) = 1;
                *(undefined4 *)((int)in_ECX + 0xbb) = 0;
              }
            }
            iVar3 = FUN_100c7c84();
            iVar4 = FUN_100c7c84();
            DrawButton(1,iVar3,iVar4,iVar3 + 1,iVar4 + 1);
            pfStack_80 = (float *)0x0;
            ppuStack_7c = (undefined4 **)0x0;
            piStack_78 = (int *)auStack_30[0];
            game::ProjectPoint(&piStack_74,puVar2,&pfStack_80);
            fVar7 = (float10)WorldToScreen(&piStack_74,&pfStack_68);
            if (fVar7 <= (float10)1.0) {
              piStack_78 = (int *)fStack_34;
              game::ProjectPoint(&piStack_74,puVar2,&pfStack_80);
              fVar7 = (float10)WorldToScreen(&piStack_74,&piStack_60);
              if (fVar7 <= (float10)1.0) {
                (**(code **)(**(int **)((int)in_ECX + 0x107) + 0x10))
                          (*(int **)((int)in_ECX + 0x107));
                (**(code **)(**(int **)((int)in_ECX + 0x107) + 0x14))
                          (*(int **)((int)in_ECX + 0x107),&pfStack_6c,2,0xff99cc99);
                (**(code **)(**(int **)((int)in_ECX + 0x107) + 0x44))
                          (*(int **)((int)in_ECX + 0x107));
                if (*(char *)((int)in_ECX + 0xa3) == '\0') {
                  if (ABS((float)pfStack_80 - (float)piStack_78) <=
                      ABS((float)ppuStack_7c - (float)piStack_74)) {
                    if ((float)piStack_74 <= (float)ppuStack_7c) {
                      *(undefined1 *)((int)in_ECX + 0xa6) = 0;
                    }
                    else {
                      *(undefined1 *)((int)in_ECX + 0xa6) = 1;
                    }
                    *(undefined4 *)((int)in_ECX + 0xbf) = 1;
                  }
                  else if ((float)piStack_78 <= (float)pfStack_80) {
                    *(undefined1 *)((int)in_ECX + 0xa6) = 0;
                    *(undefined4 *)((int)in_ECX + 0xbf) = 0;
                  }
                  else {
                    *(undefined1 *)((int)in_ECX + 0xa6) = 1;
                    *(undefined4 *)((int)in_ECX + 0xbf) = 0;
                  }
                }
                iVar3 = FUN_100c7c84();
                iVar4 = FUN_100c7c84();
                DrawButton(2,iVar3,iVar4,iVar3 + 1,iVar4 + 1);
                iVar5 = FUN_100c7c84();
                iVar6 = FUN_100c7c84();
                iVar3 = iVar5 + 1;
                iVar4 = iVar6 + 1;
                DrawButton(10,iVar5,iVar6,iVar3,iVar4);
                if (*(char *)((int)in_ECX + 0xa2) == '\0') {
                  ClearRect(in_ECX + 0x16);
                }
                else {
                  iVar5 = iVar5 + (-2 - *in_ECX);
                  iVar3 = iVar3 + (-2 - *in_ECX);
                  DrawButton(5,iVar5,iVar6,iVar3,iVar4);
                }
                iVar5 = iVar5 + (-2 - *in_ECX);
                iVar3 = iVar3 + (-2 - *in_ECX);
                DrawButton(4,iVar5,iVar6,iVar3,iVar4);
                DrawButton(3,iVar5 + (-2 - *in_ECX),iVar6,iVar3 + (-2 - *in_ECX),iVar4);
                return 1;
              }
            }
          }
        }
      }
    }
  }
  return 0;
}

/* ---- 10072b20 CObjectEdit::MoveObject  size=591  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObjectEdit::MoveObject(int param_1,float param_2)

{
  ushort uVar1;
  int in_ECX;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  float10 fVar5;
  undefined1 local_64 [4];
  undefined1 local_60 [4];
  undefined1 local_5c [4];
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  float local_4c;
  float local_48;
  float local_44;
  undefined4 local_40 [12];
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_4c = 0.0;
  local_48 = 0.0;
  local_44 = 0.0;
  uVar1 = *(ushort *)(in_ECX + 0x88);
  iVar2 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14);
  if (1000 < uVar1) {
    return;
  }
  if (*(int *)(iVar2 + 4 + (uint)uVar1 * 4) == 0) {
    return;
  }
  if (*(int *)(iVar2 + 0xfa4 + (uint)uVar1 * 4) == 0) {
    return;
  }
  CEntity::GetEulerRotation(local_5c,local_60,local_64);
  CEntity::ClearPhysicalFlag8();
  puVar3 = (undefined4 *)(in_ECX + 0xc3);
  puVar4 = local_40;
  for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = *puVar3;
    puVar3 = puVar3 + 1;
    puVar4 = puVar4 + 1;
  }
  local_54 = local_c;
  local_58 = local_10;
  local_50 = local_8;
  if (param_1 == 0) {
    if (*(int *)(in_ECX + 0x7c) != 0) {
      if (*(int *)(in_ECX + 0x7c) != 1) goto LAB_10072d4d;
      fVar5 = (float10)game::NormalizeAngle(param_2 * 10.0 + *(float *)(in_ECX + 0x92));
      *(float *)(in_ECX + 0x92) = (float)fVar5;
LAB_10072d46:
      CObject::SetRotation(in_ECX + 0x92);
      goto LAB_10072d4d;
    }
    local_4c = param_2;
  }
  else if (param_1 == 1) {
    if (*(int *)(in_ECX + 0x7c) != 0) {
      if (*(int *)(in_ECX + 0x7c) != 1) goto LAB_10072d4d;
      fVar5 = (float10)game::NormalizeAngle(param_2 * 10.0 + *(float *)(in_ECX + 0x96));
      *(float *)(in_ECX + 0x96) = (float)fVar5;
      goto LAB_10072d46;
    }
    local_48 = param_2;
  }
  else {
    if (param_1 != 2) goto LAB_10072d4d;
    if (*(int *)(in_ECX + 0x7c) != 0) {
      if (*(int *)(in_ECX + 0x7c) != 1) goto LAB_10072d4d;
      fVar5 = (float10)game::NormalizeAngle(param_2 * 10.0 + *(float *)(in_ECX + 0x9a));
      *(float *)(in_ECX + 0x9a) = (float)fVar5;
      goto LAB_10072d46;
    }
    local_44 = param_2;
  }
  game::ProjectPoint(&local_58,local_40,&local_4c);
  local_c = local_54;
  local_10 = local_58;
  local_8 = local_50;
  CObject::MoveTo(local_58,local_54,local_50,0x3f800000,0xc47a0000,0xc47a0000,0xc47a0000);
LAB_10072d4d:
  SendObjectEdit(2);
  puVar3 = local_40;
  puVar4 = (undefined4 *)(in_ECX + 0xc3);
  for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = *puVar3;
    puVar3 = puVar3 + 1;
    puVar4 = puVar4 + 1;
  }
  return;
}

/* ---- 10072d70 CObjectEdit::Move  size=26  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CObjectEdit::Move(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x78) == 1) {
    MoveObject();
    return;
  }
  if (*(int *)(in_ECX + 0x78) == 2) {
    MoveAttached();
    return;
  }
  return;
}

/* ---- 10072d90 CObjectEdit::ProcessDrag  size=195  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObjectEdit::ProcessDrag(void)

{
  int iVar1;
  char cVar2;
  int in_ECX;
  int iVar3;
  int iVar4;
  tagPOINT local_8;
  
  iVar4 = 0;
  GetCursorPos(&local_8);
  iVar1 = *(int *)(in_ECX + 0x113);
  cVar2 = '\0';
  if (iVar1 == 0) {
    cVar2 = *(char *)(in_ECX + 0xa4);
    iVar4 = *(int *)(in_ECX + 0xb7);
  }
  else if (iVar1 == 1) {
    cVar2 = *(char *)(in_ECX + 0xa5);
    iVar4 = *(int *)(in_ECX + 0xbb);
  }
  else if (iVar1 == 2) {
    cVar2 = *(char *)(in_ECX + 0xa6);
    iVar4 = *(int *)(in_ECX + 0xbf);
  }
  if (*(int *)(in_ECX + 0x7c) == 1) {
    if (iVar4 != 0) {
LAB_10072e00:
      if (cVar2 == '\0') {
        iVar3 = *(int *)(in_ECX + 0xa7);
        iVar4 = local_8.x;
      }
      else {
        iVar4 = *(int *)(in_ECX + 0xa7);
        iVar3 = local_8.x;
      }
      goto LAB_10072e26;
    }
  }
  else if (iVar4 == 0) goto LAB_10072e00;
  if (cVar2 == '\0') {
    iVar3 = *(int *)(in_ECX + 0xab);
    iVar4 = local_8.y;
  }
  else {
    iVar4 = *(int *)(in_ECX + 0xab);
    iVar3 = local_8.y;
  }
LAB_10072e26:
  if (iVar4 - iVar3 != 0) {
    Move(iVar1,(float)(iVar4 - iVar3) * 0.01);
    CenterCursor();
  }
  return;
}

/* ---- 10072e60 CObjectEdit::OnMouseMessage  size=553  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 CObjectEdit::OnMouseMessage(int param_1)

{
  int iVar1;
  int in_ECX;
  int iStack_8;
  
  if (*(int *)(in_ECX + 0x80) != 0) {
    if (param_1 == 0x201) {
      if (((*(char *)(in_ECX + 0xa3) == '\0') && (iVar1 = *(int *)(in_ECX + 0x113), iVar1 != -1)) &&
         ((iVar1 == 0 || ((iVar1 == 1 || (iVar1 == 2)))))) {
        *(undefined1 *)(in_ECX + 0xa3) = 1;
        GetCursorPos((LPPOINT)(in_ECX + 0xa7));
        GetCursorPos((LPPOINT)(in_ECX + 0xaf));
        ScreenToClient(_DAT_00c97c1c,(LPPOINT)(in_ECX + 0xaf));
        SetCapture(_DAT_00c97c1c);
        (*DAT_1012e228)(0);
        ClipCursor((RECT *)0x0);
        iVar1 = CObjectPool::GetAt(*(undefined2 *)(in_ECX + 0x88));
        if (iVar1 != 0) {
          CEntity::GetMatrix(in_ECX + 0xc3);
        }
        return 1;
      }
    }
    else if (param_1 == 0x202) {
      if (*(char *)(in_ECX + 0xa3) != '\0') {
        *(undefined1 *)(in_ECX + 0xa3) = 0;
        ReleaseCapture();
        (*DAT_1012e228)(1);
        iVar1 = *(int *)(in_ECX + 0x113);
        if (iVar1 == 0) {
          iVar1 = *(int *)(in_ECX + 8);
          iStack_8 = *(int *)(in_ECX + 0xc);
        }
        else if (iVar1 == 1) {
          iVar1 = *(int *)(in_ECX + 0x18);
          iStack_8 = *(int *)(in_ECX + 0x1c);
        }
        else if (iVar1 == 2) {
          iVar1 = *(int *)(in_ECX + 0x28);
          iStack_8 = *(int *)(in_ECX + 0x2c);
        }
        else {
          iVar1 = *(int *)(in_ECX + 0xaf);
          iStack_8 = *(int *)(in_ECX + 0xb3);
        }
        ClientToScreen(_DAT_00c97c1c,(LPPOINT)&stack0xfffffff4);
        SetCursorPos(iVar1,iStack_8);
        UpdateHover();
        return 1;
      }
      iVar1 = *(int *)(in_ECX + 0x113);
      if (iVar1 == 3) {
        SetMode(0);
        return 1;
      }
      if (iVar1 == 4) {
        SetMode(1);
        return 1;
      }
      if (iVar1 == 5) {
        SetMode(2);
        return 1;
      }
      if (iVar1 == 10) {
        Stop(1);
        return 1;
      }
    }
    else if ((param_1 == 0x200) && (*(char *)(in_ECX + 0xa3) != '\0')) {
      ProcessDrag();
      return 1;
    }
  }
  return 0;
}

/* ---- 10073090 CObjectEdit::Render  size=536  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObjectEdit::Render(void)

{
  ushort uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int in_ECX;
  float10 fVar5;
  undefined4 *puVar6;
  undefined1 *puVar7;
  undefined4 uVar8;
  undefined1 *puVar9;
  undefined1 local_88 [4];
  undefined1 local_84 [4];
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  
  *(undefined4 *)(in_ECX + 0x84) = 0;
  if (*(int *)(in_ECX + 0x80) != 0) {
    puVar9 = local_88;
    puVar7 = local_84;
    CGame::FindPlayerPed(puVar7,puVar9);
    uVar2 = CPlayerPed::GetKeys(puVar7,puVar9);
    if (*(char *)(in_ECX + 0xa3) == '\0') {
      if ((uVar2 & 8) == 0) {
        (**(code **)(*g_pD3DDevice + 0x30))(g_pD3DDevice,1);
        uVar8 = 3;
      }
      else {
        uVar8 = 0;
      }
      CGame::Unk_1009FFE0(uVar8,1);
    }
    else {
      (**(code **)(*g_pD3DDevice + 0x30))(g_pD3DDevice,0);
    }
    if (g_pNetGame != 0) {
      if (*(int *)(in_ECX + 0x78) == 1) {
        uVar1 = *(ushort *)(in_ECX + 0x88);
        iVar3 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14);
        if (((uVar1 < 0x3e9) && (*(int *)(iVar3 + 4 + (uint)uVar1 * 4) != 0)) &&
           (*(int *)(iVar3 + 0xfa4 + (uint)uVar1 * 4) != 0)) {
          CEntity::GetMatrix(&uStack_80);
          fVar5 = (float10)CEntity::GetDistanceFromLocalPlayerPed();
          iVar3 = DrawGizmoThunk(&uStack_80,(float)(fVar5 * (float10)0.125));
          if (iVar3 != 0) {
            *(undefined4 *)(in_ECX + 0x84) = 1;
          }
        }
      }
      else if (*(int *)(in_ECX + 0x78) == 2) {
        uVar8 = *(undefined4 *)(in_ECX + 0x8a);
        CGame::FindPlayerPed(uVar8);
        iVar3 = CPlayerPed::GetAttachedObject(uVar8);
        uVar8 = *(undefined4 *)(in_ECX + 0x8a);
        CGame::FindPlayerPed(uVar8);
        iVar4 = CPlayerPed::GetAttachedObjectInfo(uVar8);
        if (iVar3 != 0) {
          CEntity::GetMatrix(&uStack_80);
          fVar5 = (float10)CEntity::GetDistanceFromLocalPlayerPed();
          if (*(int *)(in_ECX + 0x7c) == 0) {
            uVar8 = *(undefined4 *)(iVar4 + 4);
            puVar6 = &uStack_40;
            CGame::FindPlayerPed(puVar6,uVar8);
            CPlayerPed::GetBoneMatrix(puVar6,uVar8);
            uStack_70 = uStack_30;
            uStack_6c = uStack_2c;
            uStack_68 = uStack_28;
            uStack_80 = uStack_40;
            uStack_7c = uStack_3c;
            uStack_78 = uStack_38;
            uStack_60 = uStack_20;
            uStack_5c = uStack_1c;
            uStack_58 = uStack_18;
          }
          iVar3 = DrawGizmoThunk(&uStack_80,(float)fVar5 * 0.125);
          if (iVar3 != 0) {
            *(undefined4 *)(in_ECX + 0x84) = 1;
          }
        }
      }
      if (*(char *)(in_ECX + 0xa3) == '\0') {
        UpdateHover();
      }
    }
  }
  return;
}

/* ---- 100732b0 fontproxy::ToWide  size=108  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::ToWide(LPCSTR param_1,LPWSTR param_2,uint param_3)

{
  char cVar1;
  LPCSTR pCVar2;
  int cchWideChar;
  uint uVar3;
  LPWSTR pWVar4;
  
  pWVar4 = param_2;
  for (uVar3 = (param_3 & 0x7fffffff) >> 1; uVar3 != 0; uVar3 = uVar3 - 1) {
    pWVar4[0] = L'\0';
    pWVar4[1] = L'\0';
    pWVar4 = pWVar4 + 2;
  }
  for (uVar3 = param_3 * 2 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
    *(undefined1 *)pWVar4 = 0;
    pWVar4 = (LPWSTR)((int)pWVar4 + 1);
  }
  pCVar2 = param_1;
  do {
    cVar1 = *pCVar2;
    pCVar2 = pCVar2 + 1;
  } while (cVar1 != '\0');
  cchWideChar = MultiByteToWideChar(0,0,param_1,(int)pCVar2 - (int)(param_1 + 1),(LPWSTR)0x0,0);
  if (cchWideChar < (int)param_3) {
    pCVar2 = param_1;
    do {
      cVar1 = *pCVar2;
      pCVar2 = pCVar2 + 1;
    } while (cVar1 != '\0');
    MultiByteToWideChar(0,0,param_1,(int)pCVar2 - (int)(param_1 + 1),param_2,cchWideChar);
  }
  return;
}

/* ---- 100733f0 fontproxy::AdvanceGlyph  size=213  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::AdvanceGlyph(void)

{
  int iVar1;
  short sVar2;
  uint uVar3;
  
  sVar2 = *(short *)(&DAT_10136bf8 + DAT_10136bf4 * 2);
  while ((sVar2 != 0 && ((((sVar2 == 0x20 || (sVar2 == 9)) || (sVar2 == 10)) || (sVar2 == 0xd))))) {
    iVar1 = DAT_10136bf4 * 2;
    DAT_10136bf4 = DAT_10136bf4 + 1;
    sVar2 = *(short *)(&DAT_10136bfa + iVar1);
  }
  uVar3 = game::ParseColorCodeW(&DAT_10136bf8 + DAT_10136bf4 * 2);
  while (uVar3 != 0xffffffff) {
    DAT_10136be0 = uVar3 | 0xff000000;
    DAT_10136bf4 = DAT_10136bf4 + 8;
    sVar2 = *(short *)(&DAT_10136bf8 + DAT_10136bf4 * 2);
    while ((sVar2 != 0 && (((sVar2 == 0x20 || (sVar2 == 9)) || ((sVar2 == 10 || (sVar2 == 0xd)))))))
    {
      iVar1 = DAT_10136bf4 * 2;
      DAT_10136bf4 = DAT_10136bf4 + 1;
      sVar2 = *(short *)(&DAT_10136bfa + iVar1);
    }
    uVar3 = game::ParseColorCodeW(&DAT_10136bf8 + DAT_10136bf4 * 2);
  }
  if (*(char *)(DAT_1014083c + DAT_10136bf4) != '\0') {
    DAT_10136bf4 = DAT_10136bf4 + 1;
  }
  return;
}

/* ---- 100734d0 fontproxy::SpriteDraw  size=29  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::SpriteDraw(void)

{
  AdvanceGlyph();
                    /* WARNING: Could not recover jumptable at 0x100734ea. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_10136bf0 + 0x24))();
  return;
}

/* ---- 100734f0 fontproxy::FontDrawTextA  size=229  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4
fontproxy::FontDrawTextA
          (int param_1,int param_2,char *param_3,undefined4 param_4,undefined4 param_5,
          undefined4 param_6,undefined4 param_7)

{
  char cVar1;
  char *pcVar2;
  undefined4 uVar3;
  char *pcVar4;
  char *pcVar5;
  
  if (param_2 == 0) {
                    /* WARNING: Could not recover jumptable at 0x100735d2. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar3 = (**(code **)(**(int **)(param_1 + 4) + 0x38))();
    return uVar3;
  }
  DAT_10136bf0 = param_2;
  DAT_10136be0 = param_7;
  DAT_10136bf4 = 0;
  pcVar2 = param_3;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  pcVar4 = param_3;
  pcVar5 = DAT_1014083c;
  if ((uint)((int)pcVar2 - (int)(param_3 + 1)) < 0x186a1) {
    do {
      cVar1 = *pcVar4;
      *pcVar5 = cVar1;
      pcVar2 = DAT_10140840;
      pcVar4 = pcVar4 + 1;
      pcVar5 = pcVar5 + 1;
    } while (cVar1 != '\0');
    do {
      cVar1 = *param_3;
      param_3 = param_3 + 1;
      *pcVar2 = cVar1;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    ToWide(DAT_1014083c,&DAT_10136bf8,20000);
    game::StripColorCodes(DAT_10140840);
    pcVar2 = DAT_10140840;
    do {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    uVar3 = (**(code **)(**(int **)(param_1 + 4) + 0x38))
                      (*(int **)(param_1 + 4),&PTR_PTR_10102bd8,DAT_10140840,
                       (int)pcVar2 - (int)(DAT_10140840 + 1),param_5,param_6,param_7);
    return uVar3;
  }
  return 0;
}

/* ---- 100735e0 fontproxy::FontQueryInterface  size=15  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::FontQueryInterface(int param_1)

{
                    /* WARNING: Could not recover jumptable at 0x100735ed. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)**(undefined4 **)(param_1 + 4))();
  return;
}

/* ---- 100735f0 fontproxy::FontAddRef  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::FontAddRef(int param_1)

{
                    /* WARNING: Could not recover jumptable at 0x100735fd. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(int **)(param_1 + 4) + 4))();
  return;
}

/* ---- 10073600 fontproxy::FontRelease  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::FontRelease(int param_1)

{
                    /* WARNING: Could not recover jumptable at 0x1007360d. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(int **)(param_1 + 4) + 8))();
  return;
}

/* ---- 10073610 fontproxy::FontGetDevice  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::FontGetDevice(int param_1)

{
                    /* WARNING: Could not recover jumptable at 0x1007361d. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(int **)(param_1 + 4) + 0xc))();
  return;
}

/* ---- 10073620 fontproxy::FontGetDescA  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::FontGetDescA(int param_1)

{
                    /* WARNING: Could not recover jumptable at 0x1007362d. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(int **)(param_1 + 4) + 0x10))();
  return;
}

/* ---- 10073630 fontproxy::FontGetDescW  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::FontGetDescW(int param_1)

{
                    /* WARNING: Could not recover jumptable at 0x1007363d. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(int **)(param_1 + 4) + 0x14))();
  return;
}

/* ---- 10073640 fontproxy::FontGetTextMetricsA  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::FontGetTextMetricsA(int param_1)

{
                    /* WARNING: Could not recover jumptable at 0x1007364d. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(int **)(param_1 + 4) + 0x18))();
  return;
}

/* ---- 10073650 fontproxy::FontGetTextMetricsW  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::FontGetTextMetricsW(int param_1)

{
                    /* WARNING: Could not recover jumptable at 0x1007365d. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(int **)(param_1 + 4) + 0x1c))();
  return;
}

/* ---- 10073660 fontproxy::FontGetDC  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::FontGetDC(int param_1)

{
                    /* WARNING: Could not recover jumptable at 0x1007366d. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(int **)(param_1 + 4) + 0x20))();
  return;
}

/* ---- 10073670 fontproxy::FontGetGlyphData  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::FontGetGlyphData(int param_1)

{
                    /* WARNING: Could not recover jumptable at 0x1007367d. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(int **)(param_1 + 4) + 0x24))();
  return;
}

/* ---- 10073680 fontproxy::FontPreloadCharacters  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::FontPreloadCharacters(int param_1)

{
                    /* WARNING: Could not recover jumptable at 0x1007368d. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(int **)(param_1 + 4) + 0x28))();
  return;
}

/* ---- 10073690 fontproxy::FontPreloadGlyphs  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::FontPreloadGlyphs(int param_1)

{
                    /* WARNING: Could not recover jumptable at 0x1007369d. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(int **)(param_1 + 4) + 0x2c))();
  return;
}

/* ---- 100736a0 fontproxy::FontPreloadTextA  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::FontPreloadTextA(int param_1)

{
                    /* WARNING: Could not recover jumptable at 0x100736ad. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(int **)(param_1 + 4) + 0x30))();
  return;
}

/* ---- 100736b0 fontproxy::FontPreloadTextW  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::FontPreloadTextW(int param_1)

{
                    /* WARNING: Could not recover jumptable at 0x100736bd. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(int **)(param_1 + 4) + 0x34))();
  return;
}

/* ---- 100736c0 fontproxy::FontDrawTextW  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::FontDrawTextW(int param_1)

{
                    /* WARNING: Could not recover jumptable at 0x100736cd. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(int **)(param_1 + 4) + 0x3c))();
  return;
}

/* ---- 100736d0 fontproxy::FontOnLostDevice  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::FontOnLostDevice(int param_1)

{
                    /* WARNING: Could not recover jumptable at 0x100736dd. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(int **)(param_1 + 4) + 0x40))();
  return;
}

/* ---- 100736e0 fontproxy::FontOnResetDevice  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::FontOnResetDevice(int param_1)

{
                    /* WARNING: Could not recover jumptable at 0x100736ed. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(int **)(param_1 + 4) + 0x44))();
  return;
}

/* ---- 100736f0 fontproxy::SpriteQueryInterface  size=13  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::SpriteQueryInterface(void)

{
  undefined4 *puStack00000004;
  
  puStack00000004 = DAT_10136bf0;
                    /* WARNING: Could not recover jumptable at 0x100736fb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)*DAT_10136bf0)();
  return;
}

/* ---- 10073700 fontproxy::SpriteAddRef  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::SpriteAddRef(void)

{
  int *piStack00000004;
  
  piStack00000004 = DAT_10136bf0;
                    /* WARNING: Could not recover jumptable at 0x1007370b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_10136bf0 + 4))();
  return;
}

/* ---- 10073710 fontproxy::SpriteRelease  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::SpriteRelease(void)

{
  int *piStack00000004;
  
  piStack00000004 = DAT_10136bf0;
                    /* WARNING: Could not recover jumptable at 0x1007371b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_10136bf0 + 8))();
  return;
}

/* ---- 10073720 fontproxy::SpriteGetDevice  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::SpriteGetDevice(void)

{
  int *piStack00000004;
  
  piStack00000004 = DAT_10136bf0;
                    /* WARNING: Could not recover jumptable at 0x1007372b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_10136bf0 + 0xc))();
  return;
}

/* ---- 10073730 fontproxy::SpriteGetTransform  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::SpriteGetTransform(void)

{
  int *piStack00000004;
  
  piStack00000004 = DAT_10136bf0;
                    /* WARNING: Could not recover jumptable at 0x1007373b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_10136bf0 + 0x10))();
  return;
}

/* ---- 10073740 fontproxy::SpriteSetTransform  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::SpriteSetTransform(void)

{
  int *piStack00000004;
  
  piStack00000004 = DAT_10136bf0;
                    /* WARNING: Could not recover jumptable at 0x1007374b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_10136bf0 + 0x14))();
  return;
}

/* ---- 10073750 fontproxy::SpriteSetWorldViewRH  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::SpriteSetWorldViewRH(void)

{
  int *piStack00000004;
  
  piStack00000004 = DAT_10136bf0;
                    /* WARNING: Could not recover jumptable at 0x1007375b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_10136bf0 + 0x18))();
  return;
}

/* ---- 10073760 fontproxy::SpriteSetWorldViewLH  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::SpriteSetWorldViewLH(void)

{
  int *piStack00000004;
  
  piStack00000004 = DAT_10136bf0;
                    /* WARNING: Could not recover jumptable at 0x1007376b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_10136bf0 + 0x1c))();
  return;
}

/* ---- 10073770 fontproxy::SpriteBegin  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::SpriteBegin(void)

{
  int *piStack00000004;
  
  piStack00000004 = DAT_10136bf0;
                    /* WARNING: Could not recover jumptable at 0x1007377b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_10136bf0 + 0x20))();
  return;
}

/* ---- 10073780 fontproxy::SpriteFlush  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::SpriteFlush(void)

{
  int *piStack00000004;
  
  piStack00000004 = DAT_10136bf0;
                    /* WARNING: Could not recover jumptable at 0x1007378b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_10136bf0 + 0x28))();
  return;
}

/* ---- 10073790 fontproxy::SpriteOnLostDevice  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::SpriteOnLostDevice(void)

{
  int *piStack00000004;
  
  piStack00000004 = DAT_10136bf0;
                    /* WARNING: Could not recover jumptable at 0x1007379b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_10136bf0 + 0x2c))();
  return;
}

/* ---- 100737a0 fontproxy::SpriteOnResetDevice  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::SpriteOnResetDevice(void)

{
  int *piStack00000004;
  
  piStack00000004 = DAT_10136bf0;
                    /* WARNING: Could not recover jumptable at 0x100737ab. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_10136bf0 + 0x30))();
  return;
}

/* ---- 100737b0 fontproxy::SpriteEnd  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void fontproxy::SpriteEnd(void)

{
  int *piStack00000004;
  
  piStack00000004 = DAT_10136bf0;
                    /* WARNING: Could not recover jumptable at 0x100737bb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_10136bf0 + 0x34))();
  return;
}

/* ---- 10073800 D3DXMATRIX::operator*  size=46  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void D3DXMATRIX::operator*(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uStack_4c;
  undefined1 auStack_40 [56];
  undefined4 *puStack_8;
  
  uStack_4c = param_2;
  MatrixMultiply(auStack_40);
  puVar2 = &uStack_4c;
  for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puStack_8 = *puVar2;
    puVar2 = puVar2 + 1;
    puStack_8 = puStack_8 + 1;
  }
  return;
}

/* ---- 10073830 CRemotePlayer::GetHealthF  size=7  callers=0  [reversed] ----
 */
/* samp-re: reversed */

float10 CRemotePlayer::GetHealthF(void)

{
  int in_ECX;
  
  return (float10)*(float *)(in_ECX + 0x1b0);
}

/* ---- 10073840 CRemotePlayer::GetArmourF  size=7  callers=0  [reversed] ----
 */
/* samp-re: reversed */

float10 CRemotePlayer::GetArmourF(void)

{
  int in_ECX;
  
  return (float10)*(float *)(in_ECX + 0x1ac);
}

/* ---- 10073850 GetCursorRay  size=412  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void GetCursorRay(void)

{
  int iVar1;
  float unaff_ESI;
  int *piVar2;
  float unaff_EDI;
  int *piVar3;
  undefined1 *puVar4;
  undefined4 *puVar5;
  float fVar6;
  float fVar7;
  undefined4 uStack_10c;
  undefined4 *puStack_108;
  undefined4 local_fc;
  float fStack_f8;
  float fStack_f4;
  float fStack_f0;
  float fStack_e8;
  float fStack_e4;
  float fStack_e0;
  undefined1 auStack_b4 [8];
  int aiStack_ac [3];
  undefined1 auStack_a0 [52];
  int aiStack_6c [14];
  float fStack_34;
  float *pfStack_30;
  float *pfStack_2c;
  
  puStack_108 = &local_fc;
  uStack_10c = 0;
  local_fc = 0;
  piVar2 = g_pD3DDevice;
  (**(code **)(*g_pD3DDevice + 0x48))(g_pD3DDevice,0);
  (**(code **)(iRam00000000 + 0x30))(0,auStack_b4);
  (**(code **)(*piVar2 + 8))(piVar2);
  GetCursorPos((LPPOINT)&puStack_108);
  ScreenToClient(_DAT_00c97c1c,(LPPOINT)&puStack_108);
  fVar6 = (float)aiStack_ac[1];
  if (aiStack_ac[1] < 0) {
    fVar6 = fVar6 + 4.2949673e+09;
  }
  fVar6 = (((float)(int)puStack_108 + (float)(int)puStack_108) / fVar6 - 1.0) / DAT_10140b00;
  fVar7 = (float)aiStack_ac[2];
  if (aiStack_ac[2] < 0) {
    fVar7 = fVar7 + 4.2949673e+09;
  }
  puVar5 = &DAT_10140b40;
  puVar4 = auStack_a0;
  fVar7 = -((((float)(int)unaff_EDI + (float)(int)unaff_EDI) / fVar7 - 1.0) / _DAT_10140b14);
  MatrixMultiply(puVar4,&DAT_10140b40,&DAT_10140ac0);
  piVar2 = aiStack_ac;
  piVar3 = aiStack_6c;
  for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
    *piVar3 = *piVar2;
    piVar2 = piVar2 + 1;
    piVar3 = piVar3 + 1;
  }
  MatrixInverse(&uStack_10c,0,aiStack_6c);
  *pfStack_2c = fVar6 * (float)puVar4 + (float)puStack_108 * (float)puVar5 + fStack_f8;
  pfStack_2c[1] = fVar7 * (float)puVar4 + unaff_EDI * (float)puVar5 + fStack_f4;
  pfStack_2c[2] = (float)puVar4 * 0.0 + unaff_ESI * (float)puVar5 + fStack_f0;
  pfStack_30[1] = fStack_e4;
  *pfStack_30 = fStack_e8;
  pfStack_30[2] = fStack_e0;
  *pfStack_2c = fStack_34 * *pfStack_2c + fStack_e8;
  pfStack_2c[1] = fStack_34 * pfStack_2c[1] + pfStack_30[1];
  pfStack_2c[2] = fStack_34 * pfStack_2c[2] + pfStack_30[2];
  return;
}

/* ---- 100739f0 d3dutil::SaveRenderTarget  size=302  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 d3dutil::SaveRenderTarget(int *param_1)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  int *piStack_6c;
  undefined4 uStack_68;
  undefined1 *puStack_64;
  undefined4 uStack_60;
  int *piStack_5c;
  LONG *pLStack_58;
  int *piStack_54;
  int local_40 [2];
  tagPOINT local_38;
  tagRECT local_30;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  
  local_40[0] = 0;
  local_40[1] = 0;
  local_38.x = 0;
  local_38.y = 0;
  piStack_54 = (int *)0x10073a19;
  ClientToScreen(_DAT_00c97c1c,&local_38);
  piStack_54 = (int *)0x10073a2a;
  GetClientRect(_DAT_00c97c1c,&local_30);
  local_30.left = local_30.left + local_38.x;
  local_30.right = local_30.right + local_38.x;
  local_30.top = local_30.top + local_38.y;
  piStack_5c = local_40;
  local_30.bottom = local_30.bottom + local_38.y;
  piStack_54 = param_1;
  pLStack_58 = (LONG *)0x10073a6d;
  iVar2 = (**(code **)(*param_1 + 0x98))();
  if (iVar2 < 0) {
    return 1;
  }
  pLStack_58 = &local_30.top;
  uStack_60 = 0x10073a8b;
  iVar2 = (**(code **)(*piStack_5c + 0x30))();
  if (iVar2 < 0) {
    return 2;
  }
  uStack_60 = 0;
  puStack_64 = &stack0xffffffb0;
  uStack_68 = 2;
  piStack_6c = (int *)local_38.y;
  piVar3 = param_1;
  iVar2 = (**(code **)(*param_1 + 0x90))(param_1,uStack_1c,uStack_18);
  piVar1 = piStack_6c;
  if (iVar2 < 0) {
    return 3;
  }
  iVar2 = (**(code **)(*param_1 + 0x80))(param_1,uStack_18);
  if (iVar2 < 0) {
    return 4;
  }
  SaveSurfaceToFile(local_38.y,3,piVar3,0,&piStack_6c);
  (**(code **)(*piVar1 + 8))(piVar1);
  (**(code **)(*piVar1 + 8))(piVar1);
  return 0;
}

/* ---- 10073b20 tags::DrawHealthBars  size=599  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void tags::DrawHealthBars(void)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  float10 fVar7;
  float10 fVar8;
  undefined *puVar9;
  
  if ((g_pNetGame != 0) && (*(char *)(*(int *)(g_pNetGame + 0x3d5) + 0x38) != '\0')) {
    piVar1 = *(int **)(*(int *)(g_pNetGame + 0x3de) + 8);
    puVar9 = &DAT_10140a48;
    CGame::FindPlayerPed(&DAT_10140a48);
    CEntity::GetMatrix(puVar9);
    CPlayerTags::BeginHealthBar();
    iVar2 = *piVar1;
    uVar6 = 0;
    if (-1 < iVar2) {
      do {
        if (((((ushort)uVar6 < 0x3ec) && (piVar1[(uVar6 & 0xffff) + 0x3ed] == 1)) &&
            ((int *)piVar1[(uVar6 & 0xffff) + 1] != (int *)0x0)) &&
           (((piVar3 = *(int **)piVar1[(uVar6 & 0xffff) + 1], piVar3 != (int *)0x0 && (*piVar3 != 0)
             ) && ((*(char *)((int)piVar3 + 0x10a) != '\0' &&
                   ((piVar3[4] != 0 &&
                    (fVar7 = (float10)CEntity::GetDistanceFromLocalPlayerPed(),
                    fVar8 = (float10)*(float *)(*(int *)(g_pNetGame + 0x3d5) + 0x27),
                    fVar7 < fVar8 != (fVar7 == fVar8))))))))) {
          if ((*(char *)((int)piVar3 + 0x10a) == '\x13') &&
             ((piVar3[1] != 0 && (iVar4 = CVehicle::Unk_100B7570(), iVar4 != 0)))) {
            CEntity::GetMatrix(&DAT_10140848);
            DAT_10140a8c = DAT_10140878;
            DAT_10140a90 = DAT_1014087c;
            DAT_10140a94 = DAT_10140880;
          }
          else {
            iVar4 = CEntity::Unk_1009ECC0();
            if (iVar4 == 0) goto LAB_10073d5e;
            DAT_10140a8c = 0.0;
            DAT_10140a90 = 0.0;
            DAT_10140a94 = 0.0;
            CPlayerPed::GetBonePosition(8,&DAT_10140a8c);
          }
          _DAT_10140ab4 = DAT_10140a8c;
          _DAT_10140ab8 = DAT_10140a90;
          _DAT_10140abc = DAT_10140a94;
          iVar4 = game::GetLocalCameraAim();
          iVar5 = 0;
          if (*(char *)(*(int *)(g_pNetGame + 0x3d5) + 0x2f) != '\0') {
            iVar5 = game::ScriptCommand(&DAT_100ea724,(double)_DAT_10140ab4,(double)_DAT_10140ab8,
                                        (double)_DAT_10140abc,(double)*(float *)(iVar4 + 0xc),
                                        (double)*(float *)(iVar4 + 0x10),
                                        (double)*(float *)(iVar4 + 0x14),1,0,0,1,0);
          }
          if (((*(char *)(*(int *)(g_pNetGame + 0x3d5) + 0x2f) == '\0') || (iVar5 != 0)) &&
             (piVar3[0x43] == 0)) {
            iVar4 = piVar3[0x6c];
            iVar5 = piVar3[0x6b];
            fVar8 = (float10)CEntity::GetDistanceFromLocalPlayerPed();
            CPlayerTags::DrawHealthBar(&DAT_10140ab4,iVar4,iVar5,(float)fVar8);
          }
        }
LAB_10073d5e:
        uVar6 = uVar6 + 1;
      } while ((int)uVar6 <= iVar2);
    }
    CPlayerTags::EndHealthBar();
  }
  return;
}

/* ---- 10073d80 tags::UpdateMenuMouse  size=77  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void tags::UpdateMenuMouse(void)

{
  int iVar1;
  
  if (g_pGame != 0) {
    iVar1 = CGame::Unk_100A0210();
    if ((iVar1 != 0) && (DAT_10140aa0 == '\0')) {
      DAT_10140aa0 = 1;
      CGame::ReleaseMouse();
      return;
    }
    iVar1 = CGame::Unk_100A0210();
    if ((iVar1 == 0) && (DAT_10140aa0 != '\0')) {
      DAT_10140aa0 = 0;
      CGame::ReleaseMouse();
      return;
    }
  }
  return;
}

/* ---- 10073dd0 d3dproxy::QueryInterface  size=13  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::QueryInterface(void)

{
  undefined4 *puStack00000004;
  
  puStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073ddb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)*g_pD3DDevice)();
  return;
}

/* ---- 10073de0 d3dproxy::AddRef  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::AddRef(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073deb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 4))();
  return;
}

/* ---- 10073df0 d3dproxy::Release  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::Release(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073dfb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 8))();
  return;
}

/* ---- 10073e00 d3dproxy::TestCooperativeLevel  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::TestCooperativeLevel(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073e0b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0xc))();
  return;
}

/* ---- 10073e10 d3dproxy::GetAvailableTextureMem  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetAvailableTextureMem(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073e1b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x10))();
  return;
}

/* ---- 10073e20 d3dproxy::EvictManagedResources  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::EvictManagedResources(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073e2b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x14))();
  return;
}

/* ---- 10073e30 d3dproxy::GetDirect3D  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetDirect3D(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073e3b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x18))();
  return;
}

/* ---- 10073e40 d3dproxy::GetDeviceCaps  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetDeviceCaps(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073e4b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x1c))();
  return;
}

/* ---- 10073e50 d3dproxy::GetDisplayMode  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetDisplayMode(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073e5b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x20))();
  return;
}

/* ---- 10073e60 d3dproxy::GetCreationParameters  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetCreationParameters(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073e6b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x24))();
  return;
}

/* ---- 10073e70 d3dproxy::SetCursorProperties  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetCursorProperties(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073e7b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x28))();
  return;
}

/* ---- 10073e80 d3dproxy::SetCursorPosition  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetCursorPosition(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073e8b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x2c))();
  return;
}

/* ---- 10073e90 d3dproxy::ShowCursor  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::ShowCursor(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073e9b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x30))();
  return;
}

/* ---- 10073ea0 d3dproxy::CreateAdditionalSwapChain  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::CreateAdditionalSwapChain(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073eab. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x34))();
  return;
}

/* ---- 10073eb0 d3dproxy::GetSwapChain  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetSwapChain(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073ebb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x38))();
  return;
}

/* ---- 10073ec0 d3dproxy::GetNumberOfSwapChains  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetNumberOfSwapChains(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073ecb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x3c))();
  return;
}

/* ---- 10073ed0 d3dproxy::Reset  size=39  callers=0  [reversed] ----
 */
/* samp-re: reversed */

int d3dproxy::Reset(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  
  OnDeviceLost();
  iVar1 = (**(code **)(*g_pD3DDevice + 0x40))(g_pD3DDevice,param_2);
  if (-1 < iVar1) {
    OnDeviceReset();
  }
  return iVar1;
}

/* ---- 10073f00 d3dproxy::GetBackBuffer  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetBackBuffer(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073f0b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x48))();
  return;
}

/* ---- 10073f10 d3dproxy::GetRasterStatus  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetRasterStatus(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073f1b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x4c))();
  return;
}

/* ---- 10073f20 d3dproxy::SetDialogBoxMode  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetDialogBoxMode(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073f2b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x50))();
  return;
}

/* ---- 10073f30 d3dproxy::SetGammaRamp  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetGammaRamp(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073f3b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x54))();
  return;
}

/* ---- 10073f40 d3dproxy::GetGammaRamp  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetGammaRamp(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073f4b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x58))();
  return;
}

/* ---- 10073f50 d3dproxy::CreateTexture  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::CreateTexture(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073f5b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x5c))();
  return;
}

/* ---- 10073f60 d3dproxy::CreateVolumeTexture  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::CreateVolumeTexture(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073f6b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x60))();
  return;
}

/* ---- 10073f70 d3dproxy::CreateCubeTexture  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::CreateCubeTexture(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073f7b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 100))();
  return;
}

/* ---- 10073f80 d3dproxy::CreateVertexBuffer  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::CreateVertexBuffer(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073f8b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x68))();
  return;
}

/* ---- 10073f90 d3dproxy::CreateIndexBuffer  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::CreateIndexBuffer(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073f9b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x6c))();
  return;
}

/* ---- 10073fa0 d3dproxy::CreateRenderTarget  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::CreateRenderTarget(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073fab. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x70))();
  return;
}

/* ---- 10073fb0 d3dproxy::CreateDepthStencilSurface  size=22  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::CreateDepthStencilSurface(void)

{
  int *piStack00000004;
  undefined4 uStack00000014;
  
  uStack00000014 = 0;
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073fc3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x74))();
  return;
}

/* ---- 10073fd0 d3dproxy::UpdateSurface  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::UpdateSurface(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073fdb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x78))();
  return;
}

/* ---- 10073fe0 d3dproxy::UpdateTexture  size=14  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::UpdateTexture(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073feb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x7c))();
  return;
}

/* ---- 10073ff0 d3dproxy::GetRenderTargetData  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetRenderTargetData(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10073ffb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x80))();
  return;
}

/* ---- 10074010 d3dproxy::GetFrontBufferData  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetFrontBufferData(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007401b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x84))();
  return;
}

/* ---- 10074030 d3dproxy::StretchRect  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::StretchRect(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007403b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x88))();
  return;
}

/* ---- 10074050 d3dproxy::ColorFill  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::ColorFill(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007405b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x8c))();
  return;
}

/* ---- 10074070 d3dproxy::CreateOffscreenPlainSurface  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::CreateOffscreenPlainSurface(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007407b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x90))();
  return;
}

/* ---- 10074090 d3dproxy::SetRenderTarget  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetRenderTarget(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007409b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x94))();
  return;
}

/* ---- 100740b0 d3dproxy::GetRenderTarget  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetRenderTarget(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100740bb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x98))();
  return;
}

/* ---- 100740d0 d3dproxy::SetDepthStencilSurface  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetDepthStencilSurface(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100740db. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x9c))();
  return;
}

/* ---- 100740f0 d3dproxy::GetDepthStencilSurface  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetDepthStencilSurface(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100740fb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0xa0))();
  return;
}

/* ---- 10074110 d3dproxy::BeginScene  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::BeginScene(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007411b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0xa4))();
  return;
}

/* ---- 10074130 d3dproxy::EndScene  size=33  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 d3dproxy::EndScene(void)

{
  undefined4 uVar1;
  
  game::CheckPoolIntegrity();
  uVar1 = (**(code **)(*g_pD3DDevice + 0xa8))(g_pD3DDevice);
  game::CheckPoolIntegrity();
  return uVar1;
}

/* ---- 10074160 d3dproxy::Clear  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::Clear(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007416b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0xac))();
  return;
}

/* ---- 10074180 d3dproxy::SetTransform  size=78  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetTransform(undefined4 param_1,int param_2,undefined4 *param_3)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  if (param_2 == 2) {
    puVar3 = &DAT_10140ac0;
  }
  else if (param_2 == 3) {
    puVar3 = &DAT_10140b00;
  }
  else {
    if (param_2 != 0x100) goto LAB_100741b8;
    puVar3 = &DAT_10140b40;
  }
  puVar2 = param_3;
  for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
LAB_100741b8:
  (**(code **)(*g_pD3DDevice + 0xb0))(g_pD3DDevice,param_2,param_3);
  return;
}

/* ---- 100741d0 d3dproxy::GetTransform  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetTransform(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100741db. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0xb4))();
  return;
}

/* ---- 100741f0 d3dproxy::MultiplyTransform  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::MultiplyTransform(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100741fb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0xb8))();
  return;
}

/* ---- 10074210 d3dproxy::SetViewport  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetViewport(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007421b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0xbc))();
  return;
}

/* ---- 10074230 d3dproxy::GetViewport  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetViewport(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007423b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0xc0))();
  return;
}

/* ---- 10074250 d3dproxy::SetMaterial  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetMaterial(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007425b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0xc4))();
  return;
}

/* ---- 10074270 d3dproxy::GetMaterial  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetMaterial(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007427b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 200))();
  return;
}

/* ---- 10074290 d3dproxy::SetLight  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetLight(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007429b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0xcc))();
  return;
}

/* ---- 100742b0 d3dproxy::GetLight  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetLight(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100742bb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0xd0))();
  return;
}

/* ---- 100742d0 d3dproxy::LightEnable  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::LightEnable(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100742db. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0xd4))();
  return;
}

/* ---- 100742f0 d3dproxy::GetLightEnable  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetLightEnable(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100742fb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0xd8))();
  return;
}

/* ---- 10074310 d3dproxy::SetClipPlane  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetClipPlane(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007431b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0xdc))();
  return;
}

/* ---- 10074330 d3dproxy::GetClipPlane  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetClipPlane(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007433b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0xe0))();
  return;
}

/* ---- 10074350 d3dproxy::SetRenderState  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetRenderState(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007435b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0xe4))();
  return;
}

/* ---- 10074370 d3dproxy::GetRenderState  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetRenderState(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007437b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0xe8))();
  return;
}

/* ---- 10074390 d3dproxy::CreateStateBlock  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::CreateStateBlock(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007439b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0xec))();
  return;
}

/* ---- 100743b0 d3dproxy::BeginStateBlock  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::BeginStateBlock(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100743bb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0xf0))();
  return;
}

/* ---- 100743d0 d3dproxy::EndStateBlock  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::EndStateBlock(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100743db. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0xf4))();
  return;
}

/* ---- 100743f0 d3dproxy::SetClipStatus  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetClipStatus(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100743fb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0xf8))();
  return;
}

/* ---- 10074410 d3dproxy::GetClipStatus  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetClipStatus(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007441b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0xfc))();
  return;
}

/* ---- 10074430 d3dproxy::GetTexture  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetTexture(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007443b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x100))();
  return;
}

/* ---- 10074450 d3dproxy::SetTexture  size=310  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void d3dproxy::SetTexture(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  if ((DAT_101a2348 != 0) && (DAT_101a234c != 0)) {
    _DAT_10140ab0 = 0;
    do {
      if ((*(int *)(DAT_101a234c + 0x110b + _DAT_10140ab0 * 4) == param_3) &&
         (*(int *)(DAT_101a234c + 0x114b + _DAT_10140ab0 * 4) != 0)) {
        (**(code **)(*g_pD3DDevice + 0x104))
                  (g_pD3DDevice,param_2,*(undefined4 *)(DAT_101a234c + 0x114b + _DAT_10140ab0 * 4));
        return;
      }
      _DAT_10140ab0 = _DAT_10140ab0 + 1;
    } while (_DAT_10140ab0 != 0x10);
  }
  iVar1 = game::GetRenderedMaterialTexture();
  if ((((iVar1 != 0) && (iVar1 == param_3)) && (g_pNetGame != 0)) &&
     (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc) != 0)) {
    uVar2 = CVehiclePool::FindIDFromGtaPtr(DAT_10151428);
    iVar1 = CVehiclePool::GetAt(uVar2);
    if ((iVar1 != 0) && (*(int *)(iVar1 + 0x8f) != 0)) {
      game::RwRenderStateSet(9,2);
                    /* WARNING: Could not recover jumptable at 0x1007450e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(*g_pD3DDevice + 0x104))();
      return;
    }
    if (*(int *)(g_1026E8E8 + 0x20) != 0) {
      game::RwRenderStateSet(9,2);
                    /* WARNING: Could not recover jumptable at 0x10074567. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(*g_pD3DDevice + 0x104))();
      return;
    }
  }
  (**(code **)(*g_pD3DDevice + 0x104))(g_pD3DDevice,param_2,param_3);
  return;
}

/* ---- 10074590 d3dproxy::GetTextureStageState  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetTextureStageState(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007459b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x108))();
  return;
}

/* ---- 100745b0 d3dproxy::SetTextureStageState  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetTextureStageState(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100745bb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x10c))();
  return;
}

/* ---- 100745d0 d3dproxy::GetSamplerState  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetSamplerState(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100745db. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x110))();
  return;
}

/* ---- 100745f0 d3dproxy::SetSamplerState  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetSamplerState(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100745fb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x114))();
  return;
}

/* ---- 10074610 d3dproxy::ValidateDevice  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::ValidateDevice(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007461b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x118))();
  return;
}

/* ---- 10074630 d3dproxy::SetPaletteEntries  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetPaletteEntries(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007463b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x11c))();
  return;
}

/* ---- 10074650 d3dproxy::GetPaletteEntries  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetPaletteEntries(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007465b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x120))();
  return;
}

/* ---- 10074670 d3dproxy::SetCurrentTexturePalette  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetCurrentTexturePalette(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007467b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x124))();
  return;
}

/* ---- 10074690 d3dproxy::GetCurrentTexturePalette  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetCurrentTexturePalette(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007469b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x128))();
  return;
}

/* ---- 100746b0 d3dproxy::SetScissorRect  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetScissorRect(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100746bb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 300))();
  return;
}

/* ---- 100746d0 d3dproxy::GetScissorRect  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetScissorRect(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100746db. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x130))();
  return;
}

/* ---- 100746f0 d3dproxy::SetSoftwareVertexProcessing  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetSoftwareVertexProcessing(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100746fb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x134))();
  return;
}

/* ---- 10074710 d3dproxy::GetSoftwareVertexProcessing  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetSoftwareVertexProcessing(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007471b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x138))();
  return;
}

/* ---- 10074730 d3dproxy::SetNPatchMode  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetNPatchMode(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007473b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x13c))();
  return;
}

/* ---- 10074750 d3dproxy::GetNPatchMode  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetNPatchMode(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007475b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x140))();
  return;
}

/* ---- 10074770 d3dproxy::DrawPrimitive  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::DrawPrimitive(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007477b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x144))();
  return;
}

/* ---- 10074790 d3dproxy::DrawIndexedPrimitive  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::DrawIndexedPrimitive(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007479b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x148))();
  return;
}

/* ---- 100747b0 d3dproxy::DrawPrimitiveUP  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::DrawPrimitiveUP(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100747bb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x14c))();
  return;
}

/* ---- 100747d0 d3dproxy::DrawIndexedPrimitiveUP  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::DrawIndexedPrimitiveUP(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100747db. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x150))();
  return;
}

/* ---- 100747f0 d3dproxy::ProcessVertices  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::ProcessVertices(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100747fb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x154))();
  return;
}

/* ---- 10074810 d3dproxy::CreateVertexDeclaration  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::CreateVertexDeclaration(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007481b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x158))();
  return;
}

/* ---- 10074830 d3dproxy::SetVertexDeclaration  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetVertexDeclaration(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007483b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x15c))();
  return;
}

/* ---- 10074850 d3dproxy::GetVertexDeclaration  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetVertexDeclaration(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007485b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x160))();
  return;
}

/* ---- 10074870 d3dproxy::SetFVF  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetFVF(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007487b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x164))();
  return;
}

/* ---- 10074890 d3dproxy::GetFVF  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetFVF(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007489b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x168))();
  return;
}

/* ---- 100748b0 d3dproxy::CreateVertexShader  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::CreateVertexShader(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100748bb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x16c))();
  return;
}

/* ---- 100748d0 d3dproxy::SetVertexShader  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetVertexShader(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100748db. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x170))();
  return;
}

/* ---- 100748f0 d3dproxy::GetVertexShader  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetVertexShader(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100748fb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x174))();
  return;
}

/* ---- 10074910 d3dproxy::SetVertexShaderConstantF  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetVertexShaderConstantF(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007491b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x178))();
  return;
}

/* ---- 10074930 d3dproxy::GetVertexShaderConstantF  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetVertexShaderConstantF(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007493b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x17c))();
  return;
}

/* ---- 10074950 d3dproxy::SetVertexShaderConstantI  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetVertexShaderConstantI(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007495b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x180))();
  return;
}

/* ---- 10074970 d3dproxy::GetVertexShaderConstantI  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetVertexShaderConstantI(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007497b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x184))();
  return;
}

/* ---- 10074990 d3dproxy::SetVertexShaderConstantB  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetVertexShaderConstantB(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x1007499b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x188))();
  return;
}

/* ---- 100749b0 d3dproxy::GetVertexShaderConstantB  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetVertexShaderConstantB(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100749bb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x18c))();
  return;
}

/* ---- 100749d0 d3dproxy::SetStreamSource  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetStreamSource(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100749db. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 400))();
  return;
}

/* ---- 100749f0 d3dproxy::GetStreamSource  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetStreamSource(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x100749fb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x194))();
  return;
}

/* ---- 10074a10 d3dproxy::SetStreamSourceFreq  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetStreamSourceFreq(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10074a1b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x198))();
  return;
}

/* ---- 10074a30 d3dproxy::GetStreamSourceFreq  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetStreamSourceFreq(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10074a3b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x19c))();
  return;
}

/* ---- 10074a50 d3dproxy::SetIndices  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetIndices(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10074a5b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x1a0))();
  return;
}

/* ---- 10074a70 d3dproxy::GetIndices  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetIndices(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10074a7b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x1a4))();
  return;
}

/* ---- 10074a90 d3dproxy::CreatePixelShader  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::CreatePixelShader(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10074a9b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x1a8))();
  return;
}

/* ---- 10074ab0 d3dproxy::SetPixelShader  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetPixelShader(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10074abb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x1ac))();
  return;
}

/* ---- 10074ad0 d3dproxy::GetPixelShader  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetPixelShader(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10074adb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x1b0))();
  return;
}

/* ---- 10074af0 d3dproxy::SetPixelShaderConstantF  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetPixelShaderConstantF(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10074afb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x1b4))();
  return;
}

/* ---- 10074b10 d3dproxy::GetPixelShaderConstantF  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetPixelShaderConstantF(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10074b1b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x1b8))();
  return;
}

/* ---- 10074b30 d3dproxy::SetPixelShaderConstantI  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetPixelShaderConstantI(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10074b3b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x1bc))();
  return;
}

/* ---- 10074b50 d3dproxy::GetPixelShaderConstantI  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetPixelShaderConstantI(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10074b5b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x1c0))();
  return;
}

/* ---- 10074b70 d3dproxy::SetPixelShaderConstantB  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::SetPixelShaderConstantB(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10074b7b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x1c4))();
  return;
}

/* ---- 10074b90 d3dproxy::GetPixelShaderConstantB  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::GetPixelShaderConstantB(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10074b9b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x1c8))();
  return;
}

/* ---- 10074bb0 d3dproxy::DrawRectPatch  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::DrawRectPatch(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10074bbb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x1cc))();
  return;
}

/* ---- 10074bd0 d3dproxy::DrawTriPatch  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::DrawTriPatch(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10074bdb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x1d0))();
  return;
}

/* ---- 10074bf0 d3dproxy::DeletePatch  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::DeletePatch(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10074bfb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x1d4))();
  return;
}

/* ---- 10074c10 d3dproxy::CreateQuery  size=17  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::CreateQuery(void)

{
  int *piStack00000004;
  
  piStack00000004 = g_pD3DDevice;
                    /* WARNING: Could not recover jumptable at 0x10074c1b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*g_pD3DDevice + 0x1d8))();
  return;
}

