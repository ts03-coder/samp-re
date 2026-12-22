/*
 * Module: gui/DeathWindow (own)
 * Range: 0x10069400-0x1006A500
 * Notes: "GTAWEAPON3", ctor 0x10069EE0
 * Functions: 23
 */

/* ---- 10069440 CDeathWindow::CreateAuxFonts  size=105  callers=1  [reversed] ----
 * strings: 'SAMPAUX3'; 'SAMPAUX3'
 */
/* samp-re: reversed */

void CDeathWindow::CreateAuxFonts(void)

{
  int in_ECX;
  
  D3DXCreateFontA(*(undefined4 *)(in_ECX + 0x147),0x14,0,400,1,0,2,0,0,0,"SAMPAUX3",in_ECX + 0x14f);
  D3DXCreateFontA(*(undefined4 *)(in_ECX + 0x147),0x16,0,400,1,0,2,0,0,0,"SAMPAUX3",in_ECX + 0x153);
  *(undefined4 *)(in_ECX + 0x14b) = 1;
  return;
}

/* ---- 100694b0 CDeathWindow::PushBack  size=18  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDeathWindow::PushBack(void)

{
  int in_ECX;
  int iVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  
  puVar2 = (undefined1 *)(in_ECX + 0x3f);
  puVar3 = (undefined1 *)(in_ECX + 4);
  for (iVar1 = 0xec; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  return;
}

/* ---- 100694d0 CDeathWindow::DrawOutlinedText  size=248  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDeathWindow::DrawOutlinedText(undefined4 param_1,undefined4 param_2,int param_3)

{
  int in_ECX;
  uint uVar1;
  uint in_stack_0000001c;
  uint auStack_68 [2];
  int *piStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  uint *puStack_50;
  uint auStack_4c [2];
  int *piStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  uint *puStack_34;
  uint uStack_30;
  int iStack_2c;
  int *piStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  uint uStack_14;
  int iStack_10;
  
  iStack_10 = -0x1000000;
  param_3 = param_3 + -1;
  uVar1 = in_stack_0000001c | 0x100;
  puStack_18 = (undefined1 *)&param_2;
  uStack_24 = *(undefined4 *)(in_ECX + 0x143);
  piStack_28 = *(int **)(in_ECX + 0x137);
  uStack_1c = 0xffffffff;
  uStack_20 = param_1;
  iStack_2c = 0x1006950d;
  uStack_14 = uVar1;
  (**(code **)(*piStack_28 + 0x38))();
  iStack_2c = -0x1000000;
  puStack_34 = &uStack_14;
  uStack_40 = *(undefined4 *)(in_ECX + 0x143);
  uStack_38 = 0xffffffff;
  iStack_10 = iStack_10 + 2;
  uStack_3c = param_1;
  piStack_44 = *(int **)(in_ECX + 0x137);
  auStack_4c[1] = 0x10069539;
  uStack_30 = uVar1;
  (**(code **)(*piStack_44 + 0x38))();
  auStack_4c[1] = 0xff000000;
  puStack_50 = &uStack_30;
  uStack_5c = *(undefined4 *)(in_ECX + 0x143);
  iStack_2c = iStack_2c + -1;
  uStack_54 = 0xffffffff;
  uStack_30 = uStack_30 - 1;
  uStack_58 = param_1;
  piStack_60 = *(int **)(in_ECX + 0x137);
  auStack_68[1] = 0x1006956c;
  auStack_4c[0] = uVar1;
  (**(code **)(*piStack_60 + 0x38))();
  auStack_68[1] = 0xff000000;
  auStack_4c[0] = auStack_4c[0] + 2;
  auStack_68[0] = uVar1;
  (**(code **)(**(int **)(in_ECX + 0x137) + 0x38))
            (*(int **)(in_ECX + 0x137),*(undefined4 *)(in_ECX + 0x143),param_1,0xffffffff,auStack_4c
            );
  auStack_68[0] = auStack_68[0] - 1;
  (**(code **)(**(int **)(in_ECX + 0x137) + 0x38))
            (*(int **)(in_ECX + 0x137),*(undefined4 *)(in_ECX + 0x143),param_1,0xffffffff,auStack_68
             ,uVar1,uStack_58);
  return;
}

/* ---- 100695d0 CDeathWindow::DrawWeaponIcon  size=141  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDeathWindow::DrawWeaponIcon(undefined4 param_1,undefined4 param_2,int param_3)

{
  int in_ECX;
  undefined *puVar1;
  undefined4 uStack_30;
  undefined4 *puStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  int *piStack_20;
  undefined4 uStack_1c;
  undefined *puStack_18;
  undefined4 uStack_14;
  undefined1 *puStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  
  uStack_8 = 0xff000000;
  uStack_c = 0x100;
  puStack_10 = (undefined1 *)&param_2;
  uStack_1c = *(undefined4 *)(in_ECX + 0x143);
  uStack_14 = 0xffffffff;
  param_3 = param_3 + -5;
  puStack_18 = &DAT_100e62c4;
  piStack_20 = *(int **)(in_ECX + 0x13f);
  uStack_24 = 0x10069607;
  (**(code **)(*piStack_20 + 0x38))();
  uStack_24 = 0xff000000;
  uStack_28 = 0x500;
  puStack_2c = &uStack_14;
  uStack_30 = 0xffffffff;
  puVar1 = &DAT_100e62c4;
  (**(code **)(**(int **)(in_ECX + 0x13f) + 0x38))
            (*(int **)(in_ECX + 0x13f),*(undefined4 *)(in_ECX + 0x143),&DAT_100e62c4);
  (**(code **)(**(int **)(in_ECX + 0x13b) + 0x38))
            (*(int **)(in_ECX + 0x13b),*(undefined4 *)(in_ECX + 0x143),puVar1,0xffffffff,&uStack_30,
             0x105,piStack_20);
  return;
}

/* ---- 10069660 CDeathWindow::GetIconSize  size=114  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDeathWindow::GetIconSize(int *param_1)

{
  int iVar1;
  int in_ECX;
  int iVar2;
  int local_10;
  int local_c;
  int local_8;
  int local_4;
  
  local_c = 0;
  local_4 = 100;
  local_10 = 0;
  local_8 = 100;
  iVar1 = 100;
  iVar2 = 100;
  if (*(int *)(in_ECX + 0x13f) != 0) {
    (**(code **)(**(int **)(in_ECX + 0x13f) + 0x38))
              (*(int **)(in_ECX + 0x13f),0,&DAT_100e62c4,0xffffffff,&local_10,0x504,0xff000000);
    iVar1 = local_8;
    iVar2 = local_4;
  }
  *param_1 = iVar1 - local_10;
  param_1[1] = iVar2 - local_c;
  return;
}

/* ---- 100696e0 CDeathWindow::GetWeaponIcon  size=374  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined2 * CDeathWindow::GetWeaponIcon(undefined1 param_1)

{
  switch(param_1) {
  case 0:
    return (undefined2 *)&DAT_100e5edc;
  case 1:
    return (undefined2 *)&DAT_100e6430;
  case 2:
    return (undefined2 *)&DAT_100ea2c8;
  case 3:
    return (undefined2 *)&DAT_100e5ecc;
  case 4:
    return (undefined2 *)&DAT_100e62f8;
  case 5:
    return (undefined2 *)&DAT_100e5eb8;
  case 6:
    return (undefined2 *)&DAT_100e5ed8;
  case 7:
    return (undefined2 *)&DAT_100e5f00;
  case 8:
    return (undefined2 *)&DAT_100e6300;
  case 9:
    return (undefined2 *)&DAT_100ea2c4;
  case 10:
  case 0xb:
  case 0xc:
  case 0xd:
    return (undefined2 *)&DAT_100e62e0;
  case 0xe:
    return (undefined2 *)&DAT_100e5efc;
  case 0xf:
    return (undefined2 *)&DAT_100e62fc;
  case 0x10:
    return (undefined2 *)&DAT_100e627c;
  case 0x11:
    return (undefined2 *)&DAT_100e62e4;
  default:
    return (undefined2 *)&DAT_100e63b4;
  case 0x16:
    return (undefined2 *)&DAT_100ea2c0;
  case 0x17:
    return (undefined2 *)&DAT_100ea290;
  case 0x18:
    return (undefined2 *)&DAT_100ea2bc;
  case 0x19:
    return (undefined2 *)&DAT_100e5ef0;
  case 0x1a:
    return (undefined2 *)&DAT_100e6248;
  case 0x1b:
    return (undefined2 *)&DAT_100e62e8;
  case 0x1c:
    return (undefined2 *)&DAT_100e62bc;
  case 0x1d:
    return (undefined2 *)&DAT_100e6350;
  case 0x1e:
    return (undefined2 *)&DAT_100e62c0;
  case 0x1f:
    return (undefined2 *)&DAT_100e58e0;
  case 0x20:
    return (undefined2 *)&DAT_100e6274;
  case 0x21:
    return (undefined2 *)&DAT_100e632c;
  case 0x22:
    return (undefined2 *)&DAT_100e6278;
  case 0x23:
    return (undefined2 *)&DAT_100e5810;
  case 0x24:
    return (undefined2 *)&DAT_100e62f0;
  case 0x25:
    return (undefined2 *)&DAT_100e6324;
  case 0x26:
    return (undefined2 *)&DAT_100e62c8;
  case 0x27:
    return (undefined2 *)&DAT_100e5f1c;
  case 0x28:
    return (undefined2 *)&DAT_100e5ef4;
  case 0x29:
    return &DAT_100e5624;
  case 0x2a:
    return (undefined2 *)&DAT_100e6334;
  case 0x2e:
    return &DAT_100e5ef8;
  case 0x31:
    return (undefined2 *)&DAT_100e63ac;
  case 0x32:
    return (undefined2 *)&DAT_100e626c;
  case 0x33:
    return (undefined2 *)&DAT_100e6270;
  case 0x36:
    return (undefined2 *)&DAT_100e63b0;
  case 200:
  case 0xc9:
    return (undefined2 *)&DAT_100e63a4;
  }
}

/* ---- 100699e0 CDeathWindow::ResetFonts  size=390  callers=2  [reversed] ----
 * strings: 'LONGESTNICKNICK_NICKNICK'; 'GTAWEAPON3'; 'GTAWEAPON3'
 */
