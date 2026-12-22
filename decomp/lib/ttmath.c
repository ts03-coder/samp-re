/*
 * Module: lib/ttmath (lib)
 * Range: 0x10057F00-0x1005F900
 * Notes: c:\\sampcvs\\main\\ttmath\\ttmathuint*.h, RTTI ttmath::*
 * Functions: 85
 */

/* ---- 10057f00 std::runtime_error::runtime_error  size=95  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void std::runtime_error::runtime_error(undefined4 param_1)

{
  undefined4 *in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e3ed8;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  ExceptionConstruct();
  *in_ECX = &PTR_ScalarDelete_100e9380;
  in_ECX[8] = 0;
  in_ECX[9] = 0xf;
  local_4 = 0;
  *(undefined1 *)(in_ECX + 4) = 0;
  string::assign_substr(param_1,0,0xffffffff);
  ExceptionList = local_c;
  return;
}

/* ---- 10057f60 std::string::string(char)  size=57  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void std::string::string_char_(char *param_1)

{
  char cVar1;
  char *pcVar2;
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 0x18) = 0xf;
  *(undefined4 *)(in_ECX + 0x14) = 0;
  *(undefined1 *)(in_ECX + 4) = 0;
  pcVar2 = param_1;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  assign(param_1,(int)pcVar2 - (int)(param_1 + 1));
  return;
}

/* ---- 10057fa0 FUN_10057fa0  size=144  callers=0  [library] ----
 * strings: 'reference error'
 */
void FUN_10057fa0(undefined4 param_1,undefined4 param_2)

{
  undefined4 *in_ECX;
  undefined1 local_28 [4];
  void *local_24;
  undefined4 local_14;
  uint local_10;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e3ef8;
  local_c = ExceptionList;
  local_10 = 0xf;
  local_14 = 0;
  local_24 = (void *)((uint)local_24 & 0xffffff00);
  ExceptionList = &local_c;
  std::string::assign("reference error",0xf);
  local_4 = 0;
  std::logic_error::logic_error(local_28);
  if (0xf < local_10) {
    crt::Delete(local_24);
  }
  in_ECX[0xb] = param_2;
  in_ECX[10] = param_1;
  *in_ECX = &PTR_FUN_100e9388;
  ExceptionList = local_c;
  return;
}

/* ---- 10058030 FUN_10058030  size=30  callers=0  [library] ----
 */
void FUN_10058030(byte param_1)

{
  void *in_ECX;
  
  FUN_10058050();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10058050 FUN_10058050  size=50  callers=1  [library] ----
 */
void FUN_10058050(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = &PTR_ScalarDelete_100f0228;
  if (0xf < (uint)in_ECX[9]) {
    crt::Delete((void *)in_ECX[4]);
  }
  in_ECX[9] = 0xf;
  in_ECX[8] = 0;
  *(undefined1 *)(in_ECX + 4) = 0;
  ExceptionDestruct(in_ECX);
  return;
}

/* ---- 10058090 ttmath::RuntimeError::RuntimeError  size=144  callers=46  [reversed] ----
 * strings: 'internal error'
 */
/* samp-re: reversed */

void ttmath::RuntimeError::RuntimeError(undefined4 param_1,undefined4 param_2)

{
  undefined4 *in_ECX;
  undefined1 local_28 [4];
  void *local_24;
  undefined4 local_14;
  uint local_10;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e3f18;
  local_c = ExceptionList;
  local_10 = 0xf;
  local_14 = 0;
  local_24 = (void *)((uint)local_24 & 0xffffff00);
  ExceptionList = &local_c;
  std::string::assign("internal error",0xe);
  local_4 = 0;
  std::runtime_error::runtime_error(local_28);
  if (0xf < local_10) {
    crt::Delete(local_24);
  }
  in_ECX[0xb] = param_2;
  in_ECX[10] = param_1;
  *in_ECX = &PTR_ScalarDelete_100e93a0;
  ExceptionList = local_c;
  return;
}

/* ---- 10058120 ttmath::RuntimeError::ScalarDelete  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void ttmath::RuntimeError::ScalarDelete(byte param_1)

{
  void *in_ECX;
  
  ~RuntimeError();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10058140 ttmath::RuntimeError::~RuntimeError  size=50  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void ttmath::RuntimeError::~RuntimeError(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = &PTR_ScalarDelete_100e9380;
  if (0xf < (uint)in_ECX[9]) {
    crt::Delete((void *)in_ECX[4]);
  }
  in_ECX[9] = 0xf;
  in_ECX[8] = 0;
  *(undefined1 *)(in_ECX + 4) = 0;
  ExceptionDestruct(in_ECX);
  return;
}

/* ---- 10058180 FUN_10058180  size=37  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'
 */
void FUN_10058180(void)

{
  undefined1 local_30 [48];
  
  ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0xdb4);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_30,&DAT_100fb47c);
}

/* ---- 100581b0 FUN_100581b0  size=101  callers=0  [library] ----
 */
void FUN_100581b0(exception *param_1)

{
  undefined4 *in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e3f38;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  ExceptionCopy(in_ECX,param_1);
  *in_ECX = &PTR_ScalarDelete_100e9380;
  in_ECX[9] = 0xf;
  in_ECX[8] = 0;
  local_4 = 0;
  *(undefined1 *)(in_ECX + 4) = 0;
  std::string::assign_substr(param_1 + 0xc,0,0xffffffff);
  ExceptionList = local_c;
  return;
}

/* ---- 10058220 FUN_10058220  size=37  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'
 */
void FUN_10058220(void)

{
  undefined1 local_30 [48];
  
  ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0xdb5);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_30,&DAT_100fb47c);
}

/* ---- 10058290 ttmath::UInt<100>::AddInt  size=111  callers=1  [reversed] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h'
 */
/* samp-re: reversed */

undefined8 ttmath::UInt<100>::AddInt(uint param_1,uint param_2)

{
  uint *puVar1;
  int in_ECX;
  int iVar2;
  undefined4 in_EDX;
  bool bVar3;
  undefined1 local_40 [52];
  undefined4 local_c;
  
  local_c = 100;
  if (99 < param_2) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h",0xe8);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_40,&DAT_100fb47c);
  }
  iVar2 = 100 - param_2;
  do {
    puVar1 = (uint *)(in_ECX + param_2 * 4);
    bVar3 = CARRY4(*puVar1,param_1);
    *puVar1 = *puVar1 + param_1;
    if (!bVar3) break;
    param_1 = 1;
    param_2 = param_2 + 1;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  return CONCAT44(in_EDX,(uint)bVar3);
}

/* ---- 10058300 ttmath::UInt<100>::AddTwoInts  size=119  callers=2  [reversed] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h'
 */
/* samp-re: reversed */

undefined8 ttmath::UInt<100>::AddTwoInts(uint param_1,uint param_2,uint param_3)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int in_ECX;
  int iVar5;
  undefined4 in_EDX;
  bool bVar6;
  undefined1 local_40 [52];
  undefined4 local_c;
  
  local_c = 100;
  if (0x62 < param_3) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h",0x159);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_40,&DAT_100fb47c);
  }
  puVar1 = (uint *)(in_ECX + param_3 * 4);
  bVar6 = CARRY4(*puVar1,param_2);
  *puVar1 = *puVar1 + param_2;
  iVar5 = 99 - param_3;
  do {
    param_3 = param_3 + 1;
    puVar1 = (uint *)(in_ECX + param_3 * 4);
    uVar3 = (uint)bVar6;
    uVar2 = *puVar1;
    uVar4 = *puVar1 + param_1;
    bVar6 = CARRY4(uVar2,param_1) || CARRY4(uVar4,uVar3);
    *puVar1 = uVar4 + uVar3;
    if (!CARRY4(uVar2,param_1) && !CARRY4(uVar4,uVar3)) break;
    param_1 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  return CONCAT44(in_EDX,(uint)bVar6);
}

/* ---- 10058380 FUN_10058380  size=153  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h'
 */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

ulonglong FUN_10058380(uint param_1,int param_2)

{
  uint *puVar1;
  byte bVar2;
  uint uVar3;
  int in_ECX;
  undefined4 in_EDX;
  uint uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  undefined1 local_3c [56];
  
  if ((param_1 != 0) && (param_1 < 0x20)) {
    iVar7 = 100;
    uVar4 = 0xffffffff >> (0x20 - (byte)param_1 & 0x1f);
    iVar5 = 0;
    uVar6 = 0;
    if (param_2 != 0) {
      uVar6 = uVar4;
    }
    do {
      puVar1 = (uint *)(in_ECX + iVar5 * 4);
      bVar2 = (byte)param_1 & 0x1f;
      *puVar1 = *puVar1 << bVar2 | *puVar1 >> 0x20 - bVar2;
      uVar3 = *(uint *)(in_ECX + iVar5 * 4) & uVar4;
      puVar1 = (uint *)(in_ECX + iVar5 * 4);
      *puVar1 = *puVar1 ^ uVar3;
      puVar1 = (uint *)(in_ECX + iVar5 * 4);
      *puVar1 = *puVar1 | uVar6;
      iVar5 = iVar5 + 1;
      iVar7 = iVar7 + -1;
      uVar6 = uVar3;
    } while (iVar7 != 0);
    return CONCAT44(in_EDX,uVar3) & 0xffffffff00000001;
  }
  ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h",0x424);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_3c,&DAT_100fb47c);
}

/* ---- 10058420 ttmath::DivTwoWords  size=92  callers=1  [reversed] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h'
 */
/* samp-re: reversed */

void ttmath::DivTwoWords(undefined4 param_1,undefined4 param_2,uint param_3,undefined4 *param_4,
                        undefined4 *param_5)

{
  undefined1 local_30 [48];
  
  if (param_3 == 0) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h",0x613);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  *param_4 = (int)(CONCAT44(param_1,param_2) / (ulonglong)param_3);
  *param_5 = (int)(CONCAT44(param_1,param_2) % (ulonglong)param_3);
  return;
}

/* ---- 10058480 ttmath::UInt<200>::AddTwoInts  size=122  callers=1  [reversed] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h'
 */
/* samp-re: reversed */

undefined8 ttmath::UInt<200>::AddTwoInts(uint param_1,uint param_2,uint param_3)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int in_ECX;
  int iVar5;
  undefined4 in_EDX;
  bool bVar6;
  undefined1 local_40 [52];
  undefined4 local_c;
  
  local_c = 200;
  if (0xc6 < param_3) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h",0x159);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_40,&DAT_100fb47c);
  }
  puVar1 = (uint *)(in_ECX + param_3 * 4);
  bVar6 = CARRY4(*puVar1,param_2);
  *puVar1 = *puVar1 + param_2;
  iVar5 = 199 - param_3;
  do {
    param_3 = param_3 + 1;
    puVar1 = (uint *)(in_ECX + param_3 * 4);
    uVar3 = (uint)bVar6;
    uVar2 = *puVar1;
    uVar4 = *puVar1 + param_1;
    bVar6 = CARRY4(uVar2,param_1) || CARRY4(uVar4,uVar3);
    *puVar1 = uVar4 + uVar3;
    if (!CARRY4(uVar2,param_1) && !CARRY4(uVar4,uVar3)) break;
    param_1 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  return CONCAT44(in_EDX,(uint)bVar6);
}

/* ---- 10058500 ttmath::AddVector  size=128  callers=23  [reversed] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h'
 */
/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* samp-re: reversed */

undefined8 ttmath::AddVector(int param_1,int param_2,uint param_3,uint param_4,int param_5)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  undefined4 in_EDX;
  int iVar6;
  bool bVar7;
  undefined1 local_38 [52];
  
  if (param_4 <= param_3) {
    iVar5 = param_3 - param_4;
    bVar7 = false;
    iVar6 = 0;
    do {
      uVar2 = *(uint *)(param_1 + iVar6 * 4);
      puVar1 = (uint *)(param_2 + iVar6 * 4);
      uVar3 = (uint)bVar7;
      uVar4 = uVar2 + *puVar1;
      bVar7 = CARRY4(uVar2,*puVar1) || CARRY4(uVar4,uVar3);
      *(uint *)(param_5 + iVar6 * 4) = uVar4 + uVar3;
      iVar6 = iVar6 + 1;
      param_4 = param_4 - 1;
    } while (param_4 != 0);
    for (; iVar5 != 0; iVar5 = iVar5 + -1) {
      uVar2 = *(uint *)(param_1 + iVar6 * 4);
      uVar3 = (uint)bVar7;
      bVar7 = CARRY4(uVar2,uVar3);
      *(uint *)(param_5 + iVar6 * 4) = uVar2 + uVar3;
      iVar6 = iVar6 + 1;
    }
    return CONCAT44(in_EDX,(uint)bVar7);
  }
  RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h",0x1c3);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_38,&DAT_100fb47c);
}

/* ---- 10058580 ttmath::SubVector  size=128  callers=23  [reversed] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h'
 */
/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* samp-re: reversed */

