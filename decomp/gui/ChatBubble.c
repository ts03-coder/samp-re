/*
 * Module: gui/ChatBubble (own)
 * Range: 0x10066670-0x10066F00
 * Notes: ctor 0x10066670
 * Functions: 14
 */

/* ---- 10066670 CChatBubble::CChatBubble  size=18  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CChatBubble::CChatBubble(void)

{
  undefined4 *in_ECX;
  int iVar1;
  
  for (iVar1 = 0x11288; iVar1 != 0; iVar1 = iVar1 + -1) {
    *in_ECX = 0;
    in_ECX = in_ECX + 1;
  }
  return;
}

/* ---- 100666a0 CChatBubble::Add  size=182  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CChatBubble::Add(ushort param_1,char *param_2,uint param_3,undefined4 param_4,
                     undefined4 param_5)

{
  undefined4 *puVar1;
  char cVar2;
  char *pcVar3;
  undefined4 uVar4;
  DWORD DVar5;
  int in_ECX;
  int iVar6;
  undefined4 *puVar7;
  
  if (param_1 < 0x3ec) {
    puVar1 = (undefined4 *)((uint)param_1 * 0x118 + in_ECX);
    puVar7 = puVar1;
    for (iVar6 = 0x46; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar7 = 0;
      puVar7 = puVar7 + 1;
    }
    pcVar3 = param_2;
    do {
      cVar2 = *pcVar3;
      pcVar3 = pcVar3 + 1;
    } while (cVar2 != '\0');
    if ((uint)((int)pcVar3 - (int)(param_2 + 1)) < 0x91) {
      iVar6 = (uint)param_1 * 0x118 - (int)param_2;
      do {
        cVar2 = *param_2;
        param_2[iVar6 + 4 + in_ECX] = cVar2;
        param_2 = param_2 + 1;
      } while (cVar2 != '\0');
      uVar4 = util::WordWrap(puVar1 + 1,0x24,0xc);
      puVar1[0x45] = uVar4;
      puVar1[0x43] = param_3 >> 8 | 0xff000000;
      puVar1[0x44] = param_4;
      puVar1[0x42] = param_5;
      DVar5 = GetTickCount();
      puVar1[0x41] = DVar5;
      *puVar1 = 1;
    }
  }
  return;
}

/* ---- 10066760 CChatBubble::Draw  size=424  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CChatBubble::Draw(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  DWORD DVar4;
  int *piVar5;
  int in_ECX;
  uint uVar6;
  int *piVar7;
  float10 fVar8;
  undefined4 local_18;
  undefined4 local_14;
  float local_10;
  undefined4 local_c;
  undefined4 local_8;
  float local_4;
  
  iVar3 = CGame::FindPlayerPed();
  if ((iVar3 != 0) && (g_pNetGame != 0)) {
    iVar3 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
    DVar4 = GetTickCount();
    if (g_1026E8A4 != 0) {
      CLabelRenderer::Begin();
    }
    uVar6 = 0;
    piVar7 = (int *)(in_ECX + 0x104);
    do {
      if (piVar7[-0x41] != 0) {
        if ((uint)(piVar7[1] + *piVar7) < DVar4) {
          piVar7[-0x41] = 0;
        }
        else if ((ushort)uVar6 < 0x3ec) {
          if (*(int *)(iVar3 + 0xfb4 + (uVar6 & 0xffff) * 4) != 0) {
            puVar1 = *(undefined4 **)(iVar3 + 4 + (uVar6 & 0xffff) * 4);
            if (puVar1 == (undefined4 *)0x0) {
              piVar5 = (int *)0x0;
            }
            else {
              piVar5 = (int *)*puVar1;
            }
            if ((*piVar5 != 0) && (*(char *)((int)piVar5 + 0x10a) != '\0')) {
              if (puVar1 == (undefined4 *)0x0) {
                piVar5 = (int *)0x0;
              }
              else {
                piVar5 = (int *)*puVar1;
              }
              if (*piVar5 != 0) {
                fVar8 = (float10)CEntity::GetDistanceFromCamera();
                if (fVar8 < (float10)(float)piVar7[3] != (fVar8 == (float10)(float)piVar7[3])) {
                  CPlayerPed::GetBonePosition(8,&local_c);
                  local_18 = local_c;
                  iVar2 = piVar7[4];
                  local_14 = local_8;
                  local_10 = local_4;
                  fVar8 = (float10)CEntity::GetDistanceFromLocalPlayerPed();
                  local_10 = (float)(((float10)((float)(iVar2 + -1) * 0.0125) + (float10)0.065) *
                                     fVar8 + (float10)((float)(iVar2 + -1) * 0.02) +
                                     (float10)local_10 + (float10)0.2);
                  CLabelRenderer::Draw(&local_18,piVar7 + -0x40,piVar7[2],1,0);
                }
              }
            }
          }
        }
      }
      uVar6 = uVar6 + 1;
      piVar7 = piVar7 + 0x46;
    } while ((int)uVar6 < 0x3ec);
    if (g_1026E8A4 != 0) {
      CLabelRenderer::End();
    }
  }
  return;
}

/* ---- 10066960 CDXUTScrollBar::SetTrackPos  size=29  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTScrollBar::SetTrackPos(undefined4 param_1)

{
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 0x8e) = param_1;
  Cap();
  UpdateThumbRect();
  return;
}

/* ---- 100669a0 CChat::UpdateFontMetrics  size=117  callers=1  [reversed] ----
 * strings: '[19:58:34]'
 */
