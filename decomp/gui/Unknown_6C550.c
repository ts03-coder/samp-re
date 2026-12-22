/*
 * Module: gui/Unknown_6C550 (own)
 * Range: 0x1006C550-0x1006D240
 * Notes: "bland.png", ctors 0x1006C550/0x1006C580
 * Functions: 15
 */

/* ---- 1006c550 CSnapshot::CSnapshot  size=28  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CSnapshot::CSnapshot(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = 0;
  in_ECX[1] = 0;
  in_ECX[3] = 0;
  in_ECX[6] = 0;
  in_ECX[2] = 0;
  Init();
  return;
}

/* ---- 1006c570 CDeathWindow::IsAuxFontInited  size=7  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDeathWindow::IsAuxFontInited(void)

{
  int in_ECX;
  
  return *(undefined4 *)(in_ECX + 0x14b);
}

/* ---- 1006c580 CPlayerTags::CPlayerTags  size=38  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerTags::CPlayerTags(undefined4 param_1)

{
  undefined4 *in_ECX;
  
  *in_ECX = param_1;
  in_ECX[1] = 0;
  in_ECX[2] = 0;
  dx::CreateSprite(param_1,in_ECX + 2);
  return;
}

/* ---- 1006c5b0 CPlayerTags::~CPlayerTags  size=41  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerTags::~CPlayerTags(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 4);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
  }
  if (*(void **)(in_ECX + 8) != (void *)0x0) {
    crt::Delete(*(void **)(in_ECX + 8));
    *(undefined4 *)(in_ECX + 8) = 0;
  }
  return;
}

/* ---- 1006c5e0 CPlayerTags::EndHealthBar  size=33  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerTags::EndHealthBar(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 8);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 0x2c))(piVar1);
  }
  piVar1 = *(int **)(in_ECX + 4);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 0x14))(piVar1);
  }
  return;
}

/* ---- 1006c610 CPlayerTags::BeginLabel  size=16  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerTags::BeginLabel(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 8);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 0x20))(piVar1,0x10);
  }
  return;
}

/* ---- 1006c620 CPlayerTags::EndLabel  size=14  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerTags::EndLabel(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 8);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 0x2c))(piVar1);
  }
  return;
}

/* ---- 1006c630 CPlayerTags::DrawLabel  size=755  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerTags::DrawLabel(float *param_1,undefined4 param_2,undefined4 param_3,float param_4)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_ECX;
  int **ppiStack_f4;
  int iStack_f0;
  undefined4 uStack_ec;
  int *piStack_e8;
  int iStack_e4;
  undefined *puStack_e0;
  int iStack_dc;
  int *piStack_d8;
  int iStack_d4;
  undefined1 *puStack_d0;
  undefined1 *puStack_cc;
  undefined1 *puStack_c8;
  undefined1 *puStack_c4;
  undefined4 *puStack_c0;
  undefined4 *puStack_bc;
  undefined4 *puStack_b8;
  int *piStack_b4;
  undefined4 *puStack_b0;
  int iStack_90;
  int iStack_8c;
  int iStack_88;
  undefined1 auStack_84 [8];
  float local_7c;
  float local_78;
  float local_74;
  undefined1 auStack_6c [12];
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  int iStack_24;
  undefined1 auStack_20 [8];
  undefined4 local_18;
  undefined4 uStack_14;
  char cStack_c;
  
  local_7c = *param_1;
  local_78 = param_1[1];
  piStack_b4 = (int *)*in_ECX;
  local_74 = param_4 * 0.0475 + param_1[2] + 0.2;
  puStack_b0 = &local_18;
  puStack_b8 = (undefined4 *)0x1006c687;
  (**(code **)(*piStack_b4 + 0xc0))();
  puStack_b8 = &uStack_60;
  puStack_bc = &DAT_10140ac0;
  puStack_c0 = &DAT_10140b00;
  puStack_c4 = auStack_20;
  puStack_c8 = auStack_84;
  puStack_cc = auStack_6c;
  uStack_28 = 0;
  uStack_2c = 0;
  uStack_30 = 0;
  uStack_34 = 0;
  uStack_3c = 0;
  uStack_40 = 0;
  uStack_44 = 0;
  uStack_48 = 0;
  uStack_50 = 0;
  uStack_54 = 0;
  uStack_58 = 0;
  uStack_5c = 0;
  iStack_24 = 0x3f800000;
  uStack_38 = 0x3f800000;
  uStack_4c = 0x3f800000;
  uStack_60 = 0x3f800000;
  puStack_d0 = (undefined1 *)0x1006c74e;
  Vec3Project();
  if (local_7c <= 1.0) {
    puStack_d0 = (undefined1 *)0x1006c76c;
    iVar3 = FUN_100c7c84();
    puStack_d0 = (undefined1 *)0x1006c77d;
    puStack_bc = (undefined4 *)iVar3;
    iVar4 = FUN_100c7c84();
    puStack_d0 = (undefined1 *)0x0;
    iStack_d4 = local_18;
    piStack_d8 = &iStack_8c;
    iStack_dc = 0x1006c7a7;
    puStack_b8 = (undefined4 *)iVar4;
    piStack_b4 = (int *)iVar3;
    puStack_b0 = (undefined4 *)iVar4;
    CFonts::MeasureSmallText();
    puStack_d0 = (undefined1 *)0x1;
    iStack_d4 = uStack_14;
    piStack_e8 = (int *)(iVar3 - iStack_8c / 2);
    puStack_e0 = (undefined *)(iVar3 + iStack_8c / 2);
    piStack_d8 = (int *)0x100;
    iStack_e4 = iVar4 + (0x11 - iStack_88);
    iStack_f0 = *(undefined4 *)(iStack_90 + 8);
    uStack_ec = local_18;
    ppiStack_f4 = (int **)0x1006c7fb;
    iStack_dc = iVar4;
    CFonts::RenderSmallText();
    if ((cStack_c != '\0') && (g_pDeathWindow != 0)) {
      if (*(int *)(g_pDeathWindow + 0x14b) == 0) {
        puStack_d0 = (undefined1 *)0x1006c827;
        CDeathWindow::CreateAuxFonts();
      }
      piVar1 = *(int **)(g_pDeathWindow + 0x14f);
      piVar2 = *(int **)(g_pDeathWindow + 0x153);
      if ((piVar1 != (int *)0x0) && (piVar2 != (int *)0x0)) {
        puStack_d0 = (undefined1 *)0x0;
        iStack_d4 = 0x505;
        piStack_d8 = (int *)&stack0xffffff54;
        iStack_dc = 1;
        puStack_e0 = &DAT_100e62f8;
        iStack_e4 = 0;
        uStack_ec = 0x1006c872;
        piStack_e8 = piVar2;
        (**(code **)(*piVar2 + 0x38))();
        iStack_d4 = iStack_d4 + 0x11 + ((int)puStack_bc - (int)puStack_c4) / 2;
        puStack_cc = (undefined1 *)(iStack_d4 + 2);
        piStack_d8 = (int *)((int)piStack_d8 + (-0x16 - ((int)puStack_c0 - (int)puStack_c8) / 2));
        puStack_d0 = (undefined1 *)((int)piStack_d8 + 1);
        if (iStack_24 == 2) {
          uStack_ec = 0xff000000;
          iStack_f0 = 0x105;
          ppiStack_f4 = &piStack_d8;
          (**(code **)(*piVar2 + 0x38))(piVar2,0,&DAT_100e62f8,1);
          iStack_f0 = iStack_f0 + -2;
          ppiStack_f4 = (int **)((int)ppiStack_f4 + -1);
          (**(code **)(*piVar1 + 0x38))(piVar1,0,&DAT_100e62e0,1,&ppiStack_f4,0x105,0xffe3e1e3);
        }
      }
    }
  }
  return;
}

/* ---- 1006c930 CPlayerTags::DrawHealthBar  size=1456  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CPlayerTags::DrawHealthBar
               (undefined4 *param_1,undefined4 param_2,undefined4 param_3,float param_4)

{
  float fVar1;
  int iVar2;
  undefined4 *in_ECX;
  float fVar3;
  undefined4 *puVar4;
  undefined1 auStack_6c [8];
  undefined4 local_64;
  undefined4 local_60;
  float local_5c;
  float local_58 [4];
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
  float fStack_18;
  float fStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  local_64 = *param_1;
  local_60 = param_1[1];
  local_5c = param_4 * 0.0475 + (float)param_1[2] + 0.2;
  (**(code **)(*(int *)*in_ECX + 0xc0))((int *)*in_ECX,local_58);
  puVar4 = &DAT_10140ac0;
  uStack_10 = 0;
  fStack_14 = 0.0;
  fStack_18 = 0.0;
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
  Vec3Project(&stack0xffffff88,auStack_6c,&local_60,&DAT_10140b00,&DAT_10140ac0,&uStack_48);
  if (((float)puVar4 <= 1.0) && (0.0 <= fStack_18)) {
    iVar2 = FUN_100c7c84();
    fVar3 = (float)iVar2;
    iVar2 = FUN_100c7c84();
    fVar1 = (float)iVar2;
    _DAT_10102964 = 0xffb92228;
    _DAT_10102950 = 0xffb92228;
    _DAT_1010293c = 0xffb92228;
    _DAT_10102928 = 0xffb92228;
    _DAT_10102878 = fVar3 - 20.0;
    _DAT_10102914 = 0xff4b0b14;
    _DAT_10102900 = 0xff4b0b14;
    _DAT_101028ec = 0xff4b0b14;
    _DAT_101028d8 = 0xff4b0b14;
    _DAT_101028b8 = fVar1 + 18.0;
    _DAT_101028a4 = fVar1 + 24.0;
    _DAT_101028a0 = fVar3 + 21.0;
    _DAT_101028c8 = fVar3 - 19.0;
    DAT_10102958 = fVar1 + 19.0;
    DAT_10102944 = fVar1 + 23.0;
    _DAT_101028f0 = fVar3 + 19.0;
    if (100.0 < fStack_18) {
      fStack_18 = 100.0;
    }
    _DAT_10102940 = (fStack_18 * 0.3846154 - 19.0) + fVar3;
    if (0.0 < fStack_14) {
      _DAT_101028a4 = _DAT_101028a4 + 8.0;
      DAT_10102944 = DAT_10102944 + 8.0;
      _DAT_101028b8 = _DAT_101028b8 + 8.0;
      DAT_10102958 = DAT_10102958 + 8.0;
    }
    _DAT_1010287c = _DAT_101028b8;
    _DAT_1010288c = _DAT_10102878;
    _DAT_10102890 = _DAT_101028a4;
    _DAT_101028b4 = _DAT_101028a0;
    _DAT_101028cc = DAT_10102958;
    _DAT_101028dc = _DAT_101028c8;
    _DAT_101028e0 = DAT_10102944;
    _DAT_101028f4 = DAT_10102944;
    _DAT_10102904 = _DAT_101028f0;
    _DAT_10102908 = DAT_10102958;
    _DAT_10102918 = _DAT_101028c8;
    DAT_1010291c = DAT_10102958;
    _DAT_1010292c = _DAT_101028c8;
    DAT_10102930 = DAT_10102944;
    _DAT_10102954 = _DAT_10102940;
    (**(code **)(*(int *)*in_ECX + 0x164))((int *)*in_ECX,0x44);
    (**(code **)(*(int *)*in_ECX + 0x14c))((int *)*in_ECX,6,2,&DAT_10102878,0x14);
    (**(code **)(*(int *)*in_ECX + 0x14c))((int *)*in_ECX,6,2,&DAT_101028c8,0x14);
    fVar3 = 2.8026e-45;
    (**(code **)(*(int *)*in_ECX + 0x14c))((int *)*in_ECX,6,2,&DAT_10102918,0x14);
    if (0.0 < local_58[0]) {
      _DAT_1010287c = _DAT_1010287c - 8.0;
      _DAT_10102964 = 0xffc8c8c8;
      _DAT_10102950 = 0xffc8c8c8;
      _DAT_1010293c = 0xffc8c8c8;
      _DAT_10102928 = 0xffc8c8c8;
      _DAT_101028cc = _DAT_101028cc - 8.0;
      _DAT_10102914 = 0xff282828;
      _DAT_10102900 = 0xff282828;
      _DAT_101028ec = 0xff282828;
      _DAT_101028d8 = 0xff282828;
      DAT_1010291c = DAT_1010291c - 8.0;
      _DAT_10102890 = _DAT_10102890 - 8.0;
      _DAT_101028e0 = _DAT_101028e0 - 8.0;
      DAT_10102930 = DAT_10102930 - 8.0;
      _DAT_101028a4 = _DAT_101028a4 - 8.0;
      _DAT_101028f4 = _DAT_101028f4 - 8.0;
      DAT_10102944 = DAT_10102944 - 8.0;
      _DAT_101028b8 = _DAT_101028b8 - 8.0;
      _DAT_10102908 = _DAT_10102908 - 8.0;
      DAT_10102958 = DAT_10102958 - 8.0;
      if (100.0 < local_58[0]) {
        local_58[0] = 100.0;
      }
      _DAT_10102940 = (local_58[0] * 0.3846154 - 19.0) + fVar3;
      _DAT_10102954 = _DAT_10102940;
      (**(code **)(*(int *)*in_ECX + 0x164))((int *)*in_ECX,0x44);
      (**(code **)(*(int *)*in_ECX + 0x14c))((int *)*in_ECX,6,2,&DAT_10102878,0x14);
      (**(code **)(*(int *)*in_ECX + 0x14c))((int *)*in_ECX,6,2,&DAT_101028c8,0x14);
      (**(code **)(*(int *)*in_ECX + 0x14c))((int *)*in_ECX,6,2,&DAT_10102918,0x14);
    }
  }
  return;
}

/* ---- 1006cee0 CPlayerTags::OnLostDevice  size=38  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerTags::OnLostDevice(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 4);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *(undefined4 *)(in_ECX + 4) = 0;
  }
  piVar1 = *(int **)(in_ECX + 8);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 0x30))(piVar1);
  }
  return;
}

/* ---- 1006cf10 CPlayerTags::OnResetDevice  size=42  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerTags::OnResetDevice(void)

{
  int *piVar1;
  undefined4 *in_ECX;
  
  piVar1 = (int *)in_ECX[2];
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 0x34))(piVar1);
  }
  if (in_ECX[1] == 0) {
    (**(code **)(*(int *)*in_ECX + 0xec))((int *)*in_ECX,1,in_ECX + 1);
  }
  return;
}

/* ---- 1006cf40 CPlayerTags::BeginHealthBar  size=246  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPlayerTags::BeginHealthBar(void)

{
  int *piVar1;
  int *piVar2;
  undefined4 *in_ECX;
  
  piVar2 = in_ECX + 1;
  if (in_ECX[1] == 0) {
    piVar1 = (int *)in_ECX[2];
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 0x34))(piVar1);
    }
    if (*piVar2 == 0) {
      (**(code **)(*(int *)*in_ECX + 0xec))((int *)*in_ECX,1,piVar2);
      if (*piVar2 == 0) goto LAB_1006cf7b;
    }
  }
  (**(code **)(*(int *)*piVar2 + 0x10))((int *)*piVar2);
LAB_1006cf7b:
  piVar2 = (int *)in_ECX[2];
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 0x20))(piVar2,1);
  }
  (**(code **)(*(int *)*in_ECX + 0xe4))((int *)*in_ECX,0x1b,1);
  (**(code **)(*(int *)*in_ECX + 0xe4))((int *)*in_ECX,0x13,5);
  (**(code **)(*(int *)*in_ECX + 0xe4))((int *)*in_ECX,0x14,6);
  (**(code **)(*(int *)*in_ECX + 0xe4))((int *)*in_ECX,0xf,0);
  (**(code **)(*(int *)*in_ECX + 0x10c))((int *)*in_ECX,0,1,3);
  (**(code **)(*(int *)*in_ECX + 0x10c))((int *)*in_ECX,0,3,0);
  (**(code **)(*(int *)*in_ECX + 0x10c))((int *)*in_ECX,0,4,2);
  (**(code **)(*(int *)*in_ECX + 0x10c))((int *)*in_ECX,0,5,0);
  (**(code **)(*(int *)*in_ECX + 0x170))((int *)*in_ECX,0);
  (**(code **)(*(int *)*in_ECX + 0x1ac))((int *)*in_ECX,0);
  (**(code **)(*(int *)*in_ECX + 0xe4))((int *)*in_ECX,7,0);
  return;
}

/* ---- 1006d040 CLicensePlate::Release  size=73  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CLicensePlate::Release(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0xc);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *(undefined4 *)(in_ECX + 0xc) = 0;
  }
  piVar1 = *(int **)(in_ECX + 8);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *(undefined4 *)(in_ECX + 8) = 0;
  }
  piVar1 = *(int **)(in_ECX + 4);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *(undefined4 *)(in_ECX + 4) = 0;
  }
  piVar1 = *(int **)(in_ECX + 0x20);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *(undefined4 *)(in_ECX + 0x20) = 0;
  }
  return;
}

/* ---- 1006d090 CLicensePlate::Init  size=118  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CLicensePlate::Init(void)

{
  int *piVar1;
  int iVar2;
  undefined4 *in_ECX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  int *piVar3;
  undefined4 *puStack_38;
  int *piStack_34;
  undefined4 uStack_30;
  undefined4 *puStack_2c;
  
  piStack_34 = (int *)*in_ECX;
  puStack_2c = in_ECX + 4;
  uStack_30 = 0;
  puStack_38 = (undefined4 *)0x1006d0a5;
  (**(code **)(*piStack_34 + 0x20))();
  puStack_38 = in_ECX + 2;
  iVar2 = dx::CreateTexture(*in_ECX,0x80,0x20,1,1,in_ECX[7],0);
  if (-1 < iVar2) {
    piVar3 = (int *)in_ECX[2];
    puStack_38 = in_ECX + 3;
    (**(code **)(*piVar3 + 0x48))(piVar3,0);
    piVar1 = (int *)in_ECX[3];
    (**(code **)(*piVar1 + 0x30))(piVar1,&puStack_38);
    dx::CreateRenderToSurface(*in_ECX,unaff_EDI,unaff_ESI,piVar3,1,0x50,in_ECX + 1);
  }
  return;
}

/* ---- 1006d110 CLicensePlate::Create  size=295  callers=2  [reversed] ----
 */