undefined8 ttmath::SubVector(int param_1,int param_2,uint param_3,uint param_4,int param_5)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  undefined4 in_EDX;
  int iVar6;
  bool bVar7;
  undefined1 local_38 [52];
  
  if (param_4 <= param_3) {
    iVar5 = param_3 - param_4;
    bVar7 = false;
    iVar6 = 0;
    do {
      uVar2 = *(uint *)(param_1 + iVar6 * 4);
      puVar1 = (uint *)(param_2 + iVar6 * 4);
      uVar3 = (uint)bVar7;
      uVar4 = uVar2 - *puVar1;
      bVar7 = uVar2 < *puVar1 || uVar4 < uVar3;
      *(uint *)(param_5 + iVar6 * 4) = uVar4 - uVar3;
      iVar6 = iVar6 + 1;
      param_4 = param_4 - 1;
    } while (param_4 != 0);
    for (; iVar5 != 0; iVar5 = iVar5 + -1) {
      uVar2 = *(uint *)(param_1 + iVar6 * 4);
      uVar3 = (uint)bVar7;
      bVar7 = uVar2 < uVar3;
      *(uint *)(param_5 + iVar6 * 4) = uVar2 - uVar3;
      iVar6 = iVar6 + 1;
    }
    return CONCAT44(in_EDX,(uint)bVar7);
  }
  RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h",0x306);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_38,&DAT_100fb47c);
}

/* ---- 10058600 FUN_10058600  size=134  callers=0  [library] ----
 */
void FUN_10058600(int param_1,int param_2,undefined4 *param_3,uint param_4,uint param_5,uint param_6
                 ,uint param_7)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  undefined4 *puVar5;
  uint uVar6;
  
  uVar3 = param_7;
  for (iVar4 = 100; iVar4 != 0; iVar4 = iVar4 + -1) {
    *param_3 = 0;
    param_3 = param_3 + 1;
  }
  if (((param_5 != 0) && (param_7 != 0)) && (param_4 < param_5)) {
    puVar5 = (undefined4 *)(param_1 + param_4 * 4);
    uVar1 = param_5;
    uVar2 = param_6;
    uVar6 = param_4;
    do {
      for (; uVar2 < uVar3; uVar2 = uVar2 + 1) {
        ttmath::MulTwoWords(*puVar5,*(undefined4 *)(param_2 + uVar2 * 4),&param_4,&param_7);
        ttmath::UInt<100>::AddTwoInts(param_4,param_7,uVar2 + uVar6);
        uVar1 = param_5;
      }
      uVar6 = uVar6 + 1;
      puVar5 = puVar5 + 1;
      uVar2 = param_6;
    } while (uVar6 < uVar1);
  }
  return;
}

/* ---- 10058690 FUN_10058690  size=119  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h'
 */
undefined8 FUN_10058690(uint param_1,uint param_2,uint param_3)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int in_ECX;
  int iVar5;
  undefined4 in_EDX;
  bool bVar6;
  undefined1 local_40 [52];
  undefined4 local_c;
  
  local_c = 0x66;
  if (100 < param_3) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h",0x159);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_40,&DAT_100fb47c);
  }
  puVar1 = (uint *)(in_ECX + param_3 * 4);
  bVar6 = CARRY4(*puVar1,param_2);
  *puVar1 = *puVar1 + param_2;
  iVar5 = 0x65 - param_3;
  do {
    param_3 = param_3 + 1;
    puVar1 = (uint *)(in_ECX + param_3 * 4);
    uVar3 = (uint)bVar6;
    uVar2 = *puVar1;
    uVar4 = *puVar1 + param_1;
    bVar6 = CARRY4(uVar2,param_1) || CARRY4(uVar4,uVar3);
    *puVar1 = uVar4 + uVar3;
    if (!CARRY4(uVar2,param_1) && !CARRY4(uVar4,uVar3)) break;
    param_1 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  return CONCAT44(in_EDX,(uint)bVar6);
}

/* ---- 10058710 FUN_10058710  size=119  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h'
 */
undefined8 FUN_10058710(uint param_1,uint param_2,uint param_3)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int in_ECX;
  int iVar5;
  undefined4 in_EDX;
  bool bVar6;
  undefined1 local_40 [52];
  undefined4 local_c;
  
  local_c = 0x34;
  if (0x32 < param_3) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h",0x159);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_40,&DAT_100fb47c);
  }
  puVar1 = (uint *)(in_ECX + param_3 * 4);
  bVar6 = CARRY4(*puVar1,param_2);
  *puVar1 = *puVar1 + param_2;
  iVar5 = 0x33 - param_3;
  do {
    param_3 = param_3 + 1;
    puVar1 = (uint *)(in_ECX + param_3 * 4);
    uVar3 = (uint)bVar6;
    uVar2 = *puVar1;
    uVar4 = *puVar1 + param_1;
    bVar6 = CARRY4(uVar2,param_1) || CARRY4(uVar4,uVar3);
    *puVar1 = uVar4 + uVar3;
    if (!CARRY4(uVar2,param_1) && !CARRY4(uVar4,uVar3)) break;
    param_1 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  return CONCAT44(in_EDX,(uint)bVar6);
}

/* ---- 10058790 FUN_10058790  size=119  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h'
 */
undefined8 FUN_10058790(uint param_1,uint param_2,uint param_3)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int in_ECX;
  int iVar5;
  undefined4 in_EDX;
  bool bVar6;
  undefined1 local_40 [52];
  undefined4 local_c;
  
  local_c = 0x32;
  if (0x30 < param_3) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h",0x159);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_40,&DAT_100fb47c);
  }
  puVar1 = (uint *)(in_ECX + param_3 * 4);
  bVar6 = CARRY4(*puVar1,param_2);
  *puVar1 = *puVar1 + param_2;
  iVar5 = 0x31 - param_3;
  do {
    param_3 = param_3 + 1;
    puVar1 = (uint *)(in_ECX + param_3 * 4);
    uVar3 = (uint)bVar6;
    uVar2 = *puVar1;
    uVar4 = *puVar1 + param_1;
    bVar6 = CARRY4(uVar2,param_1) || CARRY4(uVar4,uVar3);
    *puVar1 = uVar4 + uVar3;
    if (!CARRY4(uVar2,param_1) && !CARRY4(uVar4,uVar3)) break;
    param_1 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  return CONCAT44(in_EDX,(uint)bVar6);
}

/* ---- 10058810 FUN_10058810  size=119  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h'
 */
undefined8 FUN_10058810(uint param_1,uint param_2,uint param_3)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int in_ECX;
  int iVar5;
  undefined4 in_EDX;
  bool bVar6;
  undefined1 local_40 [52];
  undefined4 local_c;
  
  local_c = 0x1c;
  if (0x1a < param_3) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h",0x159);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_40,&DAT_100fb47c);
  }
  puVar1 = (uint *)(in_ECX + param_3 * 4);
  bVar6 = CARRY4(*puVar1,param_2);
  *puVar1 = *puVar1 + param_2;
  iVar5 = 0x1b - param_3;
  do {
    param_3 = param_3 + 1;
    puVar1 = (uint *)(in_ECX + param_3 * 4);
    uVar3 = (uint)bVar6;
    uVar2 = *puVar1;
    uVar4 = *puVar1 + param_1;
    bVar6 = CARRY4(uVar2,param_1) || CARRY4(uVar4,uVar3);
    *puVar1 = uVar4 + uVar3;
    if (!CARRY4(uVar2,param_1) && !CARRY4(uVar4,uVar3)) break;
    param_1 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  return CONCAT44(in_EDX,(uint)bVar6);
}

/* ---- 10058890 FUN_10058890  size=119  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h'
 */
undefined8 FUN_10058890(uint param_1,uint param_2,uint param_3)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int in_ECX;
  int iVar5;
  undefined4 in_EDX;
  bool bVar6;
  undefined1 local_40 [52];
  undefined4 local_c;
  
  local_c = 0x1a;
  if (0x18 < param_3) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h",0x159);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_40,&DAT_100fb47c);
  }
  puVar1 = (uint *)(in_ECX + param_3 * 4);
  bVar6 = CARRY4(*puVar1,param_2);
  *puVar1 = *puVar1 + param_2;
  iVar5 = 0x19 - param_3;
  do {
    param_3 = param_3 + 1;
    puVar1 = (uint *)(in_ECX + param_3 * 4);
    uVar3 = (uint)bVar6;
    uVar2 = *puVar1;
    uVar4 = *puVar1 + param_1;
    bVar6 = CARRY4(uVar2,param_1) || CARRY4(uVar4,uVar3);
    *puVar1 = uVar4 + uVar3;
    if (!CARRY4(uVar2,param_1) && !CARRY4(uVar4,uVar3)) break;
    param_1 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  return CONCAT44(in_EDX,(uint)bVar6);
}

/* ---- 10058910 FUN_10058910  size=119  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h'
 */
undefined8 FUN_10058910(uint param_1,uint param_2,uint param_3)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int in_ECX;
  int iVar5;
  undefined4 in_EDX;
  bool bVar6;
  undefined1 local_40 [52];
  undefined4 local_c;
  
  local_c = 0x18;
  if (0x16 < param_3) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h",0x159);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_40,&DAT_100fb47c);
  }
  puVar1 = (uint *)(in_ECX + param_3 * 4);
  bVar6 = CARRY4(*puVar1,param_2);
  *puVar1 = *puVar1 + param_2;
  iVar5 = 0x17 - param_3;
  do {
    param_3 = param_3 + 1;
    puVar1 = (uint *)(in_ECX + param_3 * 4);
    uVar3 = (uint)bVar6;
    uVar2 = *puVar1;
    uVar4 = *puVar1 + param_1;
    bVar6 = CARRY4(uVar2,param_1) || CARRY4(uVar4,uVar3);
    *puVar1 = uVar4 + uVar3;
    if (!CARRY4(uVar2,param_1) && !CARRY4(uVar4,uVar3)) break;
    param_1 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  return CONCAT44(in_EDX,(uint)bVar6);
}

/* ---- 10058990 FUN_10058990  size=119  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h'
 */
undefined8 FUN_10058990(uint param_1,uint param_2,uint param_3)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int in_ECX;
  int iVar5;
  undefined4 in_EDX;
  bool bVar6;
  undefined1 local_40 [52];
  undefined4 local_c;
  
  local_c = 0x10;
  if (0xe < param_3) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h",0x159);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_40,&DAT_100fb47c);
  }
  puVar1 = (uint *)(in_ECX + param_3 * 4);
  bVar6 = CARRY4(*puVar1,param_2);
  *puVar1 = *puVar1 + param_2;
  iVar5 = 0xf - param_3;
  do {
    param_3 = param_3 + 1;
    puVar1 = (uint *)(in_ECX + param_3 * 4);
    uVar3 = (uint)bVar6;
    uVar2 = *puVar1;
    uVar4 = *puVar1 + param_1;
    bVar6 = CARRY4(uVar2,param_1) || CARRY4(uVar4,uVar3);
    *puVar1 = uVar4 + uVar3;
    if (!CARRY4(uVar2,param_1) && !CARRY4(uVar4,uVar3)) break;
    param_1 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  return CONCAT44(in_EDX,(uint)bVar6);
}

/* ---- 10058a10 FUN_10058a10  size=119  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h'
 */
undefined8 FUN_10058a10(uint param_1,uint param_2,uint param_3)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int in_ECX;
  int iVar5;
  undefined4 in_EDX;
  bool bVar6;
  undefined1 local_40 [52];
  undefined4 local_c;
  
  local_c = 0xe;
  if (0xc < param_3) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h",0x159);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_40,&DAT_100fb47c);
  }
  puVar1 = (uint *)(in_ECX + param_3 * 4);
  bVar6 = CARRY4(*puVar1,param_2);
  *puVar1 = *puVar1 + param_2;
  iVar5 = 0xd - param_3;
  do {
    param_3 = param_3 + 1;
    puVar1 = (uint *)(in_ECX + param_3 * 4);
    uVar3 = (uint)bVar6;
    uVar2 = *puVar1;
    uVar4 = *puVar1 + param_1;
    bVar6 = CARRY4(uVar2,param_1) || CARRY4(uVar4,uVar3);
    *puVar1 = uVar4 + uVar3;
    if (!CARRY4(uVar2,param_1) && !CARRY4(uVar4,uVar3)) break;
    param_1 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  return CONCAT44(in_EDX,(uint)bVar6);
}

/* ---- 10058a90 FUN_10058a90  size=119  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h'
 */
undefined8 FUN_10058a90(uint param_1,uint param_2,uint param_3)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int in_ECX;
  int iVar5;
  undefined4 in_EDX;
  bool bVar6;
  undefined1 local_40 [52];
  undefined4 local_c;
  
  local_c = 0xc;
  if (10 < param_3) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h",0x159);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_40,&DAT_100fb47c);
  }
  puVar1 = (uint *)(in_ECX + param_3 * 4);
  bVar6 = CARRY4(*puVar1,param_2);
  *puVar1 = *puVar1 + param_2;
  iVar5 = 0xb - param_3;
  do {
    param_3 = param_3 + 1;
    puVar1 = (uint *)(in_ECX + param_3 * 4);
    uVar3 = (uint)bVar6;
    uVar2 = *puVar1;
    uVar4 = *puVar1 + param_1;
    bVar6 = CARRY4(uVar2,param_1) || CARRY4(uVar4,uVar3);
    *puVar1 = uVar4 + uVar3;
    if (!CARRY4(uVar2,param_1) && !CARRY4(uVar4,uVar3)) break;
    param_1 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  return CONCAT44(in_EDX,(uint)bVar6);
}

/* ---- 10058b10 FUN_10058b10  size=119  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h'
 */
