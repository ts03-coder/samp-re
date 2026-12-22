/*
 * Module: net/Downloader (own)
 * Range: 0x1000B7E0-0x1000E000
 * Notes: "%s\\0x%X.dff", "AddURLRequest", DownloadRedirect
 * Functions: 62
 */

/* ---- 1000b800 FUN_1000b800  size=33  callers=4  [todo] ----
 */
void FUN_1000b800(void)

{
  undefined4 *in_ECX;
  
  if ((*(char *)((int)in_ECX + 0xd) != '\0') && ((void *)*in_ECX != (void *)0x0)) {
    crt::free((void *)*in_ECX);
    *in_ECX = 0;
  }
  return;
}

/* ---- 1000b830 FUN_1000b830  size=35  callers=6  [todo] ----
 */
void FUN_1000b830(void)

{
  int in_ECX;
  
  if ((*(char *)(in_ECX + 0x19) != '\0') && (*(void **)(in_ECX + 0xc) != (void *)0x0)) {
    crt::free(*(void **)(in_ECX + 0xc));
    *(undefined4 *)(in_ECX + 0xc) = 0;
  }
  return;
}

/* ---- 1000b860 FUN_1000b860  size=30  callers=0  [todo] ----
 */
void FUN_1000b860(byte param_1)

{
  void *in_ECX;
  
  FUN_1000b830();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 1000b8d0 FUN_1000b8d0  size=121  callers=2  [todo] ----
 */
void FUN_1000b8d0(void)

{
  void *pvVar1;
  int in_ECX;
  
  pvVar1 = *(void **)(in_ECX + 0x23);
  if (pvVar1 != (void *)0x0) {
    if ((*(char *)((int)pvVar1 + 0x19) != '\0') && (*(void **)((int)pvVar1 + 0xc) != (void *)0x0)) {
      crt::free(*(void **)((int)pvVar1 + 0xc));
      *(undefined4 *)((int)pvVar1 + 0xc) = 0;
    }
    crt::Delete(pvVar1);
    *(undefined4 *)(in_ECX + 0x23) = 0;
  }
  pvVar1 = *(void **)(in_ECX + 0x1f);
  if (pvVar1 != (void *)0x0) {
    if ((*(char *)((int)pvVar1 + 0x19) != '\0') && (*(void **)((int)pvVar1 + 0xc) != (void *)0x0)) {
      crt::free(*(void **)((int)pvVar1 + 0xc));
      *(undefined4 *)((int)pvVar1 + 0xc) = 0;
    }
    crt::Delete(pvVar1);
    *(undefined4 *)(in_ECX + 0x1f) = 0;
  }
  if ((*(char *)(in_ECX + 0x11) != '\0') && (*(void **)(in_ECX + 4) != (void *)0x0)) {
    crt::free(*(void **)(in_ECX + 4));
    *(undefined4 *)(in_ECX + 4) = 0;
  }
  return;
}

/* ---- 1000b970 FUN_1000b970  size=37  callers=1  [todo] ----
 */
void FUN_1000b970(void)

{
  int in_ECX;
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = (undefined4 *)(in_ECX + 0x222);
  for (iVar1 = 0x47; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined2 *)puVar2 = 0;
  puVar2 = (undefined4 *)(in_ECX + 0x1345);
  for (iVar1 = 0x348; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  return;
}

/* ---- 1000b9a0 FUN_1000b9a0  size=121  callers=1  [todo] ----
 */
void FUN_1000b9a0(undefined1 *param_1,int param_2,char *param_3)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  int iVar4;
  
  pcVar2 = param_3;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  iVar4 = 0;
  iVar3 = 0;
  if (pcVar2 == param_3 + 1) {
    *param_1 = 0;
    return;
  }
  do {
    if (param_2 == 0) break;
    cVar1 = param_3[iVar4];
    if ((((cVar1 == '.') || (('`' < cVar1 && (cVar1 < '{')))) || (('@' < cVar1 && (cVar1 < '['))))
       || (('/' < cVar1 && (cVar1 < ':')))) {
      param_1[iVar3] = cVar1;
      param_2 = param_2 + -1;
      iVar3 = iVar3 + 1;
    }
    iVar4 = iVar4 + 1;
  } while (iVar4 != (int)pcVar2 - (int)(param_3 + 1));
  param_1[iVar3] = 0;
  return;
}

/* ---- 1000ba20 FUN_1000ba20  size=198  callers=2  [todo] ----
 * strings: '%s\\local'; '%s\\%s.%d'
 */
void FUN_1000ba20(void)

{
  char *_Dest;
  undefined4 uVar1;
  int iVar2;
  int in_ECX;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined2 local_4;
  
  if (*(char *)(in_ECX + 8) == '\0') {
    game::InitCustomModelInfos();
    game::RegisterCollisionChunk();
    uVar1 = FUN_100c4360();
    __snprintf((char *)(in_ECX + 0x10e),0x104,"%s\\local",uVar1);
    local_1c = 0;
    local_18 = 0;
    local_14 = 0;
    local_10 = 0;
    local_c = 0;
    local_8 = 0;
    local_4 = 0;
    FUN_1000b9a0(&local_1c,0x19,g_pNetGame + 0x30);
    _Dest = (char *)(in_ECX + 9);
    uVar1 = FUN_100c4360(&local_1c,*(undefined4 *)(g_pNetGame + 0x235));
    __snprintf(_Dest,0x104,"%s\\%s.%d",uVar1);
    iVar2 = game::FileExists(_Dest);
    if (iVar2 == 0) {
      CreateDirectoryA(_Dest,(LPSECURITY_ATTRIBUTES)0x0);
    }
    *(undefined1 *)(in_ECX + 8) = 1;
    *(undefined4 *)(in_ECX + 0x213) = 2;
  }
  return;
}

/* ---- 1000baf0 FUN_1000baf0  size=129  callers=2  [todo] ----
 * strings: '%s/0x%X.dff'; '%s/0x%X.dff'
 */
bool FUN_1000baf0(undefined4 param_1)

{
  int iVar1;
  int in_ECX;
  char local_108 [264];
  
  __snprintf(local_108,0x104,"%s/0x%X.dff",in_ECX + 9,param_1);
  iVar1 = game::FileExists(local_108);
  if (iVar1 != 0) {
    return true;
  }
  __snprintf(local_108,0x104,"%s/0x%X.dff",in_ECX + 0x10e,param_1);
  iVar1 = game::FileExists(local_108);
  return iVar1 != 0;
}

/* ---- 1000bb80 FUN_1000bb80  size=129  callers=2  [todo] ----
 * strings: '%s/0x%X.txd'; '%s/0x%X.txd'
 */
bool FUN_1000bb80(undefined4 param_1)

{
  int iVar1;
  int in_ECX;
  char local_108 [264];
  
  __snprintf(local_108,0x104,"%s/0x%X.txd",in_ECX + 9,param_1);
  iVar1 = game::FileExists(local_108);
  if (iVar1 != 0) {
    return true;
  }
  __snprintf(local_108,0x104,"%s/0x%X.txd",in_ECX + 0x10e,param_1);
  iVar1 = game::FileExists(local_108);
  return iVar1 != 0;
}

/* ---- 1000bc10 FUN_1000bc10  size=109  callers=1  [todo] ----
 */
void FUN_1000bc10(int *param_1,void *param_2,size_t param_3)

{
  undefined4 uVar1;
  int in_ECX;
  int iVar2;
  
  if (param_1 == (int *)0x0) {
    param_1 = (int *)(in_ECX + 0x222);
  }
  if (*param_1 != 0) {
    uVar1 = FUN_100626b0(*(undefined4 *)((int)param_1 + 0xd),param_2,param_3);
    *(undefined4 *)((int)param_1 + 0xd) = uVar1;
    crt::fwrite(param_2,1,param_3,(FILE *)*param_1);
    iVar2 = *(int *)((int)param_1 + 5) + param_3;
    *(int *)((int)param_1 + 5) = iVar2;
    if (g_pDownloadWindow != 0) {
      CDownloadWindow::UpdateEntry
                ((char)param_1[1],*(undefined4 *)((int)param_1 + 0x11),1,iVar2,0,0xffffffff,0);
    }
  }
  return;
}

/* ---- 1000bcd0 FUN_1000bcd0  size=175  callers=1  [todo] ----
 */
undefined4 FUN_1000bcd0(void)

{
  uintptr_t uVar1;
  int in_ECX;
  int iVar2;
  int iVar3;
  int *_ArgList;
  int *piVar4;
  undefined4 *puVar5;
  
  iVar3 = 0;
  _ArgList = (int *)(in_ECX + 0x1345);
  do {
    if (*(char *)((int)_ArgList + 6) == '\0') {
      uVar1 = __beginthread((_StartAddress *)&DAT_1000bcc0,0,_ArgList);
      _ArgList[2] = uVar1;
      if (uVar1 == 0xffffffff) {
        iVar3 = in_ECX + iVar3 * 0x230;
        *(undefined1 *)(iVar3 + 0x134b) = 0;
        *(undefined1 *)(iVar3 + 0x1452) = 1;
        *(undefined4 *)(iVar3 + 0x1453) = 0xffffffff;
        return 0;
      }
      *(undefined4 *)((int)_ArgList + 0x10e) = 0xffffffff;
      *_ArgList = iVar3 + 1;
      *(undefined1 *)((int)_ArgList + 6) = 1;
      *(undefined1 *)((int)_ArgList + 7) = 0;
      *(undefined1 *)(_ArgList + 1) = 0;
      *(undefined1 *)((int)_ArgList + 0x10d) = 0;
      piVar4 = _ArgList + 3;
      for (iVar2 = 0x40; iVar2 != 0; iVar2 = iVar2 + -1) {
        *piVar4 = 0;
        piVar4 = piVar4 + 1;
      }
      *(undefined1 *)piVar4 = 0;
      puVar5 = (undefined4 *)((int)_ArgList + 0x112);
      for (iVar2 = 0x47; iVar2 != 0; iVar2 = iVar2 + -1) {
        *puVar5 = 0;
        puVar5 = puVar5 + 1;
      }
      *(undefined2 *)puVar5 = 0;
    }
    iVar3 = iVar3 + 1;
    _ArgList = _ArgList + 0x8c;
  } while (iVar3 < 6);
  *(undefined1 *)(in_ECX + 0x1344) = 1;
  return 1;
}

/* ---- 1000bd80 FUN_1000bd80  size=32  callers=1  [todo] ----
 */
void FUN_1000bd80(void)

{
  undefined1 *puVar1;
  int in_ECX;
  int iVar2;
  
  puVar1 = (undefined1 *)(in_ECX + 0x134c);
  iVar2 = 6;
  do {
    *puVar1 = 1;
    puVar1 = puVar1 + 0x230;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  *(undefined1 *)(in_ECX + 0x1344) = 0;
  return;
}

/* ---- 1000bdb0 FUN_1000bdb0  size=73  callers=1  [todo] ----
 */
undefined4 FUN_1000bdb0(void)

{
  char *pcVar1;
  int in_ECX;
  int iVar2;
  
  if (*(char *)(in_ECX + 0x1344) == '\0') {
    return 0;
  }
  iVar2 = 0;
  pcVar1 = (char *)(in_ECX + 0x1349);
  while (((pcVar1[2] == '\0' || (*pcVar1 != '\0')) || (pcVar1[1] != '\0'))) {
    iVar2 = iVar2 + 1;
    pcVar1 = pcVar1 + 0x230;
    if (5 < iVar2) {
      return 0;
    }
  }
  *(undefined1 *)(iVar2 * 0x230 + 0x134a + in_ECX) = 1;
  return 1;
}

/* ---- 1000be00 FUN_1000be00  size=67  callers=1  [todo] ----
 */
void FUN_1000be00(void)

{
  char *pcVar1;
  int in_ECX;
  int iVar2;
  
  if (*(char *)(in_ECX + 0x1344) != '\0') {
    iVar2 = 0;
    pcVar1 = (char *)(in_ECX + 0x1349);
    while (((pcVar1[2] == '\0' || (*pcVar1 != '\0')) || (pcVar1[1] == '\0'))) {
      iVar2 = iVar2 + 1;
      pcVar1 = pcVar1 + 0x230;
      if (5 < iVar2) {
        return;
      }
    }
    *(undefined1 *)(iVar2 * 0x230 + 0x134a + in_ECX) = 0;
  }
  return;
}

/* ---- 1000be50 FUN_1000be50  size=193  callers=2  [todo] ----
 */
int FUN_1000be50(void)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = 0;
  if (((*(char *)(in_ECX + 0x134b) != '\0') && (*(char *)(in_ECX + 0x1349) == '\0')) &&
     (*(char *)(in_ECX + 0x134a) == '\0')) {
    iVar1 = 1;
  }
  if (((*(char *)(in_ECX + 0x157b) != '\0') && (*(char *)(in_ECX + 0x1579) == '\0')) &&
     (*(char *)(in_ECX + 0x157a) == '\0')) {
    iVar1 = iVar1 + 1;
  }
  if (((*(char *)(in_ECX + 0x17ab) != '\0') && (*(char *)(in_ECX + 0x17a9) == '\0')) &&
     (*(char *)(in_ECX + 0x17aa) == '\0')) {
    iVar1 = iVar1 + 1;
  }
  if (((*(char *)(in_ECX + 0x19db) != '\0') && (*(char *)(in_ECX + 0x19d9) == '\0')) &&
     (*(char *)(in_ECX + 0x19da) == '\0')) {
    iVar1 = iVar1 + 1;
  }
  if (((*(char *)(in_ECX + 0x1c0b) != '\0') && (*(char *)(in_ECX + 0x1c09) == '\0')) &&
     (*(char *)(in_ECX + 0x1c0a) == '\0')) {
    iVar1 = iVar1 + 1;
  }
  if (((*(char *)(in_ECX + 0x1e3b) != '\0') && (*(char *)(in_ECX + 0x1e39) == '\0')) &&
     (*(char *)(in_ECX + 0x1e3a) == '\0')) {
    iVar1 = iVar1 + 1;
  }
  return iVar1;
}

/* ---- 1000c040 FUN_1000c040  size=222  callers=1  [todo] ----
 * strings: 'logurls'; '[url 0x%X]: %s'; '[error] AddURLRequest: No free slots!'
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1000c040(undefined4 *param_1,char *param_2)

{
  int iVar1;
  int in_ECX;
  char *pcVar2;
  int iVar3;
  undefined4 *puVar4;
  
  if ((g_pChat != 0) && (g_pConfig != 0)) {
    iVar1 = CConfig::GetIntValue("logurls");
    if (iVar1 != 0) {
      CChat::AddDebugMessage(g_pChat,"[url 0x%X]: %s",*(undefined4 *)((int)param_1 + 0x11),param_2);
    }
  }
  _DAT_10118a04 = in_ECX;
  if (*(char *)(in_ECX + 0x1344) == '\0') {
    FUN_1000bcd0();
  }
  iVar1 = 0;
  pcVar2 = (char *)(in_ECX + 0x1349);
  while ((pcVar2[2] == '\0' || (*pcVar2 != '\0'))) {
    iVar1 = iVar1 + 1;
    pcVar2 = pcVar2 + 0x230;
    if (5 < iVar1) {
      if (g_pChat != 0) {
        CChat::AddInfoMessage(g_pChat,"[error] AddURLRequest: No free slots!");
      }
      return;
    }
  }
  iVar1 = iVar1 * 0x230 + in_ECX;
  puVar4 = (undefined4 *)(iVar1 + 0x1457);
  for (iVar3 = 0x47; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar4 = *param_1;
    param_1 = param_1 + 1;
    puVar4 = puVar4 + 1;
  }
  *(undefined2 *)puVar4 = *(undefined2 *)param_1;
  _strncpy((char *)(iVar1 + 0x1351),param_2,0x100);
  *(undefined1 *)(iVar1 + 0x1349) = 1;
  *(undefined1 *)(iVar1 + 0x134a) = 0;
  return;
}

/* ---- 1000c120 FUN_1000c120  size=214  callers=1  [todo] ----
 * strings: '[warning] Could not verify 0x%X.txd. Error(%d) Deleting..'; '[warning] Too many textures in 0x%X.txd. (%u) Deleting..'
 */
/* WARNING: Removing unreachable block (ram,0x1000c1a4) */

undefined4 FUN_1000c120(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined1 uVar6;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e0d28;
  local_c = ExceptionList;
  uVar3 = 0;
  uVar5 = 0;
  uVar4 = 0;
  uVar6 = 0;
  uVar2 = 0;
  local_4 = 0;
  ExceptionList = &local_c;
  iVar1 = FUN_100bcfc0(param_1);
  if (iVar1 == 0) {
    CChat::AddDebugMessage
              (g_pChat,"[warning] Could not verify 0x%X.txd. Error(%d) Deleting..",param_2,uVar2);
    FUN_1000b8d0(uVar2,uVar3,uVar4,uVar5,uVar6);
    ExceptionList = local_c;
    return 0;
  }
  FUN_1000b8d0(uVar2,uVar3,uVar4,uVar5,uVar6);
  ExceptionList = local_c;
  return 1;
}

/* ---- 1000c200 FUN_1000c200  size=67  callers=1  [todo] ----
 */
ulong FUN_1000c200(char *param_1)

{
  ulong uVar1;
  char local_c [12];
  
  if ((*param_1 == '0') && (param_1[1] == 'x')) {
    _strncpy(local_c,param_1 + 2,8);
    uVar1 = _strtoul(local_c,(char **)0x0,0x10);
    return uVar1;
  }
  return 0;
}

/* ---- 1000c250 FUN_1000c250  size=57  callers=1  [todo] ----
 * strings: '%s\\0x%X.dff'
 */
void FUN_1000c250(undefined4 param_1)

{
  int in_ECX;
  char local_108 [264];
  
  __snprintf(local_108,0x104,"%s\\0x%X.dff",in_ECX + 9,param_1);
  DeleteFileA(local_108);
  return;
}

/* ---- 1000c290 FUN_1000c290  size=57  callers=1  [todo] ----
 * strings: '%s\\0x%X.txd'
 */
void FUN_1000c290(undefined4 param_1)

{
  int in_ECX;
  char local_108 [264];
  
  __snprintf(local_108,0x104,"%s\\0x%X.txd",in_ECX + 9,param_1);
  DeleteFileA(local_108);
  return;
}

/* ---- 1000c2d0 FUN_1000c2d0  size=57  callers=1  [todo] ----
 * strings: '%s\\%s'
 */
void FUN_1000c2d0(undefined4 param_1)

{
  int in_ECX;
  char local_108 [264];
  
  __snprintf(local_108,0x104,"%s\\%s",in_ECX + 9,param_1);
  DeleteFileA(local_108);
  return;
}

/* ---- 1000c310 FUN_1000c310  size=281  callers=1  [todo] ----
 * strings: '%s\\0x%X.dff'; '%s\\0x%X.dff'; '%s\\0x%X.txd'; '%s\\0x%X.txd'
 */
bool FUN_1000c310(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int in_ECX;
  char local_22c [28];
  char local_210 [264];
  char local_108 [264];
  
  PrintStats(local_22c,"%X",param_4);
  PrintStats(local_108,"%s\\0x%X.dff",in_ECX + 9,param_3);
  iVar1 = game::FileExists(local_108);
  if (iVar1 == 0) {
    PrintStats(local_108,"%s\\0x%X.dff",in_ECX + 0x10e,param_3);
    iVar1 = game::FileExists(local_108);
    if (iVar1 == 0) {
      return false;
    }
  }
  PrintStats(local_210,"%s\\0x%X.txd",in_ECX + 9,param_4);
  iVar1 = game::FileExists(local_210);
  if (iVar1 == 0) {
    PrintStats(local_210,"%s\\0x%X.txd",in_ECX + 0x10e,param_4);
    iVar1 = game::FileExists(local_210);
    if (iVar1 == 0) {
      return false;
    }
  }
  iVar1 = game::LoadCustomPedModel(param_1,param_2,local_22c,local_108,local_210);
  return iVar1 != 0;
}

/* ---- 1000c430 FUN_1000c430  size=281  callers=1  [todo] ----
 * strings: '%s\\0x%X.dff'; '%s\\0x%X.dff'; '%s\\0x%X.txd'; '%s\\0x%X.txd'
 */
bool FUN_1000c430(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int in_ECX;
  char local_22c [28];
  char local_210 [264];
  char local_108 [264];
  
  PrintStats(local_22c,"%X",param_4);
  PrintStats(local_108,"%s\\0x%X.dff",in_ECX + 9,param_3);
  iVar1 = game::FileExists(local_108);
  if (iVar1 == 0) {
    PrintStats(local_108,"%s\\0x%X.dff",in_ECX + 0x10e,param_3);
    iVar1 = game::FileExists(local_108);
    if (iVar1 == 0) {
      return false;
    }
  }
  PrintStats(local_210,"%s\\0x%X.txd",in_ECX + 9,param_4);
  iVar1 = game::FileExists(local_210);
  if (iVar1 == 0) {
    PrintStats(local_210,"%s\\0x%X.txd",in_ECX + 0x10e,param_4);
    iVar1 = game::FileExists(local_210);
    if (iVar1 == 0) {
      return false;
    }
  }
  iVar1 = game::LoadCustomObjectModel(param_1,param_2,local_22c,local_108,local_210);
  return iVar1 != 0;
}

/* ---- 1000c630 FUN_1000c630  size=106  callers=2  [todo] ----
 */
undefined4 FUN_1000c630(uint param_1)

{
  void *pvVar1;
  uint uVar2;
  int *in_ECX;
  
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[1] = 0;
    return 1;
  }
  pvVar1 = crt::Realloc((void *)*in_ECX,param_1 * 4);
  if (pvVar1 == (void *)0x0) {
    return 0;
  }
  *in_ECX = (int)pvVar1;
  uVar2 = in_ECX[1];
  if (uVar2 < param_1) {
    do {
      *(undefined4 *)(*in_ECX + uVar2 * 4) = 0;
      uVar2 = uVar2 + 1;
    } while (uVar2 != param_1);
  }
  in_ECX[1] = param_1;
  return 1;
}