/* samp-re: reversed */

void CDeathWindow::ResetFonts(void)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  int in_ECX;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  int *piVar12;
  undefined1 auStack_20 [8];
  undefined1 auStack_18 [8];
  int local_10 [4];
  
  if (*(int *)(in_ECX + 0x147) != 0) {
    piVar12 = *(int **)(in_ECX + 0x137);
    piVar1 = (int *)(in_ECX + 0x137);
    local_10[0] = 0;
    local_10[1] = 0;
    local_10[2] = 0;
    local_10[3] = 0;
    if (piVar12 != (int *)0x0) {
      (**(code **)(*piVar12 + 8))(piVar12);
      *piVar1 = 0;
    }
    piVar12 = *(int **)(in_ECX + 0x13b);
    if (piVar12 != (int *)0x0) {
      (**(code **)(*piVar12 + 8))(piVar12);
      *(undefined4 *)(in_ECX + 0x13b) = 0;
    }
    piVar12 = *(int **)(in_ECX + 0x13f);
    if (piVar12 != (int *)0x0) {
      (**(code **)(*piVar12 + 8))(piVar12);
      *(undefined4 *)(in_ECX + 0x13f) = 0;
    }
    piVar12 = *(int **)(in_ECX + 0x143);
    if (piVar12 != (int *)0x0) {
      (**(code **)(*piVar12 + 8))(piVar12);
      *(undefined4 *)(in_ECX + 0x143) = 0;
    }
    iVar2 = game::GetFontSize();
    dx::CreateSprite(*(undefined4 *)(in_ECX + 0x147),(undefined4 *)(in_ECX + 0x143));
    piVar12 = piVar1;
    uVar3 = game::GetFontFace(piVar1);
    uVar11 = 0;
    uVar10 = 0;
    uVar9 = 0;
    uVar8 = 1;
    uVar7 = 0;
    uVar6 = 1;
    uVar4 = game::GetFontWeight(1,0,1,0,0,0,uVar3);
    D3DXCreateFontA(*(undefined4 *)(in_ECX + 0x147),iVar2,0,uVar4,uVar6,uVar7,uVar8,uVar9,uVar10,
                    uVar11,uVar3,piVar12);
    piVar1 = (int *)*piVar1;
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 0x38))
                (piVar1,0,"LONGESTNICKNICK_NICKNICK",0xffffffff,local_10,0x400,0xff000000);
    }
    *(int *)(in_ECX + 299) = local_10[2] - local_10[0];
    D3DXCreateFontA(*(undefined4 *)(in_ECX + 0x147),iVar2 + 8,0,400,1,0,2,0,0,0,"GTAWEAPON3",
                    in_ECX + 0x13b);
    D3DXCreateFontA(*(undefined4 *)(in_ECX + 0x147),iVar2 + 0xc,0,400,1,0,2,0,0,0,"GTAWEAPON3",
                    in_ECX + 0x13f);
    puVar5 = (undefined4 *)GetIconSize(auStack_20);
    *(undefined4 *)(in_ECX + 0x12f) = *puVar5;
    iVar2 = GetIconSize(auStack_18);
    *(undefined4 *)(in_ECX + 0x133) = *(undefined4 *)(iVar2 + 4);
  }
  return;
}

