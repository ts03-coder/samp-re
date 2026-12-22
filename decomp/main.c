/*
 * Module: main (own)
 * Range: 0x100C4370-0x100C64F8
 * Notes: InitSamp 0x100C5020, %s\\SAMP paths, fonts, cursor
 * Functions: 36
 */

/* ---- 100c4370 game::InitCacheDir  size=258  callers=1  [reversed] ----
 * strings: '%s\\cache'; 'Software\\SAMP'; 'model_cache'; '%s\\local'
 */
/* samp-re: reversed */

void game::InitCacheDir(void)

{
  LSTATUS LVar1;
  int iVar2;
  undefined4 *puVar3;
  BYTE *pBVar4;
  DWORD local_224;
  HKEY local_220;
  DWORD local_21c;
  BYTE local_218 [264];
  char local_110 [268];
  
  puVar3 = &DAT_1026e768;
  for (iVar2 = 0x41; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  *(undefined1 *)puVar3 = 0;
  pBVar4 = local_218;
  for (iVar2 = 0x41; iVar2 != 0; iVar2 = iVar2 + -1) {
    pBVar4[0] = '\0';
    pBVar4[1] = '\0';
    pBVar4[2] = '\0';
    pBVar4[3] = '\0';
    pBVar4 = pBVar4 + 4;
  }
  local_224 = 0x104;
  *pBVar4 = '\0';
  PrintStats((char *)&DAT_1026e768,"%s\\cache",&DAT_1026e660);
  LVar1 = RegOpenKeyExA((HKEY)0x80000001,"Software\\SAMP",0,0x20019,&local_220);
  if (LVar1 == 0) {
    LVar1 = RegQueryValueExA(local_220,"model_cache",(LPDWORD)0x0,&local_21c,local_218,&local_224);
    if (LVar1 == 0) {
      _strncpy((char *)&DAT_1026e768,(char *)local_218,0x105);
    }
  }
  iVar2 = FileExists(&DAT_1026e768);
  if (iVar2 == 0) {
    CreateDirectoryA((LPCSTR)&DAT_1026e768,(LPSECURITY_ATTRIBUTES)0x0);
  }
  PrintStats(local_110,"%s\\local",&DAT_1026e768);
  iVar2 = FileExists(local_110);
  if (iVar2 == 0) {
    CreateDirectoryA(local_110,(LPSECURITY_ATTRIBUTES)0x0);
  }
  return;
}

/* ---- 100c4480 FUN_100c4480  size=112  callers=0  [todo] ----
 * strings: 'Software\\SAMP'; 'artwork_proxy'
 */
uint FUN_100c4480(void)

{
  LSTATUS LVar1;
  int iVar2;
  undefined4 *puVar3;
  DWORD local_c;
  HKEY local_8;
  DWORD local_4;
  
  puVar3 = &DAT_1026e248;
  for (iVar2 = 0x41; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  *(undefined1 *)puVar3 = 0;
  local_c = 0x104;
  LVar1 = RegOpenKeyExA((HKEY)0x80000001,"Software\\SAMP",0,0x20019,&local_8);
  if (LVar1 == 0) {
    LVar1 = RegQueryValueExA(local_8,"artwork_proxy",(LPDWORD)0x0,&local_4,(LPBYTE)&DAT_1026e248,
                             &local_c);
    return ~-(uint)(LVar1 != 0) & 0x1026e248;
  }
  return 0;
}

/* ---- 100c44f0 game::InitUserFilesDir  size=180  callers=1  [reversed] ----
 * strings: '%s\\SAMP'; '%s\\screens'
 */
/* samp-re: reversed */

void game::InitUserFilesDir(void)

{
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  undefined4 *puVar4;
  char local_108 [264];
  
  puVar4 = &DAT_1026e660;
  for (iVar3 = 0x41; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar4 = 0;
    puVar4 = puVar4 + 1;
  }
  *(undefined1 *)puVar4 = 0;
  pcVar1 = &DAT_00c92368;
  do {
    pcVar2 = pcVar1;
    pcVar1 = pcVar2 + 1;
  } while (*pcVar2 != '\0');
  if (pcVar2 == &DAT_00c92368) {
    GetCurrentDirectoryA(0x105,(LPSTR)&DAT_1026e660);
    return;
  }
  PrintStats((char *)&DAT_1026e660,"%s\\SAMP",&DAT_00c92368);
  iVar3 = FileExists(&DAT_1026e660);
  if (iVar3 == 0) {
    CreateDirectoryA((LPCSTR)&DAT_1026e660,(LPSECURITY_ATTRIBUTES)0x0);
  }
  PrintStats(local_108,"%s\\screens",&DAT_1026e660);
  iVar3 = FileExists(local_108);
  if (iVar3 == 0) {
    CreateDirectoryA(local_108,(LPSECURITY_ATTRIBUTES)0x0);
  }
  InitCacheDir();
  return;
}

/* ---- 100c45b0 game::SetFogEnabled  size=78  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void game::SetFogEnabled(undefined4 param_1)

{
  if (DAT_1026e928 != 0) {
    param_1 = 0;
  }
  if (g_pD3DDevice != (int *)0x0) {
    (**(code **)(*g_pD3DDevice + 0xe4))(g_pD3DDevice,0x1c,param_1);
    (**(code **)(*g_pD3DDevice + 0xe4))(g_pD3DDevice,0x23,0);
    (**(code **)(*g_pD3DDevice + 0xe4))(g_pD3DDevice,0x8c,3);
  }
  return;
}

/* ---- 100c4600 game::RenderStateSetHook  size=98  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void game::RenderStateSetHook(int param_1,int param_2)

{
  undefined4 unaff_retaddr;
  
  DAT_1026e910 = param_1;
  DAT_1026e914 = param_2;
  _DAT_1026e90c = unaff_retaddr;
  if (param_1 == 0xe) {
    if (param_2 == 0) {
      SetFogEnabled(0);
    }
    else {
      SetFogEnabled(1);
    }
    DAT_1026e924 = (uint)(param_2 != 0);
  }
                    /* WARNING: Could not recover jumptable at 0x100c4660. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_1026e908)();
  return;
}

/* ---- 100c46a0 game::RwRenderStateSet  size=26  callers=8  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void game::RwRenderStateSet(undefined4 param_1,undefined4 param_2)

{
  (**(code **)(_DAT_00c97b24 + 0x20))(param_1,param_2);
  return;
}

/* ---- 100c46c0 FUN_100c46c0  size=26  callers=0  [todo] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_100c46c0(undefined4 param_1,undefined4 param_2)

{
  (**(code **)(_DAT_00c97b24 + 0x24))(param_1,param_2);
  return;
}

/* ---- 100c46e0 FUN_100c46e0  size=30  callers=0  [todo] ----
 */
void FUN_100c46e0(byte param_1)

{
  void *in_ECX;
  
  CNetGame::~CNetGame();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 100c4700 game::QuitGame  size=55  callers=2  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void game::QuitGame(void)

{
  if ((g_pNetGame != 0) && (*(int *)(g_pNetGame + 0x3cd) == 5)) {
    (**(code **)(**(int **)(g_pNetGame + 0x2c) + 8))(500,0);
  }
  DAT_1026e878 = 1;
  _DAT_1026e87c = GetTickCount();
  return;
}

/* ---- 100c4740 game::ParseArgToken  size=69  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::ParseArgToken(char *param_1,char *param_2)

{
  char *pcVar1;
  char cVar2;
  
  cVar2 = *param_1;
  while (cVar2 == ' ') {
    pcVar1 = param_1 + 1;
    param_1 = param_1 + 1;
    cVar2 = *pcVar1;
  }
  cVar2 = *param_1;
  if (cVar2 == '\0') {
    *param_2 = '\0';
    return;
  }
  do {
    if (((cVar2 == ' ') || (cVar2 == '-')) || (cVar2 == '/')) break;
    *param_2 = cVar2;
    cVar2 = param_1[1];
    param_2 = param_2 + 1;
    param_1 = param_1 + 1;
  } while (cVar2 != '\0');
  *param_2 = '\0';
  return;
}

/* ---- 100c4790 game::ParseQuotedArg  size=63  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::ParseQuotedArg(char *param_1,char *param_2)

{
  char *pcVar1;
  char cVar2;
  
  cVar2 = *param_1;
  while (cVar2 != '\"') {
    pcVar1 = param_1 + 1;
    param_1 = param_1 + 1;
    cVar2 = *pcVar1;
  }
  cVar2 = param_1[1];
  if (cVar2 == '\0') {
    *param_2 = '\0';
    return;
  }
  do {
    if (cVar2 == '\"') break;
    *param_2 = cVar2;
    cVar2 = param_1[2];
    param_2 = param_2 + 1;
    param_1 = param_1 + 1;
  } while (cVar2 != '\0');
  *param_2 = '\0';
  return;
}

/* ---- 100c47d0 d3dproxy::OnDeviceLost  size=606  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void d3dproxy::OnDeviceLost(void)

{
  int *piVar1;
  int iVar2;
  
  if (DAT_1026e890 != 0) {
    CPlayerTags::OnLostDevice();
  }
  if (g_pFonts != 0) {
    CFonts::OnLostDevice();
  }
  if (g_pSampLogo != 0) {
    CSampLogo::OnLostDevice();
  }
  if (g_1026E8A4 != 0) {
    CLabelRenderer::OnLostDevice();
  }
  if (g_1026E8E8 != 0) {
    CLicensePlate::Release();
  }
  if (DAT_1026e8ec != 0) {
    CMaterialTextGenerator::OnLostDevice();
  }
  if ((g_pNetGame != 0) && (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14) != 0)) {
    CObjectPool::Unk_10012800();
  }
  if (g_pDeathWindow != 0) {
    piVar1 = *(int **)(g_pDeathWindow + 0x137);
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 0x40))(piVar1);
    }
    if (g_pDeathWindow != 0) {
      piVar1 = *(int **)(g_pDeathWindow + 0x13b);
      if (piVar1 != (int *)0x0) {
        (**(code **)(*piVar1 + 0x40))(piVar1);
      }
      if (g_pDeathWindow != 0) {
        piVar1 = *(int **)(g_pDeathWindow + 0x13f);
        if (piVar1 != (int *)0x0) {
          (**(code **)(*piVar1 + 0x40))(piVar1);
        }
        if (g_pDeathWindow != 0) {
          piVar1 = *(int **)(g_pDeathWindow + 0x14f);
          if (piVar1 != (int *)0x0) {
            (**(code **)(*piVar1 + 0x40))(piVar1);
          }
          if (g_pDeathWindow != 0) {
            piVar1 = *(int **)(g_pDeathWindow + 0x153);
            if (piVar1 != (int *)0x0) {
              (**(code **)(*piVar1 + 0x40))(piVar1);
            }
            if ((g_pDeathWindow != 0) &&
               (piVar1 = *(int **)(g_pDeathWindow + 0x143), piVar1 != (int *)0x0)) {
              (**(code **)(*piVar1 + 0x30))(piVar1);
            }
          }
        }
      }
    }
  }
  if (g_pObjEditA != 0) {
    piVar1 = *(int **)(g_pObjEditA + 0x10b);
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 0x40))(piVar1);
    }
    if (g_pObjEditA != 0) {
      piVar1 = *(int **)(g_pObjEditA + 0x10f);
      if (piVar1 != (int *)0x0) {
        (**(code **)(*piVar1 + 0x40))(piVar1);
      }
      if ((g_pObjEditA != 0) && (piVar1 = *(int **)(g_pObjEditA + 0x107), piVar1 != (int *)0x0)) {
        (**(code **)(*piVar1 + 0x48))(piVar1);
      }
    }
  }
  if (g_pChat != 0) {
    CChat::OnLostDevice();
    if (g_pChat != 0) {
      piVar1 = *(int **)(g_pChat + 0x63a6);
      if (piVar1 != (int *)0x0) {
        (**(code **)(*piVar1 + 0x30))(piVar1);
      }
      if ((g_pChat != 0) && (piVar1 = *(int **)(g_pChat + 0x63aa), piVar1 != (int *)0x0)) {
        (**(code **)(*piVar1 + 0x30))(piVar1);
      }
    }
  }
  if ((g_pInput != 0) && (*(int *)(g_pInput + 0x14e0) != 0)) {
    CInput::Close();
  }
  if ((g_pScoreboard != (int *)0x0) && (*g_pScoreboard != 0)) {
    CScoreboard::Close(1);
  }
  if (DAT_1026e968 != 0) {
    CDXUTDialogResourceManager::OnLostDevice();
  }
  if (DAT_1026e984 != (int *)0x0) {
    (**(code **)(*DAT_1026e984 + 8))(DAT_1026e984);
    DAT_1026e984 = (int *)0x0;
  }
  DAT_1012dd40 = 0;
  DAT_10113ac0 = 0;
  if (g_pNetGame != 0) {
    iVar2 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
    if (iVar2 != 0) {
      *(undefined4 *)(iVar2 + 0x17894) = 0;
      CVehiclePool::Unk_1001E690();
    }
    if ((g_pNetGame != 0) && (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0x20) != 0)) {
      CTextDrawPool::Unk_1001E150();
      return;
    }
  }
  return;
}

/* ---- 100c4a30 d3dproxy::OnDeviceReset  size=625  callers=1  [reversed] ----
 * strings: 'mouse.png'
 */
/* samp-re: reversed */

void d3dproxy::OnDeviceReset(void)

{
  int *piVar1;
  int iVar2;
  
  SetCursor((HCURSOR)0x0);
  if (DAT_1026e968 != 0) {
    CDXUTDialogResourceManager::OnResetDevice();
  }
  if (DAT_1026e890 != 0) {
    CPlayerTags::OnResetDevice();
  }
  if (g_pFonts != 0) {
    CFonts::OnResetDevice();
  }
  if (g_pSampLogo != 0) {
    CSampLogo::OnResetDevice();
  }
  if (g_1026E8A4 != 0) {
    CLabelRenderer::OnResetDevice();
  }
  if (g_1026E8E8 != 0) {
    CLicensePlate::Init();
  }
  if (DAT_1026e8ec != 0) {
    CMaterialTextGenerator::OnResetDevice();
  }
  if (g_pDeathWindow != 0) {
    piVar1 = *(int **)(g_pDeathWindow + 0x137);
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 0x44))(piVar1);
    }
    if (g_pDeathWindow != 0) {
      piVar1 = *(int **)(g_pDeathWindow + 0x13b);
      if (piVar1 != (int *)0x0) {
        (**(code **)(*piVar1 + 0x44))(piVar1);
      }
      if (g_pDeathWindow != 0) {
        piVar1 = *(int **)(g_pDeathWindow + 0x13f);
        if (piVar1 != (int *)0x0) {
          (**(code **)(*piVar1 + 0x44))(piVar1);
        }
        if (g_pDeathWindow != 0) {
          piVar1 = *(int **)(g_pDeathWindow + 0x14f);
          if (piVar1 != (int *)0x0) {
            (**(code **)(*piVar1 + 0x44))(piVar1);
          }
          if (g_pDeathWindow != 0) {
            piVar1 = *(int **)(g_pDeathWindow + 0x153);
            if (piVar1 != (int *)0x0) {
              (**(code **)(*piVar1 + 0x44))(piVar1);
            }
            if ((g_pDeathWindow != 0) &&
               (piVar1 = *(int **)(g_pDeathWindow + 0x143), piVar1 != (int *)0x0)) {
              (**(code **)(*piVar1 + 0x34))(piVar1);
            }
          }
        }
      }
    }
  }
  if (g_pObjEditA != 0) {
    piVar1 = *(int **)(g_pObjEditA + 0x10b);
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 0x44))(piVar1);
    }
    if (g_pObjEditA != 0) {
      piVar1 = *(int **)(g_pObjEditA + 0x10f);
      if (piVar1 != (int *)0x0) {
        (**(code **)(*piVar1 + 0x44))(piVar1);
      }
      if ((g_pObjEditA != 0) && (piVar1 = *(int **)(g_pObjEditA + 0x107), piVar1 != (int *)0x0)) {
        (**(code **)(*piVar1 + 0x4c))(piVar1);
      }
    }
  }
  if (g_pChat != 0) {
    CChat::OnResetDevice();
    if (g_pChat != 0) {
      piVar1 = *(int **)(g_pChat + 0x63a6);
      if (piVar1 != (int *)0x0) {
        (**(code **)(*piVar1 + 0x34))(piVar1);
      }
      if ((g_pChat != 0) && (piVar1 = *(int **)(g_pChat + 0x63aa), piVar1 != (int *)0x0)) {
        (**(code **)(*piVar1 + 0x34))(piVar1);
      }
    }
  }
  (**(code **)(*g_pD3DDevice + 0x90))(g_pD3DDevice,0x20,0x20,0x15,2,&DAT_1026e984,0);
  D3DXLoadSurfaceFromFileA(DAT_1026e984,0,0,"mouse.png",0,1,0,0);
  if (DAT_1026e984 != 0) {
    (**(code **)(*g_pD3DDevice + 0x28))(g_pD3DDevice,0,0,DAT_1026e984);
  }
  if (g_pScoreboard != 0) {
    CScoreboard::Recalc();
  }
  iVar2 = CGame::Unk_100A0210();
  if (iVar2 == 0) {
    CGame::Unk_1009FFE0(2,0);
    CGame::Unk_1009FFE0(0,1);
    CGame::Unk_1009FEC0();
  }
  DAT_10113ac0 = 1;
  if ((g_pNetGame != 0) && (iVar2 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc), iVar2 != 0)) {
    *(undefined4 *)(iVar2 + 0x17894) = 1;
  }
  return;
}

