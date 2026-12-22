/*
 * Module: gui/Dialog (own)
 * Range: 0x1006ED30-0x10070190
 * Notes: "BUTTON1/BUTTON2", RPC ShowDialog
 * Functions: 18
 */

/* ---- 1006ed30 CDialog::CDialog  size=73  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDialog::CDialog(undefined4 param_1)

{
  undefined4 *in_ECX;
  int iVar1;
  undefined4 *puVar2;
  
  *in_ECX = param_1;
  in_ECX[7] = 0;
  in_ECX[10] = 0;
  in_ECX[0xd] = 0;
  in_ECX[0xc] = 0;
  in_ECX[0xb] = 0;
  in_ECX[3] = 600;
  in_ECX[4] = 300;
  in_ECX[5] = 100;
  in_ECX[6] = 0x1e;
  puVar2 = (undefined4 *)((int)in_ECX + 0x89);
  for (iVar1 = 0x81; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  return;
}

/* ---- 1006ed80 CDialog::MsgProc  size=32  callers=1  [reversed] ----
 */
/* samp-re: reversed */

bool CDialog::MsgProc(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  
  cVar1 = CDXUTIMEEditBox::StaticMsgProc(param_1,param_2,param_3);
  return cVar1 != '\0';
}

/* ---- 1006eda0 CDialog::Unk_1006EDA0  size=15  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 CDialog::Unk_1006EDA0(void)

{
  DWORD DVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x24) == 0) {
    return 0;
  }
  if ((DAT_1014392b == '\0') && (g_10141556 == '\0')) {
    DVar1 = GetTickCount();
    return CONCAT31((int3)(DVar1 - _g_10141558 >> 8),(int)(DVar1 - _g_10141558) < 300);
  }
  return CONCAT31((int3)((uint)*(int *)(in_ECX + 0x24) >> 8),1);
}

/* ---- 1006edb0 CDialog::UpdateRects  size=428  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CDialog::UpdateRects(void)

{
  undefined4 uVar1;
  char cVar2;
  int iVar3;
  int *piVar4;
  int in_ECX;
  int iVar5;
  int iVar6;
  tagRECT local_10;
  
  iVar6 = *(int *)(in_ECX + 0x14) * 2 + 0x1e;
  if (*(int *)(in_ECX + 0xc) < iVar6) {
    *(int *)(in_ECX + 0xc) = iVar6;
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x10);
  iVar6 = *(int *)(in_ECX + 0x1c);
  *(undefined4 *)(iVar6 + 0x11e) = *(undefined4 *)(in_ECX + 0xc);
  *(undefined4 *)(iVar6 + 0x122) = uVar1;
  GetClientRect(_DAT_00c97c1c,&local_10);
  iVar5 = local_10.right / 2 - *(int *)(in_ECX + 0xc) / 2;
  iVar6 = *(int *)(in_ECX + 0x1c);
  iVar3 = local_10.bottom / 2 - *(int *)(in_ECX + 0x10) / 2;
  *(int *)(in_ECX + 4) = iVar5;
  *(int *)(in_ECX + 8) = iVar3;
  *(int *)(iVar6 + 0x116) = iVar5;
  *(int *)(iVar6 + 0x11a) = iVar3;
  iVar6 = *(int *)(in_ECX + 0x10) - *(int *)(*(int *)(in_ECX + 0x1c) + 0x126);
  piVar4 = (int *)CDXUTDialog::GetControlOfType(0x15,0);
  cVar2 = (**(code **)(*piVar4 + 0x44))();
  if (cVar2 == '\0') {
    piVar4 = (int *)CDXUTDialog::GetControlOfType(0x14,0);
    iVar3 = *(int *)(in_ECX + 0x18);
    piVar4[2] = *(int *)(in_ECX + 0xc) / 2 - *(int *)(in_ECX + 0x14) / 2;
    piVar4[3] = (iVar6 - iVar3) + -5;
    (**(code **)(*piVar4 + 0x4c))();
  }
  else {
    piVar4 = (int *)CDXUTDialog::GetControlOfType(0x14,0);
    iVar3 = *(int *)(in_ECX + 0x18);
    piVar4[2] = (*(int *)(in_ECX + 0xc) / 2 - *(int *)(in_ECX + 0x14)) + -10;
    piVar4[3] = (iVar6 - iVar3) + -5;
    (**(code **)(*piVar4 + 0x4c))();
    piVar4 = (int *)CDXUTDialog::GetControlOfType(0x15,0);
    iVar3 = *(int *)(in_ECX + 0x18);
    piVar4[2] = *(int *)(in_ECX + 0xc) / 2 + 10;
    piVar4[3] = (iVar6 - iVar3) + -5;
    (**(code **)(*piVar4 + 0x4c))();
  }
  CDXUTDialog::GetFont(0);
  iVar5 = FUN_100c7c84();
  piVar4 = *(int **)(in_ECX + 0x24);
  iVar3 = *(int *)(in_ECX + 0xc);
  piVar4[5] = 0xe - iVar5;
  piVar4[4] = iVar3 + -10;
  (**(code **)(*piVar4 + 0x4c))();
  CDXUTDialog::GetFont(0);
  iVar5 = FUN_100c7c84();
  iVar3 = *(int *)(in_ECX + 0x18);
  piVar4 = *(int **)(in_ECX + 0x24);
  piVar4[2] = 5;
  piVar4[3] = ((iVar6 - iVar5) - iVar3) + -0x18;
  (**(code **)(*piVar4 + 0x4c))();
  return;
}

/* ---- 1006ef60 CDialog::GetRect  size=36  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDialog::GetRect(int *param_1)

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

/* ---- 1006ef90 CDialog::GetTextWidth  size=177  callers=2  [reversed] ----
 */