/* ---- 10069b70 CDeathWindow::Draw  size=747  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CDeathWindow::Draw(void)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  char *pcVar5;
  undefined4 uVar6;
  int *in_ECX;
  int unaff_EBP;
  int *piVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  undefined4 uVar12;
  int local_2c;
  int local_20;
  int iStack_1c;
  int local_18;
  int local_14;
  int iStack_10;
  
  iVar2 = FUN_100c7c84();
  iVar3 = FUN_100c7c84();
  iVar10 = *(int *)((int)in_ECX + 0x12f) + *(int *)((int)in_ECX + 299) * 2;
  if (_DAT_00c17044 < iVar10 + iVar3) {
    iVar3 = _DAT_00c17044 - iVar10;
  }
  local_14 = iVar2 + 0x1e;
  local_18 = iVar3 + 0x3c;
  if (((*(int *)((int)in_ECX + 0x137) != 0) && (*(int *)((int)in_ECX + 0x13b) != 0)) &&
     (*in_ECX != 0)) {
    (**(code **)(**(int **)((int)in_ECX + 0x143) + 0x20))(*(int **)((int)in_ECX + 0x143),0x10);
    piVar7 = in_ECX + 1;
    local_2c = 5;
    local_20 = iVar3;
    do {
      piVar4 = piVar7;
      do {
        iVar10 = *piVar4;
        piVar4 = (int *)((int)piVar4 + 1);
      } while ((char)iVar10 != '\0');
      if (piVar4 == (int *)((int)piVar7 + 1)) {
LAB_10069d20:
        piVar4 = piVar7;
        do {
          iVar10 = *piVar4;
          piVar4 = (int *)((int)piVar4 + 1);
        } while ((char)iVar10 != '\0');
        if (piVar4 == (int *)((int)piVar7 + 1)) {
          pcVar5 = (char *)((int)piVar7 + 0x19);
          do {
            cVar1 = *pcVar5;
            pcVar5 = pcVar5 + 1;
          } while (cVar1 != '\0');
          if (pcVar5 != (char *)((int)piVar7 + 0x1a)) {
            uVar6 = 0xffffffff;
            (**(code **)(**(int **)((int)in_ECX + 0x137) + 0x38))
                      (*(int **)((int)in_ECX + 0x137),0,(char *)((int)piVar7 + 0x19),0xffffffff,
                       &local_18,0x400,0xff000000);
            DrawOutlinedText((char *)((int)piVar7 + 0x19),
                             (local_18 - iStack_10) + iVar3 + *(int *)((int)in_ECX + 299),iVar2,
                             local_20,iStack_1c,*(undefined4 *)((int)piVar7 + 0x36),0);
            cVar1 = *(char *)((int)piVar7 + 0x3a);
            iVar8 = iVar3 + 3 + *(int *)((int)in_ECX + 299);
            iVar10 = iVar8 + 0x23;
            if (cVar1 == -0x38) {
              uVar6 = 0xff1111aa;
            }
            else if (cVar1 == -0x37) {
              uVar6 = 0xffaa1111;
            }
            iVar9 = iVar2;
            iVar11 = iStack_1c;
            uVar12 = GetWeaponIcon(cVar1);
            DrawWeaponIcon(uVar12,iVar8,iVar9,iVar10,iVar11,uVar6);
          }
        }
      }
      else {
        pcVar5 = (char *)((int)piVar7 + 0x19);
        do {
          cVar1 = *pcVar5;
          pcVar5 = pcVar5 + 1;
        } while (cVar1 != '\0');
        if (pcVar5 == (char *)((int)piVar7 + 0x1a)) goto LAB_10069d20;
        (**(code **)(**(int **)((int)in_ECX + 0x137) + 0x38))
                  (*(int **)((int)in_ECX + 0x137),0,piVar7,0xffffffff,&local_18,0x400,0xffffffff);
        DrawOutlinedText(piVar7,(local_18 - iStack_10) + iVar3 + *(int *)((int)in_ECX + 299),iVar2,
                         local_20,iStack_1c,*(undefined4 *)((int)piVar7 + 0x32),0);
        iVar10 = iVar3 + 3 + *(int *)((int)in_ECX + 299);
        uVar12 = 0xffffffff;
        iVar3 = iVar10;
        iVar8 = iVar2;
        iVar9 = iVar10 + 0x23;
        iVar11 = iStack_1c;
        uVar6 = GetWeaponIcon(*(char *)((int)piVar7 + 0x3a));
        DrawWeaponIcon(uVar6,iVar3,iVar8,iVar9,iVar11,uVar12);
        DrawOutlinedText((char *)((int)piVar7 + 0x19),iVar10 + *(int *)((int)in_ECX + 0x12f),iVar2,
                         iVar10 + 0x23 + *(int *)((int)in_ECX + 0x12f),iStack_1c,
                         *(undefined4 *)((int)piVar7 + 0x36),0);
        iVar3 = unaff_EBP;
      }
      iVar2 = *(int *)((int)in_ECX + 0x133) + 5 + iVar2;
      iStack_1c = iStack_1c + 5 + *(int *)((int)in_ECX + 0x133);
      local_20 = iVar3 + 0x3c;
      piVar7 = (int *)((int)piVar7 + 0x3b);
      local_2c = local_2c + -1;
    } while (local_2c != 0);
    (**(code **)(**(int **)((int)in_ECX + 0x143) + 0x2c))(*(int **)((int)in_ECX + 0x143));
  }
  return;
}

/* ---- 10069e60 CDeathWindow::AddMessage  size=119  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDeathWindow::AddMessage
               (char *param_1,char *param_2,undefined4 param_3,undefined4 param_4,undefined1 param_5
               )

{
  char cVar1;
  int extraout_EDX;
  int iVar2;
  
  PushBack();
  *(undefined1 *)(extraout_EDX + 0x12a) = param_5;
  *(undefined4 *)(extraout_EDX + 0x122) = param_3;
  *(undefined4 *)(extraout_EDX + 0x126) = param_4;
  if (param_1 == (char *)0x0) {
    *(undefined1 *)(extraout_EDX + 0xf0) = 0;
  }
  else {
    iVar2 = (extraout_EDX + 0xf0) - (int)param_1;
    do {
      cVar1 = *param_1;
      param_1[iVar2] = cVar1;
      param_1 = param_1 + 1;
    } while (cVar1 != '\0');
  }
  if (param_2 == (char *)0x0) {
    *(undefined1 *)(extraout_EDX + 0x109) = 0;
    return;
  }
  iVar2 = (extraout_EDX + 0x109) - (int)param_2;
  do {
    cVar1 = *param_2;
    param_2[iVar2] = cVar1;
    param_2 = param_2 + 1;
  } while (cVar1 != '\0');
  return;
}

/* ---- 10069ee0 CDeathWindow::CDeathWindow  size=91  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDeathWindow::CDeathWindow(undefined4 param_1)

{
  undefined4 *in_ECX;
  int iVar1;
  undefined4 *puVar2;
  
  *(undefined4 *)((int)in_ECX + 0x137) = 0;
  *(undefined4 *)((int)in_ECX + 0x13b) = 0;
  *(undefined4 *)((int)in_ECX + 0x13f) = 0;
  *(undefined4 *)((int)in_ECX + 0x143) = 0;
  *(undefined4 *)((int)in_ECX + 0x14b) = 0;
  *(undefined4 *)((int)in_ECX + 0x14f) = 0;
  *(undefined4 *)((int)in_ECX + 0x153) = 0;
  *in_ECX = 1;
  *(undefined4 *)((int)in_ECX + 0x147) = param_1;
  ResetFonts();
  for (iVar1 = 0x49; puVar2 = in_ECX + 1, iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    in_ECX = puVar2;
  }
  *(undefined2 *)puVar2 = 0;
  *(undefined1 *)((int)in_ECX + 6) = 0;
  return;
}

/* ---- 10069ff0 CDownloadWindow::Recalc  size=214  callers=2  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CDownloadWindow::Recalc(void)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  int in_ECX;
  int iVar4;
  int iVar5;
  undefined1 local_18 [4];
  int local_14;
  tagRECT local_10;
  
  uVar1 = *(undefined4 *)(in_ECX + 0x18);
  iVar2 = *(int *)(in_ECX + 0x28);
  *(undefined4 *)(iVar2 + 0x11e) = *(undefined4 *)(in_ECX + 0x14);
  *(undefined4 *)(iVar2 + 0x122) = uVar1;
  GetClientRect(_DAT_00c97c1c,&local_10);
  iVar4 = local_10.right / 2 - *(int *)(in_ECX + 0x14) / 2;
  *(int *)(in_ECX + 0xc) = iVar4;
  iVar5 = local_10.bottom / 2 - *(int *)(in_ECX + 0x18) / 2;
  iVar2 = *(int *)(in_ECX + 0x28);
  *(int *)(in_ECX + 0x10) = iVar5;
  *(int *)(iVar2 + 0x116) = iVar4;
  *(int *)(iVar2 + 0x11a) = iVar5;
  *(int *)(in_ECX + 0x24) = *(int *)(in_ECX + 0x18) - *(int *)(*(int *)(in_ECX + 0x28) + 0x126);
  CFonts::MeasureSmallText(local_18,&DAT_100e6370,0);
  piVar3 = *(int **)(in_ECX + 0x2c);
  piVar3[2] = 2;
  piVar3[3] = local_14 + 2;
  (**(code **)(*piVar3 + 0x4c))();
  iVar2 = *(int *)(in_ECX + 0x14);
  piVar3 = *(int **)(in_ECX + 0x2c);
  piVar3[5] = (*(int *)(in_ECX + 0x24) - local_14) + -4;
  piVar3[4] = iVar2 + -4;
  (**(code **)(*piVar3 + 0x4c))();
  return;
}

/* ---- 1006a0d0 CDownloadWindow::GetRect  size=36  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDownloadWindow::GetRect(int *param_1)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 0xc);
  *param_1 = iVar1;
  param_1[2] = *(int *)(in_ECX + 0x14) + iVar1;
  iVar1 = *(int *)(in_ECX + 0x10);
  param_1[1] = iVar1;
  param_1[3] = *(int *)(in_ECX + 0x18) + iVar1;
  return;
}

/* ---- 1006a100 CDownloadWindow::Show  size=149  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDownloadWindow::Show(undefined4 param_1)

{
  char cVar1;
  char *pcVar2;
  int in_ECX;
  char *pcVar3;
  undefined1 local_8 [4];
  int local_4;
  
  *(undefined4 *)(in_ECX + 0x250) = param_1;
  CFonts::MeasureText(local_8,&DAT_100e6370,0);
  pcVar3 = ">Updating models..";
  pcVar2 = (char *)(*(int *)(in_ECX + 0x28) + 0x16);
  do {
    pcVar3 = pcVar3 + 1;
    cVar1 = *pcVar3;
    *pcVar2 = cVar1;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  *(undefined1 *)(*(int *)(in_ECX + 0x28) + 0x14) = 1;
  *(int *)(*(int *)(in_ECX + 0x28) + 0x126) = local_4 + 4;
  *(undefined1 *)(*(int *)(in_ECX + 0x28) + 1) = 0;
  *(undefined1 *)(*(int *)(in_ECX + 0x28) + 2) = 0;
  *(undefined1 *)(*(int *)(in_ECX + 0x28) + 0x13) = 1;
  if (*(int **)(in_ECX + 0x2c) != (int *)0x0) {
    (**(code **)(**(int **)(in_ECX + 0x2c) + 0x40))(1);
    (**(code **)(**(int **)(in_ECX + 0x2c) + 0x38))(1);
  }
  Recalc();
  *(undefined4 *)(in_ECX + 0x30) = 1;
  return;
}

/* ---- 1006a1a0 CDownloadWindow::Draw  size=184  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDownloadWindow::Draw(void)

{
  int in_ECX;
  int *piVar1;
  int iVar2;
  int iVar3;
  int local_10;
  int local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  if (*(int *)(in_ECX + 0x30) != 0) {
    if (*(int *)(in_ECX + 0x28) != 0) {
      CDXUTDialog::OnRender(0x41200000);
    }
    GetRect(&local_10);
    local_c = local_c + 3 + *(int *)(*(int *)(in_ECX + 0x28) + 0x126);
    local_10 = local_10 + 0x10;
    iVar3 = 0;
    if (0 < *(int *)(in_ECX + 0x34)) {
      piVar1 = (int *)(in_ECX + 0x23c);
      iVar2 = in_ECX + 0x38;
      do {
        CFonts::RenderSmallText(0,iVar2,local_10,local_c,local_8,local_4,0x120,0xffa9c4e4,1);
        local_10 = local_10 + *piVar1;
        iVar3 = iVar3 + 1;
        piVar1 = piVar1 + 1;
        iVar2 = iVar2 + 0x81;
      } while (iVar3 < *(int *)(in_ECX + 0x34));
    }
  }
  return;
}

/* ---- 1006a260 CPtrArray::CPtrArray  size=16  callers=0  [todo] ----
 */