/* ---- 1000c6a0 FUN_1000c6a0  size=106  callers=2  [todo] ----
 */
undefined4 FUN_1000c6a0(uint param_1)

{
  void *pvVar1;
  uint uVar2;
  int *in_ECX;
  
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[1] = 0;
    return 1;
  }
  pvVar1 = crt::Realloc((void *)*in_ECX,param_1 * 4);
  if (pvVar1 == (void *)0x0) {
    return 0;
  }
  *in_ECX = (int)pvVar1;
  uVar2 = in_ECX[1];
  if (uVar2 < param_1) {
    do {
      *(undefined4 *)(*in_ECX + uVar2 * 4) = 0;
      uVar2 = uVar2 + 1;
    } while (uVar2 != param_1);
  }
  in_ECX[1] = param_1;
  return 1;
}

/* ---- 1000c710 FUN_1000c710  size=106  callers=2  [todo] ----
 */
undefined4 FUN_1000c710(uint param_1)

{
  void *pvVar1;
  uint uVar2;
  int *in_ECX;
  
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[1] = 0;
    return 1;
  }
  pvVar1 = crt::Realloc((void *)*in_ECX,param_1 * 4);
  if (pvVar1 == (void *)0x0) {
    return 0;
  }
  *in_ECX = (int)pvVar1;
  uVar2 = in_ECX[1];
  if (uVar2 < param_1) {
    do {
      *(undefined4 *)(*in_ECX + uVar2 * 4) = 0;
      uVar2 = uVar2 + 1;
    } while (uVar2 != param_1);
  }
  in_ECX[1] = param_1;
  return 1;
}