/* ---- 100c4cb0 watchdog::Tick  size=272  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

float10 watchdog::Tick(void)

{
  DWORD DVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  float10 fVar4;
  float10 fVar5;
  LARGE_INTEGER local_8;
  
  if (DAT_1026e964 == 0) {
    DAT_1026e964 = 1;
    DAT_1026e960 = QueryPerformanceFrequency(&local_8);
    if (DAT_1026e960 == 0) goto LAB_100c4d5f;
    _DAT_1026e958 = local_8.s.LowPart;
    _DAT_1026e95c = local_8.s.HighPart;
  }
  if (DAT_1026e960 != 0) {
    QueryPerformanceCounter(&local_8);
    uVar2 = DAT_1026e94c;
    uVar3 = DAT_1026e948;
    if ((DAT_1026e950 & 1) == 0) {
      DAT_1026e950 = DAT_1026e950 | 1;
      uVar2 = local_8.s.HighPart;
      uVar3 = local_8.s.LowPart;
    }
    DAT_1026e948 = local_8.s.LowPart;
    DAT_1026e94c = local_8.s.HighPart;
    return (float10)CONCAT44((local_8.s.HighPart - uVar2) - (uint)(local_8.s.LowPart < (uint)uVar3),
                             local_8.s.LowPart - uVar3) /
           (float10)CONCAT44(_DAT_1026e95c,_DAT_1026e958);
  }
LAB_100c4d5f:
  DVar1 = timeGetTime();
  fVar4 = (float10)(int)DVar1;
  if ((int)DVar1 < 0) {
    fVar4 = fVar4 + (float10)4294967296.0;
  }
  fVar4 = fVar4 * (float10)0.001;
  if ((DAT_1026e950 & 2) != 0) {
    fVar5 = (float10)_DAT_1026e940;
    _DAT_1026e940 = (double)fVar4;
    return fVar4 - fVar5;
  }
  DAT_1026e950 = DAT_1026e950 | 2;
  _DAT_1026e940 = (double)fVar4;
  return fVar4 - fVar4;
}

/* ---- 100c4dc0 watchdog::Reapply  size=101  callers=3  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 watchdog::Reapply(void)

{
  if ((g_pNetGame != 0) && (g_pGame != 0)) {
    game::UnprotectMemory(&DAT_00541df5,5);
    _DAT_00541df5 = 0x90909090;
    DAT_00541df9 = 0x90;
    CGame::Unk_1009FE70();
    CGame::Unk_1009FDA0();
    CGame::Unk_1009FDC0();
    game::UnprotectMemory(&DAT_006194a0,1);
    DAT_006194a0 = 0xc3;
    DAT_1026e918 = DAT_1026e918 + 1;
  }
  return 0x45;
}

/* ---- 100c4e40 game::ParseCommandLine  size=195  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::ParseCommandLine(void)

{
  char cVar1;
  LPSTR pCVar2;
  int iVar3;
  LPSTR pCVar4;
  undefined4 *puVar5;
  
  pCVar2 = GetCommandLineA();
  puVar5 = &g_bDebugCommands;
  for (iVar3 = 0x144; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar5 = 0;
    puVar5 = puVar5 + 1;
  }
  *(undefined1 *)puVar5 = 0;
  cVar1 = *pCVar2;
  do {
    if (cVar1 == '\0') {
      return;
    }
    if ((cVar1 != '-') && (pCVar4 = pCVar2, cVar1 != '/')) goto switchD_100c4e8c_caseD_65;
    pCVar4 = pCVar2 + 1;
    switch(pCVar2[1]) {
    case 'c':
      DAT_1026dd34 = 1;
      g_bDebugCommands = 0;
      goto switchD_100c4e8c_caseD_65;
    case 'd':
      g_bDebugCommands = 1;
      DAT_1026dd34 = 0;
    default:
      goto switchD_100c4e8c_caseD_65;
    case 'h':
      ParseArgToken(pCVar2 + 2,&g_szHost);
      break;
    case 'l':
      ParseQuotedArg(pCVar2 + 2,&DAT_1026e140);
      break;
    case 'n':
      ParseArgToken(pCVar2 + 2,&g_szNickName);
      break;
    case 'p':
      ParseArgToken(pCVar2 + 2,&g_szPort);
      break;
    case 'z':
      ParseArgToken(pCVar2 + 2,&g_szPassword);
    }
    pCVar4 = pCVar2 + 2;
switchD_100c4e8c_caseD_65:
    cVar1 = pCVar4[1];
    pCVar2 = pCVar4 + 1;
  } while( true );
}

/* ---- 100c4f40 watchdog::Counter  size=203  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void watchdog::Counter(char param_1)

{
  int iVar1;
  
  if (g_10117480 == 0x45) {
    DAT_1026e934 = DAT_1014fae8;
    DAT_1026e930 = DAT_1014fae8;
    g_10117480 = 0x46;
  }
  else {
    if (param_1 != '\0') {
      if (DAT_1014fae8 <= DAT_1026e934) {
        iVar1 = Reapply(0x3b,1,6,0xc,0x11,2,0x32);
        if (iVar1 != 0x45) {
                    /* WARNING: Subroutine does not return */
          crt::Exit(0);
        }
      }
      if (DAT_1014fae8 <= DAT_1026e930) {
        iVar1 = Reapply(0x3c,1,6,0xc,0x11,2,0x32);
        if (iVar1 != 0x45) {
                    /* WARNING: Subroutine does not return */
          crt::Exit(0);
        }
      }
      DAT_1026e930 = DAT_1014fae8;
    }
    if (5 < DAT_1026e918) {
      iVar1 = Reapply(0x41,1,6,0xc,0x11,2,0x32);
      if (iVar1 != 0x45) {
                    /* WARNING: Subroutine does not return */
        crt::Exit(0);
      }
    }
  }
  DAT_1026e938 = DAT_1026e938 + 1;
  return;
}

