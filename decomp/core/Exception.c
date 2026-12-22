/*
 * Module: core/Exception (own)
 * Range: 0x1005F900-0x10060500
 * Notes: "Thanks for reporting this problem.", register dump
 * Functions: 16
 */

/* ---- 1005fa20 crash::AppendGameState  size=290  callers=1  [reversed] ----
 * strings: '\nState Information: Ped Context: %u\n'; 'P%u (%u,%u) '
 */
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* samp-re: reversed */

void crash::AppendGameState(char *param_1)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  char *pcVar5;
  uint uVar6;
  uint uVar7;
  ushort uVar8;
  int iVar9;
  char *pcVar10;
  bool bVar11;
  char local_4000 [16380];
  undefined4 uStack_4;
  
  uStack_4 = 0x1005fa2a;
  piVar2 = *(int **)(*(int *)(g_pNetGame + 0x3de) + 8);
  *param_1 = '\0';
  PrintStats(param_1,"\r\nState Information: Ped Context: %u\r\n",(uint)*DAT_10113960);
  uVar8 = 0;
  iVar9 = 0;
  do {
    if ((uVar8 < 0x3ec) && (piVar2[0x3ed] != 0)) {
      piVar3 = (int *)piVar2[1];
      if (piVar3 == (int *)0x0) {
        iVar4 = 0;
      }
      else {
        iVar4 = *piVar3;
      }
      PrintStats(local_4000,"P%u (%u,%u) ",iVar9,(uint)*(byte *)(iVar4 + 0x10a),
                 (uint)*(ushort *)(iVar4 + 10));
      pcVar5 = local_4000;
      do {
        cVar1 = *pcVar5;
        pcVar5 = pcVar5 + 1;
      } while (cVar1 != '\0');
      uVar6 = (int)pcVar5 - (int)local_4000;
      pcVar5 = param_1 + -1;
      do {
        pcVar10 = pcVar5 + 1;
        pcVar5 = pcVar5 + 1;
      } while (*pcVar10 != '\0');
      pcVar10 = local_4000;
      for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
        *(undefined4 *)pcVar5 = *(undefined4 *)pcVar10;
        pcVar10 = pcVar10 + 4;
        pcVar5 = pcVar5 + 4;
      }
      for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
        *pcVar5 = *pcVar10;
        pcVar10 = pcVar10 + 1;
        pcVar5 = pcVar5 + 1;
      }
      if (uVar8 != 0) {
        uVar6 = iVar9 + 1U & 0x80000003;
        bVar11 = uVar6 == 0;
        if ((int)uVar6 < 0) {
          bVar11 = (uVar6 - 1 | 0xfffffffc) == 0xffffffff;
        }
        if (bVar11) {
          pcVar5 = param_1 + -1;
          do {
            pcVar10 = pcVar5;
            pcVar5 = pcVar10 + 1;
          } while (pcVar10[1] != '\0');
          pcVar5[0] = '\r';
          pcVar5[1] = '\n';
          pcVar10[3] = '\0';
        }
      }
    }
    uVar8 = uVar8 + 1;
    iVar9 = iVar9 + 1;
    piVar2 = piVar2 + 1;
  } while (uVar8 != 0x3ec);
  return;
}

/* ---- 1005fb50 crash::AppendHexDump  size=385  callers=1  [reversed] ----
 * strings: '+%04X: 0x%08X   0x%08X   0x%08X   0x%08X\n'; '+%04X: %02X %02X %02X %02X   %02X %02X %02X %02X   %02X %02X %02X %02X   %02X %
 */
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* samp-re: reversed */

void crash::AppendHexDump(int param_1,int param_2,int param_3,int param_4)

