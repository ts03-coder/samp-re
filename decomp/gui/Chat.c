/*
 * Module: gui/Chat (own)
 * Range: 0x10066F00-0x10067D60
 * Notes: "[%H:%M:%S]", "ChatWindow:", ctor 0x10067C00
 * Functions: 12
 */

/* ---- 10067050 CChat::WriteLog  size=193  callers=1  [reversed] ----
 * strings: '[%H:%M:%S]'; '%s %s\n'; '%s <%s> %s\n'
 */
/* samp-re: reversed */

void CChat::WriteLog(int param_1,undefined4 param_2,undefined4 param_3)

{
  FILE *_File;
  tm *_Tm;
  int in_ECX;
  __time32_t local_48;
  char local_44 [68];
  
  local_48 = FID_conflict___time32((__time32_t *)0x0);
  if (*(int *)(in_ECX + 0xd) != 0) {
    _File = (FILE *)crt::fopen(in_ECX + 0x11,&DAT_100e60e4);
    if (_File != (FILE *)0x0) {
      _Tm = _localtime((time_t *)&local_48);
      _strftime(local_44,0x40,"[%H:%M:%S]",_Tm);
      if (param_1 == 2) {
        _fprintf(_File,"%s <%s> %s\r\n",local_44,param_3,param_2);
      }
      else if ((param_1 == 4) || (param_1 == 8)) {
        _fprintf(_File,"%s %s\r\n",local_44,param_2);
        crt::fclose(_File);
        return;
      }
      crt::fclose(_File);
    }
  }
  return;
}

/* ---- 10067120 CChat::CreateScrollBar  size=154  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CChat::CreateScrollBar(int param_1)

{
  void *pvVar1;
  undefined4 uVar2;
  int in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e40fb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  *(int *)(in_ECX + 0x116) = param_1;
  if (param_1 != 0) {
    pvVar1 = crt::New(0xb2);
    local_4 = 0;
    if (pvVar1 == (void *)0x0) {
      uVar2 = 0;
    }
    else {
      uVar2 = CDXUTScrollBar::CDXUTScrollBar(param_1);
    }
    local_4 = 0xffffffff;
    *(undefined4 *)(in_ECX + 0x11e) = uVar2;
    CDXUTDialog::AddControl(uVar2);
    (**(code **)(**(int **)(in_ECX + 0x11e) + 0x40))(1);
    (**(code **)(**(int **)(in_ECX + 0x11e) + 0x38))(1);
    UpdateScrollBar();
  }
  ExceptionList = local_c;
  return;
}

/* ---- 100671c0 CChat::RenderEntries  size=659  callers=2  [reversed] ----
 * strings: '[%H:%M:%S]'
 */
/* samp-re: reversed */

void CChat::RenderEntries(void)