/* ---- 100c5020 game::InitSamp  size=2012  callers=1  [reversed] ----
 * strings: '%s\\sa-mp.cfg'; '%s\\chatlog.txt'; 'timestamp'; 'pagesize'; 'pagesize'; 'nohudscalefix'; 'fpslimit'; 'fpslimit'
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void game::InitSamp(void)

{
  char cVar1;
  void *pvVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  HANDLE hProcess;
  CNetGame *this;
  long port;
  void *unaff_ESI;
  int *piVar6;
  DWORD_PTR dwProcessAffinityMask;
  undefined4 uVar7;
  char *pcVar8;
  char *pcVar9;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e4a82;
  local_c = ExceptionList;
  if (DAT_1026e8f8 != 0) {
    if ((DAT_1026e8fc == 0) && (DAT_1026dd34 != 0)) {
      ExceptionList = &local_c;
      this = crt::New(0x3e2);
      local_4 = 0x15;
      if (this == (CNetGame *)0x0) {
        g_pNetGame = (CNetGame *)0x0;
      }
      else {
        pcVar9 = &g_szPassword;
        pcVar8 = &g_szNickName;
        port = _atol(&g_szPort);
        g_pNetGame = CNetGame::CNetGame(this,&g_szHost,port,pcVar8,pcVar9);
      }
      DAT_1026e8fc = 1;
    }
    ExceptionList = local_c;
    return;
  }
  ExceptionList = &local_c;
  InitUserFilesDir();
  PrintStats(&DAT_1026e350,"%s\\sa-mp.cfg",&DAT_1026e660);
  PrintStats(&DAT_1026e558,"%s\\chatlog.txt",&DAT_1026e660);
  pvVar2 = crt::New(0x8309);
  local_4 = 0;
  if (pvVar2 == (void *)0x0) {
    g_pConfig = 0;
  }
  else {
    g_pConfig = CConfig::CConfig(&DAT_1026e350);
  }
  local_4 = 0xffffffff;
  timeBeginPeriod(1);
  SetFlag1014FAF4();
  wnd::SetupGameWindow();
  _DAT_1026dd28 = _DAT_00c97c28;
  g_pD3DDevice = (int *)CGame::Unk_100A0C40();
  _DAT_00c97c28 = crt::New(4);
  if (_DAT_00c97c28 == (undefined4 *)0x0) {
    _DAT_00c97c28 = (undefined4 *)0x0;
  }
  else {
    *_DAT_00c97c28 = &PTR_QueryInterface_100ed8c8;
  }
  uVar7 = 0;
  piVar6 = g_pD3DDevice;
  (**(code **)(*g_pD3DDevice + 0x30))(g_pD3DDevice,0);
  pvVar2 = crt::New(0x28);
  local_c = (void *)0x1;
  if (pvVar2 == (void *)0x0) {
    g_pFonts = 0;
  }
  else {
    g_pFonts = CFonts::CFonts(g_pD3DDevice);
  }
  local_c = (void *)0xffffffff;
  pvVar2 = crt::New(0x63ea);
  local_c = (void *)0x2;
  if (pvVar2 == (void *)0x0) {
    g_pChat = 0;
  }
  else {
    g_pChat = CChat::CChat(g_pD3DDevice,g_pFonts,&DAT_1026e558);
  }
  local_c = (void *)0xffffffff;
  pvVar2 = crt::New(0x1afc);
  local_c = (void *)0x3;
  if (pvVar2 == (void *)0x0) {
    g_pInput = 0;
  }
  else {
    g_pInput = CInput::CInput(g_pD3DDevice);
  }
  local_c = (void *)0xffffffff;
  DAT_1014083c = SampCalloc(1,0x186a1);
  DAT_10140840 = SampCalloc(1,0x186a1);
  iVar3 = CConfig::GetIntValue("timestamp");
  iVar4 = g_pChat;
  if (iVar3 != 0) {
    *(undefined1 *)(g_pChat + 0xc) = 1;
    *(undefined4 *)(iVar4 + 0x63da) = 1;
  }
  iVar4 = CConfig::GetIntValue("pagesize");
  if (iVar4 != 0) {
    uVar5 = CConfig::GetIntValue("pagesize");
    CChat::SetPageSize(uVar5);
  }
  iVar4 = CConfig::GetIntValue("nohudscalefix");
  if (iVar4 == 1) {
    g_10117478 = 0;
  }
  CreateDialogResourceManager();
  if (DAT_1026dd34 != 0) {
    pvVar2 = crt::New(0x157);
    local_c = (void *)0x4;
    if (pvVar2 == (void *)0x0) {
      g_pDeathWindow = 0;
    }
    else {
      g_pDeathWindow = CDeathWindow::CDeathWindow(g_pD3DDevice);
    }
    local_c = (void *)0xffffffff;
    pvVar2 = crt::New(0x20);
    local_c = (void *)0x5;
    if (pvVar2 == (void *)0x0) {
      g_pSampLogo = 0;
    }
    else {
      g_pSampLogo = CSampLogo::CSampLogo(g_pD3DDevice);
    }
    local_c = (void *)0xffffffff;
    pvVar2 = crt::New(0xc);
    local_c = (void *)0x6;
    if (pvVar2 == (void *)0x0) {
      DAT_1026e890 = 0;
    }
    else {
      DAT_1026e890 = CPlayerTags::CPlayerTags(g_pD3DDevice);
    }
    local_c = (void *)0xffffffff;
    pvVar2 = crt::New(0x44);
    local_c = (void *)0x7;
    if (pvVar2 == (void *)0x0) {
      g_pScoreboard = 0;
    }
    else {
      g_pScoreboard = CScoreboard::CScoreboard(g_pD3DDevice);
    }
    local_c = (void *)0xffffffff;
    pvVar2 = crt::New(0x29d);
    local_c = (void *)0x8;
    if (pvVar2 == (void *)0x0) {
      g_pDialog = 0;
    }
    else {
      g_pDialog = CDialog::CDialog(g_pD3DDevice);
    }
    local_c = (void *)0xffffffff;
    pvVar2 = crt::New(0x28);
    local_c = (void *)0x9;
    if (pvVar2 == (void *)0x0) {
      DAT_1026e89c = 0;
    }
    else {
      DAT_1026e89c = CObjectEditPanel::CObjectEditPanel(g_pD3DDevice);
    }
    local_c = (void *)0xffffffff;
    pvVar2 = crt::New(0x260);
    local_c = (void *)0xa;
    if (pvVar2 == (void *)0x0) {
      g_pDownloadWindow = 0;
    }
    else {
      g_pDownloadWindow = CDownloadWindow::CDownloadWindow(g_pD3DDevice);
    }
    local_c = (void *)0xffffffff;
    pvVar2 = crt::New(0x18);
    local_c = (void *)0xb;
    if (pvVar2 == (void *)0x0) {
      g_pNetStats = 0;
    }
    else {
      g_pNetStats = CNetStats::CNetStats(g_pD3DDevice);
    }
    local_c = (void *)0xffffffff;
    pvVar2 = crt::New(0x18);
    local_c = (void *)0xc;
    if (pvVar2 == (void *)0x0) {
      g_pSrvNetStats = 0;
    }
    else {
      g_pSrvNetStats = CSrvNetStats::CSrvNetStats(g_pD3DDevice);
    }
    local_c = (void *)0xffffffff;
    pvVar2 = crt::New(4);
    local_c = (void *)0xd;
    if (pvVar2 == (void *)0x0) {
      DAT_1026e8bc = 0;
    }
    else {
      DAT_1026e8bc = CKeyHelp::Construct(g_pD3DDevice);
    }
    local_c = (void *)0xffffffff;
    pvVar2 = crt::New(0x44a20);
    local_c = (void *)0xe;
    if (pvVar2 == (void *)0x0) {
      g_pChatBubble = 0;
    }
    else {
      g_pChatBubble = CChatBubble::CChatBubble(piVar6,uVar7,pvVar2);
    }
    local_c = (void *)0xffffffff;
  }
  pvVar2 = crt::New(8);
  local_c = (void *)0xf;
  if (pvVar2 == (void *)0x0) {
    g_1026E8A4 = 0;
  }
  else {
    g_1026E8A4 = CLabelRenderer::Construct(g_pD3DDevice);
  }
  local_c = (void *)0xffffffff;
  pvVar2 = crt::New(0x117);
  local_c = (void *)0x10;
  if (pvVar2 == (void *)0x0) {
    g_pObjEditA = 0;
  }
  else {
    g_pObjEditA = CObjectEdit::CObjectEdit(g_pD3DDevice);
  }
  local_c = (void *)0xffffffff;
  pvVar2 = crt::New(6);
  local_c = (void *)0x11;
  if (pvVar2 == (void *)0x0) {
    g_pObjectSelection = 0;
  }
  else {
    g_pObjectSelection = CObjectSelection::CObjectSelection(piVar6,uVar7,pvVar2);
  }
  local_c = (void *)0xffffffff;
  g_pTextDrawSelection = crt::New(10);
  if (g_pTextDrawSelection == (undefined4 *)0x0) {
    g_pTextDrawSelection = (undefined4 *)0x0;
  }
  else {
    *g_pTextDrawSelection = 0;
    *(undefined2 *)(g_pTextDrawSelection + 2) = 0xffff;
    g_pTextDrawSelection[1] = 0xffffffff;
  }
  pvVar2 = crt::New(0x24);
  local_c = (void *)0x12;
  if (pvVar2 == (void *)0x0) {
    g_1026E8E8 = 0;
  }
  else {
    g_1026E8E8 = CLicensePlate::CLicensePlate(g_pD3DDevice);
  }
  local_c = (void *)0xffffffff;
  pvVar2 = crt::New(0xc);
  local_c = (void *)0x13;
  if (pvVar2 == (void *)0x0) {
    DAT_1026e8ec = 0;
  }
  else {
    DAT_1026e8ec = CMaterialTextGenerator::CMaterialTextGenerator(g_pD3DDevice);
  }
  local_c = (void *)0xffffffff;
  pvVar2 = crt::New(0x1c);
  local_c = (void *)0x14;
  if (pvVar2 == (void *)0x0) {
    DAT_1026e8f0 = 0;
  }
  else {
    DAT_1026e8f0 = CSnapshot::CSnapshot(piVar6,uVar7,pvVar2);
  }
  local_c = (void *)0xffffffff;
  CreateGuiDialogs();
  RegisterCommands();
  DAT_1026e908 = *(undefined4 *)(_DAT_00c97b24 + 0x20);
  *(code **)(_DAT_00c97b24 + 0x20) = RenderStateSetHook;
  CGame::Unk_100A04D0();
  CGame::SetClockFrozen(0);
  if (g_bDebugCommands != 0) {
    CCamera::Unk_1009D120();
    CCamera::Unk_1009D030();
    CGame::Unk_100A1680(1);
    CGame::Unk_100A0D30(0);
    pcVar8 = &DAT_1026e140;
    do {
      pcVar9 = pcVar8;
      pcVar8 = pcVar9 + 1;
    } while (*pcVar9 != '\0');
    if (pcVar9 + -0x1026e140 != (char *)0x0) {
      LoadDebugScript(&DAT_1026e140,uVar7,pcVar9 + -0x1026e140);
    }
  }
  iVar4 = CConfig::GetIntValue("fpslimit");
  if (iVar4 == 0) {
    CConfig::SetIntValue("fpslimit",0x30,0);
    iVar4 = 0x30;
  }
  else if ((iVar4 < 0x14) || (0x5a < iVar4)) goto LAB_100c56e0;
  CGame::Unk_100A04A0(iVar4);
LAB_100c56e0:
  cVar1 = CConfig::IsValueSet("multicore");
  if (cVar1 == '\0') {
    CConfig::SetIntValue("multicore",1,0);
  }
  iVar4 = CConfig::GetIntValue("multicore");
  if (iVar4 == 0) {
    dwProcessAffinityMask = 1;
    hProcess = GetCurrentProcess();
    SetProcessAffinityMask(hProcess,dwProcessAffinityMask);
  }
  g_pAudioStream = crt::New(1);
  if (g_pAudioStream == (undefined1 *)0x0) {
    g_pAudioStream = (undefined1 *)0x0;
  }
  else {
    *g_pAudioStream = 0;
  }
  CAudioStream::Initialize();
  iVar4 = CConfig::GetIntValue("disableheadmove");
  *(uint *)(g_pGame + 0x59) = (uint)(iVar4 == 0);
  DAT_1026e8f8 = 1;
  ExceptionList = unaff_ESI;
  return;
}

/* ---- 100c5800 game::MainLoop  size=128  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::MainLoop(void)

{
  InitSamp();
  if (g_pD3DDevice != (int *)0x0) {
    (**(code **)(*g_pD3DDevice + 0xe4))(g_pD3DDevice,0x1c,DAT_1026e928 == 0);
    (**(code **)(*g_pD3DDevice + 0xe4))(g_pD3DDevice,0x23,0);
    (**(code **)(*g_pD3DDevice + 0xe4))(g_pD3DDevice,0x8c,3);
  }
  if (g_pNetGame != (CNetGame *)0x0) {
    CNetGame::Process(g_pNetGame);
  }
  if (g_pAudioStream != 0) {
    CAudioStream::Process();
  }
  if (g_pGame != 0) {
    CAudio::Unk_100A1AA0();
    return;
  }
  return;
}

/* ---- 100c5880 game::MainLoopHook  size=199  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined8 game::MainLoopHook(void)

{
  void *_Memory;
  int iVar1;
  DWORD DVar2;
  undefined4 extraout_ECX;
  undefined4 uVar3;
  undefined4 in_EDX;
  undefined4 uVar4;
  undefined4 unaff_EBX;
  undefined4 unaff_EBP;
  undefined4 unaff_ESI;
  undefined8 uVar5;
  undefined4 extraout_var;
  
  MainLoop();
  uVar5 = CONCAT44(in_EDX,g_1026E920);
  uVar3 = extraout_var;
  if ((g_1026E920 != 0) || (uVar5 = (*(code *)0x53e230)(), uVar3 = extraout_ECX, g_1026E920 != 0)) {
    g_1026E920 = 0;
  }
  uVar4 = (undefined4)((ulonglong)uVar5 >> 0x20);
  if ((((g_pGame != 0) &&
       (iVar1 = CGame::Unk_100A0210(0,unaff_ESI,unaff_EBP,&stack0xfffffff4,unaff_EBX,uVar4,uVar3),
       iVar1 == 0)) && (g_pNetGame != (void *)0x0)) &&
     (*(int *)(*(int *)((int)g_pNetGame + 0x3de) + 0x20) != 0)) {
    CTextDrawPool::Draw();
  }
  if (DAT_1026e878 == 0) {
    if (g_pGame != 0) {
      CGame::Unk_1009FEC0();
    }
    if (10 < DAT_1026e918) {
      _DAT_1026e91c = 1;
    }
    return CONCAT44(uVar4,(int)uVar5);
  }
  DVar2 = GetTickCount();
  _Memory = g_pNetGame;
  if (DVar2 - _DAT_1026e87c < 0x3e9) {
    return CONCAT44(uVar4,(int)uVar5);
  }
  if (g_pNetGame != (void *)0x0) {
    CNetGame::~CNetGame();
    crt::Delete(_Memory);
    g_pNetGame = (void *)0x0;
  }
                    /* WARNING: Subroutine does not return */
  ExitProcess(0);
}