{
  char cVar1;
  char *pcVar2;
  uint uVar3;
  uint uVar4;
  undefined4 *puVar5;
  byte *pbVar6;
  char *pcVar7;
  char local_4000 [16380];
  undefined4 uStack_4;
  
  uStack_4 = 0x1005fb5a;
  if (param_4 == 0) {
    if (0 < param_2) {
      pbVar6 = (byte *)(param_1 + 0xe);
      do {
        PrintStats(local_4000,
                   "+%04X: %02X %02X %02X %02X   %02X %02X %02X %02X   %02X %02X %02X %02X   %02X %02X %02X %02X\r\n"
                   ,pbVar6 + (-0xe - param_1),(uint)pbVar6[-0xe],(uint)pbVar6[-0xd],
                   (uint)pbVar6[-0xc],(uint)pbVar6[-0xb],(uint)pbVar6[-10],(uint)pbVar6[-9],
                   (uint)pbVar6[-8],(uint)pbVar6[-7],(uint)pbVar6[-6],(uint)pbVar6[-5],
                   (uint)pbVar6[-4],(uint)pbVar6[-3],(uint)pbVar6[-2],(uint)pbVar6[-1],(uint)*pbVar6
                   ,(uint)pbVar6[1]);
        pcVar2 = local_4000;
        do {
          cVar1 = *pcVar2;
          pcVar2 = pcVar2 + 1;
        } while (cVar1 != '\0');
        uVar3 = (int)pcVar2 - (int)local_4000;
        pcVar2 = (char *)(param_3 + -1);
        do {
          pcVar7 = pcVar2 + 1;
          pcVar2 = pcVar2 + 1;
        } while (*pcVar7 != '\0');
        pcVar7 = local_4000;
        for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
          *(undefined4 *)pcVar2 = *(undefined4 *)pcVar7;
          pcVar7 = pcVar7 + 4;
          pcVar2 = pcVar2 + 4;
        }
        pbVar6 = pbVar6 + 0x10;
        for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
          *pcVar2 = *pcVar7;
          pcVar7 = pcVar7 + 1;
          pcVar2 = pcVar2 + 1;
        }
      } while ((int)(pbVar6 + (-0xe - param_1)) < param_2);
    }
  }
  else if (0 < param_2) {
    puVar5 = (undefined4 *)(param_1 + 8);
    do {
      PrintStats(local_4000,"+%04X: 0x%08X   0x%08X   0x%08X   0x%08X\r\n",
                 (int)puVar5 + (-8 - param_1),puVar5[-2],puVar5[-1],*puVar5,puVar5[1]);
      pcVar2 = local_4000;
      do {
        cVar1 = *pcVar2;
        pcVar2 = pcVar2 + 1;
      } while (cVar1 != '\0');
      uVar3 = (int)pcVar2 - (int)local_4000;
      pcVar2 = (char *)(param_3 + -1);
      do {
        pcVar7 = pcVar2 + 1;
        pcVar2 = pcVar2 + 1;
      } while (*pcVar7 != '\0');
      pcVar7 = local_4000;
      for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
        *(undefined4 *)pcVar2 = *(undefined4 *)pcVar7;
        pcVar7 = pcVar7 + 4;
        pcVar2 = pcVar2 + 4;
      }
      puVar5 = puVar5 + 4;
      for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
        *pcVar2 = *pcVar7;
        pcVar7 = pcVar7 + 1;
        pcVar2 = pcVar2 + 1;
      }
    } while ((int)puVar5 + (-8 - param_1) < param_2);
    return;
  }
  return;
}

/* ---- 1005fce0 crash::AppendModules  size=397  callers=1  [reversed] ----
 * strings: '\nLoaded Modules:\n'; '-FailedCreate-\n'; '-FailedFirst-'; '%s\tB: 0x%08X\tS: 0x%08X\t(%s)\n'
 */
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* samp-re: reversed */

void crash::AppendModules(char *param_1)