{
  char cVar1;
  tm *_Tm;
  char *pcVar2;
  int *in_ECX;
  int iVar3;
  int iVar4;
  char *pcVar5;
  int local_78;
  int local_6c;
  int local_64;
  int local_60 [2];
  int iStack_58;
  char local_50 [76];
  
  iVar4 = *(int *)((int)in_ECX + 0x11e);
  pcVar5 = local_50;
  for (iVar3 = 0x10; iVar3 != 0; iVar3 = iVar3 + -1) {
    pcVar5[0] = '\0';
    pcVar5[1] = '\0';
    pcVar5[2] = '\0';
    pcVar5[3] = '\0';
    pcVar5 = pcVar5 + 4;
  }
  local_78 = 0;
  local_6c = 10;
  local_64 = 0x6e;
  if (*(int *)(iVar4 + 0x8e) < 1) {
    *(undefined4 *)(iVar4 + 0x8e) = 1;
    CDXUTScrollBar::Cap();
    CDXUTScrollBar::UpdateThumbRect();
  }
  iVar4 = *(int *)(*(int *)((int)in_ECX + 0x11e) + 0x8e);
  if (iVar4 < 1) {
    iVar4 = 1;
  }
  if (*in_ECX == 0) {
    *(undefined4 *)((int)in_ECX + 0x12e) = 0x6e;
    return;
  }
  pcVar5 = (char *)(iVar4 * 0xfc + 0x136 + (int)in_ECX);
  do {
    iVar4 = 0x2d;
    if ((char)in_ECX[3] != '\0') {
      _Tm = _localtime((time_t *)(pcVar5 + -4));
      pcVar2 = local_50;
      for (iVar3 = 0x10; iVar3 != 0; iVar3 = iVar3 + -1) {
        pcVar2[0] = '\0';
        pcVar2[1] = '\0';
        pcVar2[2] = '\0';
        pcVar2[3] = '\0';
        pcVar2 = pcVar2 + 4;
      }
      if (_Tm != (tm *)0x0) {
        _strftime(local_50,0x40,"[%H:%M:%S]",_Tm);
      }
    }
    iVar3 = *(int *)(pcVar5 + 0xec);
    if (iVar3 == 2) {
      if ((char)in_ECX[3] != '\0') {
        pcVar2 = local_50;
        do {
          cVar1 = *pcVar2;
          pcVar2 = pcVar2 + 1;
        } while (cVar1 != '\0');
        if ((pcVar2 != local_50 + 1) && (*pcVar5 != '\0')) {
          RenderText(local_50,0x2d,local_6c,0x226,local_64,*(undefined4 *)(pcVar5 + 0xf0));
          iVar4 = *(int *)((int)in_ECX + 0x63e6) + 0x32;
        }
      }
      pcVar2 = pcVar5;
      do {
        cVar1 = *pcVar2;
        pcVar2 = pcVar2 + 1;
      } while (cVar1 != '\0');
      if (pcVar2 != pcVar5 + 1) {
        (**(code **)(*(int *)**(undefined4 **)((int)in_ECX + 0x63a2) + 0x38))
                  ((int *)**(undefined4 **)((int)in_ECX + 0x63a2),0,pcVar5,0xffffffff,local_60,0x400
                   ,0xff000000);
        RenderText(pcVar5,iVar4,local_6c,0x226,local_64,*(undefined4 *)(pcVar5 + 0xf4));
        iVar4 = (iStack_58 - local_60[0]) + 5 + iVar4;
      }
LAB_100673d5:
      RenderText(pcVar5 + 0x1c,iVar4,local_6c,0x226,local_64,*(undefined4 *)(pcVar5 + 0xf0));
    }
    else if ((iVar3 == 4) || (iVar3 == 8)) {
      if ((char)in_ECX[3] != '\0') {
        pcVar2 = local_50;
        do {
          cVar1 = *pcVar2;
          pcVar2 = pcVar2 + 1;
        } while (cVar1 != '\0');
        if (pcVar2 != local_50 + 1) {
          RenderText(local_50,0x2d,local_6c,0x226,local_64,*(undefined4 *)(pcVar5 + 0xf0));
          iVar4 = *(int *)((int)in_ECX + 0x63e6) + 0x32;
        }
      }
      goto LAB_100673d5;
    }
    local_6c = local_6c + 1 + *(int *)((int)in_ECX + 0x63e2);
    local_64 = *(int *)((int)in_ECX + 0x63e2) + 1 + local_6c;
    pcVar5 = pcVar5 + 0xfc;
    local_78 = local_78 + 1;
    if (local_78 == *in_ECX) {
      *(int *)((int)in_ECX + 0x12e) = local_64;
      return;
    }
  } while( true );
}

/* ---- 10067460 CChat::AddEntry  size=538  callers=4  [reversed] ----
 */
/* samp-re: reversed */

void CChat::AddEntry(undefined4 param_1,char *param_2,char *param_3,undefined4 param_4,
                    undefined4 param_5)

