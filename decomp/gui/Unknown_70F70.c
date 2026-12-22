/*
 * Module: gui/Unknown_70F70 (own)
 * Range: 0x10070F70-0x10071470
 * Notes: "Transform"
 * Functions: 11
 */

/* ---- 10070f70 CObjectEditPanel::CObjectEditPanel  size=54  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObjectEditPanel::CObjectEditPanel(undefined4 param_1)

{
  undefined4 *in_ECX;
  
  *in_ECX = param_1;
  in_ECX[8] = 0;
  in_ECX[9] = 0;
  in_ECX[3] = 0x118;
  in_ECX[4] = 0x96;
  in_ECX[5] = 0xd2;
  in_ECX[6] = 0x1e;
  in_ECX[7] = 0x26;
  return;
}

/* ---- 10070fb0 CObjectEditPanel::SetDialog  size=366  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObjectEditPanel::SetDialog(int param_1)

{
  int iVar1;
  int in_ECX;
  int iVar2;
  
  *(int *)(in_ECX + 0x20) = param_1;
  if (param_1 != 0) {
    CDXUTDialog::AddSlider
              (0x1e,0x32,10,*(undefined4 *)(in_ECX + 0x14),*(undefined4 *)(in_ECX + 0x18),0xffffff9c
               ,100,0,0,0);
    iVar1 = CDXUTDialog::GetControlOfType(0x1e,5);
    *(undefined1 *)(iVar1 + 0x76) = 1;
    *(undefined4 *)(iVar1 + 0x77) = 0x3f19999a;
    *(undefined4 *)(iVar1 + 0x7b) = 0x3f19999a;
    *(undefined4 *)(iVar1 + 0x7f) = 0x3f4cccce;
    *(undefined4 *)(iVar1 + 0x83) = 0x3f800000;
    iVar2 = *(int *)(in_ECX + 0x1c) + 10;
    CDXUTDialog::AddSlider
              (0x20,0x32,iVar2,*(undefined4 *)(in_ECX + 0x14),*(undefined4 *)(in_ECX + 0x18),
               0xffffff9c,100,0,0,0);
    iVar1 = CDXUTDialog::GetControlOfType(0x20,5);
    *(undefined1 *)(iVar1 + 0x76) = 1;
    *(undefined4 *)(iVar1 + 0x77) = 0x3f4cccce;
    *(undefined4 *)(iVar1 + 0x7b) = 0x3f19999a;
    *(undefined4 *)(iVar1 + 0x7f) = 0x3f19999a;
    *(undefined4 *)(iVar1 + 0x83) = 0x3f800000;
    CDXUTDialog::AddSlider
              (0x22,0x32,*(int *)(in_ECX + 0x1c) + iVar2,*(undefined4 *)(in_ECX + 0x14),
               *(undefined4 *)(in_ECX + 0x18),0xffffff9c,100,0,0,0);
    iVar1 = CDXUTDialog::GetControlOfType(0x22,5);
    *(undefined1 *)(iVar1 + 0x76) = 1;
    *(undefined4 *)(iVar1 + 0x77) = 0x3f19999a;
    *(undefined4 *)(iVar1 + 0x7b) = 0x3f4cccce;
    *(undefined4 *)(iVar1 + 0x7f) = 0x3f19999a;
    *(undefined4 *)(iVar1 + 0x83) = 0x3f800000;
  }
  return;
}

/* ---- 10071120 objpanel::OnEvent  size=5  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 objpanel::OnEvent(void)

{
  return 0;
}

/* ---- 10071130 CObjectEditPanel::UpdatePosition  size=95  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CObjectEditPanel::UpdatePosition(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int in_ECX;
  int iVar4;
  tagRECT local_10;
  
  uVar1 = *(undefined4 *)(in_ECX + 0x10);
  iVar2 = *(int *)(in_ECX + 0x20);
  *(undefined4 *)(iVar2 + 0x11e) = *(undefined4 *)(in_ECX + 0xc);
  *(undefined4 *)(iVar2 + 0x122) = uVar1;
  GetClientRect(_DAT_00c97c1c,&local_10);
  iVar3 = (local_10.right - *(int *)(in_ECX + 0xc)) + -5;
  *(int *)(in_ECX + 4) = iVar3;
  iVar4 = (local_10.bottom - *(int *)(in_ECX + 0x10)) + -10;
  *(int *)(in_ECX + 8) = iVar4;
  iVar2 = *(int *)(in_ECX + 0x20);
  *(int *)(iVar2 + 0x116) = iVar3;
  *(int *)(iVar2 + 0x11a) = iVar4;
  return;
}

/* ---- 10071190 CObjectEditPanel::GetRect  size=36  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CObjectEditPanel::GetRect(int *param_1)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 4);
  *param_1 = iVar1;
  param_1[2] = *(int *)(in_ECX + 0xc) + iVar1;
  iVar1 = *(int *)(in_ECX + 8);
  param_1[1] = iVar1;
  param_1[3] = *(int *)(in_ECX + 0x10) + iVar1;
  return;
}

/* ---- 100711c0 CObjectEditPanel::Show  size=99  callers=0  [reversed] ----
 * strings: 'Transform'; 'Transform'
 */
/* samp-re: reversed */

void CObjectEditPanel::Show(void)

