/*
 * Module: gui/SpawnScreen (own)
 * Range: 0x1006A500-0x1006B100
 * Notes: "Progress", "%.0f%%", ctor 0x1006A860
 * Functions: 14
 */

/* ---- 1006a500 CPtrArray::RemoveAt  size=33  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CPtrArray::RemoveAt(uint param_1)

{
  int *in_ECX;
  
  if ((uint)in_ECX[1] <= param_1) {
    return 0;
  }
  *(undefined4 *)(*in_ECX + param_1 * 4) = 0;
  Trim();
  return 1;
}

/* ---- 1006a530 CDownloadWindow::Clear  size=63  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDownloadWindow::Clear(void)

{
  int iVar1;
  void *_Memory;
  int *in_ECX;
  uint uVar2;
  
  iVar1 = in_ECX[1];
  uVar2 = 0;
  if (0 < iVar1) {
    do {
      if ((uVar2 < (uint)in_ECX[1]) &&
         (_Memory = *(void **)(*in_ECX + uVar2 * 4), _Memory != (void *)0x0)) {
        crt::free(_Memory);
        CPtrArray::RemoveAt(uVar2);
      }
      uVar2 = uVar2 + 1;
    } while ((int)uVar2 < iVar1);
  }
  CDXUTListBox::RemoveAllItems();
  return;
}

/* ---- 1006a570 CDownloadWindow::UpdateEntry  size=727  callers=5  [reversed] ----
 * strings: 'Model'; 'Texture'; '%.0f%%'; '{CC8888}(%d) %.16s..'; '{CC8888}Error(%d) %d/%d'; '{77AA77}%.0f%%'; 'Updating models.. [%d/%d] (%.2f KB/s)'
 */
/* samp-re: reversed */

void CDownloadWindow::UpdateEntry
               (char param_1,undefined4 param_2,char param_3,int param_4,undefined4 param_5,
               undefined4 param_6,int param_7)