/* ---- 1000c780 FUN_1000c780  size=106  callers=2  [todo] ----
 */
undefined4 FUN_1000c780(uint param_1)

{
  void *pvVar1;
  uint uVar2;
  int *in_ECX;
  
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[1] = 0;
    return 1;
  }
  pvVar1 = crt::Realloc((void *)*in_ECX,param_1 * 4);
  if (pvVar1 == (void *)0x0) {
    return 0;
  }
  *in_ECX = (int)pvVar1;
  uVar2 = in_ECX[1];
  if (uVar2 < param_1) {
    do {
      *(undefined4 *)(*in_ECX + uVar2 * 4) = 0;
      uVar2 = uVar2 + 1;
    } while (uVar2 != param_1);
  }
  in_ECX[1] = param_1;
  return 1;
}

/* ---- 1000c7f0 FUN_1000c7f0  size=55  callers=1  [todo] ----
 */
void FUN_1000c7f0(void)

{
  int iVar1;
  undefined4 *in_ECX;
  int *piVar2;
  int iVar3;
  
  iVar1 = 0;
  iVar3 = -1;
  if (in_ECX[1] != 0) {
    piVar2 = (int *)*in_ECX;
    do {
      if (*piVar2 != 0) {
        iVar3 = iVar1;
      }
      iVar1 = iVar1 + 1;
      piVar2 = piVar2 + 1;
    } while (iVar1 != in_ECX[1]);
    if (iVar3 != -1) {
      FUN_1000c630(iVar3 + 1);
      return;
    }
  }
  FUN_1000c630(0);
  return;
}

/* ---- 1000c830 FUN_1000c830  size=62  callers=1  [todo] ----
 */
uint FUN_1000c830(int param_1)

{
  uint uVar1;
  uint in_EAX;
  int *in_ECX;
  uint uVar2;
  bool bVar3;
  
  uVar1 = in_ECX[1];
  uVar2 = 0;
  if (uVar1 != 0) {
    bVar3 = uVar1 != 0;
    do {
      if ((((bVar3) && (in_EAX = *(uint *)(*in_ECX + uVar2 * 4), in_EAX != 0)) &&
          (*(int *)(in_EAX + 0x46) == param_1)) && (*(char *)(in_EAX + 4) != '\0')) {
        return CONCAT31((int3)(in_EAX >> 8),1);
      }
      uVar2 = uVar2 + 1;
      bVar3 = uVar2 < uVar1;
    } while (uVar2 != uVar1);
  }
  return in_EAX & 0xffffff00;
}

/* ---- 1000c870 FUN_1000c870  size=62  callers=1  [todo] ----
 */
uint FUN_1000c870(int param_1)

{
  uint uVar1;
  uint in_EAX;
  int *in_ECX;
  uint uVar2;
  bool bVar3;
  
  uVar1 = in_ECX[1];
  uVar2 = 0;
  if (uVar1 != 0) {
    bVar3 = uVar1 != 0;
    do {
      if ((((bVar3) && (in_EAX = *(uint *)(*in_ECX + uVar2 * 4), in_EAX != 0)) &&
          (*(int *)(in_EAX + 0x4a) == param_1)) && (*(char *)(in_EAX + 5) != '\0')) {
        return CONCAT31((int3)(in_EAX >> 8),1);
      }
      uVar2 = uVar2 + 1;
      bVar3 = uVar2 < uVar1;
    } while (uVar2 != uVar1);
  }
  return in_EAX & 0xffffff00;
}

/* ---- 1000c8b0 FUN_1000c8b0  size=128  callers=2  [todo] ----
 */
void FUN_1000c8b0(undefined4 *param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *in_ECX;
  
  if (param_1 == (undefined4 *)0x0) {
    param_1 = (undefined4 *)((int)in_ECX + 0x222);
  }
  if ((FILE *)*param_1 != (FILE *)0x0) {
    crt::fclose((FILE *)*param_1);
    *param_1 = 0;
    DeleteFileA((LPCSTR)((int)param_1 + 0x19));
  }
  if ((*(uint *)((int)param_1 + 0x15) < (uint)in_ECX[1]) &&
     (iVar1 = *(int *)(*in_ECX + *(uint *)((int)param_1 + 0x15) * 4), iVar1 != 0)) {
    *(undefined1 *)(iVar1 + 6) = 1;
  }
  if (g_pDownloadWindow != 0) {
    CDownloadWindow::UpdateEntry
              (*(undefined1 *)(param_1 + 1),*(undefined4 *)((int)param_1 + 0x11),3,
               *(undefined4 *)((int)param_1 + 5),0,param_2,param_3);
  }
  *(undefined4 *)((int)in_ECX + 0x213) = 2;
  return;
}

/* ---- 1000c930 FUN_1000c930  size=73  callers=1  [todo] ----
 */
uint FUN_1000c930(char param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  int *in_ECX;
  int iVar3;
  bool bVar4;
  
  uVar1 = in_ECX[1];
  uVar2 = 0;
  if (uVar1 != 0) {
    bVar4 = uVar1 != 0;
    do {
      if ((bVar4) && (iVar3 = *(int *)(*in_ECX + uVar2 * 4), iVar3 != 0)) {
        if (param_1 == '\x01') {
          iVar3 = *(int *)(iVar3 + 0x46);
        }
        else {
          if (param_1 != '\x02') goto LAB_1000c96a;
          iVar3 = *(int *)(iVar3 + 0x4a);
        }
        if (iVar3 == param_2) {
          return uVar2;
        }
      }
LAB_1000c96a:
      uVar2 = uVar2 + 1;
      bVar4 = uVar2 < uVar1;
    } while (uVar2 != uVar1);
  }
  return 0xffffffff;
}

/* ---- 1000c980 FUN_1000c980  size=172  callers=2  [todo] ----
 * strings: '%s/%05d_%X.temp'
 */
undefined4 FUN_1000c980(undefined4 param_1,int param_2,undefined4 *param_3)