/* ---- 100c5950 game::DllMain  size=417  callers=0  [reversed] ----
 * strings: 'samp.saa'; 'samp.saa'; 'gtaweap3.ttf'; 'sampaux3.ttf'
 */
/* WARNING: Type propagation algorithm not settling */
/* samp-re: reversed */

undefined4 game::DllMain(HMODULE param_1,int param_2)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  void *pvVar5;
  CHAR local_110;
  char acStack_10f [4];
  char acStack_10b [4];
  undefined1 auStack_107 [251];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e4aac;
  local_c = ExceptionList;
  if (param_2 == 1) {
    g_1026E880 = param_1;
    ExceptionList = &local_c;
    ParseCommandLine();
    if ((g_bDebugCommands != 0) || (DAT_1026dd34 != 0)) {
      SetUnhandledExceptionFilter(crash::ExceptionFilter);
      DAT_1026e884 = MainLoopHook;
      GetModuleFileNameA(g_1026E880,&local_110,0x104);
      pcVar3 = &local_110;
      do {
        cVar1 = *pcVar3;
        pcVar3 = pcVar3 + 1;
      } while (cVar1 != '\0');
      iVar4 = (int)pcVar3 - (int)acStack_10f;
      cVar1 = (&local_110)[iVar4];
      while (cVar1 != '\\') {
        iVar2 = iVar4 + -10;
        iVar4 = iVar4 + -1;
        cVar1 = auStack_107[iVar2];
      }
      builtin_strncpy(acStack_10f + iVar4,"samp",4);
      builtin_strncpy(acStack_10b + iVar4,".saa",4);
      auStack_107[iVar4] = 0;
      pvVar5 = crt::New(0x935);
      local_4 = 0;
      if (pvVar5 == (void *)0x0) {
        g_pArchive = 0;
      }
      else {
        g_pArchive = CArchiveFS::CArchiveFS(pvVar5);
      }
      local_4 = 0xffffffff;
      AddFontResourceA("gtaweap3.ttf");
      AddFontResourceA("sampaux3.ttf");
      filehooks::InstallShowCursorHook();
      pvVar5 = crt::New(0x142);
      local_4 = 1;
      if (pvVar5 == (void *)0x0) {
        g_pGame = 0;
      }
      else {
        g_pGame = CGame::CGame(pvVar5);
      }
      __beginthread(StartupThread,0,(void *)0x0);
    }
  }
  ExceptionList = local_c;
  return 1;
}