{
  char cVar1;
  int iVar2;
  float fVar3;
  uint uVar4;
  int *piVar5;
  int iVar6;
  int *in_ECX;
  char *pcVar7;
  char *pcVar8;
  double dVar9;
  float local_90;
  char local_88 [68];
  char local_44 [68];
  
  uVar4 = FindEntry();
  if (uVar4 == 0xffffffff) {
    piVar5 = SampCalloc(1,0x12);
    *(char *)(piVar5 + 1) = param_1;
    *(undefined4 *)((int)piVar5 + 5) = param_2;
    *(char *)((int)piVar5 + 9) = param_3;
    *(int *)((int)piVar5 + 10) = param_4;
    *(undefined4 *)((int)piVar5 + 0xe) = param_5;
    if (param_1 == '\x01') {
      pcVar7 = "Model";
    }
    else {
      pcVar7 = "Texture";
    }
    __snprintf(local_88,0x40,pcVar7);
    CDXUTListBox::AddItem(local_88,0xffffffff,0xffffffff);
    *piVar5 = in_ECX[1];
    CPtrArray::Add();
    __snprintf(local_88,0x40,"0x%X");
    CDXUTListBox::SetItemColumn(*piVar5,0,local_88);
    CDXUTListBox::SelectItem();
    iVar6 = CDXUTListBox::GetItem();
    *(undefined1 *)(iVar6 + 0x29d) = 1;
    iVar6 = param_4;
  }
  else {
    if (uVar4 < (uint)in_ECX[1]) {
      piVar5 = *(int **)(*in_ECX + uVar4 * 4);
    }
    else {
      piVar5 = (int *)0x0;
    }
    *(char *)((int)piVar5 + 9) = param_3;
    iVar6 = param_4 - *(int *)((int)piVar5 + 10);
    *(int *)((int)piVar5 + 10) = param_4;
  }
  local_90 = 0.0;
  if ((param_4 != 0) && (iVar2 = *(int *)((int)piVar5 + 0xe), iVar2 != 0)) {
    fVar3 = (float)param_4;
    if (param_4 < 0) {
      fVar3 = fVar3 + 4.2949673e+09;
    }
    local_90 = (float)iVar2;
    if (iVar2 < 0) {
      local_90 = local_90 + 4.2949673e+09;
    }
    local_90 = (fVar3 * 100.0) / local_90;
  }
  in_ECX[0x96] = in_ECX[0x96] + iVar6;
  iVar6 = RakNet::GetTime();
  if (1000 < iVar6 - in_ECX[0x95]) {
    iVar6 = RakNet::GetTime();
    in_ECX[0x95] = iVar6;
    iVar6 = in_ECX[0x96];
    in_ECX[0x97] = 0;
    if (iVar6 != 0) {
      fVar3 = (float)iVar6;
      if (iVar6 < 0) {
        fVar3 = fVar3 + 4.2949673e+09;
      }
      in_ECX[0x97] = (int)(fVar3 * 0.0009765625);
    }
    in_ECX[0x96] = 0;
  }
  if (param_3 == '\0') {
    __snprintf(local_88,0x40,"0%%");
    goto LAB_1006a7e0;
  }
  if (param_3 == '\x01') {
    dVar9 = (double)local_90;
    pcVar7 = "%.0f%%";
  }
  else if (param_3 == '\x03') {
    if (param_7 == 0) {
      __snprintf(local_88,0x40,"{CC8888}Error(%d) %d/%d",param_6,*(undefined4 *)((int)piVar5 + 10),
                 *(undefined4 *)((int)piVar5 + 0xe));
      goto LAB_1006a7e0;
    }
    dVar9 = (double)CONCAT44(param_7,param_6);
    pcVar7 = "{CC8888}(%d) %.16s..";
  }
  else {
    if (param_3 != '\x04') goto LAB_1006a7e0;
    dVar9 = (double)local_90;
    pcVar7 = "{77AA77}%.0f%%";
    in_ECX[0x93] = in_ECX[0x93] + 1;
  }
  __snprintf(local_88,0x40,pcVar7,dVar9);
LAB_1006a7e0:
  CDXUTListBox::SetItemColumn(*piVar5,1,local_88);
  if (0 < in_ECX[0x94]) {
    __snprintf(local_44,0x40,"Updating models.. [%d/%d] (%.2f KB/s)",in_ECX[0x93],in_ECX[0x94],
               (double)(float)in_ECX[0x97]);
    pcVar7 = local_44;
    pcVar8 = (char *)(in_ECX[10] + 0x16);
    do {
      cVar1 = *pcVar7;
      pcVar7 = pcVar7 + 1;
      *pcVar8 = cVar1;
      pcVar8 = pcVar8 + 1;
    } while (cVar1 != '\0');
  }
  return;
}

/* ---- 1006a850 CPtrArray::Destroy  size=8  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CPtrArray::Destroy(void)

{
  SetSize(0);
  return;
}

/* ---- 1006a860 CDownloadWindow::CDownloadWindow  size=243  callers=1  [reversed] ----
 * strings: 'Progress'
 */
/* samp-re: reversed */

void CDownloadWindow::CDownloadWindow(undefined4 param_1)

{
  undefined4 uVar1;
  undefined4 *in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e4178;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  *in_ECX = 0;
  in_ECX[1] = 0;
  in_ECX[2] = param_1;
  in_ECX[10] = 0;
  in_ECX[0xc] = 0;
  in_ECX[5] = 0x280;
  in_ECX[6] = 300;
  in_ECX[7] = 0xd2;
  in_ECX[8] = 0x1e;
  in_ECX[0xd] = 3;
  in_ECX[0xe] = 0x65707954;
  *(undefined1 *)(in_ECX + 0xf) = 0;
  *(undefined2 *)((int)in_ECX + 0xb9) = 0x4449;
  *(undefined1 *)((int)in_ECX + 0xbb) = 0;
  builtin_strncpy((char *)((int)in_ECX + 0x13a),"Prog",4);
  builtin_strncpy((char *)((int)in_ECX + 0x13e),"ress",4);
  local_4 = 0;
  *(undefined1 *)((int)in_ECX + 0x142) = 0;
  in_ECX[0x8f] = 0xb4;
  in_ECX[0x90] = 0xdc;
  in_ECX[0x93] = 0;
  in_ECX[0x94] = 0xffffffff;
  uVar1 = RakNet::GetTime();
  in_ECX[0x97] = 0;
  in_ECX[0x96] = 0;
  in_ECX[0x95] = uVar1;
  ExceptionList = local_c;
  return;
}