undefined8 FUN_10058b10(uint param_1,uint param_2,uint param_3)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int in_ECX;
  int iVar5;
  undefined4 in_EDX;
  bool bVar6;
  undefined1 local_40 [52];
  undefined4 local_c;
  
  local_c = 10;
  if (8 < param_3) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h",0x159);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_40,&DAT_100fb47c);
  }
  puVar1 = (uint *)(in_ECX + param_3 * 4);
  bVar6 = CARRY4(*puVar1,param_2);
  *puVar1 = *puVar1 + param_2;
  iVar5 = 9 - param_3;
  do {
    param_3 = param_3 + 1;
    puVar1 = (uint *)(in_ECX + param_3 * 4);
    uVar3 = (uint)bVar6;
    uVar2 = *puVar1;
    uVar4 = *puVar1 + param_1;
    bVar6 = CARRY4(uVar2,param_1) || CARRY4(uVar4,uVar3);
    *puVar1 = uVar4 + uVar3;
    if (!CARRY4(uVar2,param_1) && !CARRY4(uVar4,uVar3)) break;
    param_1 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  return CONCAT44(in_EDX,(uint)bVar6);
}

/* ---- 10058b90 ttmath::UInt<8>::AddTwoInts  size=119  callers=1  [reversed] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h'
 */
/* samp-re: reversed */

undefined8 ttmath::UInt<8>::AddTwoInts(uint param_1,uint param_2,uint param_3)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int in_ECX;
  int iVar5;
  undefined4 in_EDX;
  bool bVar6;
  undefined1 local_40 [52];
  undefined4 local_c;
  
  local_c = 8;
  if (6 < param_3) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h",0x159);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_40,&DAT_100fb47c);
  }
  puVar1 = (uint *)(in_ECX + param_3 * 4);
  bVar6 = CARRY4(*puVar1,param_2);
  *puVar1 = *puVar1 + param_2;
  iVar5 = 7 - param_3;
  do {
    param_3 = param_3 + 1;
    puVar1 = (uint *)(in_ECX + param_3 * 4);
    uVar3 = (uint)bVar6;
    uVar2 = *puVar1;
    uVar4 = *puVar1 + param_1;
    bVar6 = CARRY4(uVar2,param_1) || CARRY4(uVar4,uVar3);
    *puVar1 = uVar4 + uVar3;
    if (!CARRY4(uVar2,param_1) && !CARRY4(uVar4,uVar3)) break;
    param_1 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  return CONCAT44(in_EDX,(uint)bVar6);
}

/* ---- 10058c10 ttmath::UInt<6>::AddTwoInts  size=119  callers=1  [reversed] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h'
 */
/* samp-re: reversed */

undefined8 ttmath::UInt<6>::AddTwoInts(uint param_1,uint param_2,uint param_3)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int in_ECX;
  int iVar5;
  undefined4 in_EDX;
  bool bVar6;
  undefined1 local_40 [52];
  undefined4 local_c;
  
  local_c = 6;
  if (4 < param_3) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h",0x159);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_40,&DAT_100fb47c);
  }
  puVar1 = (uint *)(in_ECX + param_3 * 4);
  bVar6 = CARRY4(*puVar1,param_2);
  *puVar1 = *puVar1 + param_2;
  iVar5 = 5 - param_3;
  do {
    param_3 = param_3 + 1;
    puVar1 = (uint *)(in_ECX + param_3 * 4);
    uVar3 = (uint)bVar6;
    uVar2 = *puVar1;
    uVar4 = *puVar1 + param_1;
    bVar6 = CARRY4(uVar2,param_1) || CARRY4(uVar4,uVar3);
    *puVar1 = uVar4 + uVar3;
    if (!CARRY4(uVar2,param_1) && !CARRY4(uVar4,uVar3)) break;
    param_1 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  return CONCAT44(in_EDX,(uint)bVar6);
}

/* ---- 10058c90 FUN_10058c90  size=538  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'
 */
void FUN_10058c90(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 int param_5)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  int local_3c;
  undefined1 local_38 [4];
  undefined4 local_34;
  undefined1 local_30 [48];
  
  iVar5 = param_5;
  uVar4 = param_4;
  uVar2 = param_2;
  FUN_1005a7c0(param_2,param_4,param_5);
  uVar3 = param_3;
  FUN_1005b070(param_1,param_3,iVar5 + 8);
  iVar5 = ttmath::AddVector(uVar2,param_1,1,0,&param_2);
  iVar6 = ttmath::AddVector(uVar4,uVar3,1,0,&param_4);
  FUN_1005a7c0(&param_2,&param_4,&local_3c);
  local_34 = 0;
  if (iVar5 != 0) {
    iVar7 = ttmath::AddVector(local_38,&param_4,2,1,local_38);
    if (iVar7 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x533);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if (iVar6 != 0) {
    iVar7 = ttmath::AddVector(local_38,&param_2,2,1,local_38);
    if (iVar7 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x539);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if ((iVar5 != 0) && (iVar6 != 0)) {
    uVar8 = 2;
    do {
      piVar1 = &local_3c + uVar8;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      uVar8 = uVar8 + 1;
    } while (uVar8 < 3);
  }
  iVar6 = ttmath::SubVector(&local_3c,param_5 + 8,3,0,&local_3c);
  iVar5 = param_5;
  if (iVar6 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x546);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  iVar6 = ttmath::SubVector(&local_3c,param_5,3,2,&local_3c);
  if (iVar6 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x54a);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  uVar8 = 1;
  do {
    if ((&local_3c)[uVar8] != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x555);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
    uVar8 = uVar8 + 1;
  } while (uVar8 < 3);
  iVar5 = ttmath::AddVector(iVar5 + 4,&local_3c,1,1,iVar5 + 4);
  if (iVar5 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x559);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  return;
}

/* ---- 10058eb0 FUN_10058eb0  size=435  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'
 */
void FUN_10058eb0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined1 local_30 [48];
  
  uVar3 = param_5;
  uVar2 = param_4;
  uVar1 = param_2;
  FUN_1005b070(param_2,param_4,param_5);
  FUN_1005b070(param_1,param_3,uVar3);
  iVar4 = ttmath::AddVector(uVar1,param_1,0,0,&param_2);
  iVar5 = ttmath::AddVector(uVar2,param_3,0,0,&param_4);
  FUN_1005b070(&param_2,&param_4,&param_5);
  if (iVar4 != 0) {
    iVar4 = ttmath::AddVector(&param_5,&param_4,0,0,&param_5);
    if (iVar4 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x533);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if (iVar5 != 0) {
    iVar4 = ttmath::AddVector(&param_5,&param_2,0,0,&param_5);
    if (iVar4 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x539);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  iVar4 = ttmath::SubVector(&param_5,uVar3,0,0,&param_5);
  if (iVar4 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x546);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  iVar4 = ttmath::SubVector(&param_5,uVar3,0,0,&param_5);
  if (iVar4 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x54a);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  iVar4 = ttmath::AddVector(uVar3,&param_5,2,0,uVar3);
  if (iVar4 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x55e);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  return;
}

/* ---- 10059070 FUN_10059070  size=119  callers=1  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h'
 */
undefined8 FUN_10059070(uint param_1,uint param_2,uint param_3)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int in_ECX;
  int iVar5;
  undefined4 in_EDX;
  bool bVar6;
  undefined1 local_40 [52];
  undefined4 local_c;
  
  local_c = 4;
  if (2 < param_3) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h",0x159);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_40,&DAT_100fb47c);
  }
  puVar1 = (uint *)(in_ECX + param_3 * 4);
  bVar6 = CARRY4(*puVar1,param_2);
  *puVar1 = *puVar1 + param_2;
  iVar5 = 3 - param_3;
  do {
    param_3 = param_3 + 1;
    puVar1 = (uint *)(in_ECX + param_3 * 4);
    uVar3 = (uint)bVar6;
    uVar2 = *puVar1;
    uVar4 = *puVar1 + param_1;
    bVar6 = CARRY4(uVar2,param_1) || CARRY4(uVar4,uVar3);
    *puVar1 = uVar4 + uVar3;
    if (!CARRY4(uVar2,param_1) && !CARRY4(uVar4,uVar3)) break;
    param_1 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  return CONCAT44(in_EDX,(uint)bVar6);
}

/* ---- 100590f0 FUN_100590f0  size=119  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h'
 */
undefined8 FUN_100590f0(uint param_1,uint param_2,int param_3)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint *in_ECX;
  int iVar5;
  undefined4 in_EDX;
  int iVar6;
  bool bVar7;
  undefined1 local_40 [52];
  undefined4 local_c;
  
  local_c = 2;
  if (param_3 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint_x86.h",0x159);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_40,&DAT_100fb47c);
  }
  bVar7 = CARRY4(*in_ECX,param_2);
  *in_ECX = *in_ECX + param_2;
  iVar5 = 1;
  iVar6 = 0;
  do {
    iVar6 = iVar6 + 1;
    puVar1 = in_ECX + iVar6;
    uVar3 = (uint)bVar7;
    uVar2 = *puVar1;
    uVar4 = *puVar1 + param_1;
    bVar7 = CARRY4(uVar2,param_1) || CARRY4(uVar4,uVar3);
    *puVar1 = uVar4 + uVar3;
    if (!CARRY4(uVar2,param_1) && !CARRY4(uVar4,uVar3)) break;
    param_1 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  return CONCAT44(in_EDX,(uint)bVar7);
}

/* ---- 10059180 ttmath::UInt<100>::MulInt  size=187  callers=1  [reversed] ----
 */
/* samp-re: reversed */

bool ttmath::UInt<100>::MulInt(int param_1)

{
  int iVar1;
  undefined4 *in_ECX;
  int iVar2;
  undefined4 *puVar3;
  uint uVar4;
  undefined4 *puVar5;
  int local_198;
  undefined4 local_194;
  undefined4 local_190 [100];
  
  puVar3 = in_ECX;
  puVar5 = local_190;
  for (iVar2 = 100; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar5 = *puVar3;
    puVar3 = puVar3 + 1;
    puVar5 = puVar5 + 1;
  }
  for (iVar2 = 100; iVar2 != 0; iVar2 = iVar2 + -1) {
    *in_ECX = 0;
    in_ECX = in_ECX + 1;
  }
  iVar2 = 0;
  if (param_1 == 0) {
    return false;
  }
  uVar4 = 0;
  do {
    MulTwoWords(local_190[uVar4],param_1,&local_198,&local_194);
    iVar1 = AddTwoInts(local_198,local_194,uVar4);
    iVar2 = iVar2 + iVar1;
    uVar4 = uVar4 + 1;
  } while (uVar4 < 99);
  MulTwoWords(local_190[uVar4],param_1,&local_198,&local_194);
  iVar1 = AddInt(local_194,uVar4);
  return (uint)(local_198 != 0) + iVar1 + iVar2 != 0;
}

/* ---- 10059240 ttmath::UInt<100>::DivInt  size=243  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 ttmath::UInt<100>::DivInt(int param_1,undefined4 *param_2)

{
  int *piVar1;
  undefined4 *in_ECX;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 local_194;
  undefined4 local_190 [100];
  
  if (param_1 == 0) {
    if (param_2 != (undefined4 *)0x0) {
      *param_2 = 0;
    }
    return 1;
  }
  if (param_1 == 1) {
    if (param_2 != (undefined4 *)0x0) {
      *param_2 = 0;
      return 0;
    }
  }
  else {
    puVar3 = in_ECX;
    puVar4 = local_190;
    for (iVar2 = 100; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar4 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar4 = puVar4 + 1;
    }
    puVar3 = in_ECX;
    for (iVar2 = 100; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar3 = 0;
      puVar3 = puVar3 + 1;
    }
    local_194 = 0;
    iVar2 = 99;
    piVar1 = (int *)register0x00000010;
    do {
      if (piVar1[-1] != 0) break;
      if (piVar1[-2] != 0) {
        iVar2 = iVar2 + -1;
        break;
      }
      if (piVar1[-3] != 0) {
        iVar2 = iVar2 + -2;
        break;
      }
      iVar2 = iVar2 + -3;
      piVar1 = piVar1 + -3;
    } while (0 < iVar2);
    for (; -1 < iVar2; iVar2 = iVar2 + -1) {
      DivTwoWords(local_194,local_190[iVar2],param_1,in_ECX + iVar2,&local_194);
    }
    if (param_2 != (undefined4 *)0x0) {
      *param_2 = local_194;
    }
  }
  return 0;
}

/* ---- 100593c0 ttmath::Karatsuba<100>::Mul2Big3  size=134  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void ttmath::Karatsuba<100>::Mul2Big3
               (int param_1,int param_2,undefined4 *param_3,uint param_4,uint param_5,uint param_6,
               uint param_7)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  undefined4 *puVar5;
  uint uVar6;
  
  uVar3 = param_7;
  for (iVar4 = 200; iVar4 != 0; iVar4 = iVar4 + -1) {
    *param_3 = 0;
    param_3 = param_3 + 1;
  }
  if (((param_5 != 0) && (param_7 != 0)) && (param_4 < param_5)) {
    puVar5 = (undefined4 *)(param_1 + param_4 * 4);
    uVar1 = param_5;
    uVar2 = param_6;
    uVar6 = param_4;
    do {
      for (; uVar2 < uVar3; uVar2 = uVar2 + 1) {
        MulTwoWords(*puVar5,*(undefined4 *)(param_2 + uVar2 * 4),&param_4,&param_7);
        UInt<200>::AddTwoInts(param_4,param_7,uVar2 + uVar6);
        uVar1 = param_5;
      }
      uVar6 = uVar6 + 1;
      puVar5 = puVar5 + 1;
      uVar2 = param_6;
    } while (uVar6 < uVar1);
  }
  return;
}

/* ---- 10059bb0 ttmath::Karatsuba<4>::Mul2Big3  size=159  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void ttmath::Karatsuba<4>::Mul2Big3
               (int param_1,int param_2,undefined4 *param_3,uint param_4,uint param_5,uint param_6,
               uint param_7)

{
  uint uVar1;
  undefined4 *puVar2;
  uint uVar3;
  uint uVar4;
  
  *param_3 = 0;
  param_3[1] = 0;
  param_3[2] = 0;
  param_3[3] = 0;
  param_3[4] = 0;
  param_3[5] = 0;
  param_3[6] = 0;
  param_3[7] = 0;
  if (((param_5 != 0) && (param_7 != 0)) && (param_4 < param_5)) {
    puVar2 = (undefined4 *)(param_1 + param_4 * 4);
    uVar1 = param_5;
    uVar4 = param_4;
    do {
      uVar3 = param_6;
      if (param_6 < param_7) {
        do {
          MulTwoWords(*puVar2,*(undefined4 *)(param_2 + uVar3 * 4),&param_4,&param_3);
          UInt<8>::AddTwoInts(param_4,param_3,uVar3 + uVar4);
          uVar3 = uVar3 + 1;
          uVar1 = param_5;
        } while (uVar3 < param_7);
      }
      uVar4 = uVar4 + 1;
      puVar2 = puVar2 + 1;
    } while (uVar4 < uVar1);
  }
  return;
}

/* ---- 10059c50 ttmath::Karatsuba<3>::Mul2Big3  size=158  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void ttmath::Karatsuba<3>::Mul2Big3
               (int param_1,int param_2,undefined4 *param_3,uint param_4,uint param_5,uint param_6,
               uint param_7)

{
  uint uVar1;
  undefined4 *puVar2;
  uint uVar3;
  uint uVar4;
  
  *param_3 = 0;
  param_3[1] = 0;
  param_3[2] = 0;
  param_3[3] = 0;
  param_3[4] = 0;
  param_3[5] = 0;
  if (((param_5 != 0) && (param_7 != 0)) && (param_4 < param_5)) {
    puVar2 = (undefined4 *)(param_1 + param_4 * 4);
    uVar1 = param_5;
    uVar4 = param_4;
    do {
      uVar3 = param_6;
      if (param_6 < param_7) {
        do {
          MulTwoWords(*puVar2,*(undefined4 *)(param_2 + uVar3 * 4),&param_4,&param_3);
          UInt<6>::AddTwoInts(param_4,param_3,uVar3 + uVar4);
          uVar3 = uVar3 + 1;
          uVar1 = param_5;
        } while (uVar3 < param_7);
      }
      uVar4 = uVar4 + 1;
      puVar2 = puVar2 + 1;
    } while (uVar4 < uVar1);
  }
  return;
}

/* ---- 10059cf0 FUN_10059cf0  size=140  callers=1  [library] ----
 */
void FUN_10059cf0(int param_1,int param_2,undefined4 *param_3,uint param_4,uint param_5,uint param_6
                 ,uint param_7)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  undefined4 *puVar4;
  uint uVar5;
  
  uVar3 = param_7;
  *param_3 = 0;
  param_3[1] = 0;
  param_3[2] = 0;
  param_3[3] = 0;
  if (((param_5 != 0) && (param_7 != 0)) && (param_4 < param_5)) {
    puVar4 = (undefined4 *)(param_1 + param_4 * 4);
    uVar1 = param_5;
    uVar2 = param_6;
    uVar5 = param_4;
    do {
      for (; uVar2 < uVar3; uVar2 = uVar2 + 1) {
        ttmath::MulTwoWords(*puVar4,*(undefined4 *)(param_2 + uVar2 * 4),&param_4,&param_7);
        FUN_10059070(param_4,param_7,uVar2 + uVar5);
        uVar1 = param_5;
      }
      uVar5 = uVar5 + 1;
      puVar4 = puVar4 + 1;
      uVar2 = param_6;
    } while (uVar5 < uVar1);
  }
  return;
}