{
  uint uVar1;
  undefined4 uVar2;
  int *in_ECX;
  int iVar3;
  char cVar4;
  undefined4 *puVar5;
  
  uVar1 = FUN_1000c930(param_1,param_2);
  if ((int)uVar1 < 0) {
    return 0;
  }
  if (uVar1 < (uint)in_ECX[1]) {
    param_2 = *(int *)(*in_ECX + uVar1 * 4);
  }
  else {
    param_2 = 0;
  }
  puVar5 = param_3;
  for (iVar3 = 0x47; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar5 = 0;
    puVar5 = puVar5 + 1;
  }
  *(undefined2 *)puVar5 = 0;
  cVar4 = (char)param_1;
  *(uint *)((int)param_3 + 0x15) = uVar1;
  *(char *)(param_3 + 1) = cVar4;
  *(undefined4 *)((int)param_3 + 5) = 0;
  *(undefined4 *)((int)param_3 + 0xd) = 0;
  if (cVar4 == '\x01') {
    *(undefined4 *)((int)param_3 + 0x11) = *(undefined4 *)(param_2 + 0x46);
    uVar2 = *(undefined4 *)(param_2 + 0x4e);
  }
  else {
    if (cVar4 != '\x02') goto LAB_1000ca05;
    *(undefined4 *)((int)param_3 + 0x11) = *(undefined4 *)(param_2 + 0x4a);
    uVar2 = *(undefined4 *)(param_2 + 0x52);
  }
  *(undefined4 *)((int)param_3 + 9) = uVar2;
LAB_1000ca05:
  __snprintf((char *)((int)param_3 + 0x19),0x104,"%s/%05d_%X.temp",(int)in_ECX + 9,uVar1,
             *(undefined4 *)((int)param_3 + 0x11));
  return 1;
}

/* ---- 1000caa0 FUN_1000caa0  size=91  callers=1  [todo] ----
 */
undefined4 FUN_1000caa0(int param_1,int param_2)

{
  int iVar1;
  int *in_ECX;
  uint uVar2;
  
  if (*(char *)((int)in_ECX + 0x21f) == '\0') {
    return 0;
  }
  uVar2 = 0;
  if (0 < param_1) {
    do {
      if (((uVar2 < (uint)in_ECX[1]) && (iVar1 = *(int *)(*in_ECX + uVar2 * 4), iVar1 != 0)) &&
         (((*(int *)(iVar1 + 0x46) == param_2 && (*(char *)(iVar1 + 2) != '\0')) ||
          ((*(int *)(iVar1 + 0x4a) == param_2 && (*(char *)(iVar1 + 3) != '\0')))))) {
        return 1;
      }
      uVar2 = uVar2 + 1;
    } while ((int)uVar2 < param_1);
  }
  return 0;
}

/* ---- 1000cb00 CDownloader::Unk_1000CB00  size=143  callers=3  [todo] ----
 */
/* samp-re wrapper */

int CDownloader::Unk_1000CB00(void)

{
  char cVar1;
  int *in_ECX;
  int *extraout_ECX;
  int *extraout_ECX_00;
  int iVar2;
  char *pcVar3;
  uint uVar4;
  bool bVar5;
  
  if (*(char *)((int)in_ECX + 0x21f) != '\0') {
    uVar4 = 0;
    iVar2 = 0;
    if (in_ECX[1] != 0) {
      bVar5 = in_ECX[1] != 0;
      do {
        if (bVar5) {
          pcVar3 = *(char **)(*in_ECX + uVar4 * 4);
        }
        else {
          pcVar3 = (char *)0x0;
        }
        if (((pcVar3[7] == '\x01') ||
            ((pcVar3[7] == '\x02' &&
             ((*(int *)(pcVar3 + 8) == *(int *)((int)in_ECX + 0x217) || (*(int *)(pcVar3 + 8) == -1)
              ))))) && (pcVar3[6] == '\0')) {
          if (*pcVar3 == '\0') {
            pcVar3[2] = '\x01';
            cVar1 = FUN_1000caa0(uVar4,*(undefined4 *)(pcVar3 + 0x46));
            in_ECX = extraout_ECX;
            if (cVar1 == '\0') {
              iVar2 = iVar2 + 1;
            }
          }
          if (pcVar3[1] == '\0') {
            pcVar3[3] = '\x01';
            cVar1 = FUN_1000caa0(uVar4,*(undefined4 *)(pcVar3 + 0x4a));
            in_ECX = extraout_ECX_00;
            if (cVar1 == '\0') {
              iVar2 = iVar2 + 1;
            }
          }
        }
        uVar4 = uVar4 + 1;
        bVar5 = uVar4 < (uint)in_ECX[1];
      } while (uVar4 != in_ECX[1]);
    }
    return iVar2;
  }
  return -1;
}

/* ---- 1000cb90 FUN_1000cb90  size=72  callers=1  [todo] ----
 */
undefined4 FUN_1000cb90(int param_1)

{
  uint uVar1;
  int iVar2;
  int *in_ECX;
  uint uVar3;
  bool bVar4;
  
  if (*(char *)((int)in_ECX + 0x21f) == '\0') {
    return 1;
  }
  uVar1 = in_ECX[1];
  uVar3 = 0;
  if (0 < (int)uVar1) {
    bVar4 = uVar1 != 0;
    do {
      if (((bVar4) && (iVar2 = *(int *)(*in_ECX + uVar3 * 4), iVar2 != 0)) &&
         ((*(int *)(iVar2 + 0x46) == param_1 || (*(int *)(iVar2 + 0x4a) == param_1)))) {
        return 1;
      }
      uVar3 = uVar3 + 1;
      bVar4 = uVar3 < uVar1;
    } while ((int)uVar3 < (int)uVar1);
  }
  return 0;
}

/* ---- 1000cd40 FUN_1000cd40  size=482  callers=1  [todo] ----
 * strings: '%s/*.temp'; '%s/*.dff'; '%s/*.txd'
 */
void FUN_1000cd40(void)

{
  char cVar1;
  HANDLE pvVar2;
  BOOL BVar3;
  int iVar4;
  int *in_ECX;
  undefined4 unaff_EBP;
  uint uVar5;
  undefined4 unaff_ESI;
  char *pcVar6;
  undefined4 unaff_EDI;
  bool bVar7;
  _WIN32_FIND_DATAA local_458;
  char local_318 [264];
  char local_210 [264];
  char local_108 [244];
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  if (*(char *)((int)in_ECX + 0x21f) == '\0') {
    return;
  }
  uVar5 = 0;
  if (in_ECX[1] != 0) {
    bVar7 = in_ECX[1] != 0;
    do {
      if (bVar7) {
        pcVar6 = *(char **)(*in_ECX + uVar5 * 4);
      }
      else {
        pcVar6 = (char *)0x0;
      }
      if ((pcVar6[7] == '\x01') ||
         ((pcVar6[7] == '\x02' &&
          ((*(int *)(pcVar6 + 8) == *(int *)((int)in_ECX + 0x217) || (*(int *)(pcVar6 + 8) == -1))))
         )) {
        if (*pcVar6 == '\0') {
          uStack_10 = *(undefined4 *)(pcVar6 + 0x46);
          uStack_14 = 0x1000cd90;
          cVar1 = FUN_1000baf0();
          if (cVar1 != '\0') {
            *pcVar6 = '\x01';
          }
        }
        if (pcVar6[1] == '\0') {
          uStack_10 = *(undefined4 *)(pcVar6 + 0x4a);
          uStack_14 = 0x1000cda9;
          cVar1 = FUN_1000bb80();
          if (cVar1 != '\0') {
            pcVar6[1] = '\x01';
          }
        }
      }
      uVar5 = uVar5 + 1;
      bVar7 = uVar5 < (uint)in_ECX[1];
    } while (uVar5 != in_ECX[1]);
  }
  iVar4 = (int)in_ECX + 9;
  __snprintf(local_108,0x104,"%s/*.temp",iVar4,unaff_EDI,unaff_ESI,unaff_EBP);
  __snprintf(local_318,0x104,"%s/*.dff",iVar4);
  __snprintf(local_210,0x104,"%s/*.txd",iVar4);
  pvVar2 = FindFirstFileA(local_108,&local_458);
  if (pvVar2 != (HANDLE)0xffffffff) {
    do {
      if (((byte)local_458.dwFileAttributes & 0x10) == 0) {
        FUN_1000c2d0(local_458.cFileName);
      }
      BVar3 = FindNextFileA(pvVar2,&local_458);
    } while (BVar3 != 0);
    FindClose(pvVar2);
  }
  pvVar2 = FindFirstFileA(local_318,&local_458);
  if (pvVar2 != (HANDLE)0xffffffff) {
    do {
      if (((((byte)local_458.dwFileAttributes & 0x10) == 0) &&
          (iVar4 = FUN_1000c200(local_458.cFileName), iVar4 != 0)) &&
         (cVar1 = FUN_1000cb90(iVar4), cVar1 == '\0')) {
        FUN_1000c250(iVar4);
      }
      BVar3 = FindNextFileA(pvVar2,&local_458);
    } while (BVar3 != 0);
    FindClose(pvVar2);
  }
  pvVar2 = FindFirstFileA(local_210,&local_458);
  if (pvVar2 != (HANDLE)0xffffffff) {
    do {
      if (((((byte)local_458.dwFileAttributes & 0x10) == 0) &&
          (iVar4 = FUN_1000c200(local_458.cFileName), iVar4 != 0)) &&
         (cVar1 = FUN_1000cb90(iVar4), cVar1 == '\0')) {
        FUN_1000c290(iVar4);
      }
      BVar3 = FindNextFileA(pvVar2,&local_458);
    } while (BVar3 != 0);
    FindClose(pvVar2);
  }
  return;
}

/* ---- 1000cdd0 FUN_1000cdd0  size=54  callers=1  [todo] ----
 */
undefined1 FUN_1000cdd0(int param_1)

