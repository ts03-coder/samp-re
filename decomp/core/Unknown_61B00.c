/*
 * Module: core/Unknown_61B00 (own)
 * Range: 0x10061B00-0x10065800
 * Notes: screens, "%08X%08X%08X%08X%08X" (hash), ShowCursor
 * Functions: 123
 */

/* ---- 10061b00 wnd::GetScreenshotPath  size=255  callers=1  [reversed] ----
 * strings: '\\screens\\sa-mp-%03i.png'
 */
/* samp-re: reversed */

int wnd::GetScreenshotPath(undefined4 param_1)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  HANDLE hFindFile;
  char *pcVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined1 local_26c [4];
  void *local_268;
  undefined4 local_258;
  uint local_254;
  char local_250;
  undefined4 local_24f;
  _WIN32_FIND_DATAA local_148;
  
  pcVar2 = (char *)game::UserFilesDir();
  pcVar4 = pcVar2;
  do {
    cVar1 = *pcVar4;
    pcVar4 = pcVar4 + 1;
  } while (cVar1 != '\0');
  std::string::assign(pcVar2,(int)pcVar4 - (int)(pcVar2 + 1));
  local_250 = '\0';
  puVar6 = &local_24f;
  for (iVar5 = 0x40; iVar5 != 0; iVar5 = iVar5 + -1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
  *(undefined2 *)puVar6 = 0;
  *(undefined1 *)((int)puVar6 + 2) = 0;
  iVar5 = 0;
  do {
    iVar3 = std::operator+(local_26c,param_1,"\\screens\\sa-mp-%03i.png");
    if (*(uint *)(iVar3 + 0x18) < 0x10) {
      pcVar4 = (char *)(iVar3 + 4);
    }
    else {
      pcVar4 = *(char **)(iVar3 + 4);
    }
    PrintStats(&local_250,pcVar4,iVar5);
    if (0xf < local_254) {
      crt::Delete(local_268);
    }
    local_254 = 0xf;
    local_258 = 0;
    local_268 = (void *)((uint)local_268 & 0xffffff00);
    hFindFile = FindFirstFileA(&local_250,&local_148);
    if (hFindFile == (HANDLE)0xffffffff) break;
    FindClose(hFindFile);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 1000);
  pcVar4 = &local_250;
  do {
    cVar1 = *pcVar4;
    pcVar4 = pcVar4 + 1;
  } while (cVar1 != '\0');
  std::string::assign(&local_250,(int)pcVar4 - (int)&local_24f);
  return iVar5;
}

/* ---- 10061e10 filehooks::IsVirtualHandle  size=27  callers=5  [reversed] ----
 */
/* samp-re: reversed */

undefined4 filehooks::IsVirtualHandle(uint param_1)

{
  if ((0xff000000 < param_1) && (param_1 < 0xff000101)) {
    return 1;
  }
  return 0;
}

/* ---- 10061e30 filehooks::FindFreeSlot  size=23  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int filehooks::FindFreeSlot(void)

{
  int iVar1;
  
  iVar1 = 0;
  do {
    if (*(int *)(iVar1 * 4 + 0x1012dd58) == 0) {
      return iVar1;
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 != 0x32);
  return -1;
}

/* ---- 10061e50 filehooks::FindSlot  size=40  callers=5  [reversed] ----
 */
/* samp-re: reversed */

int filehooks::FindSlot(int param_1)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = 0;
  piVar2 = (int *)0x1012de20;
  while ((*(int *)(iVar1 * 4 + 0x1012dd58) != 1 || (*piVar2 != param_1))) {
    iVar1 = iVar1 + 1;
    piVar2 = piVar2 + 5;
    if (iVar1 == 0x32) {
      return -1;
    }
  }
  return iVar1;
}

/* ---- 10061e80 filehooks::OpenVirtual  size=116  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 filehooks::OpenVirtual(undefined4 param_1)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = FindFreeSlot();
  piVar1 = g_pArchive;
  if (iVar2 == -1) {
    return 0;
  }
  *(undefined4 *)(iVar2 * 4 + 0x1012dd58) = 1;
  iVar2 = iVar2 * 0x14;
  *(int *)(iVar2 + 0x1012de20) = _DAT_10102338;
  _DAT_10102338 = _DAT_10102338 + 2;
  *(undefined4 *)(iVar2 + 0x1012de24) = 0;
  uVar3 = (**(code **)(*piVar1 + 0x10))(param_1);
  piVar1 = g_pArchive;
  *(undefined4 *)(iVar2 + 0x1012de28) = uVar3;
  uVar3 = (**(code **)(*piVar1 + 0x14))(param_1);
  *(undefined4 *)(iVar2 + 0x1012de2c) = uVar3;
  *(undefined4 *)(iVar2 + 0x1012de30) = uVar3;
  return *(undefined4 *)(iVar2 + 0x1012de20);
}

/* ---- 10061f00 filehooks::ReadFileHook  size=372  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4
filehooks::ReadFileHook
          (undefined4 param_1,undefined4 *param_2,uint param_3,uint *param_4,int param_5)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  HANDLE hEvent;
  uint uVar4;
  undefined4 *puVar5;
  
  hEvent = (HANDLE)0x0;
  iVar1 = IsVirtualHandle(param_1);
  if (iVar1 != 0) {
    iVar1 = FindSlot(param_1);
    if (iVar1 != -1) {
      iVar1 = iVar1 * 0x14;
      uVar3 = *(uint *)(iVar1 + 0x1012de28);
      if (param_5 != 0) {
        *(undefined4 *)(iVar1 + 0x1012de24) = *(undefined4 *)(param_5 + 8);
        *(int *)(iVar1 + 0x1012de30) = *(int *)(iVar1 + 0x1012de2c) + *(int *)(param_5 + 8);
        hEvent = *(HANDLE *)(param_5 + 0x10);
      }
      if (uVar3 <= *(uint *)(iVar1 + 0x1012de24)) {
        if (param_4 != (uint *)0x0) {
          *param_4 = 0;
        }
        if (hEvent != (HANDLE)0x0) {
          SetEvent(hEvent);
        }
        SetLastError(0x26);
        return 1;
      }
      uVar4 = *(uint *)(iVar1 + 0x1012de24) + param_3;
      if (uVar4 < uVar3) {
        puVar5 = *(undefined4 **)(iVar1 + 0x1012de30);
        for (uVar3 = param_3 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
          *param_2 = *puVar5;
          puVar5 = puVar5 + 1;
          param_2 = param_2 + 1;
        }
        for (uVar3 = param_3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
          *(undefined1 *)param_2 = *(undefined1 *)puVar5;
          puVar5 = (undefined4 *)((int)puVar5 + 1);
          param_2 = (undefined4 *)((int)param_2 + 1);
        }
        *(uint *)(iVar1 + 0x1012de30) = *(int *)(iVar1 + 0x1012de30) + param_3;
        *(uint *)(iVar1 + 0x1012de24) = *(int *)(iVar1 + 0x1012de24) + param_3;
        if (param_4 != (uint *)0x0) {
          *param_4 = param_3;
        }
        if (hEvent != (HANDLE)0x0) {
          SetEvent(hEvent);
          return 1;
        }
      }
      else {
        param_3 = (uVar3 - uVar4) + param_3;
        puVar5 = *(undefined4 **)(iVar1 + 0x1012de30);
        for (uVar3 = param_3 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
          *param_2 = *puVar5;
          puVar5 = puVar5 + 1;
          param_2 = param_2 + 1;
        }
        for (uVar3 = param_3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
          *(undefined1 *)param_2 = *(undefined1 *)puVar5;
          puVar5 = (undefined4 *)((int)puVar5 + 1);
          param_2 = (undefined4 *)((int)param_2 + 1);
        }
        *(uint *)(iVar1 + 0x1012de30) = *(int *)(iVar1 + 0x1012de30) + param_3;
        *(uint *)(iVar1 + 0x1012de24) = *(int *)(iVar1 + 0x1012de24) + param_3;
        if (param_4 != (uint *)0x0) {
          *param_4 = param_3;
        }
        if (hEvent != (HANDLE)0x0) {
          SetEvent(hEvent);
        }
        SetLastError(0x26);
      }
      return 1;
    }
  }
  uVar2 = (*_DAT_1012e21c)(param_1,param_2,param_3,param_4,param_5);
  return uVar2;
}

/* ---- 10062080 filehooks::GetFileSizeHook  size=76  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 filehooks::GetFileSizeHook(undefined4 param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = IsVirtualHandle(param_1);
  if (iVar1 != 0) {
    iVar1 = FindSlot(param_1);
    if (iVar1 != -1) {
      if (param_2 != (undefined4 *)0x0) {
        *param_2 = 0;
      }
      return *(undefined4 *)(iVar1 * 0x14 + 0x1012de28);
    }
  }
  uVar2 = (*_DAT_1012e20c)(param_1,param_2);
  return uVar2;
}

/* ---- 100620d0 filehooks::SetFilePointerHook  size=158  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4
filehooks::SetFilePointerHook(undefined4 param_1,int param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar2 = IsVirtualHandle(param_1);
  if ((iVar2 == 0) || (iVar2 = FindSlot(param_1), iVar2 == -1)) {
    uVar3 = (*_DAT_1012e210)(param_1,param_2,param_3,param_4);
    return uVar3;
  }
  if (param_4 == 0) {
LAB_10062132:
    iVar4 = *(int *)(iVar2 * 0x14 + 0x1012de2c);
    *(int *)(iVar2 * 0x14 + 0x1012de24) = param_2;
  }
  else {
    if (param_4 != 1) {
      if (param_4 != 2) goto LAB_10062146;
      param_2 = *(int *)(iVar2 * 0x14 + 0x1012de28);
      goto LAB_10062132;
    }
    piVar1 = (int *)(iVar2 * 0x14 + 0x1012de24);
    *piVar1 = *piVar1 + param_2;
    iVar4 = *(int *)(iVar2 * 0x14 + 0x1012de30);
  }
  *(int *)(iVar2 * 0x14 + 0x1012de30) = iVar4 + param_2;
LAB_10062146:
  return *(undefined4 *)(iVar2 * 0x14 + 0x1012de24);
}

/* ---- 10062170 filehooks::CloseHandleHook  size=63  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 filehooks::CloseHandleHook(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = IsVirtualHandle(param_1);
  if (iVar1 != 0) {
    iVar1 = FindSlot(param_1);
    if (iVar1 != -1) {
      *(undefined4 *)(iVar1 * 4 + 0x1012dd58) = 0;
      return 1;
    }
  }
  uVar2 = (*_DAT_1012e220)(param_1);
  return uVar2;
}

/* ---- 100621b0 filehooks::GetFileTypeHook  size=52  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 filehooks::GetFileTypeHook(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = IsVirtualHandle(param_1);
  if (iVar1 != 0) {
    iVar1 = FindSlot(param_1);
    if (iVar1 != -1) {
      return 1;
    }
  }
  uVar2 = (*_DAT_1012e224)(param_1);
  return uVar2;
}

/* ---- 100621f0 filehooks::ShowCursorHook  size=15  callers=0  [reversed] ----
 */
/* samp-re: reversed */

int filehooks::ShowCursorHook(int param_1)

{
  return (param_1 != 0) - 1;
}

/* ---- 10062200 filehooks::InstallShowCursorHook  size=32  callers=1  [reversed] ----
 * strings: 'ShowCursor'; 'user32.dll'
 */
/* samp-re: reversed */

void filehooks::InstallShowCursorHook(void)

{
  undefined4 uVar1;
  code *pcVar2;
  
  pcVar2 = ShowCursorHook;
  uVar1 = detours::DetourFindFunction("user32.dll","ShowCursor");
  DAT_1012e228 = detours::DetourFunction(uVar1,pcVar2);
  return;
}

/* ---- 10062220 filehooks::Basename  size=93  callers=1  [reversed] ----
 */
/* samp-re: reversed */

char * filehooks::Basename(char *param_1)

{
  char *pcVar1;
  char *pcVar2;
  
  pcVar1 = param_1;
  do {
    pcVar2 = pcVar1;
    pcVar1 = pcVar2 + 1;
  } while (*pcVar2 != '\0');
  pcVar1 = param_1;
  if (pcVar2[-1] == ' ') {
    do {
      pcVar2 = pcVar1;
      pcVar1 = pcVar2 + 1;
    } while (*pcVar2 != '\0');
    pcVar2[-1] = '\0';
    pcVar1 = param_1;
  }
  do {
    pcVar2 = pcVar1;
    pcVar1 = pcVar2 + 1;
  } while (*pcVar2 != '\0');
  if (pcVar2 != param_1) {
    while ((*pcVar2 != '/' && (*pcVar2 != '\\'))) {
      pcVar2 = pcVar2 + -1;
      if (pcVar2 == param_1) {
        return param_1;
      }
    }
    param_1 = pcVar2 + 1;
  }
  return param_1;
}

/* ---- 100622e0 filehooks::StrLower  size=43  callers=1  [reversed] ----
 */
/* samp-re: reversed */

char * filehooks::StrLower(char *param_1)

{
  char *pcVar1;
  char cVar2;
  int iVar3;
  char *pcVar4;
  
  cVar2 = *param_1;
  pcVar4 = param_1;
  while (cVar2 != '\0') {
    iVar3 = _tolower((int)*pcVar4);
    *pcVar4 = (char)iVar3;
    pcVar1 = pcVar4 + 1;
    pcVar4 = pcVar4 + 1;
    cVar2 = *pcVar1;
  }
  return param_1;
}

