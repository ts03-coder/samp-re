/*
 * Module: gui/Unknown_70190 (own)
 * Range: 0x10070190-0x10070800
 * Notes: ctor 0x10070190
 * Functions: 7
 */

/* ---- 10070190 CMaterialTextGenerator::CMaterialTextGenerator  size=28  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CMaterialTextGenerator::CMaterialTextGenerator(undefined4 param_1)

{
  undefined4 *in_ECX;
  
  *in_ECX = param_1;
  in_ECX[1] = 0;
  in_ECX[2] = 0;
  OnResetDevice();
  return;
}

/* ---- 100701c0 CMaterialTextGenerator::Generate  size=577  callers=1  [reversed] ----
 */
/* WARNING: Heritage AFTER dead removal. Example location: s0xffffffa8 : 0x1007024b */
/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* samp-re: reversed */

undefined4 CMaterialTextGenerator::Generate(void)

{
  int *piVar1;
  int iVar2;
  undefined4 *puVar3;
  int *in_ECX;
  undefined4 uVar4;
  code *unaff_retaddr;
  int *piVar5;
  int *piVar6;
  int iStack_90;
  undefined4 uStack_8c;
  undefined4 uStack_88;
  char *pcStack_84;
  int *piStack_50;
  undefined4 uStack_4c;
  undefined1 auStack_38 [16];
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_18;
  undefined4 uStack_14;
  int iStack_10;
  
  if (((int *)*in_ECX != (int *)0x0) && (g_pFonts != 0)) {
    (**(code **)(*(int *)*in_ECX + 0x20))();
    pcStack_84 = (char *)0x1007022e;
    iVar2 = dx::CreateTexture();
    if (-1 < iVar2) {
      (**(code **)(*piStack_50 + 0x48))();
      (*unaff_retaddr)();
      iStack_90 = *in_ECX;
      uStack_88 = uStack_24;
      uStack_8c = uStack_28;
      iVar2 = dx::CreateRenderToSurface();
      if (-1 < iVar2) {
        uVar4 = 400;
        if (unaff_retaddr != (code *)0x0) {
          uVar4 = 700;
        }
        pcStack_84 = (char *)uStack_18;
        uStack_88 = 0;
        uStack_8c = 0;
        iStack_90 = 0;
        iVar2 = D3DXCreateFontA(*in_ECX,uStack_14,0,uVar4,1,0,1);
        if (iVar2 < 0) {
          pcStack_84 = "SignText: Can\'t create font %s";
          uStack_88 = g_pChat;
          uStack_8c = 0x100702e8;
          CChat::AddInfoMessage();
          return 0;
        }
        pcStack_84 = (char *)0x100702fd;
        puVar3 = crt::New(8);
        if (puVar3 == (undefined4 *)0x0) {
          puVar3 = (undefined4 *)0x0;
        }
        else {
          *puVar3 = &PTR_FontQueryInterface_100ea3b8;
        }
        puVar3[1] = auStack_38;
        uStack_88 = 0;
        uStack_8c = 0x1007032a;
        (**(code **)(iRam00000000 + 0x14))();
        uStack_8c = 0;
        iStack_90 = 0;
        piVar6 = (int *)0x0;
        (**(code **)(*(int *)*in_ECX + 0xac))((int *)*in_ECX,0,0,3,iStack_10);
        (**(code **)(*(int *)in_ECX[1] + 0x20))((int *)in_ECX[1],0x10);
        if (iStack_10 == 0) {
          (**(code **)(*(int *)*in_ECX + 0xe4))((int *)*in_ECX,0x14,0xe);
        }
        piVar5 = &iStack_90;
        piVar1 = (int *)in_ECX[1];
        iStack_90 = 0;
        uStack_8c = 0;
        (**(code **)(*piVar6 + 0x38))();
        (**(code **)(*(int *)in_ECX[1] + 0x2c))((int *)in_ECX[1]);
        (**(code **)(*piVar5 + 0x18))(piVar5,0);
        (**(code **)(*piVar6 + 8))(piVar6);
        if (piVar6 != (int *)0x0) {
          (**(code **)(*piVar6 + 8))(piVar6);
        }
        if (piVar1 != (int *)0x0) {
          (**(code **)(*piVar1 + 8))(piVar1);
        }
        return uStack_4c;
      }
    }
  }
  return 0;
}

/* ---- 10070430 CSampLogo::Vertex::Vertex  size=3  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CSampLogo::Vertex::Vertex(void)

{
  return;
}

/* ---- 10070480 FUN_10070480  size=30  callers=0  [todo] ----
 */
void FUN_10070480(byte param_1)