{
  uint uVar1;
  int *in_ECX;
  int iVar2;
  uint uVar3;
  bool bVar4;
  
  uVar1 = in_ECX[1];
  uVar3 = 0;
  if (uVar1 != 0) {
    bVar4 = uVar1 != 0;
    do {
      if (bVar4) {
        iVar2 = *(int *)(*in_ECX + uVar3 * 4);
      }
      else {
        iVar2 = 0;
      }
      if ((*(int *)(iVar2 + 0x10) == param_1) && (*(char *)(iVar2 + 7) == '\x01')) {
        return 1;
      }
      uVar3 = uVar3 + 1;
      bVar4 = uVar3 < uVar1;
    } while (uVar3 != uVar1);
  }
  return 0;
}

/* ---- 1000ce10 CDownloader::IsCustomModel  size=58  callers=6  [todo] ----
 */
/* samp-re wrapper */

uint CDownloader::IsCustomModel(int param_1)

{
  uint uVar1;
  uint in_EAX;
  int *in_ECX;
  uint uVar2;
  bool bVar3;
  
  uVar1 = in_ECX[1];
  uVar2 = 0;
  if (uVar1 != 0) {
    bVar3 = uVar1 != 0;
    do {
      if (bVar3) {
        in_EAX = *(uint *)(*in_ECX + uVar2 * 4);
      }
      else {
        in_EAX = 0;
      }
      if ((*(int *)(in_EAX + 0x10) == param_1) && (*(char *)(in_EAX + 7) == '\x02')) {
        return CONCAT31((int3)(in_EAX >> 8),1);
      }
      uVar2 = uVar2 + 1;
      bVar3 = uVar2 < uVar1;
    } while (uVar2 != uVar1);
  }
  return in_EAX & 0xffffff00;
}

/* ---- 1000ce50 CDownloader::Unk_1000CE50  size=53  callers=4  [todo] ----
 */
/* samp-re wrapper */

uint CDownloader::Unk_1000CE50(int param_1)

{
  uint uVar1;
  uint uVar2;
  int *in_ECX;
  int iVar3;
  bool bVar4;
  
  uVar1 = in_ECX[1];
  uVar2 = 0;
  if (uVar1 != 0) {
    bVar4 = uVar1 != 0;
    do {
      if (bVar4) {
        iVar3 = *(int *)(*in_ECX + uVar2 * 4);
      }
      else {
        iVar3 = 0;
      }
      if (*(int *)(iVar3 + 0x10) == param_1) {
        return CONCAT31((int3)(uVar2 >> 8),*(undefined1 *)(iVar3 + 0x58));
      }
      uVar2 = uVar2 + 1;
      bVar4 = uVar2 < uVar1;
    } while (uVar2 != uVar1);
  }
  return uVar2 & 0xffffff00;
}

/* ---- 1000ce90 FUN_1000ce90  size=3  callers=2  [todo] ----
 */
void FUN_1000ce90(void)

{
  return;
}

/* ---- 1000cf40 FUN_1000cf40  size=59  callers=1  [todo] ----
 */
undefined4 FUN_1000cf40(int param_1)

{
  uint uVar1;
  int iVar2;
  int *in_ECX;
  uint uVar3;
  bool bVar4;
  
  uVar1 = in_ECX[1];
  uVar3 = 0;
  if (uVar1 != 0) {
    bVar4 = uVar1 != 0;
    do {
      if ((((bVar4) && (iVar2 = *(int *)(*in_ECX + uVar3 * 4), iVar2 != 0)) &&
          (*(int *)(iVar2 + 0x10) == param_1)) && (*(char *)(iVar2 + 7) == '\x02')) {
        return *(undefined4 *)(iVar2 + 0x4a);
      }
      uVar3 = uVar3 + 1;
      bVar4 = uVar3 < uVar1;
    } while (uVar3 != uVar1);
  }
  return 0;
}

/* ---- 1000cf80 FUN_1000cf80  size=94  callers=1  [todo] ----
 */
undefined4 FUN_1000cf80(int param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int *in_ECX;
  int iVar4;
  bool bVar5;
  
  uVar1 = in_ECX[1];
  uVar2 = 0;
  if (uVar1 != 0) {
    bVar5 = uVar1 != 0;
    do {
      if (bVar5) {
        iVar4 = *(int *)(*in_ECX + uVar2 * 4);
      }
      else {
        iVar4 = 0;
      }
      if ((*(int *)(iVar4 + 0x10) == param_1) && (*(char *)(iVar4 + 7) == '\x01')) {
        iVar3 = FUN_1000c310(*(undefined4 *)(iVar4 + 0xc),*(undefined4 *)(iVar4 + 0x10),
                             *(undefined4 *)(iVar4 + 0x46),*(undefined4 *)(iVar4 + 0x4a));
        if (iVar3 == 0) {
          return 0;
        }
        *(undefined1 *)(iVar4 + 0x59) = 0;
        *(undefined1 *)(iVar4 + 0x58) = 1;
        return 1;
      }
      uVar2 = uVar2 + 1;
      bVar5 = uVar2 < uVar1;
    } while (uVar2 != uVar1);
  }
  return 0;
}

/* ---- 1000cfe0 CDownloader::Unk_1000CFE0  size=105  callers=4  [todo] ----
 */
/* samp-re wrapper */

undefined4 CDownloader::Unk_1000CFE0(int param_1)

{
  uint uVar1;
  char *pcVar2;
  uint uVar3;
  int iVar4;
  int *in_ECX;
  bool bVar5;
  
  uVar1 = in_ECX[1];
  uVar3 = 0;
  if (uVar1 != 0) {
    bVar5 = uVar1 != 0;
    do {
      if ((((bVar5) && (pcVar2 = *(char **)(*in_ECX + uVar3 * 4), pcVar2 != (char *)0x0)) &&
          (*(int *)(pcVar2 + 0x10) == param_1)) && (pcVar2[7] == '\x02')) {
        if (*pcVar2 == '\0') {
          return 0;
        }
        if (pcVar2[1] == '\0') {
          return 0;
        }
        iVar4 = FUN_1000c430(*(undefined4 *)(pcVar2 + 0xc),*(undefined4 *)(pcVar2 + 0x10),
                             *(undefined4 *)(pcVar2 + 0x46),*(undefined4 *)(pcVar2 + 0x4a));
        if (iVar4 == 0) {
          return 0;
        }
        pcVar2[0x59] = '\0';
        pcVar2[0x58] = '\x01';
        return 1;
      }
      uVar3 = uVar3 + 1;
      bVar5 = uVar3 < uVar1;
    } while (uVar3 != uVar1);
  }
  return 0;
}

/* ---- 1000d050 CDownloader::Unk_1000D050  size=59  callers=1  [todo] ----
 */
/* samp-re wrapper */

uint CDownloader::Unk_1000D050(int param_1)

{
  uint uVar1;
  uint in_EAX;
  int *in_ECX;
  uint uVar2;
  bool bVar3;
  
  uVar1 = in_ECX[1];
  uVar2 = 0;
  if (uVar1 != 0) {
    bVar3 = uVar1 != 0;
    do {
      if ((((bVar3) && (in_EAX = *(uint *)(*in_ECX + uVar2 * 4), in_EAX != 0)) &&
          (*(int *)(in_EAX + 0x10) == param_1)) && (*(char *)(in_EAX + 7) == '\x02')) {
        return CONCAT31((int3)(in_EAX >> 8),*(undefined1 *)(in_EAX + 0x56));
      }
      uVar2 = uVar2 + 1;
      bVar3 = uVar2 < uVar1;
    } while (uVar2 != uVar1);
  }
  return in_EAX & 0xffffff00;
}

/* ---- 1000d090 CDownloader::Unk_1000D090  size=59  callers=1  [todo] ----
 */
/* samp-re wrapper */

uint CDownloader::Unk_1000D090(int param_1)

{
  uint uVar1;
  uint in_EAX;
  int *in_ECX;
  uint uVar2;
  bool bVar3;
  
  uVar1 = in_ECX[1];
  uVar2 = 0;
  if (uVar1 != 0) {
    bVar3 = uVar1 != 0;
    do {
      if ((((bVar3) && (in_EAX = *(uint *)(*in_ECX + uVar2 * 4), in_EAX != 0)) &&
          (*(int *)(in_EAX + 0x10) == param_1)) && (*(char *)(in_EAX + 7) == '\x02')) {
        return CONCAT31((int3)(in_EAX >> 8),*(undefined1 *)(in_EAX + 0x57));
      }
      uVar2 = uVar2 + 1;
      bVar3 = uVar2 < uVar1;
    } while (uVar2 != uVar1);
  }
  return in_EAX & 0xffffff00;
}

/* ---- 1000d110 FUN_1000d110  size=33  callers=1  [todo] ----
 */
undefined4 FUN_1000d110(uint param_1)

{
  int *in_ECX;
  
  if ((uint)in_ECX[1] <= param_1) {
    return 0;
  }
  *(undefined4 *)(*in_ECX + param_1 * 4) = 0;
  FUN_1000c7f0();
  return 1;
}

/* ---- 1000d140 FUN_1000d140  size=49  callers=1  [todo] ----
 */
undefined1 FUN_1000d140(uint param_1,undefined4 param_2)

{
  char cVar1;
  int *in_ECX;
  
  if ((uint)in_ECX[1] <= param_1) {
    cVar1 = FUN_1000c630(param_1 + 1);
    if (cVar1 == '\0') {
      return 0;
    }
  }
  *(undefined4 *)(*in_ECX + param_1 * 4) = param_2;
  return 1;
}

/* ---- 1000d180 FUN_1000d180  size=56  callers=1  [todo] ----
 */
void FUN_1000d180(int param_1)

{
  int in_ECX;
  
  *(int *)(in_ECX + 0x21b) = param_1;
  if (*(int *)(in_ECX + 4) == param_1) {
    *(undefined1 *)(in_ECX + 0x21f) = 1;
    FUN_1000cd40();
    if (*(int *)(in_ECX + 0x213) == 0) {
      *(undefined4 *)(in_ECX + 0x213) = 2;
    }
  }
  return;
}