/* ---- 10059e20 ttmath::UInt<100>::ToString  size=202  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void ttmath::UInt<100>::ToString(int param_1,uint param_2)

{
  int *piVar1;
  uint uVar2;
  int *in_ECX;
  int iVar3;
  int *piVar4;
  int *piVar5;
  uint local_194;
  int local_190 [100];
  
  piVar5 = local_190;
  for (iVar3 = 100; iVar3 != 0; iVar3 = iVar3 + -1) {
    *piVar5 = *in_ECX;
    in_ECX = in_ECX + 1;
    piVar5 = piVar5 + 1;
  }
  piVar5 = (int *)(param_1 + 4);
  piVar1 = piVar5;
  if (0xf < *(uint *)(param_1 + 0x18)) {
    piVar1 = (int *)*piVar5;
  }
  piVar4 = piVar5;
  if (0xf < *(uint *)(param_1 + 0x18)) {
    piVar4 = (int *)*piVar5;
  }
  std::string::erase_iterator_(&local_194,piVar4,*(int *)(param_1 + 0x14) + (int)piVar1);
  if ((1 < param_2) && (param_2 < 0x11)) {
    do {
      DivInt(param_2,&local_194);
      iVar3 = local_194 + 0x30;
      if (9 < local_194) {
        iVar3 = local_194 + 0x37;
      }
      piVar4 = piVar5;
      piVar1 = piVar5;
      if (0xf < *(uint *)(param_1 + 0x18)) {
        piVar4 = (int *)*piVar5;
        piVar1 = (int *)*piVar5;
      }
      if (piVar1 != (int *)0x0) {
        piVar1 = (int *)((int)piVar1 - (int)piVar4);
      }
      std::string::insert(piVar1,1,iVar3);
      uVar2 = 0;
      while (local_190[uVar2] == 0) {
        uVar2 = uVar2 + 1;
        if (99 < uVar2) {
          return;
        }
      }
    } while( true );
  }
  return;
}

/* ---- 10059fa0 std::logic_error::logic_error(copy)  size=101  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void std::logic_error::logic_error_copy_(exception *param_1)

{
  undefined4 *in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e3f58;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  ExceptionCopy(in_ECX,param_1);
  *in_ECX = &PTR_ScalarDelete_100f0228;
  in_ECX[9] = 0xf;
  in_ECX[8] = 0;
  local_4 = 0;
  *(undefined1 *)(in_ECX + 4) = 0;
  string::assign_substr(param_1 + 0xc,0,0xffffffff);
  ExceptionList = local_c;
  return;
}

/* ---- 1005a5d0 ttmath::Karatsuba<4>::Mul2Big2  size=119  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void ttmath::Karatsuba<4>::Mul2Big2(int param_1,int param_2,undefined4 param_3)

{
  int *piVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  uVar5 = 4;
  piVar1 = (int *)(param_1 + 0xc);
  do {
    if (*piVar1 != 0) break;
    uVar5 = uVar5 - 1;
    piVar1 = piVar1 + -1;
  } while (uVar5 != 0);
  uVar3 = 4;
  piVar1 = (int *)(param_2 + 0xc);
  do {
    if (*piVar1 != 0) break;
    uVar3 = uVar3 - 1;
    piVar1 = piVar1 + -1;
  } while (uVar3 != 0);
  uVar4 = 0;
  if (uVar5 != 0) {
    do {
      if (*(int *)(param_1 + uVar4 * 4) != 0) break;
      uVar4 = uVar4 + 1;
    } while (uVar4 < uVar5);
  }
  uVar2 = 0;
  if (uVar3 != 0) {
    do {
      if (*(int *)(param_2 + uVar2 * 4) != 0) break;
      uVar2 = uVar2 + 1;
    } while (uVar2 < uVar3);
  }
  Mul2Big3(param_1,param_2,param_3,uVar4,uVar5,uVar2,uVar3);
  return;
}

/* ---- 1005a650 ttmath::Karatsuba<3>::Mul2Big2  size=119  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void ttmath::Karatsuba<3>::Mul2Big2(int param_1,int param_2,undefined4 param_3)

{
  int *piVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  uVar5 = 3;
  piVar1 = (int *)(param_1 + 8);
  do {
    if (*piVar1 != 0) break;
    uVar5 = uVar5 - 1;
    piVar1 = piVar1 + -1;
  } while (uVar5 != 0);
  uVar3 = 3;
  piVar1 = (int *)(param_2 + 8);
  do {
    if (*piVar1 != 0) break;
    uVar3 = uVar3 - 1;
    piVar1 = piVar1 + -1;
  } while (uVar3 != 0);
  uVar4 = 0;
  if (uVar5 != 0) {
    do {
      if (*(int *)(param_1 + uVar4 * 4) != 0) break;
      uVar4 = uVar4 + 1;
    } while (uVar4 < uVar5);
  }
  uVar2 = 0;
  if (uVar3 != 0) {
    do {
      if (*(int *)(param_2 + uVar2 * 4) != 0) break;
      uVar2 = uVar2 + 1;
    } while (uVar2 < uVar3);
  }
  Mul2Big3(param_1,param_2,param_3,uVar4,uVar5,uVar2,uVar3);
  return;
}

/* ---- 1005a710 ttmath::UInt<100>::ToStringValue  size=140  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int ttmath::UInt<100>::ToStringValue(int param_1,undefined4 param_2)

{
  undefined1 local_28 [4];
  void *local_24;
  undefined4 local_14;
  uint local_10;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e3f78;
  local_c = ExceptionList;
  local_10 = 0xf;
  local_14 = 0;
  local_24 = (void *)((uint)local_24 & 0xffffff00);
  local_4 = 0;
  ExceptionList = &local_c;
  ToString(local_28,param_2);
  *(undefined4 *)(param_1 + 0x18) = 0xf;
  *(undefined4 *)(param_1 + 0x14) = 0;
  *(undefined1 *)(param_1 + 4) = 0;
  std::string::assign_substr(local_28,0,0xffffffff);
  if (0xf < local_10) {
    crt::Delete(local_24);
  }
  ExceptionList = local_c;
  return param_1;
}

/* ---- 1005a7c0 FUN_1005a7c0  size=34  callers=6  [library] ----
 */
void FUN_1005a7c0(undefined4 *param_1,undefined4 *param_2,int param_3)

{
  ttmath::MulTwoWords(*param_1,*param_2,param_3 + 4,param_3);
  return;
}

/* ---- 1005a7f0 FUN_1005a7f0  size=485  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'
 */
void FUN_1005a7f0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 int param_5)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  int local_3c;
  undefined1 local_38 [4];
  undefined4 local_34;
  undefined1 local_30 [48];
  
  iVar5 = param_5;
  uVar4 = param_4;
  uVar2 = param_2;
  FUN_1005a7c0(param_2,param_4,param_5);
  uVar3 = param_3;
  FUN_1005a7c0(param_1,param_3,iVar5 + 8);
  iVar5 = ttmath::AddVector(uVar2,param_1,1,1,&param_2);
  iVar6 = ttmath::AddVector(uVar4,uVar3,1,1,&param_4);
  FUN_1005a7c0(&param_2,&param_4,&local_3c);
  local_34 = 0;
  if (iVar5 != 0) {
    iVar7 = ttmath::AddVector(local_38,&param_4,2,1,local_38);
    if (iVar7 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x533);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if (iVar6 != 0) {
    iVar7 = ttmath::AddVector(local_38,&param_2,2,1,local_38);
    if (iVar7 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x539);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if ((iVar5 != 0) && (iVar6 != 0)) {
    uVar8 = 2;
    do {
      piVar1 = &local_3c + uVar8;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      uVar8 = uVar8 + 1;
    } while (uVar8 < 3);
  }
  iVar6 = ttmath::SubVector(&local_3c,param_5 + 8,3,2,&local_3c);
  iVar5 = param_5;
  if (iVar6 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x546);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  iVar6 = ttmath::SubVector(&local_3c,param_5,3,2,&local_3c);
  if (iVar6 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x54a);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  iVar5 = ttmath::AddVector(iVar5 + 4,&local_3c,3,3,iVar5 + 4);
  if (iVar5 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x55e);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  return;
}

/* ---- 1005a9e0 FUN_1005a9e0  size=445  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'
 */
void FUN_1005a9e0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 int param_5)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  int local_3c;
  undefined1 local_38 [4];
  undefined4 local_34;
  undefined1 local_30 [48];
  
  iVar5 = param_5;
  uVar4 = param_4;
  uVar2 = param_2;
  FUN_1005a7c0(param_2,param_4,param_5);
  uVar3 = param_3;
  FUN_1005b070(param_1,param_3,iVar5 + 8);
  iVar5 = ttmath::AddVector(uVar2,param_1,1,0,&param_2);
  iVar6 = ttmath::AddVector(uVar4,uVar3,1,0,&param_4);
  FUN_1005a7c0(&param_2,&param_4,&local_3c);
  local_34 = 0;
  if (iVar5 != 0) {
    iVar7 = ttmath::AddVector(local_38,&param_4,2,1,local_38);
    if (iVar7 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x533);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if (iVar6 != 0) {
    iVar7 = ttmath::AddVector(local_38,&param_2,2,1,local_38);
    if (iVar7 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x539);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if ((iVar5 != 0) && (iVar6 != 0)) {
    uVar8 = 2;
    do {
      piVar1 = &local_3c + uVar8;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      uVar8 = uVar8 + 1;
    } while (uVar8 < 3);
  }
  iVar5 = ttmath::SubVector(&local_3c,param_5 + 8,3,0,&local_3c);
  if (iVar5 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x546);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  iVar5 = ttmath::SubVector(&local_3c,param_5,3,2,&local_3c);
  if (iVar5 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x54a);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x552);
                    /* WARNING: Subroutine does not return */
  __CxxThrowException_8(local_30,&DAT_100fb47c);
}

/* ---- 1005ac10 FUN_1005ac10  size=485  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'
 */