{
  char cVar1;
  DWORD DVar2;
  HANDLE hObject;
  int iVar3;
  char *pcVar4;
  uint uVar5;
  uint uVar6;
  char *pcVar7;
  undefined4 local_4224 [5];
  undefined4 local_4210;
  undefined4 local_420c;
  char local_4204;
  char local_4203;
  char local_4202;
  undefined1 local_4104 [260];
  char local_4000 [16380];
  undefined4 uStack_4;
  
  uStack_4 = 0x1005fcea;
  DVar2 = GetCurrentProcessId();
  hObject = (HANDLE)CreateToolhelp32Snapshot(8,DVar2);
  builtin_strncpy(param_1,"\r\nLoaded Modules:\r\n",0x14);
  if (hObject == (HANDLE)0xffffffff) {
    pcVar4 = param_1 + -1;
    do {
      pcVar7 = pcVar4;
      pcVar4 = pcVar7 + 1;
    } while (pcVar7[1] != '\0');
    builtin_strncpy(pcVar7 + 1,"-FailedCreate-\r\n",0x11);
    return;
  }
  local_4224[0] = 0x224;
  iVar3 = Module32First(hObject,local_4224);
  if (iVar3 != 0) {
    do {
      if (((local_4204 != 'f') && (local_4203 != 'l')) && (local_4202 != 'a')) {
        PrintStats(local_4000,"%s\tB: 0x%08X\tS: 0x%08X\t(%s)\r\n",&local_4204,local_4210,local_420c
                   ,local_4104);
        pcVar4 = local_4000;
        do {
          cVar1 = *pcVar4;
          pcVar4 = pcVar4 + 1;
        } while (cVar1 != '\0');
        uVar5 = (int)pcVar4 - (int)local_4000;
        pcVar4 = param_1 + -1;
        do {
          pcVar7 = pcVar4 + 1;
          pcVar4 = pcVar4 + 1;
        } while (*pcVar7 != '\0');
        pcVar7 = local_4000;
        for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
          *(undefined4 *)pcVar4 = *(undefined4 *)pcVar7;
          pcVar7 = pcVar7 + 4;
          pcVar4 = pcVar4 + 4;
        }
        for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
          *pcVar4 = *pcVar7;
          pcVar7 = pcVar7 + 1;
          pcVar4 = pcVar4 + 1;
        }
      }
      iVar3 = Module32Next(hObject,local_4224);
    } while (iVar3 != 0);
    CloseHandle(hObject);
    return;
  }
  pcVar4 = param_1 + -1;
  do {
    pcVar7 = pcVar4;
    pcVar4 = pcVar7 + 1;
  } while (pcVar7[1] != '\0');
  builtin_strncpy(pcVar7 + 1,"-FailedFirst-",0xe);
  CloseHandle(hObject);
  return;
}

/* ---- 1005fe70 crash::BuildReport  size=481  callers=2  [reversed] ----
 * strings: '0.3.7-R3'; 'SA-MP %s\nException At Address: 0x%08X\nBase: 0x%08X\n\nRegisters:\nEAX: 0x%08X; '\nSCM Op: 0x%X, lDbg: %d LastRendObj: %u\n'; 'US 1.0'; 'EU 1.0'; 'UNKNOWN'; 'US 1.0'; 'UNKNOWN'
 */
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* samp-re: reversed */