/* samp-re: reversed */

void CChat::UpdateFontMetrics(void)

{
  int in_ECX;
  int iVar1;
  int iVar2;
  undefined4 uStack_2c;
  undefined *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined1 local_10 [16];
  
  uStack_18 = 0xff000000;
  uStack_1c = 0x420;
  puStack_20 = local_10;
  uStack_24 = 0xffffffff;
  puStack_28 = &DAT_100e6370;
  uStack_2c = 0;
  (**(code **)(*(int *)**(undefined4 **)(in_ECX + 0x63a2) + 0x38))
            ((int *)**(undefined4 **)(in_ECX + 0x63a2));
  *(int *)(in_ECX + 0x63e2) = (int)puStack_20 - (int)puStack_28;
  iVar2 = -1;
  iVar1 = 0;
  (**(code **)(*(int *)**(undefined4 **)(in_ECX + 0x63a2) + 0x38))
            ((int *)**(undefined4 **)(in_ECX + 0x63a2),0,"[19:58:34]",0xffffffff,&uStack_2c,0x420,
             0xff000000);
  *(int *)(in_ECX + 0x63e6) = iVar2 - iVar1;
  return;
}

/* ---- 10066a20 CChat::OnLostDevice  size=83  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CChat::OnLostDevice(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x63be);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *(undefined4 *)(in_ECX + 0x63be) = 0;
  }
  piVar1 = *(int **)(in_ECX + 0x63ba);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *(undefined4 *)(in_ECX + 0x63ba) = 0;
  }
  piVar1 = *(int **)(in_ECX + 0x63b6);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *(undefined4 *)(in_ECX + 0x63b6) = 0;
  }
  return;
}

/* ---- 10066a80 CChat::UpdateScrollBar  size=153  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CChat::UpdateScrollBar(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int *in_ECX;
  
  piVar1 = *(int **)((int)in_ECX + 0x11e);
  if (piVar1 != (int *)0x0) {
    piVar1[2] = 10;
    piVar1[3] = 0x28;
    (**(code **)(*piVar1 + 0x4c))();
    iVar2 = *(int *)((int)in_ECX + 0x63e2);
    piVar1 = *(int **)((int)in_ECX + 0x11e);
    iVar3 = *in_ECX;
    piVar1[4] = 0x14;
    piVar1[5] = (iVar2 + 1) * iVar3 + -0x3c;
    (**(code **)(*piVar1 + 0x4c))();
    CDXUTScrollBar::SetTrackRange(1,100);
    *(int *)(*(int *)((int)in_ECX + 0x11e) + 0x92) = *in_ECX;
    CDXUTScrollBar::Cap();
    CDXUTScrollBar::UpdateThumbRect();
    *(int *)(*(int *)((int)in_ECX + 0x11e) + 0x8e) = 100 - *in_ECX;
    CDXUTScrollBar::Cap();
    CDXUTScrollBar::UpdateThumbRect();
    return;
  }
  return;
}

/* ---- 10066b20 CChat::SetPageSize  size=38  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CChat::SetPageSize(int param_1)

{
  int *in_ECX;
  
  if ((9 < param_1) && (param_1 < 0x65)) {
    *in_ECX = param_1;
    UpdateScrollBar();
    *(undefined4 *)((int)in_ECX + 0x63da) = 1;
  }
  return;
}

/* ---- 10066b50 CChat::PageUp  size=82  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CChat::PageUp(void)

{
  char cVar1;
  int iVar2;
  int *in_ECX;
  
  if ((in_ECX[2] != 0) && (*(int *)((int)in_ECX + 0x11e) != 0)) {
    iVar2 = CGame::Unk_100A0210();
    if (iVar2 == 0) {
      cVar1 = CInput::Unk_100690A0();
      if (cVar1 == '\0') {
        iVar2 = *(int *)(*(int *)((int)in_ECX + 0x11e) + 0x8e) - *in_ECX;
        if (iVar2 < 1) {
          iVar2 = 1;
        }
        CDXUTScrollBar::SetTrackPos(iVar2);
      }
    }
  }
  return;
}

/* ---- 10066bb0 CChat::PageDown  size=91  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CChat::PageDown(void)

{
  char cVar1;
  int iVar2;
  int *in_ECX;
  
  if ((in_ECX[2] != 0) && (*(int *)((int)in_ECX + 0x11e) != 0)) {
    iVar2 = CGame::Unk_100A0210();
    if (iVar2 == 0) {
      cVar1 = CInput::Unk_100690A0();
      if (cVar1 == '\0') {
        iVar2 = *(int *)(*(int *)((int)in_ECX + 0x11e) + 0x8e);
        if (iVar2 == 1) {
          iVar2 = *in_ECX;
        }
        else {
          iVar2 = iVar2 + *in_ECX;
        }
        if (100 < iVar2) {
          iVar2 = 100;
        }
        CDXUTScrollBar::SetTrackPos(iVar2);
      }
    }
  }
  return;
}

/* ---- 10066c10 CChat::ScrollToBottom  size=38  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CChat::ScrollToBottom(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x11e) != 0) {
    *(undefined4 *)(*(int *)(in_ECX + 0x11e) + 0x8e) = 0x5a;
    CDXUTScrollBar::Cap();
    CDXUTScrollBar::UpdateThumbRect();
    return;
  }
  return;
}

/* ---- 10066c40 CChat::Scroll  size=66  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CChat::Scroll(int param_1)

{
  int in_ECX;
  int iStack_4;
  
  if ((*(int *)(in_ECX + 8) != 0) && (*(int *)(in_ECX + 0x11e) != 0)) {
    iStack_4 = in_ECX;
    SystemParametersInfoA(0x68,0,&iStack_4,0);
    CDXUTScrollBar::Scroll(-(iStack_4 * param_1));
  }
  return;
}

/* ---- 10066ca0 CChat::FilterInvalidChars  size=41  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CChat::FilterInvalidChars(char *param_1)

{
  char *pcVar1;
  char cVar2;
  
  cVar2 = *param_1;
  while (cVar2 != '\0') {
    if (('\0' < *param_1) && (*param_1 < ' ')) {
      *param_1 = ' ';
    }
    pcVar1 = param_1 + 1;
    param_1 = param_1 + 1;
    cVar2 = *pcVar1;
  }
  return;
}

/* ---- 10066cf0 CChat::RenderText  size=851  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CChat::RenderText(char *param_1,int param_2,int param_3,int param_4,int param_5,
                      undefined4 param_6)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  char *pcVar4;
  int in_ECX;
  int iVar5;
  undefined4 *puVar6;
  char *pcVar7;
  undefined4 uStack_2cc;
  int *piStack_2c8;
  undefined4 uStack_2c4;
  undefined4 *puStack_2c0;
  int iStack_2bc;
  undefined4 *puStack_2b8;
  undefined4 uStack_2b4;
  undefined4 uStack_2b0;
  int *piStack_2ac;
  undefined4 uStack_2a8;
  undefined4 *puStack_2a4;
  int iStack_2a0;
  undefined4 *puStack_29c;
  undefined4 uStack_298;
  undefined4 uStack_294;
  int *piStack_290;
  undefined4 uStack_28c;
  undefined4 *puStack_288;
  int iStack_284;
  undefined4 *puStack_280;
  undefined4 uStack_27c;
  undefined4 uStack_278;
  int *piStack_274;
  undefined4 uStack_270;
  undefined4 *puStack_26c;
  int iStack_268;
  undefined4 *puStack_264;
  undefined4 uStack_260;
  undefined4 uStack_25c;
  int *piStack_258;
  undefined4 uStack_254;
  undefined1 *puStack_250;
  int iStack_24c;
  undefined4 *puStack_248;
  undefined4 uStack_244;
  undefined4 uStack_240;
  int *piStack_23c;
  undefined4 uStack_238;
  char *pcStack_234;
  char *pcStack_230;
  char local_208;
  undefined4 local_207;
  
  piVar2 = (int *)(*(undefined4 **)(in_ECX + 0x63a2))[2];
  piVar3 = (int *)**(undefined4 **)(in_ECX + 0x63a2);
  pcVar4 = param_1;
  do {
    cVar1 = *pcVar4;
    pcVar4 = pcVar4 + 1;
  } while (cVar1 != '\0');
  if (*(int *)(in_ECX + 8) == 2) {
    puVar6 = &local_207;
    for (iVar5 = 0x7f; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar6 = 0;
      puVar6 = puVar6 + 1;
    }
    *(undefined2 *)puVar6 = 0;
    *(undefined1 *)((int)puVar6 + 2) = 0;
    pcStack_230 = (char *)0x10066d54;
    local_208 = cVar1;
    _strncpy(&local_208,param_1,0x1ff);
    pcStack_230 = &local_208;
    pcStack_234 = (char *)0x10066d5e;
    game::StripColorCodes();
    pcVar7 = &local_208;
    do {
      cVar1 = *pcVar7;
      pcVar7 = pcVar7 + 1;
    } while (cVar1 != '\0');
    iVar5 = (int)pcVar7 - (int)&local_207;
    piStack_290 = piVar2;
    iStack_284 = iVar5;
    piStack_274 = piVar2;
    iStack_268 = iVar5;
    piStack_258 = piVar2;
    iStack_24c = iVar5;
    piStack_23c = piVar2;
    pcStack_230 = (char *)iVar5;
    if (_DAT_00c17044 < 0x501) {
      uStack_238 = *(undefined4 *)(in_ECX + 0x63a6);
      pcStack_234 = &local_208;
      param_3 = param_3 + -1;
      uStack_240 = 0x10066f87;
      (**(code **)(*piVar2 + 0x38))();
      uStack_240 = 0xff000000;
      uStack_244 = 0x120;
      puStack_248 = &param_2;
      uStack_254 = *(undefined4 *)(in_ECX + 0x63a6);
      puStack_250 = &stack0xfffffddc;
      param_3 = param_3 + 2;
      uStack_25c = 0x10066fb1;
      (**(code **)(*piVar2 + 0x38))();
      uStack_25c = 0xff000000;
      param_3 = param_3 + -1;
      uStack_260 = 0x120;
      puStack_264 = &param_2;
      uStack_270 = *(undefined4 *)(in_ECX + 0x63a6);
      puStack_26c = &uStack_240;
      param_2 = param_2 + -1;
      uStack_278 = 0x10066fe0;
      (**(code **)(*piVar2 + 0x38))();
      uStack_278 = 0xff000000;
      uStack_27c = 0x120;
      puStack_280 = &param_2;
      uStack_28c = *(undefined4 *)(in_ECX + 0x63a6);
      puStack_288 = &uStack_25c;
      param_2 = param_2 + 2;
      uStack_294 = 0x1006700a;
      (**(code **)(*piVar2 + 0x38))();
      param_2 = param_2 + -1;
    }
    else {
      param_3 = param_3 + -2;
      uStack_238 = *(undefined4 *)(in_ECX + 0x63a6);
      param_5 = param_5 + -2;
      pcStack_234 = &local_208;
      uStack_240 = 0x10066db7;
      (**(code **)(*piVar2 + 0x38))();
      param_3 = param_3 + 1;
      param_5 = param_5 + 1;
      uStack_240 = 0xff000000;
      param_2 = param_2 + -1;
      uStack_244 = 0x120;
      puStack_248 = &param_2;
      uStack_254 = *(undefined4 *)(in_ECX + 0x63a6);
      puStack_250 = &stack0xfffffddc;
      param_4 = param_4 + -1;
      uStack_25c = 0x10066df4;
      (**(code **)(*piVar2 + 0x38))();
      uStack_25c = 0xff000000;
      param_2 = param_2 + 2;
      uStack_260 = 0x120;
      param_4 = param_4 + 2;
      puStack_264 = &param_2;
      uStack_270 = *(undefined4 *)(in_ECX + 0x63a6);
      puStack_26c = &uStack_240;
      uStack_278 = 0x10066e25;
      (**(code **)(*piVar2 + 0x38))();
      param_2 = param_2 + -1;
      param_4 = param_4 + -1;
      uStack_278 = 0xff000000;
      param_3 = param_3 + 3;
      uStack_27c = 0x120;
      param_5 = param_5 + 3;
      puStack_280 = &param_2;
      puStack_288 = &uStack_25c;
      uStack_28c = *(undefined4 *)(in_ECX + 0x63a6);
      uStack_294 = 0x10066e68;
      (**(code **)(*piVar2 + 0x38))();
      param_3 = param_3 + -1;
      param_5 = param_5 + -1;
      uStack_294 = 0xff000000;
      param_2 = param_2 + -1;
      uStack_298 = 0x120;
      puStack_29c = &param_2;
      uStack_2a8 = *(undefined4 *)(in_ECX + 0x63a6);
      puStack_2a4 = &uStack_278;
      param_4 = param_4 + -1;
      uStack_2b0 = 0x10066ea5;
      piStack_2ac = piVar2;
      iStack_2a0 = iVar5;
      (**(code **)(*piVar2 + 0x38))();
      uStack_2b0 = 0xff000000;
      param_2 = param_2 + 2;
      uStack_2b4 = 0x120;
      param_4 = param_4 + 2;
      puStack_2b8 = &param_2;
      uStack_2c4 = *(undefined4 *)(in_ECX + 0x63a6);
      puStack_2c0 = &uStack_294;
      uStack_2cc = 0x10066ed6;
      piStack_2c8 = piVar2;
      iStack_2bc = iVar5;
      (**(code **)(*piVar2 + 0x38))();
      param_3 = param_3 + -1;
      uStack_2cc = 0xff000000;
      param_5 = param_5 + -1;
      param_2 = param_2 + -3;
      param_4 = param_4 + -3;
      (**(code **)(*piVar2 + 0x38))
                (piVar2,*(undefined4 *)(in_ECX + 0x63a6),&uStack_2b0,iVar5,&param_2,0x120);
      param_2 = param_2 + 4;
      param_4 = param_4 + 4;
      (**(code **)(*piVar2 + 0x38))
                (piVar2,*(undefined4 *)(in_ECX + 0x63a6),&uStack_2cc,iVar5,&param_2,0x120,0xff000000
                );
      param_2 = param_2 + -2;
      param_4 = param_4 + -2;
    }
  }
  pcStack_234 = param_1;
  uStack_238 = *(undefined4 *)(in_ECX + 0x63a6);
  uStack_240 = 0x1006703a;
  piStack_23c = piVar3;
  pcStack_230 = (char *)((int)pcVar4 - (int)(param_1 + 1));
  (**(code **)(*piVar3 + 0x38))();
  return;
}