{
  void *in_ECX;
  
  CFonts::Destroy();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 100704a0 CSampLogo::SetText  size=81  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CSampLogo::SetText(char *param_1)

{
  char cVar1;
  char *pcVar2;
  int in_ECX;
  
  if (*(void **)(in_ECX + 4) != (void *)0x0) {
    crt::Delete(*(void **)(in_ECX + 4));
  }
  *(undefined4 *)(in_ECX + 4) = 0;
  if (param_1 != (char *)0x0) {
    pcVar2 = param_1;
    do {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    pcVar2 = crt::NewArray((uint)(pcVar2 + (1 - (int)(param_1 + 1))));
    *(char **)(in_ECX + 4) = pcVar2;
    do {
      cVar1 = *param_1;
      param_1 = param_1 + 1;
      *pcVar2 = cVar1;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
  }
  return;
}

/* ---- 10070500 CSampLogo::OnResetDevice  size=675  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CSampLogo::OnResetDevice(void)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int in_ECX;
  int iVar5;
  
  if (*(int *)(in_ECX + 0xc) != 0) {
    piVar1 = *(int **)(in_ECX + 0x10);
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 8))(piVar1);
    }
    iVar2 = (**(code **)(*g_pArchive + 0x1c))(0xbaddea6b);
    if (iVar2 != -1) {
      uVar3 = (**(code **)(*g_pArchive + 0x14))(iVar2);
      uVar4 = (**(code **)(*g_pArchive + 0x10))(iVar2);
      CreateTextureFromFileInMemory
                (*(undefined4 *)(in_ECX + 0xc),uVar3,uVar4,(undefined4 *)(in_ECX + 0x10));
    }
    iVar2 = 0;
    do {
      (**(code **)(**(int **)(in_ECX + 0xc) + 0xf0))(*(int **)(in_ECX + 0xc));
      (**(code **)(**(int **)(in_ECX + 0xc) + 0x104))
                (*(int **)(in_ECX + 0xc),0,*(undefined4 *)(in_ECX + 0x10));
      (**(code **)(**(int **)(in_ECX + 0xc) + 0xe4))(*(int **)(in_ECX + 0xc),0x1b,1);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0xe4))(*(int **)(in_ECX + 0xc),0x13,5);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0xe4))(*(int **)(in_ECX + 0xc),0x14,6);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0xe4))(*(int **)(in_ECX + 0xc),0xf,1);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0xe4))(*(int **)(in_ECX + 0xc),0x18,8);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0xe4))(*(int **)(in_ECX + 0xc),0x19,7);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0xe4))(*(int **)(in_ECX + 0xc),8,3);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0xe4))(*(int **)(in_ECX + 0xc),0x16,3);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0xe4))(*(int **)(in_ECX + 0xc),0x34,0);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0xe4))(*(int **)(in_ECX + 0xc),0x88,1);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0xe4))(*(int **)(in_ECX + 0xc),0x98,0);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0xe4))(*(int **)(in_ECX + 0xc),0x97,0);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0xe4))(*(int **)(in_ECX + 0xc),0xa7,0);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0xe4))(*(int **)(in_ECX + 0xc),0x1c,0);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0xe4))(*(int **)(in_ECX + 0xc),0xa8,0xf);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0x10c))(*(int **)(in_ECX + 0xc),0,1,4);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0x10c))(*(int **)(in_ECX + 0xc),0,2,2);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0x10c))(*(int **)(in_ECX + 0xc),0,3,0);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0x10c))(*(int **)(in_ECX + 0xc),0,4,4);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0x10c))(*(int **)(in_ECX + 0xc),0,5,2);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0x10c))(*(int **)(in_ECX + 0xc),0,6,0);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0x10c))(*(int **)(in_ECX + 0xc),0,0xb,0);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0x10c))(*(int **)(in_ECX + 0xc),0,0x18,0);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0x10c))(*(int **)(in_ECX + 0xc),1,1,1);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0x10c))(*(int **)(in_ECX + 0xc),1,4,1);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0x114))(*(int **)(in_ECX + 0xc),0,6,1);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0x114))(*(int **)(in_ECX + 0xc),0,5,1);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0x114))(*(int **)(in_ECX + 0xc),0,7,0);
      iVar5 = in_ECX + 0x14;
      if (iVar2 != 0) {
        iVar5 = in_ECX + 0x18;
      }
      (**(code **)(**(int **)(in_ECX + 0xc) + 0xf4))(*(int **)(in_ECX + 0xc),iVar5);
      iVar2 = iVar2 + 1;
    } while (iVar2 < 2);
  }
  if ((*(int *)(in_ECX + 8) != 0) && (*(int *)(in_ECX + 8) != g_pFonts)) {
    CFonts::OnResetDevice();
    return;
  }
  return;
}

/* ---- 100707b0 CSampLogo::OnLostDevice  size=80  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CSampLogo::OnLostDevice(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x10);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
  }
  piVar1 = *(int **)(in_ECX + 0x14);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
  }
  piVar1 = *(int **)(in_ECX + 0x18);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
  }
  *(undefined4 *)(in_ECX + 0x10) = 0;
  *(undefined4 *)(in_ECX + 0x14) = 0;
  *(undefined4 *)(in_ECX + 0x18) = 0;
  if ((*(int *)(in_ECX + 8) != 0) && (*(int *)(in_ECX + 8) != g_pFonts)) {
    CFonts::OnLostDevice();
    *(undefined4 *)(in_ECX + 8) = 0;
  }
  return;
}

