/*
 * Module: gui/NetStats (own)
 * Range: 0x10060500-0x10061B00
 * Notes: "Client Network Stats", ctor 0x100605C0
 * Functions: 15
 */

/* ---- 10060580 CArchiveSAA2::ScalarDelete  size=43  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CArchiveSAA2::ScalarDelete(byte param_1)

{
  undefined4 *in_ECX;
  
  *in_ECX = &PTR_ScalarDelete_100e970c;
  if (*(char *)(in_ECX + 1) != '\0') {
    Unload();
  }
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 100605c0 CNetStats::CNetStats  size=38  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CNetStats::CNetStats(undefined4 param_1)

{
  DWORD DVar1;
  undefined4 *in_ECX;
  
  DVar1 = GetTickCount();
  in_ECX[2] = DVar1;
  in_ECX[1] = 0;
  *in_ECX = 0;
  in_ECX[4] = 0;
  in_ECX[3] = 0;
  in_ECX[5] = param_1;
  return;
}

/* ---- 100605f0 CNetStats::Draw  size=1320  callers=1  [reversed] ----
 * strings: 'Download Rate: %.2f KB/s\nUpload Rate: %.2f KB/s\n'; 'Vehicles: %u\nVehicle Models: %u\nVehicle Models Loaded: %u\nRWObjects: %u\nPed; 'OnFoot Send Rate: %u\n'; 'InCar Send Rate: %u\n'; 'Streaming Mem: %uMB Total: %uMB System: %uMB\n'; 'Process Mem: %uKB Working Set: %uKB\n'; 'Client Network Stats'
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CNetStats::Draw(void)

{
  ushort uVar1;
  CLocalPlayer *this;
  void *pvVar2;
  char cVar3;
  int iVar4;
  DWORD DVar5;
  uint uVar6;
  char *pcVar7;
  int iVar8;
  HANDLE Process;
  BOOL BVar9;
  uint *in_ECX;
  int iVar10;
  char *pcVar11;
  undefined4 *puVar12;
  uint uVar13;
  undefined4 *puVar14;
  char acStackY_370 [260];
  undefined4 uStackY_26c;
  PROCESS_MEMORY_COUNTERS *ppsmemCounters;
  char *pcStack_22c;
  PROCESS_MEMORY_COUNTERS PStack_210;
  undefined4 auStack_1e0 [54];
  char acStack_108 [260];
  
  if (((g_pNetGame != 0) && (*(int **)(g_pNetGame + 0x2c) != (int *)0x0)) &&
     (cVar3 = (**(code **)(**(int **)(g_pNetGame + 0x2c) + 0x48))(), cVar3 != '\0')) {
    iVar4 = (**(code **)(**(int **)(g_pNetGame + 0x2c) + 0xcc))();
    DVar5 = GetTickCount();
    if (1000 < DVar5 - in_ECX[2]) {
      DVar5 = GetTickCount();
      in_ECX[2] = DVar5;
      in_ECX[4] = (*(uint *)(iVar4 + 0xd8) >> 3 | *(int *)(iVar4 + 0xdc) << 0x1d) - in_ECX[1];
      in_ECX[1] = *(uint *)(iVar4 + 0xd8) >> 3 | *(int *)(iVar4 + 0xdc) << 0x1d;
      in_ECX[3] = (*(uint *)(iVar4 + 0xb8) >> 3 | *(int *)(iVar4 + 0xbc) << 0x1d) - *in_ECX;
      *in_ECX = *(uint *)(iVar4 + 0xb8) >> 3 | *(int *)(iVar4 + 0xbc) << 0x1d;
    }
    this = *(CLocalPlayer **)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) + 0x2f3a);
    pvVar2 = this->pPed;
    PrintStats((char *)&DAT_10129d38,"Download Rate: %.2f KB/s\nUpload Rate: %.2f KB/s\n");
    puVar14 = auStack_1e0;
    for (iVar4 = 0x35; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar14 = 0;
      puVar14 = puVar14 + 1;
    }
    iVar4 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
    uVar13 = 0;
    if (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14) != 0) {
      CObjectPool::GetCount();
    }
    if (iVar4 != 0) {
      CGame::GetLoadedVehicleModelCount();
      do {
        if ((ushort)uVar13 < 2000) {
          uVar6 = uVar13 & 0xffff;
          iVar8 = *(int *)(iVar4 + 0x3074 + uVar6 * 4);
          if (iVar8 != 0) {
            if (iVar8 == 0) {
              iVar10 = 0;
            }
            else {
              iVar10 = *(int *)(iVar4 + 0x1134 + uVar6 * 4);
            }
            if (*(int *)(iVar10 + 0x4c) != 0) {
              if (iVar8 == 0) {
                iVar8 = 0;
              }
              else {
                iVar8 = *(int *)(iVar4 + 0x1134 + uVar6 * 4);
              }
              uVar1 = *(ushort *)(*(int *)(iVar8 + 0x4c) + 0x22);
              acStackY_370[uVar1] = acStackY_370[uVar1] + '\x01';
            }
          }
        }
        uVar13 = uVar13 + 1;
      } while (uVar13 != 2000);
      iVar4 = 0;
      do {
        iVar4 = iVar4 + 1;
      } while (iVar4 != 0xd4);
      game::FreeIdeSlots();
      CGame::Unk_1009F9E0();
      CGame::GetRwObjectCount();
      uStackY_26c = 0x1006083d;
      PrintStats(acStack_108,
                 "Vehicles: %u\nVehicle Models: %u\nVehicle Models Loaded: %u\nRWObjects: %u\nPedSlotsUsed: %u\nObjectSlotsUsed: %u\nShotCompMode: %u\nFreeIDEs: %u\n"
                );
      pcVar7 = acStack_108;
      do {
        cVar3 = *pcVar7;
        pcVar7 = pcVar7 + 1;
      } while (cVar3 != '\0');
      uVar13 = (int)pcVar7 - (int)acStack_108;
      pcVar7 = (char *)0x10129d37;
      do {
        pcVar11 = pcVar7 + 1;
        pcVar7 = pcVar7 + 1;
      } while (*pcVar11 != '\0');
      pcVar11 = acStack_108;
      for (uVar6 = uVar13 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
        *(undefined4 *)pcVar7 = *(undefined4 *)pcVar11;
        pcVar11 = pcVar11 + 4;
        pcVar7 = pcVar7 + 4;
      }
      for (uVar13 = uVar13 & 3; uVar13 != 0; uVar13 = uVar13 - 1) {
        *pcVar7 = *pcVar11;
        pcVar11 = pcVar11 + 1;
        pcVar7 = pcVar7 + 1;
      }
    }
    if (pvVar2 != (void *)0x0) {
      iVar4 = CPlayerPed::Unk_100AB5E0();
      if (iVar4 == 0) {
        CLocalPlayer::GetOnfootSendRate(this);
        pcVar7 = "OnFoot Send Rate: %u\n";
      }
      else {
        CLocalPlayer::GetIncarSendRate(this);
        pcVar7 = "InCar Send Rate: %u\n";
      }
      PrintStats((char *)&DAT_10125d38,pcVar7);
      pcVar7 = (char *)&DAT_10125d38;
      do {
        pcVar11 = pcVar7;
        pcVar7 = pcVar11 + 1;
      } while (*pcVar11 != '\0');
      puVar14 = (undefined4 *)0x10129d37;
      do {
        pcVar7 = (char *)((int)puVar14 + 1);
        puVar14 = (undefined4 *)((int)puVar14 + 1);
      } while (*pcVar7 != '\0');
      puVar12 = &DAT_10125d38;
      for (uVar13 = (uint)(pcVar11 + -0x10125d37) >> 2; uVar13 != 0; uVar13 = uVar13 - 1) {
        *puVar14 = *puVar12;
        puVar12 = puVar12 + 1;
        puVar14 = puVar14 + 1;
      }
      for (uVar13 = (uint)(pcVar11 + -0x10125d37) & 3; uVar13 != 0; uVar13 = uVar13 - 1) {
        *(undefined1 *)puVar14 = *(undefined1 *)puVar12;
        puVar12 = (undefined4 *)((int)puVar12 + 1);
        puVar14 = (undefined4 *)((int)puVar14 + 1);
      }
    }
    if (g_pGame != 0) {
      iVar4 = CGame::GetStreamingMemUsed();
      iVar8 = CGame::GetStreamingMemTotal();
      if ((iVar4 != 0) && (iVar8 != 0)) {
        PrintStats((char *)&DAT_10125d38,"Streaming Mem: %uMB Total: %uMB System: %uMB\n");
      }
      pcVar7 = (char *)&DAT_10125d38;
      do {
        pcVar11 = pcVar7;
        pcVar7 = pcVar11 + 1;
      } while (*pcVar11 != '\0');
      puVar14 = (undefined4 *)0x10129d37;
      do {
        pcVar7 = (char *)((int)puVar14 + 1);
        puVar14 = (undefined4 *)((int)puVar14 + 1);
      } while (*pcVar7 != '\0');
      puVar12 = &DAT_10125d38;
      for (uVar13 = (uint)(pcVar11 + -0x10125d37) >> 2; uVar13 != 0; uVar13 = uVar13 - 1) {
        *puVar14 = *puVar12;
        puVar12 = puVar12 + 1;
        puVar14 = puVar14 + 1;
      }
      for (uVar13 = (uint)(pcVar11 + -0x10125d37) & 3; uVar13 != 0; uVar13 = uVar13 - 1) {
        *(undefined1 *)puVar14 = *(undefined1 *)puVar12;
        puVar12 = (undefined4 *)((int)puVar12 + 1);
        puVar14 = (undefined4 *)((int)puVar14 + 1);
      }
    }
    PStack_210.cb = 0;
    PStack_210.PageFaultCount = 0;
    PStack_210.PeakWorkingSetSize = 0;
    PStack_210.WorkingSetSize = 0;
    PStack_210.QuotaPeakPagedPoolUsage = 0;
    PStack_210.QuotaPagedPoolUsage = 0;
    PStack_210.QuotaPeakNonPagedPoolUsage = 0;
    PStack_210.QuotaNonPagedPoolUsage = 0;
    ppsmemCounters = &PStack_210;
    PStack_210.PagefileUsage = 0;
    DVar5 = 0x28;
    PStack_210.PeakPagefileUsage = 0;
    Process = GetCurrentProcess();
    BVar9 = GetProcessMemoryInfoThunk(Process,ppsmemCounters,DVar5);
    if (BVar9 != 0) {
      PrintStats((char *)&DAT_10125d38,"Process Mem: %uKB Working Set: %uKB\n");
      pcVar7 = (char *)&DAT_10125d38;
      do {
        pcVar11 = pcVar7;
        pcVar7 = pcVar11 + 1;
      } while (*pcVar11 != '\0');
      puVar14 = (undefined4 *)0x10129d37;
      do {
        pcVar7 = (char *)((int)puVar14 + 1);
        puVar14 = (undefined4 *)((int)puVar14 + 1);
      } while (*pcVar7 != '\0');
      puVar12 = &DAT_10125d38;
      for (uVar13 = (uint)(pcVar11 + -0x10125d37) >> 2; uVar13 != 0; uVar13 = uVar13 - 1) {
        *puVar14 = *puVar12;
        puVar12 = puVar12 + 1;
        puVar14 = puVar14 + 1;
      }
      for (uVar13 = (uint)(pcVar11 + -0x10125d37) & 3; uVar13 != 0; uVar13 = uVar13 - 1) {
        *(undefined1 *)puVar14 = *(undefined1 *)puVar12;
        puVar12 = (undefined4 *)((int)puVar12 + 1);
        puVar14 = (undefined4 *)((int)puVar14 + 1);
      }
    }
    RakNet::StatisticsToString();
    pcVar7 = (char *)&DAT_10125d38;
    do {
      pcVar11 = pcVar7;
      pcVar7 = pcVar11 + 1;
    } while (*pcVar11 != '\0');
    puVar14 = (undefined4 *)0x10129d37;
    do {
      pcVar7 = (char *)((int)puVar14 + 1);
      puVar14 = (undefined4 *)((int)puVar14 + 1);
    } while (*pcVar7 != '\0');
    puVar12 = &DAT_10125d38;
    for (uVar13 = (uint)(pcVar11 + -0x10125d37) >> 2; uVar13 != 0; uVar13 = uVar13 - 1) {
      *puVar14 = *puVar12;
      puVar12 = puVar12 + 1;
      puVar14 = puVar14 + 1;
    }
    for (uVar13 = (uint)(pcVar11 + -0x10125d37) & 3; uVar13 != 0; uVar13 = uVar13 - 1) {
      *(undefined1 *)puVar14 = *(undefined1 *)puVar12;
      puVar12 = (undefined4 *)((int)puVar12 + 1);
      puVar14 = (undefined4 *)((int)puVar14 + 1);
    }
    CFonts::MeasureText();
    CFonts::MeasureText();
    iVar4 = 0;
    pcStack_22c = (char *)&DAT_10129d38;
    CFonts::RenderText();
    cVar3 = (char)DAT_10129d38;
    while (cVar3 != '\0') {
      cVar3 = *pcStack_22c;
      (&DAT_10125938)[iVar4] = cVar3;
      if (cVar3 == '\n') {
        (&DAT_10125938)[iVar4] = 0;
        CFonts::RenderText();
        iVar4 = 0;
      }
      else {
        iVar4 = iVar4 + 1;
      }
      pcVar7 = pcStack_22c + 1;
      pcStack_22c = pcStack_22c + 1;
      cVar3 = *pcVar7;
    }
  }
  return;
}

/* ---- 10060b50 CChat::ToggleMode  size=47  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CChat::ToggleMode(void)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 8);
  *(undefined4 *)(in_ECX + 0x63da) = 1;
  if (iVar1 == 0) {
    *(undefined4 *)(in_ECX + 8) = 2;
    return;
  }
  if (iVar1 == 1) {
    *(undefined4 *)(in_ECX + 8) = 0;
    return;
  }
  if (iVar1 == 2) {
    *(undefined4 *)(in_ECX + 8) = 1;
  }
  return;
}

/* ---- 10060ba0 wnd::ToggleWindowed  size=68  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void wnd::ToggleWindowed(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = _DAT_00c97c18;
  iVar1 = _DAT_00c97c48 + _DAT_00c97c18 * 0x14;
  *(uint *)(iVar1 + 0x10) = (uint)(*(int *)(iVar1 + 0x10) == 0);
  _DAT_00c97c18 = 0xffffffff;
  (*(code *)0x745c70)(iVar2);
  _DAT_00c97c18 = iVar2;
  return;
}

/* ---- 10060bf0 wnd::OnKeyUp  size=403  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 wnd::OnKeyUp(undefined4 param_1)

{
  char cVar1;
  
  switch(param_1) {
  case 0xd:
    if ((g_pDialog != 0) && (*(int *)(g_pDialog + 0x28) != 0)) {
      CDialog::Close(1);
      return 0;
    }
    break;
  case 0x1b:
    if ((*(int *)(g_pInput + 0x14e0) != 0) && (cVar1 = CInput::Unk_100690A0(), cVar1 == '\0'))
    goto LAB_10060d2d;
    break;
  case 0x21:
    if (((g_pNetGame != 0) && (g_pChat != 0)) && (cVar1 = CInput::Unk_100690A0(), cVar1 == '\0')) {
      CChat::PageUp();
      return 0;
    }
    break;
  case 0x22:
    if (((g_pNetGame != 0) && (g_pChat != 0)) && (cVar1 = CInput::Unk_100690A0(), cVar1 == '\0')) {
      CChat::PageDown();
      return 0;
    }
    break;
  case 0x26:
    if ((*(int *)(g_pInput + 0x14e0) != 0) && (cVar1 = CInput::Unk_100690A0(), cVar1 == '\0')) {
      CInput::HistoryUp();
      return 0;
    }
    break;
  case 0x28:
    if ((*(int *)(g_pInput + 0x14e0) != 0) && (cVar1 = CInput::Unk_100690A0(), cVar1 == '\0')) {
      CInput::HistoryDown();
    }
    break;
  case 0x6d:
    if (g_bDebugCommands != 0) {
      Cmd::rs(&DAT_100e59c9);
      return 0;
    }
    break;
  case 0x75:
    if (*(int *)(g_pInput + 0x14e0) == 0) {
      CInput::Open();
      return 0;
    }
LAB_10060d2d:
    CInput::Close();
    return 0;
  case 0x76:
    CChat::ToggleMode();
    return 0;
  case 0x77:
    DAT_1012dd3c = 1;
    return 0;
  case 0x78:
    *g_pDeathWindow = (uint)(*g_pDeathWindow == 0);
    return 0;
  }
  return 0;
}

/* ---- 10060e20 wnd::OnChar  size=185  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 wnd::OnChar(int param_1)

{
  int iVar1;
  
  if ((g_pInput == 0) || (*(int *)(g_pInput + 0x14e0) == 0)) {
    if ((g_pScoreboard == (int *)0x0) || (*g_pScoreboard == 0)) {
      if ((g_pDialog == 0) || (*(int *)(g_pDialog + 0x28) == 0)) {
        if (((param_1 == 0x54) || ((param_1 == 0x60 || (param_1 == 0x74)))) &&
           ((g_pInput != 0 && ((g_pDialog == 0 || (*(int *)(g_pDialog + 0x28) == 0)))))) {
          iVar1 = CGame::Unk_100A0210();
          if (iVar1 == 0) {
            CInput::Open();
            return 1;
          }
        }
      }
      else if (param_1 == 0x1b) {
        CDialog::Close(0);
        return 1;
      }
    }
    else if (param_1 == 0x1b) {
      CScoreboard::Close(1);
      return 1;
    }
  }
  else if (param_1 == 0x1b) {
    CInput::Close();
    return 1;
  }
  return 0;
}

/* ---- 10060ee0 wnd::WndProc  size=1584  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

LRESULT wnd::WndProc(HWND param_1,uint param_2,WPARAM param_3,LPARAM param_4)

{
  char cVar1;
  int iVar2;
  LRESULT LVar3;
  short sVar4;
  int iStack_10;
  int iStack_c;
  int iStack_8;
  int iStack_4;
  short sVar5;
  
  if (10 < DAT_1026e918) {
    return 0;
  }
  if (((((param_2 == 0x1c) && (param_3 == 1)) && (g_pGame != 0)) &&
      ((g_pD3DDevice != (int *)0x0 && (iVar2 = CGame::Unk_100A0210(), iVar2 == 0)))) &&
     (*(int *)(g_pGame + 0x61) == 0)) {
    (**(code **)(*g_pD3DDevice + 0x30))(g_pD3DDevice,0);
  }
  if (g_pInput != 0) {
    CInput::MsgProc(param_2,param_3,param_4);
  }
  if (g_pDialog != 0) {
    CDialog::MsgProc(param_2,param_3,param_4);
  }
  if (((DAT_1026e96c == 0) || (g_pInput == 0)) ||
     ((*(int *)(g_pInput + 0x14e0) == 0 || (iVar2 = CGame::Unk_100A0210(), iVar2 != 0)))) {
    if ((g_pScoreboard != (int *)0x0) && (DAT_1026e970 != 0)) {
      iVar2 = CGame::Unk_100A0210();
      if ((iVar2 == 0) && ((param_2 == 0x101 && (param_3 == 9)))) {
        if (*g_pScoreboard == 0) {
          if (*(int *)(DAT_1026e89c + 0x24) == 0) {
            CScoreboard::Enable();
          }
        }
        else {
          CScoreboard::Close(1);
        }
      }
      if ((*g_pScoreboard != 0) && (iVar2 = CGame::Unk_100A0210(), iVar2 == 0)) {
        CDXUTDialog::MsgProc(param_1,param_2,param_3,param_4);
      }
    }
  }
  else {
    cVar1 = CDXUTDialog::MsgProc(param_1,param_2,param_3,param_4);
    if (cVar1 != '\0') {
      return 0;
    }
    if (((param_2 == 0x101) || (param_2 == 0x100)) && (param_3 == 0xd)) {
      return 0;
    }
    if ((param_2 == 0x102) && (param_3 == 10)) {
      return 0;
    }
  }
  if (((g_pClassSelectionDialog != 0) && (*(char *)(g_pClassSelectionDialog + 0x13) != '\0')) &&
     (iVar2 = CGame::Unk_100A0210(), iVar2 == 0)) {
    CDXUTDialog::MsgProc(param_1,param_2,param_3,param_4);
  }
  if (((((g_pDialog != 0) && (DAT_1026e978 != 0)) && (*(int *)(g_pDialog + 0x28) != 0)) &&
      ((*g_pScoreboard == 0 && (*(int *)(g_pInput + 0x14e0) == 0)))) &&
     ((iVar2 = CGame::Unk_100A0210(), iVar2 == 0 &&
      (cVar1 = CDXUTDialog::MsgProc(param_1,param_2,param_3,param_4), cVar1 != '\0')))) {
    if (((param_2 == 0x102) && (param_3 == 0x1b)) &&
       (cVar1 = CDialog::Unk_1006EDA0(), cVar1 == '\0')) {
      CDialog::Close(0);
    }
    return 0;
  }
  if (g_pObjEditA != 0) {
    iVar2 = CObjectEdit::OnMouseMessage(param_2,param_3,param_4);
    if (iVar2 != 0) {
      return 0;
    }
    if (((*(int *)(g_pObjEditA + 0x80) != 0) && (param_2 == 0x102)) && (param_3 == 0x1b)) {
      CObjectEdit::Stop(0);
      return 0;
    }
  }
  if (g_pObjectSelection != (int *)0x0) {
    iVar2 = CObjectSelection::OnMouseMessage(param_2,param_3,param_4);
    if (iVar2 != 0) {
      return 0;
    }
    if (((*g_pObjectSelection != 0) && (param_2 == 0x102)) && (param_3 == 0x1b)) {
      CObjectSelection::Enable(0);
      return 0;
    }
  }
  if (g_pTextDrawSelection != (int *)0x0) {
    iVar2 = CTextDrawSelection::OnMouseMessage(param_2,param_3,param_4);
    if (iVar2 != 0) {
      return 0;
    }
    if (((*g_pTextDrawSelection != 0) && (param_2 == 0x102)) && (param_3 == 0x1b)) {
      CTextDrawSelection::Disable();
      return 0;
    }
  }
  if ((((((DAT_1026e89c != 0) && (DAT_1026e97c != 0)) && (*(int *)(DAT_1026e89c + 0x24) != 0)) &&
       ((*g_pScoreboard == 0 && (*(int *)(g_pInput + 0x14e0) == 0)))) &&
      (iVar2 = CGame::Unk_100A0210(), iVar2 == 0)) &&
     (cVar1 = CDXUTDialog::MsgProc(param_1,param_2,param_3,param_4), cVar1 != '\0')) {
    return 0;
  }
  if (param_2 < 0x103) {
    if (param_2 == 0x102) {
      OnChar(param_3);
    }
    else {
      switch(param_2) {
      case 8:
        if ((g_pScoreboard != (int *)0x0) && (*g_pScoreboard != 0)) {
          CScoreboard::Close(1);
        }
        if ((g_pInput != 0) && (*(int *)(g_pInput + 0x14e0) != 0)) {
          CInput::Close();
        }
        if ((g_pClassSelectionDialog != 0) && (*(char *)(g_pClassSelectionDialog + 0x13) != '\0')) {
          CGame::Unk_1009FFE0(0,1);
        }
        CGame::Unk_1009FEC0();
        break;
      case 0x20:
        if (DAT_1012dd40 == 0) {
          SetCursor((HCURSOR)0x0);
          DAT_1012dd40 = 1;
        }
        return 1;
      case 0x100:
        if (param_3 == 0x1b) {
          if ((g_pInput != 0) && (*(int *)(g_pInput + 0x14e0) != 0)) {
            return 0;
          }
          if ((g_pScoreboard != (int *)0x0) && (*g_pScoreboard != 0)) {
            return 0;
          }
          if ((g_pDialog != 0) && (*(int *)(g_pDialog + 0x28) != 0)) {
            return 0;
          }
          if ((DAT_1026e89c != 0) && (*(int *)(DAT_1026e89c + 0x24) != 0)) {
            return 0;
          }
          if ((g_pClassSelectionDialog != 0) && (*(char *)(g_pClassSelectionDialog + 0x13) != '\0'))
          {
            return 0;
          }
          if ((g_pObjEditA != 0) && (*(int *)(g_pObjEditA + 0x80) != 0)) {
            return 0;
          }
          if ((g_pObjectSelection != (int *)0x0) && (*g_pObjectSelection != 0)) {
            return 0;
          }
          if ((g_pTextDrawSelection != (int *)0x0) && (*g_pTextDrawSelection != 0)) {
            return 0;
          }
        }
        break;
      case 0x101:
        OnKeyUp(param_3);
      }
    }
  }
  else if (param_2 < 0x203) {
    if (param_2 == 0x202) {
      if (_DAT_1012dd44 != 0) {
        if ((g_pInput != 0) && (*(int *)(g_pInput + 0x14e0) != 0)) {
          CInput::Close();
        }
        _DAT_1012dd44 = 0;
        return 0;
      }
      if (_DAT_1012dd48 != 0) {
        if ((g_pScoreboard != (int *)0x0) && (*g_pScoreboard != 0)) {
          CScoreboard::Close(1);
        }
        _DAT_1012dd48 = 0;
        return 0;
      }
    }
    else if (param_2 == 0x105) {
      if (param_3 == 0xd) {
        ToggleWindowed();
      }
    }
    else if (param_2 == 0x201) {
      sVar4 = (short)param_4;
      sVar5 = (short)((uint)param_4 >> 0x10);
      if ((g_pScoreboard == (int *)0x0) || (*g_pScoreboard == 0)) {
        if ((g_pInput != 0) &&
           (((*(int *)(g_pInput + 0x14e0) != 0 && (*(int *)(g_pObjEditA + 0x80) == 0)) &&
            (*g_pObjectSelection == 0)))) {
          CInput::GetRect(&iStack_10);
          if ((((sVar4 < iStack_10) || (iStack_8 < sVar4)) || (sVar5 < iStack_c)) ||
             (iStack_4 < sVar5)) {
            _DAT_1012dd44 = 1;
            return 0;
          }
        }
      }
      else {
        CScoreboard::GetRect(&iStack_10);
        if (((sVar4 < iStack_10) || (iStack_8 < sVar4)) ||
           ((sVar5 < iStack_c || (iStack_4 < sVar5)))) {
          _DAT_1012dd48 = 1;
          return 0;
        }
      }
    }
  }
  else if (((param_2 == 0x20a) && (*(int *)(g_pInput + 0x14e0) != 0)) &&
          (*(int *)(g_pChat + 8) != 0)) {
    CChat::Scroll((int)(short)(param_3 >> 0x10) / 0x78);
    return 0;
  }
  LVar3 = CallWindowProcA(DAT_1012dd38,param_1,param_2,param_3,param_4);
  return LVar3;
}

/* ---- 10061750 wnd::InstallWndProc  size=48  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void wnd::InstallWndProc(void)

{
  HWND hWnd;
  
  hWnd = _DAT_00c97c1c;
  if (_DAT_00c97c1c != (HWND)0x0) {
    DAT_1012dd38 = (code *)GetWindowLongA(_DAT_00c97c1c,-4);
    if (DAT_1012dd38 != WndProc) {
      SetWindowLongA(hWnd,-4,0x10060ee0);
    }
  }
  return;
}

/* ---- 10061780 wnd::SetupGameWindow  size=110  callers=1  [reversed] ----
 * strings: 'GTA:SA:MP'
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 wnd::SetupGameWindow(void)

{
  HWND hWnd;
  HWND hWnd_00;
  DWORD DVar1;
  
  hWnd = _DAT_00c97c1c;
  if (_DAT_00c97c1c != (HWND)0x0) {
    DVar1 = GetClassLongA(_DAT_00c97c1c,-0x1a);
    SetClassLongA(hWnd,-0x1a,DVar1 | 8);
    hWnd_00 = _DAT_00c97c1c;
    if (_DAT_00c97c1c != (HWND)0x0) {
      DAT_1012dd38 = (code *)GetWindowLongA(_DAT_00c97c1c,-4);
      if (DAT_1012dd38 != WndProc) {
        SetWindowLongA(hWnd_00,-4,0x10060ee0);
      }
    }
    SetWindowTextA(hWnd,"GTA:SA:MP");
    IsWindowUnicode(hWnd);
    return 1;
  }
  return 0;
}

/* ---- 100617f0 std::string::append_substr  size=233  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void std::string::append_substr(int param_1,uint param_2,uint param_3)

{
  uint uVar1;
  undefined4 *puVar2;
  int in_ECX;
  uint uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  
  if (*(uint *)(param_1 + 0x14) < param_2) {
    Xran();
  }
  uVar1 = *(int *)(param_1 + 0x14) - param_2;
  if (uVar1 < param_3) {
    param_3 = uVar1;
  }
  if (-*(int *)(in_ECX + 0x14) - 1U <= param_3) {
    Xlen();
  }
  if (param_3 != 0) {
    uVar1 = *(int *)(in_ECX + 0x14) + param_3;
    if (uVar1 == 0xffffffff) {
      Xlen();
    }
    if (*(uint *)(in_ECX + 0x18) < uVar1) {
      _Copy(uVar1,*(undefined4 *)(in_ECX + 0x14));
    }
    else if (uVar1 == 0) {
      *(undefined4 *)(in_ECX + 0x14) = 0;
      if (*(uint *)(in_ECX + 0x18) < 0x10) {
        *(undefined1 *)(in_ECX + 4) = 0;
        return;
      }
      **(undefined1 **)(in_ECX + 4) = 0;
      return;
    }
    if (uVar1 != 0) {
      if (*(uint *)(param_1 + 0x18) < 0x10) {
        param_1 = param_1 + 4;
      }
      else {
        param_1 = *(int *)(param_1 + 4);
      }
      puVar4 = (undefined4 *)(in_ECX + 4);
      puVar2 = puVar4;
      if (0xf < *(uint *)(in_ECX + 0x18)) {
        puVar2 = (undefined4 *)*puVar4;
      }
      puVar5 = (undefined4 *)(param_2 + param_1);
      puVar2 = (undefined4 *)(*(int *)(in_ECX + 0x14) + (int)puVar2);
      for (uVar3 = param_3 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
        *puVar2 = *puVar5;
        puVar5 = puVar5 + 1;
        puVar2 = puVar2 + 1;
      }
      for (param_3 = param_3 & 3; param_3 != 0; param_3 = param_3 - 1) {
        *(undefined1 *)puVar2 = *(undefined1 *)puVar5;
        puVar5 = (undefined4 *)((int)puVar5 + 1);
        puVar2 = (undefined4 *)((int)puVar2 + 1);
      }
      *(uint *)(in_ECX + 0x14) = uVar1;
      if (0xf < *(uint *)(in_ECX + 0x18)) {
        puVar4 = (undefined4 *)*puVar4;
      }
      *(undefined1 *)((int)puVar4 + uVar1) = 0;
    }
  }
  return;
}

/* ---- 100618e0 std::string::append  size=271  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void std::string::append(undefined4 *param_1,uint param_2)

{
  undefined4 *puVar1;
  int iVar2;
  int in_ECX;
  undefined4 *puVar3;
  uint uVar4;
  uint uVar5;
  
  uVar5 = *(uint *)(in_ECX + 0x18);
  if (uVar5 < 0x10) {
    puVar1 = (undefined4 *)(in_ECX + 4);
  }
  else {
    puVar1 = *(undefined4 **)(in_ECX + 4);
  }
  if (puVar1 <= param_1) {
    puVar1 = (undefined4 *)(in_ECX + 4);
    puVar3 = puVar1;
    if (0xf < uVar5) {
      puVar3 = (undefined4 *)*puVar1;
    }
    if (param_1 < (undefined4 *)(*(int *)(in_ECX + 0x14) + (int)puVar3)) {
      if (0xf < uVar5) {
        puVar1 = (undefined4 *)*puVar1;
      }
      append_substr(in_ECX,(int)param_1 - (int)puVar1,param_2);
      return;
    }
  }
  if (-*(int *)(in_ECX + 0x14) - 1U <= param_2) {
    Xlen();
  }
  if (param_2 != 0) {
    uVar5 = *(int *)(in_ECX + 0x14) + param_2;
    if (uVar5 == 0xffffffff) {
      Xlen();
    }
    if (*(uint *)(in_ECX + 0x18) < uVar5) {
      _Copy(uVar5,*(undefined4 *)(in_ECX + 0x14));
    }
    else if (uVar5 == 0) {
      *(undefined4 *)(in_ECX + 0x14) = 0;
      if (*(uint *)(in_ECX + 0x18) < 0x10) {
        *(undefined1 *)(in_ECX + 4) = 0;
        return;
      }
      **(undefined1 **)(in_ECX + 4) = 0;
      return;
    }
    if (uVar5 != 0) {
      if (*(uint *)(in_ECX + 0x18) < 0x10) {
        iVar2 = in_ECX + 4;
      }
      else {
        iVar2 = *(int *)(in_ECX + 4);
      }
      puVar1 = (undefined4 *)(*(int *)(in_ECX + 0x14) + iVar2);
      for (uVar4 = param_2 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
        *puVar1 = *param_1;
        param_1 = param_1 + 1;
        puVar1 = puVar1 + 1;
      }
      for (param_2 = param_2 & 3; param_2 != 0; param_2 = param_2 - 1) {
        *(undefined1 *)puVar1 = *(undefined1 *)param_1;
        param_1 = (undefined4 *)((int)param_1 + 1);
        puVar1 = (undefined4 *)((int)puVar1 + 1);
      }
      *(uint *)(in_ECX + 0x14) = uVar5;
      if (0xf < *(uint *)(in_ECX + 0x18)) {
        *(undefined1 *)(*(int *)(in_ECX + 4) + uVar5) = 0;
        return;
      }
      *(undefined1 *)(in_ECX + 4 + uVar5) = 0;
    }
  }
  return;
}

/* ---- 100619f0 std::string::append_sz  size=34  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void std::string::append_sz(char *param_1)

{
  char cVar1;
  char *pcVar2;
  
  pcVar2 = param_1;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  append(param_1,(int)pcVar2 - (int)(param_1 + 1));
  return;
}

/* ---- 10061a20 std::string::operator+=  size=34  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void std::string::operator+=(char *param_1)

{
  char cVar1;
  char *pcVar2;
  
  pcVar2 = param_1;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  append(param_1,(int)pcVar2 - (int)(param_1 + 1));
  return;
}

/* ---- 10061a50 std::operator+  size=167  callers=1  [reversed] ----
 */
/* WARNING: Removing unreachable block (ram,0x10061ad7) */
/* samp-re: reversed */

int std::operator+(int param_1,undefined4 param_2,char *param_3)

{
  char cVar1;
  char *pcVar2;
  undefined4 uVar3;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e3fd8;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  string::assign_substr(param_2,0,0xffffffff);
  local_4 = 0;
  pcVar2 = param_3;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  uVar3 = string::append(param_3,(int)pcVar2 - (int)(param_3 + 1));
  *(undefined4 *)(param_1 + 0x18) = 0xf;
  *(undefined4 *)(param_1 + 0x14) = 0;
  *(undefined1 *)(param_1 + 4) = 0;
  string::assign_substr(uVar3,0,0xffffffff);
  ExceptionList = local_c;
  return param_1;
}