/* samp-re: reversed */

int CDialog::GetTextWidth(char *param_1)

{
  char cVar1;
  int *piVar2;
  int iVar3;
  char *pcVar4;
  undefined4 *puVar5;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  int local_88;
  char local_84 [132];
  
  iVar3 = CDXUTDialog::GetFont(1);
  piVar2 = *(int **)(iVar3 + 0x104);
  local_98 = 0;
  local_94 = 0;
  local_90 = 0;
  local_8c = 0;
  if (param_1 != (char *)0x0) {
    pcVar4 = param_1;
    do {
      cVar1 = *pcVar4;
      pcVar4 = pcVar4 + 1;
    } while (cVar1 != '\0');
    local_88 = (int)pcVar4 - (int)(param_1 + 1);
    if ((local_88 != 0) && (piVar2 != (int *)0x0)) {
      iVar3 = -(int)param_1;
      do {
        cVar1 = *param_1;
        param_1[(int)(local_84 + iVar3)] = cVar1;
        param_1 = param_1 + 1;
      } while (cVar1 != '\0');
      game::StripColorCodes(local_84);
      puVar5 = &local_98;
      pcVar4 = local_84;
      (**(code **)(*piVar2 + 0x38))(piVar2,0,pcVar4,0xffffffff,puVar5,0x540,0xffffffff);
      return (int)puVar5 - (int)pcVar4;
    }
  }
  return -1;
}

/* ---- 1006f050 CDialog::GetFontHeight  size=17  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDialog::GetFontHeight(void)

{
  int iVar1;
  
  iVar1 = CDXUTDialog::GetFont(1);
  return *(undefined4 *)(iVar1 + 0x108);
}

/* ---- 1006f070 DialogNextColumn  size=93  callers=1  [reversed] ----
 */
/* samp-re: reversed */

char * DialogNextColumn(char *param_1,int param_2,int param_3)

{
  char *pcVar1;
  char cVar2;
  int iVar3;
  
  cVar2 = *param_1;
  while (cVar2 == '\t') {
    pcVar1 = param_1 + 1;
    param_1 = param_1 + 1;
    cVar2 = *pcVar1;
  }
  iVar3 = 0;
  cVar2 = *param_1;
  while ((((cVar2 != '\0' && (iVar3 < param_3)) && (cVar2 != '\n')) && (cVar2 != '\t'))) {
    *(char *)(iVar3 + param_2) = cVar2;
    pcVar1 = param_1 + 1;
    iVar3 = iVar3 + 1;
    param_1 = param_1 + 1;
    cVar2 = *pcVar1;
  }
  *(undefined1 *)(iVar3 + param_2) = 0;
  if ((*param_1 == '\0') || (*param_1 == '\n')) {
    param_1 = (char *)0x0;
  }
  return param_1;
}

/* ---- 1006f0d0 DialogNextLine  size=59  callers=2  [reversed] ----
 */
/* samp-re: reversed */

uint DialogNextLine(char *param_1,int param_2,int param_3)

{
  char *pcVar1;
  char cVar2;
  int iVar3;
  
  iVar3 = 0;
  cVar2 = *param_1;
  while (((cVar2 != '\0' && (iVar3 < param_3)) && (cVar2 != '\n'))) {
    *(char *)(iVar3 + param_2) = cVar2;
    pcVar1 = param_1 + 1;
    iVar3 = iVar3 + 1;
    param_1 = param_1 + 1;
    cVar2 = *pcVar1;
  }
  *(undefined1 *)(iVar3 + param_2) = 0;
  return -(uint)(*param_1 != '\0') & (uint)param_1;
}

