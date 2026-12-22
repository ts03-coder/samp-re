/*
 * Module: gui/Fonts (own)
 * Range: 0x1006B100-0x1006B3B0
 * Notes: ctor 0x1006B380
 * Functions: 2
 */

/* ---- 1006b170 CFonts::Reset  size=518  callers=2  [reversed] ----
 * strings: 'Arial'
 */
/* samp-re: reversed */

void CFonts::Reset(void)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  void *pvVar6;
  int *in_ECX;
  undefined4 uStack_14;
  int aiStack_10 [2];
  undefined1 auStack_8 [8];
  
  if (in_ECX[6] != 0) {
    piVar1 = (int *)*in_ECX;
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 8))(piVar1);
      *in_ECX = 0;
    }
    piVar1 = (int *)in_ECX[1];
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 8))(piVar1);
      in_ECX[1] = 0;
    }
    piVar1 = (int *)in_ECX[2];
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 8))(piVar1);
      in_ECX[2] = 0;
    }
    piVar1 = (int *)in_ECX[3];
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 8))(piVar1);
      in_ECX[3] = 0;
    }
    piVar1 = (int *)in_ECX[5];
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 8))(piVar1);
      in_ECX[5] = 0;
    }
    piVar1 = (int *)in_ECX[4];
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 8))(piVar1);
      in_ECX[4] = 0;
    }
    iVar2 = game::GetCaptionFontSize();
    aiStack_10[0] = iVar2 + -2;
    uVar3 = game::GetFontWeight();
    uVar4 = game::GetFontFace();
    D3DXCreateFontA(in_ECX[6],iVar2,0,uVar3,1,0,1,0,4,0,uVar4,&uStack_14);
    puVar5 = crt::New(8);
    if (puVar5 == (undefined4 *)0x0) {
      puVar5 = (undefined4 *)0x0;
    }
    else {
      *puVar5 = &PTR_FontQueryInterface_100ea3b8;
    }
    puVar5[1] = uStack_14;
    *in_ECX = (int)puVar5;
    D3DXCreateFontA(in_ECX[6],iVar2,0,uVar3,1,0,1,0,4,0,uVar4,in_ECX + 2);
    iVar2 = aiStack_10[0];
    D3DXCreateFontA(in_ECX[6],aiStack_10[0],0,uVar3,1,0,1,0,4,0,uVar4,&uStack_14);
    puVar5 = crt::New(8);
    if (puVar5 == (undefined4 *)0x0) {
      puVar5 = (undefined4 *)0x0;
    }
    else {
      *puVar5 = &PTR_FontQueryInterface_100ea3b8;
    }
    puVar5[1] = uStack_14;
    in_ECX[1] = (int)puVar5;
    D3DXCreateFontA(in_ECX[6],iVar2,0,uVar3,1,0,1,0,4,0,uVar4,in_ECX + 3);
    dx::CreateSprite(in_ECX[6],in_ECX + 5);
    pvVar6 = SampCalloc(1,0x186a1);
    piVar1 = in_ECX + 4;
    in_ECX[7] = (int)pvVar6;
    D3DXCreateFontA(in_ECX[6],0x26,10,700,1,0,1,0,4,0,"Arial",piVar1);
    puVar5 = crt::New(8);
    if (puVar5 == (undefined4 *)0x0) {
      puVar5 = (undefined4 *)0x0;
    }
    else {
      *puVar5 = &PTR_FontQueryInterface_100ea3b8;
    }
    puVar5[1] = *piVar1;
    *piVar1 = (int)puVar5;
    iVar2 = MeasureText(aiStack_10,&DAT_100e6370,0);
    in_ECX[8] = *(int *)(iVar2 + 4);
    iVar2 = MeasureSmallText(auStack_8,&DAT_100e6370,0);
    in_ECX[9] = *(int *)(iVar2 + 4);
  }
  return;
}

/* ---- 1006b380 CFonts::CFonts  size=40  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CFonts::CFonts(undefined4 param_1)

{
  undefined4 *in_ECX;
  
  in_ECX[6] = param_1;
  *in_ECX = 0;
  in_ECX[1] = 0;
  in_ECX[2] = 0;
  in_ECX[3] = 0;
  in_ECX[5] = 0;
  in_ECX[4] = 0;
  Reset();
  return;
}

