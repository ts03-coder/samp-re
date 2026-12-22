/*
 * Module: gui/HelpDialog (own)
 * Range: 0x10070800-0x10070B30
 * Notes: "SA-MP 0.3.7-R3"
 * Functions: 3
 */

/* ---- 10070800 CSampLogo::CSampLogo  size=49  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CSampLogo::CSampLogo(int param_1)

{
  int in_ECX;
  
  *(int *)(in_ECX + 0xc) = param_1;
  *(undefined4 *)(in_ECX + 4) = 0;
  *(undefined4 *)(in_ECX + 0x10) = 0;
  *(undefined4 *)(in_ECX + 0x18) = 0;
  *(undefined4 *)(in_ECX + 0x14) = 0;
  if (param_1 != 0) {
    *(undefined4 *)(in_ECX + 8) = g_pFonts;
  }
  OnResetDevice();
  return;
}

/* ---- 10070840 CSampLogo::~CSampLogo  size=89  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CSampLogo::~CSampLogo(void)

{
  void *_Memory;
  int in_ECX;
  
  if (*(void **)(in_ECX + 4) != (void *)0x0) {
    crt::Delete(*(void **)(in_ECX + 4));
  }
  if (((*(int *)(in_ECX + 0x10) != 0) || (*(int *)(in_ECX + 0x18) != 0)) ||
     (*(int *)(in_ECX + 0x14) != 0)) {
    OnLostDevice();
  }
  _Memory = *(void **)(in_ECX + 8);
  if ((_Memory != g_pFonts) && (_Memory != (void *)0x0)) {
    CFonts::Destroy();
    crt::Delete(_Memory);
    *(undefined4 *)(in_ECX + 8) = 0;
  }
  return;
}

/* ---- 100708a0 CSampLogo::Draw  size=656  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CSampLogo::Draw(void)

{
  float fVar1;
  float fVar2;
  int *piVar3;
  int in_ECX;
  int iVar4;
  int iVar5;
  float *pfVar6;
  float *pfVar7;
  code *pcStack_a8;
  float afStack_94 [3];
  int iStack_88;
  undefined4 uStack_84;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  int iStack_78;
  int iStack_74;
  float afStack_70 [7];
  float afStack_54 [7];
  float afStack_38 [7];
  float afStack_1c [7];
  
  if ((*(int *)(in_ECX + 8) != 0) && (*(int *)(in_ECX + 4) != 0)) {
    pcStack_a8 = (code *)0x0;
    CFonts::MeasureText(&iStack_78,*(int *)(in_ECX + 4));
    pcStack_a8 = (code *)0x1;
    iVar5 = (_DAT_00c17048 + -0x1e) - iStack_74;
    CFonts::RenderText(0,*(undefined4 *)(in_ECX + 4),0x14,iVar5,iStack_78 + 0x14,
                       _DAT_00c17048 + -0x1e,0xffffffff);
    afStack_94[1] = (float)(iVar5 + -0x67);
    iVar5 = iVar5 + -0x1e;
    iStack_88 = iVar5;
    if (*(int *)(in_ECX + 0x10) != 0) {
      pcStack_a8 = Vertex::Vertex;
      msvc71::VectorConstructorIterator(afStack_70,0x1c,4);
      fVar1 = (float)(int)afStack_94[1];
      afStack_94[0] = 19.5;
      afStack_94[2] = 0.1;
      uStack_84 = 0xffffffff;
      fVar2 = (float)iStack_88;
      iStack_88 = 0x3f800000;
      uStack_80 = 0;
      uStack_7c = 0x3f800000;
      afStack_94[1] = fVar2 + 0.5;
      pfVar6 = afStack_94;
      pfVar7 = afStack_70;
      for (iVar4 = 7; iVar4 != 0; iVar4 = iVar4 + -1) {
        *pfVar7 = *pfVar6;
        pfVar6 = pfVar6 + 1;
        pfVar7 = pfVar7 + 1;
      }
      afStack_94[1] = fVar1 - 0.5;
      uStack_84 = 0xffffffff;
      afStack_94[0] = 19.5;
      afStack_94[2] = 0.1;
      iStack_88 = 0x3f800000;
      uStack_80 = 0;
      uStack_7c = 0;
      pfVar6 = afStack_94;
      pfVar7 = afStack_54;
      for (iVar4 = 7; iVar4 != 0; iVar4 = iVar4 + -1) {
        *pfVar7 = *pfVar6;
        pfVar6 = pfVar6 + 1;
        pfVar7 = pfVar7 + 1;
      }
      afStack_94[1] = fVar2 + 0.5;
      uStack_84 = 0xffffffff;
      afStack_94[0] = 205.5;
      afStack_94[2] = 0.1;
      iStack_88 = 0x3f800000;
      uStack_80 = 0x3f800000;
      uStack_7c = 0x3f800000;
      pfVar6 = afStack_94;
      pfVar7 = afStack_38;
      for (iVar4 = 7; iVar4 != 0; iVar4 = iVar4 + -1) {
        *pfVar7 = *pfVar6;
        pfVar6 = pfVar6 + 1;
        pfVar7 = pfVar7 + 1;
      }
      afStack_94[1] = fVar1 - 0.5;
      uStack_84 = 0xffffffff;
      pcStack_a8 = *(code **)(in_ECX + 0x14);
      afStack_94[0] = 205.5;
      afStack_94[2] = 0.1;
      iStack_88 = 0x3f800000;
      uStack_80 = 0x3f800000;
      uStack_7c = 0;
      pfVar6 = afStack_94;
      pfVar7 = afStack_1c;
      for (iVar4 = 7; iVar4 != 0; iVar4 = iVar4 + -1) {
        *pfVar7 = *pfVar6;
        pfVar6 = pfVar6 + 1;
        pfVar7 = pfVar7 + 1;
      }
      (**(code **)(*(int *)pcStack_a8 + 0x10))();
      (**(code **)(**(int **)(in_ECX + 0x18) + 0x14))(*(int **)(in_ECX + 0x18));
      (**(code **)(**(int **)(in_ECX + 0xc) + 0x114))(*(int **)(in_ECX + 0xc),0,6,2);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0x114))(*(int **)(in_ECX + 0xc),0,5,2);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0x164))(*(int **)(in_ECX + 0xc),0x144);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0x1ac))(*(int **)(in_ECX + 0xc),0);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0x14c))(*(int **)(in_ECX + 0xc),5,2,&pcStack_a8,0x1c);
      (**(code **)(**(int **)(in_ECX + 0x14) + 0x14))(*(int **)(in_ECX + 0x14));
    }
    pcStack_a8 = (code *)0x0;
    piVar3 = (int *)CFonts::MeasureText(afStack_94,&UNK_100ea6cc);
    iStack_78 = *piVar3;
    iStack_74 = piVar3[1];
    pcStack_a8 = (code *)0x1;
    iVar4 = (0xb9 - iStack_78) / 2 + 0x14;
    CFonts::RenderText(0,&UNK_100ea6cc,iVar4,iVar5,iStack_78 + iVar4,iVar5 + iStack_74,0xff27abfa);
  }
  return;
}