/* ---- 1006f110 CDialog::Hide  size=34  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CDialog::Hide(void)

{
  int in_ECX;
  
  CGame::Unk_1009FFE0(0,0);
  *(undefined1 *)(*(int *)(in_ECX + 0x1c) + 0x13) = 0;
  *(undefined4 *)(in_ECX + 0x28) = 0;
  return;
}

/* ---- 1006f140 CDialog::Draw  size=368  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDialog::Draw(void)

{
  int iVar1;
  int in_ECX;
  int iVar2;
  int iVar3;
  int iVar4;
  int *local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  if (((*(int *)(in_ECX + 0x28) != 0) && (*(int *)(g_pInput + 0x14e0) == 0)) &&
     (*g_pScoreboard == 0)) {
    CGame::Unk_1009FFE0(2,0);
    if (*(int *)(in_ECX + 0x1c) != 0) {
      CDXUTDialog::OnRender(0x41200000);
      GetRect(&local_10);
      if ((*(int *)(in_ECX + 0x34) != 0) &&
         (((iVar2 = *(int *)(in_ECX + 0x2c), iVar2 == 1 || (iVar2 == 0)) || (iVar2 == 3)))) {
        CFonts::RenderSmallText
                  (0,*(int *)(in_ECX + 0x34),local_10 + 0x14,
                   local_c + 5 + *(int *)(*(int *)(in_ECX + 0x1c) + 0x126),local_8,local_4,0x140,
                   0xffa9c4e4,1);
        return;
      }
      if (*(int *)(in_ECX + 0x2c) == 5) {
        local_c = local_c + 3 + *(int *)(*(int *)(in_ECX + 0x1c) + 0x126);
        iVar4 = local_10 + 0x10;
        iVar2 = 0;
        if (0 < *(int *)(in_ECX + 0x85)) {
          local_14 = (int *)(in_ECX + 0x28d);
          iVar3 = in_ECX + 0x89;
          do {
            CFonts::RenderSmallText(0,iVar3,iVar4,local_c,local_8,local_4,0x120,0xffa9c4e4,1);
            iVar1 = *local_14;
            local_14 = local_14 + 1;
            iVar4 = iVar4 + iVar1;
            iVar2 = iVar2 + 1;
            iVar3 = iVar3 + 0x81;
          } while (iVar2 < *(int *)(in_ECX + 0x85));
        }
      }
    }
  }
  return;
}

/* ---- 1006f2d0 CDialog::Create  size=460  callers=1  [reversed] ----
 * strings: 'BUTTON1'; 'BUTTON2'
 */
/* samp-re: reversed */

void CDialog::Create(int param_1)

{
  int *piVar1;
  void *pvVar2;
  undefined4 uVar3;
  int iVar4;
  int in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e427b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  *(int *)(in_ECX + 0x1c) = param_1;
  if (param_1 != 0) {
    pvVar2 = crt::New(0x158);
    local_4 = 0;
    if (pvVar2 == (void *)0x0) {
      uVar3 = 0;
    }
    else {
      uVar3 = CDXUTListBox::CDXUTListBox(*(undefined4 *)(in_ECX + 0x1c));
    }
    local_4 = 0xffffffff;
    *(undefined4 *)(in_ECX + 0x20) = uVar3;
    CDXUTDialog::AddControl(uVar3);
    piVar1 = *(int **)(in_ECX + 0x20);
    piVar1[2] = 10;
    piVar1[3] = 10;
    (**(code **)(*piVar1 + 0x4c))();
    piVar1 = *(int **)(in_ECX + 0x20);
    iVar4 = *(int *)(in_ECX + 0xc);
    piVar1[5] = *(int *)(in_ECX + 0x10) + -100;
    piVar1[4] = iVar4;
    (**(code **)(*piVar1 + 0x4c))();
    (**(code **)(**(int **)(in_ECX + 0x20) + 4))();
    DXUTBlendColor::Init(0xc8ffffff,0xc8808080,0);
    *(undefined4 *)(*(int *)(in_ECX + 0x20) + 0x4d) = 0;
    (**(code **)(**(int **)(in_ECX + 0x20) + 0x38))(0);
    (**(code **)(**(int **)(in_ECX + 0x20) + 0x40))(0);
    CDXUTDialog::AddButton
              (0x14,"BUTTON1",10,5,*(undefined4 *)(in_ECX + 0x14),*(undefined4 *)(in_ECX + 0x18),0,0
               ,0);
    CDXUTDialog::AddButton
              (0x15,"BUTTON2",0x6e,5,*(undefined4 *)(in_ECX + 0x14),*(undefined4 *)(in_ECX + 0x18),0
               ,0,0);
    piVar1 = (int *)(in_ECX + 0x24);
    CDXUTDialog::AddEditBox(0x13,&DAT_100e59c9,10,0xaf,0x23a,0x28,1,piVar1);
    iVar4 = CConfig::GetIntValue(&DAT_100ea28c);
    if (iVar4 != 0) {
      CDXUTIMEEditBox::EnableImeSystem(1);
      CDXUTIMEEditBox::StaticOnCreateDevice();
    }
    DXUTBlendColor::Init(0xf0050505,0xc8808080,0);
    (**(code **)(*(int *)*piVar1 + 0x48))(0xffffffff);
    *(undefined4 *)(*piVar1 + 0x133) = 0xff969696;
    *(undefined4 *)(*piVar1 + 0x12f) = 0xffb92228;
    *(undefined4 *)(*piVar1 + 299) = 0xff0a0a0f;
    (**(code **)(*(int *)*piVar1 + 0x38))(0);
    (**(code **)(*(int *)*piVar1 + 0x40))(0);
  }
  ExceptionList = local_c;
  return;
}