/* ---- 10062310 filehooks::CheckNameHash  size=206  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void filehooks::CheckNameHash(int *param_1)

{
  if (((((*param_1 == _DAT_1010233c) && (param_1[1] == _DAT_10102340)) &&
       (param_1[2] == _DAT_10102344)) &&
      ((param_1[3] == _DAT_10102348 && (param_1[4] == _DAT_1010234c)))) && (g_pGame != 0)) {
    *(int *)(g_pGame + 0x55) = *(int *)(g_pGame + 0x55) + 1;
  }
  if (((*param_1 == _DAT_10102350) && (param_1[1] == _DAT_10102354)) &&
     ((param_1[2] == _DAT_10102358 &&
      (((param_1[3] == _DAT_1010235c && (param_1[4] == _DAT_10102360)) && (g_pGame != 0)))))) {
    *(int *)(g_pGame + 0x55) = *(int *)(g_pGame + 0x55) + 1;
  }
  if ((((*param_1 == _DAT_10102364) && (param_1[1] == _DAT_10102368)) &&
      ((param_1[2] == _DAT_1010236c &&
       ((param_1[3] == _DAT_10102370 && (param_1[4] == _DAT_10102374)))))) && (g_pGame != 0)) {
    *(int *)(g_pGame + 0x55) = *(int *)(g_pGame + 0x55) + 1;
  }
  return;
}

/* ---- 100623e0 filehooks::CreateFileHook  size=214  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4
filehooks::CreateFileHook
          (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
          undefined4 param_5,undefined4 param_6)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  char *pcVar4;
  char *pcVar5;
  char acStack_10c [268];
  
  iVar3 = *g_pArchive;
  uVar2 = Basename(param_1);
  iVar3 = (**(code **)(iVar3 + 0xc))(uVar2);
  if (iVar3 != -1) {
    uVar2 = OpenVirtual(iVar3);
    pcVar4 = (char *)Basename(param_1);
    pcVar5 = acStack_10c;
    do {
      cVar1 = *pcVar4;
      pcVar4 = pcVar4 + 1;
      *pcVar5 = cVar1;
      pcVar5 = pcVar5 + 1;
    } while (cVar1 != '\0');
    StrLower(acStack_10c);
    pcVar5 = acStack_10c;
    do {
      cVar1 = *pcVar5;
      pcVar5 = pcVar5 + 1;
    } while (cVar1 != '\0');
    Sha1Buffer(acStack_10c,(int)pcVar5 - (int)(acStack_10c + 1),&stack0xfffffee0);
    CheckNameHash(&stack0xfffffee0);
    return uVar2;
  }
  uVar2 = (*_DAT_1012e214)(param_1,param_1,param_2,param_3,param_4,param_5,param_6);
  return uVar2;
}

/* ---- 10062530 filehooks::Install  size=238  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void filehooks::Install(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  code *pcVar4;
  
  if (_DAT_1012e238 == 0) {
    pcVar4 = CreateFileHook;
    puVar3 = (undefined4 *)0x1012de20;
    for (iVar2 = 0xfa; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar3 = 0;
      puVar3 = puVar3 + 1;
    }
    puVar3 = (undefined4 *)0x1012dd58;
    for (iVar2 = 0x32; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar3 = 0;
      puVar3 = puVar3 + 1;
    }
    uVar1 = detours::DetourFindFunction("kernel32.dll","CreateFileA");
    _DAT_1012e214 = detours::DetourFunction(uVar1,pcVar4);
    pcVar4 = ReadFileHook;
    uVar1 = detours::DetourFindFunction("kernel32.dll","ReadFile");
    _DAT_1012e21c = detours::DetourFunction(uVar1,pcVar4);
    pcVar4 = GetFileSizeHook;
    uVar1 = detours::DetourFindFunction("kernel32.dll","GetFileSize");
    _DAT_1012e20c = detours::DetourFunction(uVar1,pcVar4);
    pcVar4 = SetFilePointerHook;
    uVar1 = detours::DetourFindFunction("kernel32.dll","SetFilePointer");
    _DAT_1012e210 = detours::DetourFunction(uVar1,pcVar4);
    pcVar4 = CloseHandleHook;
    uVar1 = detours::DetourFindFunction("kernel32.dll","CloseHandle");
    _DAT_1012e220 = detours::DetourFunction(uVar1,pcVar4);
    pcVar4 = GetFileTypeHook;
    uVar1 = detours::DetourFindFunction("kernel32.dll","GetFileType");
    _DAT_1012e224 = detours::DetourFunction(uVar1,pcVar4);
    _DAT_1012e238 = 1;
  }
  return;
}

/* ---- 10062620 filehooks::Uninstall  size=136  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void filehooks::Uninstall(void)

{
  if (_DAT_1012e238 != 0) {
    detours::DetourRemove(_DAT_1012e214,CreateFileHook);
    detours::DetourRemove(_DAT_1012e21c,ReadFileHook);
    detours::DetourRemove(_DAT_1012e20c,GetFileSizeHook);
    detours::DetourRemove(_DAT_1012e210,SetFilePointerHook);
    detours::DetourRemove(_DAT_1012e220,CloseHandleHook);
    detours::DetourRemove(_DAT_1012e224,GetFileTypeHook);
    detours::DetourRemove(DAT_1012e228,ShowCursorHook);
    _DAT_1012e238 = 0;
  }
  return;
}

/* ---- 100626b0 FUN_100626b0  size=53  callers=1  [todo] ----
 */
uint FUN_100626b0(uint param_1,byte *param_2,int param_3)

{
  param_1 = ~param_1;
  for (; param_3 != 0; param_3 = param_3 + -1) {
    param_1 = param_1 >> 8 ^ *(uint *)(&DAT_10102378 + ((*param_2 ^ param_1) & 0xff) * 4);
    param_2 = param_2 + 1;
  }
  return ~param_1;
}

/* ---- 10062760 FUN_10062760  size=258  callers=0  [todo] ----
 */
void FUN_10062760(undefined4 param_1,undefined4 *param_2)

{
  byte bVar1;
  void *_DstBuf;
  FILE *_File;
  size_t sVar2;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e3ff8;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  SHA1::SHA1();
  local_4 = 0;
  _DstBuf = SampCalloc(1,0x8000);
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  param_2[3] = 0;
  param_2[4] = 0;
  if (_DstBuf != (void *)0x0) {
    _File = (FILE *)crt::fopen(param_1,&DAT_100e6d8c);
    if (_File != (FILE *)0x0) {
      bVar1 = (byte)_File->_flag;
      while ((bVar1 & 0x10) == 0) {
        sVar2 = crt::fread(_DstBuf,1,0x8000,_File);
        if (0 < (int)sVar2) {
          SHA1::Input_char_(_DstBuf,sVar2);
        }
        bVar1 = (byte)_File->_flag;
      }
      crt::fclose(_File);
      crt::free(_DstBuf);
      SHA1::Result(param_2);
    }
    local_4 = 0xffffffff;
    SHA1::~SHA1();
    ExceptionList = local_c;
    return;
  }
  local_4 = 0xffffffff;
  SHA1::~SHA1();
  ExceptionList = local_c;
  return;
}

/* ---- 10062870 filehooks::Sha1Buffer  size=154  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void filehooks::Sha1Buffer(void *param_1,UINT_PTR param_2,undefined4 *param_3)

{
  BOOL BVar1;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e4018;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  SHA1::SHA1();
  *param_3 = 0;
  param_3[1] = 0;
  param_3[2] = 0;
  param_3[3] = 0;
  local_4 = 0;
  param_3[4] = 0;
  BVar1 = IsBadReadPtr(param_1,param_2);
  if (BVar1 == 0) {
    SHA1::Input_char_(param_1,param_2);
    SHA1::Result(param_3);
  }
  local_4 = 0xffffffff;
  SHA1::~SHA1();
  ExceptionList = local_c;
  return;
}

/* ---- 10062970 FUN_10062970  size=2162  callers=0  [todo] ----
 */
