/*
 * Module: gui/Input (own)
 * Range: 0x10068C00-0x10069400
 * Notes: ctor 0x10068C60, "I don't know that command."
 * Functions: 17
 */

/* ---- 10068c60 CInput::CInput  size=95  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CInput::CInput(undefined4 param_1)

{
  undefined4 *in_ECX;
  int iVar1;
  undefined4 *puVar2;
  
  *in_ECX = param_1;
  in_ECX[0x538] = 0;
  in_ECX[0x537] = 0;
  in_ECX[0x6bd] = 0;
  in_ECX[2] = 0;
  in_ECX[0x6bc] = 0xffffffff;
  puVar2 = (undefined4 *)((int)in_ECX + 0x1565);
  for (iVar1 = 0x142; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined2 *)puVar2 = 0;
  puVar2 = in_ECX + 0x539;
  for (iVar1 = 0x20; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined1 *)puVar2 = 0;
  puVar2 = (undefined4 *)((int)in_ECX + 0x1a6f);
  for (iVar1 = 0x20; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined1 *)puVar2 = 0;
  return;
}

/* ---- 10068cd0 CInput::GetRect  size=52  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CInput::GetRect(undefined4 *param_1)

{
  int in_ECX;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  if (*(int *)(in_ECX + 4) != 0) {
    param_1[2] = *(undefined4 *)(*(int *)(in_ECX + 4) + 0x11e);
    param_1[3] = *(undefined4 *)(*(int *)(in_ECX + 4) + 0x122);
  }
  return;
}

/* ---- 10068d10 CInput::Open  size=246  callers=5  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CInput::Open(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int in_ECX;
  tagRECT local_10;
  
  if (*(int *)(in_ECX + 0x14e0) == 0) {
    if (*(int *)(in_ECX + 8) != 0) {
      GetClientRect(_DAT_00c97c1c,&local_10);
      iVar3 = FUN_100c7c84();
      if (800 < iVar3) {
        iVar3 = 800;
      }
      (**(code **)(**(int **)(in_ECX + 8) + 0x38))(1);
      (**(code **)(**(int **)(in_ECX + 8) + 0x40))(1);
      iVar4 = *(int *)(g_pChat + 0x12e);
      piVar1 = *(int **)(in_ECX + 8);
      piVar1[2] = 0x28;
      piVar1[3] = iVar4;
      (**(code **)(*piVar1 + 0x4c))();
      CDXUTDialog::GetFont(0);
      iVar4 = FUN_100c7c84();
      piVar1 = *(int **)(in_ECX + 8);
      piVar1[4] = iVar3;
      piVar1[5] = 0xe - iVar4;
      (**(code **)(*piVar1 + 0x4c))();
      CDXUTDialog::RequestFocus(*(undefined4 *)(in_ECX + 8));
      (**(code **)(**(int **)(in_ECX + 8) + 0x20))();
      iVar4 = *(int *)(g_pChat + 0x12e);
      iVar2 = *(int *)(in_ECX + 4);
      *(int *)(iVar2 + 0x11e) = iVar3 + 100;
      *(int *)(iVar2 + 0x122) = iVar4 + 0x32;
    }
    *(undefined4 *)(in_ECX + 0x14e0) = 1;
  }
  return;
}

/* ---- 10068e10 CInput::Close  size=72  callers=9  [reversed] ----
 */
/* samp-re: reversed */

void CInput::Close(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x14e0) != 0) {
    if (*(int **)(in_ECX + 8) != (int *)0x0) {
      (**(code **)(**(int **)(in_ECX + 8) + 0x24))();
      (**(code **)(**(int **)(in_ECX + 8) + 0x38))(0);
      (**(code **)(**(int **)(in_ECX + 8) + 0x40))(0);
    }
    CGame::Unk_1009FFE0(0,1);
    *(undefined4 *)(in_ECX + 0x14e0) = 0;
  }
  return;
}