{
  char cVar1;
  char *pcVar2;
  __time32_t _Var3;
  int in_ECX;
  int iVar4;
  size_t _Count;
  undefined4 *puVar5;
  undefined2 *puVar6;
  undefined4 *puVar7;
  
  puVar5 = (undefined4 *)(in_ECX + 0x22e);
  puVar7 = (undefined4 *)(in_ECX + 0x132);
  for (iVar4 = 0x189c; iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar7 = *puVar5;
    puVar5 = puVar5 + 1;
    puVar7 = puVar7 + 1;
  }
  if (param_3 != (char *)0x0) {
    pcVar2 = param_3;
    do {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    if (0x18 < (uint)((int)pcVar2 - (int)(param_3 + 1))) {
      return;
    }
  }
  *(undefined4 *)(in_ECX + 0x6396) = param_1;
  *(undefined4 *)(in_ECX + 0x639a) = param_4;
  *(undefined4 *)(in_ECX + 0x639e) = param_5;
  _Var3 = FID_conflict___time32((__time32_t *)0x0);
  *(__time32_t *)(in_ECX + 0x62a6) = _Var3;
  if (param_3 == (char *)0x0) {
    *(undefined1 *)(in_ECX + 0x62aa) = 0;
  }
  else {
    pcVar2 = param_3;
    do {
      cVar1 = *pcVar2;
      pcVar2[(in_ECX + 0x62aa) - (int)param_3] = cVar1;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    puVar6 = (undefined2 *)(in_ECX + 0x62a9);
    do {
      pcVar2 = (char *)((int)puVar6 + 1);
      puVar6 = (undefined2 *)((int)puVar6 + 1);
    } while (*pcVar2 != '\0');
    *puVar6 = 0x3a;
  }
  WriteLog(param_1,param_2,param_3);
  if (*(int *)(in_ECX + 0x6396) == 2) {
    pcVar2 = param_2;
    do {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    if (0x48 < (uint)((int)pcVar2 - (int)(param_2 + 1))) {
      cVar1 = param_2[0x48];
      pcVar2 = param_2 + 0x48;
      for (_Count = 0x48; (cVar1 != ' ' && (_Count != 0)); _Count = _Count - 1) {
        cVar1 = param_2[_Count - 1];
      }
      if (0xc < (int)(0x48 - _Count)) {
        _strncpy((char *)(in_ECX + 0x62c6),param_2,0x48);
        *(undefined1 *)(in_ECX + 0x630e) = 0;
        puVar5 = (undefined4 *)(in_ECX + 0x22e);
        puVar7 = (undefined4 *)(in_ECX + 0x132);
        for (iVar4 = 0x189c; iVar4 != 0; iVar4 = iVar4 + -1) {
          *puVar7 = *puVar5;
          puVar5 = puVar5 + 1;
          puVar7 = puVar7 + 1;
        }
        *(undefined4 *)(in_ECX + 0x639e) = param_5;
        *(undefined4 *)(in_ECX + 0x6396) = param_1;
        *(undefined4 *)(in_ECX + 0x639a) = param_4;
        *(undefined1 *)(in_ECX + 0x62aa) = 0;
        iVar4 = (in_ECX + 0x62c6) - (int)pcVar2;
        do {
          cVar1 = *pcVar2;
          pcVar2[iVar4] = cVar1;
          pcVar2 = pcVar2 + 1;
        } while (cVar1 != '\0');
        *(undefined4 *)(in_ECX + 0x63da) = 1;
        return;
      }
      _strncpy((char *)(in_ECX + 0x62c6),param_2,_Count);
      *(undefined1 *)(_Count + 0x62c6 + in_ECX) = 0;
      puVar5 = (undefined4 *)(in_ECX + 0x22e);
      puVar7 = (undefined4 *)(in_ECX + 0x132);
      for (iVar4 = 0x189c; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar7 = *puVar5;
        puVar5 = puVar5 + 1;
        puVar7 = puVar7 + 1;
      }
      *(undefined4 *)(in_ECX + 0x6396) = param_1;
      *(undefined4 *)(in_ECX + 0x639e) = param_5;
      param_2 = param_2 + _Count + 1;
      *(undefined4 *)(in_ECX + 0x639a) = param_4;
      *(undefined1 *)(in_ECX + 0x62aa) = 0;
      iVar4 = (in_ECX + 0x62c6) - (int)param_2;
      do {
        cVar1 = *param_2;
        param_2[iVar4] = cVar1;
        param_2 = param_2 + 1;
      } while (cVar1 != '\0');
      *(undefined4 *)(in_ECX + 0x63da) = 1;
      return;
    }
  }
  _strncpy((char *)(in_ECX + 0x62c6),param_2,0x90);
  *(undefined1 *)(in_ECX + 0x6356) = 0;
  *(undefined4 *)(in_ECX + 0x63da) = 1;
  return;
}

/* ---- 10067680 CChat::Draw  size=202  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CChat::Draw(void)

{
  int *in_ECX;
  
  if (*(int *)((int)in_ECX + 0x11e) != 0) {
    if ((in_ECX[2] == 0) ||
       ((*(int *)(*(int *)((int)in_ECX + 0x11e) + 0x8e) == 100 - *in_ECX &&
        (*(int *)(g_pInput + 0x14e0) == 0)))) {
      (**(code **)(**(int **)((int)in_ECX + 0x11e) + 0x40))(0);
    }
    else {
      (**(code **)(**(int **)((int)in_ECX + 0x11e) + 0x40))(1);
    }
    if (in_ECX[2] != 0) {
      if ((*(int *)((int)in_ECX + 0x63b2) != 0) && (*(int *)((int)in_ECX + 0x63d6) != 0)) {
        (**(code **)(**(int **)((int)in_ECX + 0x63aa) + 0x20))(*(int **)((int)in_ECX + 0x63aa),0x10)
        ;
        (**(code **)(**(int **)((int)in_ECX + 0x63aa) + 0x24))
                  (*(int **)((int)in_ECX + 0x63aa),*(undefined4 *)((int)in_ECX + 0x63ba),0,0,0,
                   0xffffffff);
        (**(code **)(**(int **)((int)in_ECX + 0x63aa) + 0x2c))(*(int **)((int)in_ECX + 0x63aa));
        return;
      }
      (**(code **)(**(int **)((int)in_ECX + 0x63a6) + 0x20))(*(int **)((int)in_ECX + 0x63a6),0x10);
      RenderEntries();
      (**(code **)(**(int **)((int)in_ECX + 0x63a6) + 0x2c))(*(int **)((int)in_ECX + 0x63a6));
    }
  }
  return;
}

/* ---- 10067750 CChat::RenderToSurface  size=336  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CChat::RenderToSurface(void)

{
  int iVar1;
  DWORD DVar2;
  int in_ECX;
  
  if (((((*(int *)(in_ECX + 0x63b2) != 0) && (*(int *)(in_ECX + 0x63ae) != 0)) &&
       (*(int *)(in_ECX + 0x63b6) != 0)) &&
      ((*(int *)(in_ECX + 0x63ba) != 0 && (*(int *)(in_ECX + 0x63be) != 0)))) &&
     (**(int **)(in_ECX + 0x63a2) != 0)) {
    iVar1 = CGame::Unk_100A0210();
    if (iVar1 != 0) {
      *(undefined4 *)(in_ECX + 0x63d6) = 0;
      *(undefined4 *)(in_ECX + 0x63da) = 1;
      return;
    }
    if ((*(int *)(in_ECX + 8) != 0) &&
       ((*(int *)(in_ECX + 0x63da) != 0 ||
        (*(int *)(in_ECX + 0x63de) != *(int *)(*(int *)(in_ECX + 0x11e) + 0x8e))))) {
      (**(code **)(**(int **)(in_ECX + 0x63b6) + 0x14))
                (*(int **)(in_ECX + 0x63b6),*(undefined4 *)(in_ECX + 0x63be),0);
      (**(code **)(**(int **)(in_ECX + 0x63ae) + 0xac))(*(int **)(in_ECX + 0x63ae),0,0,3,0,0,0);
      (**(code **)(**(int **)(in_ECX + 0x63a6) + 0x20))(*(int **)(in_ECX + 0x63a6),0x10);
      (**(code **)(**(int **)(in_ECX + 0x63ae) + 0xe4))(*(int **)(in_ECX + 0x63ae),0x14,0xe);
      RenderEntries();
      (**(code **)(**(int **)(in_ECX + 0x63a6) + 0x2c))(*(int **)(in_ECX + 0x63a6));
      (**(code **)(**(int **)(in_ECX + 0x63b6) + 0x18))(*(int **)(in_ECX + 0x63b6),0);
      *(undefined4 *)(in_ECX + 0x63da) = 0;
      *(undefined4 *)(in_ECX + 0x63d6) = 1;
      DVar2 = GetTickCount();
      *(DWORD *)(in_ECX + 0x63d2) = DVar2;
      *(undefined4 *)(in_ECX + 0x63de) = *(undefined4 *)(*(int *)(in_ECX + 0x11e) + 0x8e);
    }
  }
  return;
}

/* ---- 100678a0 CChat::AddChatMessage  size=67  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CChat::AddChatMessage(undefined4 param_1,undefined4 param_2,char *param_3)

{
  char *pcVar1;
  char cVar2;
  char *pcVar3;
  int in_ECX;
  
  cVar2 = *param_3;
  pcVar3 = param_3;
  while (cVar2 != '\0') {
    if (('\0' < *pcVar3) && (*pcVar3 < ' ')) {
      *pcVar3 = ' ';
    }
    pcVar1 = pcVar3 + 1;
    pcVar3 = pcVar3 + 1;
    cVar2 = *pcVar1;
  }
  AddEntry(2,param_3,param_1,*(undefined4 *)(in_ECX + 0x122),param_2);
  return;
}

/* ---- 100678f0 CChat::AddDebugMessage  size=114  callers=16  [reversed] ----
 */
/* samp-re: reversed */

void CChat::AddDebugMessage(int param_1,char *param_2)

{
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  char local_208 [516];
  
  pcVar2 = local_208;
  for (iVar3 = 0x80; iVar3 != 0; iVar3 = iVar3 + -1) {
    pcVar2[0] = '\0';
    pcVar2[1] = '\0';
    pcVar2[2] = '\0';
    pcVar2[3] = '\0';
    pcVar2 = pcVar2 + 4;
  }
  _vsprintf(local_208,param_2,&stack0x0000000c);
  pcVar2 = local_208;
  while (local_208[0] != '\0') {
    if (('\0' < *pcVar2) && (*pcVar2 < ' ')) {
      *pcVar2 = ' ';
    }
    pcVar1 = pcVar2 + 1;
    pcVar2 = pcVar2 + 1;
    local_208[0] = *pcVar1;
  }
  AddEntry(4,local_208,0,*(undefined4 *)(param_1 + 0x126),0);
  return;
}

/* ---- 10067970 CChat::AddInfoMessage  size=114  callers=40  [reversed] ----
 */
/* samp-re: reversed */

void CChat::AddInfoMessage(int param_1,char *param_2)

{
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  char local_208 [516];
  
  pcVar2 = local_208;
  for (iVar3 = 0x80; iVar3 != 0; iVar3 = iVar3 + -1) {
    pcVar2[0] = '\0';
    pcVar2[1] = '\0';
    pcVar2[2] = '\0';
    pcVar2[3] = '\0';
    pcVar2 = pcVar2 + 4;
  }
  _vsprintf(local_208,param_2,&stack0x0000000c);
  pcVar2 = local_208;
  while (local_208[0] != '\0') {
    if (('\0' < *pcVar2) && (*pcVar2 < ' ')) {
      *pcVar2 = ' ';
    }
    pcVar1 = pcVar2 + 1;
    pcVar2 = pcVar2 + 1;
    local_208[0] = *pcVar1;
  }
  AddEntry(8,local_208,0,*(undefined4 *)(param_1 + 0x12a),0);
  return;
}

/* ---- 100679f0 CChat::AddMessage  size=86  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CChat::AddMessage(uint param_1,char *param_2)

{
  char cVar1;
  char *pcVar2;
  
  pcVar2 = param_2;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  if ((uint)((int)pcVar2 - (int)(param_2 + 1)) < 0x91) {
    game::InsertControlKeys(param_2,0xff);
    FilterInvalidChars(param_2);
    AddEntry(4,param_2,0,param_1 >> 8 | 0xff000000,0);
  }
  return;
}

/* ---- 10067a50 CChat::OnResetDevice  size=419  callers=3  [reversed] ----
 * strings: 'directmode'; 'ChatWindow: Using direct drawing mode.'; "ChatWindow: Can't create a render surface texture. Will use direct mode."; "ChatWindow: Can't create a render to surface. Will use direct mode."
 */
/* samp-re: reversed */

void CChat::OnResetDevice(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  int in_ECX;
  undefined4 unaff_EBX;
  undefined4 unaff_EBP;
  undefined4 *puVar4;
  undefined4 uStack_38;
  uint *puStack_34;
  
  puStack_34 = *(uint **)(in_ECX + 0x63be);
  puVar1 = (undefined4 *)(in_ECX + 0x63be);
  *(undefined4 *)(in_ECX + 0x63b2) = 1;
  if (puStack_34 != (uint *)0x0) {
    uStack_38 = 0x10067a79;
    (**(code **)(*puStack_34 + 8))();
    *puVar1 = 0;
  }
  puStack_34 = *(uint **)(in_ECX + 0x63ba);
  puVar2 = (undefined4 *)(in_ECX + 0x63ba);
  if (puStack_34 != (uint *)0x0) {
    uStack_38 = 0x10067a95;
    (**(code **)(*puStack_34 + 8))();
    *puVar2 = 0;
  }
  puStack_34 = *(uint **)(in_ECX + 0x63b6);
  if (puStack_34 != (uint *)0x0) {
    uStack_38 = 0x10067aab;
    (**(code **)(*puStack_34 + 8))();
    *(undefined4 *)(in_ECX + 0x63b6) = 0;
  }
  uStack_38 = 0;
  puStack_34 = (uint *)(in_ECX + 0x63c2);
  (**(code **)(**(int **)(in_ECX + 0x63ae) + 0x20))(*(int **)(in_ECX + 0x63ae));
  iVar3 = CConfig::GetIntValue("directmode");
  if (iVar3 != 0) {
    AddInfoMessage();
    UpdateFontMetrics();
    *(undefined4 *)(in_ECX + 0x63b2) = 0;
    return;
  }
  if (*(uint *)(in_ECX + 0x63c2) < 0x401) {
    iVar3 = dx::CreateTexture(*(undefined4 *)(in_ECX + 0x63ae),0x400,0x200,1,1,0x15,0,puVar2);
  }
  else {
    iVar3 = dx::CreateTexture(*(undefined4 *)(in_ECX + 0x63ae),0x800,0x400,1,1,0x15,0,puVar2);
  }
  if (iVar3 < 0) {
    AddInfoMessage();
    *(undefined4 *)(in_ECX + 0x63b2) = 0;
    return;
  }
  puVar4 = puVar1;
  (**(code **)(*(int *)*puVar2 + 0x48))((int *)*puVar2,0,puVar1);
  (**(code **)(*(int *)*puVar1 + 0x30))((int *)*puVar1,&uStack_38);
  iVar3 = dx::CreateRenderToSurface
                    (*(undefined4 *)(in_ECX + 0x63ae),unaff_EBP,unaff_EBX,puVar4,1,0x50,
                     in_ECX + 0x63b6);
  if (iVar3 < 0) {
    AddInfoMessage();
    UpdateFontMetrics();
    *(undefined4 *)(in_ECX + 0x63b2) = 0;
    return;
  }
  UpdateFontMetrics();
  *(undefined4 *)(in_ECX + 0x63d6) = 0;
  *(undefined4 *)(in_ECX + 0x63da) = 1;
  return;
}

/* ---- 10067c00 CChat::CChat  size=279  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CChat::CChat(undefined4 param_1,undefined4 param_2,char *param_3)

{
  char cVar1;
  char *pcVar2;
  FILE *_File;
  DWORD DVar3;
  undefined4 *in_ECX;
  int iVar4;
  undefined4 *puVar5;
  char *pcVar6;
  
  *(undefined4 *)((int)in_ECX + 0x63ae) = param_1;
  *(undefined4 *)((int)in_ECX + 0x63a2) = param_2;
  in_ECX[2] = 2;
  dx::CreateSprite(param_1,(int)in_ECX + 0x63a6);
  dx::CreateSprite(param_1,(int)in_ECX + 0x63aa);
  puVar5 = (undefined4 *)((int)in_ECX + 0x132);
  for (iVar4 = 0x189c; iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar5 = 0;
    puVar5 = puVar5 + 1;
  }
  *(undefined4 *)((int)in_ECX + 0x122) = 0xffffffff;
  *(undefined4 *)((int)in_ECX + 0x126) = 0xff88aa62;
  *(undefined4 *)((int)in_ECX + 0x12a) = 0xffa9c4e4;
  *in_ECX = 10;
  *(undefined1 *)(in_ECX + 3) = 0;
  if (param_3 != (char *)0x0) {
    pcVar2 = param_3;
    do {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    if (pcVar2 != param_3 + 1) {
      pcVar2 = (char *)((int)in_ECX + 0x11);
      pcVar6 = pcVar2;
      for (iVar4 = 0x41; iVar4 != 0; iVar4 = iVar4 + -1) {
        pcVar6[0] = '\0';
        pcVar6[1] = '\0';
        pcVar6[2] = '\0';
        pcVar6[3] = '\0';
        pcVar6 = pcVar6 + 4;
      }
      *pcVar6 = '\0';
      _strncpy(pcVar2,param_3,0x104);
      _File = (FILE *)crt::fopen(pcVar2,&DAT_100e9b44);
      if (_File != (FILE *)0x0) {
        *(undefined4 *)((int)in_ECX + 0xd) = 1;
        crt::fclose(_File);
      }
    }
  }
  *(undefined4 *)((int)in_ECX + 0x63be) = 0;
  *(undefined4 *)((int)in_ECX + 0x63ba) = 0;
  *(undefined4 *)((int)in_ECX + 0x63b6) = 0;
  DVar3 = GetTickCount();
  *(DWORD *)((int)in_ECX + 0x63d2) = DVar3;
  *(undefined4 *)((int)in_ECX + 0x63de) = 1;
  *(undefined4 *)((int)in_ECX + 0x11e) = 0;
  *(undefined4 *)((int)in_ECX + 0x116) = 0;
  *(undefined4 *)((int)in_ECX + 0x11a) = 0;
  OnResetDevice();
  return;
}