void FUN_10062970(int *param_1,int *param_2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  
  uVar4 = param_1[3];
  uVar6 = param_1[2];
  uVar5 = param_1[1];
  uVar1 = *param_1 + -0x28955b88 + ((uVar4 ^ uVar6) & uVar5 ^ uVar4) + *param_2;
  uVar3 = (uVar1 >> 0x19 | uVar1 * 0x80) + uVar5;
  uVar1 = uVar4 + 0xe8c7b756 + ((uVar6 ^ uVar5) & uVar3 ^ uVar6) + param_2[1];
  uVar4 = (uVar1 >> 0x14 | uVar1 * 0x1000) + uVar3;
  uVar1 = uVar6 + 0x242070db + ((uVar5 ^ uVar3) & uVar4 ^ uVar5) + param_2[2];
  uVar6 = (uVar1 >> 0xf | uVar1 * 0x20000) + uVar4;
  uVar1 = uVar5 + 0xc1bdceee + ((uVar4 ^ uVar3) & uVar6 ^ uVar3) + param_2[3];
  uVar7 = (uVar1 * 0x400000 | uVar1 >> 10) + uVar6;
  uVar1 = uVar3 + 0xf57c0faf + ((uVar4 ^ uVar6) & uVar7 ^ uVar4) + param_2[4];
  uVar5 = (uVar1 >> 0x19 | uVar1 * 0x80) + uVar7;
  uVar1 = uVar4 + 0x4787c62a + ((uVar6 ^ uVar7) & uVar5 ^ uVar6) + param_2[5];
  uVar4 = (uVar1 >> 0x14 | uVar1 * 0x1000) + uVar5;
  uVar1 = uVar6 + 0xa8304613 + ((uVar7 ^ uVar5) & uVar4 ^ uVar7) + param_2[6];
  uVar6 = (uVar1 >> 0xf | uVar1 * 0x20000) + uVar4;
  uVar1 = uVar7 + 0xfd469501 + ((uVar4 ^ uVar5) & uVar6 ^ uVar5) + param_2[7];
  uVar3 = (uVar1 * 0x400000 | uVar1 >> 10) + uVar6;
  uVar1 = uVar5 + 0x698098d8 + ((uVar4 ^ uVar6) & uVar3 ^ uVar4) + param_2[8];
  uVar7 = (uVar1 >> 0x19 | uVar1 * 0x80) + uVar3;
  uVar1 = uVar4 + 0x8b44f7af + ((uVar6 ^ uVar3) & uVar7 ^ uVar6) + param_2[9];
  uVar4 = (uVar1 >> 0x14 | uVar1 * 0x1000) + uVar7;
  uVar1 = (uVar6 - 0xa44f) + ((uVar3 ^ uVar7) & uVar4 ^ uVar3) + param_2[10];
  uVar6 = (uVar1 >> 0xf | uVar1 * 0x20000) + uVar4;
  uVar1 = uVar3 + 0x895cd7be + ((uVar4 ^ uVar7) & uVar6 ^ uVar7) + param_2[0xb];
  uVar5 = (uVar1 * 0x400000 | uVar1 >> 10) + uVar6;
  uVar1 = uVar7 + 0x6b901122 + ((uVar4 ^ uVar6) & uVar5 ^ uVar4) + param_2[0xc];
  uVar3 = (uVar1 >> 0x19 | uVar1 * 0x80) + uVar5;
  uVar1 = uVar4 + 0xfd987193 + ((uVar6 ^ uVar5) & uVar3 ^ uVar6) + param_2[0xd];
  uVar4 = (uVar1 >> 0x14 | uVar1 * 0x1000) + uVar3;
  uVar1 = uVar6 + 0xa679438e + ((uVar5 ^ uVar3) & uVar4 ^ uVar5) + param_2[0xe];
  uVar8 = (uVar1 >> 0xf | uVar1 * 0x20000) + uVar4;
  uVar1 = uVar5 + 0x49b40821 + ((uVar4 ^ uVar3) & uVar8 ^ uVar3) + param_2[0xf];
  uVar6 = (uVar1 * 0x400000 | uVar1 >> 10) + uVar8;
  uVar1 = uVar3 + 0xf61e2562 + ((uVar8 ^ uVar6) & uVar4 ^ uVar8) + param_2[1];
  uVar5 = (uVar1 >> 0x1b | uVar1 * 0x20) + uVar6;
  uVar4 = ((uVar6 ^ uVar5) & uVar8 ^ uVar6) + param_2[6] + -0x3fbf4cc0 + uVar4;
  uVar7 = (uVar4 >> 0x17 | uVar4 * 0x200) + uVar5;
  uVar1 = uVar8 + 0x265e5a51 + ((uVar7 ^ uVar5) & uVar6 ^ uVar5) + param_2[0xb];
  uVar3 = (uVar1 >> 0x12 | uVar1 * 0x4000) + uVar7;
  uVar1 = uVar6 + 0xe9b6c7aa + ((uVar7 ^ uVar3) & uVar5 ^ uVar7) + *param_2;
  uVar8 = (uVar1 * 0x100000 | uVar1 >> 0xc) + uVar3;
  uVar1 = uVar5 + 0xd62f105d + ((uVar3 ^ uVar8) & uVar7 ^ uVar3) + param_2[5];
  uVar4 = (uVar1 >> 0x1b | uVar1 * 0x20) + uVar8;
  uVar1 = uVar7 + 0x2441453 + ((uVar8 ^ uVar4) & uVar3 ^ uVar8) + param_2[10];
  uVar6 = (uVar1 >> 0x17 | uVar1 * 0x200) + uVar4;
  uVar1 = uVar3 + 0xd8a1e681 + ((uVar6 ^ uVar4) & uVar8 ^ uVar4) + param_2[0xf];
  uVar3 = (uVar1 >> 0x12 | uVar1 * 0x4000) + uVar6;
  uVar1 = uVar8 + 0xe7d3fbc8 + ((uVar6 ^ uVar3) & uVar4 ^ uVar6) + param_2[4];
  uVar5 = (uVar1 * 0x100000 | uVar1 >> 0xc) + uVar3;
  uVar1 = uVar4 + 0x21e1cde6 + ((uVar3 ^ uVar5) & uVar6 ^ uVar3) + param_2[9];
  uVar7 = (uVar1 >> 0x1b | uVar1 * 0x20) + uVar5;
  uVar1 = uVar6 + 0xc33707d6 + ((uVar5 ^ uVar7) & uVar3 ^ uVar5) + param_2[0xe];
  uVar4 = (uVar1 >> 0x17 | uVar1 * 0x200) + uVar7;
  uVar1 = uVar3 + 0xf4d50d87 + ((uVar4 ^ uVar7) & uVar5 ^ uVar7) + param_2[3];
  uVar6 = (uVar1 >> 0x12 | uVar1 * 0x4000) + uVar4;
  uVar1 = uVar5 + 0x455a14ed + ((uVar4 ^ uVar6) & uVar7 ^ uVar4) + param_2[8];
  uVar3 = (uVar1 * 0x100000 | uVar1 >> 0xc) + uVar6;
  uVar1 = uVar7 + 0xa9e3e905 + ((uVar6 ^ uVar3) & uVar4 ^ uVar6) + param_2[0xd];
  iVar2 = param_2[2];
  uVar5 = (uVar1 >> 0x1b | uVar1 * 0x20) + uVar3;
  uVar1 = uVar4 + 0xfcefa3f8 + ((uVar3 ^ uVar5) & uVar6 ^ uVar3) + iVar2;
  uVar7 = (uVar1 >> 0x17 | uVar1 * 0x200) + uVar5;
  uVar1 = uVar6 + 0x676f02d9 + ((uVar7 ^ uVar5) & uVar3 ^ uVar5) + param_2[7];
  uVar4 = (uVar1 >> 0x12 | uVar1 * 0x4000) + uVar7;
  uVar1 = uVar3 + 0x8d2a4c8a + ((uVar7 ^ uVar4) & uVar5 ^ uVar7) + param_2[0xc];
  uVar6 = (uVar1 * 0x100000 | uVar1 >> 0xc) + uVar4;
  uVar1 = (uVar5 - 0x5c6be) + (uVar7 ^ uVar4 ^ uVar6) + param_2[5];
  uVar5 = (uVar1 >> 0x1c | uVar1 * 0x10) + uVar6;
  uVar1 = uVar7 + 0x8771f681 + (uVar4 ^ uVar6 ^ uVar5) + param_2[8];
  uVar3 = (uVar1 >> 0x15 | uVar1 * 0x800) + uVar5;
  uVar4 = (uVar3 ^ uVar6 ^ uVar5) + param_2[0xb] + 0x6d9d6122 + uVar4;
  uVar7 = (uVar4 >> 0x10 | uVar4 * 0x10000) + uVar3;
  uVar1 = uVar6 + 0xfde5380c + (uVar3 ^ uVar7 ^ uVar5) + param_2[0xe];
  uVar4 = (uVar1 * 0x800000 | uVar1 >> 9) + uVar7;
  uVar1 = uVar5 + 0xa4beea44 + (uVar3 ^ uVar7 ^ uVar4) + param_2[1];
  uVar6 = (uVar1 >> 0x1c | uVar1 * 0x10) + uVar4;
  uVar1 = uVar3 + 0x4bdecfa9 + (uVar7 ^ uVar4 ^ uVar6) + param_2[4];
  uVar5 = (uVar1 >> 0x15 | uVar1 * 0x800) + uVar6;
  uVar1 = uVar7 + 0xf6bb4b60 + (uVar5 ^ uVar4 ^ uVar6) + param_2[7];
  uVar3 = (uVar1 >> 0x10 | uVar1 * 0x10000) + uVar5;
  uVar1 = uVar4 + 0xbebfbc70 + (uVar5 ^ uVar3 ^ uVar6) + param_2[10];
  uVar4 = (uVar1 * 0x800000 | uVar1 >> 9) + uVar3;
  uVar1 = uVar6 + 0x289b7ec6 + (uVar5 ^ uVar3 ^ uVar4) + param_2[0xd];
  uVar6 = (uVar1 >> 0x1c | uVar1 * 0x10) + uVar4;
  uVar1 = uVar5 + 0xeaa127fa + (uVar3 ^ uVar4 ^ uVar6) + *param_2;
  uVar7 = (uVar1 >> 0x15 | uVar1 * 0x800) + uVar6;
  uVar1 = uVar3 + 0xd4ef3085 + (uVar7 ^ uVar4 ^ uVar6) + param_2[3];
  uVar5 = (uVar1 >> 0x10 | uVar1 * 0x10000) + uVar7;
  uVar1 = uVar4 + 0x4881d05 + (uVar7 ^ uVar5 ^ uVar6) + param_2[6];
  uVar4 = (uVar1 * 0x800000 | uVar1 >> 9) + uVar5;
  uVar1 = uVar6 + 0xd9d4d039 + (uVar7 ^ uVar5 ^ uVar4) + param_2[9];
  uVar6 = (uVar1 >> 0x1c | uVar1 * 0x10) + uVar4;
  uVar1 = uVar7 + 0xe6db99e5 + (uVar5 ^ uVar4 ^ uVar6) + param_2[0xc];
  uVar3 = (uVar1 >> 0x15 | uVar1 * 0x800) + uVar6;
  uVar1 = uVar5 + 0x1fa27cf8 + (uVar3 ^ uVar4 ^ uVar6) + param_2[0xf];
  uVar5 = (uVar1 >> 0x10 | uVar1 * 0x10000) + uVar3;
  uVar1 = uVar4 + 0xc4ac5665 + (uVar3 ^ uVar5 ^ uVar6) + iVar2;
  uVar4 = (uVar1 * 0x800000 | uVar1 >> 9) + uVar5;
  uVar1 = uVar6 + 0xf4292244 + ((~uVar3 | uVar4) ^ uVar5) + *param_2;
  uVar6 = (uVar1 >> 0x1a | uVar1 * 0x40) + uVar4;
  uVar1 = uVar3 + 0x432aff97 + ((~uVar5 | uVar6) ^ uVar4) + param_2[7];
  uVar3 = (uVar1 >> 0x16 | uVar1 * 0x400) + uVar6;
  uVar1 = uVar5 + 0xab9423a7 + ((~uVar4 | uVar3) ^ uVar6) + param_2[0xe];
  uVar7 = (uVar1 >> 0x11 | uVar1 * 0x8000) + uVar3;
  uVar1 = uVar4 + 0xfc93a039 + ((~uVar6 | uVar7) ^ uVar3) + param_2[5];
  uVar4 = (uVar1 * 0x200000 | uVar1 >> 0xb) + uVar7;
  uVar1 = uVar6 + 0x655b59c3 + ((~uVar3 | uVar4) ^ uVar7) + param_2[0xc];
  uVar5 = (uVar1 >> 0x1a | uVar1 * 0x40) + uVar4;
  uVar1 = uVar3 + 0x8f0ccc92 + ((~uVar7 | uVar5) ^ uVar4) + param_2[3];
  uVar3 = (uVar1 >> 0x16 | uVar1 * 0x400) + uVar5;
  uVar1 = (uVar7 - 0x100b83) + ((~uVar4 | uVar3) ^ uVar5) + param_2[10];
  uVar7 = (uVar1 >> 0x11 | uVar1 * 0x8000) + uVar3;
  uVar1 = uVar4 + 0x85845dd1 + ((~uVar5 | uVar7) ^ uVar3) + param_2[1];
  uVar6 = (uVar1 * 0x200000 | uVar1 >> 0xb) + uVar7;
  uVar1 = uVar5 + 0x6fa87e4f + ((~uVar3 | uVar6) ^ uVar7) + param_2[8];
  uVar5 = (uVar1 >> 0x1a | uVar1 * 0x40) + uVar6;
  uVar1 = uVar3 + 0xfe2ce6e0 + ((~uVar7 | uVar5) ^ uVar6) + param_2[0xf];
  uVar4 = (uVar1 >> 0x16 | uVar1 * 0x400) + uVar5;
  uVar1 = uVar7 + 0xa3014314 + ((~uVar6 | uVar4) ^ uVar5) + param_2[6];
  uVar3 = (uVar1 >> 0x11 | uVar1 * 0x8000) + uVar4;
  uVar1 = uVar6 + 0x4e0811a1 + ((~uVar5 | uVar3) ^ uVar4) + param_2[0xd];
  uVar6 = (uVar1 * 0x200000 | uVar1 >> 0xb) + uVar3;
  uVar1 = uVar5 + 0xf7537e82 + ((~uVar4 | uVar6) ^ uVar3) + param_2[4];
  uVar5 = (uVar1 >> 0x1a | uVar1 * 0x40) + uVar6;
  uVar1 = uVar4 + 0xbd3af235 + ((~uVar3 | uVar5) ^ uVar6) + param_2[0xb];
  uVar7 = (uVar1 >> 0x16 | uVar1 * 0x400) + uVar5;
  uVar1 = uVar3 + 0x2ad7d2bb + ((~uVar6 | uVar7) ^ uVar5) + iVar2;
  uVar4 = (uVar1 >> 0x11 | uVar1 * 0x8000) + uVar7;
  uVar1 = uVar6 + 0xeb86d391 + ((~uVar5 | uVar4) ^ uVar7) + param_2[9];
  *param_1 = *param_1 + uVar5;
  param_1[2] = param_1[2] + uVar4;
  param_1[1] = (uVar1 * 0x200000 | uVar1 >> 0xb) + param_1[1] + uVar4;
  param_1[3] = param_1[3] + uVar7;
  return;
}

/* ---- 10063360 SHA1::~SHA1  size=7  callers=9  [reversed] ----
 */
/* samp-re: reversed */

void SHA1::~SHA1(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = &PTR_ScalarDelete_100e993c;
  return;
}

/* ---- 10063370 SHA1::Reset  size=53  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void SHA1::Reset(void)

{
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 0x18) = 0;
  *(undefined4 *)(in_ECX + 0x1c) = 0;
  *(undefined4 *)(in_ECX + 0x60) = 0;
  *(undefined4 *)(in_ECX + 4) = 0x67452301;
  *(undefined4 *)(in_ECX + 8) = 0xefcdab89;
  *(undefined4 *)(in_ECX + 0xc) = 0x98badcfe;
  *(undefined4 *)(in_ECX + 0x10) = 0x10325476;
  *(undefined4 *)(in_ECX + 0x14) = 0xc3d2e1f0;
  *(undefined1 *)(in_ECX + 100) = 0;
  *(undefined1 *)(in_ECX + 0x65) = 0;
  return;
}

/* ---- 100633b0 SHA1::CircularShift  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

uint SHA1::CircularShift(byte param_1,uint param_2)

{
  return param_2 >> (0x20 - param_1 & 0x1f) | param_2 << (param_1 & 0x1f);
}

/* ---- 100633d0 SHA1::SHA1  size=14  callers=4  [reversed] ----
 */
/* samp-re: reversed */

undefined4 SHA1::SHA1(void)

{
  undefined4 *in_ECX;
  undefined4 extraout_ECX;
  
  *in_ECX = &PTR_ScalarDelete_100e993c;
  Reset();
  return extraout_ECX;
}