void crash::BuildReport(int param_1)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  uint uVar4;
  char *pcVar5;
  uint uVar6;
  char *pcVar7;
  undefined4 *puVar8;
  bool bVar9;
  char local_4000 [16380];
  undefined4 uStack_4;
  
  uStack_4 = 0x1005fe7a;
  pcVar5 = local_4000;
  PrintStats((char *)&DAT_10121930,
             "SA-MP %s\r\nException At Address: 0x%08X\r\nBase: 0x%08X\r\n\r\nRegisters:\r\nEAX: 0x%08X\tEBX: 0x%08X\tECX: 0x%08X\tEDX: 0x%08X\r\nESI: 0x%08X\tEDI: 0x%08X\tEBP: 0x%08X\tESP: 0x%08X\r\nEFLAGS: 0x%08X\r\n\r\nStack:\r\n"
             ,"0.3.7-R3",*(undefined4 *)(DAT_10121928 + 0xb8),g_1026E880,
             *(undefined4 *)(DAT_10121928 + 0xb0),*(undefined4 *)(DAT_10121928 + 0xa4),
             *(undefined4 *)(DAT_10121928 + 0xac),*(undefined4 *)(DAT_10121928 + 0xa8),
             *(undefined4 *)(DAT_10121928 + 0xa0),*(undefined4 *)(DAT_10121928 + 0x9c),
             *(undefined4 *)(DAT_10121928 + 0xb4),*(undefined4 *)(DAT_10121928 + 0xc4),
             *(undefined4 *)(DAT_10121928 + 0xc0));
  AppendHexDump(*(undefined4 *)(DAT_10121928 + 0xc4),0x280,&DAT_10121930,1);
  PrintStats(local_4000,"\r\nSCM Op: 0x%X, lDbg: %d LastRendObj: %u\r\n",DAT_1026b2ac,DAT_1026b2b0,
             (uint)DAT_1015143c);
  pcVar3 = local_4000;
  do {
    cVar1 = *pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '\0');
  uVar4 = (int)pcVar3 - (int)local_4000;
  pcVar3 = (char *)0x1012192f;
  do {
    pcVar7 = pcVar3 + 1;
    pcVar3 = pcVar3 + 1;
  } while (*pcVar7 != '\0');
  pcVar7 = local_4000;
  for (uVar6 = uVar4 >> 2; iVar2 = DAT_1026e870, uVar6 != 0; uVar6 = uVar6 - 1) {
    *(undefined4 *)pcVar3 = *(undefined4 *)pcVar7;
    pcVar7 = pcVar7 + 4;
    pcVar3 = pcVar3 + 4;
  }
  bVar9 = DAT_1026e870 == 1;
  for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
    *pcVar3 = *pcVar7;
    pcVar7 = pcVar7 + 1;
    pcVar3 = pcVar3 + 1;
  }
  if (bVar9) {
    pcVar3 = "US 1.0";
  }
  else {
    pcVar3 = "EU 1.0";
    if (iVar2 != 2) {
      pcVar3 = "UNKNOWN";
    }
  }
  PrintStats(local_4000,"\r\nGame Version: %s\r\n",pcVar3);
  pcVar3 = local_4000;
  do {
    cVar1 = *pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '\0');
  uVar4 = (int)pcVar3 - (int)local_4000;
  pcVar3 = (char *)0x1012192f;
  do {
    pcVar7 = pcVar3 + 1;
    pcVar3 = pcVar3 + 1;
  } while (*pcVar7 != '\0');
  pcVar7 = local_4000;
  for (uVar6 = uVar4 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
    *(undefined4 *)pcVar3 = *(undefined4 *)pcVar7;
    pcVar7 = pcVar7 + 4;
    pcVar3 = pcVar3 + 4;
  }
  bVar9 = g_pNetGame != 0;
  for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
    *pcVar3 = *pcVar7;
    pcVar7 = pcVar7 + 1;
    pcVar3 = pcVar3 + 1;
  }
  if (bVar9) {
    AppendGameState(local_4000);
    pcVar3 = local_4000;
    do {
      cVar1 = *pcVar3;
      pcVar3 = pcVar3 + 1;
    } while (cVar1 != '\0');
    uVar4 = (int)pcVar3 - (int)local_4000;
    pcVar3 = (char *)0x1012192f;
    do {
      pcVar7 = pcVar3 + 1;
      pcVar3 = pcVar3 + 1;
    } while (*pcVar7 != '\0');
    pcVar7 = local_4000;
    for (uVar6 = uVar4 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
      *(undefined4 *)pcVar3 = *(undefined4 *)pcVar7;
      pcVar7 = pcVar7 + 4;
      pcVar3 = pcVar3 + 4;
    }
    for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
      *pcVar3 = *pcVar7;
      pcVar7 = pcVar7 + 1;
      pcVar3 = pcVar3 + 1;
    }
  }
  if (param_1 != 0) {
    AppendModules(local_4000);
    do {
      cVar1 = *pcVar5;
      pcVar5 = pcVar5 + 1;
    } while (cVar1 != '\0');
    puVar8 = (undefined4 *)0x1012192f;
    do {
      pcVar3 = (char *)((int)puVar8 + 1);
      puVar8 = (undefined4 *)((int)puVar8 + 1);
    } while (*pcVar3 != '\0');
    pcVar3 = local_4000;
    for (uVar4 = (uint)((int)pcVar5 - (int)local_4000) >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
      *puVar8 = *(undefined4 *)pcVar3;
      pcVar3 = (char *)((int)pcVar3 + 4);
      puVar8 = puVar8 + 1;
    }
    for (uVar4 = (int)pcVar5 - (int)local_4000 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
      *(char *)puVar8 = *pcVar3;
      pcVar3 = (char *)((int)pcVar3 + 1);
      puVar8 = (undefined4 *)((int)puVar8 + 1);
    }
  }
  return;
}