/* ---- 10068e60 CInput::AddToHistory  size=90  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CInput::AddToHistory(char *param_1)

{
  char cVar1;
  char *pcVar2;
  int in_ECX;
  int iVar3;
  char *pcVar4;
  
  pcVar2 = (char *)(in_ECX + 0x196d);
  iVar3 = 9;
  pcVar4 = pcVar2;
  do {
    do {
      cVar1 = *pcVar2;
      pcVar2[0x81] = cVar1;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    pcVar2 = pcVar4 + -0x81;
    iVar3 = iVar3 + -1;
    pcVar4 = pcVar2;
  } while (iVar3 != 0);
  iVar3 = in_ECX - (int)param_1;
  do {
    cVar1 = *param_1;
    param_1[iVar3 + 0x1565] = cVar1;
    param_1 = param_1 + 1;
  } while (cVar1 != '\0');
  if (*(int *)(in_ECX + 0x1af4) < 10) {
    *(int *)(in_ECX + 0x1af4) = *(int *)(in_ECX + 0x1af4) + 1;
  }
  return;
}

/* ---- 10068ec0 CInput::HistoryUp  size=100  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CInput::HistoryUp(void)

{
  char *_Source;
  int iVar1;
  int in_ECX;
  size_t _Count;
  
  if (*(int *)(in_ECX + 0x1af0) < *(int *)(in_ECX + 0x1af4) + -1) {
    if (*(int *)(in_ECX + 0x1af0) == -1) {
      _Count = 0x80;
      _Source = (char *)CDXUTEditBox::GetText();
      _strncpy((char *)(in_ECX + 0x1a6f),_Source,_Count);
      *(undefined1 *)(in_ECX + 0x1aef) = 0;
    }
    iVar1 = *(int *)(in_ECX + 0x1af0) + 1;
    *(int *)(in_ECX + 0x1af0) = iVar1;
    CDXUTEditBox::SetText(iVar1 * 0x81 + 0x1565 + in_ECX,0);
  }
  return;
}

/* ---- 10068f30 CInput::HistoryDown  size=78  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CInput::HistoryDown(void)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 0x1af0) + -1;
  *(int *)(in_ECX + 0x1af0) = iVar1;
  if (-1 < iVar1) {
    CDXUTEditBox::SetText(iVar1 * 0x81 + 0x1565 + in_ECX,0);
    return;
  }
  if (iVar1 == -1) {
    CDXUTEditBox::SetText(in_ECX + 0x1a6f,0);
  }
  *(undefined4 *)(in_ECX + 0x1af0) = 0xffffffff;
  return;
}

/* ---- 10068f80 CInput::Unk_10068F80  size=26  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CInput::Unk_10068F80(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x14e0) != 0) {
    CGame::Unk_1009FFE0(2,0);
  }
  return;
}

/* ---- 10068fa0 CInput::GetCommandHandler  size=80  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CInput::GetCommandHandler(char *param_1)

{
  int iVar1;
  int in_ECX;
  char *_Str2;
  int iVar2;
  
  iVar2 = 0;
  if (*(int *)(in_ECX + 0x14dc) != 0) {
    _Str2 = (char *)(in_ECX + 0x24c);
    do {
      iVar1 = crt::stricmp(param_1,_Str2);
      if (iVar1 == 0) {
        return *(undefined4 *)(in_ECX + 0xc + iVar2 * 4);
      }
      iVar2 = iVar2 + 1;
      _Str2 = _Str2 + 0x21;
    } while (iVar2 != *(int *)(in_ECX + 0x14dc));
  }
  return 0;
}

/* ---- 10068ff0 CInput::SetDefaultCommand  size=13  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CInput::SetDefaultCommand(undefined4 param_1)

{
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 0x1af8) = param_1;
  return;
}

/* ---- 10069000 CInput::AddCommand  size=92  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CInput::AddCommand(char *param_1,undefined4 param_2)

{
  char cVar1;
  char *pcVar2;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x14dc) < 0x90) {
    pcVar2 = param_1;
    do {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    if ((uint)((int)pcVar2 - (int)(param_1 + 1)) < 0x20) {
      *(undefined4 *)(in_ECX + 0xc + *(int *)(in_ECX + 0x14dc) * 4) = param_2;
      pcVar2 = (char *)(*(int *)(in_ECX + 0x14dc) * 0x21 + 0x24c + in_ECX);
      do {
        cVar1 = *param_1;
        param_1 = param_1 + 1;
        *pcVar2 = cVar1;
        pcVar2 = pcVar2 + 1;
      } while (cVar1 != '\0');
      *(int *)(in_ECX + 0x14dc) = *(int *)(in_ECX + 0x14dc) + 1;
    }
  }
  return;
}

/* ---- 10069060 CInput::MsgProc  size=57  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CInput::MsgProc(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  int in_ECX;
  
  if ((*(int *)(in_ECX + 0x14e0) != 0) && (*(int *)(in_ECX + 8) != 0)) {
    cVar1 = CDXUTIMEEditBox::StaticMsgProc(param_1,param_2,param_3);
    if (cVar1 != '\0') {
      return 1;
    }
  }
  return 0;
}

/* ---- 100690a0 CInput::Unk_100690A0  size=15  callers=5  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CInput::Unk_100690A0(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 8) != 0) {
    uVar1 = CDXUTIMEEditBox::IsImeActive();
    return uVar1;
  }
  return 0;
}

/* ---- 100690d0 CInput::CreateEditBox  size=185  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CInput::CreateEditBox(int param_1)

{
  int *piVar1;
  int iVar2;
  int in_ECX;
  
  *(int *)(in_ECX + 4) = param_1;
  if (param_1 != 0) {
    piVar1 = (int *)(in_ECX + 8);
    CDXUTDialog::AddEditBox(1,&DAT_100e59c9,10,0xaf,0x23a,0x28,1,piVar1);
    iVar2 = CConfig::GetIntValue(&DAT_100ea28c);
    if (iVar2 != 0) {
      CDXUTIMEEditBox::EnableImeSystem(1);
      CDXUTIMEEditBox::StaticOnCreateDevice();
    }
    DXUTBlendColor::Init(0xf0050505,0xc8808080,0);
    (**(code **)(*(int *)*piVar1 + 0x48))(0xffffffff);
    *(undefined4 *)(*piVar1 + 0x133) = 0xff969696;
    *(undefined4 *)(*piVar1 + 0x12f) = 0xffb92228;
    *(undefined4 *)(*piVar1 + 299) = 0xff0a0a0f;
    (**(code **)(*(int *)*piVar1 + 0x38))(0);
                    /* WARNING: Could not recover jumptable at 0x10069183. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*(int *)*piVar1 + 0x40))(0);
    return;
  }
  return;
}

/* ---- 10069190 CInput::SendServerCommand  size=201  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CInput::SendServerCommand(char *param_1)

{
  char cVar1;
  char *pcVar2;
  int local_124;
  undefined1 local_120 [276];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e413b;
  local_c = ExceptionList;
  if (g_pNetGame != 0) {
    ExceptionList = &local_c;
    BitStream::BitStream();
    local_4 = 0;
    pcVar2 = param_1;
    do {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    local_124 = (int)pcVar2 - (int)(param_1 + 1);
    BitStream::WriteBits(&local_124,0x20,1);
    BitStream::Write(param_1,(int)pcVar2 - (int)(param_1 + 1));
    (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100ea290,local_120,1,8,0,0);
    local_4 = 0xffffffff;
    BitStream::~BitStream();
  }
  ExceptionList = local_c;
  return;
}

/* ---- 10069260 CInput::ProcessInput  size=362  callers=1  [reversed] ----
 * strings: "I don't know that command."; "I don't know that command."
 */