/* ---- 100633e0 SHA1::ScalarDelete  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void SHA1::ScalarDelete(byte param_1)

{
  void *in_ECX;
  
  ~SHA1();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10063400 SHA1::ProcessMessageBlock  size=1568  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void SHA1::ProcessMessageBlock(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 *puVar3;
  uint *puVar4;
  uint uVar5;
  int in_ECX;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  int local_14c [83];
  
  puVar3 = (undefined1 *)(in_ECX + 0x21);
  iVar6 = 0;
  do {
    iVar7 = iVar6 + 4;
    local_14c[iVar6 + 3] = CONCAT31(CONCAT21(CONCAT11(puVar3[-1],*puVar3),puVar3[1]),puVar3[2]);
    uVar1 = puVar3[9];
    local_14c[iVar7] = CONCAT31(CONCAT21(CONCAT11(puVar3[3],puVar3[4]),puVar3[5]),puVar3[6]);
    uVar2 = puVar3[0xd];
    local_14c[iVar6 + 5] = CONCAT31(CONCAT21(CONCAT11(puVar3[7],puVar3[8]),uVar1),puVar3[10]);
    local_14c[iVar6 + 6] = CONCAT31(CONCAT21(CONCAT11(puVar3[0xb],puVar3[0xc]),uVar2),puVar3[0xe]);
    puVar3 = puVar3 + 0x10;
    iVar6 = iVar7;
  } while (iVar7 < 0x10);
  puVar4 = (uint *)(local_14c + 0xb);
  iVar6 = 0x10;
  do {
    uVar8 = puVar4[-8] ^ puVar4[5] ^ puVar4[-6] ^ *puVar4;
    puVar4[8] = uVar8 >> 0x1f | uVar8 * 2;
    uVar8 = puVar4[-7] ^ puVar4[6] ^ puVar4[1] ^ puVar4[-5];
    puVar4[9] = uVar8 >> 0x1f | uVar8 * 2;
    uVar8 = puVar4[7] ^ puVar4[-4] ^ puVar4[2] ^ puVar4[-6];
    puVar4[10] = uVar8 >> 0x1f | uVar8 * 2;
    uVar8 = puVar4[-3] ^ puVar4[3] ^ puVar4[-5] ^ puVar4[8];
    puVar4[0xb] = uVar8 >> 0x1f | uVar8 * 2;
    puVar4 = puVar4 + 4;
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  uVar9 = *(uint *)(in_ECX + 4);
  uVar8 = *(uint *)(in_ECX + 8);
  uVar5 = *(uint *)(in_ECX + 0xc);
  uVar10 = *(uint *)(in_ECX + 0x10);
  local_14c[1] = *(uint *)(in_ECX + 0x14);
  local_14c[0] = 0;
  do {
    local_14c[1] = (~uVar8 & uVar10 | uVar5 & uVar8) + (uVar9 >> 0x1b | uVar9 << 5) +
                   local_14c[local_14c[0] + 3] + 0x5a827999 + local_14c[1];
    uVar8 = uVar8 << 0x1e | uVar8 >> 2;
    uVar10 = (~uVar9 & uVar5 | uVar8 & uVar9) + ((uint)local_14c[1] >> 0x1b | local_14c[1] * 0x20) +
             local_14c[local_14c[0] + 4] + 0x5a827999 + uVar10;
    uVar9 = uVar9 << 0x1e | uVar9 >> 2;
    uVar5 = (~local_14c[1] & uVar8 | uVar9 & local_14c[1]) + (uVar10 >> 0x1b | uVar10 * 0x20) +
            local_14c[local_14c[0] + 5] + 0x5a827999 + uVar5;
    local_14c[1] = local_14c[1] * 0x40000000 | (uint)local_14c[1] >> 2;
    uVar8 = (~uVar10 & uVar9 | local_14c[1] & uVar10) + (uVar5 >> 0x1b | uVar5 * 0x20) +
            local_14c[local_14c[0] + 6] + 0x5a827999 + uVar8;
    uVar10 = uVar10 * 0x40000000 | uVar10 >> 2;
    uVar9 = (~uVar5 & local_14c[1] | uVar10 & uVar5) + (uVar8 >> 0x1b | uVar8 * 0x20) +
            local_14c[local_14c[0] + 7] + 0x5a827999 + uVar9;
    uVar5 = uVar5 * 0x40000000 | uVar5 >> 2;
    local_14c[0] = local_14c[0] + 5;
  } while (local_14c[0] < 0x14);
  iVar6 = 0x14;
  do {
    local_14c[1] = (uVar9 >> 0x1b | uVar9 << 5) + (uVar10 ^ uVar5 ^ uVar8) + local_14c[iVar6 + 3] +
                   0x6ed9eba1 + local_14c[1];
    uVar8 = uVar8 << 0x1e | uVar8 >> 2;
    uVar10 = ((uint)local_14c[1] >> 0x1b | local_14c[1] * 0x20) + (uVar5 ^ uVar8 ^ uVar9) +
             local_14c[iVar6 + 4] + 0x6ed9eba1 + uVar10;
    uVar9 = uVar9 << 0x1e | uVar9 >> 2;
    uVar5 = (uVar10 >> 0x1b | uVar10 * 0x20) + (uVar8 ^ uVar9 ^ local_14c[1]) + local_14c[iVar6 + 5]
            + 0x6ed9eba1 + uVar5;
    local_14c[1] = local_14c[1] * 0x40000000 | (uint)local_14c[1] >> 2;
    uVar8 = uVar8 + 0x6ed9eba1 +
            (uVar5 >> 0x1b | uVar5 * 0x20) + (uVar9 ^ local_14c[1] ^ uVar10) + local_14c[iVar6 + 6];
    uVar10 = uVar10 * 0x40000000 | uVar10 >> 2;
    uVar9 = (uVar8 >> 0x1b | uVar8 * 0x20) + (local_14c[1] ^ uVar10 ^ uVar5) + local_14c[iVar6 + 7]
            + 0x6ed9eba1 + uVar9;
    uVar5 = uVar5 * 0x40000000 | uVar5 >> 2;
    iVar6 = iVar6 + 5;
  } while (iVar6 < 0x28);
  local_14c[0] = 0x28;
  do {
    local_14c[1] = ((uVar5 | uVar8) & uVar10 | uVar5 & uVar8) + (uVar9 >> 0x1b | uVar9 << 5) +
                   local_14c[local_14c[0] + 3] + -0x70e44324 + local_14c[1];
    uVar8 = uVar8 << 0x1e | uVar8 >> 2;
    uVar10 = ((uVar8 | uVar9) & uVar5 | uVar8 & uVar9) +
             ((uint)local_14c[1] >> 0x1b | local_14c[1] * 0x20) + local_14c[local_14c[0] + 4] +
             -0x70e44324 + uVar10;
    uVar9 = uVar9 << 0x1e | uVar9 >> 2;
    uVar5 = ((uVar9 | local_14c[1]) & uVar8 | uVar9 & local_14c[1]) +
            (uVar10 >> 0x1b | uVar10 * 0x20) + local_14c[local_14c[0] + 5] + -0x70e44324 + uVar5;
    local_14c[1] = local_14c[1] * 0x40000000 | (uint)local_14c[1] >> 2;
    uVar8 = ((local_14c[1] | uVar10) & uVar9 | local_14c[1] & uVar10) +
            (uVar5 >> 0x1b | uVar5 * 0x20) + local_14c[local_14c[0] + 6] + -0x70e44324 + uVar8;
    uVar10 = uVar10 * 0x40000000 | uVar10 >> 2;
    iVar6 = local_14c[0] + 7;
    local_14c[0] = local_14c[0] + 5;
    uVar9 = ((uVar10 | uVar5) & local_14c[1] | uVar10 & uVar5) + (uVar8 >> 0x1b | uVar8 * 0x20) +
            local_14c[iVar6] + -0x70e44324 + uVar9;
    uVar5 = uVar5 >> 2 | uVar5 * 0x40000000;
  } while (local_14c[0] < 0x3c);
  iVar6 = 0x3c;
  do {
    local_14c[1] = (uVar9 >> 0x1b | uVar9 << 5) + (uVar10 ^ uVar5 ^ uVar8) + local_14c[iVar6 + 3] +
                   -0x359d3e2a + local_14c[1];
    uVar8 = uVar8 << 0x1e | uVar8 >> 2;
    uVar10 = ((uint)local_14c[1] >> 0x1b | local_14c[1] * 0x20) + (uVar5 ^ uVar8 ^ uVar9) +
             local_14c[iVar6 + 4] + -0x359d3e2a + uVar10;
    uVar9 = uVar9 << 0x1e | uVar9 >> 2;
    uVar5 = (uVar10 >> 0x1b | uVar10 * 0x20) + (uVar8 ^ uVar9 ^ local_14c[1]) + local_14c[iVar6 + 5]
            + -0x359d3e2a + uVar5;
    local_14c[1] = local_14c[1] * 0x40000000 | (uint)local_14c[1] >> 2;
    uVar8 = uVar8 + 0xca62c1d6 +
            (uVar5 >> 0x1b | uVar5 * 0x20) + (uVar9 ^ local_14c[1] ^ uVar10) + local_14c[iVar6 + 6];
    uVar10 = uVar10 * 0x40000000 | uVar10 >> 2;
    uVar9 = (uVar8 >> 0x1b | uVar8 * 0x20) + (local_14c[1] ^ uVar10 ^ uVar5) + local_14c[iVar6 + 7]
            + -0x359d3e2a + uVar9;
    uVar5 = uVar5 * 0x40000000 | uVar5 >> 2;
    iVar6 = iVar6 + 5;
  } while (iVar6 < 0x50);
  *(uint *)(in_ECX + 0xc) = *(int *)(in_ECX + 0xc) + uVar5;
  *(uint *)(in_ECX + 0x10) = *(int *)(in_ECX + 0x10) + uVar10;
  *(uint *)(in_ECX + 4) = *(int *)(in_ECX + 4) + uVar9;
  *(uint *)(in_ECX + 8) = *(int *)(in_ECX + 8) + uVar8;
  *(int *)(in_ECX + 0x14) = *(int *)(in_ECX + 0x14) + local_14c[1];
  *(undefined4 *)(in_ECX + 0x60) = 0;
  return;
}

/* ---- 10063a30 SHA1::PadMessage  size=187  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void SHA1::PadMessage(void)

{
  int in_ECX;
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(in_ECX + 0x60);
  *(undefined1 *)(iVar1 + 0x20 + in_ECX) = 0x80;
  iVar2 = *(int *)(in_ECX + 0x60) + 1;
  *(int *)(in_ECX + 0x60) = iVar2;
  if (iVar1 < 0x38) {
    while (iVar2 < 0x38) {
      *(undefined1 *)(iVar2 + 0x20 + in_ECX) = 0;
      iVar2 = *(int *)(in_ECX + 0x60) + 1;
      *(int *)(in_ECX + 0x60) = iVar2;
    }
  }
  else {
    while (iVar2 < 0x40) {
      *(undefined1 *)(iVar2 + 0x20 + in_ECX) = 0;
      iVar2 = *(int *)(in_ECX + 0x60) + 1;
      *(int *)(in_ECX + 0x60) = iVar2;
    }
    ProcessMessageBlock();
    iVar1 = *(int *)(in_ECX + 0x60);
    while (iVar1 < 0x38) {
      *(undefined1 *)(in_ECX + 0x20 + *(int *)(in_ECX + 0x60)) = 0;
      iVar1 = *(int *)(in_ECX + 0x60) + 1;
      *(int *)(in_ECX + 0x60) = iVar1;
    }
  }
  *(undefined1 *)(in_ECX + 0x58) = *(undefined1 *)(in_ECX + 0x1f);
  *(undefined1 *)(in_ECX + 0x59) = *(undefined1 *)(in_ECX + 0x1e);
  *(undefined1 *)(in_ECX + 0x5b) = *(undefined1 *)(in_ECX + 0x1c);
  *(undefined1 *)(in_ECX + 0x5a) = *(undefined1 *)(in_ECX + 0x1d);
  *(undefined1 *)(in_ECX + 0x5c) = *(undefined1 *)(in_ECX + 0x1b);
  *(undefined1 *)(in_ECX + 0x5e) = *(undefined1 *)(in_ECX + 0x19);
  *(undefined1 *)(in_ECX + 0x5d) = *(undefined1 *)(in_ECX + 0x1a);
  *(undefined1 *)(in_ECX + 0x5f) = *(undefined1 *)(in_ECX + 0x18);
  ProcessMessageBlock();
  return;
}

/* ---- 10063af0 SHA1::Result  size=73  callers=4  [reversed] ----
 */
/* samp-re: reversed */

undefined4 SHA1::Result(undefined4 *param_1)

{
  int in_ECX;
  
  if (*(char *)(in_ECX + 0x65) != '\0') {
    return 0;
  }
  if (*(char *)(in_ECX + 100) == '\0') {
    PadMessage();
    *(undefined1 *)(in_ECX + 100) = 1;
  }
  *param_1 = *(undefined4 *)(in_ECX + 4);
  param_1[1] = *(undefined4 *)(in_ECX + 8);
  param_1[2] = *(undefined4 *)(in_ECX + 0xc);
  param_1[3] = *(undefined4 *)(in_ECX + 0x10);
  param_1[4] = *(undefined4 *)(in_ECX + 0x14);
  return 1;
}

/* ---- 10063b40 SHA1::Input  size=110  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void SHA1::Input(undefined1 *param_1,int param_2)

{
  int *piVar1;
  int in_ECX;
  int iVar2;
  int iVar3;
  
  if (param_2 != 0) {
    if ((*(char *)(in_ECX + 100) != '\0') || (*(char *)(in_ECX + 0x65) != '\0')) {
      *(undefined1 *)(in_ECX + 0x65) = 1;
      return;
    }
    do {
      param_2 = param_2 + -1;
      if (*(char *)(in_ECX + 0x65) != '\0') {
        return;
      }
      *(undefined1 *)(*(int *)(in_ECX + 0x60) + 0x20 + in_ECX) = *param_1;
      iVar3 = *(int *)(in_ECX + 0x60) + 1;
      iVar2 = *(int *)(in_ECX + 0x18) + 8;
      *(int *)(in_ECX + 0x60) = iVar3;
      *(int *)(in_ECX + 0x18) = iVar2;
      if (iVar2 == 0) {
        piVar1 = (int *)(in_ECX + 0x1c);
        *piVar1 = *piVar1 + 1;
        if (*piVar1 == 0) {
          *(undefined1 *)(in_ECX + 0x65) = 1;
        }
      }
      if (iVar3 == 0x40) {
        ProcessMessageBlock();
      }
      param_1 = param_1 + 1;
    } while (param_2 != 0);
  }
  return;
}

/* ---- 10063c80 CAbstractStream::CAbstractStream  size=9  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CAbstractStream::CAbstractStream(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = &PTR_ScalarDelete_100e99e4;
  return;
}

/* ---- 10063c90 CAbstractStream::~CAbstractStream  size=7  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CAbstractStream::~CAbstractStream(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = &PTR_ScalarDelete_100e99e4;
  return;
}

/* ---- 10063ca0 CAbstractStream::ReadElems  size=23  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CAbstractStream::ReadElems(undefined4 param_1,int param_2,int param_3)

{
  int *in_ECX;
  
  (**(code **)(*in_ECX + 8))(param_1,param_2 * param_3);
  return;
}

/* ---- 10063cc0 CAbstractStream::WriteElems  size=23  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CAbstractStream::WriteElems(undefined4 param_1,int param_2,int param_3)

{
  int *in_ECX;
  
  (**(code **)(*in_ECX + 0x10))(param_1,param_2 * param_3);
  return;
}

/* ---- 10063ce0 CAbstractStream::SeekSet  size=15  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CAbstractStream::SeekSet(undefined4 param_1)

{
  int *in_ECX;
  
  (**(code **)(*in_ECX + 0x18))(param_1,0);
  return;
}

/* ---- 10063cf0 CAbstractStream::ScalarDelete  size=31  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CAbstractStream::ScalarDelete(byte param_1)

{
  undefined4 *in_ECX;
  
  *in_ECX = &PTR_ScalarDelete_100e99e4;
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10063d10 CFileStream::Open  size=149  callers=1  [reversed] ----
 */
/* samp-re: reversed */

bool CFileStream::Open(undefined4 param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  int *in_ECX;
  undefined4 local_4;
  
  if (in_ECX[1] != 0) {
    (**(code **)(*in_ECX + 0x28))();
  }
  iVar1 = 0;
  local_4 = 0;
  switch(param_3) {
  case 0:
    local_4 = 0x72;
    break;
  case 1:
    local_4 = 0x2b72;
    iVar1 = 2;
    goto switchD_10063d3e_default;
  case 2:
    local_4 = 0x61;
    break;
  case 3:
    local_4 = 0x77;
    break;
  default:
    goto switchD_10063d3e_default;
  }
  iVar1 = 1;
switchD_10063d3e_default:
  if (param_2 == 0) {
    *(undefined1 *)((int)&local_4 + iVar1) = 0x74;
  }
  else if (param_2 == 1) {
    *(undefined1 *)((int)&local_4 + iVar1) = 0x62;
  }
  iVar1 = crt::fopen(param_1,&local_4);
  in_ECX[1] = iVar1;
  return iVar1 != 0;
}