/* ---- 10060060 crash::SendReport  size=201  callers=1  [reversed] ----
 * strings: 'team.sa-mp.com/report_037.php?addr=0x%X&gta=sa'; 'www.sa-mp.com'
 */
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* samp-re: reversed */

void crash::SendReport(void)

{
  char local_410c [256];
  undefined4 local_400c;
  undefined2 local_4008;
  undefined4 uStack_10;
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e3fbb;
  pvStack_c = ExceptionList;
  uStack_10 = 0x1006007f;
  ExceptionList = &pvStack_c;
  CHttpClient::CHttpClient();
  local_4 = 0;
  BuildReport(1);
  local_400c = 0x61746164;
  local_4008 = 0x3d;
  util::Base64Encode(&DAT_10121930,(int)&local_4008 + 1);
  PrintStats(local_410c,"team.sa-mp.com/report_037.php?addr=0x%X&gta=sa",
             *(undefined4 *)(DAT_10121928 + 0xb8));
  CHttpClient::ProcessURL(2,local_410c,&local_400c,"www.sa-mp.com");
  local_4 = 0xffffffff;
  CHttpClient::~CHttpClient();
  ExceptionList = pvStack_c;
  return;
}

/* ---- 10060130 crash::CrashDialogProc  size=256  callers=0  [reversed] ----
 * strings: 'Thanks for reporting this problem.'
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 crash::CrashDialogProc(HWND param_1,int param_2,short param_3)

{
  HWND pHVar1;
  HCURSOR hCursor;
  BOOL bEnable;
  
  if (param_2 == 2) {
    EndDialog(param_1,1);
    ShowWindow(_DAT_00c97c1c,0);
    DestroyWindow(_DAT_00c97c1c);
    return 0;
  }
  if (param_2 != 0x110) {
    if (param_2 == 0x111) {
      if (param_3 == 0x3e9) {
        EndDialog(param_1,1);
        return 0;
      }
      if (param_3 == 0x3ea) {
        SendReport();
        bEnable = 0;
        pHVar1 = GetDlgItem(param_1,0x3ea);
        EnableWindow(pHVar1,bEnable);
        SetDlgItemTextA(param_1,1000,"Thanks for reporting this problem.");
      }
    }
    return 0;
  }
  BuildReport(0);
  SetDlgItemTextA(param_1,1000,(LPCSTR)&DAT_10121930);
  pHVar1 = GetDlgItem(param_1,0x65);
  SetForegroundWindow(pHVar1);
  pHVar1 = GetDlgItem(param_1,0x3e9);
  SetFocus(pHVar1);
  hCursor = LoadCursorA((HINSTANCE)0x0,(LPCSTR)0x7f00);
  SetCursor(hCursor);
  ShowCursor(1);
  return 0;
}

/* ---- 10060230 crash::ExceptionFilter  size=64  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 crash::ExceptionFilter(int param_1)

{
  DAT_10121928 = *(undefined4 *)(param_1 + 4);
  ShowWindow(_DAT_00c97c1c,6);
  DialogBoxParamA(g_1026E880,(LPCSTR)0x65,_DAT_00c97c1c,CrashDialogProc,0);
  return 1;
}

/* ---- 10060270 core::ExceptionFilter  size=129  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 core::ExceptionFilter(undefined4 param_1,int param_2,char *param_3)

{
  int iVar1;
  char *pcVar2;
  bool bVar3;
  char *pcVar4;
  undefined4 uVar5;
  
  if (g_pChat != 0) {
    bVar3 = true;
    iVar1 = 7;
    pcVar4 = param_3;
    pcVar2 = "opcode";
    do {
      if (iVar1 == 0) break;
      iVar1 = iVar1 + -1;
      bVar3 = *pcVar4 == *pcVar2;
      pcVar4 = pcVar4 + 1;
      pcVar2 = pcVar2 + 1;
    } while (bVar3);
    if (bVar3) {
      uVar5 = *(undefined4 *)(*(int *)(param_2 + 4) + 0xb8);
      pcVar4 = "Warning(opcode 0x%X): Exception 0x%X at 0x%X";
      param_3 = DAT_1026b2ac;
    }
    else {
      uVar5 = *(undefined4 *)(*(int *)(param_2 + 4) + 0xb8);
      pcVar4 = "Warning(%s): Exception 0x%X at 0x%X";
    }
    CChat::AddInfoMessage(g_pChat,pcVar4,param_3,param_1,uVar5);
  }
  if (_DAT_10125930 < 10) {
    _DAT_10125930 = _DAT_10125930 + 1;
    return 1;
  }
  return 0;
}

/* ---- 10060300 CArchiveSAA2::CArchiveSAA2  size=23  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CArchiveSAA2::CArchiveSAA2(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = &PTR_ScalarDelete_100e970c;
  *(undefined1 *)(in_ECX + 1) = 0;
  *(undefined4 *)((int)in_ECX + 5) = 0;
  *(undefined4 *)((int)in_ECX + 0xb) = 0;
  *(undefined4 *)((int)in_ECX + 0xf) = 0;
  return;
}

/* ---- 10060320 CArchiveSAA2::Unload  size=92  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CArchiveSAA2::Unload(void)

{
  int in_ECX;
  uint uVar1;
  
  if (*(char *)(in_ECX + 4) != '\0') {
    if (*(void **)(in_ECX + 0xb) != (void *)0x0) {
      crt::free(*(void **)(in_ECX + 0xb));
    }
    uVar1 = 0;
    if (*(int *)(in_ECX + 5) != 0) {
      do {
        if (*(int *)((int)*(void **)(in_ECX + 0xf) + uVar1 * 4) != 0) {
          crt::free(*(void **)(in_ECX + 0xf));
        }
        uVar1 = uVar1 + 1;
      } while (uVar1 < *(uint *)(in_ECX + 5));
    }
    if (*(void **)(in_ECX + 0xf) != (void *)0x0) {
      crt::free(*(void **)(in_ECX + 0xf));
    }
    *(undefined4 *)(in_ECX + 5) = 0;
    *(undefined1 *)(in_ECX + 4) = 0;
  }
  return;
}

/* ---- 10060380 CArchiveSAA2::FindFile  size=88  callers=0  [reversed] ----
 */