/* ---- 100c5b20 game::GetCaptionFontSize  size=71  callers=1  [reversed] ----
 * strings: 'fontsize'
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

int game::GetCaptionFontSize(void)

{
  int iVar1;
  int iVar2;
  
  if (_DAT_00c17044 < 0x400) {
    iVar2 = 0xe;
  }
  else if (_DAT_00c17044 < 0x578) {
    iVar2 = 0x10;
  }
  else {
    iVar2 = (uint)(0x63f < _DAT_00c17044) * 2 + 0x12;
  }
  iVar1 = CConfig::GetIntValue("fontsize");
  return iVar2 + iVar1 * 2;
}

/* ---- 100c5b70 game::GetFontSize  size=50  callers=1  [reversed] ----
 * strings: 'fontsize'
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

int game::GetFontSize(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0xe;
  if (_DAT_00c17044 < 0x400) {
    iVar2 = 0xc;
  }
  iVar1 = CConfig::GetIntValue("fontsize");
  iVar1 = iVar2 + iVar1 * 2;
  if (iVar1 < iVar2) {
    iVar1 = iVar2;
  }
  return iVar1;
}

/* ---- 100c5bb0 game::GetLargeFontSize  size=21  callers=1  [reversed] ----
 * strings: 'fontsize'
 */