/* ---- 1006f4a0 CDialog::FillList  size=241  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDialog::FillList(char *param_1,int *param_2)

{
  char cVar1;
  char *pcVar2;
  int in_ECX;
  int iVar3;
  int local_120;
  int local_11c;
  int local_118;
  char local_110 [268];
  
  CDXUTListBox::RemoveAllItems();
  *(undefined4 *)(*(int *)(in_ECX + 0x20) + 0x4d) = 0;
  local_118 = 0;
  local_120 = 0;
  local_11c = 0;
  while ((param_1 != (char *)0x0 && (*param_1 != '\0'))) {
    pcVar2 = local_110;
    for (iVar3 = 0x40; iVar3 != 0; iVar3 = iVar3 + -1) {
      pcVar2[0] = '\0';
      pcVar2[1] = '\0';
      pcVar2[2] = '\0';
      pcVar2[3] = '\0';
      pcVar2 = pcVar2 + 4;
    }
    param_1 = (char *)DialogNextLine(param_1,local_110,0x100);
    pcVar2 = local_110;
    do {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    if (pcVar2 != local_110 + 1) {
      iVar3 = GetTextWidth(local_110);
      if (local_120 < iVar3) {
        local_120 = iVar3;
      }
      iVar3 = GetFontHeight();
      local_11c = local_11c + iVar3;
      CDXUTListBox::AddItem(local_110,local_118,0xffffffff);
      local_118 = local_118 + 1;
    }
    if (param_1 == (char *)0x0) break;
    if (*param_1 == '\n') {
      param_1 = param_1 + 1;
    }
  }
  if (param_2 != (int *)0x0) {
    *param_2 = local_120 + 0x14;
    param_2[1] = local_11c;
  }
  return 1;
}

/* ---- 1006f5a0 CDialog::FillTabList  size=773  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDialog::FillTabList(char *param_1,int *param_2,char param_3)

{
  char cVar1;
  bool bVar2;
  char *pcVar3;
  char *pcVar4;
  int in_ECX;
  int iVar5;
  int iVar6;
  char *pcVar7;
  int local_1b8;
  char *local_1b4;
  int local_1ac;
  int local_1a8 [4];
  char local_198 [136];
  char local_110 [268];
  
  CDXUTListBox::RemoveAllItems();
  *(undefined4 *)(*(int *)(in_ECX + 0x20) + 0x4d) = 0;
  local_1b8 = 0;
  local_1ac = 0;
  local_1a8[3] = 0;
  local_1a8[0] = 0;
  local_1a8[1] = 0;
  local_1a8[2] = 0;
  pcVar3 = local_110;
  for (iVar5 = 0x40; iVar5 != 0; iVar5 = iVar5 + -1) {
    pcVar3[0] = '\0';
    pcVar3[1] = '\0';
    pcVar3[2] = '\0';
    pcVar3[3] = '\0';
    pcVar3 = pcVar3 + 4;
  }
  local_1b4 = param_1;
  if (param_3 == '\0') {
    DialogNextLine(param_1,local_110,0x100);
  }
  else {
    local_1b4 = (char *)DialogNextLine(param_1,local_110,0x100);
  }
  pcVar3 = local_110;
  do {
    cVar1 = *pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '\0');
  if (pcVar3 == local_110 + 1) {
    return 0xffffffff;
  }
  pcVar4 = local_110;
  pcVar3 = (char *)(in_ECX + 0x89);
  do {
    if (3 < local_1b8) break;
    pcVar7 = local_198;
    for (iVar5 = 0x20; iVar5 != 0; iVar5 = iVar5 + -1) {
      pcVar7[0] = '\0';
      pcVar7[1] = '\0';
      pcVar7[2] = '\0';
      pcVar7[3] = '\0';
      pcVar7 = pcVar7 + 4;
    }
    *pcVar7 = '\0';
    pcVar4 = (char *)DialogNextColumn(pcVar4,local_198,0x80);
    pcVar7 = pcVar3;
    for (iVar5 = 0x20; iVar5 != 0; iVar5 = iVar5 + -1) {
      pcVar7[0] = '\0';
      pcVar7[1] = '\0';
      pcVar7[2] = '\0';
      pcVar7[3] = '\0';
      pcVar7 = pcVar7 + 4;
    }
    *pcVar7 = '\0';
    if (param_3 != '\0') {
      _strncpy(pcVar3,local_198,0x80);
      iVar5 = GetTextWidth(local_198);
      if (local_1a8[local_1b8] < iVar5) {
        local_1a8[local_1b8] = iVar5;
      }
    }
    local_1b8 = local_1b8 + 1;
    pcVar3 = pcVar3 + 0x81;
  } while (pcVar4 != (char *)0x0);
  *(int *)(in_ECX + 0x85) = local_1b8;
  *(int *)(*(int *)(in_ECX + 0x20) + 0x4d) = local_1b8 + -1;
  local_1b8 = 0;
  while ((local_1b4 != (char *)0x0 && (*local_1b4 != '\0'))) {
    pcVar3 = local_110;
    for (iVar5 = 0x40; iVar5 != 0; iVar5 = iVar5 + -1) {
      pcVar3[0] = '\0';
      pcVar3[1] = '\0';
      pcVar3[2] = '\0';
      pcVar3[3] = '\0';
      pcVar3 = pcVar3 + 4;
    }
    local_1b4 = (char *)DialogNextLine(local_1b4,local_110,0x100);
    pcVar3 = local_110;
    bVar2 = false;
    do {
      cVar1 = *pcVar3;
      pcVar3 = pcVar3 + 1;
    } while (cVar1 != '\0');
    if (pcVar3 != local_110 + 1) {
      iVar5 = 0;
      pcVar3 = local_110;
      do {
        if (*(int *)(in_ECX + 0x85) < iVar5) break;
        pcVar4 = local_198;
        for (iVar6 = 0x20; iVar6 != 0; iVar6 = iVar6 + -1) {
          pcVar4[0] = '\0';
          pcVar4[1] = '\0';
          pcVar4[2] = '\0';
          pcVar4[3] = '\0';
          pcVar4 = pcVar4 + 4;
        }
        *pcVar4 = '\0';
        pcVar3 = (char *)DialogNextColumn(pcVar3,local_198,0x80);
        iVar6 = GetTextWidth(local_198);
        if (local_1a8[iVar5] < iVar6) {
          local_1a8[iVar5] = iVar6;
        }
        if (iVar5 == 0) {
          CDXUTListBox::AddItem(local_198,local_1b8,0xffffffff);
          bVar2 = true;
          iVar6 = GetFontHeight();
          local_1ac = local_1ac + iVar6;
        }
        else {
          CDXUTListBox::SetItemColumn(local_1b8,iVar5 + -1,local_198);
        }
        iVar5 = iVar5 + 1;
      } while (pcVar3 != (char *)0x0);
      if (bVar2) {
        local_1b8 = local_1b8 + 1;
      }
    }
    if (local_1b4 == (char *)0x0) break;
    if (*local_1b4 == '\n') {
      local_1b4 = local_1b4 + 1;
    }
  }
  *(int *)(*(int *)(in_ECX + 0x20) + 0x51) = local_1a8[0] + 0x14;
  *(int *)(in_ECX + 0x28d) = local_1a8[0] + 0x14;
  *(int *)(*(int *)(in_ECX + 0x20) + 0x55) = local_1a8[1] + 0x14;
  *(int *)(in_ECX + 0x291) = local_1a8[1] + 0x14;
  *(int *)(*(int *)(in_ECX + 0x20) + 0x59) = local_1a8[2] + 0x14;
  *(int *)(in_ECX + 0x295) = local_1a8[2] + 0x14;
  if (param_2 != (int *)0x0) {
    *param_2 = local_1a8[2] + local_1a8[1] + local_1a8[0] + 0x50 + local_1a8[3];
    param_2[1] = local_1ac;
  }
  return 1;
}

/* ---- 1006f8c0 CDialog::Show  size=1628  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CDialog::Show(int param_1,undefined4 param_2,char *param_3,char *param_4,undefined4 param_5,
                  char *param_6,undefined4 param_7)

{
  char cVar1;
  char *pcVar2;
  undefined4 *puVar3;
  int iVar4;
  char *pcVar5;
  int *piVar6;
  int in_ECX;
  int iVar7;
  int iVar8;
  undefined *puVar9;
  int local_10;
  int local_c;
  undefined1 local_8 [4];
  int local_4;
  
  if (param_1 < 0) {
    if (*(int *)(in_ECX + 0x28) == 0) {
      return;
    }
    Hide();
    return;
  }
  if ((g_pInput != 0) && (*(int *)(g_pInput + 0x14e0) != 0)) {
    CInput::Close();
  }
  *(int *)(in_ECX + 0x30) = param_1;
  *(undefined4 *)(in_ECX + 0x2c) = param_2;
  *(undefined4 *)(in_ECX + 0x81) = param_7;
  pcVar2 = (char *)(in_ECX + 0x40);
  for (iVar7 = 0x10; iVar7 != 0; iVar7 = iVar7 + -1) {
    pcVar2[0] = '\0';
    pcVar2[1] = '\0';
    pcVar2[2] = '\0';
    pcVar2[3] = '\0';
    pcVar2 = pcVar2 + 4;
  }
  *pcVar2 = '\0';
  _strncpy((char *)(in_ECX + 0x40),param_3,0x40);
  if (*(void **)(in_ECX + 0x34) != (void *)0x0) {
    crt::free(*(void **)(in_ECX + 0x34));
  }
  pcVar2 = param_4;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  pcVar2 = SampCalloc(1,(size_t)(pcVar2 + (0x40 - (int)(param_4 + 1))));
  *(char **)(in_ECX + 0x34) = pcVar2;
  do {
    cVar1 = *param_4;
    param_4 = param_4 + 1;
    *pcVar2 = cVar1;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  puVar3 = (undefined4 *)CFonts::MeasureSmallText(local_8,*(undefined4 *)(in_ECX + 0x34),0x40);
  *(undefined4 *)(in_ECX + 0x38) = *puVar3;
  *(undefined4 *)(in_ECX + 0x3c) = puVar3[1];
  pcVar2 = param_3;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  if (pcVar2 != param_3 + 1) {
    CFonts::MeasureText(&local_10,&DAT_100e6370,0);
    pcVar2 = (char *)(*(int *)(in_ECX + 0x1c) + 0x16);
    do {
      cVar1 = *param_3;
      param_3 = param_3 + 1;
      *pcVar2 = cVar1;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    *(undefined1 *)(*(int *)(in_ECX + 0x1c) + 0x14) = 1;
    *(int *)(*(int *)(in_ECX + 0x1c) + 0x126) = local_c + 4;
  }
  local_10 = 0;
  local_c = 0;
  switch(*(undefined4 *)(in_ECX + 0x2c)) {
  case 0:
    *(int *)(in_ECX + 0xc) = *(int *)(in_ECX + 0x38) + 0x28;
    *(int *)(in_ECX + 0x10) =
         *(int *)(*(int *)(in_ECX + 0x1c) + 0x126) + *(int *)(in_ECX + 0x3c) + 0x19 +
         *(int *)(in_ECX + 0x18);
    (**(code **)(**(int **)(in_ECX + 0x24) + 0x40))(0);
    (**(code **)(**(int **)(in_ECX + 0x24) + 0x38))(0);
    goto LAB_1006fb3f;
  case 1:
    *(int *)(in_ECX + 0xc) = *(int *)(in_ECX + 0x38) + 0x28;
    iVar7 = *(int *)(*(int *)(in_ECX + 0x1c) + 0x126);
    CDXUTDialog::GetFont(1);
    iVar4 = FUN_100c7c84();
    *(int *)(in_ECX + 0x10) =
         iVar4 + *(int *)(in_ECX + 0x3c) + *(int *)(in_ECX + 0x18) + 0x19 + iVar7;
    (**(code **)(**(int **)(in_ECX + 0x24) + 0x40))(1);
    (**(code **)(**(int **)(in_ECX + 0x24) + 0x38))(1);
    iVar7 = *(int *)(in_ECX + 0x24);
    *(undefined1 *)(iVar7 + 0x126) = 0;
    *(undefined1 *)(iVar7 + 0x5f) = 0;
    CDXUTEditBox::SetText(&DAT_100e59c9,0);
    (**(code **)(**(int **)(in_ECX + 0x20) + 0x40))(0);
    (**(code **)(**(int **)(in_ECX + 0x20) + 0x38))(0);
    break;
  case 2:
    FillList(*(undefined4 *)(in_ECX + 0x34),&local_10);
    *(int *)(in_ECX + 0xc) = local_10 + 0x28;
    if (local_10 + 0x28 < 400) {
      *(undefined4 *)(in_ECX + 0xc) = 400;
    }
    if (800 < *(int *)(in_ECX + 0xc)) {
      *(undefined4 *)(in_ECX + 0xc) = 800;
    }
    iVar7 = *(int *)(in_ECX + 0x14) * 2 + 0x1e;
    if (*(int *)(in_ECX + 0xc) < iVar7) {
      *(int *)(in_ECX + 0xc) = iVar7;
    }
    piVar6 = *(int **)(in_ECX + 0x20);
    iVar7 = local_c + *(int *)((int)piVar6 + 0x133) * 2;
    if (iVar7 < 200) {
      iVar7 = 200;
    }
    else if (400 < iVar7) {
      iVar7 = 400;
    }
    *(int *)(in_ECX + 0x10) =
         *(int *)(*(int *)(in_ECX + 0x1c) + 0x126) + *(int *)(in_ECX + 0x18) + 0xf + iVar7;
    piVar6[2] = 5;
    piVar6[3] = 5;
    (**(code **)(*piVar6 + 0x4c))();
    piVar6 = *(int **)(in_ECX + 0x20);
    piVar6[4] = *(int *)(in_ECX + 0xc) + -10;
    piVar6[5] = iVar7;
    (**(code **)(*piVar6 + 0x4c))();
    (**(code **)(**(int **)(in_ECX + 0x24) + 0x40))(0);
    (**(code **)(**(int **)(in_ECX + 0x24) + 0x38))(0);
    (**(code **)(**(int **)(in_ECX + 0x20) + 0x40))(1);
    (**(code **)(**(int **)(in_ECX + 0x20) + 0x38))(1);
    (**(code **)(**(int **)(in_ECX + 0x20) + 0x4c))();
    break;
  case 3:
    *(int *)(in_ECX + 0xc) = *(int *)(in_ECX + 0x38) + 0x28;
    iVar7 = *(int *)(*(int *)(in_ECX + 0x1c) + 0x126);
    CDXUTDialog::GetFont(1);
    iVar4 = FUN_100c7c84();
    *(int *)(in_ECX + 0x10) =
         iVar4 + *(int *)(in_ECX + 0x3c) + *(int *)(in_ECX + 0x18) + 0x19 + iVar7;
    (**(code **)(**(int **)(in_ECX + 0x24) + 0x40))(1);
    (**(code **)(**(int **)(in_ECX + 0x24) + 0x38))(1);
    iVar7 = *(int *)(in_ECX + 0x24);
    *(undefined1 *)(iVar7 + 0x126) = 1;
    *(undefined1 *)(iVar7 + 0x5f) = 1;
    CDXUTEditBox::SetText(&DAT_100e59c9,0);
LAB_1006fb3f:
    (**(code **)(**(int **)(in_ECX + 0x20) + 0x40))(0);
    (**(code **)(**(int **)(in_ECX + 0x20) + 0x38))(0);
    break;
  case 4:
    FillTabList(*(undefined4 *)(in_ECX + 0x34),&local_10,0);
    *(int *)(in_ECX + 0xc) = local_10 + 0x28;
    if (local_10 + 0x28 < 400) {
      *(undefined4 *)(in_ECX + 0xc) = 400;
      iVar7 = *(int *)(*(int *)(in_ECX + 0x20) + 0x4d);
      if (0 < iVar7) {
        iVar8 = 0;
        iVar4 = (0x168 - local_10) / iVar7;
        if (iVar7 != 0) {
          piVar6 = (int *)(in_ECX + 0x28d);
          do {
            iVar7 = *(int *)(*(int *)(in_ECX + 0x20) + 0x51 + iVar8 * 4);
            *piVar6 = *piVar6 + iVar4;
            *(int *)(*(int *)(in_ECX + 0x20) + 0x51 + iVar8 * 4) = iVar7 + iVar4;
            iVar8 = iVar8 + 1;
            piVar6 = piVar6 + 1;
          } while (iVar8 != *(int *)(*(int *)(in_ECX + 0x20) + 0x4d));
        }
      }
    }
    iVar7 = *(int *)(in_ECX + 0x14) * 2 + 0x1e;
    if (*(int *)(in_ECX + 0xc) < iVar7) {
      *(int *)(in_ECX + 0xc) = iVar7;
    }
    piVar6 = *(int **)(in_ECX + 0x20);
    iVar7 = local_c + *(int *)((int)piVar6 + 0x133) * 2;
    if (iVar7 < 200) {
      iVar7 = 200;
    }
    else if (400 < iVar7) {
      iVar7 = 400;
    }
    *(int *)(in_ECX + 0x10) =
         *(int *)(*(int *)(in_ECX + 0x1c) + 0x126) + *(int *)(in_ECX + 0x18) + 0xf + iVar7;
    piVar6[3] = 5;
    goto LAB_1006fdee;
  case 5:
    FillTabList(*(undefined4 *)(in_ECX + 0x34),&local_10,1);
    *(int *)(in_ECX + 0xc) = local_10 + 0x28;
    if (local_10 + 0x28 < 400) {
      *(undefined4 *)(in_ECX + 0xc) = 400;
      iVar7 = *(int *)(*(int *)(in_ECX + 0x20) + 0x4d);
      if (0 < iVar7) {
        iVar8 = 0;
        iVar4 = (0x168 - local_10) / iVar7;
        if (iVar7 != 0) {
          piVar6 = (int *)(in_ECX + 0x28d);
          do {
            iVar7 = *(int *)(*(int *)(in_ECX + 0x20) + 0x51 + iVar8 * 4);
            *piVar6 = *piVar6 + iVar4;
            *(int *)(*(int *)(in_ECX + 0x20) + 0x51 + iVar8 * 4) = iVar7 + iVar4;
            iVar8 = iVar8 + 1;
            piVar6 = piVar6 + 1;
          } while (iVar8 != *(int *)(*(int *)(in_ECX + 0x20) + 0x4d));
        }
      }
    }
    iVar7 = *(int *)(in_ECX + 0x14) * 2 + 0x1e;
    if (*(int *)(in_ECX + 0xc) < iVar7) {
      *(int *)(in_ECX + 0xc) = iVar7;
    }
    iVar7 = local_c + *(int *)(*(int *)(in_ECX + 0x20) + 0x133) * 2;
    if (iVar7 < 200) {
      iVar7 = 200;
    }
    else if (400 < iVar7) {
      iVar7 = 400;
    }
    CFonts::MeasureSmallText(local_8,&DAT_100e6370,0);
    *(int *)(in_ECX + 0x10) =
         *(int *)(*(int *)(in_ECX + 0x1c) + 0x126) + *(int *)(in_ECX + 0x18) + local_4 + 0xf + iVar7
    ;
    piVar6 = *(int **)(in_ECX + 0x20);
    piVar6[3] = local_4 + 5;
LAB_1006fdee:
    piVar6[2] = 5;
    (**(code **)(*piVar6 + 0x4c))();
    iVar4 = *(int *)(in_ECX + 0xc);
    piVar6 = *(int **)(in_ECX + 0x20);
    piVar6[5] = iVar7;
    piVar6[4] = iVar4 + -10;
    (**(code **)(*piVar6 + 0x4c))();
    (**(code **)(**(int **)(in_ECX + 0x24) + 0x40))(0);
    (**(code **)(**(int **)(in_ECX + 0x24) + 0x38))(0);
    (**(code **)(**(int **)(in_ECX + 0x20) + 0x40))(1);
    (**(code **)(**(int **)(in_ECX + 0x20) + 0x38))(1);
    (**(code **)(**(int **)(in_ECX + 0x20) + 0x4c))();
  }
  pcVar2 = param_6 + 1;
  pcVar5 = param_6;
  do {
    cVar1 = *pcVar5;
    pcVar5 = pcVar5 + 1;
  } while (cVar1 != '\0');
  if (pcVar5 == pcVar2) {
    CDXUTDialog::GetControlOfType(0x14,0);
    CDXUTStatic::SetText(param_5);
    puVar9 = &DAT_100e59c9;
    CDXUTDialog::GetControlOfType(0x15,0);
    CDXUTStatic::SetText(puVar9);
    piVar6 = (int *)CDXUTDialog::GetControlOfType(0x15,0);
  }
  else {
    CDXUTDialog::GetControlOfType(0x14,0);
    CDXUTStatic::SetText(param_5);
    CDXUTDialog::GetControlOfType(0x15,0);
    CDXUTStatic::SetText(param_6);
    piVar6 = (int *)CDXUTDialog::GetControlOfType(0x15,0);
  }
  (**(code **)(*piVar6 + 0x40))(pcVar5 != pcVar2);
  *(undefined1 *)(*(int *)(in_ECX + 0x1c) + 0x13) = 1;
  if ((*(int *)(in_ECX + 0x2c) == 1) || (*(int *)(in_ECX + 0x2c) == 3)) {
    CDXUTDialog::RequestFocus(*(undefined4 *)(in_ECX + 0x24));
  }
  iVar7 = *(int *)(in_ECX + 0x2c);
  if (((iVar7 == 2) || (iVar7 == 4)) || (iVar7 == 5)) {
    CDXUTDialog::RequestFocus(*(undefined4 *)(in_ECX + 0x20));
    CDXUTListBox::SelectItem(0);
  }
  UpdateRects();
  *(undefined4 *)(in_ECX + 0x28) = 1;
  return;
}

/* ---- 1006ff40 CDialog::Close  size=512  callers=4  [reversed] ----
 */