/* ---- 1000d1c0 FUN_1000d1c0  size=322  callers=1  [todo] ----
 */
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void FUN_1000d1c0(char param_1,uint param_2,undefined4 *param_3,uint param_4)

{
  int *piVar1;
  int iVar2;
  int in_ECX;
  uint uVar3;
  undefined4 *puVar4;
  undefined1 local_100c;
  undefined1 local_100b;
  undefined1 local_100a;
  undefined1 local_1009;
  undefined1 local_1008;
  undefined4 local_1004;
  undefined1 local_1000 [4092];
  undefined4 uStack_4;
  
  uStack_4 = 0x1000d1ca;
  local_100c = 0x5d;
  local_100b = 0;
  local_100a = 0;
  local_1009 = 1;
  local_1008 = 0;
  local_1004 = 0x1000;
  if (param_2 < 0x1001) {
    piVar1 = (int *)(in_ECX + 0x1340);
    if (*(int *)(in_ECX + 0x1340) + param_4 < 0x1001) {
      puVar4 = (undefined4 *)(*(int *)(in_ECX + 0x1340) + 0x340 + in_ECX);
      for (uVar3 = param_4 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
        *puVar4 = *param_3;
        param_3 = param_3 + 1;
        puVar4 = puVar4 + 1;
      }
      for (uVar3 = param_4 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
        *(undefined1 *)puVar4 = *(undefined1 *)param_3;
        param_3 = (undefined4 *)((int)param_3 + 1);
        puVar4 = (undefined4 *)((int)puVar4 + 1);
      }
      *piVar1 = *piVar1 + param_4;
      if (param_1 == '\x02') {
        iVar2 = FUN_100c4280(local_1000,&local_1004,in_ECX + 0x340,piVar1,&local_100c,5);
        if ((iVar2 != 0) && (iVar2 != 6)) {
          FUN_1000c8b0(0,0x1389,0);
          *piVar1 = 0;
          return;
        }
        FUN_1000bc10(0,local_1000,param_2);
        iVar2 = *piVar1;
        *piVar1 = 0;
        *(uint *)(in_ECX + 0x2065) = *(int *)(in_ECX + 0x2065) + param_2;
        *(int *)(in_ECX + 0x2069) = *(int *)(in_ECX + 0x2069) + iVar2;
        return;
      }
      if (param_1 != '\x01') {
        FUN_1000c8b0(0,0x138a,0);
      }
    }
  }
  return;
}

/* ---- 1000d310 FUN_1000d310  size=243  callers=1  [todo] ----
 * strings: "DownloadRedirect: Can't fill download info!"; "DownloadRedirect: Can't open temp file for writing!"
 */
void FUN_1000d310(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  int iVar2;
  int in_ECX;
  int local_120;
  undefined4 local_11c;
  undefined4 local_117;
  undefined4 local_10f;
  undefined1 local_107 [263];
  
  cVar1 = FUN_1000c980(param_1,param_2,&local_120);
  if (cVar1 == '\0') {
    if (g_pChat != 0) {
      CChat::AddInfoMessage(g_pChat,"DownloadRedirect: Can\'t fill download info!");
      return;
    }
  }
  else {
    *(undefined4 *)(in_ECX + 0x1340) = 0;
    local_120 = crt::fopen(local_107,&DAT_100e5d34);
    if (local_120 == 0) {
      if (g_pChat != 0) {
        CChat::AddInfoMessage(g_pChat,"DownloadRedirect: Can\'t open temp file for writing!");
        return;
      }
    }
    else {
      FUN_1000c040(&local_120,param_3);
      if (g_pDownloadWindow != 0) {
        CDownloadWindow::UpdateEntry(local_11c,local_10f,0,0,local_117,0xffffffff,0);
      }
      *(undefined4 *)(in_ECX + 0x213) = 1;
      iVar2 = FUN_1000be50();
      if (0 < iVar2) {
        *(undefined4 *)(in_ECX + 0x213) = 2;
      }
    }
  }
  return;
}

/* ---- 1000d410 FUN_1000d410  size=162  callers=1  [todo] ----
 * strings: "Can't fill download info for CRC: 0x%X"
 */
undefined4 FUN_1000d410(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  int iVar2;
  int in_ECX;
  
  cVar1 = FUN_1000c980(param_1,param_2,(int *)(in_ECX + 0x222));
  if (cVar1 == '\0') {
    if (g_pChat != 0) {
      CChat::AddInfoMessage(g_pChat,"Can\'t fill download info for CRC: 0x%X",param_2);
    }
  }
  else {
    *(undefined4 *)(in_ECX + 0x1340) = 0;
    iVar2 = crt::fopen(in_ECX + 0x23b,&DAT_100e5d34);
    *(int *)(in_ECX + 0x222) = iVar2;
    if (iVar2 != 0) {
      if (g_pDownloadWindow != 0) {
        CDownloadWindow::UpdateEntry
                  (*(undefined1 *)(in_ECX + 0x226),*(undefined4 *)(in_ECX + 0x233),0,0,
                   *(undefined4 *)(in_ECX + 0x22b),0xffffffff,0);
      }
      *(undefined4 *)(in_ECX + 0x213) = 1;
      return 1;
    }
  }
  return 0;
}

/* ---- 1000d4c0 FUN_1000d4c0  size=286  callers=1  [todo] ----
 */
undefined4 FUN_1000d4c0(undefined4 param_1,char param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int in_ECX;
  int *piVar2;
  undefined *puVar3;
  undefined4 local_124;
  undefined1 local_120 [276];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0d4b;
  local_c = ExceptionList;
  if (g_pNetGame == 0) {
    return 0;
  }
  ExceptionList = &local_c;
  if (*(int *)(g_pDownloadWindow + 0x30) == 0) {
    ExceptionList = &local_c;
    uVar1 = CDownloader::Unk_1000CB00();
    CDownloadWindow::Show(uVar1);
  }
  BitStream::BitStream();
  local_124 = param_3;
  local_4 = 0;
  BitStream::WriteBits(&local_124,0x20,1);
  if (param_2 == '\x01') {
    piVar2 = *(int **)(g_pNetGame + 0x2c);
    puVar3 = &DAT_100e5d90;
  }
  else {
    if (param_2 != '\x02') goto LAB_1000d59c;
    piVar2 = *(int **)(g_pNetGame + 0x2c);
    puVar3 = &DAT_100e5d8c;
  }
  (**(code **)(*piVar2 + 100))(puVar3,local_120,1,9,0,0);
LAB_1000d59c:
  *(undefined4 *)(in_ECX + 0x213) = 1;
  FUN_1000bdb0();
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return 1;
}

/* ---- 1000d5e0 CDownloader::Process  size=445  callers=1  [todo] ----
 */
/* samp-re wrapper */

void CDownloader::Process(void)

{
  char *pcVar1;
  char cVar2;
  int iVar3;
  int *in_ECX;
  uint uVar4;
  bool bVar5;
  undefined1 local_120 [276];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0d6b;
  local_c = ExceptionList;
  if ((((*(int *)((int)in_ECX + 0x213) == 2) && ((char)in_ECX[0x88] == '\0')) &&
      (*(char *)((int)in_ECX + 0x21f) != '\0')) &&
     ((ExceptionList = &local_c, (char)in_ECX[0x4d1] == '\0' ||
      (ExceptionList = &local_c, iVar3 = FUN_1000be50(), iVar3 != 0)))) {
    uVar4 = 0;
    if (in_ECX[1] != 0) {
      bVar5 = in_ECX[1] != 0;
      do {
        if ((((bVar5) && (pcVar1 = *(char **)(*in_ECX + uVar4 * 4), pcVar1 != (char *)0x0)) &&
            (pcVar1[6] != '\x01')) &&
           ((pcVar1[7] == '\x01' ||
            ((pcVar1[7] == '\x02' &&
             ((*(int *)(pcVar1 + 8) == *(int *)((int)in_ECX + 0x217) || (*(int *)(pcVar1 + 8) == -1)
              ))))))) {
          if (*pcVar1 == '\0') {
            cVar2 = FUN_1000baf0(*(undefined4 *)(pcVar1 + 0x46));
            if (cVar2 == '\0') {
              cVar2 = FUN_1000c830(*(undefined4 *)(pcVar1 + 0x46));
              if (cVar2 == '\0') {
                FUN_1000d4c0(uVar4,1,*(undefined4 *)(pcVar1 + 0x46),*(undefined4 *)(pcVar1 + 0x4e));
                pcVar1[4] = '\x01';
                ExceptionList = local_c;
                return;
              }
            }
            else {
              *pcVar1 = '\x01';
            }
          }
          if (pcVar1[1] == '\0') {
            cVar2 = FUN_1000bb80(*(undefined4 *)(pcVar1 + 0x4a));
            if (cVar2 == '\0') {
              cVar2 = FUN_1000c870(*(undefined4 *)(pcVar1 + 0x4a));
              if (cVar2 == '\0') {
                FUN_1000d4c0(uVar4,2,*(undefined4 *)(pcVar1 + 0x4a),*(undefined4 *)(pcVar1 + 0x52));
                pcVar1[5] = '\x01';
                ExceptionList = local_c;
                return;
              }
            }
            else {
              pcVar1[1] = '\x01';
            }
          }
        }
        uVar4 = uVar4 + 1;
        bVar5 = uVar4 < (uint)in_ECX[1];
      } while (uVar4 != in_ECX[1]);
    }
    if ((*(char *)((int)in_ECX + 0x21f) != '\0') && (iVar3 = Unk_1000CB00(), iVar3 < 1)) {
      *(undefined1 *)(in_ECX + 0x88) = 1;
      BitStream::BitStream();
      local_4 = 0;
      BitStream::Write1();
      if (g_pNetGame != 0) {
        (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e5d94,local_120,1,9,0,0);
      }
      local_4 = 0xffffffff;
      BitStream::~BitStream();
    }
  }
  ExceptionList = local_c;
  return;
}