/* ---- 10063dc0 CMemoryStream::CMemoryStream  size=92  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CMemoryStream::CMemoryStream(undefined4 *param_1,uint param_2,char param_3)

{
  undefined4 *puVar1;
  undefined4 *in_ECX;
  uint uVar2;
  
  *in_ECX = &PTR_ScalarDelete_100e9a04;
  *(char *)(in_ECX + 4) = param_3;
  in_ECX[2] = 0;
  in_ECX[3] = param_2;
  if (param_3 != '\0') {
    puVar1 = crt::malloc(param_2);
    in_ECX[1] = puVar1;
    for (uVar2 = param_2 >> 2; uVar2 != 0; uVar2 = uVar2 - 1) {
      *puVar1 = *param_1;
      param_1 = param_1 + 1;
      puVar1 = puVar1 + 1;
    }
    for (param_2 = param_2 & 3; param_2 != 0; param_2 = param_2 - 1) {
      *(undefined1 *)puVar1 = *(undefined1 *)param_1;
      param_1 = (undefined4 *)((int)param_1 + 1);
      puVar1 = (undefined4 *)((int)puVar1 + 1);
    }
    return;
  }
  in_ECX[1] = param_1;
  return;
}

/* ---- 10063e20 CMemoryStream::Read  size=65  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CMemoryStream::Read(undefined4 *param_1,uint param_2)

{
  int iVar1;
  int in_ECX;
  uint uVar2;
  undefined4 *puVar3;
  
  iVar1 = *(int *)(in_ECX + 8);
  if (*(uint *)(in_ECX + 0xc) < iVar1 + param_2) {
    param_2 = *(uint *)(in_ECX + 0xc) - iVar1;
  }
  puVar3 = (undefined4 *)(*(int *)(in_ECX + 4) + iVar1);
  for (uVar2 = param_2 >> 2; uVar2 != 0; uVar2 = uVar2 - 1) {
    *param_1 = *puVar3;
    puVar3 = puVar3 + 1;
    param_1 = param_1 + 1;
  }
  for (uVar2 = param_2 & 3; uVar2 != 0; uVar2 = uVar2 - 1) {
    *(undefined1 *)param_1 = *(undefined1 *)puVar3;
    puVar3 = (undefined4 *)((int)puVar3 + 1);
    param_1 = (undefined4 *)((int)param_1 + 1);
  }
  *(uint *)(in_ECX + 8) = *(int *)(in_ECX + 8) + param_2;
  return;
}

/* ---- 10063e70 CMemoryStream::Write  size=65  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CMemoryStream::Write(undefined4 *param_1,uint param_2)

{
  int iVar1;
  int in_ECX;
  uint uVar2;
  undefined4 *puVar3;
  
  iVar1 = *(int *)(in_ECX + 8);
  if (*(uint *)(in_ECX + 0xc) < iVar1 + param_2) {
    param_2 = *(uint *)(in_ECX + 0xc) - iVar1;
  }
  puVar3 = (undefined4 *)(*(int *)(in_ECX + 4) + iVar1);
  for (uVar2 = param_2 >> 2; uVar2 != 0; uVar2 = uVar2 - 1) {
    *puVar3 = *param_1;
    param_1 = param_1 + 1;
    puVar3 = puVar3 + 1;
  }
  for (uVar2 = param_2 & 3; uVar2 != 0; uVar2 = uVar2 - 1) {
    *(undefined1 *)puVar3 = *(undefined1 *)param_1;
    param_1 = (undefined4 *)((int)param_1 + 1);
    puVar3 = (undefined4 *)((int)puVar3 + 1);
  }
  *(uint *)(in_ECX + 8) = *(int *)(in_ECX + 8) + param_2;
  return;
}

/* ---- 10063ec0 CMemoryStream::Seek  size=56  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CMemoryStream::Seek(int param_1,int param_2)

{
  int in_ECX;
  
  if (param_2 != 0) {
    if (param_2 == 1) {
      param_1 = *(int *)(in_ECX + 8) + param_1;
    }
    else {
      if (param_2 != 2) goto LAB_10063eea;
      param_1 = *(int *)(in_ECX + 0xc) + param_1;
    }
  }
  *(int *)(in_ECX + 8) = param_1;
LAB_10063eea:
  if (*(uint *)(in_ECX + 0xc) < *(uint *)(in_ECX + 8)) {
    *(uint *)(in_ECX + 8) = *(uint *)(in_ECX + 0xc);
  }
  return;
}

/* ---- 10063f00 CMemoryStream::Tell  size=4  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CMemoryStream::Tell(void)

{
  int in_ECX;
  
  return *(undefined4 *)(in_ECX + 8);
}

/* ---- 10063f10 CMemoryStream::ScalarDelete  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CMemoryStream::ScalarDelete(byte param_1)

{
  void *in_ECX;
  
  ~CMemoryStream();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10063f30 CMemoryStream::~CMemoryStream  size=40  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CMemoryStream::~CMemoryStream(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = &PTR_ScalarDelete_100e9a04;
  if ((*(char *)(in_ECX + 4) != '\0') && ((void *)in_ECX[1] != (void *)0x0)) {
    crt::free((void *)in_ECX[1]);
  }
  *in_ECX = &PTR_ScalarDelete_100e99e4;
  return;
}

/* ---- 10063f60 CArchiveHeader::CArchiveHeader  size=13  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CArchiveHeader::CArchiveHeader(void)

{
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 0x100) = 0x78;
  return;
}

/* ---- 10063f70 CArchiveHeader::GetSize  size=11  callers=0  [reversed] ----
 */
/* samp-re: reversed */

int CArchiveHeader::GetSize(void)

{
  int in_ECX;
  
  return *(int *)(in_ECX + 0x100) * 2 + 0x10;
}

/* ---- 10063f80 CArchiveHeader::IsValid  size=43  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CArchiveHeader::IsValid(void)

{
  int in_ECX;
  
  if (((*(uint *)(in_ECX + 0xf8) & 0xfffff) == 0x83433) &&
     ((*(uint *)(in_ECX + 0xf8) & 0x700000) == 0x200000)) {
    return 1;
  }
  return 0;
}

/* ---- 10063fb0 CArchiveHeader::Decode  size=21  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CArchiveHeader::Decode(void)

{
  int in_ECX;
  
  *(uint *)(in_ECX + 0xf8) = *(uint *)(in_ECX + 0xf8) ^ *(uint *)(in_ECX + 0xfc);
  return;
}

/* ---- 10063fd0 CArchiveHeader::Read  size=48  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CArchiveHeader::Read(int *param_1)

{
  int in_ECX;
  
  (**(code **)(*param_1 + 8))();
  (**(code **)(*param_1 + 8))(in_ECX + 0xf8,8);
  return;
}

/* ---- 10064000 CEntryNode::CEntryNode  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CEntryNode::CEntryNode(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = 0;
  in_ECX[1] = 0;
  in_ECX[2] = 0;
  in_ECX[3] = 0;
  return;
}

/* ---- 10064010 CEntryNode::CEntryNodeWith  size=22  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CEntryNode::CEntryNodeWith(undefined4 param_1)

{
  undefined4 *in_ECX;
  
  *in_ECX = param_1;
  in_ECX[1] = 0;
  in_ECX[2] = 0;
  in_ECX[3] = 0;
  return;
}

/* ---- 10064030 CEntryNode::Insert  size=143  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CEntryNode::Insert(uint *param_1)

{
  int *piVar1;
  int *in_ECX;
  int *piVar2;
  
  if (*in_ECX != 0) {
    piVar2 = in_ECX;
    do {
      if (*param_1 < *(uint *)*piVar2) {
        in_ECX = (int *)piVar2[1];
        if (in_ECX == (int *)0x0) {
          piVar1 = crt::New(0x10);
          if (piVar1 != (int *)0x0) {
            piVar1[1] = 0;
            piVar1[2] = 0;
            piVar1[3] = 0;
            *piVar1 = (int)param_1;
            piVar2[1] = (int)piVar1;
            return;
          }
          piVar2[1] = 0;
          return;
        }
      }
      else {
        in_ECX = (int *)piVar2[2];
        if (in_ECX == (int *)0x0) {
          piVar1 = crt::New(0x10);
          if (piVar1 != (int *)0x0) {
            piVar1[1] = 0;
            piVar1[2] = 0;
            piVar1[3] = 0;
            *piVar1 = (int)param_1;
            piVar2[2] = (int)piVar1;
            return;
          }
          piVar2[2] = 0;
          return;
        }
      }
      piVar2 = in_ECX;
    } while (*in_ECX != 0);
  }
  *in_ECX = (int)param_1;
  return;
}

/* ---- 100640c0 CEntryNode::Find  size=44  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CEntryNode::Find(uint param_1)

{
  uint uVar1;
  undefined4 *in_ECX;
  
  uVar1 = *(uint *)*in_ECX;
  if (param_1 != uVar1) {
    while( true ) {
      if (param_1 < uVar1) {
        in_ECX = (undefined4 *)in_ECX[1];
      }
      else {
        in_ECX = (undefined4 *)in_ECX[2];
      }
      if (in_ECX == (undefined4 *)0x0) break;
      uVar1 = *(uint *)*in_ECX;
      if (param_1 == uVar1) {
        return;
      }
    }
  }
  return;
}

/* ---- 100640f0 CEntryNode::ScalarDelete  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CEntryNode::ScalarDelete(byte param_1)

{
  void *in_ECX;
  
  ~CEntryNode();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10064110 CArchiveFS::HashName  size=534  callers=1  [reversed] ----
 */
/* samp-re: reversed */

uint CArchiveFS::HashName(byte *param_1)

{
  int iVar1;
  byte bVar2;
  byte *pbVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  
  pbVar3 = param_1;
  do {
    bVar2 = *pbVar3;
    pbVar3 = pbVar3 + 1;
  } while (bVar2 != 0);
  uVar4 = (int)pbVar3 - (int)(param_1 + 1);
  uVar8 = (DAT_10102778 ^ 0x3d3e7) << 0xd | (DAT_10102778 ^ 0xc107ffff) >> 0x13;
  uVar7 = 0x12345678;
  pbVar3 = param_1;
  uVar6 = uVar4;
  uVar5 = uVar8;
  if (0xb < uVar4) {
    param_1 = (byte *)(uVar4 / 0xc);
    do {
      iVar1 = pbVar3[4] + uVar5 + (uint)*(uint3 *)(pbVar3 + 5) * 0x100;
      uVar5 = pbVar3[8] + uVar7 + (uint)*(uint3 *)(pbVar3 + 9) * 0x100;
      uVar8 = ((*(int *)pbVar3 - uVar5) - iVar1) + uVar8 ^ uVar5 >> 0xd;
      uVar9 = (iVar1 - uVar5) - uVar8 ^ uVar8 << 8;
      uVar7 = (uVar5 - uVar9) - uVar8 ^ uVar9 >> 0xd;
      uVar5 = (uVar8 - uVar7) - uVar9 ^ uVar7 >> 0xc;
      uVar9 = (uVar9 - uVar7) - uVar5 ^ uVar5 << 0x10;
      uVar7 = (uVar7 - uVar9) - uVar5 ^ uVar9 >> 5;
      uVar8 = (uVar5 - uVar7) - uVar9 ^ uVar7 >> 3;
      uVar5 = (uVar9 - uVar7) - uVar8 ^ uVar8 << 10;
      uVar7 = (uVar7 - uVar5) - uVar8 ^ uVar5 >> 0xf;
      pbVar3 = pbVar3 + 0xc;
      uVar6 = uVar6 - 0xc;
      param_1 = (byte *)((int)param_1 - 1);
    } while (param_1 != (byte *)0x0);
  }
  uVar7 = uVar7 + uVar4;
  switch(uVar6) {
  case 0xb:
    uVar7 = uVar7 + (uint)pbVar3[10] * 0x1000000;
  case 10:
    uVar7 = uVar7 + (uint)pbVar3[9] * 0x10000;
  case 9:
    uVar7 = uVar7 + (uint)pbVar3[8] * 0x100;
  case 8:
    uVar5 = uVar5 + (uint)pbVar3[7] * 0x1000000;
  case 7:
    uVar5 = uVar5 + (uint)pbVar3[6] * 0x10000;
  case 6:
    uVar5 = uVar5 + (uint)pbVar3[5] * 0x100;
  case 5:
    uVar5 = uVar5 + pbVar3[4];
  case 4:
    uVar8 = uVar8 + (uint)pbVar3[3] * 0x1000000;
  case 3:
    uVar8 = uVar8 + (uint)pbVar3[2] * 0x10000;
  case 2:
    uVar8 = uVar8 + (uint)pbVar3[1] * 0x100;
  case 1:
    uVar8 = uVar8 + *pbVar3;
  default:
    uVar6 = (uVar8 - uVar7) - uVar5 ^ uVar7 >> 0xd;
    uVar4 = (uVar5 - uVar7) - uVar6 ^ uVar6 << 8;
    uVar5 = (uVar7 - uVar4) - uVar6 ^ uVar4 >> 0xd;
    uVar6 = (uVar6 - uVar5) - uVar4 ^ uVar5 >> 0xc;
    uVar4 = (uVar4 - uVar5) - uVar6 ^ uVar6 << 0x10;
    uVar5 = (uVar5 - uVar4) - uVar6 ^ uVar4 >> 5;
    uVar6 = (uVar6 - uVar5) - uVar4 ^ uVar5 >> 3;
    uVar4 = (uVar4 - uVar5) - uVar6 ^ uVar6 << 10;
    return (uVar5 - uVar4) - uVar6 ^ uVar4 >> 0xf;
  }
}

