/*
 * Module: net/MenuPool (own)
 * Range: 0x10007AE0-0x10008000
 * Notes: CMenuPool ctor 0x10007AE0, dtor 0x10007E50, Process 0x10007E90
 * Functions: 8
 */

/* ---- 10007ae0 CMenuPool::CMenuPool  size=39  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CMenuPool::CMenuPool(void)

{
  undefined4 *in_ECX;
  undefined4 *puVar1;
  int iVar2;
  
  iVar2 = 0x80;
  puVar1 = in_ECX;
  do {
    puVar1[0x80] = 0;
    *puVar1 = 0;
    puVar1 = puVar1 + 1;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  *(undefined1 *)(in_ECX + 0x100) = 0x80;
  return;
}

/* ---- 10007b30 CMenuPool::New  size=193  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int CMenuPool::New(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                  undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8)

{
  void *pvVar1;
  int iVar2;
  int in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0a0b;
  local_c = ExceptionList;
  param_1 = param_1 & 0xff;
  pvVar1 = *(void **)(in_ECX + param_1 * 4);
  ExceptionList = &local_c;
  if (pvVar1 != (void *)0x0) {
    ExceptionList = &local_c;
    crt::Delete(pvVar1);
    *(undefined4 *)(in_ECX + param_1 * 4) = 0;
  }
  *(undefined4 *)(in_ECX + 0x200 + param_1 * 4) = 0;
  pvVar1 = crt::New(0x3b8);
  local_4 = 0;
  if (pvVar1 != (void *)0x0) {
    iVar2 = CMenu::Construct(param_2,param_3,param_4,param_5,param_6,param_7,param_8);
    if (iVar2 != 0) {
      *(undefined4 *)(in_ECX + 0x200 + param_1 * 4) = 1;
      *(int *)(in_ECX + param_1 * 4) = iVar2;
      ExceptionList = local_c;
      return iVar2;
    }
  }
  ExceptionList = local_c;
  return 0;
}

/* ---- 10007c00 CMenuPool::Delete  size=71  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CMenuPool::Delete(byte param_1)

{
  void *_Memory;
  int in_ECX;
  uint uVar1;
  
  uVar1 = (uint)param_1;
  if ((*(int *)(in_ECX + 0x200 + uVar1 * 4) != 0) &&
     (_Memory = *(void **)(in_ECX + uVar1 * 4), _Memory != (void *)0x0)) {
    *(undefined4 *)(in_ECX + 0x200 + uVar1 * 4) = 0;
    crt::Delete(_Memory);
    *(undefined4 *)(in_ECX + uVar1 * 4) = 0;
    return 1;
  }
  return 0;
}

/* ---- 10007c50 CMenuPool::ShowMenu  size=82  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CMenuPool::ShowMenu(byte param_1)

{
  int in_ECX;
  
  if (((param_1 < 0x80) && (*(int *)(in_ECX + 0x200 + (uint)param_1 * 4) != 0)) &&
     (*(int *)(in_ECX + (uint)param_1 * 4) != 0)) {
    if (*(char *)(in_ECX + 0x400) != -0x80) {
      CMenu::Hide();
    }
    CMenu::Show();
    *(byte *)(in_ECX + 0x400) = param_1;
    *(undefined1 *)(in_ECX + 0x401) = 0;
  }
  return;
}

/* ---- 10007cb0 CMenuPool::HideMenu  size=59  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CMenuPool::HideMenu(byte param_1)

{
  int in_ECX;
  
  if ((((param_1 < 0x80) && (*(char *)(in_ECX + 0x400) != -0x80)) &&
      (*(int *)(in_ECX + 0x200 + (uint)param_1 * 4) != 0)) &&
     (*(int *)(in_ECX + (uint)param_1 * 4) != 0)) {
    CMenu::Hide();
    *(undefined1 *)(in_ECX + 0x400) = 0x80;
  }
  return;
}

/* ---- 10007cf0 CMenuPool::GetTextPointer  size=343  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CMenuPool::GetTextPointer(byte *param_1)

{
  byte bVar1;
  undefined4 uVar2;
  byte *pbVar3;
  int in_ECX;
  int iVar4;
  byte bVar5;
  byte *pbVar6;
  bool bVar7;
  
  if ((*(byte *)(in_ECX + 0x400) == 0x80) ||
     (*(int *)(in_ECX + (uint)*(byte *)(in_ECX + 0x400) * 4) == 0)) {
    return 0;
  }
  iVar4 = 4;
  bVar7 = true;
  pbVar6 = param_1;
  pbVar3 = &DAT_100e594c;
  do {
    if (iVar4 == 0) break;
    iVar4 = iVar4 + -1;
    bVar7 = *pbVar6 == *pbVar3;
    pbVar6 = pbVar6 + 1;
    pbVar3 = pbVar3 + 1;
  } while (bVar7);
  if (bVar7) {
    uVar2 = CMenu::GetTitle();
    return uVar2;
  }
  iVar4 = 4;
  bVar7 = true;
  pbVar6 = param_1;
  pbVar3 = &DAT_100e5948;
  do {
    if (iVar4 == 0) break;
    iVar4 = iVar4 + -1;
    bVar7 = *pbVar6 == *pbVar3;
    pbVar6 = pbVar6 + 1;
    pbVar3 = pbVar3 + 1;
  } while (bVar7);
  if (bVar7) {
    uVar2 = CMenu::GetColumnTitle();
    return uVar2;
  }
  iVar4 = 4;
  bVar7 = true;
  pbVar6 = param_1;
  pbVar3 = &DAT_100e5944;
  do {
    if (iVar4 == 0) break;
    iVar4 = iVar4 + -1;
    bVar7 = *pbVar6 == *pbVar3;
    pbVar6 = pbVar6 + 1;
    pbVar3 = pbVar3 + 1;
  } while (bVar7);
  if (bVar7) {
    uVar2 = CMenu::GetColumnTitle();
    return uVar2;
  }
  bVar5 = 0;
  do {
    pbVar6 = &DAT_100fe0cc + (uint)bVar5 * 0x40;
    pbVar3 = param_1;
    do {
      bVar1 = *pbVar3;
      bVar7 = bVar1 < *pbVar6;
      if (bVar1 != *pbVar6) {
LAB_10007dc4:
        iVar4 = (1 - (uint)bVar7) - (uint)(bVar7 != 0);
        goto LAB_10007dc9;
      }
      if (bVar1 == 0) break;
      bVar1 = pbVar3[1];
      bVar7 = bVar1 < pbVar6[1];
      if (bVar1 != pbVar6[1]) goto LAB_10007dc4;
      pbVar3 = pbVar3 + 2;
      pbVar6 = pbVar6 + 2;
    } while (bVar1 != 0);
    iVar4 = 0;
LAB_10007dc9:
    if (iVar4 == 0) {
      uVar2 = CMenu::GetItem(0,bVar5);
      return uVar2;
    }
    pbVar6 = &DAT_100fe0ec + (uint)bVar5 * 0x40;
    pbVar3 = param_1;
    do {
      bVar1 = *pbVar3;
      bVar7 = bVar1 < *pbVar6;
      if (bVar1 != *pbVar6) {
LAB_10007df9:
        iVar4 = (1 - (uint)bVar7) - (uint)(bVar7 != 0);
        goto LAB_10007dfe;
      }
      if (bVar1 == 0) break;
      bVar1 = pbVar3[1];
      bVar7 = bVar1 < pbVar6[1];
      if (bVar1 != pbVar6[1]) goto LAB_10007df9;
      pbVar3 = pbVar3 + 2;
      pbVar6 = pbVar6 + 2;
    } while (bVar1 != 0);
    iVar4 = 0;
LAB_10007dfe:
    if (iVar4 == 0) {
      uVar2 = CMenu::GetItem(1,bVar5);
      return uVar2;
    }
    bVar5 = bVar5 + 1;
    if (0xb < bVar5) {
      return 0;
    }
  } while( true );
}

/* ---- 10007e50 CMenuPool::~CMenuPool  size=62  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CMenuPool::~CMenuPool(void)

{
  undefined4 *in_ECX;
  int iVar1;
  
  if (*(char *)(in_ECX + 0x100) != -0x80) {
    CMenu::Hide();
  }
  iVar1 = 0x80;
  do {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::Delete((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX = in_ECX + 1;
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  return;
}

/* ---- 10007e90 CMenuPool::Process  size=343  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CMenuPool::Process(void)

{
  int *piVar1;
  int iVar2;
  int in_ECX;
  char local_124 [4];
  undefined1 local_120 [252];
  void *pvStack_24;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e0a2b;
  local_c = ExceptionList;
  if (*(char *)(in_ECX + 0x400) != -0x80) {
    ExceptionList = &local_c;
    iVar2 = game::GetPadState();
    piVar1 = *(int **)(g_pNetGame + 0x2c);
    if ((*(short *)(iVar2 + 0x20) == 0) || (*(short *)(iVar2 + 0x50) != 0)) {
      if ((*(short *)(iVar2 + 0x1e) != 0) && (*(short *)(iVar2 + 0x4e) == 0)) {
        *(undefined1 *)(in_ECX + 0x401) = 1;
        (**(code **)(*piVar1 + 100))(&DAT_100e5950,0,1,8,0,0);
        ExceptionList = pvStack_24;
        return;
      }
      if (*(char *)(in_ECX + 0x401) != '\0') {
        HideMenu(*(undefined1 *)(in_ECX + 0x400));
        *(undefined1 *)(in_ECX + 0x401) = 0;
        ExceptionList = local_c;
        return;
      }
    }
    else {
      local_124[0] = CMenu::GetSelectedRow();
      if (local_124[0] != -1) {
        *(undefined1 *)(in_ECX + 0x401) = 1;
        BitStream::BitStream();
        local_4 = 0;
        BitStream::WriteBits(local_124,8,1);
        (**(code **)(*piVar1 + 100))(&DAT_100e5954,local_120,1,8,0,0);
        local_4 = 0xffffffff;
        BitStream::~BitStream();
      }
    }
  }
  ExceptionList = local_c;
  return;
}