void FUN_1005ac10(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 int param_5)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  int local_3c;
  undefined1 local_38 [4];
  undefined4 local_34;
  undefined1 local_30 [48];
  
  iVar5 = param_5;
  uVar4 = param_4;
  uVar2 = param_2;
  FUN_1005a7c0(param_2,param_4,param_5);
  uVar3 = param_3;
  FUN_1005a7c0(param_1,param_3,iVar5 + 8);
  iVar5 = ttmath::AddVector(uVar2,param_1,1,1,&param_2);
  iVar6 = ttmath::AddVector(uVar4,uVar3,1,1,&param_4);
  FUN_1005a7c0(&param_2,&param_4,&local_3c);
  local_34 = 0;
  if (iVar5 != 0) {
    iVar7 = ttmath::AddVector(local_38,&param_4,2,1,local_38);
    if (iVar7 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x533);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if (iVar6 != 0) {
    iVar7 = ttmath::AddVector(local_38,&param_2,2,1,local_38);
    if (iVar7 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x539);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if ((iVar5 != 0) && (iVar6 != 0)) {
    uVar8 = 2;
    do {
      piVar1 = &local_3c + uVar8;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      uVar8 = uVar8 + 1;
    } while (uVar8 < 3);
  }
  iVar6 = ttmath::SubVector(&local_3c,param_5 + 8,3,2,&local_3c);
  iVar5 = param_5;
  if (iVar6 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x546);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  iVar6 = ttmath::SubVector(&local_3c,param_5,3,2,&local_3c);
  if (iVar6 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x54a);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  iVar5 = ttmath::AddVector(iVar5 + 4,&local_3c,5,3,iVar5 + 4);
  if (iVar5 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x55e);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  return;
}

/* ---- 1005ae00 FUN_1005ae00  size=67  callers=6  [library] ----
 */
void FUN_1005ae00(undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  FUN_10059cf0(param_1,param_2,&local_10,0,2,0,2);
  *param_3 = local_10;
  param_3[1] = local_c;
  param_3[2] = local_8;
  param_3[3] = local_4;
  return;
}

/* ---- 1005ae50 FUN_1005ae50  size=539  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'
 */
void FUN_1005ae50(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 int param_5)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined1 local_58 [8];
  undefined1 local_50 [8];
  int local_48 [6];
  undefined1 local_30 [48];
  
  FUN_1005ae00(param_2,param_4,param_5);
  FUN_1005a7c0(param_1,param_3,param_5 + 0x10);
  iVar2 = ttmath::AddVector(param_2,param_1,2,1,local_50);
  iVar3 = ttmath::AddVector(param_4,param_3,2,1,local_58);
  FUN_1005ae00(local_50,local_58,local_48);
  local_48[4] = 0;
  local_48[5] = 0;
  if (iVar2 != 0) {
    iVar4 = ttmath::AddVector(local_48 + 2,local_58,4,2,local_48 + 2);
    if (iVar4 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x533);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if (iVar3 != 0) {
    iVar4 = ttmath::AddVector(local_48 + 2,local_50,4,2,local_48 + 2);
    if (iVar4 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x539);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if ((iVar2 != 0) && (iVar3 != 0)) {
    uVar5 = 4;
    do {
      piVar1 = local_48 + uVar5;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      uVar5 = uVar5 + 1;
    } while (uVar5 < 6);
  }
  iVar2 = ttmath::SubVector(local_48,param_5 + 0x10,6,2,local_48);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x546);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  iVar2 = ttmath::SubVector(local_48,param_5,6,4,local_48);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x54a);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  uVar5 = 2;
  do {
    if (local_48[uVar5] != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x555);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
    uVar5 = uVar5 + 1;
  } while (uVar5 < 6);
  iVar2 = ttmath::AddVector(param_5 + 8,local_48,2,2,param_5 + 8);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x559);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  return;
}

/* ---- 1005b070 FUN_1005b070  size=25  callers=3  [library] ----
 */
void FUN_1005b070(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  FUN_1005b090(param_1,param_1,param_2,param_2,param_3);
  return;
}

/* ---- 1005b090 FUN_1005b090  size=445  callers=2  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'
 */
void FUN_1005b090(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  undefined1 local_34 [4];
  undefined1 local_30 [48];
  
  uVar4 = param_5;
  uVar3 = param_4;
  uVar1 = param_2;
  FUN_1005b090(param_2,param_2,param_4,param_4,param_5);
  uVar2 = param_3;
  FUN_1005b090(param_1,param_1,param_3,param_3,uVar4);
  iVar5 = ttmath::AddVector(uVar1,param_1,0,0,local_34);
  iVar6 = ttmath::AddVector(uVar3,uVar2,0,0,&param_2);
  FUN_1005b090(local_34,local_34,&param_2,&param_2,&param_4);
  if (iVar5 != 0) {
    iVar5 = ttmath::AddVector(&param_4,&param_2,0,0,&param_4);
    if (iVar5 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x533);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if (iVar6 != 0) {
    iVar5 = ttmath::AddVector(&param_4,local_34,0,0,&param_4);
    if (iVar5 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x539);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  uVar1 = param_5;
  iVar5 = ttmath::SubVector(&param_4,param_5,0,0,&param_4);
  if (iVar5 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x546);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  iVar5 = ttmath::SubVector(&param_4,uVar1,0,0,&param_4);
  if (iVar5 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x54a);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  iVar5 = ttmath::AddVector(uVar1,&param_4,0,0,uVar1);
  if (iVar5 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x55e);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  return;
}

/* ---- 1005b250 FUN_1005b250  size=488  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'
 */
void FUN_1005b250(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 int param_5)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined1 local_58 [8];
  undefined1 local_50 [8];
  int local_48 [2];
  undefined1 local_40 [8];
  undefined4 local_38;
  undefined4 local_34;
  undefined1 local_30 [48];
  
  FUN_1005ae00(param_2,param_4,param_5);
  FUN_1005ae00(param_1,param_3,param_5 + 0x10);
  iVar2 = ttmath::AddVector(param_2,param_1,2,2,local_50);
  iVar3 = ttmath::AddVector(param_4,param_3,2,2,local_58);
  FUN_1005ae00(local_50,local_58,local_48);
  local_38 = 0;
  local_34 = 0;
  if (iVar2 != 0) {
    iVar4 = ttmath::AddVector(local_40,local_58,4,2,local_40);
    if (iVar4 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x533);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if (iVar3 != 0) {
    iVar4 = ttmath::AddVector(local_40,local_50,4,2,local_40);
    if (iVar4 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x539);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if ((iVar2 != 0) && (iVar3 != 0)) {
    uVar5 = 4;
    do {
      piVar1 = local_48 + uVar5;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      uVar5 = uVar5 + 1;
    } while (uVar5 < 6);
  }
  iVar2 = ttmath::SubVector(local_48,param_5 + 0x10,6,4,local_48);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x546);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  iVar2 = ttmath::SubVector(local_48,param_5,6,4,local_48);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x54a);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  iVar2 = ttmath::AddVector(param_5 + 8,local_48,8,6,param_5 + 8);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x55e);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  return;
}

/* ---- 1005b440 FUN_1005b440  size=488  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'
 */
void FUN_1005b440(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 int param_5)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined1 local_58 [8];
  undefined1 local_50 [8];
  int local_48 [2];
  undefined1 local_40 [8];
  undefined4 local_38;
  undefined4 local_34;
  undefined1 local_30 [48];
  
  FUN_1005ae00(param_2,param_4,param_5);
  FUN_1005ae00(param_1,param_3,param_5 + 0x10);
  iVar2 = ttmath::AddVector(param_2,param_1,2,2,local_50);
  iVar3 = ttmath::AddVector(param_4,param_3,2,2,local_58);
  FUN_1005ae00(local_50,local_58,local_48);
  local_38 = 0;
  local_34 = 0;
  if (iVar2 != 0) {
    iVar4 = ttmath::AddVector(local_40,local_58,4,2,local_40);
    if (iVar4 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x533);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if (iVar3 != 0) {
    iVar4 = ttmath::AddVector(local_40,local_50,4,2,local_40);
    if (iVar4 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x539);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if ((iVar2 != 0) && (iVar3 != 0)) {
    uVar5 = 4;
    do {
      piVar1 = local_48 + uVar5;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      uVar5 = uVar5 + 1;
    } while (uVar5 < 6);
  }
  iVar2 = ttmath::SubVector(local_48,param_5 + 0x10,6,4,local_48);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x546);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  iVar2 = ttmath::SubVector(local_48,param_5,6,4,local_48);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x54a);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  iVar2 = ttmath::AddVector(param_5 + 8,local_48,6,6,param_5 + 8);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x55e);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  return;
}

/* ---- 1005b630 FUN_1005b630  size=539  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'
 */
void FUN_1005b630(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 int param_5)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined1 local_58 [8];
  undefined1 local_50 [8];
  int local_48 [2];
  undefined1 local_40 [8];
  undefined4 local_38;
  undefined4 local_34;
  undefined1 local_30 [48];
  
  FUN_1005ae00(param_2,param_4,param_5);
  FUN_1005a7c0(param_1,param_3,param_5 + 0x10);
  iVar2 = ttmath::AddVector(param_2,param_1,2,1,local_50);
  iVar3 = ttmath::AddVector(param_4,param_3,2,1,local_58);
  FUN_1005ae00(local_50,local_58,local_48);
  local_38 = 0;
  local_34 = 0;
  if (iVar2 != 0) {
    iVar4 = ttmath::AddVector(local_40,local_58,4,2,local_40);
    if (iVar4 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x533);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if (iVar3 != 0) {
    iVar4 = ttmath::AddVector(local_40,local_50,4,2,local_40);
    if (iVar4 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x539);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if ((iVar2 != 0) && (iVar3 != 0)) {
    uVar5 = 4;
    do {
      piVar1 = local_48 + uVar5;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      uVar5 = uVar5 + 1;
    } while (uVar5 < 6);
  }
  iVar2 = ttmath::SubVector(local_48,param_5 + 0x10,6,2,local_48);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x546);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  iVar2 = ttmath::SubVector(local_48,param_5,6,4,local_48);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x54a);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  uVar5 = 4;
  do {
    if (local_48[uVar5] != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x555);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
    uVar5 = uVar5 + 1;
  } while (uVar5 < 6);
  iVar2 = ttmath::AddVector(param_5 + 8,local_48,4,4,param_5 + 8);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x559);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  return;
}

/* ---- 1005b850 ttmath::Karatsuba<3>::Mul3Big2  size=72  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void ttmath::Karatsuba<3>::Mul3Big2(undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  Mul2Big2(param_1,param_2,&local_18);
  *param_3 = local_18;
  param_3[1] = local_14;
  param_3[2] = local_10;
  param_3[3] = local_c;
  param_3[4] = local_8;
  param_3[5] = local_4;
  return;
}

/* ---- 1005b8a0 FUN_1005b8a0  size=564  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'
 */
void FUN_1005b8a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 int param_5)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined1 local_6c [12];
  undefined1 local_60 [12];
  int local_54 [3];
  undefined1 local_48 [12];
  int local_3c [3];
  undefined1 local_30 [48];
  
  ttmath::Karatsuba<3>::Mul3Big2(param_2,param_4,param_5);
  FUN_1005ae00(param_1,param_3,param_5 + 0x18);
  iVar2 = ttmath::AddVector(param_2,param_1,3,2,local_60);
  iVar3 = ttmath::AddVector(param_4,param_3,3,2,local_6c);
  ttmath::Karatsuba<3>::Mul3Big2(local_60,local_6c,local_54);
  local_3c[0] = 0;
  local_3c[1] = 0;
  local_3c[2] = 0;
  if (iVar2 != 0) {
    iVar4 = ttmath::AddVector(local_48,local_6c,6,3,local_48);
    if (iVar4 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x533);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if (iVar3 != 0) {
    iVar4 = ttmath::AddVector(local_48,local_60,6,3,local_48);
    if (iVar4 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x539);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if ((iVar2 != 0) && (iVar3 != 0)) {
    uVar5 = 6;
    do {
      piVar1 = local_54 + uVar5;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      uVar5 = uVar5 + 1;
    } while (uVar5 < 9);
  }
  iVar2 = ttmath::SubVector(local_54,param_5 + 0x18,9,4,local_54);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x546);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  iVar2 = ttmath::SubVector(local_54,param_5,9,6,local_54);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x54a);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  uVar5 = 7;
  do {
    if (local_54[uVar5] != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x555);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
    uVar5 = uVar5 + 1;
  } while (uVar5 < 9);
  iVar2 = ttmath::AddVector(param_5 + 0xc,local_54,7,7,param_5 + 0xc);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x559);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  return;
}

/* ---- 1005bae0 FUN_1005bae0  size=564  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'
 */