/* ---- 10064360 CArchiveFS::LoadEntries  size=600  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CArchiveFS::LoadEntries(void)

{
  uint uVar1;
  void *pvVar2;
  uint uVar3;
  int iVar4;
  int in_ECX;
  uint uVar5;
  undefined1 local_4c [8];
  void *local_44 [3];
  void *local_38;
  int local_30;
  void *pvStack_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_100e4058;
  pvStack_14 = ExceptionList;
  ExceptionList = &pvStack_14;
  CCryptoContext::CCryptoContext();
  local_c = 0;
  CKey::CKey(local_4c);
  local_c._0_1_ = 1;
  CHasher::CHasher(local_4c);
  local_c._0_1_ = 2;
  CSignature::CSignature();
  local_c._0_1_ = 3;
  CXTEA::CXTEA();
  local_c = CONCAT31(local_c._1_3_,4);
  pvVar2 = crt::New(0x80);
  local_44[0] = pvVar2;
  (**(code **)(**(int **)(in_ECX + 0x14) + 0x18))(0xffffff80,2);
  uVar3 = (**(code **)(**(int **)(in_ECX + 0x14) + 0x1c))();
  (**(code **)(**(int **)(in_ECX + 0x14) + 8))(pvVar2,0x80);
  (**(code **)(**(int **)(in_ECX + 0x14) + 0x14))(*(int *)(in_ECX + 0x119) * 2 + 0x10);
  pvVar2 = crt::New(0x2800);
  uVar5 = *(int *)(in_ECX + 0x119) * 2 + 0x10;
  while (uVar5 < uVar3) {
    iVar4 = (**(code **)(**(int **)(in_ECX + 0x14) + 8))(pvVar2,0x2800);
    uVar1 = iVar4 + uVar5;
    if (uVar3 < uVar1) {
      iVar4 = uVar3 - uVar5;
    }
    CHasher::AddData(iVar4,pvVar2);
    uVar5 = uVar1;
  }
  crt::Delete(pvVar2);
  CKey::Import(0x94,&DAT_100e9940,0xaa);
  CSignature::Set(0x80,&stack0xfffffffc);
  iVar4 = CSignature::Verify(&stack0xffffffac,local_44);
  crt::Delete(&stack0xfffffffc);
  *(int *)(in_ECX + 0x92d) = -iVar4;
  (**(code **)(**(int **)(in_ECX + 0x14) + 0x14))(uVar3 + *(int *)(in_ECX + 0x931) * -8);
  (**(code **)(**(int **)(in_ECX + 0x14) + 0x1c))();
  iVar4 = in_ECX + 0x11d;
  (**(code **)(**(int **)(in_ECX + 0x14) + 4))(iVar4,8,*(undefined4 *)(in_ECX + 0x931));
  (**(code **)(**(int **)(in_ECX + 0x14) + 0x1c))();
  CXTEA::SetKey(&DAT_100e99d4,0xaa);
  CXTEA::Decrypt(*(int *)(in_ECX + 0x931) << 3,iVar4);
  uVar5 = 0;
  if (*(int *)(in_ECX + 0x931) != 0) {
    do {
      CEntryNode::Insert(iVar4);
      uVar5 = uVar5 + 1;
      iVar4 = iVar4 + 8;
    } while (uVar5 < *(uint *)(in_ECX + 0x931));
  }
  *(undefined1 *)(in_ECX + 0x18) = 1;
  local_30._0_1_ = 3;
  FUN_10065340();
  local_30._0_1_ = 2;
  CSignature::~CSignature();
  local_30._0_1_ = 1;
  CHasher::~CHasher();
  local_30 = (uint)local_30._1_3_ << 8;
  CKey::~CKey();
  local_30 = 0xffffffff;
  CCryptoContext::~CCryptoContext();
  ExceptionList = local_38;
  return;
}

/* ---- 100645c0 CArchiveFS::OpenMemory  size=221  callers=0  [reversed] ----
 */
/* samp-re: reversed */

uint CArchiveFS::OpenMemory(undefined4 *param_1,uint param_2)

{
  int *piVar1;
  undefined4 *puVar2;
  int *in_ECX;
  uint uVar3;
  
  if (*(char *)((int)in_ECX + 0x13) != '\0') {
    (**(code **)(*in_ECX + 8))();
  }
  piVar1 = crt::New(0x11);
  if (piVar1 == (int *)0x0) {
    piVar1 = (int *)0x0;
  }
  else {
    *piVar1 = (int)&PTR_ScalarDelete_100e9a04;
    *(undefined1 *)(piVar1 + 4) = 1;
    piVar1[2] = 0;
    piVar1[3] = param_2;
    puVar2 = crt::malloc(param_2);
    uVar3 = param_2 >> 2;
    piVar1[1] = (int)puVar2;
    for (; uVar3 != 0; uVar3 = uVar3 - 1) {
      *puVar2 = *param_1;
      param_1 = param_1 + 1;
      puVar2 = puVar2 + 1;
    }
    for (param_2 = param_2 & 3; param_2 != 0; param_2 = param_2 - 1) {
      *(undefined1 *)puVar2 = *(undefined1 *)param_1;
      param_1 = (undefined4 *)((int)param_1 + 1);
      puVar2 = (undefined4 *)((int)puVar2 + 1);
    }
  }
  in_ECX[5] = (int)piVar1;
  (**(code **)(*piVar1 + 8))((int)in_ECX + 0x19,*(int *)((int)in_ECX + 0x119) * 2 + 8);
  (**(code **)(*piVar1 + 8))((int)in_ECX + 0x111,8);
  *(uint *)((int)in_ECX + 0x111) = *(uint *)((int)in_ECX + 0x111) ^ *(uint *)((int)in_ECX + 0x115);
  *(undefined1 *)((int)in_ECX + 0x13) = 1;
  if (((*(uint *)((int)in_ECX + 0x111) & 0xfffff) == 0x83433) &&
     ((*(uint *)((int)in_ECX + 0x111) & 0x700000) == 0x200000)) {
    return 0x83401;
  }
  uVar3 = (**(code **)(*in_ECX + 8))();
  return uVar3 & 0xffffff00;
}

/* ---- 100646a0 CArchiveFS::Unload  size=40  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CArchiveFS::Unload(void)

{
  int in_ECX;
  
  if (*(char *)(in_ECX + 0x13) != '\0') {
    if (*(undefined4 **)(in_ECX + 0x14) != (undefined4 *)0x0) {
      (**(code **)**(undefined4 **)(in_ECX + 0x14))(1);
    }
    *(undefined4 *)(in_ECX + 0x14) = 0;
    *(undefined1 *)(in_ECX + 0x13) = 0;
    *(undefined1 *)(in_ECX + 0x18) = 0;
  }
  return;
}

/* ---- 100646d0 CArchiveFS::FindFile  size=117  callers=0  [reversed] ----
 */
/* samp-re: reversed */

int * CArchiveFS::FindFile(uint param_1)

{
  uint *puVar1;
  int iVar2;
  int *piVar3;
  int in_ECX;
  
  if (*(char *)(in_ECX + 0x18) == '\0') {
    LoadEntries();
  }
  piVar3 = (int *)(in_ECX + 0x91d);
  if (param_1 != **(uint **)(in_ECX + 0x91d)) {
    if (param_1 < **(uint **)(in_ECX + 0x91d)) {
      iVar2 = *(int *)(in_ECX + 0x921);
    }
    else {
      iVar2 = *(int *)(in_ECX + 0x925);
    }
    if (iVar2 == 0) {
      return (int *)0xffffffff;
    }
    piVar3 = (int *)CEntryNode::Find(param_1);
  }
  if ((piVar3 != (int *)0x0) &&
     (puVar1 = (uint *)*piVar3,
     puVar1 != (uint *)(in_ECX + 0x11d +
                       ((*(uint *)(in_ECX + 0x92d) & *puVar1 ^ (puVar1[1] ^ 0x1000000) >> 0x13) &
                       0xff) * 8))) {
    return piVar3;
  }
  return (int *)0xffffffff;
}

/* ---- 10064750 CArchiveFS::FindFileByName  size=87  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CArchiveFS::FindFileByName(char *param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int *in_ECX;
  char acStack_104 [260];
  
  if ((char)in_ECX[6] == '\0') {
    LoadEntries();
  }
  iVar2 = -(int)param_1;
  do {
    cVar1 = *param_1;
    param_1[(int)(acStack_104 + iVar2)] = cVar1;
    param_1 = param_1 + 1;
  } while (cVar1 != '\0');
  crt::strlwr(acStack_104);
  uVar3 = HashName(acStack_104);
  (**(code **)(*in_ECX + 0x1c))(uVar3);
  return;
}

/* ---- 100647b0 CArchiveFS::GetFileSize  size=58  callers=0  [reversed] ----
 */
/* samp-re: reversed */

uint CArchiveFS::GetFileSize(int *param_1)

{
  uint uVar1;
  int in_ECX;
  
  uVar1 = ((uint *)*param_1)[1];
  return (((uVar1 ^ 0x3d3e7) & 0x7ffff) << 5 | (uVar1 ^ 0xc7ffffff) >> 0x1b) ^
         (*(uint *)(in_ECX + 0x92d) & *(uint *)*param_1) >> 8;
}

/* ---- 100647f0 CArchiveFS::GetFileData  size=486  callers=0  [reversed] ----
 */
/* samp-re: reversed */

int CArchiveFS::GetFileData(int *param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  void *pvVar4;
  int in_ECX;
  uint unaff_EBX;
  uint uVar5;
  void *pvStack_10;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e4078;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  CXTEA::CXTEA();
  uVar5 = ((uint *)*param_1)[1];
  iVar1 = param_1[3];
  uVar5 = ((uVar5 ^ 0x3d3e7) << 0xd | (uVar5 ^ 0xc107ffff) >> 0x13) ^
          *(uint *)*param_1 & *(uint *)(in_ECX + 0x92d);
  local_4 = 0;
  if (iVar1 != 0) {
    local_4 = 0xffffffff;
    FUN_10065340();
    ExceptionList = local_c;
    return iVar1;
  }
  uVar2 = uVar5 >> 8;
  uVar3 = uVar2;
  if ((uVar2 & 0x7ff) != 0) {
    uVar3 = uVar2 + (0x800 - (uVar2 & 0x7ff));
  }
  pvVar4 = crt::New(uVar3);
  param_1[3] = (int)pvVar4;
  iVar1 = *(int *)(in_ECX + 0x119) * 2 + 0x10;
  while ((uVar5 & 0xff) != (*(uint *)(in_ECX + 0x115) >> 5 & 0xff)) {
    uVar3 = *(uint *)(in_ECX + 0x121 + (uVar5 & 0xff) * 8);
    uVar5 = ((uVar3 ^ 0x3d3e7) << 0xd | (uVar3 ^ 0xc107ffff) >> 0x13) ^
            *(uint *)(in_ECX + 0x92d) & *(uint *)(in_ECX + 0x11d + (uVar5 & 0xff) * 8);
    uVar3 = uVar5 >> 8;
    if ((uVar3 & 0x7ff) != 0) {
      uVar3 = uVar3 + (0x800 - (uVar3 & 0x7ff));
    }
    iVar1 = iVar1 + uVar3;
  }
  (**(code **)(**(int **)(in_ECX + 0x14) + 0x14))(iVar1);
  CXTEA::SetKey(uVar2 % (*(int *)(in_ECX + 0x931) * 8 - 0x10U) + 0x11d + in_ECX,0);
  if (unaff_EBX != 0) {
    uVar5 = 0;
    do {
      (**(code **)(**(int **)(in_ECX + 0x14) + 8))(param_1[3] + uVar5,0x800);
      CXTEA::Decrypt(0x800,param_1[3] + uVar5);
      uVar5 = uVar5 + 0x800;
    } while (uVar5 < unaff_EBX);
  }
  iVar1 = param_1[3];
  puStack_8 = (undefined1 *)0xffffffff;
  FUN_10065340();
  ExceptionList = pvStack_10;
  return iVar1;
}

/* ---- 100649e0 CArchiveFS::FreeFileData  size=32  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CArchiveFS::FreeFileData(int param_1)

{
  if (*(void **)(param_1 + 0xc) != (void *)0x0) {
    crt::Delete(*(void **)(param_1 + 0xc));
    *(undefined4 *)(param_1 + 0xc) = 0;
  }
  return;
}

/* ---- 10064a00 CFileStream::CFileStream  size=86  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CFileStream::CFileStream(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e4098;
  local_c = ExceptionList;
  local_4 = 0;
  ExceptionList = &local_c;
  in_ECX[1] = 0;
  *in_ECX = &PTR_ScalarDelete_100e9a24;
  Open(param_1,param_2,param_3);
  ExceptionList = local_c;
  return;
}

/* ---- 10064a60 CFileStream::IsOpen  size=11  callers=0  [reversed] ----
 */
/* samp-re: reversed */

bool CFileStream::IsOpen(void)

{
  int in_ECX;
  
  return *(int *)(in_ECX + 4) != 0;
}