/* samp-re: reversed */

void CDialog::Close(char param_1)

{
  char cVar1;
  char cVar2;
  char *pcVar3;
  undefined4 uVar4;
  int in_ECX;
  int iVar5;
  size_t _Count;
  char local_1c4 [4];
  undefined4 local_1c0;
  undefined4 local_1bc;
  char local_1b8 [136];
  undefined1 local_130 [284];
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_100e429b;
  local_14 = ExceptionList;
  if (*(int *)(in_ECX + 0x28) == 0) {
    return;
  }
  local_1c0 = CONCAT22(local_1c0._2_2_,*(undefined2 *)(in_ECX + 0x30));
  pcVar3 = local_1b8;
  for (iVar5 = 0x20; iVar5 != 0; iVar5 = iVar5 + -1) {
    pcVar3[0] = '\0';
    pcVar3[1] = '\0';
    pcVar3[2] = '\0';
    pcVar3[3] = '\0';
    pcVar3 = pcVar3 + 4;
  }
  *pcVar3 = '\0';
  iVar5 = *(int *)(in_ECX + 0x2c);
  cVar2 = '\0';
  local_1bc = 0xffffffff;
  if (((iVar5 == 2) || (iVar5 == 4)) || (iVar5 == 5)) {
    ExceptionList = &local_14;
    local_1bc = CDXUTListBox::GetSelectedIndex(0xffffffff);
    uVar4 = CDXUTListBox::GetSelectedIndex(0xffffffff);
    pcVar3 = (char *)CDXUTListBox::GetItem(uVar4);
    if (pcVar3 != (char *)0x0) {
      _strncpy(local_1b8,pcVar3,0x80);
    }
    game::StripColorCodes(local_1b8);
    pcVar3 = local_1b8;
    cVar2 = (char)local_1b8;
    do {
      cVar1 = *pcVar3;
      pcVar3 = pcVar3 + 1;
    } while (cVar1 != '\0');
  }
  else {
    if ((iVar5 != 1) && (ExceptionList = &local_14, iVar5 != 3)) goto LAB_1007003b;
    _Count = 0x80;
    ExceptionList = &local_14;
    pcVar3 = (char *)CDXUTEditBox::GetText();
    _strncpy(local_1b8,pcVar3,_Count);
    pcVar3 = local_1b8;
    cVar2 = (char)local_1b8;
    do {
      cVar1 = *pcVar3;
      pcVar3 = pcVar3 + 1;
    } while (cVar1 != '\0');
  }
  cVar2 = (char)pcVar3 - (cVar2 + '\x01');
LAB_1007003b:
  if (*(int *)(in_ECX + 0x81) != 0) {
    BitStream::BitStream();
    local_c = 0;
    BitStream::WriteBits(&local_1c0,0x10,1);
    local_1c4[0] = param_1;
    BitStream::WriteBits(local_1c4,8,1);
    local_1c0 = local_1bc;
    BitStream::WriteBits(&local_1c0,0x10,1);
    local_1c4[0] = cVar2;
    BitStream::WriteBits(local_1c4,8,1);
    if (cVar2 != '\0') {
      BitStream::Write(local_1b8,cVar2);
    }
    (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100ea2c8,local_130,1,9,0,0);
    local_c = 0xffffffff;
    BitStream::~BitStream();
  }
  Hide();
  ExceptionList = local_14;
  return;
}

/* ---- 10070140 CMaterialTextGenerator::OnLostDevice  size=45  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CMaterialTextGenerator::OnLostDevice(void)

{
  int *piVar1;
  int in_ECX;
  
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
  return;
}

/* ---- 10070170 CMaterialTextGenerator::OnResetDevice  size=29  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CMaterialTextGenerator::OnResetDevice(void)

{
  undefined4 *in_ECX;
  
  dx::CreateSprite(*in_ECX,in_ECX + 1);
  dx::CreateSprite(*in_ECX,in_ECX + 2);
  return;
}