/* ---- 1006a960 CDownloadWindow::Hide  size=44  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDownloadWindow::Hide(void)

{
  int in_ECX;
  
  *(undefined1 *)(*(int *)(in_ECX + 0x28) + 0x13) = 0;
  *(undefined4 *)(in_ECX + 0x30) = 0;
  Clear();
  *(undefined4 *)(in_ECX + 0x24c) = 0;
  *(undefined4 *)(in_ECX + 0x250) = 0xffffffff;
  return;
}

/* ---- 1006a990 CFonts::Destroy  size=103  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CFonts::Destroy(void)

{
  int *piVar1;
  int *in_ECX;
  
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
  return;
}

/* ---- 1006aa10 CFonts::OnLostDevice  size=58  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CFonts::OnLostDevice(void)

{
  undefined4 *in_ECX;
  
  (**(code **)(*(int *)*in_ECX + 0x40))((int *)*in_ECX);
  (**(code **)(*(int *)in_ECX[1] + 0x40))((int *)in_ECX[1]);
  (**(code **)(*(int *)in_ECX[2] + 0x40))((int *)in_ECX[2]);
  (**(code **)(*(int *)in_ECX[3] + 0x40))((int *)in_ECX[3]);
  (**(code **)(*(int *)in_ECX[5] + 0x30))((int *)in_ECX[5]);
  (**(code **)(*(int *)in_ECX[4] + 0x40))((int *)in_ECX[4]);
  return;
}

/* ---- 1006aa50 CFonts::OnResetDevice  size=58  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CFonts::OnResetDevice(void)

{
  undefined4 *in_ECX;
  
  (**(code **)(*(int *)*in_ECX + 0x44))((int *)*in_ECX);
  (**(code **)(*(int *)in_ECX[1] + 0x44))((int *)in_ECX[1]);
  (**(code **)(*(int *)in_ECX[2] + 0x44))((int *)in_ECX[2]);
  (**(code **)(*(int *)in_ECX[3] + 0x44))((int *)in_ECX[3]);
  (**(code **)(*(int *)in_ECX[5] + 0x34))((int *)in_ECX[5]);
  (**(code **)(*(int *)in_ECX[4] + 0x44))((int *)in_ECX[4]);
  return;
}

/* ---- 1006aa90 CFonts::MeasureText  size=162  callers=6  [reversed] ----
 */
/* samp-re: reversed */

void CFonts::MeasureText(undefined4 *param_1,char *param_2,uint param_3)