/* samp-re: reversed */

int game::GetLargeFontSize(void)

{
  int iVar1;
  
  iVar1 = CConfig::GetIntValue("fontsize");
  return iVar1 * 2 + 0x14;
}

/* ---- 100c5bd0 game::GetFontWeight  size=42  callers=3  [reversed] ----
 * strings: 'fontweight'
 */
/* samp-re: reversed */

int game::GetFontWeight(void)

{
  int iVar1;
  
  iVar1 = CConfig::GetIntValue("fontweight");
  if (iVar1 == 0) {
    return 700;
  }
  return (-(uint)(iVar1 != 1) & 300) + 400;
}

/* ---- 100c5c00 game::GetFontFace  size=47  callers=3  [reversed] ----
 * strings: 'fontface'; 'fontface'; 'Arial'
 */
/* samp-re: reversed */

char * game::GetFontFace(void)

{
  int iVar1;
  char *pcVar2;
  
  if (g_pConfig != 0) {
    iVar1 = CConfig::GetStringValue("fontface");
    if (iVar1 != 0) {
      pcVar2 = (char *)CConfig::GetStringValue("fontface");
      return pcVar2;
    }
  }
  return s_Arial_10117494;
}

/* ---- 100c5c30 game::CreateDialogResourceManager  size=111  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::CreateDialogResourceManager(void)

{
  void *pvVar1;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e4acb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  pvVar1 = crt::New(0x24);
  local_4 = 0;
  if (pvVar1 == (void *)0x0) {
    DAT_1026e968 = 0;
  }
  else {
    DAT_1026e968 = CDXUTDialogResourceManager::CDXUTDialogResourceManager(pvVar1);
  }
  local_4 = 0xffffffff;
  CDXUTDialogResourceManager::OnCreateDevice(g_pD3DDevice);
  CDXUTDialogResourceManager::OnResetDevice();
  ExceptionList = local_c;
  return;
}

/* ---- 100c5ca0 FUN_100c5ca0  size=30  callers=0  [todo] ----
 */