/* samp-re: reversed */

void CPtrArray::CPtrArray(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = 0;
  in_ECX[1] = 0;
  return;
}

/* ---- 1006a270 CPtrArray::GetAt  size=22  callers=0  [todo] ----
 */
/* samp-re: reversed */

undefined4 CPtrArray::GetAt(uint param_1)

{
  int *in_ECX;
  
  if ((uint)in_ECX[1] <= param_1) {
    return 0;
  }
  return *(undefined4 *)(*in_ECX + param_1 * 4);
}

/* ---- 1006a290 CPtrArray::GetSize  size=4  callers=0  [todo] ----
 */
/* samp-re: reversed */

undefined4 CPtrArray::GetSize(void)

{
  int in_ECX;
  
  return *(undefined4 *)(in_ECX + 4);
}

/* ---- 1006a2a0 CPtrArray::SetSize  size=106  callers=4  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPtrArray::SetSize(uint param_1)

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

/* ---- 1006a310 CPtrArray::Trim  size=55  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPtrArray::Trim(void)

{
  int iVar1;
  undefined4 *in_ECX;
  int *piVar2;
  int iVar3;
  
  iVar1 = 0;
  iVar3 = -1;
  if (in_ECX[1] != 0) {
    piVar2 = (int *)*in_ECX;
    do {
      if (*piVar2 != 0) {
        iVar3 = iVar1;
      }
      iVar1 = iVar1 + 1;
      piVar2 = piVar2 + 1;
    } while (iVar1 != in_ECX[1]);
    if (iVar3 != -1) {
      SetSize(iVar3 + 1);
      return;
    }
  }
  SetSize(0);
  return;
}

/* ---- 1006a350 CDownloadWindow::Create  size=259  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDownloadWindow::Create(int param_1)

{
  int *piVar1;
  int iVar2;
  void *pvVar3;
  undefined4 uVar4;
  int in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e415b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  *(int *)(in_ECX + 0x28) = param_1;
  if (param_1 != 0) {
    pvVar3 = crt::New(0x158);
    local_4 = 0;
    if (pvVar3 == (void *)0x0) {
      uVar4 = 0;
    }
    else {
      uVar4 = CDXUTListBox::CDXUTListBox(*(undefined4 *)(in_ECX + 0x28));
    }
    local_4 = 0xffffffff;
    *(undefined4 *)(in_ECX + 0x2c) = uVar4;
    CDXUTDialog::AddControl(uVar4);
    piVar1 = *(int **)(in_ECX + 0x2c);
    piVar1[2] = 2;
    piVar1[3] = 2;
    (**(code **)(*piVar1 + 0x4c))();
    piVar1 = *(int **)(in_ECX + 0x2c);
    iVar2 = *(int *)(in_ECX + 0x14);
    piVar1[5] = *(int *)(in_ECX + 0x18) + -0x23;
    piVar1[4] = iVar2 + -4;
    (**(code **)(*piVar1 + 0x4c))();
    (**(code **)(**(int **)(in_ECX + 0x2c) + 4))();
    DXUTBlendColor::Init(0xc8ffffff,0xc8808080,0);
    (**(code **)(**(int **)(in_ECX + 0x2c) + 0x38))(0);
    (**(code **)(**(int **)(in_ECX + 0x2c) + 0x40))(0);
    *(undefined4 *)(*(int *)(in_ECX + 0x2c) + 0x4d) = 2;
    *(undefined4 *)(*(int *)(in_ECX + 0x2c) + 0x51) = *(undefined4 *)(in_ECX + 0x23c);
    *(undefined4 *)(*(int *)(in_ECX + 0x2c) + 0x55) = *(undefined4 *)(in_ECX + 0x240);
  }
  ExceptionList = local_c;
  return;
}

/* ---- 1006a460 CDownloadWindow::FindEntry  size=46  callers=1  [reversed] ----
 */
/* samp-re: reversed */

uint CDownloadWindow::FindEntry(int param_1)

{
  uint uVar1;
  uint uVar2;
  int *in_ECX;
  int iVar3;
  bool bVar4;
  
  uVar1 = in_ECX[1];
  uVar2 = 0;
  if (uVar1 != 0) {
    bVar4 = uVar1 != 0;
    do {
      if (bVar4) {
        iVar3 = *(int *)(*in_ECX + uVar2 * 4);
      }
      else {
        iVar3 = 0;
      }
      if (*(int *)(iVar3 + 5) == param_1) {
        return uVar2;
      }
      uVar2 = uVar2 + 1;
      bVar4 = uVar2 < uVar1;
    } while (uVar2 != uVar1);
  }
  return 0xffffffff;
}

/* ---- 1006a490 CPtrArray::RemoveAll  size=8  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CPtrArray::RemoveAll(void)

{
  SetSize(0);
  return;
}

/* ---- 1006a4a0 CPtrArray::Add  size=85  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int CPtrArray::Add(int param_1)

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
  cVar2 = SetSize(iVar1 + 1);
  if (cVar2 == '\0') {
    return -1;
  }
  *(int *)(*in_ECX + iVar1 * 4) = param_1;
  return iVar1;
}