/* samp-re: reversed */

uint CArchiveSAA2::FindFile(char *param_1)

{
  int iVar1;
  int in_ECX;
  int iVar2;
  uint uVar3;
  
  if (*(char *)(in_ECX + 4) == '\0') {
    return 0xffffffff;
  }
  uVar3 = 0;
  if (*(int *)(in_ECX + 5) != 0) {
    iVar2 = 0;
    do {
      iVar1 = crt::stricmp((char *)(*(int *)(in_ECX + 0xb) + 8 + iVar2),param_1);
      if (iVar1 == 0) {
        return uVar3;
      }
      uVar3 = uVar3 + 1;
      iVar2 = iVar2 + 0x26;
    } while (uVar3 < *(uint *)(in_ECX + 5));
  }
  return 0xffffffff;
}

/* ---- 100603e0 CArchiveSAA2::GetFileSize  size=39  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CArchiveSAA2::GetFileSize(uint param_1)

{
  int in_ECX;
  
  if (((*(char *)(in_ECX + 4) != '\0') && (param_1 != 0xffffffff)) &&
     (param_1 < *(uint *)(in_ECX + 5))) {
    return *(undefined4 *)(param_1 * 0x26 + 0x20 + *(int *)(in_ECX + 0xb));
  }
  return 0;
}

/* ---- 10060410 CArchiveSAA2::GetFileData  size=35  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CArchiveSAA2::GetFileData(uint param_1)

{
  int in_ECX;
  
  if (((*(char *)(in_ECX + 4) != '\0') && (param_1 != 0xffffffff)) &&
     (param_1 < *(uint *)(in_ECX + 5))) {
    return *(undefined4 *)(*(int *)(in_ECX + 0xf) + param_1 * 4);
  }
  return 0;
}

/* ---- 10060440 CArchiveSAA2::Decrypt  size=69  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CArchiveSAA2::Decrypt(int param_1,uint param_2,uint param_3)

{
  byte bVar1;
  uint uVar2;
  
  param_3 = param_3 ^ 0x92f9;
  uVar2 = 0;
  if (param_2 != 0) {
    do {
      bVar1 = *(byte *)(uVar2 + param_1);
      *(byte *)(uVar2 + param_1) = bVar1 ^ (byte)(param_3 >> 8);
      param_3 = (bVar1 + param_3) * -0x29d7 + 0x664a;
      uVar2 = uVar2 + 1;
    } while (uVar2 < param_2);
  }
  return;
}

/* ---- 10060490 CArchiveSAA2::~CArchiveSAA2  size=19  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CArchiveSAA2::~CArchiveSAA2(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = &PTR_ScalarDelete_100e970c;
  if (*(char *)(in_ECX + 1) != '\0') {
    Unload();
    return;
  }
  return;
}

/* ---- 100604b0 CArchiveSAA2::Load  size=198  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined1 CArchiveSAA2::Load(undefined4 param_1)

{
  FILE *_File;
  void *_DstBuf;
  int *in_ECX;
  int iStack_c;
  int iStack_8;
  undefined2 uStack_4;
  
  if ((char)in_ECX[1] != '\0') {
    (**(code **)(*in_ECX + 8))();
  }
  _File = (FILE *)crt::fopen(param_1,&DAT_100e6d8c);
  if (_File != (FILE *)0x0) {
    crt::fread(&iStack_c,1,10,_File);
    if (iStack_c != 0x32414153) {
      crt::fclose(_File);
      return 0;
    }
    *(int *)((int)in_ECX + 5) = iStack_8;
    *(undefined2 *)((int)in_ECX + 9) = uStack_4;
    _DstBuf = crt::malloc(iStack_8 * 0x26);
    *(void **)((int)in_ECX + 0xb) = _DstBuf;
    crt::fread(_DstBuf,1,*(int *)((int)in_ECX + 5) * 0x26,_File);
    Decrypt(*(undefined4 *)((int)in_ECX + 0xb),*(int *)((int)in_ECX + 5) * 0x26,
            *(undefined2 *)((int)in_ECX + 9));
    *(undefined4 *)((int)in_ECX + 5) = 0;
    crt::fclose(_File);
    *(undefined1 *)(in_ECX + 1) = 1;
  }
  return (char)in_ECX[1];
}