{
  char cVar1;
  char *pcVar2;
  undefined4 *in_ECX;
  int *unaff_EBP;
  int unaff_EDI;
  int iVar3;
  undefined1 local_10 [16];
  
  pcVar2 = param_2;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  if (100000 < (uint)((int)pcVar2 - (int)(param_2 + 1))) {
    param_1[1] = 0;
    *param_1 = 0;
    return;
  }
  pcVar2 = (char *)in_ECX[7];
  do {
    cVar1 = *param_2;
    param_2 = param_2 + 1;
    *pcVar2 = cVar1;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  game::StripColorCodes(in_ECX[7]);
  iVar3 = -0x1000000;
  (**(code **)(*(int *)*in_ECX + 0x38))((int *)*in_ECX,0,in_ECX[7],0xffffffff);
  *unaff_EBP = iVar3 - (int)local_10;
  unaff_EBP[1] = unaff_EDI - (param_3 | 0x400);
  return;
}

/* ---- 1006ab40 CFonts::MeasureSmallText  size=163  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void CFonts::MeasureSmallText(undefined4 *param_1,char *param_2,uint param_3)

{
  char cVar1;
  char *pcVar2;
  int in_ECX;
  int *unaff_EBP;
  int unaff_EDI;
  int iVar3;
  undefined1 local_10 [16];
  
  pcVar2 = param_2;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  if (100000 < (uint)((int)pcVar2 - (int)(param_2 + 1))) {
    param_1[1] = 0;
    *param_1 = 0;
    return;
  }
  pcVar2 = *(char **)(in_ECX + 0x1c);
  do {
    cVar1 = *param_2;
    param_2 = param_2 + 1;
    *pcVar2 = cVar1;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  game::StripColorCodes(*(undefined4 *)(in_ECX + 0x1c));
  iVar3 = -0x1000000;
  (**(code **)(**(int **)(in_ECX + 4) + 0x38))
            (*(int **)(in_ECX + 4),0,*(undefined4 *)(in_ECX + 0x1c),0xffffffff);
  *unaff_EBP = iVar3 - (int)local_10;
  unaff_EBP[1] = unaff_EDI - (param_3 | 0x400);
  return;
}

/* ---- 1006abf0 CFonts::RenderText  size=384  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CFonts::RenderText(int *param_1,char *param_2,int param_3,int param_4,undefined4 param_5,
                       undefined4 param_6,undefined4 param_7,int param_8)

{
  char cVar1;
  char *pcVar2;
  undefined4 *in_ECX;
  char *pcVar3;
  int iVar4;
  int *piStack_48;
  undefined4 uStack_44;
  int iStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  int *piStack_30;
  int *piStack_2c;
  int *piStack_28;
  char *pcStack_24;
  undefined4 *puStack_20;
  undefined4 *puStack_1c;
  int *piStack_18;
  
  if ((param_2 != (char *)0x0) && (*param_2 != '\0')) {
    if (param_1 == (int *)0x0) {
      param_1 = (int *)in_ECX[5];
      puStack_1c = (undefined4 *)0x1006ac2e;
      piStack_18 = param_1;
      (**(code **)(*param_1 + 0x20))();
    }
    if (param_8 != 0) {
      pcVar2 = param_2;
      do {
        cVar1 = *pcVar2;
        pcVar2 = pcVar2 + 1;
      } while (cVar1 != '\0');
      if (100000 < (uint)((int)pcVar2 - (int)(param_2 + 1))) {
        return;
      }
      pcVar2 = (char *)in_ECX[7];
      pcVar3 = param_2;
      do {
        cVar1 = *pcVar3;
        pcVar3 = pcVar3 + 1;
        *pcVar2 = cVar1;
        pcVar2 = pcVar2 + 1;
      } while (cVar1 != '\0');
      piStack_18 = (int *)in_ECX[7];
      puStack_1c = (undefined4 *)0x1006ac74;
      game::StripColorCodes();
      piStack_28 = (int *)in_ECX[7];
      pcVar2 = (char *)piStack_28;
      do {
        cVar1 = *pcVar2;
        pcVar2 = pcVar2 + 1;
      } while (cVar1 != '\0');
      piStack_18 = (int *)0xff000000;
      puStack_1c = (undefined4 *)0x100;
      iVar4 = (int)pcVar2 - (int)((int)piStack_28 + 1);
      puStack_20 = &param_3;
      param_4 = param_4 + -1;
      piStack_30 = (int *)in_ECX[2];
      uStack_34 = 0x1006acad;
      piStack_2c = param_1;
      pcStack_24 = (char *)iVar4;
      (**(code **)(*piStack_30 + 0x38))();
      uStack_34 = 0xff000000;
      uStack_38 = 0x100;
      puStack_3c = &stack0xfffffff0;
      uStack_44 = in_ECX[7];
      piStack_48 = param_1;
      iStack_40 = iVar4;
      (**(code **)(*(int *)in_ECX[2] + 0x38))((int *)in_ECX[2]);
      piStack_28 = (int *)((int)piStack_28 + -1);
      piStack_2c = (int *)((int)piStack_2c + -1);
      (**(code **)(*(int *)in_ECX[2] + 0x38))
                ((int *)in_ECX[2],param_1,in_ECX[7],iVar4,&piStack_2c,0x100,0xff000000);
      piStack_48 = (int *)((int)piStack_48 + 2);
      (**(code **)(*(int *)in_ECX[2] + 0x38))
                ((int *)in_ECX[2],param_1,in_ECX[7],iVar4,&piStack_48,0x100,0xff000000);
      param_3 = param_3 + -1;
    }
    piStack_2c = (int *)*in_ECX;
    piStack_18 = (int *)0x100;
    puStack_1c = &param_3;
    puStack_20 = (undefined4 *)0xffffffff;
    pcStack_24 = param_2;
    piStack_30 = (int *)0x1006ad5b;
    piStack_28 = param_1;
    (**(code **)(*piStack_2c + 0x38))();
    if (puStack_20 != (undefined4 *)0x0) {
      uStack_34 = 0x1006ad69;
      piStack_30 = param_1;
      (**(code **)(*param_1 + 0x2c))();
    }
  }
  return;
}

/* ---- 1006ad70 CFonts::RenderSmallText  size=365  callers=6  [reversed] ----
 */
/* samp-re: reversed */

void CFonts::RenderSmallText
               (int *param_1,char *param_2,int param_3,int param_4,undefined4 param_5,
               undefined4 param_6,undefined4 param_7,undefined4 param_8,int param_9)

{
  char cVar1;
  undefined4 uVar2;
  char *pcVar3;
  int in_ECX;
  char *pcVar4;
  int iVar5;
  int *piStack_48;
  undefined4 uStack_44;
  int iStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_38;
  int *piStack_34;
  int *piStack_30;
  int *piStack_2c;
  char *pcStack_28;
  int iStack_24;
  undefined4 *puStack_20;
  undefined4 uStack_1c;
  int *piStack_18;
  
  if ((param_2 != (char *)0x0) && (*param_2 != '\0')) {
    if (param_1 == (int *)0x0) {
      param_1 = *(int **)(in_ECX + 0x14);
      uStack_1c = 0x1006adae;
      piStack_18 = param_1;
      (**(code **)(*param_1 + 0x20))();
    }
    uVar2 = param_7;
    if (param_9 != 0) {
      pcVar3 = param_2;
      do {
        cVar1 = *pcVar3;
        pcVar3 = pcVar3 + 1;
      } while (cVar1 != '\0');
      if (100000 < (uint)((int)pcVar3 - (int)(param_2 + 1))) {
        return;
      }
      pcVar3 = *(char **)(in_ECX + 0x1c);
      pcVar4 = param_2;
      do {
        cVar1 = *pcVar4;
        pcVar4 = pcVar4 + 1;
        *pcVar3 = cVar1;
        pcVar3 = pcVar3 + 1;
      } while (cVar1 != '\0');
      piStack_18 = *(int **)(in_ECX + 0x1c);
      uStack_1c = 0x1006adf3;
      game::StripColorCodes();
      pcVar4 = *(char **)(in_ECX + 0x1c);
      pcVar3 = pcVar4 + 1;
      do {
        cVar1 = *pcVar4;
        pcVar4 = pcVar4 + 1;
      } while (cVar1 != '\0');
      piStack_18 = (int *)0xff000000;
      uStack_1c = uVar2;
      iVar5 = (int)pcVar4 - (int)pcVar3;
      piStack_30 = *(int **)(in_ECX + 0xc);
      puStack_20 = &param_3;
      pcStack_28 = *(char **)(in_ECX + 0x1c);
      param_4 = param_4 + -1;
      piStack_34 = (int *)0x1006ae2c;
      piStack_2c = param_1;
      iStack_24 = iVar5;
      (**(code **)(*piStack_30 + 0x38))();
      piStack_34 = (int *)0xff000000;
      uStack_38 = uVar2;
      puStack_3c = &stack0xfffffff0;
      uStack_44 = *(undefined4 *)(in_ECX + 0x1c);
      piStack_48 = param_1;
      iStack_40 = iVar5;
      (**(code **)(**(int **)(in_ECX + 0xc) + 0x38))(*(int **)(in_ECX + 0xc));
      pcStack_28 = (char *)((int)pcStack_28 + -1);
      piStack_2c = (int *)((int)piStack_2c + -1);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0x38))
                (*(int **)(in_ECX + 0xc),param_1,*(undefined4 *)(in_ECX + 0x1c),iVar5,&piStack_2c,
                 uVar2,0xff000000);
      piStack_48 = (int *)((int)piStack_48 + 2);
      (**(code **)(**(int **)(in_ECX + 0xc) + 0x38))
                (*(int **)(in_ECX + 0xc),param_1,*(undefined4 *)(in_ECX + 0x1c),iVar5,&piStack_48,
                 uVar2,0xff000000);
      param_3 = param_3 + -1;
    }
    piStack_30 = *(int **)(in_ECX + 4);
    piStack_18 = (int *)param_8;
    uStack_1c = uVar2;
    puStack_20 = &param_3;
    iStack_24 = 0xffffffff;
    pcStack_28 = param_2;
    piStack_34 = (int *)0x1006aec7;
    piStack_2c = param_1;
    (**(code **)(*piStack_30 + 0x38))();
    if (puStack_20 != (undefined4 *)0x0) {
      uStack_38 = 0x1006aed5;
      piStack_34 = param_1;
      (**(code **)(*param_1 + 0x2c))();
    }
  }
  return;
}