void FUN_1005bae0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 int param_5)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined1 local_6c [12];
  undefined1 local_60 [12];
  int local_54 [3];
  undefined1 local_48 [8];
  int aiStack_40 [4];
  undefined1 local_30 [48];
  
  ttmath::Karatsuba<3>::Mul3Big2(param_2,param_4,param_5);
  FUN_1005ae00(param_1,param_3,param_5 + 0x18);
  iVar2 = ttmath::AddVector(param_2,param_1,3,2,local_60);
  iVar3 = ttmath::AddVector(param_4,param_3,3,2,local_6c);
  ttmath::Karatsuba<3>::Mul3Big2(local_60,local_6c,local_54);
  aiStack_40[1] = 0;
  aiStack_40[2] = 0;
  aiStack_40[3] = 0;
  if (iVar2 != 0) {
    iVar4 = ttmath::AddVector(local_48,local_6c,6,3,local_48);
    if (iVar4 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x533);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if (iVar3 != 0) {
    iVar4 = ttmath::AddVector(local_48,local_60,6,3,local_48);
    if (iVar4 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x539);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if ((iVar2 != 0) && (iVar3 != 0)) {
    uVar5 = 6;
    do {
      piVar1 = local_54 + uVar5;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      uVar5 = uVar5 + 1;
    } while (uVar5 < 9);
  }
  iVar2 = ttmath::SubVector(local_54,param_5 + 0x18,9,4,local_54);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x546);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  iVar2 = ttmath::SubVector(local_54,param_5,9,6,local_54);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x54a);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  uVar5 = 5;
  do {
    if (local_54[uVar5] != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x555);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
    uVar5 = uVar5 + 1;
  } while (uVar5 < 9);
  iVar2 = ttmath::AddVector(param_5 + 0xc,local_54,5,5,param_5 + 0xc);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x559);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  return;
}

/* ---- 1005bd20 FUN_1005bd20  size=510  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'
 */
void FUN_1005bd20(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 int param_5)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined1 local_6c [12];
  undefined1 local_60 [12];
  int local_54 [3];
  undefined1 local_48 [12];
  int local_3c [3];
  undefined1 local_30 [48];
  
  ttmath::Karatsuba<3>::Mul3Big2(param_2,param_4,param_5);
  ttmath::Karatsuba<3>::Mul3Big2(param_1,param_3,param_5 + 0x18);
  iVar2 = ttmath::AddVector(param_2,param_1,3,3,local_60);
  iVar3 = ttmath::AddVector(param_4,param_3,3,3,local_6c);
  ttmath::Karatsuba<3>::Mul3Big2(local_60,local_6c,local_54);
  local_3c[0] = 0;
  local_3c[1] = 0;
  local_3c[2] = 0;
  if (iVar2 != 0) {
    iVar4 = ttmath::AddVector(local_48,local_6c,6,3,local_48);
    if (iVar4 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x533);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if (iVar3 != 0) {
    iVar4 = ttmath::AddVector(local_48,local_60,6,3,local_48);
    if (iVar4 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x539);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if ((iVar2 != 0) && (iVar3 != 0)) {
    uVar5 = 6;
    do {
      piVar1 = local_54 + uVar5;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      uVar5 = uVar5 + 1;
    } while (uVar5 < 9);
  }
  iVar2 = ttmath::SubVector(local_54,param_5 + 0x18,9,6,local_54);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x546);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  iVar2 = ttmath::SubVector(local_54,param_5,9,6,local_54);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x54a);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  iVar2 = ttmath::AddVector(param_5 + 0xc,local_54,0xb,9,param_5 + 0xc);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x55e);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  return;
}

/* ---- 1005bf20 ttmath::KaratsubaStep<3,3>::Mul3Big3  size=510  callers=1  [reversed] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'
 */
/* samp-re: reversed */

void ttmath::KaratsubaStep<3,3>::Mul3Big3
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
               int param_5)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined1 local_6c [12];
  undefined1 local_60 [12];
  int local_54 [3];
  undefined1 local_48 [12];
  int local_3c [3];
  undefined1 local_30 [48];
  
  Karatsuba<3>::Mul3Big2(param_2,param_4,param_5);
  Karatsuba<3>::Mul3Big2(param_1,param_3,param_5 + 0x18);
  iVar2 = AddVector(param_2,param_1,3,3,local_60);
  iVar3 = AddVector(param_4,param_3,3,3,local_6c);
  Karatsuba<3>::Mul3Big2(local_60,local_6c,local_54);
  local_3c[0] = 0;
  local_3c[1] = 0;
  local_3c[2] = 0;
  if (iVar2 != 0) {
    iVar4 = AddVector(local_48,local_6c,6,3,local_48);
    if (iVar4 != 0) {
      RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x533);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if (iVar3 != 0) {
    iVar4 = AddVector(local_48,local_60,6,3,local_48);
    if (iVar4 != 0) {
      RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x539);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if ((iVar2 != 0) && (iVar3 != 0)) {
    uVar5 = 6;
    do {
      piVar1 = local_54 + uVar5;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      uVar5 = uVar5 + 1;
    } while (uVar5 < 9);
  }
  iVar2 = SubVector(local_54,param_5 + 0x18,9,6,local_54);
  if (iVar2 != 0) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x546);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  iVar2 = SubVector(local_54,param_5,9,6,local_54);
  if (iVar2 != 0) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x54a);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  iVar2 = AddVector(param_5 + 0xc,local_54,9,9,param_5 + 0xc);
  if (iVar2 != 0) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x55e);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  return;
}

/* ---- 1005c140 ttmath::Karatsuba<4>::Mul3Big2  size=86  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void ttmath::Karatsuba<4>::Mul3Big2(undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  Mul2Big2(param_1,param_2,&local_20);
  *param_3 = local_20;
  param_3[1] = local_1c;
  param_3[2] = local_18;
  param_3[3] = local_14;
  param_3[4] = local_10;
  param_3[5] = local_c;
  param_3[6] = local_8;
  param_3[7] = local_4;
  return;
}

/* ---- 1005c610 ttmath::KaratsubaStep<4,3>::Mul3Big3  size=583  callers=1  [reversed] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'
 */
/* samp-re: reversed */

void ttmath::KaratsubaStep<4,3>::Mul3Big3
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
               int param_5)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined1 local_80 [16];
  undefined1 local_70 [16];
  int local_60 [4];
  undefined1 local_50 [16];
  int local_40 [4];
  undefined1 local_30 [48];
  
  Karatsuba<4>::Mul3Big2(param_2,param_4,param_5);
  Karatsuba<3>::Mul3Big2(param_1,param_3,param_5 + 0x20);
  iVar2 = AddVector(param_2,param_1,4,3,local_70);
  iVar3 = AddVector(param_4,param_3,4,3,local_80);
  Karatsuba<4>::Mul3Big2(local_70,local_80,local_60);
  local_40[0] = 0;
  local_40[1] = 0;
  local_40[2] = 0;
  local_40[3] = 0;
  if (iVar2 != 0) {
    iVar4 = AddVector(local_50,local_80,8,4,local_50);
    if (iVar4 != 0) {
      RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x533);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if (iVar3 != 0) {
    iVar4 = AddVector(local_50,local_70,8,4,local_50);
    if (iVar4 != 0) {
      RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x539);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
  }
  if ((iVar2 != 0) && (iVar3 != 0)) {
    uVar5 = 8;
    do {
      piVar1 = local_60 + uVar5;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      uVar5 = uVar5 + 1;
    } while (uVar5 < 0xc);
  }
  iVar2 = SubVector(local_60,param_5 + 0x20,0xc,6,local_60);
  if (iVar2 != 0) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x546);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  iVar2 = SubVector(local_60,param_5,0xc,8,local_60);
  if (iVar2 != 0) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x54a);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  uVar5 = 10;
  do {
    if (local_60[uVar5] != 0) {
      RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x555);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_30,&DAT_100fb47c);
    }
    uVar5 = uVar5 + 1;
  } while (uVar5 < 0xc);
  iVar2 = AddVector(param_5 + 0x10,local_60,10,10,param_5 + 0x10);
  if (iVar2 != 0) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x559);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_30,&DAT_100fb47c);
  }
  return;
}

/* ---- 1005cad0 ttmath::Karatsuba<7>::Mul3Big2  size=31  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void ttmath::Karatsuba<7>::Mul3Big2(int param_1,int param_2,undefined4 param_3)

{
  KaratsubaStep<4,3>::Mul3Big3(param_1 + 0x10,param_1,param_2 + 0x10,param_2,param_3);
  return;
}

/* ---- 1005caf0 ttmath::Karatsuba<6>::Mul3Big2  size=31  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void ttmath::Karatsuba<6>::Mul3Big2(int param_1,int param_2,undefined4 param_3)

{
  KaratsubaStep<3,3>::Mul3Big3(param_1 + 0xc,param_1,param_2 + 0xc,param_2,param_3);
  return;
}

/* ---- 1005cfc0 ttmath::KaratsubaStep<7,6>::Mul3Big3  size=631  callers=1  [reversed] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'
 */
/* samp-re: reversed */

void ttmath::KaratsubaStep<7,6>::Mul3Big3
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
               int param_5)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined1 local_bc [48];
  int local_8c [7];
  undefined1 local_70 [28];
  int local_54 [7];
  undefined1 local_38 [28];
  undefined1 local_1c [28];
  
  Karatsuba<7>::Mul3Big2(param_2,param_4,param_5);
  Karatsuba<6>::Mul3Big2(param_1,param_3,param_5 + 0x38);
  iVar2 = AddVector(param_2,param_1,7,6,local_38);
  iVar3 = AddVector(param_4,param_3,7,6,local_1c);
  Karatsuba<7>::Mul3Big2(local_38,local_1c,local_8c);
  local_54[0] = 0;
  local_54[1] = 0;
  local_54[2] = 0;
  local_54[3] = 0;
  local_54[4] = 0;
  local_54[5] = 0;
  local_54[6] = 0;
  if (iVar2 != 0) {
    iVar4 = AddVector(local_70,local_1c,0xe,7,local_70);
    if (iVar4 != 0) {
      RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x533);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_bc,&DAT_100fb47c);
    }
  }
  if (iVar3 != 0) {
    iVar4 = AddVector(local_70,local_38,0xe,7,local_70);
    if (iVar4 != 0) {
      RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x539);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_bc,&DAT_100fb47c);
    }
  }
  if ((iVar2 != 0) && (iVar3 != 0)) {
    uVar5 = 0xe;
    do {
      piVar1 = local_8c + uVar5;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      uVar5 = uVar5 + 1;
    } while (uVar5 < 0x15);
  }
  iVar2 = SubVector(local_8c,param_5 + 0x38,0x15,0xc,local_8c);
  if (iVar2 != 0) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x546);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_bc,&DAT_100fb47c);
  }
  iVar2 = SubVector(local_8c,param_5,0x15,0xe,local_8c);
  if (iVar2 != 0) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x54a);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_bc,&DAT_100fb47c);
  }
  uVar5 = 0x13;
  do {
    if (local_8c[uVar5] != 0) {
      RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x555);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_bc,&DAT_100fb47c);
    }
    uVar5 = uVar5 + 1;
  } while (uVar5 < 0x15);
  iVar2 = AddVector(param_5 + 0x1c,local_8c,0x13,0x13,param_5 + 0x1c);
  if (iVar2 != 0) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x559);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_bc,&DAT_100fb47c);
  }
  return;
}

/* ---- 1005d6f0 ttmath::KaratsubaStep<6,6>::Mul3Big3  size=549  callers=1  [reversed] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'
 */
/* samp-re: reversed */

void ttmath::KaratsubaStep<6,6>::Mul3Big3
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
               int param_5)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int local_a8 [6];
  undefined1 local_90 [24];
  int local_78 [6];
  undefined1 local_60 [48];
  undefined1 local_30 [24];
  undefined1 local_18 [24];
  
  Karatsuba<6>::Mul3Big2(param_2,param_4,param_5);
  Karatsuba<6>::Mul3Big2(param_1,param_3,param_5 + 0x30);
  iVar2 = AddVector(param_2,param_1,6,6,local_30);
  iVar3 = AddVector(param_4,param_3,6,6,local_18);
  Karatsuba<6>::Mul3Big2(local_30,local_18,local_a8);
  local_78[0] = 0;
  local_78[1] = 0;
  local_78[2] = 0;
  local_78[3] = 0;
  local_78[4] = 0;
  local_78[5] = 0;
  if (iVar2 != 0) {
    iVar4 = AddVector(local_90,local_18,0xc,6,local_90);
    if (iVar4 != 0) {
      RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x533);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_60,&DAT_100fb47c);
    }
  }
  if (iVar3 != 0) {
    iVar4 = AddVector(local_90,local_30,0xc,6,local_90);
    if (iVar4 != 0) {
      RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x539);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_60,&DAT_100fb47c);
    }
  }
  if ((iVar2 != 0) && (iVar3 != 0)) {
    uVar5 = 0xc;
    do {
      piVar1 = local_a8 + uVar5;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      uVar5 = uVar5 + 1;
    } while (uVar5 < 0x12);
  }
  iVar2 = SubVector(local_a8,param_5 + 0x30,0x12,0xc,local_a8);
  if (iVar2 != 0) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x546);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_60,&DAT_100fb47c);
  }
  iVar2 = SubVector(local_a8,param_5,0x12,0xc,local_a8);
  if (iVar2 != 0) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x54a);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_60,&DAT_100fb47c);
  }
  iVar2 = AddVector(param_5 + 0x18,local_a8,0x12,0x12,param_5 + 0x18);
  if (iVar2 != 0) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x55e);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_60,&DAT_100fb47c);
  }
  return;
}

/* ---- 1005d940 ttmath::Karatsuba<13>::Mul3Big2  size=31  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void ttmath::Karatsuba<13>::Mul3Big2(int param_1,int param_2,undefined4 param_3)

{
  KaratsubaStep<7,6>::Mul3Big3(param_1 + 0x1c,param_1,param_2 + 0x1c,param_2,param_3);
  return;
}

/* ---- 1005d960 ttmath::Karatsuba<12>::Mul3Big2  size=31  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void ttmath::Karatsuba<12>::Mul3Big2(int param_1,int param_2,undefined4 param_3)

{
  KaratsubaStep<6,6>::Mul3Big3(param_1 + 0x18,param_1,param_2 + 0x18,param_2,param_3);
  return;
}

/* ---- 1005dc30 FUN_1005dc30  size=620  callers=1  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'
 */