/* ---- 10064a70 CFileStream::Close  size=28  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CFileStream::Close(void)

{
  int in_ECX;
  
  if (*(FILE **)(in_ECX + 4) != (FILE *)0x0) {
    crt::fclose(*(FILE **)(in_ECX + 4));
    *(undefined4 *)(in_ECX + 4) = 0;
  }
  return;
}

/* ---- 10064a90 CFileStream::Read  size=27  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CFileStream::Read(void *param_1,size_t param_2)

{
  int in_ECX;
  
  crt::fread(param_1,1,param_2,*(FILE **)(in_ECX + 4));
  return;
}

/* ---- 10064ab0 CFileStream::ReadElems  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CFileStream::ReadElems(void *param_1,size_t param_2,size_t param_3)

{
  int in_ECX;
  
  crt::fread(param_1,param_2,param_3,*(FILE **)(in_ECX + 4));
  return;
}

/* ---- 10064ad0 CFileStream::Write  size=27  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CFileStream::Write(void *param_1,size_t param_2)

{
  int in_ECX;
  
  crt::fwrite(param_1,1,param_2,*(FILE **)(in_ECX + 4));
  return;
}

/* ---- 10064af0 CFileStream::WriteElems  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CFileStream::WriteElems(void *param_1,size_t param_2,size_t param_3)

{
  int in_ECX;
  
  crt::fwrite(param_1,param_2,param_3,*(FILE **)(in_ECX + 4));
  return;
}

/* ---- 10064b10 CFileStream::Seek  size=25  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CFileStream::Seek(long param_1,int param_2)

{
  int in_ECX;
  
  crt::fseek(*(FILE **)(in_ECX + 4),param_1,param_2);
  return;
}

/* ---- 10064b30 CFileStream::Tell  size=13  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CFileStream::Tell(void)

{
  int in_ECX;
  
  crt::ftell(*(FILE **)(in_ECX + 4));
  return;
}

/* ---- 10064b40 CFileStream::ScalarDelete  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CFileStream::ScalarDelete(byte param_1)

{
  void *in_ECX;
  
  ~CFileStream();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10064b60 CFileStream::~CFileStream  size=40  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CFileStream::~CFileStream(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = &PTR_ScalarDelete_100e9a24;
  if ((FILE *)in_ECX[1] != (FILE *)0x0) {
    crt::fclose((FILE *)in_ECX[1]);
    in_ECX[1] = 0;
  }
  *in_ECX = &PTR_ScalarDelete_100e99e4;
  return;
}

/* ---- 10064b90 CEntryNode::~CEntryNode  size=69  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CEntryNode::~CEntryNode(void)

{
  void *pvVar1;
  int in_ECX;
  
  pvVar1 = *(void **)(in_ECX + 4);
  if (pvVar1 != (void *)0x0) {
    ~CEntryNode();
    crt::Delete(pvVar1);
  }
  pvVar1 = *(void **)(in_ECX + 8);
  if (pvVar1 != (void *)0x0) {
    ~CEntryNode();
    crt::Delete(pvVar1);
  }
  if (*(void **)(in_ECX + 0xc) != (void *)0x0) {
    crt::Delete(*(void **)(in_ECX + 0xc));
  }
  return;
}

/* ---- 10064be0 CArchiveFS::CArchiveFS  size=70  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CArchiveFS::CArchiveFS(void)

{
  undefined4 *in_ECX;
  
  CArchiveSAA2::CArchiveSAA2();
  *in_ECX = &PTR_ScalarDelete_100e9a50;
  *(undefined4 *)((int)in_ECX + 0x119) = 0x78;
  *(undefined4 *)((int)in_ECX + 0x91d) = 0;
  *(undefined4 *)((int)in_ECX + 0x921) = 0;
  *(undefined4 *)((int)in_ECX + 0x925) = 0;
  *(undefined4 *)((int)in_ECX + 0x929) = 0;
  *(undefined1 *)((int)in_ECX + 0x13) = 0;
  *(undefined1 *)(in_ECX + 6) = 0;
  *(undefined4 *)((int)in_ECX + 0x931) = 0x100;
  return;
}

/* ---- 10064c30 CArchiveFS::CArchiveFSEx  size=82  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CArchiveFS::CArchiveFSEx(undefined4 param_1,undefined4 param_2)

{
  undefined4 *in_ECX;
  
  CArchiveSAA2::CArchiveSAA2();
  *in_ECX = &PTR_ScalarDelete_100e9a50;
  *(undefined4 *)((int)in_ECX + 0x119) = 0x78;
  *(undefined4 *)((int)in_ECX + 0x91d) = 0;
  *(undefined4 *)((int)in_ECX + 0x921) = 0;
  *(undefined4 *)((int)in_ECX + 0x925) = 0;
  *(undefined4 *)((int)in_ECX + 0x929) = 0;
  *(undefined1 *)((int)in_ECX + 0x13) = 0;
  *(undefined1 *)(in_ECX + 6) = 0;
  *(undefined4 *)((int)in_ECX + 0x931) = param_1;
  *(undefined4 *)((int)in_ECX + 0x119) = param_2;
  return;
}

/* ---- 10064c90 CArchiveFS::~CArchiveFS  size=147  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CArchiveFS::~CArchiveFS(void)

{
  void *pvVar1;
  undefined4 *in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e40b8;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  *in_ECX = &PTR_ScalarDelete_100e9a50;
  pvVar1 = *(void **)((int)in_ECX + 0x921);
  local_4 = 0;
  if (pvVar1 != (void *)0x0) {
    CEntryNode::~CEntryNode();
    crt::Delete(pvVar1);
  }
  pvVar1 = *(void **)((int)in_ECX + 0x925);
  if (pvVar1 != (void *)0x0) {
    CEntryNode::~CEntryNode();
    crt::Delete(pvVar1);
  }
  if (*(void **)((int)in_ECX + 0x929) != (void *)0x0) {
    crt::Delete(*(void **)((int)in_ECX + 0x929));
  }
  local_4 = 0xffffffff;
  CArchiveSAA2::~CArchiveSAA2();
  ExceptionList = local_c;
  return;
}

/* ---- 10064d30 CArchiveFS::Open  size=239  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CArchiveFS::Open(undefined4 param_1)

{
  void *pvVar1;
  int *in_ECX;
  void *unaff_EDI;
  int *piVar2;
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_100e40db;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  if (*(char *)((int)in_ECX + 0x13) != '\0') {
    ExceptionList = &pvStack_c;
    (**(code **)(*in_ECX + 8))();
  }
  pvVar1 = crt::New(8);
  piVar2 = (int *)0x0;
  uStack_4 = 0;
  if (pvVar1 != (void *)0x0) {
    piVar2 = (int *)CFileStream::CFileStream(param_1,1,0);
  }
  in_ECX[5] = (int)piVar2;
  uStack_4 = 0xffffffff;
  (**(code **)(*piVar2 + 8))((int)in_ECX + 0x19,*(int *)((int)in_ECX + 0x119) * 2 + 8);
  (**(code **)(*piVar2 + 8))((int)in_ECX + 0x111,8);
  *(uint *)((int)in_ECX + 0x111) = *(uint *)((int)in_ECX + 0x111) ^ *(uint *)((int)in_ECX + 0x115);
  *(undefined1 *)((int)in_ECX + 0x13) = 1;
  if (((*(uint *)((int)in_ECX + 0x111) & 0xfffff) == 0x83433) &&
     ((*(uint *)((int)in_ECX + 0x111) & 0x700000) == 0x200000)) {
    ExceptionList = unaff_EDI;
    return 1;
  }
  (**(code **)(*in_ECX + 8))();
  ExceptionList = unaff_EDI;
  return 0;
}

/* ---- 10064e20 CArchiveFS::ScalarDelete  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CArchiveFS::ScalarDelete(byte param_1)

{
  void *in_ECX;
  
  ~CArchiveFS();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10064e40 CCryptoContext::CCryptoContext  size=102  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CCryptoContext::CCryptoContext(void)

{
  int iVar1;
  undefined *puStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined *puStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  uStack_c = 0;
  uStack_10 = DAT_1010277c;
  uStack_14 = DAT_1012e240;
  puStack_18 = PTR_DAT_10102780;
  uStack_20 = 0x10064e60;
  iVar1 = crypt::AcquireContext();
  if (iVar1 == 0) {
    uStack_20 = 8;
    uStack_24 = DAT_1010277c;
    uStack_28 = DAT_1012e240;
    puStack_2c = PTR_DAT_10102780;
    iVar1 = crypt::AcquireContext();
    if (iVar1 == 0) {
      puStack_2c = (undefined *)0x1;
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(&puStack_2c,&DAT_100fb700);
    }
  }
  _DAT_1012e23c = _DAT_1012e23c + 1;
  return;
}

/* ---- 10064eb0 CCryptoContext::~CCryptoContext  size=51  callers=2  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CCryptoContext::~CCryptoContext(void)

{
  undefined4 *in_ECX;
  
  crypt::ReleaseContext(*in_ECX,0);
  _DAT_1012e23c = _DAT_1012e23c + -1;
  if (_DAT_1012e23c == 0) {
    crypt::AcquireContext();
  }
  return;
}

/* ---- 10064ef0 CCryptoContext::GetProvider  size=3  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CCryptoContext::GetProvider(void)

{
  undefined4 *in_ECX;
  
  return *in_ECX;
}

/* ---- 10064f00 archive::ResolveCryptFn  size=128  callers=8  [reversed] ----
 */
/* samp-re: reversed */

void archive::ResolveCryptFn(char *param_1)

{
  char cVar1;
  LPCSTR lpModuleName;
  char *pcVar2;
  uint uVar3;
  byte *lpProcName;
  byte *pbVar4;
  HMODULE hModule;
  
  lpModuleName = crt::New(9);
  builtin_memcpy(lpModuleName,"advapi32",9);
  pcVar2 = param_1;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  uVar3 = (int)pcVar2 - (int)(param_1 + 1);
  lpProcName = crt::New(uVar3);
  if (uVar3 != 0) {
    pbVar4 = lpProcName;
    do {
      *pbVar4 = pbVar4[(int)param_1 - (int)lpProcName] ^ 0x55;
      pbVar4 = pbVar4 + 1;
      uVar3 = uVar3 - 1;
    } while (uVar3 != 0);
  }
  hModule = GetModuleHandleA(lpModuleName);
  GetProcAddress(hModule,(LPCSTR)lpProcName);
  return;
}

/* ---- 10064f80 crypt::AcquireContext  size=36  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void crypt::AcquireContext(void)

{
  if (DAT_1012e248 == (code *)0x0) {
    DAT_1012e248 = (code *)archive::ResolveCryptFn(&DAT_100e9a88);
  }
                    /* WARNING: Could not recover jumptable at 0x10064fa2. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_1012e248)();
  return;
}

/* ---- 10064fb0 crypt::ReleaseContext  size=36  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void crypt::ReleaseContext(void)

{
  if (DAT_1012e24c == (code *)0x0) {
    DAT_1012e24c = (code *)archive::ResolveCryptFn(&DAT_100e9aa0);
  }
                    /* WARNING: Could not recover jumptable at 0x10064fd2. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_1012e24c)();
  return;
}

/* ---- 10064fe0 crypt::CreateHash  size=36  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void crypt::CreateHash(void)

{
  if (DAT_1012e250 == (code *)0x0) {
    DAT_1012e250 = (code *)archive::ResolveCryptFn(&DAT_100e9ab8);
  }
                    /* WARNING: Could not recover jumptable at 0x10065002. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_1012e250)();
  return;
}

/* ---- 10065010 crypt::DestroyHash  size=36  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void crypt::DestroyHash(void)

{
  if (DAT_1012e254 == (code *)0x0) {
    DAT_1012e254 = (code *)archive::ResolveCryptFn(&DAT_100e9ac8);
  }
                    /* WARNING: Could not recover jumptable at 0x10065032. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_1012e254)();
  return;
}

/* ---- 10065040 crypt::HashData  size=36  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void crypt::HashData(void)

{
  if (DAT_1012e258 == (code *)0x0) {
    DAT_1012e258 = (code *)archive::ResolveCryptFn(&DAT_100e9ae0);
  }
                    /* WARNING: Could not recover jumptable at 0x10065062. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_1012e258)();
  return;
}

/* ---- 10065070 crypt::DestroyKey  size=36  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void crypt::DestroyKey(void)

{
  if (DAT_1012e25c == (code *)0x0) {
    DAT_1012e25c = (code *)archive::ResolveCryptFn(&DAT_100e9af0);
  }
                    /* WARNING: Could not recover jumptable at 0x10065092. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_1012e25c)();
  return;
}

/* ---- 100650a0 crypt::ImportKey  size=36  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void crypt::ImportKey(void)

{
  if (DAT_1012e260 == (code *)0x0) {
    DAT_1012e260 = (code *)archive::ResolveCryptFn(&DAT_100e9b00);
  }
                    /* WARNING: Could not recover jumptable at 0x100650c2. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_1012e260)();
  return;
}

/* ---- 100650d0 crypt::VerifySignature  size=36  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void crypt::VerifySignature(void)

{
  if (DAT_1012e264 == (code *)0x0) {
    DAT_1012e264 = (code *)archive::ResolveCryptFn(&DAT_100e9b10);
  }
                    /* WARNING: Could not recover jumptable at 0x100650f2. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_1012e264)();
  return;
}

/* ---- 10065100 CHasher::CHasher  size=39  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CHasher::CHasher(undefined4 param_1)

{
  undefined4 uVar1;
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 4) = param_1;
  uVar1 = CCryptoContext::GetProvider();
  crypt::CreateHash(uVar1,DAT_10102790,0,0);
  return;
}

/* ---- 10065130 CHasher::~CHasher  size=9  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CHasher::~CHasher(void)

{
  undefined4 *in_ECX;
  
  crypt::DestroyHash(*in_ECX);
  return;
}

/* ---- 10065140 CHasher::AddData  size=23  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CHasher::AddData(undefined4 param_1,undefined4 param_2)

{
  undefined4 *in_ECX;
  
  crypt::HashData(*in_ECX,param_2,param_1,0);
  return;
}

/* ---- 10065160 CHasher::GetHandle  size=3  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CHasher::GetHandle(void)

{
  undefined4 *in_ECX;
  
  return *in_ECX;
}

/* ---- 10065170 CKey::CKey  size=18  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CKey::CKey(undefined4 param_1)

{
  undefined4 *in_ECX;
  
  in_ECX[1] = param_1;
  *in_ECX = 0;
  return;
}

/* ---- 10065190 CKey::Release  size=19  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CKey::Release(void)

{
  undefined4 *in_ECX;
  
  crypt::DestroyKey(*in_ECX);
  *in_ECX = 0;
  return;
}

/* ---- 100651b0 CKey::Import  size=115  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CKey::Import(uint param_1,byte *param_2,byte param_3)

{
  byte *_Memory;
  byte *pbVar1;
  undefined4 uVar2;
  undefined4 in_ECX;
  uint uVar3;
  
  _Memory = param_2;
  if ((param_3 != 0) && (_Memory = crt::New(param_1), param_1 != 0)) {
    pbVar1 = _Memory;
    uVar3 = param_1;
    do {
      *pbVar1 = pbVar1[(int)param_2 - (int)_Memory] ^ param_3;
      pbVar1 = pbVar1 + 1;
      uVar3 = uVar3 - 1;
    } while (uVar3 != 0);
  }
  uVar2 = CCryptoContext::GetProvider();
  crypt::ImportKey(uVar2,_Memory,param_1,0,0,in_ECX);
  if (param_3 != 0) {
    crt::Delete(_Memory);
  }
  return;
}

/* ---- 10065230 CKey::GetHandle  size=3  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CKey::GetHandle(void)

{
  undefined4 *in_ECX;
  
  return *in_ECX;
}

/* ---- 10065240 CKey::~CKey  size=11  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CKey::~CKey(void)

{
  int *in_ECX;
  
  if (*in_ECX != 0) {
    Release();
    return;
  }
  return;
}

/* ---- 10065250 CSignature::CSignature  size=16  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CSignature::CSignature(void)

{
  undefined4 *in_ECX;
  
  in_ECX[1] = 0;
  *in_ECX = 0;
  return;
}

/* ---- 10065260 CSignature::~CSignature  size=14  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CSignature::~CSignature(void)

{
  undefined4 *in_ECX;
  
  if ((void *)*in_ECX != (void *)0x0) {
    crt::Delete((void *)*in_ECX);
  }
  return;
}

/* ---- 10065270 CSignature::Set  size=65  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CSignature::Set(uint param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  undefined4 *in_ECX;
  uint uVar2;
  uint uVar3;
  
  if ((void *)*in_ECX != (void *)0x0) {
    crt::Delete((void *)*in_ECX);
  }
  in_ECX[1] = param_1;
  puVar1 = crt::New(param_1);
  uVar3 = in_ECX[1];
  *in_ECX = puVar1;
  for (uVar2 = uVar3 >> 2; uVar2 != 0; uVar2 = uVar2 - 1) {
    *puVar1 = *param_2;
    param_2 = param_2 + 1;
    puVar1 = puVar1 + 1;
  }
  for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
    *(undefined1 *)puVar1 = *(undefined1 *)param_2;
    param_2 = (undefined4 *)((int)param_2 + 1);
    puVar1 = (undefined4 *)((int)puVar1 + 1);
  }
  return;
}

/* ---- 100652c0 CSignature::Verify  size=47  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CSignature::Verify(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 *in_ECX;
  
  uVar1 = CHasher::GetHandle();
  uVar2 = CKey::GetHandle();
  crypt::VerifySignature(uVar1,*in_ECX,in_ECX[1],uVar2,0,1);
  return;
}

/* ---- 100652f0 CXTEA::CXTEA  size=74  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CXTEA::CXTEA(void)

{
  if (DAT_1012e26c == 0) {
    DAT_1010279c = (DAT_1010279c ^ 0x3d3e7) << 0xd | (DAT_1010279c ^ 0xc107ffff) >> 0x13;
    DAT_1012e268 = DAT_10102798 * DAT_1010279c;
    DAT_1012e26c = 1;
  }
  return;
}

/* ---- 10065340 FUN_10065340  size=1  callers=4  [todo] ----
 */