/* ---- 1006aee0 CFonts::DrawLabel  size=369  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CFonts::DrawLabel(char *param_1)

{
  char cVar1;
  int *piVar2;
  char *pcVar3;
  int in_ECX;
  int iVar4;
  undefined4 uVar5;
  int iStack_70;
  int *piStack_6c;
  int *piStack_68;
  undefined4 uStack_64;
  int iStack_60;
  int *piStack_5c;
  undefined4 uStack_58;
  int iStack_54;
  int *piStack_50;
  int *piStack_4c;
  undefined4 uStack_48;
  int iStack_44;
  int *piStack_40;
  undefined4 uStack_3c;
  int iStack_38;
  int *piStack_34;
  int *piStack_30;
  char *pcStack_2c;
  int iStack_28;
  int iStack_1c;
  
  if ((param_1 != (char *)0x0) && (*param_1 != '\0')) {
    piVar2 = *(int **)(in_ECX + 0x14);
    (**(code **)(*piVar2 + 0x20))();
    pcVar3 = param_1;
    do {
      cVar1 = *pcVar3;
      pcVar3 = pcVar3 + 1;
    } while (cVar1 != '\0');
    if ((uint)((int)pcVar3 - (int)(param_1 + 1)) < 0x186a1) {
      pcVar3 = *(char **)(in_ECX + 0x1c);
      do {
        cVar1 = *param_1;
        param_1 = param_1 + 1;
        *pcVar3 = cVar1;
        pcVar3 = pcVar3 + 1;
      } while (cVar1 != '\0');
      iStack_1c = *(int *)(in_ECX + 0x1c);
      game::StripColorCodes();
      pcStack_2c = *(char **)(in_ECX + 0x1c);
      pcVar3 = pcStack_2c;
      do {
        cVar1 = *pcVar3;
        pcVar3 = pcVar3 + 1;
      } while (cVar1 != '\0');
      iStack_1c = -0x4b0f111c;
      iVar4 = (int)pcVar3 - (int)(pcStack_2c + 1);
      piStack_34 = *(int **)(in_ECX + 0x10);
      iStack_38 = 0x1006af7f;
      piStack_30 = piVar2;
      iStack_28 = iVar4;
      (**(code **)(*piStack_34 + 0x38))();
      iStack_38 = -0x4b0f111c;
      uStack_3c = 0x105;
      piStack_40 = &iStack_1c;
      uStack_48 = *(undefined4 *)(in_ECX + 0x1c);
      iStack_1c = iStack_1c + 2;
      piStack_50 = *(int **)(in_ECX + 0x10);
      iStack_54 = 0x1006afb6;
      piStack_4c = piVar2;
      iStack_44 = iVar4;
      (**(code **)(*piStack_50 + 0x38))();
      iStack_54 = -0x4b0f111c;
      uStack_58 = 0x105;
      piStack_5c = &iStack_38;
      uStack_64 = *(undefined4 *)(in_ECX + 0x1c);
      piStack_34 = (int *)((int)piStack_34 + 2);
      iStack_38 = iStack_38 + -2;
      piStack_6c = *(int **)(in_ECX + 0x10);
      iStack_70 = 0x1006afe8;
      piStack_68 = piVar2;
      iStack_60 = iVar4;
      (**(code **)(*piStack_6c + 0x38))();
      iStack_70 = -0x4b0f111c;
      uVar5 = 0x105;
      iStack_54 = iStack_54 + -2;
      piStack_50 = (int *)((int)piStack_50 + -2);
      (**(code **)(**(int **)(in_ECX + 0x10) + 0x38))
                (*(int **)(in_ECX + 0x10),piVar2,*(undefined4 *)(in_ECX + 0x1c),iVar4,&iStack_54,
                 0x105);
      iStack_70 = iStack_70 + 2;
      (**(code **)(**(int **)(in_ECX + 0x10) + 0x38))
                (*(int **)(in_ECX + 0x10),piVar2,uVar5,0xffffffff,&iStack_70,0x105,iStack_60);
      (**(code **)(*piVar2 + 0x2c))(piVar2);
    }
  }
  return;
}