/* ---- 1000d7a0 FUN_1000d7a0  size=76  callers=1  [todo] ----
 */
undefined4 FUN_1000d7a0(undefined4 param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  
  puVar1 = SampCalloc(1,0x5e);
  if ((-1 < (int)param_2[3]) && ((int)param_2[3] < 0x4e21)) {
    puVar3 = puVar1;
    for (iVar2 = 0x17; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar3 = *param_2;
      param_2 = param_2 + 1;
      puVar3 = puVar3 + 1;
    }
    *(undefined2 *)puVar3 = *(undefined2 *)param_2;
    FUN_1000d140(param_1,puVar1);
    return param_1;
  }
  return 0xffffffff;
}

/* ---- 1000d7f0 FUN_1000d7f0  size=54  callers=1  [todo] ----
 */
uint FUN_1000d7f0(uint param_1)

{
  void *_Memory;
  int *in_ECX;
  
  if ((param_1 < (uint)in_ECX[1]) &&
     (_Memory = *(void **)(*in_ECX + param_1 * 4), _Memory != (void *)0x0)) {
    crt::free(_Memory);
    FUN_1000d110(param_1);
    return param_1;
  }
  return 0xffffffff;
}

/* ---- 1000d870 FUN_1000d870  size=499  callers=3  [todo] ----
 */
void FUN_1000d870(void)

{
  uint uVar1;
  void *pvVar2;
  int in_ECX;
  uint uVar3;
  
  if (*(void **)(in_ECX + 0x48) != (void *)0x0) {
    crt::free(*(void **)(in_ECX + 0x48));
    *(undefined4 *)(in_ECX + 0x48) = 0;
  }
  if (*(void **)(in_ECX + 0x44) != (void *)0x0) {
    crt::free(*(void **)(in_ECX + 0x44));
    *(undefined4 *)(in_ECX + 0x44) = 0;
  }
  if (*(void **)(in_ECX + 0x28) != (void *)0x0) {
    crt::free(*(void **)(in_ECX + 0x28));
    *(undefined4 *)(in_ECX + 0x28) = 0;
  }
  if (*(void **)(in_ECX + 0x24) != (void *)0x0) {
    crt::free(*(void **)(in_ECX + 0x24));
    *(undefined4 *)(in_ECX + 0x24) = 0;
  }
  if (*(void **)(in_ECX + 0x1c) != (void *)0x0) {
    crt::free(*(void **)(in_ECX + 0x1c));
    *(undefined4 *)(in_ECX + 0x1c) = 0;
  }
  if (*(void **)(in_ECX + 0x20) != (void *)0x0) {
    crt::free(*(void **)(in_ECX + 0x20));
    *(undefined4 *)(in_ECX + 0x20) = 0;
  }
  if (*(void **)(in_ECX + 0x79) != (void *)0x0) {
    crt::free(*(void **)(in_ECX + 0x79));
    *(undefined4 *)(in_ECX + 0x79) = 0;
  }
  if (*(void **)(in_ECX + 0x7d) != (void *)0x0) {
    crt::free(*(void **)(in_ECX + 0x7d));
    *(undefined4 *)(in_ECX + 0x7d) = 0;
  }
  if (*(void **)(in_ECX + 0x81) != (void *)0x0) {
    crt::free(*(void **)(in_ECX + 0x81));
    *(undefined4 *)(in_ECX + 0x81) = 0;
  }
  if (*(void **)(in_ECX + 0x85) != (void *)0x0) {
    crt::free(*(void **)(in_ECX + 0x85));
    *(undefined4 *)(in_ECX + 0x85) = 0;
  }
  if (*(void **)(in_ECX + 0x95) != (void *)0x0) {
    crt::free(*(void **)(in_ECX + 0x95));
    *(undefined4 *)(in_ECX + 0x95) = 0;
  }
  if (*(void **)(in_ECX + 0x99) != (void *)0x0) {
    crt::free(*(void **)(in_ECX + 0x99));
    *(undefined4 *)(in_ECX + 0x99) = 0;
  }
  if (*(void **)(in_ECX + 0x9d) != (void *)0x0) {
    crt::free(*(void **)(in_ECX + 0x9d));
    *(undefined4 *)(in_ECX + 0x9d) = 0;
  }
  uVar1 = *(uint *)(in_ECX + 0x5c);
  uVar3 = 0;
  if (uVar1 != 0) {
    do {
      if ((uVar3 < *(uint *)(in_ECX + 0x5c)) &&
         (pvVar2 = *(void **)(*(int *)(in_ECX + 0x58) + uVar3 * 4), pvVar2 != (void *)0x0)) {
        crt::free(pvVar2);
      }
      uVar3 = uVar3 + 1;
    } while (uVar3 != uVar1);
  }
  uVar1 = *(uint *)(in_ECX + 0x71);
  uVar3 = 0;
  if (uVar1 != 0) {
    do {
      if ((uVar3 < *(uint *)(in_ECX + 0x71)) &&
         (pvVar2 = *(void **)(*(int *)(in_ECX + 0x6d) + uVar3 * 4), pvVar2 != (void *)0x0)) {
        if (*(void **)((int)pvVar2 + 8) != (void *)0x0) {
          crt::free(*(void **)((int)pvVar2 + 8));
          *(undefined4 *)((int)pvVar2 + 8) = 0;
        }
        crt::free(pvVar2);
      }
      uVar3 = uVar3 + 1;
    } while (uVar3 != uVar1);
  }
  pvVar2 = *(void **)(in_ECX + 0x4c);
  if (pvVar2 != (void *)0x0) {
    if ((*(char *)((int)pvVar2 + 0x19) != '\0') && (*(void **)((int)pvVar2 + 0xc) != (void *)0x0)) {
      crt::free(*(void **)((int)pvVar2 + 0xc));
      *(undefined4 *)((int)pvVar2 + 0xc) = 0;
    }
    crt::Delete(pvVar2);
    *(undefined4 *)(in_ECX + 0x4c) = 0;
  }
  pvVar2 = *(void **)(in_ECX + 0x50);
  if (pvVar2 != (void *)0x0) {
    if ((*(char *)((int)pvVar2 + 0x19) != '\0') && (*(void **)((int)pvVar2 + 0xc) != (void *)0x0)) {
      crt::free(*(void **)((int)pvVar2 + 0xc));
      *(undefined4 *)((int)pvVar2 + 0xc) = 0;
    }
    crt::Delete(pvVar2);
    *(undefined4 *)(in_ECX + 0x50) = 0;
  }
  FUN_1000c710(0);
  FUN_1000c6a0(0);
  return;
}

/* ---- 1000dac0 FUN_1000dac0  size=30  callers=0  [todo] ----
 */
void FUN_1000dac0(byte param_1)