{
  char cVar1;
  char *pcVar2;
  int in_ECX;
  char *pcVar3;
  undefined1 local_8 [4];
  int local_4;
  
  CFonts::MeasureText(local_8,&DAT_100e6370,0);
  pcVar3 = "Transform";
  pcVar2 = (char *)(*(int *)(in_ECX + 0x20) + 0x16);
  do {
    cVar1 = *pcVar3;
    pcVar3 = pcVar3 + 1;
    *pcVar2 = cVar1;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  *(undefined1 *)(*(int *)(in_ECX + 0x20) + 0x14) = 1;
  *(int *)(*(int *)(in_ECX + 0x20) + 0x126) = local_4 + 4;
  *(undefined1 *)(*(int *)(in_ECX + 0x20) + 0x13) = 1;
  UpdatePosition();
  *(undefined4 *)(in_ECX + 0x24) = 1;
  return;
}

/* ---- 10071230 CObjectEditPanel::Hide  size=12  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CObjectEditPanel::Hide(void)

{
  int in_ECX;
  
  *(undefined1 *)(*(int *)(in_ECX + 0x20) + 0x13) = 0;
  *(undefined4 *)(in_ECX + 0x24) = 0;
  return;
}

/* ---- 10071240 CObjectEditPanel::ApplySliders  size=165  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObjectEditPanel::ApplySliders(void)

{
  int iVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x20) != 0) {
    iVar1 = CDXUTDialog::GetControlOfType(0x1e,5);
    if (*(int *)(iVar1 + 0x4d) != 0) {
      CObjectEdit::Move(0,(float)*(int *)(iVar1 + 0x4d) * 0.001);
    }
    iVar1 = CDXUTDialog::GetControlOfType(0x20,5);
    if (*(int *)(iVar1 + 0x4d) != 0) {
      CObjectEdit::Move(1,(float)*(int *)(iVar1 + 0x4d) * 0.001);
    }
    iVar1 = CDXUTDialog::GetControlOfType(0x22,5);
    if (*(int *)(iVar1 + 0x4d) != 0) {
      CObjectEdit::Move(2,(float)*(int *)(iVar1 + 0x4d) * 0.001);
    }
  }
  return;
}

/* ---- 100712f0 CObjectEditPanel::DrawAxisIcons  size=222  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObjectEditPanel::DrawAxisIcons(void)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  int in_ECX;
  undefined4 uVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uStack_48;
  undefined4 *puStack_44;
  undefined4 uStack_40;
  int iStack_3c;
  int *piStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  int *piStack_28;
  undefined4 uStack_24;
  int iStack_20;
  int local_10;
  int local_c;
  int local_8;
  int local_4;
  
  piVar1 = *(int **)(g_pObjEditA + 0x10b);
  if (piVar1 != (int *)0x0) {
    local_10 = *(int *)(in_ECX + 4) + 0x19;
    local_8 = *(int *)(in_ECX + 4) + 0x1a;
    iStack_20 = 0xff9999cc;
    uStack_24 = 0x105;
    local_c = *(int *)(*(int *)(in_ECX + 0x20) + 0x126) + 0x1e + *(int *)(in_ECX + 8);
    piStack_28 = &local_10;
    local_4 = local_c + 1;
    uStack_2c = 1;
    iVar2 = *piVar1;
    uStack_30 = 0;
    uStack_34 = 0x1007134e;
    uStack_30 = CObjectEdit::GetAxisIcon();
    uStack_34 = 0;
    iStack_3c = 0x10071355;
    piStack_38 = piVar1;
    (**(code **)(iVar2 + 0x38))();
    iStack_3c = 0xffcc9999;
    uStack_40 = 0x105;
    piStack_28 = (int *)((int)piStack_28 + *(int *)(in_ECX + 0x1c));
    puStack_44 = &uStack_2c;
    iStack_20 = (int)piStack_28 + 1;
    uStack_48 = 1;
    iVar2 = *piVar1;
    uVar3 = CObjectEdit::GetAxisIcon(1);
    (**(code **)(iVar2 + 0x38))(piVar1,0,uVar3);
    uVar7 = 0xff99cc99;
    uVar6 = 0x105;
    puStack_44 = (undefined4 *)((int)puStack_44 + *(int *)(in_ECX + 0x1c));
    puVar5 = &uStack_48;
    iStack_3c = (int)puStack_44 + 1;
    uVar4 = 1;
    iVar2 = *piVar1;
    uVar3 = CObjectEdit::GetAxisIcon(2);
    (**(code **)(iVar2 + 0x38))(piVar1,0,uVar3,uVar4,puVar5,uVar6,uVar7);
  }
  return;
}

/* ---- 100713d0 CObjectEditPanel::Draw  size=42  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CObjectEditPanel::Draw(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x24) != 0) {
    ApplySliders();
    if (*(int *)(in_ECX + 0x20) != 0) {
      CDXUTDialog::OnRender(0x41200000);
    }
    DrawAxisIcons();
    return;
  }
  return;
}

/* ---- 10071440 CPlayerPed::GetAttachedObjectInfo  size=36  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int CPlayerPed::GetAttachedObjectInfo(int param_1)

{
  int in_ECX;
  
  if (((-1 < param_1) && (param_1 < 10)) && (*(int *)(in_ECX + 0x4c + param_1 * 4) != 0)) {
    return param_1 * 0x34 + 0x74 + in_ECX;
  }
  return 0;
}