void FUN_10065340(void)

{
  return;
}

/* ---- 10065350 CXTEA::SetKey  size=52  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CXTEA::SetKey(undefined4 *param_1,byte param_2)

{
  uint uVar1;
  undefined4 *in_ECX;
  
  *in_ECX = *param_1;
  in_ECX[1] = param_1[1];
  in_ECX[2] = param_1[2];
  in_ECX[3] = param_1[3];
  if (param_2 != 0) {
    uVar1 = 0;
    do {
      *(byte *)(uVar1 + (int)in_ECX) = *(byte *)(uVar1 + (int)in_ECX) ^ param_2;
      uVar1 = uVar1 + 1;
    } while (uVar1 < 0x10);
  }
  return;
}

/* ---- 10065390 CXTEA::DecryptBlock  size=184  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CXTEA::DecryptBlock(uint *param_1,uint *param_2)

{
  uint uVar1;
  uint uVar2;
  uint *puVar3;
  uint uVar4;
  uint *in_ECX;
  uint uVar5;
  
  puVar3 = param_1;
  uVar1 = *param_1;
  uVar2 = *param_2;
  param_1 = (uint *)0x0;
  uVar4 = DAT_1012e268;
  if (DAT_10102798 != 0) {
    do {
      uVar5 = *puVar3;
      uVar5 = *param_2 - ((uVar5 >> 5 ^ uVar5 << 4) + uVar5 ^ in_ECX[uVar4 >> 0xb & 3] + uVar4);
      *param_2 = uVar5;
      uVar4 = uVar4 - DAT_1010279c;
      *puVar3 = *puVar3 - ((uVar5 >> 5 ^ uVar5 * 0x10) + uVar5 ^ in_ECX[uVar4 & 3] + uVar4);
      param_1 = (uint *)((int)param_1 + 1);
    } while (param_1 < DAT_10102798);
  }
  in_ECX[1] = in_ECX[1] ^ uVar2;
  in_ECX[2] = in_ECX[2] ^ uVar1;
  *in_ECX = *in_ECX ^ uVar1;
  in_ECX[3] = in_ECX[3] ^ uVar2;
  return;
}

/* ---- 10065450 CXTEA::Decrypt  size=56  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CXTEA::Decrypt(uint param_1,int param_2)

{
  int iVar1;
  
  if (param_1 >> 2 != 0) {
    iVar1 = ((param_1 >> 2) - 1 >> 1) + 1;
    do {
      DecryptBlock(param_2,param_2 + 4);
      param_2 = param_2 + 8;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return;
}

/* ---- 10065490 CConfig::FreeAll  size=56  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CConfig::FreeAll(void)

{
  int in_ECX;
  int iVar1;
  int *piVar2;
  undefined4 *puVar3;
  
  piVar2 = (int *)(in_ECX + 0x7a00);
  puVar3 = (undefined4 *)(in_ECX + 0x39);
  iVar1 = 0x200;
  do {
    if ((*piVar2 != 0) && ((void *)*puVar3 != (void *)0x0)) {
      crt::free((void *)*puVar3);
    }
    *piVar2 = 0;
    piVar2 = piVar2 + 1;
    puVar3 = (undefined4 *)((int)puVar3 + 0x3d);
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  return;
}

/* ---- 100654d0 CConfig::RecalcCount  size=80  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CConfig::RecalcCount(void)

{
  int iVar1;
  int iVar2;
  int in_ECX;
  int *piVar3;
  int iVar4;
  
  iVar4 = 0;
  piVar3 = (int *)(in_ECX + 0x7a04);
  iVar2 = 2;
  do {
    if (piVar3[-1] != 0) {
      iVar4 = iVar2 + -2;
    }
    if (*piVar3 != 0) {
      iVar4 = iVar2 + -1;
    }
    if (piVar3[1] != 0) {
      iVar4 = iVar2;
    }
    if (piVar3[2] != 0) {
      iVar4 = iVar2 + 1;
    }
    iVar1 = iVar2 + 2;
    piVar3 = piVar3 + 4;
    iVar2 = iVar2 + 4;
  } while (iVar1 < 0x200);
  *(int *)(in_ECX + 0x8305) = iVar4 + 1;
  return;
}

/* ---- 10065520 CConfig::FindEntry  size=146  callers=9  [reversed] ----
 */
/* samp-re: reversed */

int CConfig::FindEntry(byte *param_1)

{
  byte *pbVar1;
  byte bVar2;
  byte *in_ECX;
  byte *pbVar3;
  int iVar4;
  byte *pbVar5;
  byte *pbVar6;
  int iVar7;
  bool bVar8;
  
  crt::strlwr((char *)param_1);
  pbVar1 = in_ECX + 0x8305;
  iVar7 = 0;
  if (0 < *(int *)pbVar1) {
    pbVar5 = in_ECX + 0x7a00;
    do {
      pbVar3 = param_1;
      pbVar6 = in_ECX;
      if (*(int *)pbVar5 != 0) {
        do {
          bVar2 = *pbVar3;
          bVar8 = bVar2 < *pbVar6;
          if (bVar2 != *pbVar6) {
LAB_10065584:
            iVar4 = (1 - (uint)bVar8) - (uint)(bVar8 != 0);
            goto LAB_10065589;
          }
          if (bVar2 == 0) break;
          bVar2 = pbVar3[1];
          bVar8 = bVar2 < pbVar6[1];
          if (bVar2 != pbVar6[1]) goto LAB_10065584;
          pbVar3 = pbVar3 + 2;
          pbVar6 = pbVar6 + 2;
        } while (bVar2 != 0);
        iVar4 = 0;
LAB_10065589:
        if (iVar4 == 0) {
          return iVar7;
        }
      }
      iVar7 = iVar7 + 1;
      pbVar5 = pbVar5 + 4;
      in_ECX = in_ECX + 0x3d;
    } while (iVar7 < *(int *)pbVar1);
  }
  return -1;
}

/* ---- 100655c0 CConfig::IsValueSet  size=18  callers=2  [reversed] ----
 */
/* samp-re: reversed */

bool CConfig::IsValueSet(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = FindEntry(param_1);
  return -1 < iVar1;
}

/* ---- 100655e0 CConfig::AddEntry  size=190  callers=3  [reversed] ----
 */
/* samp-re: reversed */

int CConfig::AddEntry(char *param_1)

{
  char cVar1;
  int *piVar2;
  char *pcVar3;
  int in_ECX;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar4 = 0;
  piVar2 = (int *)(in_ECX + 0x7a04);
  iVar6 = 0;
  do {
    if (piVar2[-1] == 0) break;
    if (*piVar2 == 0) {
      iVar6 = iVar6 + 1;
      break;
    }
    if (piVar2[1] == 0) {
      iVar6 = iVar6 + 2;
      break;
    }
    if (piVar2[2] == 0) {
      iVar6 = iVar6 + 3;
      break;
    }
    iVar4 = iVar4 + 4;
    piVar2 = piVar2 + 4;
    iVar6 = iVar6 + 4;
  } while (iVar4 < 0x200);
  if (iVar6 == 0x200) {
    return -1;
  }
  pcVar3 = param_1;
  do {
    cVar1 = *pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '\0');
  if ((uint)((int)pcVar3 - (int)(param_1 + 1)) < 0x29) {
    crt::strlwr(param_1);
    iVar4 = iVar6 * 0x3d + in_ECX;
    iVar5 = iVar4 - (int)param_1;
    do {
      cVar1 = *param_1;
      param_1[iVar5] = cVar1;
      param_1 = param_1 + 1;
    } while (cVar1 != '\0');
    *(undefined4 *)(iVar4 + 0x29) = 0;
    *(undefined4 *)(iVar4 + 0x2d) = 0;
    *(undefined4 *)(in_ECX + 0x7a00 + iVar6 * 4) = 1;
    RecalcCount();
    return iVar6;
  }
  return -1;
}

/* ---- 100656a0 CConfig::GetIntValue  size=44  callers=14  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CConfig::GetIntValue(undefined4 param_1)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = FindEntry(param_1);
  if ((-1 < iVar1) && (*(int *)(iVar1 * 0x3d + 0x2d + in_ECX) == 1)) {
    return *(undefined4 *)(iVar1 * 0x3d + in_ECX + 0x31);
  }
  return 0;
}

/* ---- 100656d0 CConfig::GetStringValue  size=44  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CConfig::GetStringValue(undefined4 param_1)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = FindEntry(param_1);
  if ((-1 < iVar1) && (*(int *)(iVar1 * 0x3d + 0x2d + in_ECX) == 2)) {
    return *(undefined4 *)(iVar1 * 0x3d + in_ECX + 0x39);
  }
  return 0;
}

/* ---- 10065700 CConfig::GetFloatValue  size=48  callers=0  [reversed] ----
 */
/* samp-re: reversed */

float10 CConfig::GetFloatValue(undefined4 param_1)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = FindEntry(param_1);
  if ((-1 < iVar1) && (*(int *)(iVar1 * 0x3d + 0x2d + in_ECX) == 3)) {
    return (float10)*(float *)(iVar1 * 0x3d + in_ECX + 0x35);
  }
  return (float10)0.0;
}

/* ---- 10065730 CConfig::RemoveEntry  size=92  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CConfig::RemoveEntry(undefined4 param_1)

{
  void *_Memory;
  int iVar1;
  int in_ECX;
  int iVar2;
  undefined4 *puVar3;
  
  iVar1 = FindEntry(param_1);
  if (iVar1 < 0) {
    return 0;
  }
  _Memory = *(void **)(iVar1 * 0x3d + 0x39 + in_ECX);
  if (_Memory != (void *)0x0) {
    crt::free(_Memory);
  }
  puVar3 = (undefined4 *)(iVar1 * 0x3d + in_ECX);
  for (iVar2 = 0xf; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  *(undefined1 *)puVar3 = 0;
  *(undefined4 *)(in_ECX + 0x7a00 + iVar1 * 4) = 0;
  RecalcCount();
  return 1;
}

/* ---- 10065790 CConfig::GetValueType  size=34  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CConfig::GetValueType(undefined4 param_1)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = FindEntry(param_1);
  if (iVar1 < 0) {
    return 0;
  }
  return *(undefined4 *)(iVar1 * 0x3d + 0x2d + in_ECX);
}

/* ---- 100657c0 CConfig::GetEntry  size=39  callers=0  [reversed] ----
 */
/* samp-re: reversed */

int CConfig::GetEntry(int param_1)

{
  int in_ECX;
  
  if (((-1 < param_1) && (param_1 < 0x200)) && (*(int *)(in_ECX + 0x7a00 + param_1 * 4) != 0)) {
    return param_1 * 0x3d + in_ECX;
  }
  return 0;
}

/* ---- 100657f0 CConfig::DetectValueType  size=102  callers=1  [reversed] ----
 */
/* samp-re: reversed */

char CConfig::DetectValueType(char *param_1)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  
  if (param_1 != (char *)0x0) {
    pcVar2 = param_1;
    do {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    if (pcVar2 != param_1 + 1) {
      pcVar2 = param_1;
      if (*param_1 == '\"') {
        do {
          pcVar3 = pcVar2;
          pcVar2 = pcVar3 + 1;
        } while (*pcVar3 != '\0');
        if (pcVar3[-1] == '\"') {
          return '\x02';
        }
      }
      pcVar2 = _strchr(param_1,0x2e);
      return (-(pcVar2 != (char *)0x0) & 2U) + 1;
    }
  }
  return '\0';
}