void FUN_1005dc30(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 int param_5)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined1 local_134 [48];
  int local_104 [13];
  undefined1 local_d0 [52];
  int local_9c [13];
  undefined1 local_68 [52];
  undefined1 local_34 [52];
  
  ttmath::Karatsuba<13>::Mul3Big2(param_2,param_4,param_5);
  ttmath::Karatsuba<13>::Mul3Big2(param_1,param_3,param_5 + 0x68);
  iVar2 = ttmath::AddVector(param_2,param_1,0xd,0xd,local_34);
  iVar3 = ttmath::AddVector(param_4,param_3,0xd,0xd,local_68);
  ttmath::Karatsuba<13>::Mul3Big2(local_34,local_68,local_104);
  local_9c[0] = 0;
  local_9c[1] = 0;
  local_9c[2] = 0;
  local_9c[3] = 0;
  local_9c[4] = 0;
  local_9c[5] = 0;
  local_9c[6] = 0;
  local_9c[7] = 0;
  local_9c[8] = 0;
  local_9c[9] = 0;
  local_9c[10] = 0;
  local_9c[0xb] = 0;
  local_9c[0xc] = 0;
  if (iVar2 != 0) {
    iVar4 = ttmath::AddVector(local_d0,local_68,0x1a,0xd,local_d0);
    if (iVar4 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x533);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_134,&DAT_100fb47c);
    }
  }
  if (iVar3 != 0) {
    iVar4 = ttmath::AddVector(local_d0,local_34,0x1a,0xd,local_d0);
    if (iVar4 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x539);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_134,&DAT_100fb47c);
    }
  }
  if ((iVar2 != 0) && (iVar3 != 0)) {
    uVar5 = 0x1a;
    do {
      piVar1 = local_104 + uVar5;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      uVar5 = uVar5 + 1;
    } while (uVar5 < 0x27);
  }
  iVar2 = ttmath::SubVector(local_104,param_5 + 0x68,0x27,0x1a,local_104);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x546);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_134,&DAT_100fb47c);
  }
  iVar2 = ttmath::SubVector(local_104,param_5,0x27,0x1a,local_104);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x54a);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_134,&DAT_100fb47c);
  }
  iVar2 = ttmath::AddVector(param_5 + 0x34,local_104,0x27,0x27,param_5 + 0x34);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x55e);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_134,&DAT_100fb47c);
  }
  return;
}

/* ---- 1005dea0 ttmath::KaratsubaStep<13,12>::Mul3Big3  size=673  callers=1  [reversed] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'
 */
/* samp-re: reversed */

void ttmath::KaratsubaStep<13,12>::Mul3Big3
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
               int param_5)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined1 local_134 [48];
  int local_104 [13];
  undefined1 local_d0 [52];
  int local_9c [13];
  undefined1 local_68 [52];
  undefined1 local_34 [52];
  
  Karatsuba<13>::Mul3Big2(param_2,param_4,param_5);
  Karatsuba<12>::Mul3Big2(param_1,param_3,param_5 + 0x68);
  iVar2 = AddVector(param_2,param_1,0xd,0xc,local_34);
  iVar3 = AddVector(param_4,param_3,0xd,0xc,local_68);
  Karatsuba<13>::Mul3Big2(local_34,local_68,local_104);
  local_9c[0] = 0;
  local_9c[1] = 0;
  local_9c[2] = 0;
  local_9c[3] = 0;
  local_9c[4] = 0;
  local_9c[5] = 0;
  local_9c[6] = 0;
  local_9c[7] = 0;
  local_9c[8] = 0;
  local_9c[9] = 0;
  local_9c[10] = 0;
  local_9c[0xb] = 0;
  local_9c[0xc] = 0;
  if (iVar2 != 0) {
    iVar4 = AddVector(local_d0,local_68,0x1a,0xd,local_d0);
    if (iVar4 != 0) {
      RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x533);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_134,&DAT_100fb47c);
    }
  }
  if (iVar3 != 0) {
    iVar4 = AddVector(local_d0,local_34,0x1a,0xd,local_d0);
    if (iVar4 != 0) {
      RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x539);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_134,&DAT_100fb47c);
    }
  }
  if ((iVar2 != 0) && (iVar3 != 0)) {
    uVar5 = 0x1a;
    do {
      piVar1 = local_104 + uVar5;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      uVar5 = uVar5 + 1;
    } while (uVar5 < 0x27);
  }
  iVar2 = SubVector(local_104,param_5 + 0x68,0x27,0x18,local_104);
  if (iVar2 != 0) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x546);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_134,&DAT_100fb47c);
  }
  iVar2 = SubVector(local_104,param_5,0x27,0x1a,local_104);
  if (iVar2 != 0) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x54a);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_134,&DAT_100fb47c);
  }
  uVar5 = 0x25;
  do {
    if (local_104[uVar5] != 0) {
      RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x555);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_134,&DAT_100fb47c);
    }
    uVar5 = uVar5 + 1;
  } while (uVar5 < 0x27);
  iVar2 = AddVector(param_5 + 0x34,local_104,0x25,0x25,param_5 + 0x34);
  if (iVar2 != 0) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x559);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_134,&DAT_100fb47c);
  }
  return;
}

/* ---- 1005e3f0 FUN_1005e3f0  size=31  callers=1  [library] ----
 */
void FUN_1005e3f0(int param_1,int param_2,undefined4 param_3)

{
  FUN_1005dc30(param_1 + 0x34,param_1,param_2 + 0x34,param_2,param_3);
  return;
}

/* ---- 1005e410 ttmath::Karatsuba<25>::Mul3Big2  size=31  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void ttmath::Karatsuba<25>::Mul3Big2(int param_1,int param_2,undefined4 param_3)

{
  KaratsubaStep<13,12>::Mul3Big3(param_1 + 0x34,param_1,param_2 + 0x34,param_2,param_3);
  return;
}

/* ---- 1005e430 FUN_1005e430  size=779  callers=1  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'
 */
void FUN_1005e430(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 int param_5)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined1 local_238 [48];
  int local_208 [26];
  undefined1 local_1a0 [104];
  int local_138 [26];
  undefined1 local_d0 [104];
  undefined1 local_68 [104];
  
  FUN_1005e3f0(param_2,param_4,param_5);
  ttmath::Karatsuba<25>::Mul3Big2(param_1,param_3,param_5 + 0xd0);
  iVar2 = ttmath::AddVector(param_2,param_1,0x1a,0x19,local_68);
  iVar3 = ttmath::AddVector(param_4,param_3,0x1a,0x19,local_d0);
  FUN_1005e3f0(local_68,local_d0,local_208);
  local_138[0] = 0;
  local_138[1] = 0;
  local_138[2] = 0;
  local_138[3] = 0;
  local_138[4] = 0;
  local_138[5] = 0;
  local_138[6] = 0;
  local_138[7] = 0;
  local_138[8] = 0;
  local_138[9] = 0;
  local_138[10] = 0;
  local_138[0xb] = 0;
  local_138[0xc] = 0;
  local_138[0xd] = 0;
  local_138[0xe] = 0;
  local_138[0xf] = 0;
  local_138[0x10] = 0;
  local_138[0x11] = 0;
  local_138[0x12] = 0;
  local_138[0x13] = 0;
  local_138[0x14] = 0;
  local_138[0x15] = 0;
  local_138[0x16] = 0;
  local_138[0x17] = 0;
  local_138[0x18] = 0;
  local_138[0x19] = 0;
  if (iVar2 != 0) {
    iVar4 = ttmath::AddVector(local_1a0,local_d0,0x34,0x1a,local_1a0);
    if (iVar4 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x533);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_238,&DAT_100fb47c);
    }
  }
  if (iVar3 != 0) {
    iVar4 = ttmath::AddVector(local_1a0,local_68,0x34,0x1a,local_1a0);
    if (iVar4 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x539);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_238,&DAT_100fb47c);
    }
  }
  if ((iVar2 != 0) && (iVar3 != 0)) {
    uVar5 = 0x34;
    while( true ) {
      piVar1 = local_208 + uVar5;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      piVar1 = local_208 + uVar5 + 1;
      *piVar1 = *piVar1 + 1;
      if ((*piVar1 != 0) || (uVar5 = uVar5 + 2, 0x4d < uVar5)) break;
    }
  }
  iVar2 = ttmath::SubVector(local_208,param_5 + 0xd0,0x4e,0x32,local_208);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x546);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_238,&DAT_100fb47c);
  }
  iVar2 = ttmath::SubVector(local_208,param_5,0x4e,0x34,local_208);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x54a);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_238,&DAT_100fb47c);
  }
  uVar5 = 0x4c;
  do {
    if (local_208[uVar5] != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x555);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_238,&DAT_100fb47c);
    }
    uVar5 = uVar5 + 1;
  } while (uVar5 < 0x4e);
  iVar2 = ttmath::AddVector(param_5 + 0x68,local_208,0x4c,0x4c,param_5 + 0x68);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x559);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_238,&DAT_100fb47c);
  }
  return;
}

/* ---- 1005ed30 ttmath::KaratsubaStep<25,25>::Mul3Big3  size=735  callers=1  [reversed] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'
 */
/* samp-re: reversed */

void ttmath::KaratsubaStep<25,25>::Mul3Big3
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
               int param_5)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined1 local_224 [48];
  int local_1f4 [25];
  undefined1 local_190 [100];
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  undefined4 local_110;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_104;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined1 local_c8 [100];
  undefined1 local_64 [100];
  
  Karatsuba<25>::Mul3Big2(param_2,param_4,param_5);
  Karatsuba<25>::Mul3Big2(param_1,param_3,param_5 + 200);
  iVar2 = AddVector(param_2,param_1,0x19,0x19,local_64);
  iVar3 = AddVector(param_4,param_3,0x19,0x19,local_c8);
  Karatsuba<25>::Mul3Big2(local_64,local_c8,local_1f4);
  local_12c = 0;
  local_128 = 0;
  local_124 = 0;
  local_120 = 0;
  local_11c = 0;
  local_118 = 0;
  local_114 = 0;
  local_110 = 0;
  local_10c = 0;
  local_108 = 0;
  local_104 = 0;
  local_100 = 0;
  local_fc = 0;
  local_f8 = 0;
  local_f4 = 0;
  local_f0 = 0;
  local_ec = 0;
  local_e8 = 0;
  local_e4 = 0;
  local_e0 = 0;
  local_dc = 0;
  local_d8 = 0;
  local_d4 = 0;
  local_d0 = 0;
  local_cc = 0;
  if (iVar2 != 0) {
    iVar4 = AddVector(local_190,local_c8,0x32,0x19,local_190);
    if (iVar4 != 0) {
      RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x533);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_224,&DAT_100fb47c);
    }
  }
  if (iVar3 != 0) {
    iVar4 = AddVector(local_190,local_64,0x32,0x19,local_190);
    if (iVar4 != 0) {
      RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x539);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_224,&DAT_100fb47c);
    }
  }
  if ((iVar2 != 0) && (iVar3 != 0)) {
    uVar5 = 0x32;
    while( true ) {
      piVar1 = local_1f4 + uVar5;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      piVar1 = local_1f4 + uVar5 + 1;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      piVar1 = local_1f4 + uVar5 + 2;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      piVar1 = local_1f4 + uVar5 + 3;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      piVar1 = local_1f4 + uVar5 + 4;
      *piVar1 = *piVar1 + 1;
      if ((*piVar1 != 0) || (uVar5 = uVar5 + 5, 0x4a < uVar5)) break;
    }
  }
  iVar2 = SubVector(local_1f4,param_5 + 200,0x4b,0x32,local_1f4);
  if (iVar2 != 0) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x546);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_224,&DAT_100fb47c);
  }
  iVar2 = SubVector(local_1f4,param_5,0x4b,0x32,local_1f4);
  if (iVar2 != 0) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x54a);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_224,&DAT_100fb47c);
  }
  iVar2 = AddVector(param_5 + 100,local_1f4,0x4b,0x4b,param_5 + 100);
  if (iVar2 != 0) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x55e);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_224,&DAT_100fb47c);
  }
  return;
}

/* ---- 1005f010 FUN_1005f010  size=31  callers=1  [library] ----
 */
void FUN_1005f010(int param_1,int param_2,undefined4 param_3)

{
  FUN_1005e430(param_1 + 0x68,param_1,param_2 + 0x68,param_2,param_3);
  return;
}

/* ---- 1005f030 ttmath::Karatsuba<50>::Mul3Big2  size=31  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void ttmath::Karatsuba<50>::Mul3Big2(int param_1,int param_2,undefined4 param_3)

{
  KaratsubaStep<25,25>::Mul3Big3(param_1 + 100,param_1,param_2 + 100,param_2,param_3);
  return;
}

/* ---- 1005f050 FUN_1005f050  size=624  callers=0  [library] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'
 */