{
  void *in_ECX;
  
  FUN_1000d870();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 1000dae0 FUN_1000dae0  size=95  callers=1  [todo] ----
 */
void FUN_1000dae0(void)

{
  undefined4 *in_ECX;
  int iVar1;
  undefined4 *puVar2;
  
  *in_ECX = 0;
  in_ECX[1] = 0;
  *(undefined1 *)(in_ECX + 2) = 0;
  puVar2 = (undefined4 *)((int)in_ECX + 9);
  for (iVar1 = 0x41; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined1 *)puVar2 = 0;
  *(undefined4 *)((int)in_ECX + 0x213) = 0;
  *(undefined1 *)((int)in_ECX + 0x21f) = 0;
  *(undefined1 *)((int)in_ECX + 0x221) = 0;
  *(undefined1 *)(in_ECX + 0x88) = 0;
  *(undefined4 *)((int)in_ECX + 0x21b) = 0;
  *(undefined4 *)((int)in_ECX + 0x217) = 0;
  FUN_1000b970();
  *(undefined4 *)((int)in_ECX + 0x2065) = 0;
  *(undefined4 *)((int)in_ECX + 0x2069) = 0;
  *(undefined1 *)(in_ECX + 0x4d1) = 0;
  return;
}

/* ---- 1000db40 FUN_1000db40  size=390  callers=2  [todo] ----
 */
void FUN_1000db40(void)

{
  void *pvVar1;
  int iVar2;
  int in_ECX;
  uint uVar3;
  
  pvVar1 = *(void **)(in_ECX + 0x40);
  if (pvVar1 != (void *)0x0) {
    if ((*(char *)((int)pvVar1 + 0x19) != '\0') && (*(void **)((int)pvVar1 + 0xc) != (void *)0x0)) {
      crt::free(*(void **)((int)pvVar1 + 0xc));
      *(undefined4 *)((int)pvVar1 + 0xc) = 0;
    }
    crt::Delete(pvVar1);
    *(undefined4 *)(in_ECX + 0x40) = 0;
  }
  pvVar1 = *(void **)(in_ECX + 0x3c);
  if (pvVar1 != (void *)0x0) {
    if ((*(char *)((int)pvVar1 + 0x19) != '\0') && (*(void **)((int)pvVar1 + 0xc) != (void *)0x0)) {
      crt::free(*(void **)((int)pvVar1 + 0xc));
      *(undefined4 *)((int)pvVar1 + 0xc) = 0;
    }
    crt::Delete(pvVar1);
    *(undefined4 *)(in_ECX + 0x3c) = 0;
  }
  pvVar1 = *(void **)(in_ECX + 0x38);
  if (pvVar1 != (void *)0x0) {
    if ((*(char *)((int)pvVar1 + 0x19) != '\0') && (*(void **)((int)pvVar1 + 0xc) != (void *)0x0)) {
      crt::free(*(void **)((int)pvVar1 + 0xc));
      *(undefined4 *)((int)pvVar1 + 0xc) = 0;
    }
    crt::Delete(pvVar1);
    *(undefined4 *)(in_ECX + 0x38) = 0;
  }
  pvVar1 = *(void **)(in_ECX + 0x34);
  if (pvVar1 != (void *)0x0) {
    if ((*(char *)((int)pvVar1 + 0x19) != '\0') && (*(void **)((int)pvVar1 + 0xc) != (void *)0x0)) {
      crt::free(*(void **)((int)pvVar1 + 0xc));
      *(undefined4 *)((int)pvVar1 + 0xc) = 0;
    }
    crt::Delete(pvVar1);
    *(undefined4 *)(in_ECX + 0x34) = 0;
  }
  pvVar1 = *(void **)(in_ECX + 0x30);
  if (pvVar1 != (void *)0x0) {
    if ((*(char *)((int)pvVar1 + 0x19) != '\0') && (*(void **)((int)pvVar1 + 0xc) != (void *)0x0)) {
      crt::free(*(void **)((int)pvVar1 + 0xc));
      *(undefined4 *)((int)pvVar1 + 0xc) = 0;
    }
    crt::Delete(pvVar1);
    *(undefined4 *)(in_ECX + 0x30) = 0;
  }
  pvVar1 = *(void **)(in_ECX + 0x2c);
  if (pvVar1 != (void *)0x0) {
    if ((*(char *)((int)pvVar1 + 0x19) != '\0') && (*(void **)((int)pvVar1 + 0xc) != (void *)0x0)) {
      crt::free(*(void **)((int)pvVar1 + 0xc));
      *(undefined4 *)((int)pvVar1 + 0xc) = 0;
    }
    crt::Delete(pvVar1);
    *(undefined4 *)(in_ECX + 0x2c) = 0;
  }
  if (*(void **)(in_ECX + 0x48) != (void *)0x0) {
    crt::Delete(*(void **)(in_ECX + 0x48));
    *(undefined4 *)(in_ECX + 0x48) = 0;
  }
  iVar2 = *(int *)(in_ECX + 0x28);
  uVar3 = 0;
  if (0 < iVar2) {
    do {
      if ((uVar3 < *(uint *)(in_ECX + 0x28)) &&
         (pvVar1 = *(void **)(*(int *)(in_ECX + 0x24) + uVar3 * 4), pvVar1 != (void *)0x0)) {
        FUN_1000d870();
        crt::Delete(pvVar1);
      }
      uVar3 = uVar3 + 1;
    } while ((int)uVar3 < iVar2);
  }
  FUN_1000c780(0);
  FUN_1000c780(0);
  if ((*(char *)(in_ECX + 0x15) != '\0') && (*(void **)(in_ECX + 8) != (void *)0x0)) {
    crt::free(*(void **)(in_ECX + 8));
    *(undefined4 *)(in_ECX + 8) = 0;
  }
  return;
}

/* ---- 1000dcd0 FUN_1000dcd0  size=330  callers=1  [todo] ----
 * strings: '[warning] Could not validate 0x%X.dff. Error(%d) Deleting..'; '[warning] Could not validate 0x%X.dff. Error(%d:0x%X) Deleting..'; '[warning] Could not validate 0x%X.dff. Error(%d:0x%X) Deleting..'
 */
undefined4 FUN_1000dcd0(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined1 uVar7;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e0d88;
  local_c = ExceptionList;
  uVar4 = 0;
  uVar6 = 0;
  uVar5 = 0;
  uVar7 = 0;
  uVar2 = 0;
  uVar3 = 0;
  local_4 = 0;
  ExceptionList = &local_c;
  iVar1 = FUN_100ba1a0(param_1);
  if (iVar1 == 0) {
    CChat::AddDebugMessage
              (g_pChat,"[warning] Could not validate 0x%X.dff. Error(%d) Deleting..",param_2,uVar2);
    FUN_1000db40();
    ExceptionList = local_c;
    return 0;
  }
  iVar1 = FUN_100ba870(uVar2,uVar3,uVar4,uVar5,uVar6,uVar7);
  if ((iVar1 != 0) && (iVar1 = FUN_100bac40(), iVar1 != 0)) {
    FUN_1000db40();
    ExceptionList = local_c;
    return 1;
  }
  CChat::AddDebugMessage
            (g_pChat,"[warning] Could not validate 0x%X.dff. Error(%d:0x%X) Deleting..",param_2,
             uVar2,uVar3);
  FUN_1000db40();
  ExceptionList = local_c;
  return 0;
}

/* ---- 1000de20 FUN_1000de20  size=656  callers=1  [todo] ----
 * strings: '[error] file 0x%X bad length got:%u expected:%u. Deleting..'; '[error] file 0x%X bad checksum (0x%X). Deleting..'; '%s/0x%X.dff'; '%s/0x%X.txd'
 */
void FUN_1000de20(undefined4 *param_1)

{
  int iVar1;
  char cVar2;
  int *in_ECX;
  undefined1 *puVar3;
  undefined4 uVar4;
  char *_Format;
  undefined4 uVar5;
  undefined4 uVar6;
  char local_108 [264];
  
  if (param_1 == (undefined4 *)0x0) {
    param_1 = (undefined4 *)((int)in_ECX + 0x222);
  }
  if (*(uint *)((int)param_1 + 0x15) < (uint)in_ECX[1]) {
    puVar3 = *(undefined1 **)(*in_ECX + *(uint *)((int)param_1 + 0x15) * 4);
  }
  else {
    puVar3 = (undefined1 *)0x0;
  }
  if ((FILE *)*param_1 != (FILE *)0x0) {
    crt::fclose((FILE *)*param_1);
    *param_1 = 0;
  }
  if (*(int *)((int)param_1 + 5) == *(int *)((int)param_1 + 9)) {
    iVar1 = *(int *)((int)param_1 + 0x11);
    if (*(int *)((int)param_1 + 0xd) == iVar1) {
      if (*(char *)(param_1 + 1) == '\x01') {
        cVar2 = FUN_1000dcd0((LPCSTR)((int)param_1 + 0x19),iVar1);
        if (cVar2 == '\0') {
          DeleteFileA((LPCSTR)((int)param_1 + 0x19));
          puVar3[6] = 1;
          if (g_pDownloadWindow != 0) {
            CDownloadWindow::UpdateEntry
                      (*(undefined1 *)(param_1 + 1),*(undefined4 *)((int)param_1 + 0x11),3,
                       *(undefined4 *)((int)param_1 + 5),0,0x66,0);
          }
          *(undefined4 *)((int)in_ECX + 0x213) = 2;
          return;
        }
LAB_1000dfe8:
        if (*(char *)(param_1 + 1) == '\x01') {
          uVar6 = *(undefined4 *)((int)param_1 + 0x11);
          _Format = "%s/0x%X.dff";
LAB_1000e017:
          __snprintf(local_108,0x104,_Format,(int)in_ECX + 9,uVar6);
        }
        else if (*(char *)(param_1 + 1) == '\x02') {
          uVar6 = *(undefined4 *)((int)param_1 + 0x11);
          _Format = "%s/0x%X.txd";
          goto LAB_1000e017;
        }
        MoveFileA((LPCSTR)((int)param_1 + 0x19),local_108);
        if (*(char *)(param_1 + 1) == '\x01') {
          *puVar3 = 1;
        }
        else if (*(char *)(param_1 + 1) == '\x02') {
          puVar3[1] = 1;
        }
        if (g_pDownloadWindow == 0) goto LAB_1000dfcd;
        uVar6 = *(undefined4 *)((int)param_1 + 5);
        uVar5 = 0xffffffff;
        uVar4 = 4;
      }
      else {
        if (*(char *)(param_1 + 1) != '\x02') {
          DeleteFileA((LPCSTR)((int)param_1 + 0x19));
          puVar3[6] = 1;
          if (g_pDownloadWindow != 0) {
            CDownloadWindow::UpdateEntry
                      (*(undefined1 *)(param_1 + 1),*(undefined4 *)((int)param_1 + 0x11),3,
                       *(undefined4 *)((int)param_1 + 5),0,0x68,0);
          }
          *(undefined4 *)((int)in_ECX + 0x213) = 2;
          return;
        }
        cVar2 = FUN_1000c120((LPCSTR)((int)param_1 + 0x19),iVar1);
        if (cVar2 != '\0') goto LAB_1000dfe8;
        DeleteFileA((LPCSTR)((int)param_1 + 0x19));
        puVar3[6] = 1;
        if (g_pDownloadWindow == 0) goto LAB_1000dfcd;
        uVar6 = *(undefined4 *)((int)param_1 + 5);
        uVar5 = 0x67;
        uVar4 = 3;
      }
      CDownloadWindow::UpdateEntry
                (*(undefined1 *)(param_1 + 1),*(undefined4 *)((int)param_1 + 0x11),uVar4,uVar6,0,
                 uVar5,0);
LAB_1000dfcd:
      *(undefined4 *)((int)in_ECX + 0x213) = 2;
      return;
    }
    if (g_pChat != 0) {
      CChat::AddInfoMessage
                (g_pChat,"[error] file 0x%X bad checksum (0x%X). Deleting..",iVar1,
                 *(int *)((int)param_1 + 0xd));
    }
    DeleteFileA((LPCSTR)((int)param_1 + 0x19));
    puVar3[6] = 1;
    if (g_pDownloadWindow == 0) goto LAB_1000df03;
    uVar6 = 0x65;
  }
  else {
    if (g_pChat != 0) {
      CChat::AddInfoMessage
                (g_pChat,"[error] file 0x%X bad length got:%u expected:%u. Deleting..",
                 *(undefined4 *)((int)param_1 + 0x11),*(int *)((int)param_1 + 5),
                 *(int *)((int)param_1 + 9));
    }
    DeleteFileA((LPCSTR)((int)param_1 + 0x19));
    puVar3[6] = 1;
    if (g_pDownloadWindow == 0) goto LAB_1000df03;
    uVar6 = 100;
  }
  CDownloadWindow::UpdateEntry
            (*(undefined1 *)(param_1 + 1),*(undefined4 *)((int)param_1 + 0x11),3,
             *(undefined4 *)((int)param_1 + 5),0,uVar6,0);
LAB_1000df03:
  *(undefined4 *)((int)in_ECX + 0x213) = 2;
  return;
}