void FUN_100c5ca0(byte param_1)

{
  void *in_ECX;
  
  CDXUTDialog::~CDXUTDialog();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 100c5cc0 game::RecalcDialogs  size=106  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void game::RecalcDialogs(void)

{
  if (DAT_1026e970 != 0) {
    CDXUTDialog::SetFonts();
  }
  if (DAT_1026e96c != 0) {
    CDXUTDialog::SetFonts();
  }
  if (g_pClassSelectionDialog != 0) {
    CDXUTDialog::SetFonts();
  }
  if (DAT_1026e978 != 0) {
    CDXUTDialog::SetFonts();
  }
  if (DAT_1026e97c != 0) {
    CDXUTDialog::SetFonts();
  }
  if (DAT_1026e980 != 0) {
    CDXUTDialog::SetFonts();
  }
  if (g_pDownloadWindow != 0) {
    CDownloadWindow::Recalc();
    return;
  }
  return;
}

/* ---- 100c5d30 game::ServerDialogCallback  size=131  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::ServerDialogCallback(int param_1,int param_2)

{
  char cVar1;
  
  if (param_2 == 0x13) {
    if (param_1 == 0x601) {
      if (g_pDialog == 0) {
        return;
      }
      cVar1 = CInput::Unk_100690A0();
      if (cVar1 != '\0') {
        return;
      }
      CDialog::Close(1);
      return;
    }
  }
  else if (param_2 == 0x14) {
    if (param_1 == 0x101) goto LAB_100c5d6f;
  }
  else if ((param_2 == 0x15) && (param_1 == 0x101)) {
    if (g_pDialog == 0) {
      return;
    }
    CDialog::Close(0);
    return;
  }
  if (param_1 != 0x701) {
    return;
  }
LAB_100c5d6f:
  if (g_pDialog != 0) {
    CDialog::Close(1);
  }
  return;
}

/* ---- 100c5dc0 game::InputCallback  size=50  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::InputCallback(int param_1,int param_2)

{
  char cVar1;
  
  if (((param_2 == 1) && (param_1 == 0x601)) && (g_pInput != 0)) {
    cVar1 = CInput::Unk_100690A0();
    if (cVar1 == '\0') {
      CInput::ProcessInput();
    }
  }
  return;
}

/* ---- 100c5e00 game::ScoreboardCallback  size=37  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::ScoreboardCallback(int param_1)

{
  if (((DAT_1026e970 != 0) && (param_1 == 0x701)) && (g_pScoreboard != 0)) {
    CScoreboard::ClickPlayer();
  }
  return;
}

/* ---- 100c5e30 game::ClassSelectCallback  size=89  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::ClassSelectCallback(int param_1,int param_2)

{
  CLocalPlayer *this;
  
  this = *(CLocalPlayer **)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) + 0x2f3a);
  if (param_2 == 4) {
    if (param_1 == 0x101) {
      CLocalPlayer::SendRequestSpawn(this);
    }
  }
  else if (param_2 == 5) {
    if (param_1 == 0x101) {
      CLocalPlayer::NextClass(this);
      return;
    }
  }
  else if ((param_2 == 6) && (param_1 == 0x101)) {
    CLocalPlayer::PrevClass(this);
    return;
  }
  return;
}

/* ---- 100c5e90 game::EmptyDialogCallbackA  size=3  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::EmptyDialogCallbackA(void)

{
  return;
}

/* ---- 100c5ea0 game::EmptyDialogCallbackB  size=3  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void game::EmptyDialogCallbackB(void)

{
  return;
}

/* ---- 100c5eb0 game::CreateGuiDialogs  size=1607  callers=1  [reversed] ----
 * strings: 'Spawn'; 'mouse.png'
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void game::CreateGuiDialogs(void)

{
  undefined4 uVar1;
  int iVar2;
  void *pvVar3;
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  pvVar3 = DAT_1026e970;
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_100e4b22;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  if (DAT_1026e970 != (void *)0x0) {
    ExceptionList = &pvStack_c;
    CDXUTDialog::~CDXUTDialog();
    crt::Delete(pvVar3);
    DAT_1026e970 = (void *)0x0;
  }
  pvVar3 = DAT_1026e96c;
  if (DAT_1026e96c != (void *)0x0) {
    CDXUTDialog::~CDXUTDialog();
    crt::Delete(pvVar3);
    DAT_1026e96c = (void *)0x0;
  }
  if (DAT_1026e984 != (int *)0x0) {
    (**(code **)(*DAT_1026e984 + 8))(DAT_1026e984);
    DAT_1026e984 = (int *)0x0;
  }
  pvVar3 = g_pClassSelectionDialog;
  if (g_pClassSelectionDialog != (void *)0x0) {
    CDXUTDialog::~CDXUTDialog();
    crt::Delete(pvVar3);
    g_pClassSelectionDialog = (void *)0x0;
  }
  pvVar3 = DAT_1026e978;
  if (DAT_1026e978 != (void *)0x0) {
    CDXUTDialog::~CDXUTDialog();
    crt::Delete(pvVar3);
    DAT_1026e978 = (void *)0x0;
  }
  pvVar3 = DAT_1026e97c;
  if (DAT_1026e97c != (void *)0x0) {
    CDXUTDialog::~CDXUTDialog();
    crt::Delete(pvVar3);
    DAT_1026e97c = (void *)0x0;
  }
  pvVar3 = DAT_1026e980;
  if (DAT_1026e980 != (void *)0x0) {
    CDXUTDialog::~CDXUTDialog();
    crt::Delete(pvVar3);
    DAT_1026e980 = (void *)0x0;
  }
  pvVar3 = crt::New(0x1ea);
  uStack_4 = 0;
  if (pvVar3 == (void *)0x0) {
    DAT_1026e970 = (void *)0x0;
  }
  else {
    DAT_1026e970 = (void *)CDXUTDialog::CDXUTDialog();
  }
  uStack_4 = 0xffffffff;
  CDXUTDialog::Init(DAT_1026e968);
  CDXUTDialog::SetCallback(ScoreboardCallback,0);
  iVar2 = (int)DAT_1026e970;
  *(undefined4 *)((int)DAT_1026e970 + 0x11e) = 0x280;
  *(undefined4 *)(iVar2 + 0x122) = 0x1e0;
  iVar2 = (int)DAT_1026e970;
  *(undefined4 *)((int)DAT_1026e970 + 0x116) = 0;
  *(undefined4 *)(iVar2 + 0x11a) = 0;
  CDXUTDialog::SetBackgroundColors(0x960a0a0a,0x960a0a0a,0x960a0a0a,0x960a0a0a);
  *(undefined1 *)((int)DAT_1026e970 + 2) = 1;
  *(undefined1 *)((int)DAT_1026e970 + 1) = 1;
  *(undefined1 *)((int)DAT_1026e970 + 0x13) = 0;
  if (g_pScoreboard != 0) {
    CScoreboard::Create(DAT_1026e970);
  }
  pvVar3 = crt::New(0x1ea);
  uStack_4 = 1;
  if (pvVar3 == (void *)0x0) {
    DAT_1026e96c = (void *)0x0;
  }
  else {
    DAT_1026e96c = (void *)CDXUTDialog::CDXUTDialog();
  }
  uStack_4 = 0xffffffff;
  CDXUTDialog::Init(DAT_1026e968);
  CDXUTDialog::SetCallback(InputCallback,0);
  iVar2 = (int)DAT_1026e96c;
  *(undefined4 *)((int)DAT_1026e96c + 0x116) = 0;
  *(undefined4 *)(iVar2 + 0x11a) = 0;
  iVar2 = (int)DAT_1026e96c;
  uVar1 = _DAT_00c17048;
  *(undefined4 *)((int)DAT_1026e96c + 0x11e) = _DAT_00c17044;
  *(undefined4 *)(iVar2 + 0x122) = uVar1;
  *(undefined1 *)((int)DAT_1026e96c + 2) = 1;
  *(undefined1 *)((int)DAT_1026e96c + 1) = 1;
  pvVar3 = crt::New(0x1ea);
  uStack_4 = 2;
  if (pvVar3 == (void *)0x0) {
    g_pClassSelectionDialog = (void *)0x0;
  }
  else {
    g_pClassSelectionDialog = (void *)CDXUTDialog::CDXUTDialog();
  }
  uStack_4 = 0xffffffff;
  CDXUTDialog::Init(DAT_1026e968);
  CDXUTDialog::SetCallback(ClassSelectCallback,0);
  iVar2 = (int)g_pClassSelectionDialog;
  *(undefined4 *)((int)g_pClassSelectionDialog + 0x116) = 0;
  *(undefined4 *)(iVar2 + 0x11a) = 0;
  iVar2 = (int)g_pClassSelectionDialog;
  *(undefined4 *)((int)g_pClassSelectionDialog + 0x11e) = 0x136;
  *(undefined4 *)(iVar2 + 0x122) = 0x28;
  CDXUTDialog::SetBackgroundColors(0x960a0a0a,0x960a0a0a,0x960a0a0a,0x960a0a0a);
  *(undefined1 *)((int)g_pClassSelectionDialog + 2) = 1;
  *(undefined1 *)((int)g_pClassSelectionDialog + 1) = 0;
  *(undefined1 *)((int)g_pClassSelectionDialog + 0x13) = 0;
  CDXUTDialog::AddButton(6,&DAT_100edb20,10,5,0x5a,0x1e,0,0,0);
  CDXUTDialog::AddButton(5,&DAT_100edb1c,0x6e,5,0x5a,0x1e,0,0,0);
  CDXUTDialog::AddButton(4,"Spawn",0xd2,5,0x5a,0x1e,0,0,0);
  if (g_pChat != 0) {
    CChat::CreateScrollBar(DAT_1026e96c);
  }
  if (g_pInput != 0) {
    CInput::CreateEditBox(DAT_1026e96c);
  }
  pvVar3 = crt::New(0x1ea);
  uStack_4 = 3;
  if (pvVar3 == (void *)0x0) {
    DAT_1026e978 = (void *)0x0;
  }
  else {
    DAT_1026e978 = (void *)CDXUTDialog::CDXUTDialog();
  }
  uStack_4 = 0xffffffff;
  CDXUTDialog::Init(DAT_1026e968);
  CDXUTDialog::SetCallback(ServerDialogCallback,0);
  iVar2 = (int)DAT_1026e978;
  *(undefined4 *)((int)DAT_1026e978 + 0x116) = 0;
  *(undefined4 *)(iVar2 + 0x11a) = 0;
  iVar2 = (int)DAT_1026e978;
  *(undefined4 *)((int)DAT_1026e978 + 0x11e) = 600;
  *(undefined4 *)(iVar2 + 0x122) = 300;
  *(undefined1 *)((int)DAT_1026e978 + 2) = 1;
  *(undefined1 *)((int)DAT_1026e978 + 1) = 1;
  CDXUTDialog::SetBackgroundColors(0xdc050505,0xdc050505,0xdc050505,0xdc050505);
  *(undefined1 *)((int)DAT_1026e978 + 0x13) = 0;
  if (g_pDialog != 0) {
    CDialog::Create(DAT_1026e978);
  }
  pvVar3 = crt::New(0x1ea);
  uStack_4 = 4;
  if (pvVar3 == (void *)0x0) {
    DAT_1026e97c = (void *)0x0;
  }
  else {
    DAT_1026e97c = (void *)CDXUTDialog::CDXUTDialog();
  }
  uStack_4 = 0xffffffff;
  CDXUTDialog::Init(DAT_1026e968);
  CDXUTDialog::SetCallback(EmptyDialogCallbackA,0);
  iVar2 = (int)DAT_1026e97c;
  *(undefined4 *)((int)DAT_1026e97c + 0x116) = 0;
  *(undefined4 *)(iVar2 + 0x11a) = 0;
  iVar2 = (int)DAT_1026e97c;
  *(undefined4 *)((int)DAT_1026e97c + 0x11e) = 500;
  *(undefined4 *)(iVar2 + 0x122) = 0xa0;
  *(undefined1 *)((int)DAT_1026e97c + 2) = 1;
  *(undefined1 *)((int)DAT_1026e97c + 1) = 1;
  CDXUTDialog::SetBackgroundColors(0xdc050505,0xdc050505,0xdc050505,0xdc050505);
  *(undefined1 *)((int)DAT_1026e97c + 0x13) = 0;
  if (DAT_1026e89c != 0) {
    CObjectEditPanel::SetDialog(DAT_1026e97c);
  }
  pvVar3 = crt::New(0x1ea);
  uStack_4 = 5;
  if (pvVar3 == (void *)0x0) {
    DAT_1026e980 = (void *)0x0;
  }
  else {
    DAT_1026e980 = (void *)CDXUTDialog::CDXUTDialog();
  }
  uStack_4 = 0xffffffff;
  CDXUTDialog::Init(DAT_1026e968);
  CDXUTDialog::SetCallback(EmptyDialogCallbackB,0);
  iVar2 = (int)DAT_1026e980;
  *(undefined4 *)((int)DAT_1026e980 + 0x116) = 0;
  *(undefined4 *)(iVar2 + 0x11a) = 0;
  iVar2 = (int)DAT_1026e980;
  *(undefined4 *)((int)DAT_1026e980 + 0x11e) = 500;
  *(undefined4 *)(iVar2 + 0x122) = 0xa0;
  *(undefined1 *)((int)DAT_1026e980 + 2) = 1;
  *(undefined1 *)((int)DAT_1026e980 + 1) = 0;
  CDXUTDialog::SetBackgroundColors(0xdc050505,0xdc050505,0xdc050505,0xdc050505);
  *(undefined1 *)((int)DAT_1026e980 + 0x13) = 0;
  if (g_pDownloadWindow != 0) {
    CDownloadWindow::Create(DAT_1026e980);
  }
  if (DAT_1026e984 == (int *)0x0) {
    (**(code **)(*g_pD3DDevice + 0x90))(g_pD3DDevice,0x20,0x20,0x15,2,&DAT_1026e984,0);
    D3DXLoadSurfaceFromFileA(DAT_1026e984,0,0,"mouse.png",0,1,0,0);
    if (DAT_1026e984 != (int *)0x0) {
      (**(code **)(*g_pD3DDevice + 0x28))(g_pD3DDevice,0,0,DAT_1026e984);
    }
  }
  ExceptionList = pvStack_c;
  return;
}