void FUN_1005f050(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 int param_5)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined1 local_440 [48];
  int local_410 [51];
  undefined1 local_344 [204];
  undefined4 local_278 [47];
  int aiStack_1bc [5];
  undefined1 local_1a8 [208];
  undefined1 local_d8 [212];
  
  FUN_1005f010(param_2,param_4,param_5);
  ttmath::Karatsuba<50>::Mul3Big2(param_1,param_3,param_5 + 0x198);
  iVar2 = ttmath::AddVector(param_2,param_1,0x33,0x32,local_d8);
  iVar3 = ttmath::AddVector(param_4,param_3,0x33,0x32,local_1a8);
  FUN_1005f010(local_d8,local_1a8,local_410);
  puVar6 = local_278;
  for (iVar5 = 0x33; iVar5 != 0; iVar5 = iVar5 + -1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
  if (iVar2 != 0) {
    iVar5 = ttmath::AddVector(local_344,local_1a8,0x66,0x33,local_344);
    if (iVar5 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x533);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_440,&DAT_100fb47c);
    }
  }
  if (iVar3 != 0) {
    iVar5 = ttmath::AddVector(local_344,local_d8,0x66,0x33,local_344);
    if (iVar5 != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x539);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_440,&DAT_100fb47c);
    }
  }
  if ((iVar2 != 0) && (iVar3 != 0)) {
    uVar4 = 0x66;
    while( true ) {
      piVar1 = local_410 + uVar4;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      piVar1 = local_410 + uVar4 + 1;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      piVar1 = local_410 + uVar4 + 2;
      *piVar1 = *piVar1 + 1;
      if ((*piVar1 != 0) || (uVar4 = uVar4 + 3, 0x98 < uVar4)) break;
    }
  }
  iVar2 = ttmath::SubVector(local_410,param_5 + 0x198,0x99,100,local_410);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x546);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_440,&DAT_100fb47c);
  }
  iVar2 = ttmath::SubVector(local_410,param_5,0x99,0x66,local_410);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x54a);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_440,&DAT_100fb47c);
  }
  uVar4 = 0x95;
  do {
    if (local_410[uVar4] != 0) {
      ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x555);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_440,&DAT_100fb47c);
    }
    uVar4 = uVar4 + 1;
  } while (uVar4 < 0x99);
  iVar2 = ttmath::AddVector(param_5 + 0xcc,local_410,0x95,0x95,param_5 + 0xcc);
  if (iVar2 != 0) {
    ttmath::RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x559);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_440,&DAT_100fb47c);
  }
  return;
}

/* ---- 1005f2c0 ttmath::KaratsubaStep<50,50>::Mul3Big3  size=575  callers=1  [reversed] ----
 * strings: 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'; 'c:\\sampcvs\\main\\ttmath\\ttmathuint.h'
 */
/* samp-re: reversed */

void ttmath::KaratsubaStep<50,50>::Mul3Big3
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
               int param_5)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined1 local_420 [48];
  int local_3f0 [50];
  undefined1 local_328 [200];
  undefined4 local_260 [50];
  undefined1 local_198 [200];
  undefined1 local_d0 [204];
  
  Karatsuba<50>::Mul3Big2(param_2,param_4,param_5);
  Karatsuba<50>::Mul3Big2(param_1,param_3,param_5 + 400);
  iVar2 = AddVector(param_2,param_1,0x32,0x32,local_d0);
  iVar3 = AddVector(param_4,param_3,0x32,0x32,local_198);
  Karatsuba<50>::Mul3Big2(local_d0,local_198,local_3f0);
  puVar6 = local_260;
  for (iVar5 = 0x32; iVar5 != 0; iVar5 = iVar5 + -1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
  if (iVar2 != 0) {
    iVar5 = AddVector(local_328,local_198,100,0x32,local_328);
    if (iVar5 != 0) {
      RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x533);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_420,&DAT_100fb47c);
    }
  }
  if (iVar3 != 0) {
    iVar5 = AddVector(local_328,local_d0,100,0x32,local_328);
    if (iVar5 != 0) {
      RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x539);
                    /* WARNING: Subroutine does not return */
      __CxxThrowException_8(local_420,&DAT_100fb47c);
    }
  }
  if ((iVar2 != 0) && (iVar3 != 0)) {
    uVar4 = 100;
    while( true ) {
      piVar1 = local_3f0 + uVar4;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      piVar1 = local_3f0 + uVar4 + 1;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      piVar1 = local_3f0 + uVar4 + 2;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      piVar1 = local_3f0 + uVar4 + 3;
      *piVar1 = *piVar1 + 1;
      if (*piVar1 != 0) break;
      piVar1 = local_3f0 + uVar4 + 4;
      *piVar1 = *piVar1 + 1;
      if ((*piVar1 != 0) || (uVar4 = uVar4 + 5, 0x95 < uVar4)) break;
    }
  }
  iVar2 = SubVector(local_3f0,param_5 + 400,0x96,100,local_3f0);
  if (iVar2 != 0) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x546);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_420,&DAT_100fb47c);
  }
  iVar2 = SubVector(local_3f0,param_5,0x96,100,local_3f0);
  if (iVar2 != 0) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x54a);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_420,&DAT_100fb47c);
  }
  iVar2 = AddVector(param_5 + 200,local_3f0,0x96,0x96,param_5 + 200);
  if (iVar2 != 0) {
    RuntimeError::RuntimeError("c:\\sampcvs\\main\\ttmath\\ttmathuint.h",0x55e);
                    /* WARNING: Subroutine does not return */
    __CxxThrowException_8(local_420,&DAT_100fb47c);
  }
  return;
}

/* ---- 1005f500 ttmath::Karatsuba<100>::Mul3Big2  size=35  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void ttmath::Karatsuba<100>::Mul3Big2(int param_1,int param_2,undefined4 param_3)

{
  KaratsubaStep<50,50>::Mul3Big3(param_1 + 200,param_1,param_2 + 200,param_2,param_3);
  return;
}

/* ---- 1005f550 ttmath::UInt<100>::MulFastestBig  size=185  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void ttmath::UInt<100>::MulFastestBig(int param_1,undefined4 *param_2)

{
  int *piVar1;
  uint uVar2;
  int in_ECX;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  piVar1 = (int *)(in_ECX + 0x18c);
  uVar6 = 100;
  do {
    if (*piVar1 != 0) break;
    uVar6 = uVar6 - 1;
    piVar1 = piVar1 + -1;
  } while (uVar6 != 0);
  uVar4 = 100;
  piVar1 = (int *)(param_1 + 0x18c);
  do {
    if (*piVar1 != 0) break;
    uVar4 = uVar4 - 1;
    piVar1 = piVar1 + -1;
  } while (uVar4 != 0);
  if ((uVar6 == 0) || (uVar4 == 0)) {
    for (iVar3 = 200; iVar3 != 0; iVar3 = iVar3 + -1) {
      *param_2 = 0;
      param_2 = param_2 + 1;
    }
    return;
  }
  uVar5 = 0;
  if (uVar6 != 0) {
    do {
      if (*(int *)(in_ECX + uVar5 * 4) != 0) break;
      uVar5 = uVar5 + 1;
    } while (uVar5 < uVar6);
  }
  uVar2 = 0;
  if (uVar4 != 0) {
    do {
      if (*(int *)(param_1 + uVar2 * 4) != 0) break;
      uVar2 = uVar2 + 1;
    } while (uVar2 < uVar4);
  }
  if ((2 < uVar6 - uVar5) && (2 < uVar4 - uVar2)) {
    Karatsuba<100>::Mul3Big2(in_ECX,param_1,param_2);
    return;
  }
  Karatsuba<100>::Mul2Big3(in_ECX,param_1,param_2,uVar5,uVar6,uVar2,uVar4);
  return;
}

/* ---- 1005f680 ttmath::UInt<100>::MulFastest  size=96  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 ttmath::UInt<100>::MulFastest(undefined4 param_1)

{
  uint uVar1;
  int *in_ECX;
  int iVar2;
  int *piVar3;
  int local_320 [100];
  int aiStack_190 [100];
  
  MulFastestBig(param_1,local_320);
  piVar3 = local_320;
  for (iVar2 = 100; iVar2 != 0; iVar2 = iVar2 + -1) {
    *in_ECX = *piVar3;
    piVar3 = piVar3 + 1;
    in_ECX = in_ECX + 1;
  }
  uVar1 = 100;
  do {
    if (local_320[uVar1] != 0) {
      return 1;
    }
    uVar1 = uVar1 + 1;
  } while (uVar1 < 200);
  return 0;
}

/* ---- 1005f730 ttmath::UInt<100>::FromString  size=287  callers=1  [reversed] ----
 */
/* samp-re: reversed */

bool ttmath::UInt<100>::FromString
               (char *param_1,uint param_2,undefined4 *param_3,undefined1 *param_4)

{
  char cVar1;
  undefined4 *in_ECX;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  uint *puVar5;
  uint local_328;
  undefined4 local_324 [99];
  uint local_198 [101];
  
  puVar4 = local_324;
  for (iVar2 = 99; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = 0;
    puVar4 = puVar4 + 1;
  }
  for (iVar2 = 100; iVar2 != 0; iVar2 = iVar2 + -1) {
    *in_ECX = 0;
    in_ECX = in_ECX + 1;
  }
  local_328 = param_2;
  iVar2 = 0;
  puVar5 = local_198;
  for (iVar3 = 100; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar5 = 0;
    puVar5 = puVar5 + 1;
  }
  for (; (((cVar1 = *param_1, cVar1 == ' ' || (cVar1 == '\t')) || (cVar1 == '\r')) ||
         (cVar1 == '\n')); param_1 = param_1 + 1) {
  }
  if (param_3 != (undefined4 *)0x0) {
    *param_3 = param_1;
  }
  if (param_4 != (undefined1 *)0x0) {
    *param_4 = 0;
  }
  if ((param_2 < 2) || (0x10 < param_2)) {
    return true;
  }
  do {
    local_198[0] = (uint)*param_1;
    if ((local_198[0] < 0x30) || (0x39 < local_198[0])) {
      if ((local_198[0] < 0x61) || (0x7a < local_198[0])) {
        if ((local_198[0] < 0x41) || (0x5a < local_198[0])) {
LAB_1005f828:
          if (param_3 != (undefined4 *)0x0) {
            *param_3 = param_1;
          }
          return iVar2 != 0;
        }
        local_198[0] = local_198[0] - 0x37;
      }
      else {
        local_198[0] = local_198[0] - 0x57;
      }
    }
    else {
      local_198[0] = local_198[0] - 0x30;
    }
    if ((param_2 <= local_198[0]) || (local_198[0] == 0xffffffff)) goto LAB_1005f828;
    if (param_4 != (undefined1 *)0x0) {
      *param_4 = 1;
    }
    if (iVar2 == 0) {
      iVar3 = MulFastest(&local_328);
      iVar2 = Add(local_198,0);
      iVar2 = iVar2 + iVar3;
    }
    param_1 = param_1 + 1;
  } while( true );
}

/* ---- 1005f860 RakNet::GenerateGPCI  size=446  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void RakNet::GenerateGPCI(char *param_1,char *param_2,int param_3)

{
  char cVar1;
  byte bVar2;
  char *pcVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  int iVar7;
  undefined4 local_260;
  void *local_25c;
  undefined4 local_258;
  undefined4 local_254;
  undefined4 local_250;
  undefined4 local_24c;
  void *local_248;
  undefined4 local_244;
  undefined4 local_240;
  undefined4 local_23c;
  undefined4 local_238;
  uint local_234;
  undefined1 local_230 [548];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e3f9b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  SHA1::SHA1();
  local_260 = 0;
  local_25c = (void *)0x0;
  local_258 = 0;
  local_254 = 0;
  local_250 = 0;
  local_4 = 0;
  pcVar3 = param_2;
  do {
    cVar1 = *pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '\0');
  SHA1::Input_char_(param_2,(int)pcVar3 - (int)(param_2 + 1));
  SHA1::Result(&local_260);
  local_24c = local_260;
  local_248 = local_25c;
  local_244 = local_258;
  local_240 = local_254;
  local_23c = local_250;
  iVar7 = 0;
  do {
    bVar2 = *(byte *)((int)&local_24c + iVar7);
    bVar5 = bVar2 & 3;
    bVar4 = bVar2 >> 2 & 3;
    bVar6 = bVar2 >> 4 & 3;
    bVar2 = bVar2 >> 6;
    if (bVar4 < bVar5) {
      bVar4 = bVar5 << 2 | bVar4;
    }
    else {
      bVar4 = bVar4 << 2 | bVar5;
    }
    if (bVar2 < bVar6) {
      bVar2 = bVar6 << 2 | bVar2;
    }
    else {
      bVar2 = bVar2 << 2 | bVar6;
    }
    *(byte *)((int)&local_24c + iVar7) = bVar2 << 4 | bVar4;
    iVar7 = iVar7 + 1;
  } while (iVar7 != 0x14);
  if (g_pNetGame == 0) {
    param_3 = param_3 + -1;
  }
  DigestToHex(local_230,&local_24c);
  ttmath::UInt<100>::FromString(local_230,0x10,0,0);
  ttmath::UInt<100>::MulInt(param_3);
  iVar7 = ttmath::UInt<100>::ToStringValue(&local_24c,0x10);
  if (*(uint *)(iVar7 + 0x18) < 0x10) {
    pcVar3 = (char *)(iVar7 + 4);
  }
  else {
    pcVar3 = *(char **)(iVar7 + 4);
  }
  do {
    cVar1 = *pcVar3;
    pcVar3 = pcVar3 + 1;
    *param_1 = cVar1;
    param_1 = param_1 + 1;
  } while (cVar1 != '\0');
  if (0xf < local_234) {
    crt::Delete(local_248);
  }
  local_234 = 0xf;
  local_238 = 0;
  local_248 = (void *)((uint)local_248 & 0xffffff00);
  local_4 = 0xffffffff;
  SHA1::~SHA1();
  ExceptionList = local_c;
  return;
}