/* samp-re: reversed */

void CInput::ProcessInput(void)

{
  char *_Dest;
  char cVar1;
  char *pcVar2;
  code *pcVar3;
  char *pcVar4;
  int in_ECX;
  char *pcVar5;
  size_t _Count;
  char local_84 [132];
  
  if (*(int *)(in_ECX + 8) == 0) {
    return;
  }
  _Count = 0x80;
  _Dest = (char *)(in_ECX + 0x14e4);
  pcVar2 = (char *)CDXUTEditBox::GetText();
  _strncpy(_Dest,pcVar2,_Count);
  *(undefined1 *)(in_ECX + 0x1564) = 0;
  pcVar2 = _Dest;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  if (pcVar2 == (char *)(in_ECX + 0x14e5)) goto LAB_100693a4;
  AddToHistory(_Dest);
  *(undefined4 *)(in_ECX + 0x1af0) = 0xffffffff;
  if (*_Dest != '/') {
    if (*(code **)(in_ECX + 0x1af8) != (code *)0x0) {
      (**(code **)(in_ECX + 0x1af8))(_Dest);
    }
    goto LAB_10069392;
  }
  pcVar2 = (char *)(in_ECX + 0x14e5);
  pcVar5 = pcVar2;
  if (*pcVar2 == '\0') {
LAB_10069304:
    pcVar3 = (code *)GetCommandHandler(pcVar2);
    if (pcVar3 == (code *)0x0) {
      if (g_pNetGame == 0) goto LAB_10069388;
      SendServerCommand(_Dest);
    }
    else {
      (*pcVar3)(&DAT_100e59c9);
    }
  }
  else {
    do {
      if (*pcVar5 == ' ') break;
      pcVar4 = pcVar5 + 1;
      pcVar5 = pcVar5 + 1;
    } while (*pcVar4 != '\0');
    if (*pcVar5 == '\0') goto LAB_10069304;
    pcVar4 = _Dest;
    do {
      cVar1 = *pcVar4;
      pcVar4[(int)(local_84 + -(int)_Dest)] = cVar1;
      pcVar4 = pcVar4 + 1;
    } while (cVar1 != '\0');
    *pcVar5 = '\0';
    pcVar3 = (code *)GetCommandHandler(pcVar2);
    if (pcVar3 == (code *)0x0) {
      if (g_pNetGame != 0) {
        SendServerCommand(local_84);
        goto LAB_10069392;
      }
LAB_10069388:
      CChat::AddInfoMessage(g_pChat,"I don\'t know that command.");
    }
    else {
      (*pcVar3)(pcVar5 + 1);
    }
  }
LAB_10069392:
  *_Dest = '\0';
  CDXUTEditBox::SetText(&DAT_100e59c9,0);
LAB_100693a4:
  if (*(int *)(in_ECX + 0x14e0) != 0) {
    if (g_pChat != 0) {
      CChat::ScrollToBottom();
    }
    Close();
  }
  return;
}

/* ---- 100693d0 CDeathWindow::ReleaseFonts  size=97  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDeathWindow::ReleaseFonts(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x137);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *(undefined4 *)(in_ECX + 0x137) = 0;
  }
  piVar1 = *(int **)(in_ECX + 0x13b);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *(undefined4 *)(in_ECX + 0x13b) = 0;
  }
  piVar1 = *(int **)(in_ECX + 0x13f);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *(undefined4 *)(in_ECX + 0x13f) = 0;
  }
  piVar1 = *(int **)(in_ECX + 0x143);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *(undefined4 *)(in_ECX + 0x143) = 0;
  }
  return;
}