/* samp-re: reversed */

int ** CLicensePlate::Create(void)

{
  int iVar1;
  int *in_ECX;
  int **ppiVar2;
  int *piVar3;
  int *piVar4;
  int *piStack_3c;
  int *piStack_38;
  int iStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  int *piStack_20;
  int iStack_1c;
  undefined1 *puStack_18;
  undefined1 local_8 [8];
  
  iStack_34 = *in_ECX;
  if ((((iStack_34 != 0) && (g_pFonts != 0)) && (in_ECX[1] != 0)) &&
     ((in_ECX[2] != 0 && (in_ECX[3] != 0)))) {
    piStack_20 = (int *)in_ECX[7];
    puStack_18 = local_8;
    iStack_1c = 0;
    uStack_24 = 0;
    uStack_28 = 1;
    uStack_2c = 0x20;
    uStack_30 = 0x40;
    piStack_38 = (int *)0x1006d16a;
    iVar1 = dx::CreateTexture();
    if (-1 < iVar1) {
      iStack_1c = in_ECX[3];
      piStack_20 = (int *)in_ECX[1];
      puStack_18 = (undefined1 *)0x0;
      uStack_24 = 0x1006d181;
      (**(code **)(*piStack_20 + 0x14))();
      piStack_3c = (int *)*in_ECX;
      uStack_24 = 0;
      uStack_28 = 0x3f800000;
      uStack_2c = 0xffbeb6a8;
      uStack_30 = 3;
      iStack_34 = 0;
      piStack_38 = (int *)0x0;
      (**(code **)(*piStack_3c + 0xac))();
      CFonts::DrawLabel(uStack_24,0,3,0x80,0x20,0xee444470);
      piVar4 = (int *)0x0;
      (**(code **)(*(int *)in_ECX[1] + 0x18))((int *)in_ECX[1]);
      piVar3 = (int *)0x2;
      (**(code **)(*piStack_38 + 0x38))(piStack_38);
      ppiVar2 = &piStack_3c;
      (**(code **)(*piVar4 + 0x48))(piVar4,0);
      D3DXLoadSurfaceFromSurface(piVar3,0,0,in_ECX[3],0,0,3,0);
      (**(code **)(*piVar3 + 8))(piVar3);
      return ppiVar2;
    }
  }
  return (int **)0x0;
}

