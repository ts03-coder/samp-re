/*
 * Module: lib/DXUT (lib-modified)
 * Range: 0x10075750-0x1009C000
 * Notes: DirectX SDK DXUT + DXUTgui + IME; modified (sampgui.png)
 * Functions: 777
 */

/* ---- 10075750 FUN_10075750  size=89  callers=1  [library] ----
 */
void FUN_10075750(float *param_1,float *param_2,float *param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  
  fVar1 = param_2[2];
  fVar2 = *param_3;
  fVar3 = param_3[2];
  fVar4 = *param_2;
  fVar5 = *param_2;
  fVar6 = param_3[1];
  fVar7 = *param_3;
  fVar8 = param_2[1];
  *param_1 = param_3[2] * param_2[1] - param_2[2] * param_3[1];
  param_1[1] = fVar1 * fVar2 - fVar3 * fVar4;
  param_1[2] = fVar5 * fVar6 - fVar7 * fVar8;
  return;
}

/* ---- 100757f0 FUN_100757f0  size=214  callers=0  [library] ----
 * strings: 'Software\\Microsoft\\DirectX SDK'; 'DX9S4SDK Samples Path'; 'DX81SDK Samples Path'; 'DX8SDK Samples Path'; '\\D3DIM\\Media\\'
 */
undefined * FUN_100757f0(void)

{
  LSTATUS LVar1;
  HKEY local_c;
  DWORD local_8;
  DWORD local_4;
  
  local_8 = 0x104;
  LVar1 = RegOpenKeyExA((HKEY)0x80000002,"Software\\Microsoft\\DirectX SDK",0,0x20019,&local_c);
  if (LVar1 != 0) {
    return &DAT_10140c98;
  }
  LVar1 = RegQueryValueExA(local_c,"DX9S4SDK Samples Path",(LPDWORD)0x0,&local_4,&DAT_10140b80,
                           &local_8);
  if (LVar1 != 0) {
    LVar1 = RegQueryValueExA(local_c,"DX81SDK Samples Path",(LPDWORD)0x0,&local_4,&DAT_10140b80,
                             &local_8);
    if (LVar1 != 0) {
      LVar1 = RegQueryValueExA(local_c,"DX8SDK Samples Path",(LPDWORD)0x0,&local_4,&DAT_10140b80,
                               &local_8);
      if (LVar1 != 0) {
        RegCloseKey(local_c);
        return &DAT_10140c98;
      }
    }
  }
  RegCloseKey(local_c);
  lstrcatA(&DAT_10140b80,"\\D3DIM\\Media\\");
  return &DAT_10140b80;
}

/* ---- 100759c0 FUN_100759c0  size=141  callers=0  [library] ----
 */
undefined4 FUN_100759c0(float *param_1,float param_2,float param_3,float param_4,float param_5)

{
  int iVar1;
  float *pfVar2;
  float10 fVar3;
  float10 fVar4;
  
  if (0.01 <= ABS(param_5 - param_4)) {
    fVar3 = (float10)fsin((float10)param_2 * (float10)0.5);
    if ((float10)0.01 <= ABS(fVar3)) {
      param_5 = param_5 / (param_5 - param_4);
      pfVar2 = param_1;
      for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
        *pfVar2 = 0.0;
        pfVar2 = pfVar2 + 1;
      }
      param_1[0xb] = 1.0;
      fVar4 = (float10)fcos((float10)(float)((float10)param_2 * (float10)0.5));
      *param_1 = (float)((float10)param_3 * (fVar4 / (float10)(float)fVar3));
      param_1[5] = (float)(fVar4 / (float10)(float)fVar3);
      param_1[10] = param_5;
      param_1[0xe] = -(param_5 * param_4);
      return 0;
    }
  }
  return 0x80070057;
}

/* ---- 10075c50 FUN_10075c50  size=756  callers=0  [library] ----
 */
undefined4 FUN_10075c50(float *param_1,float *param_2,float *param_3,float *param_4)

{
  float fVar1;
  float fVar2;
  float local_30;
  float local_2c;
  float local_28;
  float local_24;
  float local_20;
  float local_1c;
  float local_18;
  float local_14;
  float local_10;
  float local_4;
  
  local_24 = *param_3 - *param_2;
  local_20 = param_3[1] - param_2[1];
  fVar1 = param_3[2] - param_2[2];
  local_1c = SQRT(local_20 * local_20 + fVar1 * fVar1 + local_24 * local_24);
  if (local_1c < 1e-06) {
    return 0x80070057;
  }
  local_1c = 1.0 / local_1c;
  local_24 = local_1c * local_24;
  local_20 = local_20 * local_1c;
  local_1c = local_1c * fVar1;
  fVar1 = local_24 * *param_4 + local_20 * param_4[1] + local_1c * param_4[2];
  local_14 = local_20 * fVar1;
  local_10 = local_1c * fVar1;
  local_30 = *param_4 - local_24 * fVar1;
  local_2c = param_4[1] - local_14;
  local_28 = param_4[2] - local_10;
  fVar1 = SQRT(local_30 * local_30 + local_2c * local_2c + local_28 * local_28);
  if (fVar1 < 1e-06) {
    fVar2 = local_1c * local_20;
    local_30 = -(local_24 * local_20);
    local_2c = 1.0 - local_20 * local_20;
    local_28 = -fVar2;
    fVar1 = SQRT(local_30 * local_30 + local_2c * local_2c + local_28 * local_28);
    local_18 = local_30;
    local_14 = local_2c;
    local_10 = local_28;
    local_4 = fVar2;
    if (fVar1 < 1e-06) {
      local_4 = local_1c * local_1c;
      local_30 = -(local_24 * local_1c);
      local_2c = -fVar2;
      local_28 = 1.0 - local_4;
      fVar1 = SQRT(local_30 * local_30 + local_2c * local_2c + local_28 * local_28);
      local_18 = local_30;
      local_14 = local_2c;
      local_10 = local_28;
      if (fVar1 < 1e-06) {
        return 0x80070057;
      }
    }
  }
  fVar1 = 1.0 / fVar1;
  local_30 = local_30 * fVar1;
  local_2c = local_2c * fVar1;
  local_28 = fVar1 * local_28;
  FUN_10075750(&local_18,&local_30,&local_24);
  param_1[0xe] = 0.0;
  param_1[0xd] = 0.0;
  param_1[0xc] = 0.0;
  param_1[7] = 0.0;
  param_1[3] = 0.0;
  param_1[0xb] = 0.0;
  *param_1 = local_18;
  param_1[1] = local_30;
  param_1[2] = local_24;
  param_1[4] = local_14;
  param_1[5] = local_2c;
  param_1[6] = local_20;
  param_1[8] = local_10;
  param_1[0xf] = 1.0;
  param_1[9] = local_28;
  param_1[10] = local_1c;
  param_1[0xc] = -(local_14 * param_2[1] + local_18 * *param_2 + local_10 * param_2[2]);
  param_1[0xd] = -(local_2c * param_2[1] + local_30 * *param_2 + local_28 * param_2[2]);
  param_1[0xe] = -(local_20 * param_2[1] + local_24 * *param_2 + local_1c * param_2[2]);
  return 0;
}

/* ---- 10075f50 FUN_10075f50  size=274  callers=0  [library] ----
 */
void FUN_10075f50(float *param_1,float *param_2,float param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float10 fVar5;
  float10 fVar6;
  float10 fVar7;
  float10 fVar8;
  
  fVar5 = (float10)fcos((float10)param_3);
  fVar6 = (float10)fsin((float10)param_3);
  fVar7 = (float10)1.0 /
          SQRT((float10)param_2[2] * (float10)param_2[2] +
               (float10)param_2[1] * (float10)param_2[1] + (float10)*param_2 * (float10)*param_2);
  fVar1 = (float)(fVar7 * (float10)*param_2);
  fVar8 = fVar7 * (float10)param_2[1];
  fVar2 = (float)(fVar7 * (float10)param_2[2]);
  fVar3 = (float)((float10)1.0 - fVar5);
  *param_1 = (float)((float10)fVar1 * (float10)fVar1 * (float10)fVar3 + fVar5);
  fVar7 = (float10)fVar1 * fVar8 * (float10)fVar3;
  param_1[1] = (float)(fVar7 - (float10)fVar2 * fVar6);
  fVar4 = fVar2 * fVar1 * fVar3;
  param_1[2] = (float)(fVar8 * fVar6 + (float10)fVar4);
  param_1[4] = (float)((float10)fVar2 * fVar6 + fVar7);
  param_1[5] = (float)(fVar8 * fVar8 * (float10)fVar3 + fVar5);
  fVar7 = (float10)fVar2 * fVar8 * (float10)fVar3;
  param_1[6] = (float)(fVar7 - (float10)fVar1 * fVar6);
  param_1[0xb] = 0.0;
  param_1[7] = 0.0;
  param_1[3] = 0.0;
  param_1[0xe] = 0.0;
  param_1[8] = fVar4 - (float)(fVar8 * fVar6);
  param_1[0xd] = 0.0;
  param_1[0xc] = 0.0;
  param_1[0xf] = 1.0;
  param_1[9] = (float)((float10)fVar1 * fVar6 + fVar7);
  param_1[10] = (float)((float10)fVar2 * (float10)fVar2 * (float10)fVar3 + fVar5);
  return;
}

/* ---- 10076070 FUN_10076070  size=238  callers=1  [library] ----
 * strings: 'Software\\Microsoft\\DirectX SDK'; 'DX9S4SDK Samples Path'
 */
undefined4 FUN_10076070(HKEY param_1,DWORD param_2)

{
  HKEY lpData;
  DWORD DVar1;
  LPBYTE pBVar2;
  LSTATUS LVar3;
  int iVar4;
  int iVar5;
  LPBYTE pBVar6;
  DWORD local_8;
  DWORD local_4;
  
  DVar1 = param_2;
  lpData = param_1;
  if ((param_1 == (HKEY)0x0) || ((int)param_2 < 1)) {
    return 0x80070057;
  }
  lstrcpyA((LPSTR)param_1,"");
  LVar3 = RegOpenKeyExA((HKEY)0x80000002,"Software\\Microsoft\\DirectX SDK",0,0x20019,&param_1);
  if (LVar3 != 0) {
    return 0x80004005;
  }
  local_8 = DVar1;
  LVar3 = RegQueryValueExA(param_1,"DX9S4SDK Samples Path",(LPDWORD)0x0,&local_4,(LPBYTE)lpData,
                           &local_8);
  *(BYTE *)((int)lpData + (DVar1 - 1)) = '\0';
  RegCloseKey(param_1);
  if (LVar3 != 0) {
    return 0x80004005;
  }
  iVar4 = lstrlenA((LPCSTR)lpData);
  iVar5 = lstrlenA("\\Media\\");
  if (iVar4 + iVar5 < (int)DVar1) {
    pBVar2 = (LPBYTE)((int)&lpData[-1].unused + 3);
    do {
      pBVar6 = pBVar2;
      pBVar2 = pBVar6 + 1;
    } while (pBVar6[1] != '\0');
    builtin_memcpy(pBVar6 + 1,"\\Media\\",8);
    return 0;
  }
  return 0x80070057;
}

/* ---- 10076160 FUN_10076160  size=376  callers=1  [library] ----
 * strings: '..\\%s'; '..\\..\\%s'; '..\\..\\%s'; '%s\\%s'; '%s\\..\\%s'; '%s\\..\\..\\%s'; '%s\\..\\%s\\%s'; '%s\\..\\..\\%s\\%s'
 */
bool FUN_10076160(char *param_1,size_t param_2,char *param_3,undefined4 param_4,undefined4 param_5,
                 undefined4 param_6)

{
  DWORD DVar1;
  
  _strncpy(param_1,param_3,param_2);
  param_1[param_2 - 1] = '\0';
  DVar1 = GetFileAttributesA(param_1);
  if (DVar1 == 0xffffffff) {
    __snprintf(param_1,param_2,"..\\%s",param_3);
    param_1[param_2 - 1] = '\0';
    DVar1 = GetFileAttributesA(param_1);
    if (DVar1 == 0xffffffff) {
      __snprintf(param_1,param_2,"..\\..\\%s",param_3);
      param_1[param_2 - 1] = '\0';
      DVar1 = GetFileAttributesA(param_1);
      if (DVar1 == 0xffffffff) {
        __snprintf(param_1,param_2,"..\\..\\%s",param_3);
        param_1[param_2 - 1] = '\0';
        DVar1 = GetFileAttributesA(param_1);
        if (DVar1 == 0xffffffff) {
          __snprintf(param_1,param_2,"%s\\%s",param_4,param_3);
          param_1[param_2 - 1] = '\0';
          DVar1 = GetFileAttributesA(param_1);
          if (DVar1 == 0xffffffff) {
            __snprintf(param_1,param_2,"%s\\..\\%s",param_4,param_3);
            param_1[param_2 - 1] = '\0';
            DVar1 = GetFileAttributesA(param_1);
            if (DVar1 == 0xffffffff) {
              __snprintf(param_1,param_2,"%s\\..\\..\\%s",param_4,param_3);
              param_1[param_2 - 1] = '\0';
              DVar1 = GetFileAttributesA(param_1);
              if (DVar1 == 0xffffffff) {
                __snprintf(param_1,param_2,"%s\\..\\%s\\%s",param_4,param_5,param_3);
                param_1[param_2 - 1] = '\0';
                DVar1 = GetFileAttributesA(param_1);
                if (DVar1 == 0xffffffff) {
                  __snprintf(param_1,param_2,"%s\\..\\..\\%s\\%s",param_4,param_5,param_3);
                  param_1[param_2 - 1] = '\0';
                  DVar1 = GetFileAttributesA(param_1);
                  if (DVar1 == 0xffffffff) {
                    __snprintf(param_1,param_2,"%s%s",param_6,param_3);
                    param_1[param_2 - 1] = '\0';
                    DVar1 = GetFileAttributesA(param_1);
                    return DVar1 != 0xffffffff;
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/* ---- 100762e0 FUN_100762e0  size=317  callers=1  [library] ----
 * strings: '%s\\%s'; '%s\\..'
 */
undefined4 FUN_100762e0(char *param_1,size_t param_2,LPCSTR param_3,undefined4 param_4)

{
  DWORD DVar1;
  int iVar2;
  undefined4 *puVar3;
  LPSTR local_324;
  CHAR local_320;
  undefined4 local_31f;
  char local_218;
  undefined4 local_217;
  undefined1 local_115;
  char local_110;
  undefined4 local_10f;
  undefined1 local_d;
  
  local_320 = '\0';
  puVar3 = &local_31f;
  for (iVar2 = 0x40; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  *(undefined2 *)puVar3 = 0;
  *(undefined1 *)((int)puVar3 + 2) = 0;
  local_218 = '\0';
  puVar3 = &local_217;
  for (iVar2 = 0x40; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  *(undefined2 *)puVar3 = 0;
  *(undefined1 *)((int)puVar3 + 2) = 0;
  local_110 = '\0';
  puVar3 = &local_10f;
  for (iVar2 = 0x40; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  *(undefined2 *)puVar3 = 0;
  *(undefined1 *)((int)puVar3 + 2) = 0;
  local_324 = (LPSTR)0x0;
  GetFullPathNameA(param_3,0x104,&local_320,&local_324);
  while( true ) {
    if (local_324 == (LPSTR)0x0) {
      return 0;
    }
    __snprintf(&local_218,0x104,"%s\\%s",&local_320,param_4);
    local_115 = 0;
    DVar1 = GetFileAttributesA(&local_218);
    if (DVar1 != 0xffffffff) break;
    __snprintf(&local_110,0x104,"%s\\..",&local_320);
    local_d = 0;
    GetFullPathNameA(&local_110,0x104,&local_320,&local_324);
  }
  _strncpy(param_1,&local_218,param_2);
  param_1[param_2 - 1] = '\0';
  return 1;
}

/* ---- 10076620 FUN_10076620  size=95  callers=0  [library] ----
 */
undefined4 FUN_10076620(HKEY param_1,LPCSTR param_2,LPBYTE param_3,undefined4 param_4)

{
  LSTATUS LVar1;
  DWORD local_8;
  DWORD local_4;
  
  local_8 = 4;
  LVar1 = RegQueryValueExA(param_1,param_2,(LPDWORD)0x0,&local_4,param_3,&local_8);
  if (LVar1 != 0) {
    *(undefined4 *)param_3 = param_4;
    return 1;
  }
  if (local_4 != 4) {
    *(undefined4 *)param_3 = param_4;
    return 1;
  }
  return 0;
}

/* ---- 100766b0 FUN_100766b0  size=95  callers=0  [library] ----
 */
undefined4 FUN_100766b0(HKEY param_1,LPCSTR param_2,LPBYTE param_3,undefined4 param_4)

{
  LSTATUS LVar1;
  DWORD local_8;
  DWORD local_4;
  
  local_8 = 4;
  LVar1 = RegQueryValueExA(param_1,param_2,(LPDWORD)0x0,&local_4,param_3,&local_8);
  if (LVar1 != 0) {
    *(undefined4 *)param_3 = param_4;
    return 1;
  }
  if (local_4 != 4) {
    *(undefined4 *)param_3 = param_4;
    return 1;
  }
  return 0;
}

/* ---- 10076740 FUN_10076740  size=99  callers=0  [library] ----
 */
undefined4 FUN_10076740(HKEY param_1,LPCSTR param_2,LPBYTE param_3,undefined4 *param_4)

{
  LSTATUS LVar1;
  DWORD local_8;
  DWORD local_4;
  
  local_8 = 0x10;
  LVar1 = RegQueryValueExA(param_1,param_2,(LPDWORD)0x0,&local_4,param_3,&local_8);
  if ((LVar1 == 0) && (local_4 == 3)) {
    return 0;
  }
  *(undefined4 *)param_3 = *param_4;
  *(undefined4 *)(param_3 + 4) = param_4[1];
  *(undefined4 *)(param_3 + 8) = param_4[2];
  *(undefined4 *)(param_3 + 0xc) = param_4[3];
  return 1;
}

/* ---- 10077290 FUN_10077290  size=186  callers=0  [library] ----
 * strings: '{%8X-%4X-%4X-%2X%2X-%2X%2X%2X%2X%2X%2X}'
 */
undefined4 FUN_10077290(char *param_1,undefined4 *param_2)

{
  int iVar1;
  undefined2 local_28 [2];
  undefined2 local_24 [2];
  undefined1 local_20 [4];
  undefined1 local_1c [4];
  undefined1 local_18 [4];
  undefined1 local_14 [4];
  undefined1 local_10 [4];
  undefined1 local_c [4];
  undefined1 local_8 [4];
  undefined1 local_4 [4];
  
  iVar1 = _sscanf(param_1,"{%8X-%4X-%4X-%2X%2X-%2X%2X%2X%2X%2X%2X}",param_2,local_28,local_24,
                  local_20,local_1c,local_18,local_14,local_10,local_c,local_8,local_4);
  if (iVar1 != 0xb) {
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0;
    return 0x80004005;
  }
  *(undefined2 *)(param_2 + 1) = local_28[0];
  *(undefined1 *)((int)param_2 + 9) = local_1c[0];
  *(undefined2 *)((int)param_2 + 6) = local_24[0];
  *(undefined1 *)(param_2 + 2) = local_20[0];
  *(undefined1 *)(param_2 + 3) = local_10[0];
  *(undefined1 *)((int)param_2 + 10) = local_18[0];
  *(undefined1 *)((int)param_2 + 0xb) = local_14[0];
  *(undefined1 *)((int)param_2 + 0xf) = local_4[0];
  *(undefined1 *)((int)param_2 + 0xd) = local_c[0];
  *(undefined1 *)((int)param_2 + 0xe) = local_8[0];
  return 0;
}

/* ---- 10077760 FUN_10077760  size=619  callers=0  [library] ----
 * strings: 'media\\%s'; 'media\\%s'
 */
undefined4 FUN_10077760(char *param_1,size_t param_2,char *param_3)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  undefined4 *puVar4;
  char local_530;
  undefined4 local_52f;
  undefined1 local_42d;
  CHAR local_428;
  undefined4 local_427;
  undefined1 local_325;
  CHAR local_320;
  undefined4 local_31f;
  undefined1 local_218;
  undefined4 local_217;
  char local_110 [259];
  undefined1 local_d;
  
  if ((((param_3 != (char *)0x0) && (*param_3 != '\0')) && (param_1 != (char *)0x0)) &&
     (9 < (int)param_2)) {
    local_218 = 0;
    puVar4 = &local_217;
    for (iVar3 = 0x40; iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar4 = 0;
      puVar4 = puVar4 + 1;
    }
    *(undefined2 *)puVar4 = 0;
    *(undefined1 *)((int)puVar4 + 2) = 0;
    FUN_10076070(&local_218,0x104);
    local_428 = '\0';
    puVar4 = &local_427;
    for (iVar3 = 0x40; iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar4 = 0;
      puVar4 = puVar4 + 1;
    }
    *(undefined2 *)puVar4 = 0;
    *(undefined1 *)((int)puVar4 + 2) = 0;
    local_320 = '\0';
    puVar4 = &local_31f;
    for (iVar3 = 0x40; iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar4 = 0;
      puVar4 = puVar4 + 1;
    }
    *(undefined2 *)puVar4 = 0;
    *(undefined1 *)((int)puVar4 + 2) = 0;
    GetModuleFileNameA((HMODULE)0x0,&local_428,0x104);
    local_325 = 0;
    pcVar2 = _strrchr(&local_428,0x5c);
    if (pcVar2 != (char *)0x0) {
      lstrcpynA(&local_320,pcVar2 + 1,0x104);
      *pcVar2 = '\0';
      pcVar2 = _strrchr(&local_320,0x2e);
      if (pcVar2 != (char *)0x0) {
        *pcVar2 = '\0';
      }
    }
    cVar1 = FUN_10076160(param_1,param_2,param_3,&local_428,&local_320,&local_218);
    if (cVar1 == '\0') {
      __snprintf(local_110,0x104,"media\\%s",param_3);
      local_d = 0;
      local_530 = FUN_10076160(param_1,param_2,local_110,&local_428,&local_320,&local_218);
      if (local_530 == '\0') {
        puVar4 = &local_52f;
        for (iVar3 = 0x40; iVar3 != 0; iVar3 = iVar3 + -1) {
          *puVar4 = 0;
          puVar4 = puVar4 + 1;
        }
        *(undefined2 *)puVar4 = 0;
        *(undefined1 *)((int)puVar4 + 2) = 0;
        _strncpy(&local_530,param_3,0x104);
        local_42d = 0;
        cVar1 = FUN_100762e0(param_1,param_2,&DAT_100e632c,&local_530);
        if (cVar1 == '\0') {
          cVar1 = FUN_100762e0(param_1,param_2,&local_428,&local_530);
          if (cVar1 == '\0') {
            __snprintf(&local_530,0x104,"media\\%s",param_3);
            local_42d = 0;
            cVar1 = FUN_100762e0(param_1,param_2,&DAT_100e632c,&local_530);
            if (cVar1 == '\0') {
              cVar1 = FUN_100762e0(param_1,param_2,&local_428,&local_530);
              if (cVar1 == '\0') {
                _strncpy(param_1,param_3,param_2);
                param_1[param_2 - 1] = '\0';
                return 0x80004005;
              }
            }
          }
        }
      }
    }
    return 0;
  }
  return 0x80070057;
}

/* ---- 10077a00 StringCopyWorkerA  size=77  callers=12  [reversed] ----
 */
/* samp-re: reversed */

undefined4 StringCopyWorkerA(char *param_1,int param_2,char *param_3)

{
  undefined4 uVar1;
  char *pcVar2;
  
  uVar1 = 0;
  if (param_2 == 0) {
    return 0x80070057;
  }
  do {
    pcVar2 = param_1;
    if (*param_3 == '\0') {
      if (param_2 == 0) {
        pcVar2 = pcVar2 + -1;
        uVar1 = 0x8007007a;
      }
      *pcVar2 = '\0';
      return uVar1;
    }
    *pcVar2 = *param_3;
    param_3 = param_3 + 1;
    param_2 = param_2 + -1;
    param_1 = pcVar2 + 1;
  } while (param_2 != 0);
  *pcVar2 = '\0';
  return 0x8007007a;
}

/* ---- 10077a50 StringVPrintfWorkerA  size=86  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 StringVPrintfWorkerA(char *param_1,int param_2,char *param_3,va_list param_4)

{
  uint _Count;
  uint uVar1;
  undefined4 uVar2;
  
  if (param_2 == 0) {
    return 0x80070057;
  }
  _Count = param_2 - 1;
  uVar1 = __vsnprintf(param_1,_Count,param_3,param_4);
  if (((int)uVar1 < 0) || (_Count < uVar1)) {
    uVar2 = 0x8007007a;
    param_1[_Count] = '\0';
  }
  else {
    uVar2 = 0;
    if (uVar1 == _Count) {
      param_1[_Count] = '\0';
      return uVar2;
    }
  }
  return uVar2;
}

/* ---- 10077af0 FUN_10077af0  size=62  callers=1  [library] ----
 */
bool FUN_10077af0(void)

{
  int iVar1;
  DWORD *pDVar2;
  _OSVERSIONINFOA local_a0;
  
  pDVar2 = &local_a0.dwMajorVersion;
  for (iVar1 = 0x24; iVar1 != 0; iVar1 = iVar1 + -1) {
    *pDVar2 = 0;
    pDVar2 = pDVar2 + 1;
  }
  local_a0.dwOSVersionInfoSize = 0x94;
  GetVersionExA(&local_a0);
  return local_a0.dwPlatformId == 2;
}

/* ---- 10077b30 FUN_10077b30  size=257  callers=4  [library] ----
 * strings: 'USER32'; 'GetSystemMetrics'; 'MonitorFromWindow'; 'MonitorFromRect'; 'MonitorFromPoint'; 'EnumDisplayMonitors'; 'GetMonitorInfoA'; 'EnumDisplayDevicesA'
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_10077b30(void)

{
  HMODULE hModule;
  
  if (DAT_10140d14 != 0) {
    return DAT_10140d08 != (FARPROC)0x0;
  }
  _DAT_10140d18 = FUN_10077af0();
  hModule = GetModuleHandleA("USER32");
  if (hModule != (HMODULE)0x0) {
    _DAT_10140cf8 = GetProcAddress(hModule,"GetSystemMetrics");
    if (_DAT_10140cf8 != (FARPROC)0x0) {
      DAT_10140cfc = GetProcAddress(hModule,"MonitorFromWindow");
      if (DAT_10140cfc != (FARPROC)0x0) {
        _DAT_10140d00 = GetProcAddress(hModule,"MonitorFromRect");
        if (_DAT_10140d00 != (FARPROC)0x0) {
          _DAT_10140d04 = GetProcAddress(hModule,"MonitorFromPoint");
          if (_DAT_10140d04 != (FARPROC)0x0) {
            DAT_10140d0c = GetProcAddress(hModule,"EnumDisplayMonitors");
            if (DAT_10140d0c != (FARPROC)0x0) {
              DAT_10140d08 = GetProcAddress(hModule,"GetMonitorInfoA");
              if (DAT_10140d08 != (FARPROC)0x0) {
                _DAT_10140d10 = GetProcAddress(hModule,"EnumDisplayDevicesA");
                if (_DAT_10140d10 != (FARPROC)0x0) {
                  DAT_10140d14 = 1;
                  return true;
                }
              }
            }
          }
        }
      }
    }
  }
  _DAT_10140cf8 = (FARPROC)0x0;
  DAT_10140cfc = (FARPROC)0x0;
  _DAT_10140d00 = (FARPROC)0x0;
  _DAT_10140d04 = (FARPROC)0x0;
  DAT_10140d08 = (FARPROC)0x0;
  DAT_10140d0c = (FARPROC)0x0;
  _DAT_10140d10 = (FARPROC)0x0;
  DAT_10140d14 = 1;
  return false;
}

/* ---- 10077d10 FUN_10077d10  size=82  callers=1  [library] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_10077d10(int *param_1,byte param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_10077b30();
  if (iVar1 != 0) {
                    /* WARNING: Could not recover jumptable at 0x10077d19. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar2 = (*_DAT_10140d00)();
    return uVar2;
  }
  if ((param_2 & 3) != 0) {
    return 0x12340042;
  }
  if ((((0 < param_1[2]) && (0 < param_1[3])) && (iVar1 = GetSystemMetrics(0), *param_1 < iVar1)) &&
     (iVar1 = GetSystemMetrics(1), param_1[1] < iVar1)) {
    return 0x12340042;
  }
  return 0;
}

/* ---- 10077d70 FUN_10077d70  size=130  callers=2  [library] ----
 */
undefined4 FUN_10077d70(HWND param_1,uint param_2)

{
  int iVar1;
  undefined4 uVar2;
  BOOL BVar3;
  WINDOWPLACEMENT local_2c;
  
  iVar1 = FUN_10077b30();
  if (iVar1 != 0) {
    uVar2 = (*DAT_10140cfc)(param_1,param_2);
    return uVar2;
  }
  if ((param_2 & 3) != 0) {
    return 0x12340042;
  }
  BVar3 = IsIconic(param_1);
  if (BVar3 == 0) {
    iVar1 = GetWindowRect(param_1,&local_2c.rcNormalPosition);
  }
  else {
    iVar1 = GetWindowPlacement(param_1,&local_2c);
  }
  if (iVar1 != 0) {
    uVar2 = FUN_10077d10(&local_2c.rcNormalPosition,param_2);
    return uVar2;
  }
  return 0;
}

/* ---- 10077e00 FUN_10077e00  size=189  callers=1  [library] ----
 * strings: 'DISPLAY'
 */
undefined4 FUN_10077e00(int param_1,uint *param_2)

{
  int iVar1;
  undefined4 uVar2;
  BOOL BVar3;
  uint uVar4;
  uint local_10;
  uint local_c;
  uint local_8;
  uint local_4;
  
  iVar1 = FUN_10077b30();
  if (iVar1 != 0) {
    uVar2 = (*DAT_10140d08)(param_1,param_2);
    return uVar2;
  }
  if (((param_1 == 0x12340042) && (param_2 != (uint *)0x0)) && (0x27 < *param_2)) {
    BVar3 = SystemParametersInfoA(0x30,0,&local_10,0);
    if (BVar3 != 0) {
      param_2[1] = 0;
      param_2[2] = 0;
      uVar4 = GetSystemMetrics(0);
      param_2[3] = uVar4;
      uVar4 = GetSystemMetrics(1);
      param_2[4] = uVar4;
      param_2[5] = local_10;
      param_2[6] = local_c;
      param_2[7] = local_8;
      param_2[8] = local_4;
      param_2[9] = 1;
      if (0x47 < *param_2) {
        lstrcpyA((LPSTR)(param_2 + 10),"DISPLAY");
      }
      return 1;
    }
  }
  return 0;
}

/* ---- 10077ec0 FUN_10077ec0  size=316  callers=0  [library] ----
 */
undefined4 FUN_10077ec0(HDC param_1,RECT *param_2,code *param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  BOOL BVar3;
  tagPOINT local_28;
  tagRECT local_20;
  tagRECT local_10;
  
  iVar1 = FUN_10077b30();
  if (iVar1 != 0) {
    uVar2 = (*DAT_10140d0c)(param_1,param_2,param_3,param_4);
    return uVar2;
  }
  if (param_3 == (code *)0x0) {
    return 0;
  }
  local_20.left = 0;
  local_20.top = 0;
  local_20.right = GetSystemMetrics(0);
  local_20.bottom = GetSystemMetrics(1);
  if (param_1 != (HDC)0x0) {
    iVar1 = GetClipBox(param_1,&local_10);
    if (iVar1 == 0) {
      return 0;
    }
    if (iVar1 != 1) {
      BVar3 = GetDCOrgEx(param_1,&local_28);
      if (BVar3 == 0) {
        return 0;
      }
      OffsetRect(&local_20,-local_28.x,-local_28.y);
      BVar3 = IntersectRect(&local_20,&local_20,&local_10);
      if (BVar3 != 0) {
        if ((param_2 != (RECT *)0x0) &&
           (BVar3 = IntersectRect(&local_20,&local_20,param_2), BVar3 == 0)) {
          return 1;
        }
        goto LAB_10077fe1;
      }
    }
    return 1;
  }
  if ((param_2 != (RECT *)0x0) && (BVar3 = IntersectRect(&local_20,&local_20,param_2), BVar3 == 0))
  {
    return 1;
  }
LAB_10077fe1:
  uVar2 = (*param_3)(0x12340042,param_1,&local_20,param_4);
  return uVar2;
}

/* ---- 100780b0 DXUTState::Create  size=90  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void DXUTState::Create(void)

{
  undefined4 *in_ECX;
  int iVar1;
  undefined4 *puVar2;
  
  DXUTGetGlobalResourceCache();
  puVar2 = in_ECX;
  for (iVar1 = 0x1ef; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined1 *)puVar2 = 0;
  g_10102BF4 = 1;
  InitializeCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  *(undefined1 *)((int)in_ECX + 0x215) = 1;
  *(undefined1 *)(in_ECX + 0x83) = 1;
  *(undefined1 *)((int)in_ECX + 0x1e1) = 1;
  *(undefined1 *)((int)in_ECX + 0x225) = 1;
  *(undefined4 *)((int)in_ECX + 0x23a) = 0xffffffff;
  *(undefined4 *)((int)in_ECX + 0x23e) = 0xffffffff;
  in_ECX[0x8d] = 0xffffffff;
  return;
}

/* ---- 10078110 DXUTState::SetD3D  size=56  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void DXUTState::SetD3D(undefined4 param_1)

{
  undefined4 *in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *in_ECX = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x1007813f. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10078150 DXUTState::GetD3D  size=49  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 DXUTState::GetD3D(void)

{
  undefined4 uVar1;
  undefined4 *in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *in_ECX;
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10078190 DXUTState::SetD3DDevice  size=57  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void DXUTState::SetD3DDevice(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 4) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x100781c0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 100781d0 DXUTState::GetD3DDevice  size=50  callers=3  [reversed] ----
 */
/* samp-re: reversed */

undefined4 DXUTState::GetD3DDevice(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 4);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10078210 DXUTState::SetDeviceList  size=57  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void DXUTState::SetDeviceList(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 8) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10078240. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10078250 FUN_10078250  size=50  callers=1  [library] ----
 */
undefined4 FUN_10078250(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 8);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10078290 DXUTState::SetCurrentDeviceSettings  size=57  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void DXUTState::SetCurrentDeviceSettings(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0xc) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x100782c0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 100782d0 DXUTState::GetCurrentDeviceSettings  size=50  callers=12  [reversed] ----
 */
/* samp-re: reversed */

undefined4 DXUTState::GetCurrentDeviceSettings(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0xc);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10078310 DXUTState::GetBackBufferSurfaceDesc  size=50  callers=3  [reversed] ----
 */
/* samp-re: reversed */

int DXUTState::GetBackBufferSurfaceDesc(void)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return in_ECX + 0x10;
}

/* ---- 10078350 DXUTState::GetCaps  size=50  callers=2  [reversed] ----
 */
/* samp-re: reversed */

int DXUTState::GetCaps(void)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return in_ECX + 0x30;
}

/* ---- 10078390 FUN_10078390  size=60  callers=3  [library] ----
 */
void FUN_10078390(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x160) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x100783c3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 100783d0 FUN_100783d0  size=53  callers=1  [library] ----
 */
undefined4 FUN_100783d0(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x160);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10078410 FUN_10078410  size=60  callers=3  [library] ----
 */
void FUN_10078410(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x164) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10078443. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10078450 DXUTState::GetHWNDDeviceFullScreen  size=53  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 DXUTState::GetHWNDDeviceFullScreen(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x164);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10078490 FUN_10078490  size=60  callers=3  [library] ----
 */
void FUN_10078490(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x168) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x100784c3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 100784d0 DXUTState::GetHWNDDeviceWindowed  size=53  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 DXUTState::GetHWNDDeviceWindowed(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x168);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10078510 FUN_10078510  size=60  callers=1  [library] ----
 */
void FUN_10078510(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x16c) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10078543. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10078550 FUN_10078550  size=53  callers=1  [library] ----
 */
undefined4 FUN_10078550(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x16c);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10078590 FUN_10078590  size=60  callers=1  [library] ----
 */
void FUN_10078590(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x170) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x100785c3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 100785d0 FUN_100785d0  size=53  callers=2  [library] ----
 */
undefined4 FUN_100785d0(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x170);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10078610 FUN_10078610  size=60  callers=1  [library] ----
 */
void FUN_10078610(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x174) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10078643. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10078650 FUN_10078650  size=53  callers=2  [library] ----
 */
undefined4 FUN_10078650(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x174);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10078690 FUN_10078690  size=60  callers=1  [library] ----
 */
void FUN_10078690(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x178) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x100786c3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 100786d0 FUN_100786d0  size=53  callers=2  [library] ----
 */
undefined4 FUN_100786d0(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x178);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10078710 FUN_10078710  size=60  callers=1  [library] ----
 */
void FUN_10078710(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x17c) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10078743. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10078750 FUN_10078750  size=53  callers=2  [library] ----
 */
undefined4 FUN_10078750(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x17c);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10078790 FUN_10078790  size=60  callers=1  [library] ----
 */
void FUN_10078790(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x180) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x100787c3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 100787d0 FUN_100787d0  size=53  callers=2  [library] ----
 */
undefined4 FUN_100787d0(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x180);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10078810 FUN_10078810  size=53  callers=1  [library] ----
 */
int FUN_10078810(void)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return in_ECX + 0x188;
}

/* ---- 10078850 FUN_10078850  size=60  callers=1  [library] ----
 */
void FUN_10078850(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x184) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10078883. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10078890 FUN_10078890  size=53  callers=1  [library] ----
 */
undefined4 FUN_10078890(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x184);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 100788d0 FUN_100788d0  size=60  callers=1  [library] ----
 */
void FUN_100788d0(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x1b4) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10078903. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10078910 FUN_10078910  size=55  callers=1  [library] ----
 */
undefined1 FUN_10078910(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x1b4);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10078950 FUN_10078950  size=60  callers=1  [library] ----
 */
void FUN_10078950(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x1b5) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10078983. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10078990 FUN_10078990  size=55  callers=1  [library] ----
 */
undefined1 FUN_10078990(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x1b5);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 100789d0 FUN_100789d0  size=60  callers=1  [library] ----
 */
void FUN_100789d0(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x1b6) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10078a03. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10078a10 FUN_10078a10  size=55  callers=1  [library] ----
 */
undefined1 FUN_10078a10(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x1b6);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10078a50 FUN_10078a50  size=60  callers=1  [library] ----
 */
void FUN_10078a50(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x1b7) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10078a83. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10078a90 FUN_10078a90  size=55  callers=2  [library] ----
 */
undefined1 FUN_10078a90(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x1b7);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10078ad0 FUN_10078ad0  size=57  callers=1  [library] ----
 */
void FUN_10078ad0(undefined8 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined8 *)(in_ECX + 0x1b8) = param_1;
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return;
}

/* ---- 10078b10 DXUTState::GetTime  size=66  callers=1  [reversed] ----
 */
/* samp-re: reversed */

float10 DXUTState::GetTime(void)

{
  double dVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  dVar1 = *(double *)(in_ECX + 0x1b8);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return (float10)dVar1;
}

/* ---- 10078b60 FUN_10078b60  size=60  callers=1  [library] ----
 */
void FUN_10078b60(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x1c0) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10078b93. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10078ba0 FUN_10078ba0  size=60  callers=1  [library] ----
 */
float10 FUN_10078ba0(void)

{
  float fVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  fVar1 = *(float *)(in_ECX + 0x1c0);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return (float10)fVar1;
}

/* ---- 10078be0 FUN_10078be0  size=60  callers=2  [library] ----
 */
void FUN_10078be0(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x1c4) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10078c13. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10078c60 FUN_10078c60  size=57  callers=2  [library] ----
 */
void FUN_10078c60(undefined8 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined8 *)(in_ECX + 0x1c8) = param_1;
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return;
}

/* ---- 10078ca0 FUN_10078ca0  size=66  callers=1  [library] ----
 */
float10 FUN_10078ca0(void)

{
  double dVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  dVar1 = *(double *)(in_ECX + 0x1c8);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return (float10)dVar1;
}

/* ---- 10078cf0 FUN_10078cf0  size=60  callers=1  [library] ----
 */
void FUN_10078cf0(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x1d0) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10078d23. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10078d30 FUN_10078d30  size=53  callers=1  [library] ----
 */
undefined4 FUN_10078d30(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x1d0);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10078d70 FUN_10078d70  size=60  callers=1  [library] ----
 */
void FUN_10078d70(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x1d4) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10078da3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10078db0 FUN_10078db0  size=60  callers=1  [library] ----
 */
float10 FUN_10078db0(void)

{
  float fVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  fVar1 = *(float *)(in_ECX + 0x1d4);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return (float10)fVar1;
}

/* ---- 10078df0 FUN_10078df0  size=60  callers=1  [library] ----
 */
void FUN_10078df0(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x1d8) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10078e23. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10078e30 FUN_10078e30  size=53  callers=1  [library] ----
 */
undefined4 FUN_10078e30(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x1d8);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10078ef0 FUN_10078ef0  size=55  callers=2  [library] ----
 */
undefined1 FUN_10078ef0(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x1e0);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10078f70 FUN_10078f70  size=55  callers=2  [library] ----
 */
undefined1 FUN_10078f70(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x1e1);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10078fb0 DXUTState::SetAllowShortcutKeys  size=60  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void DXUTState::SetAllowShortcutKeys(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x1e2) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10078fe3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10078ff0 FUN_10078ff0  size=67  callers=1  [library] ----
 */
void FUN_10078ff0(undefined4 param_1,undefined4 param_2)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x1e3) = param_1;
  *(undefined4 *)(in_ECX + 0x1e7) = param_2;
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return;
}

/* ---- 10079040 FUN_10079040  size=67  callers=1  [library] ----
 */
void FUN_10079040(undefined4 param_1,undefined4 param_2)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x1eb) = param_1;
  *(undefined4 *)(in_ECX + 0x1ef) = param_2;
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return;
}

/* ---- 10079090 FUN_10079090  size=94  callers=1  [library] ----
 */
void FUN_10079090(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 499) = param_1;
  *(undefined4 *)(in_ECX + 0x1f7) = param_2;
  *(undefined4 *)(in_ECX + 0x1fb) = param_3;
  *(undefined4 *)(in_ECX + 0x1ff) = param_4;
  *(undefined4 *)(in_ECX + 0x203) = param_5;
  *(undefined4 *)(in_ECX + 0x207) = param_6;
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return;
}

/* ---- 100790f0 FUN_100790f0  size=60  callers=1  [library] ----
 */
void FUN_100790f0(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x20b) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10079123. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10079130 FUN_10079130  size=55  callers=1  [library] ----
 */
undefined1 FUN_10079130(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x20b);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10079170 FUN_10079170  size=60  callers=2  [library] ----
 */
void FUN_10079170(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x20c) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x100791a3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 100791b0 DXUTState::GetShowMsgBoxOnError  size=55  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined1 DXUTState::GetShowMsgBoxOnError(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x20c);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10079230 FUN_10079230  size=55  callers=1  [library] ----
 */
undefined1 FUN_10079230(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x20d);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 100792b0 FUN_100792b0  size=55  callers=2  [library] ----
 */
undefined1 FUN_100792b0(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x20e);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 100792f0 FUN_100792f0  size=60  callers=1  [library] ----
 */
void FUN_100792f0(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x20f) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10079323. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10079330 FUN_10079330  size=55  callers=1  [library] ----
 */
undefined1 FUN_10079330(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x20f);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10079370 FUN_10079370  size=60  callers=1  [library] ----
 */
void FUN_10079370(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x210) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x100793a3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 100793b0 FUN_100793b0  size=60  callers=1  [library] ----
 */
float10 FUN_100793b0(void)

{
  float fVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  fVar1 = *(float *)(in_ECX + 0x210);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return (float10)fVar1;
}

/* ---- 100793f0 FUN_100793f0  size=60  callers=1  [library] ----
 */
void FUN_100793f0(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x214) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10079423. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10079430 FUN_10079430  size=55  callers=1  [library] ----
 */
undefined1 FUN_10079430(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x214);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10079470 FUN_10079470  size=60  callers=1  [library] ----
 */
void FUN_10079470(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x215) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x100794a3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 100794b0 FUN_100794b0  size=55  callers=1  [library] ----
 */
undefined1 FUN_100794b0(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x215);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 100794f0 FUN_100794f0  size=60  callers=2  [library] ----
 */
void FUN_100794f0(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x216) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10079523. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10079530 DXUTState::SetExitCode  size=60  callers=4  [reversed] ----
 */
/* samp-re: reversed */

void DXUTState::SetExitCode(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x217) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10079563. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10079570 FUN_10079570  size=53  callers=2  [library] ----
 */
undefined4 FUN_10079570(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x217);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 100795b0 FUN_100795b0  size=60  callers=1  [library] ----
 */
void FUN_100795b0(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x21b) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x100795e3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 100795f0 FUN_100795f0  size=55  callers=3  [library] ----
 */
undefined1 FUN_100795f0(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x21b);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10079630 FUN_10079630  size=60  callers=2  [library] ----
 */
void FUN_10079630(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x21c) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10079663. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10079670 FUN_10079670  size=55  callers=4  [library] ----
 */
undefined1 FUN_10079670(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x21c);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 100796b0 DXUTState::SetDeviceCreated  size=60  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void DXUTState::SetDeviceCreated(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x21d) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x100796e3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 100796f0 FUN_100796f0  size=55  callers=3  [library] ----
 */
undefined1 FUN_100796f0(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x21d);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10079730 FUN_10079730  size=60  callers=1  [library] ----
 */
void FUN_10079730(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x21e) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10079763. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10079770 FUN_10079770  size=55  callers=2  [library] ----
 */
undefined1 FUN_10079770(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x21e);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 100797b0 FUN_100797b0  size=60  callers=2  [library] ----
 */
void FUN_100797b0(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x21f) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x100797e3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 100797f0 FUN_100797f0  size=55  callers=3  [library] ----
 */
undefined1 FUN_100797f0(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x21f);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10079830 FUN_10079830  size=60  callers=3  [library] ----
 */
void FUN_10079830(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x220) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10079863. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10079870 FUN_10079870  size=55  callers=1  [library] ----
 */
undefined1 FUN_10079870(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x220);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 100798b0 DXUTState::SetInsideDeviceCallback  size=60  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void DXUTState::SetInsideDeviceCallback(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x223) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x100798e3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 100798f0 FUN_100798f0  size=55  callers=4  [library] ----
 */
undefined1 FUN_100798f0(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x223);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10079930 FUN_10079930  size=60  callers=1  [library] ----
 */
void FUN_10079930(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x224) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10079963. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10079970 FUN_10079970  size=55  callers=1  [library] ----
 */
undefined1 FUN_10079970(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x224);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 100799b0 DXUTState::SetDeviceObjectsCreated  size=60  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void DXUTState::SetDeviceObjectsCreated(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x221) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x100799e3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 100799f0 DXUTState::GetDeviceObjectsCreated  size=55  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined1 DXUTState::GetDeviceObjectsCreated(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x221);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10079a30 DXUTState::SetDeviceObjectsReset  size=60  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void DXUTState::SetDeviceObjectsReset(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x222) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10079a63. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10079a70 DXUTState::GetDeviceObjectsReset  size=55  callers=3  [reversed] ----
 */
/* samp-re: reversed */

undefined1 DXUTState::GetDeviceObjectsReset(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x222);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10079ab0 FUN_10079ab0  size=60  callers=1  [library] ----
 */
void FUN_10079ab0(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x225) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10079ae3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10079af0 FUN_10079af0  size=55  callers=2  [library] ----
 */
undefined1 FUN_10079af0(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x225);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10079b30 FUN_10079b30  size=60  callers=1  [library] ----
 */
void FUN_10079b30(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x227) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10079b63. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10079b70 FUN_10079b70  size=55  callers=1  [library] ----
 */
undefined1 FUN_10079b70(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x227);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10079bb0 FUN_10079bb0  size=60  callers=1  [library] ----
 */
void FUN_10079bb0(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x226) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10079be3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10079bf0 FUN_10079bf0  size=60  callers=1  [library] ----
 */
void FUN_10079bf0(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x228) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10079c23. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10079c30 FUN_10079c30  size=53  callers=2  [library] ----
 */
undefined4 FUN_10079c30(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x228);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10079c70 FUN_10079c70  size=60  callers=1  [library] ----
 */
void FUN_10079c70(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x22c) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10079ca3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10079cb0 FUN_10079cb0  size=53  callers=2  [library] ----
 */
undefined4 FUN_10079cb0(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x22c);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10079cf0 FUN_10079cf0  size=60  callers=3  [library] ----
 */
void FUN_10079cf0(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x230) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10079d23. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10079d30 FUN_10079d30  size=55  callers=1  [library] ----
 */
undefined1 FUN_10079d30(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x230);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10079db0 FUN_10079db0  size=55  callers=1  [library] ----
 */
undefined1 FUN_10079db0(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x231);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10079df0 FUN_10079df0  size=60  callers=1  [library] ----
 */
void FUN_10079df0(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x232) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10079e23. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10079e30 DXUTState::GetKeyboardFlag  size=55  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined1 DXUTState::GetKeyboardFlag(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x232);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10079e70 FUN_10079e70  size=60  callers=1  [library] ----
 */
void FUN_10079e70(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x233) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10079ea3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10079eb0 FUN_10079eb0  size=55  callers=1  [library] ----
 */
undefined1 FUN_10079eb0(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x233);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10079ef0 FUN_10079ef0  size=60  callers=1  [library] ----
 */
void FUN_10079ef0(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x234) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10079f23. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10079f30 FUN_10079f30  size=53  callers=2  [library] ----
 */
undefined4 FUN_10079f30(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x234);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10079f70 FUN_10079f70  size=60  callers=1  [library] ----
 */
void FUN_10079f70(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x238) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x10079fa3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 10079fb0 FUN_10079fb0  size=55  callers=2  [library] ----
 */
undefined1 FUN_10079fb0(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x238);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 10079ff0 FUN_10079ff0  size=60  callers=1  [library] ----
 */
void FUN_10079ff0(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x239) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x1007a023. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 1007a030 FUN_1007a030  size=55  callers=2  [library] ----
 */
undefined1 FUN_1007a030(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x239);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007a070 FUN_1007a070  size=60  callers=1  [library] ----
 */
void FUN_1007a070(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x23a) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x1007a0a3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 1007a0b0 FUN_1007a0b0  size=53  callers=1  [library] ----
 */
undefined4 FUN_1007a0b0(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x23a);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007a0f0 FUN_1007a0f0  size=60  callers=1  [library] ----
 */
void FUN_1007a0f0(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x23e) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x1007a123. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 1007a130 FUN_1007a130  size=53  callers=1  [library] ----
 */
undefined4 FUN_1007a130(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x23e);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007a170 FUN_1007a170  size=60  callers=1  [library] ----
 */
void FUN_1007a170(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x242) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x1007a1a3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 1007a1b0 FUN_1007a1b0  size=53  callers=3  [library] ----
 */
undefined4 FUN_1007a1b0(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x242);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007a1f0 FUN_1007a1f0  size=60  callers=1  [library] ----
 */
void FUN_1007a1f0(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x246) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x1007a223. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 1007a230 FUN_1007a230  size=53  callers=3  [library] ----
 */
undefined4 FUN_1007a230(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x246);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007a270 FUN_1007a270  size=60  callers=1  [library] ----
 */
void FUN_1007a270(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x24a) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x1007a2a3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 1007a2b0 FUN_1007a2b0  size=55  callers=2  [library] ----
 */
undefined1 FUN_1007a2b0(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x24a);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007a2f0 FUN_1007a2f0  size=60  callers=1  [library] ----
 */
void FUN_1007a2f0(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x24b) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x1007a323. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 1007a330 FUN_1007a330  size=55  callers=2  [library] ----
 */
undefined1 FUN_1007a330(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x24b);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007a370 FUN_1007a370  size=60  callers=1  [library] ----
 */
void FUN_1007a370(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x24c) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x1007a3a3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 1007a3b0 FUN_1007a3b0  size=55  callers=2  [library] ----
 */
undefined1 FUN_1007a3b0(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x24c);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007a3f0 FUN_1007a3f0  size=60  callers=1  [library] ----
 */
void FUN_1007a3f0(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x24d) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x1007a423. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 1007a430 FUN_1007a430  size=55  callers=2  [library] ----
 */
undefined1 FUN_1007a430(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x24d);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007a470 FUN_1007a470  size=60  callers=1  [library] ----
 */
void FUN_1007a470(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x24e) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x1007a4a3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 1007a4b0 FUN_1007a4b0  size=55  callers=2  [library] ----
 */
undefined1 FUN_1007a4b0(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x24e);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007a4f0 FUN_1007a4f0  size=60  callers=1  [library] ----
 */
void FUN_1007a4f0(undefined1 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined1 *)(in_ECX + 0x24f) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x1007a523. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 1007a530 FUN_1007a530  size=55  callers=1  [library] ----
 */
undefined1 FUN_1007a530(void)

{
  undefined1 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined1 *)(in_ECX + 0x24f);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007a570 FUN_1007a570  size=60  callers=1  [library] ----
 */
void FUN_1007a570(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x250) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x1007a5a3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 1007a5b0 FUN_1007a5b0  size=60  callers=1  [library] ----
 */
float10 FUN_1007a5b0(void)

{
  float fVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  fVar1 = *(float *)(in_ECX + 0x250);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return (float10)fVar1;
}

/* ---- 1007a5f0 FUN_1007a5f0  size=60  callers=1  [library] ----
 */
void FUN_1007a5f0(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x254) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x1007a623. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 1007a630 FUN_1007a630  size=53  callers=1  [library] ----
 */
undefined4 FUN_1007a630(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x254);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007a670 FUN_1007a670  size=60  callers=1  [library] ----
 */
void FUN_1007a670(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 600) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x1007a6a3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 1007a6b0 FUN_1007a6b0  size=53  callers=1  [library] ----
 */
undefined4 FUN_1007a6b0(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 600);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007a6f0 FUN_1007a6f0  size=60  callers=1  [library] ----
 */
void FUN_1007a6f0(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x25c) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x1007a723. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 1007a730 FUN_1007a730  size=53  callers=1  [library] ----
 */
undefined4 FUN_1007a730(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x25c);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007a7b0 FUN_1007a7b0  size=53  callers=1  [library] ----
 */
undefined4 FUN_1007a7b0(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x260);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007a830 FUN_1007a830  size=53  callers=2  [library] ----
 */
undefined4 FUN_1007a830(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x264);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007a8b0 DXUTState::GetDeviceLostFunc  size=53  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 DXUTState::GetDeviceLostFunc(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x268);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007a930 DXUTState::GetDeviceDestroyedFunc  size=53  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 DXUTState::GetDeviceDestroyedFunc(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x26c);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007a9b0 FUN_1007a9b0  size=53  callers=1  [library] ----
 */
undefined4 FUN_1007a9b0(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x270);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007aa30 FUN_1007aa30  size=53  callers=2  [library] ----
 */
undefined4 FUN_1007aa30(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x274);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007aab0 FUN_1007aab0  size=53  callers=1  [library] ----
 */
undefined4 FUN_1007aab0(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x278);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007ab30 FUN_1007ab30  size=53  callers=1  [library] ----
 */
undefined4 FUN_1007ab30(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x27c);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007abb0 FUN_1007abb0  size=60  callers=1  [library] ----
 */
void FUN_1007abb0(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x284) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x1007abe3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 1007abf0 FUN_1007abf0  size=53  callers=1  [library] ----
 */
undefined4 FUN_1007abf0(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x284);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007ac30 FUN_1007ac30  size=60  callers=1  [library] ----
 */
void FUN_1007ac30(undefined4 param_1)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  *(undefined4 *)(in_ECX + 0x288) = param_1;
  if (g_10102BF4 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x1007ac63. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
    return;
  }
  return;
}

/* ---- 1007ac70 FUN_1007ac70  size=53  callers=1  [library] ----
 */
undefined4 FUN_1007ac70(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x288);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007acf0 FUN_1007acf0  size=53  callers=1  [library] ----
 */
undefined4 FUN_1007acf0(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x290);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007ad70 FUN_1007ad70  size=53  callers=2  [library] ----
 */
undefined4 FUN_1007ad70(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x294);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007adf0 DXUTState::GetDeviceLostFuncUserContext  size=53  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 DXUTState::GetDeviceLostFuncUserContext(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x298);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007ae70 DXUTState::GetDeviceDestroyedFuncUserContext  size=53  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 DXUTState::GetDeviceDestroyedFuncUserContext(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x29c);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007aef0 FUN_1007aef0  size=53  callers=1  [library] ----
 */
undefined4 FUN_1007aef0(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x2a0);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007af70 FUN_1007af70  size=53  callers=2  [library] ----
 */
undefined4 FUN_1007af70(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x2a4);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007aff0 FUN_1007aff0  size=53  callers=1  [library] ----
 */
undefined4 FUN_1007aff0(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x2a8);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007b070 FUN_1007b070  size=53  callers=1  [library] ----
 */
undefined4 FUN_1007b070(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x2ac);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007b130 FUN_1007b130  size=53  callers=2  [library] ----
 */
undefined4 FUN_1007b130(void)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  uVar1 = *(undefined4 *)(in_ECX + 0x3b9);
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return uVar1;
}

/* ---- 1007b170 FUN_1007b170  size=53  callers=1  [library] ----
 */
int FUN_1007b170(void)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return in_ECX + 0x2b4;
}

/* ---- 1007b1b0 FUN_1007b1b0  size=53  callers=1  [library] ----
 */
int FUN_1007b1b0(void)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return in_ECX + 0x3b4;
}

/* ---- 1007b1f0 FUN_1007b1f0  size=53  callers=2  [library] ----
 */
int FUN_1007b1f0(void)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return in_ECX + 0x3bd;
}

/* ---- 1007b230 FUN_1007b230  size=53  callers=1  [library] ----
 */
int FUN_1007b230(void)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return in_ECX + 0x4bd;
}

/* ---- 1007b270 FUN_1007b270  size=53  callers=1  [library] ----
 */
int FUN_1007b270(void)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return in_ECX + 0x5bd;
}

/* ---- 1007b2b0 DXUTState::GetWindowTitle  size=53  callers=3  [reversed] ----
 */
/* samp-re: reversed */

int DXUTState::GetWindowTitle(void)

{
  int in_ECX;
  
  if (g_10102BF4 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  if (g_10102BF4 != '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)&g_10140CE0);
  }
  return in_ECX + 0x6bd;
}

/* ---- 1007b2f0 DXUTAllowShortcutKeys  size=18  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void DXUTAllowShortcutKeys(undefined4 param_1)

{
  DXUTGetState(param_1);
  DXUTState::SetAllowShortcutKeys(param_1);
  return;
}

/* ---- 1007b310 DXUTGetD3DDevice  size=12  callers=9  [reversed] ----
 */
/* samp-re: reversed */

void DXUTGetD3DDevice(void)

{
  DXUTGetState();
  DXUTState::GetD3DDevice();
  return;
}

/* ---- 1007b320 DXUTGetWindowTitle  size=12  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void DXUTGetWindowTitle(void)

{
  DXUTGetState();
  DXUTState::GetWindowTitle();
  return;
}

/* ---- 1007b330 DXUTIsWindowed  size=32  callers=4  [reversed] ----
 */
/* samp-re: reversed */

bool DXUTIsWindowed(void)

{
  int iVar1;
  
  DXUTGetState();
  iVar1 = DXUTState::GetCurrentDeviceSettings();
  if (iVar1 != 0) {
    return *(int *)(iVar1 + 0x30) != 0;
  }
  return false;
}

/* ---- 1007b370 FUN_1007b370  size=1016  callers=1  [library] ----
 */
int FUN_1007b370(int *param_1,HICON param_2)

{
  uint uVar1;
  int *cLines;
  BOOL BVar2;
  int iVar3;
  int *cLines_00;
  HGDIOBJ h;
  uint uVar4;
  byte bVar5;
  uint *puVar6;
  uint unaff_EBX;
  void *lpvBits;
  undefined4 unaff_EBP;
  uint *puVar7;
  int *unaff_ESI;
  uint uVar8;
  uint unaff_EDI;
  int iVar9;
  tagBITMAPINFO *ptVar10;
  uint uVar11;
  bool bVar12;
  char cVar13;
  uint local_a8;
  int *local_a4;
  uint local_a0;
  HDC local_9c;
  uint *puStack_98;
  void *local_94;
  HDC local_90;
  HDC local_8c;
  ICONINFO local_80;
  void *pvStack_6c;
  int iStack_68;
  int iStack_64;
  int iStack_60;
  uint *puStack_58;
  undefined1 auStack_4c [8];
  tagBITMAPINFO tStack_44;
  undefined1 local_18 [4];
  uint local_14;
  int *local_10;
  char cStack_4;
  
  cVar13 = (char)((uint)unaff_EBP >> 0x18);
  local_80.fIcon = 0;
  local_80.xHotspot = 0;
  lpvBits = (void *)0x0;
  local_80.yHotspot = 0;
  local_80.hbmMask = (HBITMAP)0x0;
  iVar9 = -0x7fffbffb;
  local_a4 = (int *)0x0;
  local_90 = (HDC)0x0;
  local_9c = (HDC)0x0;
  local_8c = (HDC)0x0;
  local_94 = (void *)0x0;
  local_80.hbmColor = (HBITMAP)0x0;
  BVar2 = GetIconInfo(param_2,&local_80);
  if ((BVar2 != 0) &&
     (iVar3 = GetObjectA(local_80.hbmMask,0x18,local_18), cLines = local_10, iVar3 != 0)) {
    bVar12 = local_80.hbmColor == (HBITMAP)0x0;
    local_a0 = local_14;
    cLines_00 = local_10;
    if (bVar12) {
      cLines_00 = (int *)((uint)local_10 >> 1);
    }
    iVar9 = (**(code **)(*param_1 + 0x90))(param_1,local_14,cLines_00,0x15,3,&local_a4,0);
    if (-1 < iVar9) {
      lpvBits = crt::New((int)cLines * local_14 * 4);
      ptVar10 = &tStack_44;
      for (iVar9 = 0xb; iVar9 != 0; iVar9 = iVar9 + -1) {
        (ptVar10->bmiHeader).biSize = 0;
        ptVar10 = (tagBITMAPINFO *)&(ptVar10->bmiHeader).biWidth;
      }
      tStack_44.bmiHeader.biSize = 0x28;
      tStack_44.bmiHeader.biWidth = local_14;
      tStack_44.bmiHeader.biHeight = (LONG)cLines;
      tStack_44.bmiHeader.biPlanes = 1;
      tStack_44.bmiHeader.biBitCount = 0x20;
      tStack_44.bmiHeader.biCompression = 0;
      pvStack_6c = lpvBits;
      local_8c = GetDC((HWND)0x0);
      local_9c = CreateCompatibleDC(local_8c);
      if (local_9c == (HDC)0x0) {
        iVar9 = -0x7fffbffb;
      }
      else {
        h = SelectObject(local_9c,local_80.hbmMask);
        GetDIBits(local_9c,local_80.hbmMask,0,(UINT)cLines,lpvBits,&tStack_44,0);
        SelectObject(local_9c,h);
        uVar1 = local_a0;
        if (!bVar12) {
          local_94 = crt::New((int)cLines_00 * local_a0 * 4);
          local_90 = CreateCompatibleDC(local_8c);
          if (local_90 == (HDC)0x0) {
            iVar9 = -0x7fffbffb;
            goto LAB_1007b6e7;
          }
          SelectObject(local_90,local_80.hbmColor);
          GetDIBits(local_90,local_80.hbmColor,0,(UINT)cLines_00,local_94,&tStack_44,0);
        }
        (**(code **)(*local_a4 + 0x34))(local_a4,auStack_4c,0,0);
        local_a8 = 0;
        if (cLines_00 != (int *)0x0) {
          puStack_98 = puStack_58;
          iStack_64 = -uVar1;
          iStack_68 = uVar1 * -4;
          local_94 = (void *)(((int)cLines + -1) * uVar1);
          local_80.yHotspot = ((int)cLines_00 * 4 + -4) * uVar1 + (int)lpvBits;
          uVar4 = uVar1;
          do {
            uVar11 = 0;
            if (uVar4 != 0) {
              iStack_60 = (int)local_a4 - (int)lpvBits;
              bVar5 = 0xf;
              puVar6 = (uint *)local_80.yHotspot;
              puVar7 = puStack_98;
              do {
                if (cVar13 == '\0') {
                  uVar4 = *(uint *)(iStack_60 + (int)puVar6);
                  uVar8 = *puVar6;
                }
                else {
                  uVar4 = *puVar6;
                  uVar8 = *(uint *)((int)lpvBits + ((int)local_94 + uVar11) * 4);
                }
                if (uVar8 == 0) {
                  *puVar7 = uVar4 | 0xff000000;
                }
                else {
                  *puVar7 = 0;
                }
                if (((cStack_4 != '\0') && (uVar11 < 0xc)) && (local_a8 < 5)) {
                  local_80.hbmMask = (HBITMAP)0xa2a0ccc0;
                  pvStack_6c = (void *)CONCAT22(pvStack_6c._2_2_,0xccc0);
                  local_80.hbmColor = (HBITMAP)0xa2a0a4a0;
                  lpvBits = (void *)local_80.xHotspot;
                  if ((1 << (bVar5 & 0x1f) &
                      (uint)*(ushort *)((int)&local_80.hbmMask + local_a8 * 2)) != 0) {
                    *puVar7 = *puVar7 | 0xff808080;
                  }
                }
                uVar11 = uVar11 + 1;
                puVar6 = puVar6 + 1;
                puVar7 = puVar7 + 1;
                bVar5 = bVar5 - 1;
                uVar4 = unaff_EBX;
              } while (uVar11 < unaff_EBX);
            }
            local_a8 = local_a8 + 1;
            puStack_98 = puStack_98 + uVar4;
            local_94 = (void *)((int)local_94 + iStack_64);
            local_80.yHotspot = local_80.yHotspot + -uVar1 * 4;
          } while (local_a8 < unaff_EDI);
        }
        (**(code **)(*unaff_ESI + 0x38))(unaff_ESI);
        iVar9 = (**(code **)(*local_10 + 0x28))(local_10,local_90,local_8c,unaff_EDI);
        if (-1 < iVar9) {
          iVar9 = 0;
        }
      }
    }
  }
LAB_1007b6e7:
  if (local_80.hbmMask != (HBITMAP)0x0) {
    DeleteObject(local_80.hbmMask);
  }
  if (local_80.hbmColor != (HBITMAP)0x0) {
    DeleteObject(local_80.hbmColor);
  }
  if (local_8c != (HDC)0x0) {
    ReleaseDC((HWND)0x0,local_8c);
  }
  if (local_90 != (HDC)0x0) {
    DeleteDC(local_90);
  }
  if (local_9c != (HDC)0x0) {
    DeleteDC(local_9c);
  }
  if (local_94 != (void *)0x0) {
    crt::Delete(local_94);
  }
  if (lpvBits != (void *)0x0) {
    crt::Delete(lpvBits);
  }
  if (local_a4 != (int *)0x0) {
    (**(code **)(*local_a4 + 8))(local_a4);
  }
  return iVar9;
}

/* ---- 1007b890 FUN_1007b890  size=74  callers=3  [library] ----
 */
int FUN_1007b890(int *param_1,int param_2,int param_3)

{
  int *in_ECX;
  int *piVar1;
  
  if ((((-1 < param_2) && (param_2 < in_ECX[1])) && (-1 < param_3)) &&
     (param_3 = param_3 + param_2, param_3 <= in_ECX[1])) {
    if (param_2 < param_3) {
      piVar1 = (int *)(*in_ECX + param_2 * 4);
      do {
        if (*param_1 == *piVar1) {
          return param_2;
        }
        param_2 = param_2 + 1;
        piVar1 = piVar1 + 1;
      } while (param_2 < param_3);
    }
    return -1;
  }
  return -1;
}

/* ---- 1007b8e0 FUN_1007b8e0  size=74  callers=3  [library] ----
 */
int FUN_1007b8e0(int *param_1,int param_2,int param_3)

{
  int *in_ECX;
  int *piVar1;
  
  if ((((-1 < param_2) && (param_2 < in_ECX[1])) && (-1 < param_3)) &&
     (param_3 = param_3 + param_2, param_3 <= in_ECX[1])) {
    if (param_2 < param_3) {
      piVar1 = (int *)(*in_ECX + param_2 * 4);
      do {
        if (*param_1 == *piVar1) {
          return param_2;
        }
        param_2 = param_2 + 1;
        piVar1 = piVar1 + 1;
      } while (param_2 < param_3);
    }
    return -1;
  }
  return -1;
}

/* ---- 1007b930 IntArray::SetAt  size=37  callers=3  [reversed] ----
 */
/* samp-re: reversed */

undefined4 IntArray::SetAt(int param_1,undefined4 *param_2)

{
  int *in_ECX;
  
  if ((-1 < param_1) && (param_1 < in_ECX[1])) {
    *(undefined4 *)(*in_ECX + param_1 * 4) = *param_2;
    return 0;
  }
  return 0x80070057;
}

/* ---- 1007b960 FUN_1007b960  size=67  callers=2  [library] ----
 */
undefined4 FUN_1007b960(int param_1,undefined4 *param_2)

{
  int *in_ECX;
  undefined4 *puVar1;
  
  if ((-1 < param_1) && (param_1 < in_ECX[1])) {
    puVar1 = (undefined4 *)(param_1 * 0x11 + *in_ECX);
    *puVar1 = *param_2;
    puVar1[1] = param_2[1];
    puVar1[2] = param_2[2];
    puVar1[3] = param_2[3];
    *(undefined1 *)(puVar1 + 4) = *(undefined1 *)(param_2 + 4);
    return 0;
  }
  return 0x80070057;
}

/* ---- 1007b9b0 IntArray::SetSizeInternal  size=142  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 IntArray::SetSizeInternal(int param_1)

{
  int iVar1;
  void *pvVar2;
  undefined4 *in_ECX;
  int iVar3;
  
  if (param_1 < 0) {
    return 0x80070057;
  }
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[2] = 0;
    in_ECX[1] = 0;
    return 0;
  }
  if (((void *)*in_ECX == (void *)0x0) || ((int)in_ECX[2] < param_1)) {
    iVar1 = in_ECX[2];
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1;
    }
    if (param_1 <= iVar1 + iVar3) {
      param_1 = iVar1 + iVar3;
    }
    pvVar2 = crt::Realloc((void *)*in_ECX,param_1 * 4);
    if (pvVar2 == (void *)0x0) {
      return 0x8007000e;
    }
    *in_ECX = pvVar2;
    in_ECX[2] = param_1;
  }
  return 0;
}

/* ---- 1007ba40 FUN_1007ba40  size=142  callers=1  [library] ----
 */
undefined4 FUN_1007ba40(int param_1)

{
  int iVar1;
  void *pvVar2;
  undefined4 *in_ECX;
  int iVar3;
  
  if (param_1 < 0) {
    return 0x80070057;
  }
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[2] = 0;
    in_ECX[1] = 0;
    return 0;
  }
  if (((void *)*in_ECX == (void *)0x0) || ((int)in_ECX[2] < param_1)) {
    iVar1 = in_ECX[2];
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1;
    }
    if (param_1 <= iVar1 + iVar3) {
      param_1 = iVar1 + iVar3;
    }
    pvVar2 = crt::Realloc((void *)*in_ECX,param_1 * 0x11);
    if (pvVar2 == (void *)0x0) {
      return 0x8007000e;
    }
    *in_ECX = pvVar2;
    in_ECX[2] = param_1;
  }
  return 0;
}

/* ---- 1007bad0 StringCchCopyA  size=28  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 StringCchCopyA(undefined4 param_1,uint param_2)

{
  undefined4 uVar1;
  
  if (0x7fffffff < param_2) {
    return 0x80070057;
  }
  uVar1 = StringCopyWorkerA();
  return uVar1;
}

/* ---- 1007baf0 StringCchPrintfA  size=39  callers=10  [reversed] ----
 */
/* samp-re: reversed */

undefined4 StringCchPrintfA(undefined4 param_1,uint param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  if (0x7fffffff < param_2) {
    return 0x80070057;
  }
  uVar1 = StringVPrintfWorkerA(param_1,param_2,param_3,&stack0x00000010);
  return uVar1;
}

/* ---- 1007bb80 FUN_1007bb80  size=12  callers=0  [library] ----
 */
void FUN_1007bb80(void)

{
  DXUTState::Create();
  return;
}

/* ---- 1007bb90 FUN_1007bb90  size=123  callers=1  [library] ----
 */
uint FUN_1007bb90(int *param_1,char *param_2,int param_3)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  int iVar4;
  
  pcVar3 = (char *)(*param_1 + param_3);
  *param_1 = (int)pcVar3;
  if (*pcVar3 != ':') {
    *param_2 = '\0';
    return (uint)pcVar3 & 0xffffff00;
  }
  pcVar3 = pcVar3 + 1;
  *param_1 = (int)pcVar3;
  iVar4 = 0x100;
  pcVar2 = param_2;
  do {
    if (*pcVar3 == '\0') {
      if (iVar4 != 0) goto LAB_1007bbca;
      break;
    }
    *pcVar2 = *pcVar3;
    pcVar2 = pcVar2 + 1;
    pcVar3 = pcVar3 + 1;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  pcVar2 = pcVar2 + -1;
LAB_1007bbca:
  *pcVar2 = '\0';
  cVar1 = *param_2;
  for (pcVar3 = param_2; (cVar1 != '\0' && (' ' < *pcVar3)); pcVar3 = pcVar3 + 1) {
    cVar1 = pcVar3[1];
  }
  *pcVar3 = '\0';
  pcVar3 = param_2 + 1;
  do {
    cVar1 = *param_2;
    param_2 = param_2 + 1;
  } while (cVar1 != '\0');
  *param_1 = *param_1 + ((int)param_2 - (int)pcVar3);
  return CONCAT31((int3)((uint)((int)param_2 - (int)pcVar3) >> 8),1);
}

/* ---- 1007bc10 FUN_1007bc10  size=296  callers=1  [library] ----
 */
undefined4 FUN_1007bc10(int param_1,int param_2,int param_3,int param_4,int param_5,int *param_6)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int *piVar7;
  int iVar8;
  int local_20;
  int local_1c;
  int local_18;
  
  iVar2 = param_1;
  iVar6 = 0;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  if (*(int *)(param_1 + 0x10) != 0) {
    *param_6 = param_2;
    param_6[1] = param_3;
    param_6[2] = param_4;
    param_6[3] = param_5;
    return 0;
  }
  piVar7 = (int *)(param_1 + 0x50);
  iVar1 = *(int *)(*piVar7 + 0x554);
  iVar8 = 100000;
  param_1 = 0;
  if (0 < iVar1) {
    piVar7 = *(int **)(*piVar7 + 0x550);
    do {
      if ((piVar7[3] == *(int *)(iVar2 + 8)) &&
         (uVar4 = piVar7[1] - param_3 >> 0x1f, uVar5 = *piVar7 - param_2 >> 0x1f,
         iVar3 = ((piVar7[1] - param_3 ^ uVar4) - uVar4) + ((*piVar7 - param_2 ^ uVar5) - uVar5),
         iVar3 < iVar8)) {
        local_20 = *piVar7;
        local_1c = piVar7[1];
        local_18 = piVar7[2];
        iVar6 = piVar7[3];
        iVar8 = iVar3;
        if (iVar3 == 0) break;
      }
      param_1 = param_1 + 1;
      piVar7 = piVar7 + 4;
    } while (param_1 < iVar1);
  }
  if (local_20 != 0) {
    *param_6 = local_20;
    param_6[1] = local_1c;
    param_6[2] = local_18;
    param_6[3] = iVar6;
    return 0;
  }
  *param_6 = param_2;
  param_6[1] = param_3;
  param_6[2] = param_4;
  param_6[3] = param_5;
  return 0x80004005;
}

/* ---- 1007bd40 DXUTGetHWND  size=33  callers=15  [reversed] ----
 */
/* samp-re: reversed */

void DXUTGetHWND(void)

{
  char cVar1;
  
  cVar1 = DXUTIsWindowed();
  if (cVar1 != '\0') {
    DXUTGetState();
    DXUTState::GetHWNDDeviceWindowed();
    return;
  }
  DXUTGetState();
  DXUTState::GetHWNDDeviceFullScreen();
  return;
}

/* ---- 1007bdb0 DXUTDisplayErrorMessage  size=755  callers=6  [reversed] ----
 * strings: 'Could not initialize Direct3D. You may want to check that the latest version of; 'Incorrect version of Direct3D and/or D3DX.'; 'Could not find required media. Ensure that the DirectX SDK is correctly install; 'The D3D device has a non-zero reference count, meaning some objects were not re; 'Failed creating the Direct3D device.'; 'Failed resetting the Direct3D device.'; 'Failed creating Direct3D device objects.'; 'Failed resetting Direct3D device objects.'
 */
/* samp-re: reversed */

void DXUTDisplayErrorMessage(undefined4 param_1)

{
  bool bVar1;
  char cVar2;
  char *pcVar3;
  HWND pHVar4;
  LPCSTR lpCaption;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  char *pcVar8;
  UINT uType;
  char local_200 [512];
  
  bVar1 = true;
  switch(param_1) {
  case 0x80040901:
    uVar7 = 2;
    iVar5 = 0x200;
    pcVar8 = local_200;
    do {
      pcVar3 = pcVar8;
      if (pcVar3[(int)
                 "Could not initialize Direct3D. You may want to check that the latest version of DirectX is correctly installed on your system.  Also make sure that this program was compiled with header files that match the installed DirectX DLLs."
                 - (int)local_200] == '\0') {
        if (iVar5 == 0) {
          pcVar3 = pcVar3 + -1;
        }
        *pcVar3 = '\0';
        goto LAB_1007c03b;
      }
      *pcVar3 = pcVar3[(int)
                       "Could not initialize Direct3D. You may want to check that the latest version of DirectX is correctly installed on your system.  Also make sure that this program was compiled with header files that match the installed DirectX DLLs."
                       - (int)local_200];
      iVar5 = iVar5 + -1;
      pcVar8 = pcVar3 + 1;
    } while (iVar5 != 0);
    *pcVar3 = '\0';
    break;
  case 0x80040902:
    uVar7 = 3;
    iVar5 = GetSystemMetrics(0x1000);
    iVar6 = 0x200;
    if (iVar5 == 0) {
      pcVar8 = local_200;
      do {
        pcVar3 = pcVar8;
        if (pcVar3[(int)"Could not find any compatible Direct3D devices." - (int)local_200] == '\0')
        {
          if (iVar6 == 0) {
            pcVar3 = pcVar3 + -1;
          }
          *pcVar3 = '\0';
          goto LAB_1007c03b;
        }
        *pcVar3 = pcVar3[(int)"Could not find any compatible Direct3D devices." - (int)local_200];
        iVar6 = iVar6 + -1;
        pcVar8 = pcVar3 + 1;
      } while (iVar6 != 0);
      *pcVar3 = '\0';
    }
    else {
      pcVar8 = local_200;
      do {
        pcVar3 = pcVar8;
        if (pcVar3[(int)"Direct3D does not work over a remote session." - (int)local_200] == '\0') {
          if (iVar6 == 0) {
            pcVar3 = pcVar3 + -1;
          }
          *pcVar3 = '\0';
          goto LAB_1007c03b;
        }
        *pcVar3 = pcVar3[(int)"Direct3D does not work over a remote session." - (int)local_200];
        iVar6 = iVar6 + -1;
        pcVar8 = pcVar3 + 1;
      } while (iVar6 != 0);
      *pcVar3 = '\0';
    }
    break;
  case 0x80040903:
    uVar7 = 4;
    iVar5 = 0x200;
    bVar1 = true;
    pcVar8 = local_200;
    do {
      pcVar3 = pcVar8;
      if (pcVar3[(int)
                 "Could not find required media. Ensure that the DirectX SDK is correctly installed."
                 - (int)local_200] == '\0') {
        if (iVar5 == 0) {
          pcVar3 = pcVar3 + -1;
        }
        *pcVar3 = '\0';
        goto LAB_1007c03b;
      }
      *pcVar3 = pcVar3[(int)
                       "Could not find required media. Ensure that the DirectX SDK is correctly installed."
                       - (int)local_200];
      iVar5 = iVar5 + -1;
      pcVar8 = pcVar3 + 1;
    } while (iVar5 != 0);
    *pcVar3 = '\0';
    break;
  case 0x80040904:
    uVar7 = 5;
    iVar5 = 0x200;
    bVar1 = true;
    pcVar8 = local_200;
    do {
      pcVar3 = pcVar8;
      if (pcVar3[(int)
                 "The D3D device has a non-zero reference count, meaning some objects were not released."
                 - (int)local_200] == '\0') {
        if (iVar5 == 0) {
          pcVar3 = pcVar3 + -1;
        }
        *pcVar3 = '\0';
        goto LAB_1007c03b;
      }
      *pcVar3 = pcVar3[(int)
                       "The D3D device has a non-zero reference count, meaning some objects were not released."
                       - (int)local_200];
      iVar5 = iVar5 + -1;
      pcVar8 = pcVar3 + 1;
    } while (iVar5 != 0);
    *pcVar3 = '\0';
    break;
  case 0x80040905:
    uVar7 = 6;
    iVar5 = 0x200;
    bVar1 = true;
    pcVar8 = local_200;
    do {
      pcVar3 = pcVar8;
      if (pcVar3[(int)"Failed creating the Direct3D device." - (int)local_200] == '\0') {
        if (iVar5 == 0) {
          pcVar3 = pcVar3 + -1;
        }
        *pcVar3 = '\0';
        goto LAB_1007c03b;
      }
      *pcVar3 = pcVar3[(int)"Failed creating the Direct3D device." - (int)local_200];
      iVar5 = iVar5 + -1;
      pcVar8 = pcVar3 + 1;
    } while (iVar5 != 0);
    *pcVar3 = '\0';
    break;
  case 0x80040906:
    uVar7 = 7;
    iVar5 = 0x200;
    bVar1 = true;
    pcVar8 = local_200;
    do {
      pcVar3 = pcVar8;
      if (pcVar3[(int)"Failed resetting the Direct3D device." - (int)local_200] == '\0') {
        if (iVar5 == 0) {
          pcVar3 = pcVar3 + -1;
        }
        *pcVar3 = '\0';
        goto LAB_1007c03b;
      }
      *pcVar3 = pcVar3[(int)"Failed resetting the Direct3D device." - (int)local_200];
      iVar5 = iVar5 + -1;
      pcVar8 = pcVar3 + 1;
    } while (iVar5 != 0);
    *pcVar3 = '\0';
    break;
  case 0x80040907:
    uVar7 = 8;
    iVar5 = 0x200;
    bVar1 = true;
    pcVar8 = local_200;
    do {
      pcVar3 = pcVar8;
      if (pcVar3[(int)"Failed creating Direct3D device objects." - (int)local_200] == '\0') {
        if (iVar5 == 0) {
          pcVar3 = pcVar3 + -1;
        }
        *pcVar3 = '\0';
        goto LAB_1007c03b;
      }
      *pcVar3 = pcVar3[(int)"Failed creating Direct3D device objects." - (int)local_200];
      iVar5 = iVar5 + -1;
      pcVar8 = pcVar3 + 1;
    } while (iVar5 != 0);
    *pcVar3 = '\0';
    break;
  case 0x80040908:
    uVar7 = 9;
    iVar5 = 0x200;
    bVar1 = true;
    pcVar8 = local_200;
    do {
      pcVar3 = pcVar8;
      if (pcVar3[(int)"Failed resetting Direct3D device objects." - (int)local_200] == '\0') {
        if (iVar5 == 0) {
          pcVar3 = pcVar3 + -1;
        }
        *pcVar3 = '\0';
        goto LAB_1007c03b;
      }
      *pcVar3 = pcVar3[(int)"Failed resetting Direct3D device objects." - (int)local_200];
      iVar5 = iVar5 + -1;
      pcVar8 = pcVar3 + 1;
    } while (iVar5 != 0);
    *pcVar3 = '\0';
    break;
  case 0x80040909:
    uVar7 = 10;
    iVar5 = 0x200;
    bVar1 = true;
    pcVar8 = local_200;
    do {
      pcVar3 = pcVar8;
      if (pcVar3[(int)"Incorrect version of Direct3D and/or D3DX." - (int)local_200] == '\0') {
        if (iVar5 == 0) {
          pcVar3 = pcVar3 + -1;
        }
        *pcVar3 = '\0';
        goto LAB_1007c03b;
      }
      *pcVar3 = pcVar3[(int)"Incorrect version of Direct3D and/or D3DX." - (int)local_200];
      iVar5 = iVar5 + -1;
      pcVar8 = pcVar3 + 1;
    } while (iVar5 != 0);
    *pcVar3 = '\0';
    break;
  default:
    bVar1 = false;
    uVar7 = 1;
  }
LAB_1007c03b:
  DXUTGetState(uVar7);
  DXUTState::SetExitCode(uVar7);
  DXUTGetState();
  cVar2 = DXUTState::GetShowMsgBoxOnError();
  pcVar8 = local_200;
  if ((bVar1) && (cVar2 != '\0')) {
    pcVar3 = (char *)DXUTGetWindowTitle();
    uType = 0x10;
    if (*pcVar3 == '\0') {
      pcVar3 = "DirectX Application";
      pHVar4 = (HWND)DXUTGetHWND();
      MessageBoxA(pHVar4,pcVar8,pcVar3,uType);
      return;
    }
    lpCaption = (LPCSTR)DXUTGetWindowTitle();
    pcVar8 = local_200;
    pHVar4 = (HWND)DXUTGetHWND();
    MessageBoxA(pHVar4,pcVar8,lpCaption,uType);
  }
  return;
}

/* ---- 1007c120 IntArray::Add  size=40  callers=3  [reversed] ----
 */
/* samp-re: reversed */

int IntArray::Add(undefined4 *param_1)

{
  int iVar1;
  int *in_ECX;
  
  iVar1 = SetSizeInternal(in_ECX[1] + 1);
  if (-1 < iVar1) {
    *(undefined4 *)(*in_ECX + in_ECX[1] * 4) = *param_1;
    in_ECX[1] = in_ECX[1] + 1;
    iVar1 = 0;
  }
  return iVar1;
}

/* ---- 1007c150 FUN_1007c150  size=72  callers=0  [library] ----
 */
int FUN_1007c150(undefined4 *param_1)

{
  int iVar1;
  int *in_ECX;
  undefined4 *puVar2;
  
  iVar1 = FUN_1007ba40(in_ECX[1] + 1);
  if (-1 < iVar1) {
    puVar2 = (undefined4 *)(in_ECX[1] * 0x11 + *in_ECX);
    *puVar2 = *param_1;
    puVar2[1] = param_1[1];
    puVar2[2] = param_1[2];
    puVar2[3] = param_1[3];
    *(undefined1 *)(puVar2 + 4) = *(undefined1 *)(param_1 + 4);
    in_ECX[1] = in_ECX[1] + 1;
    iVar1 = 0;
  }
  return iVar1;
}

/* ---- 1007c1c0 DXUTCleanup3DEnvironment  size=355  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void DXUTCleanup3DEnvironment(void)

{
  char cVar1;
  int *piVar2;
  code *pcVar3;
  int iVar4;
  void *_Memory;
  undefined4 *puVar5;
  char unaff_retaddr;
  undefined4 uVar6;
  
  piVar2 = (int *)DXUTGetD3DDevice();
  if (piVar2 != (int *)0x0) {
    uVar6 = 1;
    DXUTGetState(1);
    DXUTState::SetInsideDeviceCallback(uVar6);
    DXUTGetState();
    cVar1 = DXUTState::GetDeviceObjectsReset();
    if (cVar1 == '\x01') {
      DXUTGetState();
      pcVar3 = (code *)DXUTState::GetDeviceLostFunc();
      if (pcVar3 != (code *)0x0) {
        DXUTGetState();
        uVar6 = DXUTState::GetDeviceLostFuncUserContext();
        (*pcVar3)(uVar6);
      }
      uVar6 = 0;
      DXUTGetState(0);
      DXUTState::SetDeviceObjectsReset(uVar6);
      DXUTGetGlobalResourceCache();
      CDXUTResourceCache::OnLostDevice();
    }
    DXUTGetState();
    cVar1 = DXUTState::GetDeviceObjectsCreated();
    if (cVar1 == '\x01') {
      DXUTGetState();
      pcVar3 = (code *)DXUTState::GetDeviceDestroyedFunc();
      if (pcVar3 != (code *)0x0) {
        DXUTGetState();
        uVar6 = DXUTState::GetDeviceDestroyedFuncUserContext();
        (*pcVar3)(uVar6);
      }
      uVar6 = 0;
      DXUTGetState(0);
      DXUTState::SetDeviceObjectsCreated(uVar6);
      DXUTGetGlobalResourceCache();
      CDXUTResourceCache::OnDestroyDevice();
    }
    uVar6 = 0;
    DXUTGetState(0);
    DXUTState::SetInsideDeviceCallback(uVar6);
    iVar4 = (**(code **)(*piVar2 + 8))(piVar2);
    if (iVar4 != 0) {
      DXUTDisplayErrorMessage(0x80040904);
    }
    uVar6 = 0;
    DXUTGetState(0);
    DXUTState::SetD3DDevice(uVar6);
    if (unaff_retaddr != '\0') {
      DXUTGetState();
      _Memory = (void *)DXUTState::GetCurrentDeviceSettings();
      if (_Memory != (void *)0x0) {
        crt::Delete(_Memory);
      }
      uVar6 = 0;
      DXUTGetState(0);
      DXUTState::SetCurrentDeviceSettings(uVar6);
    }
    DXUTGetState();
    puVar5 = (undefined4 *)DXUTState::GetBackBufferSurfaceDesc();
    *puVar5 = 0;
    puVar5[1] = 0;
    puVar5[2] = 0;
    puVar5[3] = 0;
    puVar5[4] = 0;
    puVar5[5] = 0;
    puVar5[6] = 0;
    puVar5[7] = 0;
    DXUTGetState();
    puVar5 = (undefined4 *)DXUTState::GetCaps();
    uVar6 = 0;
    for (iVar4 = 0x4c; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = 0;
      puVar5 = puVar5 + 1;
    }
    DXUTGetState(0);
    DXUTState::SetDeviceCreated(uVar6);
  }
  return;
}

/* ---- 1007c330 FUN_1007c330  size=49  callers=1  [library] ----
 */
bool FUN_1007c330(undefined4 param_1)

{
  int iVar1;
  int in_ECX;
  
  if (0 < *(int *)(in_ECX + 4)) {
    iVar1 = FUN_1007b890(param_1,0,*(int *)(in_ECX + 4));
    return iVar1 != -1;
  }
  return false;
}

/* ---- 1007c3c0 FUN_1007c3c0  size=664  callers=1  [library] ----
 */
undefined4 FUN_1007c3c0(int *param_1,int *param_2,int *param_3)

{
  bool bVar1;
  char cVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  if ((((((*param_3 == 1) && (*param_1 != *param_2)) ||
        ((param_3[1] == 1 && (param_1[1] != param_2[1])))) ||
       ((param_3[2] == 1 && (param_1[4] != param_2[0xc])))) ||
      ((param_3[3] == 1 && (param_1[2] != param_2[2])))) ||
     (((param_3[4] == 1 && ((*(byte *)(param_2 + 3) & 0x40) != 0)) &&
      ((*(uint *)(param_1[0x15] + 0x24) & 0x10000) == 0)))) {
    return 0;
  }
  if (param_3[5] == 1) {
    iVar4 = *(int *)(param_1[0x14] + 0x554);
    iVar6 = 0;
    if (0 < iVar4) {
      piVar3 = *(int **)(param_1[0x14] + 0x550);
      do {
        if (((piVar3[3] == param_1[2]) && (*piVar3 == param_2[4])) && (piVar3[1] == param_2[5]))
        goto LAB_1007c498;
        iVar6 = iVar6 + 1;
        piVar3 = piVar3 + 4;
      } while (iVar6 < iVar4);
    }
  }
  else {
LAB_1007c498:
    if ((param_3[6] != 1) || (param_1[3] == param_2[6])) {
      if (param_3[8] == 1) {
        iVar4 = 0;
        if (0 < param_1[9]) {
          do {
            if ((*(int *)(param_1[8] + iVar4 * 4) == param_2[8]) &&
               ((uint)param_2[9] <= *(uint *)(param_1[0xb] + iVar4 * 4))) goto LAB_1007c4e9;
            iVar4 = iVar4 + 1;
          } while (iVar4 < param_1[9]);
        }
        return 0;
      }
LAB_1007c4e9:
      if (param_3[10] == 1) {
        if (((param_3[0xb] == 1) && (param_2[0xe] != 0)) &&
           (cVar2 = FUN_1007c330(param_2 + 0xe), cVar2 == '\0')) {
          return 0;
        }
        if (param_2[0xe] != 0) {
          bVar1 = false;
          iVar4 = FUN_100820a0(param_2[0xe]);
          if (param_1[6] < 1) {
            return 0;
          }
          iVar6 = 0;
          do {
            iVar5 = FUN_100820a0(*(undefined4 *)(param_1[5] + iVar6 * 4));
            if (iVar5 == iVar4) {
              bVar1 = true;
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < param_1[6]);
          if (!bVar1) {
            return 0;
          }
        }
      }
      if ((param_3[0xb] == 1) && (param_2[0xe] != 0)) {
        bVar1 = false;
        iVar4 = FUN_10082100(param_2[0xe]);
        iVar6 = 0;
        if (param_1[6] < 1) {
          return 0;
        }
        do {
          iVar5 = FUN_10082100(*(undefined4 *)(param_1[5] + iVar6 * 4));
          if (iVar5 == iVar4) {
            bVar1 = true;
          }
          iVar6 = iVar6 + 1;
        } while (iVar6 < param_1[6]);
        if (!bVar1) {
          return 0;
        }
      }
      if (param_3[0xd] == 1) {
        iVar4 = *(int *)(param_1[0x14] + 0x554);
        iVar6 = 0;
        if (0 < iVar4) {
          iVar5 = *(int *)(param_1[0x14] + 0x550);
          do {
            if ((*(int *)(iVar5 + 0xc) == param_1[2]) && (*(int *)(iVar5 + 8) == param_2[0x10]))
            goto LAB_1007c626;
            iVar6 = iVar6 + 1;
            iVar5 = iVar5 + 0x10;
          } while (iVar6 < iVar4);
        }
        return 0;
      }
LAB_1007c626:
      if ((param_3[0xe] != 1) ||
         ((0 < param_1[0xf] && (iVar4 = FUN_1007b8e0(param_2 + 0x11,0,param_1[0xf]), iVar4 != -1))))
      {
        return 1;
      }
    }
  }
  return 0;
}

/* ---- 1007c660 FUN_1007c660  size=783  callers=1  [library] ----
 * strings: 'fff?Unrecognized flag: %s'; 'fff?Unrecognized flag: %s'
 */
float10 FUN_1007c660(int *param_1,int *param_2,int param_3)

{
  float fVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  bool bVar6;
  float local_18;
  int local_14;
  
  local_18 = 0.0;
  if (*param_1 == *param_2) {
    local_18 = 1000.0;
  }
  if (param_1[1] == param_2[1]) {
    local_18 = local_18 + 100.0;
  }
  if (param_1[1] == 1) {
    local_18 = local_18 + 0.1;
  }
  if (param_1[4] == param_2[0xc]) {
    local_18 = local_18 + 10.0;
  }
  if (param_1[2] == param_2[2]) {
    local_18 = local_18 + 1.0;
  }
  else {
    iVar4 = FUN_10081fa0(param_1[2]);
    iVar5 = FUN_10081fa0(param_2[2]);
    uVar2 = iVar4 - iVar5 >> 0x1f;
    fVar1 = 0.9 - (float)(int)((iVar4 - iVar5 ^ uVar2) - uVar2) * 0.2;
    if (fVar1 <= 0.0) {
      fVar1 = 0.0;
    }
    local_18 = fVar1 + local_18;
  }
  if (param_1[4] == 0) {
    uVar2 = FUN_10081fa0(*(undefined4 *)(param_3 + 0xc));
    if (uVar2 < 8) {
      bVar6 = param_1[2] == 0x16;
    }
    else {
      bVar6 = param_1[2] == *(int *)(param_3 + 0xc);
    }
    if (bVar6) {
      local_18 = local_18 + 0.1;
    }
  }
  if (((param_2[3] & 0xc0U) != 0) && ((*(uint *)(param_1[0x15] + 0x24) & 0x10000) != 0)) {
    local_18 = local_18 + 1.0;
  }
  if ((*(uint *)(param_1[0x15] + 0x24) & 0x10000) != 0) {
    local_18 = local_18 + 0.1;
  }
  local_14 = *(int *)(param_1[0x14] + 0x554);
  bVar6 = false;
  if (0 < local_14) {
    piVar3 = *(int **)(param_1[0x14] + 0x550);
    do {
      if (((piVar3[3] == param_1[2]) && (*piVar3 == param_2[4])) && (piVar3[1] == param_2[5])) {
        bVar6 = true;
      }
      piVar3 = piVar3 + 4;
      local_14 = local_14 + -1;
    } while (local_14 != 0);
    if (bVar6) {
      local_18 = local_18 + 1.0;
    }
  }
  iVar4 = param_1[3];
  if (iVar4 == param_2[6]) {
    local_18 = local_18 + 1.0;
  }
  else {
    iVar5 = FUN_10081fa0(param_2[6]);
    iVar4 = FUN_10081fa0(iVar4);
    uVar2 = iVar4 - iVar5 >> 0x1f;
    fVar1 = 0.9 - (float)(int)((iVar4 - iVar5 ^ uVar2) - uVar2) * 0.2;
    if (fVar1 <= 0.0) {
      fVar1 = 0.0;
    }
    local_18 = fVar1 + local_18;
  }
  if (param_1[3] == param_1[2]) {
    local_18 = local_18 + 0.1;
  }
  iVar4 = 0;
  if (0 < param_1[9]) {
    do {
      if ((*(int *)(param_1[8] + iVar4 * 4) == param_2[8]) &&
         ((uint)param_2[9] <= *(uint *)(param_1[0xb] + iVar4 * 4))) {
        local_18 = local_18 + 1.0;
        break;
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < param_1[9]);
  }
  if ((0 < param_1[6]) && (iVar4 = FUN_1007b890(param_2 + 0xe,0,param_1[6]), iVar4 != -1)) {
    local_18 = local_18 + 1.0;
  }
  iVar4 = *(int *)(param_1[0x14] + 0x554);
  bVar6 = false;
  if (0 < iVar4) {
    iVar5 = *(int *)(param_1[0x14] + 0x550);
    do {
      if ((*(int *)(iVar5 + 0xc) == param_1[2]) && (*(int *)(iVar5 + 8) == param_2[0x10])) {
        bVar6 = true;
      }
      iVar5 = iVar5 + 0x10;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
    if (bVar6) {
      local_18 = local_18 + 1.0;
    }
  }
  if ((0 < param_1[0xf]) && (iVar4 = FUN_1007b8e0(param_2 + 0x11,0,param_1[0xf]), iVar4 != -1)) {
    return (float10)local_18 + (float10)1.0;
  }
  return (float10)local_18;
}

/* ---- 1007c970 DXUTShutdown  size=100  callers=6  [reversed] ----
 */
/* samp-re: reversed */

void DXUTShutdown(undefined4 param_1)

{
  HWND hWnd;
  int *piVar1;
  undefined4 uVar2;
  
  hWnd = (HWND)DXUTGetHWND();
  if (hWnd != (HWND)0x0) {
    SendMessageA(hWnd,0x10,0,0);
  }
  DXUTGetState(param_1);
  DXUTState::SetExitCode(param_1);
  DXUTCleanup3DEnvironment(1);
  DXUTAllowShortcutKeys(1);
  uVar2 = 0;
  DXUTGetState(0);
  DXUTState::SetDeviceList(uVar2);
  piVar1 = (int *)DXUTGetD3DObject();
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
  }
  uVar2 = 0;
  DXUTGetState(0);
  DXUTState::SetD3D(uVar2);
  return;
}

/* ---- 1007c9e0 FUN_1007c9e0  size=8  callers=3  [library] ----
 */
void FUN_1007c9e0(void)

{
  IntArray::SetSize(0);
  return;
}

/* ---- 1007ca30 DXUTGetState  size=92  callers=50  [reversed] ----
 */
/* samp-re: reversed */

undefined * DXUTGetState(void)

{
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e435e;
  local_c = ExceptionList;
  if ((g_101414E0 & 1) == 0) {
    g_101414E0 = g_101414E0 | 1;
    local_4 = 0;
    ExceptionList = &local_c;
    DXUTState::Create();
    AtExit(DXUTState::~DXUTState);
  }
  ExceptionList = local_c;
  return &g_10140D20;
}

/* ---- 1007cd30 FUN_1007cd30  size=282  callers=1  [library] ----
 */
void FUN_1007cd30(undefined4 *param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  
  DXUTGetState();
  iVar2 = FUN_10079f30();
  if (iVar2 != -1) {
    DXUTGetState();
    uVar3 = FUN_10079f30();
    *param_1 = uVar3;
  }
  DXUTGetState();
  cVar1 = FUN_1007a030();
  if (cVar1 != '\0') {
    param_1[0xc] = 0;
  }
  DXUTGetState();
  cVar1 = FUN_10079fb0();
  if (cVar1 != '\0') {
    param_1[0xc] = 1;
  }
  DXUTGetState();
  cVar1 = FUN_1007a330();
  if (cVar1 == '\0') {
    DXUTGetState();
    cVar1 = FUN_1007a2b0();
    if (cVar1 != '\0') {
      param_1[1] = 1;
    }
  }
  else {
    param_1[1] = 2;
  }
  DXUTGetState();
  iVar2 = FUN_1007a1b0();
  if (iVar2 != 0) {
    DXUTGetState();
    uVar3 = FUN_1007a1b0();
    param_1[4] = uVar3;
  }
  DXUTGetState();
  iVar2 = FUN_1007a230();
  if (iVar2 != 0) {
    DXUTGetState();
    uVar3 = FUN_1007a230();
    param_1[5] = uVar3;
  }
  DXUTGetState();
  cVar1 = FUN_1007a3b0();
  if (cVar1 != '\0') {
    param_1[3] = param_1[3] & 0xffffffdf | 0x50;
    return;
  }
  DXUTGetState();
  cVar1 = FUN_1007a430();
  if (cVar1 != '\0') {
    param_1[3] = param_1[3] & 0xffffffcf | 0x40;
    return;
  }
  DXUTGetState();
  cVar1 = FUN_1007a4b0();
  if (cVar1 != '\0') {
    param_1[3] = param_1[3] & 0xffffffaf | 0x20;
  }
  return;
}

/* ---- 1007ce50 FUN_1007ce50  size=160  callers=3  [library] ----
 */
void FUN_1007ce50(char param_1,char param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  DXUTGetState();
  iVar1 = FUN_10079cb0();
  iVar1 = iVar1 + (uint)(param_1 != '\0') * 2 + -1;
  if (iVar1 < 0) {
    iVar1 = 0;
  }
  iVar2 = iVar1;
  DXUTGetState(iVar1);
  FUN_10079c70(iVar2);
  DXUTGetState();
  iVar2 = FUN_10079c30();
  iVar2 = iVar2 + (uint)(param_2 != '\0') * 2 + -1;
  if (iVar2 < 0) {
    iVar2 = 0;
  }
  iVar4 = iVar2;
  DXUTGetState(iVar2);
  FUN_10079bf0(iVar4);
  DXUTGetGlobalTimer();
  if (iVar1 < 1) {
    FUN_10092ed0();
  }
  else {
    FUN_10092f40();
  }
  uVar3 = (uint)(0 < iVar2);
  DXUTGetState(uVar3);
  FUN_10079b30(uVar3);
  uVar3 = (uint)(0 < iVar1);
  DXUTGetState(uVar3);
  FUN_10079bb0(uVar3);
  return;
}

/* ---- 1007cef0 FUN_1007cef0  size=238  callers=1  [library] ----
 */
void FUN_1007cef0(void)

{
  int iVar1;
  undefined4 uVar2;
  float10 fVar3;
  float10 fVar4;
  float10 fVar5;
  double dVar6;
  
  DXUTGetState();
  fVar3 = (float10)FUN_10078ca0();
  DXUTGetState();
  iVar1 = FUN_10078d30();
  DXUTGetGlobalTimer();
  fVar4 = (float10)CDXUTTimer::GetAbsoluteTime();
  dVar6 = (double)fVar4;
  DXUTGetState();
  FUN_10078cf0();
  fVar4 = (float10)dVar6;
  if ((float10)1.0 < fVar4 - (float10)(double)fVar3) {
    fVar5 = (float10)(iVar1 + 1);
    if (iVar1 + 1 < 0) {
      fVar5 = fVar5 + (float10)4294967296.0;
    }
    DXUTGetState();
    FUN_10078d70();
    DXUTGetState(dVar6);
    FUN_10078c60(dVar6);
    DXUTGetState();
    FUN_10078cf0();
    DXUTGetState();
    iVar1 = FUN_1007b230();
    DXUTGetState();
    uVar2 = FUN_1007b1f0();
    StringCchPrintfA(iVar1,0x100,uVar2,(double)(float)(fVar5 / (fVar4 - (float10)(double)fVar3)));
    *(undefined1 *)(iVar1 + 0xff) = 0;
    return;
  }
  return;
}

/* ---- 1007d010 FUN_1007d010  size=102  callers=2  [library] ----
 */
void FUN_1007d010(void)

{
  int *piVar1;
  int iVar2;
  undefined4 *puVar3;
  int *piVar4;
  undefined1 local_4 [4];
  
  DXUTGetState();
  piVar1 = (int *)DXUTState::GetD3DDevice();
  piVar4 = (int *)0x0;
  iVar2 = (**(code **)(*piVar1 + 0x48))(piVar1,0,0,0,local_4);
  DXUTGetState();
  puVar3 = (undefined4 *)DXUTState::GetBackBufferSurfaceDesc();
  *puVar3 = 0;
  puVar3[1] = 0;
  puVar3[2] = 0;
  puVar3[3] = 0;
  puVar3[4] = 0;
  puVar3[5] = 0;
  puVar3[6] = 0;
  puVar3[7] = 0;
  if (-1 < iVar2) {
    (**(code **)(*piVar4 + 0x30))(piVar4,puVar3);
    if (piVar4 != (int *)0x0) {
      (**(code **)(*piVar4 + 8))(piVar4);
    }
  }
  return;
}

/* ---- 1007d150 FUN_1007d150  size=117  callers=0  [library] ----
 */
undefined4 FUN_1007d150(uint param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined1 local_4;
  
  DXUTGetState();
  piVar1 = (int *)FUN_1007b130();
  if (piVar1 == (int *)0x0) {
    return 1;
  }
  if (param_1 < (uint)piVar1[1]) {
    puVar2 = (undefined4 *)(param_1 * 0x11 + *piVar1);
    local_14 = *puVar2;
    local_10 = puVar2[1];
    local_c = puVar2[2];
    local_8 = puVar2[3];
    local_4 = 0;
    FUN_1007b960(param_1,&local_14);
    return 0;
  }
  return 0x80070057;
}

/* ---- 1007d1d0 DXUTGetD3DObject  size=12  callers=12  [reversed] ----
 */
/* samp-re: reversed */

void DXUTGetD3DObject(void)

{
  DXUTGetState();
  DXUTState::GetD3D();
  return;
}

/* ---- 1007d1e0 FUN_1007d1e0  size=12  callers=3  [library] ----
 */
void FUN_1007d1e0(void)

{
  DXUTGetState();
  DXUTState::GetBackBufferSurfaceDesc();
  return;
}

/* ---- 1007d210 FUN_1007d210  size=12  callers=2  [library] ----
 */
void FUN_1007d210(void)

{
  DXUTGetState();
  FUN_100783d0();
  return;
}

/* ---- 1007d220 FUN_1007d220  size=12  callers=3  [library] ----
 */
void FUN_1007d220(void)

{
  DXUTGetState();
  DXUTState::GetHWNDDeviceFullScreen();
  return;
}

/* ---- 1007d230 FUN_1007d230  size=12  callers=2  [library] ----
 */
void FUN_1007d230(void)

{
  DXUTGetState();
  DXUTState::GetHWNDDeviceWindowed();
  return;
}

/* ---- 1007d240 FUN_1007d240  size=56  callers=0  [library] ----
 */
undefined4 * FUN_1007d240(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  DXUTGetState();
  uVar1 = FUN_10078750();
  DXUTGetState();
  uVar2 = FUN_100787d0();
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = uVar1;
  param_1[3] = uVar2;
  return param_1;
}

/* ---- 1007d280 FUN_1007d280  size=56  callers=1  [library] ----
 */
undefined4 * FUN_1007d280(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  DXUTGetState();
  uVar1 = FUN_10078650();
  DXUTGetState();
  uVar2 = FUN_100786d0();
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = uVar1;
  param_1[3] = uVar2;
  return param_1;
}

/* ---- 1007d2c0 DXUTGetTime  size=12  callers=6  [reversed] ----
 */
/* samp-re: reversed */

void DXUTGetTime(void)

{
  DXUTGetState();
  DXUTState::GetTime();
  return;
}

/* ---- 1007d2d0 FUN_1007d2d0  size=12  callers=2  [library] ----
 */
void FUN_1007d2d0(void)

{
  DXUTGetState();
  FUN_10078ba0();
  return;
}

/* ---- 1007d2e0 FUN_1007d2e0  size=12  callers=0  [library] ----
 */
void FUN_1007d2e0(void)

{
  DXUTGetState();
  FUN_10078db0();
  return;
}

/* ---- 1007d310 FUN_1007d310  size=22  callers=2  [library] ----
 */
bool FUN_1007d310(void)

{
  int iVar1;
  
  DXUTGetState();
  iVar1 = FUN_10079c30();
  return 0 < iVar1;
}

/* ---- 1007d330 FUN_1007d330  size=22  callers=1  [library] ----
 */
bool FUN_1007d330(void)

{
  int iVar1;
  
  DXUTGetState();
  iVar1 = FUN_10079cb0();
  return 0 < iVar1;
}

/* ---- 1007d370 DXUTGetKeyboardFlag  size=12  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void DXUTGetKeyboardFlag(void)

{
  DXUTGetState();
  DXUTState::GetKeyboardFlag();
  return;
}

/* ---- 1007d3f0 FUN_1007d3f0  size=83  callers=1  [library] ----
 */
void FUN_1007d3f0(uint param_1,float param_2)

{
  char cVar1;
  byte bVar2;
  float10 fVar3;
  
  DXUTGetState();
  cVar1 = FUN_1007a530();
  if (cVar1 != '\0') {
    DXUTGetState();
    bVar2 = FUN_1007a530();
    param_1 = (uint)bVar2;
    DXUTGetState();
    fVar3 = (float10)FUN_1007a5b0();
    param_2 = (float)fVar3;
  }
  DXUTGetState(param_1);
  FUN_100792f0(param_1);
  DXUTGetState(param_2);
  FUN_10079370(param_2);
  return;
}

/* ---- 1007d450 FUN_1007d450  size=74  callers=0  [library] ----
 */
void FUN_1007d450(undefined4 *param_1)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 local_38 [14];
  
  DXUTGetState();
  iVar1 = DXUTState::GetCurrentDeviceSettings();
  iVar2 = 0xe;
  if (iVar1 != 0) {
    puVar3 = (undefined4 *)(iVar1 + 0x10);
    for (; iVar2 != 0; iVar2 = iVar2 + -1) {
      *param_1 = *puVar3;
      puVar3 = puVar3 + 1;
      param_1 = param_1 + 1;
    }
    return;
  }
  puVar3 = local_38;
  for (; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  puVar3 = local_38;
  for (iVar1 = 0xe; iVar1 != 0; iVar1 = iVar1 + -1) {
    *param_1 = *puVar3;
    puVar3 = puVar3 + 1;
    param_1 = param_1 + 1;
  }
  return;
}

/* ---- 1007d4a0 FUN_1007d4a0  size=73  callers=7  [library] ----
 */
void FUN_1007d4a0(undefined4 *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 local_48 [18];
  
  DXUTGetState();
  puVar1 = (undefined4 *)DXUTState::GetCurrentDeviceSettings();
  iVar2 = 0x12;
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = local_48;
    for (; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar1 = 0;
      puVar1 = puVar1 + 1;
    }
    puVar1 = local_48;
    for (iVar2 = 0x12; iVar2 != 0; iVar2 = iVar2 + -1) {
      *param_1 = *puVar1;
      puVar1 = puVar1 + 1;
      param_1 = param_1 + 1;
    }
    return;
  }
  for (; iVar2 != 0; iVar2 = iVar2 + -1) {
    *param_1 = *puVar1;
    puVar1 = puVar1 + 1;
    param_1 = param_1 + 1;
  }
  return;
}

/* ---- 1007d520 FUN_1007d520  size=105  callers=2  [library] ----
 */
void FUN_1007d520(void)

{
  char cVar1;
  HWND pHVar2;
  undefined4 uVar3;
  int *piVar4;
  LPRECT lpRect;
  int nIndex;
  
  cVar1 = DXUTIsWindowed();
  if (cVar1 == '\0') {
    nIndex = -0xc;
    pHVar2 = (HWND)FUN_1007d220();
    GetClassLongA(pHVar2,nIndex);
    DXUTGetState();
    uVar3 = DXUTState::GetD3DDevice();
    FUN_1007b370(uVar3);
    piVar4 = (int *)DXUTGetD3DDevice();
    lpRect = (LPRECT)&stack0xffffffe8;
    (**(code **)(*piVar4 + 0x30))();
    pHVar2 = (HWND)FUN_1007d220();
    GetWindowRect(pHVar2,lpRect);
    ClipCursor((RECT *)&stack0xffffffe8);
    return;
  }
  ClipCursor((RECT *)0x0);
  return;
}

/* ---- 1007d590 FUN_1007d590  size=2260  callers=1  [library] ----
 * strings: 'adapter'; 'windowed'; 'fullscreen'; 'forcehal'; 'forceref'; 'forcepurehwvp'; 'forcehwvp'; 'forceswvp'
 */
void FUN_1007d590(void)

{
  char *_Str1;
  float fVar1;
  char cVar2;
  char *pcVar3;
  long lVar4;
  char *pcVar5;
  int iVar6;
  int iVar7;
  double dVar8;
  undefined4 uVar9;
  float fVar10;
  char *local_108;
  float local_104;
  char local_100 [256];
  
  local_108 = GetCommandLineA();
  cVar2 = *local_108;
  if (cVar2 == '\"') {
    cVar2 = local_108[1];
    while (local_108 = local_108 + 1, cVar2 != '\0') {
      if (cVar2 == '\"') {
        local_108 = local_108 + 1;
        goto LAB_1007d5f3;
      }
      cVar2 = local_108[1];
    }
    if (*local_108 == '\"') {
      local_108 = local_108 + 1;
    }
  }
  else {
    while (' ' < cVar2) {
      pcVar3 = local_108 + 1;
      local_108 = local_108 + 1;
      cVar2 = *pcVar3;
    }
  }
LAB_1007d5f3:
  do {
    cVar2 = *local_108;
    while( true ) {
      if (cVar2 == '\0') {
        return;
      }
      if (' ' < cVar2) break;
      cVar2 = local_108[1];
      local_108 = local_108 + 1;
    }
    cVar2 = *local_108;
    if (cVar2 == '\0') {
      return;
    }
    if ((cVar2 == '/') || (cVar2 == '-')) {
      local_108 = local_108 + 1;
    }
    _Str1 = local_108;
    pcVar3 = local_100;
    iVar7 = 0x100;
    iVar6 = (int)"adapter" - (int)pcVar3;
    do {
      if (pcVar3[iVar6] == '\0') {
        if (iVar7 != 0) goto LAB_1007d654;
        break;
      }
      *pcVar3 = pcVar3[iVar6];
      pcVar3 = pcVar3 + 1;
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
    pcVar3 = pcVar3 + -1;
LAB_1007d654:
    *pcVar3 = '\0';
    pcVar3 = local_100;
    do {
      cVar2 = *pcVar3;
      pcVar3 = pcVar3 + 1;
    } while (cVar2 != '\0');
    iVar6 = __strnicmp(local_108,local_100,(int)pcVar3 - (int)(local_100 + 1));
    pcVar5 = local_100;
    if (iVar6 == 0) {
      cVar2 = FUN_1007bb90(&local_108,pcVar5,(int)pcVar3 - (int)(local_100 + 1));
      if (cVar2 != '\0') {
        lVar4 = _atol(local_100);
        DXUTGetState(lVar4);
        FUN_10079ef0(lVar4);
      }
      goto LAB_1007d5f3;
    }
    iVar6 = 0x100;
    do {
      if (pcVar5[(int)"windowed" - (int)local_100] == '\0') {
        if (iVar6 != 0) goto LAB_1007d6dc;
        break;
      }
      *pcVar5 = pcVar5[(int)"windowed" - (int)local_100];
      pcVar5 = pcVar5 + 1;
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
    pcVar5 = pcVar5 + -1;
LAB_1007d6dc:
    *pcVar5 = '\0';
    pcVar3 = local_100;
    do {
      cVar2 = *pcVar3;
      pcVar3 = pcVar3 + 1;
    } while (cVar2 != '\0');
    iVar6 = __strnicmp(_Str1,local_100,(int)pcVar3 - (int)(local_100 + 1));
    if (iVar6 == 0) {
      uVar9 = 1;
      DXUTGetState(1);
      FUN_10079f70(uVar9);
      local_108 = _Str1 + ((int)pcVar3 - (int)(local_100 + 1));
    }
    else {
      pcVar3 = local_100;
      iVar7 = 0x100;
      iVar6 = (int)"fullscreen" - (int)pcVar3;
      do {
        if (pcVar3[iVar6] == '\0') {
          if (iVar7 != 0) goto LAB_1007d744;
          break;
        }
        *pcVar3 = pcVar3[iVar6];
        pcVar3 = pcVar3 + 1;
        iVar7 = iVar7 + -1;
      } while (iVar7 != 0);
      pcVar3 = pcVar3 + -1;
LAB_1007d744:
      *pcVar3 = '\0';
      pcVar3 = local_100;
      do {
        cVar2 = *pcVar3;
        pcVar3 = pcVar3 + 1;
      } while (cVar2 != '\0');
      iVar6 = __strnicmp(_Str1,local_100,(int)pcVar3 - (int)(local_100 + 1));
      if (iVar6 == 0) {
        uVar9 = 1;
        DXUTGetState(1);
        FUN_10079ff0(uVar9);
        local_108 = _Str1 + ((int)pcVar3 - (int)(local_100 + 1));
      }
      else {
        pcVar3 = local_100;
        iVar7 = 0x100;
        iVar6 = (int)"forcehal" - (int)pcVar3;
        do {
          if (pcVar3[iVar6] == '\0') {
            if (iVar7 != 0) goto LAB_1007d7b4;
            break;
          }
          *pcVar3 = pcVar3[iVar6];
          pcVar3 = pcVar3 + 1;
          iVar7 = iVar7 + -1;
        } while (iVar7 != 0);
        pcVar3 = pcVar3 + -1;
LAB_1007d7b4:
        *pcVar3 = '\0';
        pcVar3 = local_100;
        do {
          cVar2 = *pcVar3;
          pcVar3 = pcVar3 + 1;
        } while (cVar2 != '\0');
        iVar6 = __strnicmp(_Str1,local_100,(int)pcVar3 - (int)(local_100 + 1));
        if (iVar6 == 0) {
          uVar9 = 1;
          DXUTGetState(1);
          FUN_1007a270(uVar9);
          local_108 = _Str1 + ((int)pcVar3 - (int)(local_100 + 1));
        }
        else {
          pcVar3 = local_100;
          iVar7 = 0x100;
          iVar6 = (int)"forceref" - (int)pcVar3;
          do {
            if (pcVar3[iVar6] == '\0') {
              if (iVar7 != 0) goto LAB_1007d824;
              break;
            }
            *pcVar3 = pcVar3[iVar6];
            pcVar3 = pcVar3 + 1;
            iVar7 = iVar7 + -1;
          } while (iVar7 != 0);
          pcVar3 = pcVar3 + -1;
LAB_1007d824:
          *pcVar3 = '\0';
          pcVar3 = local_100;
          do {
            cVar2 = *pcVar3;
            pcVar3 = pcVar3 + 1;
          } while (cVar2 != '\0');
          iVar6 = __strnicmp(_Str1,local_100,(int)pcVar3 - (int)(local_100 + 1));
          if (iVar6 == 0) {
            uVar9 = 1;
            DXUTGetState(1);
            FUN_1007a2f0(uVar9);
            local_108 = _Str1 + ((int)pcVar3 - (int)(local_100 + 1));
          }
          else {
            pcVar3 = local_100;
            iVar7 = 0x100;
            iVar6 = (int)"forcepurehwvp" - (int)pcVar3;
            do {
              if (pcVar3[iVar6] == '\0') {
                if (iVar7 != 0) goto LAB_1007d894;
                break;
              }
              *pcVar3 = pcVar3[iVar6];
              pcVar3 = pcVar3 + 1;
              iVar7 = iVar7 + -1;
            } while (iVar7 != 0);
            pcVar3 = pcVar3 + -1;
LAB_1007d894:
            *pcVar3 = '\0';
            pcVar3 = local_100;
            do {
              cVar2 = *pcVar3;
              pcVar3 = pcVar3 + 1;
            } while (cVar2 != '\0');
            iVar6 = __strnicmp(_Str1,local_100,(int)pcVar3 - (int)(local_100 + 1));
            if (iVar6 == 0) {
              uVar9 = 1;
              DXUTGetState(1);
              FUN_1007a370(uVar9);
              local_108 = _Str1 + ((int)pcVar3 - (int)(local_100 + 1));
            }
            else {
              pcVar3 = local_100;
              iVar7 = 0x100;
              iVar6 = (int)"forcehwvp" - (int)pcVar3;
              do {
                if (pcVar3[iVar6] == '\0') {
                  if (iVar7 != 0) goto LAB_1007d904;
                  break;
                }
                *pcVar3 = pcVar3[iVar6];
                pcVar3 = pcVar3 + 1;
                iVar7 = iVar7 + -1;
              } while (iVar7 != 0);
              pcVar3 = pcVar3 + -1;
LAB_1007d904:
              *pcVar3 = '\0';
              pcVar3 = local_100;
              do {
                cVar2 = *pcVar3;
                pcVar3 = pcVar3 + 1;
              } while (cVar2 != '\0');
              iVar6 = __strnicmp(_Str1,local_100,(int)pcVar3 - (int)(local_100 + 1));
              if (iVar6 == 0) {
                uVar9 = 1;
                DXUTGetState(1);
                FUN_1007a3f0(uVar9);
                local_108 = _Str1 + ((int)pcVar3 - (int)(local_100 + 1));
              }
              else {
                pcVar3 = local_100;
                iVar7 = 0x100;
                iVar6 = (int)"forceswvp" - (int)pcVar3;
                do {
                  if (pcVar3[iVar6] == '\0') {
                    if (iVar7 != 0) goto LAB_1007d974;
                    break;
                  }
                  *pcVar3 = pcVar3[iVar6];
                  pcVar3 = pcVar3 + 1;
                  iVar7 = iVar7 + -1;
                } while (iVar7 != 0);
                pcVar3 = pcVar3 + -1;
LAB_1007d974:
                *pcVar3 = '\0';
                pcVar3 = local_100;
                do {
                  cVar2 = *pcVar3;
                  pcVar3 = pcVar3 + 1;
                } while (cVar2 != '\0');
                iVar6 = __strnicmp(_Str1,local_100,(int)pcVar3 - (int)(local_100 + 1));
                if (iVar6 == 0) {
                  uVar9 = 1;
                  DXUTGetState(1);
                  FUN_1007a470(uVar9);
                  local_108 = _Str1 + ((int)pcVar3 - (int)(local_100 + 1));
                }
                else {
                  pcVar3 = local_100;
                  iVar7 = 0x100;
                  iVar6 = (int)"width" - (int)pcVar3;
                  do {
                    if (pcVar3[iVar6] == '\0') {
                      if (iVar7 != 0) goto LAB_1007d9e4;
                      break;
                    }
                    *pcVar3 = pcVar3[iVar6];
                    pcVar3 = pcVar3 + 1;
                    iVar7 = iVar7 + -1;
                  } while (iVar7 != 0);
                  pcVar3 = pcVar3 + -1;
LAB_1007d9e4:
                  *pcVar3 = '\0';
                  pcVar3 = local_100;
                  do {
                    cVar2 = *pcVar3;
                    pcVar3 = pcVar3 + 1;
                  } while (cVar2 != '\0');
                  iVar6 = __strnicmp(_Str1,local_100,(int)pcVar3 - (int)(local_100 + 1));
                  pcVar5 = local_100;
                  if (iVar6 == 0) {
                    cVar2 = FUN_1007bb90(&local_108,pcVar5,(int)pcVar3 - (int)(local_100 + 1));
                    if (cVar2 != '\0') {
                      lVar4 = _atol(local_100);
                      DXUTGetState(lVar4);
                      FUN_1007a170(lVar4);
                    }
                  }
                  else {
                    iVar6 = 0x100;
                    do {
                      if (pcVar5[(int)"height" - (int)local_100] == '\0') {
                        if (iVar6 != 0) goto LAB_1007da6c;
                        break;
                      }
                      *pcVar5 = pcVar5[(int)"height" - (int)local_100];
                      pcVar5 = pcVar5 + 1;
                      iVar6 = iVar6 + -1;
                    } while (iVar6 != 0);
                    pcVar5 = pcVar5 + -1;
LAB_1007da6c:
                    *pcVar5 = '\0';
                    pcVar3 = local_100;
                    do {
                      cVar2 = *pcVar3;
                      pcVar3 = pcVar3 + 1;
                    } while (cVar2 != '\0');
                    iVar6 = __strnicmp(_Str1,local_100,(int)pcVar3 - (int)(local_100 + 1));
                    pcVar5 = local_100;
                    if (iVar6 == 0) {
                      cVar2 = FUN_1007bb90(&local_108,pcVar5,(int)pcVar3 - (int)(local_100 + 1));
                      if (cVar2 != '\0') {
                        lVar4 = _atol(local_100);
                        DXUTGetState(lVar4);
                        FUN_1007a1f0(lVar4);
                      }
                    }
                    else {
                      iVar6 = 0x100;
                      do {
                        if (pcVar5[(int)"startx" - (int)local_100] == '\0') {
                          if (iVar6 != 0) goto LAB_1007daf4;
                          break;
                        }
                        *pcVar5 = pcVar5[(int)"startx" - (int)local_100];
                        pcVar5 = pcVar5 + 1;
                        iVar6 = iVar6 + -1;
                      } while (iVar6 != 0);
                      pcVar5 = pcVar5 + -1;
LAB_1007daf4:
                      *pcVar5 = '\0';
                      pcVar3 = local_100;
                      do {
                        cVar2 = *pcVar3;
                        pcVar3 = pcVar3 + 1;
                      } while (cVar2 != '\0');
                      iVar6 = __strnicmp(_Str1,local_100,(int)pcVar3 - (int)(local_100 + 1));
                      pcVar5 = local_100;
                      if (iVar6 == 0) {
                        cVar2 = FUN_1007bb90(&local_108,pcVar5,(int)pcVar3 - (int)(local_100 + 1));
                        if (cVar2 != '\0') {
                          lVar4 = _atol(local_100);
                          DXUTGetState(lVar4);
                          FUN_1007a070(lVar4);
                        }
                      }
                      else {
                        iVar6 = 0x100;
                        do {
                          if (pcVar5[(int)"starty" - (int)local_100] == '\0') {
                            if (iVar6 != 0) goto LAB_1007db7c;
                            break;
                          }
                          *pcVar5 = pcVar5[(int)"starty" - (int)local_100];
                          pcVar5 = pcVar5 + 1;
                          iVar6 = iVar6 + -1;
                        } while (iVar6 != 0);
                        pcVar5 = pcVar5 + -1;
LAB_1007db7c:
                        *pcVar5 = '\0';
                        pcVar3 = local_100;
                        do {
                          cVar2 = *pcVar3;
                          pcVar3 = pcVar3 + 1;
                        } while (cVar2 != '\0');
                        iVar6 = __strnicmp(_Str1,local_100,(int)pcVar3 - (int)(local_100 + 1));
                        pcVar5 = local_100;
                        if (iVar6 == 0) {
                          cVar2 = FUN_1007bb90(&local_108,pcVar5,(int)pcVar3 - (int)(local_100 + 1))
                          ;
                          if (cVar2 != '\0') {
                            lVar4 = _atol(local_100);
                            DXUTGetState(lVar4);
                            FUN_1007a0f0(lVar4);
                          }
                        }
                        else {
                          iVar6 = 0x100;
                          do {
                            if (pcVar5[(int)"constantframetime" - (int)local_100] == '\0') {
                              if (iVar6 != 0) goto LAB_1007dc04;
                              break;
                            }
                            *pcVar5 = pcVar5[(int)"constantframetime" - (int)local_100];
                            pcVar5 = pcVar5 + 1;
                            iVar6 = iVar6 + -1;
                          } while (iVar6 != 0);
                          pcVar5 = pcVar5 + -1;
LAB_1007dc04:
                          *pcVar5 = '\0';
                          pcVar3 = local_100;
                          do {
                            cVar2 = *pcVar3;
                            pcVar3 = pcVar3 + 1;
                          } while (cVar2 != '\0');
                          iVar6 = __strnicmp(_Str1,local_100,(int)pcVar3 - (int)(local_100 + 1));
                          pcVar5 = local_100;
                          if (iVar6 == 0) {
                            cVar2 = FUN_1007bb90(&local_108,pcVar5,
                                                 (int)pcVar3 - (int)(local_100 + 1));
                            if (cVar2 == '\0') {
                              local_104 = 0.0333;
                            }
                            else {
                              dVar8 = _strtod(local_100,(char **)0x0);
                              local_104 = (float)dVar8;
                            }
                            uVar9 = 1;
                            DXUTGetState(1);
                            FUN_1007a4f0(uVar9);
                            fVar1 = local_104;
                            fVar10 = local_104;
                            DXUTGetState(local_104);
                            FUN_1007a570(fVar10);
                            FUN_1007d3f0(1,fVar1);
                          }
                          else {
                            iVar6 = 0x100;
                            do {
                              if (pcVar5[(int)"quitafterframe" - (int)local_100] == '\0') {
                                if (iVar6 != 0) goto LAB_1007dcb5;
                                break;
                              }
                              *pcVar5 = pcVar5[(int)"quitafterframe" - (int)local_100];
                              pcVar5 = pcVar5 + 1;
                              iVar6 = iVar6 + -1;
                            } while (iVar6 != 0);
                            pcVar5 = pcVar5 + -1;
LAB_1007dcb5:
                            *pcVar5 = '\0';
                            pcVar3 = local_100;
                            do {
                              cVar2 = *pcVar3;
                              pcVar3 = pcVar3 + 1;
                            } while (cVar2 != '\0');
                            iVar6 = __strnicmp(_Str1,local_100,(int)pcVar3 - (int)(local_100 + 1));
                            pcVar5 = local_100;
                            if (iVar6 == 0) {
                              cVar2 = FUN_1007bb90(&local_108,pcVar5,
                                                   (int)pcVar3 - (int)(local_100 + 1));
                              if (cVar2 != '\0') {
                                lVar4 = _atol(local_100);
                                DXUTGetState(lVar4);
                                FUN_1007a5f0(lVar4);
                              }
                            }
                            else {
                              iVar6 = 0x100;
                              do {
                                if (pcVar5[(int)"noerrormsgboxes" - (int)local_100] == '\0') {
                                  if (iVar6 != 0) goto LAB_1007dd3c;
                                  break;
                                }
                                *pcVar5 = pcVar5[(int)"noerrormsgboxes" - (int)local_100];
                                pcVar5 = pcVar5 + 1;
                                iVar6 = iVar6 + -1;
                              } while (iVar6 != 0);
                              pcVar5 = pcVar5 + -1;
LAB_1007dd3c:
                              *pcVar5 = '\0';
                              pcVar3 = local_100;
                              do {
                                cVar2 = *pcVar3;
                                pcVar3 = pcVar3 + 1;
                              } while (cVar2 != '\0');
                              iVar6 = __strnicmp(_Str1,local_100,(int)pcVar3 - (int)(local_100 + 1))
                              ;
                              if (iVar6 == 0) {
                                DXUTGetState(0);
                                FUN_10079170(iVar6);
                                local_108 = _Str1 + ((int)pcVar3 - (int)(local_100 + 1));
                              }
                              else {
                                pcVar3 = local_100;
                                iVar7 = 0x100;
                                iVar6 = (int)"automation" - (int)pcVar3;
                                do {
                                  if (pcVar3[iVar6] == '\0') {
                                    if (iVar7 != 0) goto LAB_1007dda4;
                                    break;
                                  }
                                  *pcVar3 = pcVar3[iVar6];
                                  pcVar3 = pcVar3 + 1;
                                  iVar7 = iVar7 + -1;
                                } while (iVar7 != 0);
                                pcVar3 = pcVar3 + -1;
LAB_1007dda4:
                                *pcVar3 = '\0';
                                pcVar3 = local_100;
                                do {
                                  cVar2 = *pcVar3;
                                  pcVar3 = pcVar3 + 1;
                                } while (cVar2 != '\0');
                                iVar6 = __strnicmp(_Str1,local_100,
                                                   (int)pcVar3 - (int)(local_100 + 1));
                                if (iVar6 == 0) {
                                  uVar9 = 1;
                                  DXUTGetState(1);
                                  FUN_10079df0(uVar9);
                                  local_108 = _Str1 + ((int)pcVar3 - (int)(local_100 + 1));
                                }
                                else {
                                  pcVar3 = local_100;
                                  iVar7 = 0x100;
                                  iVar6 = (int)_Str1 - (int)pcVar3;
                                  do {
                                    if (pcVar3[iVar6] == '\0') {
                                      if (iVar7 != 0) goto LAB_1007de0a;
                                      break;
                                    }
                                    *pcVar3 = pcVar3[iVar6];
                                    pcVar3 = pcVar3 + 1;
                                    iVar7 = iVar7 + -1;
                                  } while (iVar7 != 0);
                                  pcVar3 = pcVar3 + -1;
LAB_1007de0a:
                                  *pcVar3 = '\0';
                                  cVar2 = local_100[0];
                                  for (pcVar3 = local_100; (cVar2 != '\0' && (' ' < *pcVar3));
                                      pcVar3 = pcVar3 + 1) {
                                    cVar2 = pcVar3[1];
                                  }
                                  *pcVar3 = '\0';
                                  FUN_10094f50("Unrecognized flag: %s",local_100);
                                  pcVar3 = local_100;
                                  do {
                                    cVar2 = *pcVar3;
                                    pcVar3 = pcVar3 + 1;
                                  } while (cVar2 != '\0');
                                  local_108 = _Str1 + ((int)pcVar3 - (int)(local_100 + 1));
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  } while( true );
}

/* ---- 1007de70 FUN_1007de70  size=96  callers=8  [library] ----
 */
int FUN_1007de70(char param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  
  DXUTGetState();
  iVar1 = FUN_10078250();
  if (iVar1 == 0) {
    iVar1 = FUN_10083c10();
    iVar5 = iVar1;
    DXUTGetState(iVar1);
    DXUTState::SetDeviceList(iVar5);
  }
  else if (param_1 == '\0') {
    return iVar1;
  }
  uVar2 = DXUTGetD3DObject();
  DXUTGetState();
  uVar3 = FUN_1007abf0();
  DXUTGetState(uVar3);
  uVar4 = FUN_1007a6b0();
  FUN_10083820(uVar2,uVar4,uVar3);
  return iVar1;
}

/* ---- 1007ded0 FUN_1007ded0  size=482  callers=1  [library] ----
 */
void FUN_1007ded0(undefined4 *param_1,undefined4 *param_2,int *param_3)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 local_10;
  undefined4 uStack_c;
  undefined4 uStack_4;
  
  piVar1 = (int *)DXUTGetD3DObject();
  puVar4 = param_1;
  for (iVar3 = 0x12; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar4 = 0;
    puVar4 = puVar4 + 1;
  }
  if (*param_3 == 0) {
    *param_1 = 0;
  }
  else {
    *param_1 = *param_2;
  }
  if (param_3[1] == 0) {
    param_1[1] = 1;
  }
  else {
    param_1[1] = param_2[1];
  }
  if (param_3[2] == 0) {
    param_1[0xc] = 1;
  }
  else {
    param_1[0xc] = param_2[0xc];
  }
  if (param_3[3] == 0) {
    (**(code **)(*piVar1 + 0x20))(piVar1,*param_1,&local_10);
    if (param_1[0xc] == 0) {
      uVar2 = FUN_10081fa0(uStack_4);
      if (uVar2 < 8) {
        param_1[2] = 0x16;
        goto LAB_1007df79;
      }
    }
    param_1[2] = uStack_4;
  }
  else {
    param_1[2] = param_2[2];
  }
LAB_1007df79:
  if (param_3[4] == 0) {
    param_1[3] = 0x40;
  }
  else {
    param_1[3] = param_2[3];
  }
  if (param_3[5] == 0) {
    if (param_1[0xc] == 0) {
      (**(code **)(*piVar1 + 0x20))(piVar1,*param_1,&local_10);
      param_1[4] = local_10;
      param_1[5] = uStack_c;
    }
    else {
      param_1[4] = 0x280;
      param_1[5] = 0x1e0;
    }
  }
  else {
    param_1[4] = param_2[4];
    param_1[5] = param_2[5];
  }
  if (param_3[6] == 0) {
    param_1[6] = param_1[2];
  }
  else {
    param_1[6] = param_2[6];
  }
  if (param_3[7] == 0) {
    param_1[7] = 2;
  }
  else {
    param_1[7] = param_2[7];
  }
  if (param_3[8] == 0) {
    param_1[8] = 0;
    param_1[9] = 0;
  }
  else {
    param_1[8] = param_2[8];
    param_1[9] = param_2[9];
  }
  if (param_3[9] == 0) {
    param_1[10] = 1;
  }
  else {
    param_1[10] = param_2[10];
  }
  if ((param_3[10] == 0) && (param_3[0xb] == 0)) {
    uVar2 = FUN_10081fa0(param_1[6]);
    param_1[0xe] = (-(uint)(uVar2 < 8) & 9) + 0x47;
  }
  else {
    param_1[0xe] = param_2[0xe];
  }
  if (param_3[0xc] == 0) {
    param_1[0xf] = 2;
  }
  else {
    param_1[0xf] = param_2[0xf];
  }
  if (param_3[0xd] == 0) {
    param_1[0x10] = 0;
  }
  else {
    param_1[0x10] = param_2[0x10];
  }
  if (param_3[0xe] == 0) {
    param_1[0x11] = -(uint)(param_1[0xc] != 0) & 0x80000000;
    return;
  }
  param_1[0x11] = param_2[0x11];
  return;
}

/* ---- 1007e0c0 FUN_1007e0c0  size=1545  callers=1  [library] ----
 */
void FUN_1007e0c0(int param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  undefined4 *puVar12;
  int unaff_retaddr;
  uint uVar13;
  int iVar14;
  uint uVar15;
  uint uStack_68;
  int iStack_64;
  int iStack_60;
  int iStack_5c;
  int iStack_58;
  undefined4 uStack_50;
  int iStack_38;
  int iStack_34;
  int iStack_30;
  undefined4 uStack_28;
  undefined4 uStack_24;
  int iStack_20;
  undefined4 local_1c;
  void *pvStack_18;
  undefined4 uStack_10;
  void *pvStack_c;
  undefined4 *puStack_8;
  uint uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = (undefined4 *)&LAB_100e4378;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  piVar3 = (int *)DXUTGetD3DObject();
  (**(code **)(*piVar3 + 0x20))(piVar3,*param_2,&local_1c);
  if (*(int *)(param_1 + 0x10) == 1) {
    uStack_4 = *(uint *)(unaff_retaddr + 0xc);
  }
  else if (*(int *)(param_1 + 0x10) == 0) {
    uStack_4 = (-(uint)((*(uint *)(param_2[0x15] + 0x24) & 0x10000) != 0) & 0x20) + 0x20;
  }
  else {
    uVar15 = *(uint *)(param_2[0x15] + 0x24) & 0x10000;
    uStack_4 = *(uint *)(unaff_retaddr + 0xc);
    if ((uVar15 == 0) && ((uStack_4 & 0xc0) != 0)) {
      uStack_4 = uStack_4 & 0xffffff3f | 0x20;
    }
    if ((uStack_4 & 0xe0) == 0) {
      if (uVar15 == 0) {
        uStack_4 = uStack_4 | 0x20;
      }
      else {
        uStack_4 = uStack_4 | 0x40;
      }
    }
  }
  if (*(int *)(param_1 + 0x14) == 1) {
    iStack_38 = *(int *)(unaff_retaddr + 0x10);
    iStack_34 = *(int *)(unaff_retaddr + 0x14);
  }
  else {
    if ((*(int *)(param_1 + 0x14) == 2) && (unaff_retaddr != 0)) {
      uStack_28 = *(undefined4 *)(unaff_retaddr + 0x10);
      uStack_24 = *(undefined4 *)(unaff_retaddr + 0x14);
    }
    else if (param_2[4] != 0) {
      uStack_28 = 0x280;
      uStack_24 = 0x1e0;
    }
    FUN_1007bc10(param_2,uStack_28,uStack_24,iStack_20,local_1c,&iStack_38);
  }
  iVar14 = *(int *)(param_1 + 0x1c);
  if (iVar14 == 1) {
    uStack_68 = *(uint *)(unaff_retaddr + 0x1c);
  }
  else if (iVar14 == 0) {
    uStack_68 = 2;
  }
  else {
    uStack_68 = *(uint *)(unaff_retaddr + 0x1c);
    if (uStack_68 < 4) {
      if (uStack_68 == 0) {
        uStack_68 = 1;
      }
    }
    else {
      uStack_68 = 3;
    }
  }
  if ((unaff_retaddr == 0) || (*(int *)(unaff_retaddr + 0x28) == 1)) {
    if (iVar14 == 1) {
      iVar14 = *(int *)(unaff_retaddr + 0x20);
      uVar15 = *(uint *)(unaff_retaddr + 0x24);
    }
    else {
      if ((iVar14 == 0) || (iVar14 != 2)) goto LAB_1007e2f4;
      iVar14 = 0;
      uVar15 = 0;
      iStack_60 = 0;
      if (0 < (int)param_2[9]) {
        piVar3 = (int *)param_2[0xb];
        iVar9 = param_2[8] - (int)piVar3;
        do {
          iVar10 = *(int *)(iVar9 + (int)piVar3);
          uVar13 = iVar10 - *(int *)(unaff_retaddr + 0x20);
          uVar7 = (int)uVar13 >> 0x1f;
          uVar11 = iVar14 - *(int *)(unaff_retaddr + 0x20);
          uVar8 = (int)uVar11 >> 0x1f;
          if ((int)((uVar13 ^ uVar7) - uVar7) < (int)((uVar11 ^ uVar8) - uVar8)) {
            iVar14 = iVar10;
            uVar15 = *piVar3 - 1U;
            if (*(uint *)(unaff_retaddr + 0x24) <= *piVar3 - 1U) {
              uVar15 = *(uint *)(unaff_retaddr + 0x24);
            }
          }
          iStack_60 = iStack_60 + 1;
          piVar3 = piVar3 + 1;
        } while (iStack_60 < (int)param_2[9]);
      }
    }
  }
  else {
LAB_1007e2f4:
    iVar14 = 0;
    uVar15 = 0;
  }
  iVar9 = 1;
  if (*(int *)(param_1 + 0x24) == 1) {
    iVar9 = *(int *)(unaff_retaddr + 0x28);
LAB_1007e321:
    iStack_64 = iVar9;
  }
  else if ((*(int *)(param_1 + 0x24) == 0) ||
          (((iStack_64 = *(int *)(unaff_retaddr + 0x28), iStack_64 != 1 && (iStack_64 != 2)) &&
           (iStack_64 != 3)))) goto LAB_1007e321;
  uStack_10 = 0;
  IntArray::SetSize(param_2[6]);
  FUN_10081fa0(param_2[3]);
  if (unaff_retaddr != 0) {
    FUN_100820a0(*(undefined4 *)(unaff_retaddr + 0x38));
  }
  iVar9 = 0;
  if (0 < (int)param_2[6]) {
    do {
      FUN_100820a0(*(undefined4 *)(param_2[5] + iVar9 * 4));
      IntArray::Add(&stack0xffffff8c);
      iVar9 = iVar9 + 1;
    } while (iVar9 < (int)param_2[6]);
  }
  if (unaff_retaddr != 0) {
    FUN_10082100(*(undefined4 *)(unaff_retaddr + 0x38));
  }
  iVar9 = 0;
  if (0 < (int)param_2[6]) {
    do {
      FUN_10082100(*(undefined4 *)(param_2[5] + iVar9 * 4));
      IntArray::SetAt(iVar9,&stack0xffffff8c);
      iVar9 = iVar9 + 1;
    } while (iVar9 < (int)param_2[6]);
  }
  iVar10 = -1;
  iVar4 = 0;
  iVar9 = 100000;
  if ((int)param_2[6] < 1) {
LAB_1007e498:
    iVar9 = 0;
    uStack_50 = 0;
  }
  else {
    do {
      if (*(int *)(iVar4 * 4) < iVar9) {
        iVar9 = *(int *)(iVar4 * 4);
        iVar10 = iVar4;
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < (int)param_2[6]);
    if (iVar10 < 0) goto LAB_1007e498;
    uStack_50 = *(undefined4 *)(param_2[5] + iVar10 * 4);
    iVar9 = 1;
  }
  if (*(int *)(param_1 + 0x30) == 1) {
    uVar13 = *(uint *)(unaff_retaddr + 0x3c);
  }
  else if (*(int *)(param_1 + 0x30) == 0) {
    uVar13 = 0;
    if (iVar9 != 0) {
      uVar13 = 2;
    }
  }
  else {
    uVar13 = *(uint *)(unaff_retaddr + 0x3c);
    if (iVar9 != 0) {
      uVar13 = uVar13 | 2;
    }
  }
  iVar10 = param_2[4];
  if (iVar10 == 0) {
    if (*(int *)(param_1 + 0x34) == 1) {
      iStack_30 = *(int *)(unaff_retaddr + 0x40);
    }
    else {
      if (*(int *)(param_1 + 0x34) == 2) {
        iStack_20 = *(int *)(unaff_retaddr + 0x40);
      }
      iStack_30 = 0;
      if (iStack_20 != 0) {
        iVar4 = *(int *)(param_2[0x14] + 0x554);
        iStack_5c = 100000;
        iStack_58 = 0;
        if (0 < iVar4) {
          piVar3 = *(int **)(param_2[0x14] + 0x550);
          do {
            iVar1 = piVar3[2];
            if (((piVar3[3] == param_2[2]) && (piVar3[1] == iStack_34)) &&
               ((*piVar3 == iStack_38 &&
                ((uVar11 = iVar1 - iStack_20 >> 0x1f, iVar5 = (iVar1 - iStack_20 ^ uVar11) - uVar11,
                 iVar5 < iStack_5c && (iStack_5c = iVar5, iStack_30 = iVar1, iVar5 == 0)))))) break;
            iStack_58 = iStack_58 + 1;
            piVar3 = piVar3 + 4;
          } while (iStack_58 < iVar4);
        }
      }
    }
  }
  else {
    iStack_30 = 0;
  }
  if (*(int *)(param_1 + 0x38) == 1) {
    uVar11 = *(uint *)(unaff_retaddr + 0x44);
  }
  else {
    if ((*(int *)(param_1 + 0x38) != 0) && (0 < (int)param_2[0xf])) {
      iVar4 = FUN_1007b8e0((uint *)(unaff_retaddr + 0x44),0,param_2[0xf]);
      if (iVar4 != -1) {
        uVar11 = *(uint *)(unaff_retaddr + 0x44);
        goto LAB_1007e616;
      }
    }
    uVar11 = -(uint)(iVar10 != 0) & 0x80000000;
  }
LAB_1007e616:
  puVar2 = puStack_8;
  puVar12 = puStack_8;
  for (iVar10 = 0x12; iVar10 != 0; iVar10 = iVar10 + -1) {
    *puVar12 = 0;
    puVar12 = puVar12 + 1;
  }
  *puStack_8 = *param_2;
  puStack_8[1] = param_2[1];
  puStack_8[2] = param_2[2];
  puStack_8[4] = iStack_38;
  puStack_8[3] = uStack_4;
  puStack_8[5] = iStack_34;
  puStack_8[6] = param_2[3];
  puStack_8[7] = uStack_68;
  puStack_8[8] = iVar14;
  puStack_8[9] = uVar15;
  puStack_8[10] = iStack_64;
  if (param_2[4] == 0) {
    uVar6 = FUN_1007d220();
  }
  else {
    uVar6 = FUN_1007d230();
  }
  puVar2[0xb] = uVar6;
  uVar6 = param_2[4];
  puVar2[0xd] = iVar9;
  puVar2[0xc] = uVar6;
  puVar2[0x10] = iStack_30;
  puVar2[0xe] = uStack_50;
  puVar2[0xf] = uVar13;
  puVar2[0x11] = uVar11;
  IntArray::SetSize(0);
  ExceptionList = pvStack_18;
  return;
}

/* ---- 1007e6d0 FUN_1007e6d0  size=114  callers=1  [library] ----
 */
undefined4 FUN_1007e6d0(undefined4 param_1,undefined4 param_2,int param_3,int param_4,int *param_5)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  
  FUN_1007de70(0);
  iVar2 = FUN_10082890(param_1,param_2);
  if (iVar2 != 0) {
    iVar3 = 0;
    if (0 < *(int *)(iVar2 + 0x13c)) {
      piVar4 = *(int **)(iVar2 + 0x138);
      do {
        iVar1 = *piVar4;
        if ((*(int *)(iVar1 + 0xc) == param_3) && (*(int *)(iVar1 + 0x10) == param_4)) {
          *param_5 = *(int *)(iVar1 + 8);
          return 0;
        }
        iVar3 = iVar3 + 1;
        piVar4 = piVar4 + 1;
      } while (iVar3 < *(int *)(iVar2 + 0x13c));
    }
  }
  *param_5 = param_3;
  return 0x80004005;
}

/* ---- 1007e750 FUN_1007e750  size=390  callers=2  [library] ----
 */
int FUN_1007e750(void)

{
  char cVar1;
  int *piVar2;
  code *pcVar3;
  int iVar4;
  undefined4 uVar5;
  int *piVar6;
  undefined4 uVar7;
  
  piVar2 = (int *)DXUTGetD3DDevice();
  DXUTGetState();
  cVar1 = DXUTState::GetDeviceObjectsReset();
  if (cVar1 == '\x01') {
    uVar7 = 1;
    DXUTGetState(1);
    DXUTState::SetInsideDeviceCallback(uVar7);
    DXUTGetState();
    pcVar3 = (code *)DXUTState::GetDeviceLostFunc();
    if (pcVar3 != (code *)0x0) {
      DXUTGetState();
      uVar7 = DXUTState::GetDeviceLostFuncUserContext();
      (*pcVar3)(uVar7);
    }
    uVar7 = 0;
    DXUTGetState(0);
    DXUTState::SetDeviceObjectsReset(uVar7);
    uVar7 = 0;
    DXUTGetState(0);
    DXUTState::SetInsideDeviceCallback(uVar7);
    DXUTGetGlobalResourceCache();
    CDXUTResourceCache::OnLostDevice();
  }
  DXUTGetState();
  iVar4 = DXUTState::GetCurrentDeviceSettings();
  iVar4 = (**(code **)(*piVar2 + 0x40))(piVar2,iVar4 + 0x10);
  if (iVar4 < 0) {
    return ((iVar4 != -0x7789f798) - 1 & 0x871ff62) + 0x80040906;
  }
  FUN_1007d010();
  piVar6 = piVar2;
  DXUTGetGlobalResourceCache(piVar2);
  iVar4 = FUN_10098440(piVar6);
  if (iVar4 < 0) {
    return -0x7ffbf6f8;
  }
  uVar7 = 1;
  DXUTGetState(1);
  DXUTState::SetInsideDeviceCallback(uVar7);
  uVar7 = FUN_1007d1e0();
  DXUTGetState();
  pcVar3 = (code *)FUN_1007a830();
  iVar4 = 0;
  if (pcVar3 != (code *)0x0) {
    DXUTGetState();
    uVar5 = FUN_1007ad70();
    iVar4 = (*pcVar3)(piVar2,uVar7,uVar5);
  }
  uVar7 = 0;
  DXUTGetState(0);
  DXUTState::SetInsideDeviceCallback(uVar7);
  if (iVar4 < 0) {
    if (iVar4 != -0x7ffbf6fd) {
      iVar4 = -0x7ffbf6f8;
    }
    uVar7 = 1;
    DXUTGetState(1);
    DXUTState::SetInsideDeviceCallback(uVar7);
    DXUTGetState();
    pcVar3 = (code *)DXUTState::GetDeviceLostFunc();
    if (pcVar3 != (code *)0x0) {
      DXUTGetState();
      uVar7 = DXUTState::GetDeviceLostFuncUserContext();
      (*pcVar3)(uVar7);
    }
    uVar7 = 0;
    DXUTGetState(0);
    DXUTState::SetInsideDeviceCallback(uVar7);
    DXUTGetGlobalResourceCache();
    CDXUTResourceCache::OnLostDevice();
    return iVar4;
  }
  uVar7 = 1;
  DXUTGetState(1);
  DXUTState::SetDeviceObjectsReset(uVar7);
  return 0;
}

/* ---- 1007e8e0 FUN_1007e8e0  size=775  callers=1  [library] ----
 * strings: ' (pure hw vp)'; ' (simulated pure hw vp)'; ' (hw vp)'; ' (simulated hw vp)'; ' (mixed vp)'; ' (simulated mixed vp)'; ' (sw vp)'
 */
void FUN_1007e8e0(int param_1,byte param_2,int param_3)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  undefined4 *puVar4;
  char *pcVar5;
  int iVar6;
  int iVar7;
  char local_200 [511];
  undefined1 local_1;
  
  DXUTGetState();
  pcVar2 = (char *)FUN_1007b270();
  pcVar3 = pcVar2;
  if (param_1 == 2) {
    iVar7 = 0x100;
    do {
      if (pcVar3[(int)&DAT_100eaf10 - (int)pcVar2] == '\0') goto LAB_1007e963;
      *pcVar3 = pcVar3[(int)&DAT_100eaf10 - (int)pcVar2];
      pcVar3 = pcVar3 + 1;
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
LAB_1007e967:
    pcVar3 = pcVar3 + -1;
    goto LAB_1007e968;
  }
  if (param_1 == 1) {
    iVar7 = 0x100;
    do {
      if (pcVar3[(int)&DAT_100eaf0c - (int)pcVar2] == '\0') goto LAB_1007e963;
      *pcVar3 = pcVar3[(int)&DAT_100eaf0c - (int)pcVar2];
      pcVar3 = pcVar3 + 1;
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
    goto LAB_1007e967;
  }
  if (param_1 == 3) {
    iVar7 = 0x100;
    do {
      if (pcVar3[(int)&DAT_100eaf08 - (int)pcVar2] == '\0') goto LAB_1007e963;
      *pcVar3 = pcVar3[(int)&DAT_100eaf08 - (int)pcVar2];
      pcVar3 = pcVar3 + 1;
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
    goto LAB_1007e967;
  }
  goto LAB_1007e96b;
LAB_1007e963:
  if (iVar7 == 0) goto LAB_1007e967;
LAB_1007e968:
  *pcVar3 = '\0';
LAB_1007e96b:
  if (((param_2 & 0x40) == 0) || ((param_2 & 0x10) == 0)) {
    if ((param_2 & 0x40) == 0) {
      if ((char)param_2 < '\0') {
        iVar7 = 0x100;
        pcVar3 = pcVar2;
        if (param_1 == 1) {
          do {
            if (*pcVar3 == '\0') {
              if (iVar7 != 0) {
                pcVar3 = " (mixed vp)";
                goto LAB_1007ea6b;
              }
              break;
            }
            pcVar3 = pcVar3 + 1;
            iVar7 = iVar7 + -1;
          } while (iVar7 != 0);
          goto LAB_1007eae9;
        }
        do {
          if (*pcVar3 == '\0') {
            if (iVar7 != 0) {
              iVar7 = 0x100 - iVar7;
              pcVar3 = " (simulated mixed vp)";
              iVar6 = 0x100 - iVar7;
              goto LAB_1007ead8;
            }
            break;
          }
          pcVar3 = pcVar3 + 1;
          iVar7 = iVar7 + -1;
        } while (iVar7 != 0);
      }
      else if ((param_2 & 0x20) != 0) {
        iVar7 = 0x100;
        pcVar3 = pcVar2;
        do {
          if (*pcVar3 == '\0') {
            if (iVar7 != 0) {
              iVar7 = 0x100 - iVar7;
              pcVar3 = " (sw vp)";
              iVar6 = 0x100 - iVar7;
              goto LAB_1007ead8;
            }
            break;
          }
          pcVar3 = pcVar3 + 1;
          iVar7 = iVar7 + -1;
        } while (iVar7 != 0);
      }
    }
    else {
      iVar7 = 0x100;
      pcVar3 = pcVar2;
      if (param_1 == 1) {
        do {
          if (*pcVar3 == '\0') {
            if (iVar7 != 0) {
              pcVar3 = " (hw vp)";
              goto LAB_1007ea6b;
            }
            break;
          }
          pcVar3 = pcVar3 + 1;
          iVar7 = iVar7 + -1;
        } while (iVar7 != 0);
        goto LAB_1007eae9;
      }
      do {
        if (*pcVar3 == '\0') {
          if (iVar7 != 0) {
            iVar7 = 0x100 - iVar7;
            pcVar3 = " (simulated hw vp)";
            iVar6 = 0x100 - iVar7;
            goto LAB_1007ead8;
          }
          break;
        }
        pcVar3 = pcVar3 + 1;
        iVar7 = iVar7 + -1;
      } while (iVar7 != 0);
    }
  }
  else {
    iVar7 = 0x100;
    pcVar3 = pcVar2;
    if (param_1 == 1) {
      do {
        if (*pcVar3 == '\0') {
          if (iVar7 != 0) {
            pcVar3 = " (pure hw vp)";
LAB_1007ea6b:
            StringCopyWorkerA(pcVar2 + (0x100 - iVar7),0x100 - (0x100 - iVar7),pcVar3);
          }
          break;
        }
        iVar7 = iVar7 + -1;
        pcVar3 = pcVar3 + 1;
      } while (iVar7 != 0);
      goto LAB_1007eae9;
    }
    do {
      if (*pcVar3 == '\0') {
        if (iVar7 != 0) {
          iVar7 = 0x100 - iVar7;
          pcVar3 = " (simulated pure hw vp)";
          iVar6 = 0x100 - iVar7;
LAB_1007ead8:
          StringCopyWorkerA(pcVar2 + iVar7,iVar6,pcVar3);
        }
        break;
      }
      pcVar3 = pcVar3 + 1;
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
  }
  if (param_1 != 1) {
    return;
  }
LAB_1007eae9:
  iVar7 = 0x100;
  pcVar3 = pcVar2;
  do {
    if (*pcVar3 == '\0') {
      if (iVar7 != 0) {
        StringCopyWorkerA(pcVar2 + (0x100 - iVar7),0x100 - (0x100 - iVar7),&DAT_100eae8c);
      }
      break;
    }
    pcVar3 = pcVar3 + 1;
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  DXUTGetState();
  puVar4 = (undefined4 *)DXUTState::GetCurrentDeviceSettings();
  FUN_1007de70(0);
  iVar7 = FUN_100828d0(*puVar4,puVar4[1],puVar4[2],puVar4[6],puVar4[0xc]);
  if (iVar7 == 0) {
    pcVar3 = (char *)(param_3 + 0x200);
    iVar7 = -(int)pcVar3;
    do {
      cVar1 = *pcVar3;
      pcVar3[(int)(local_200 + iVar7)] = cVar1;
      pcVar3 = pcVar3 + 1;
    } while (cVar1 != '\0');
    iVar7 = 0x100;
    pcVar3 = pcVar2;
    while (*pcVar3 != '\0') {
      pcVar3 = pcVar3 + 1;
      iVar7 = iVar7 + -1;
      if (iVar7 == 0) {
        return;
      }
    }
    if (iVar7 == 0) {
      return;
    }
    pcVar3 = local_200;
    local_1 = 0;
  }
  else {
    pcVar3 = (char *)(*(int *)(iVar7 + 0x50) + 0x450);
    iVar7 = 0x100;
    pcVar5 = pcVar2;
    while (*pcVar5 != '\0') {
      pcVar5 = pcVar5 + 1;
      iVar7 = iVar7 + -1;
      if (iVar7 == 0) {
        return;
      }
    }
    if (iVar7 == 0) {
      return;
    }
  }
  StringCopyWorkerA(pcVar2 + (0x100 - iVar7),0x100 - (0x100 - iVar7),pcVar3);
  return;
}

/* ---- 1007ebf0 FUN_1007ebf0  size=411  callers=1  [library] ----
 * strings: 'backbuf %s, adapter %s'; ' (%s)'; ' (%dx Multisample)'; ' (Nonmaskable Multisample)'; '%%.02f fps (%dx%d), %s%s%s'
 */
void FUN_1007ebf0(void)

{
  undefined4 *puVar1;
  int iVar2;
  char *pcVar3;
  undefined4 uVar4;
  char *pcVar5;
  char *pcVar6;
  int iVar7;
  char local_12c [100];
  undefined1 local_c8 [100];
  char local_64 [100];
  
  DXUTGetState();
  puVar1 = (undefined4 *)DXUTState::GetCurrentDeviceSettings();
  if (puVar1 == (undefined4 *)0x0) {
    return;
  }
  iVar2 = FUN_1007de70(0);
  if (iVar2 == 0) {
    return;
  }
  iVar2 = FUN_100828d0(*puVar1,puVar1[1],puVar1[2],puVar1[6],puVar1[0xc]);
  if (iVar2 == 0) {
    return;
  }
  iVar7 = *(int *)(iVar2 + 8);
  if (iVar7 == *(int *)(iVar2 + 0xc)) {
    pcVar3 = (char *)FUN_10094b30(iVar7,0);
    iVar2 = 100;
    pcVar5 = local_64;
    do {
      pcVar6 = pcVar5;
      if (*pcVar3 == '\0') {
        if (iVar2 == 0) {
          pcVar6 = pcVar6 + -1;
        }
        *pcVar6 = '\0';
        goto LAB_1007ecaf;
      }
      *pcVar6 = *pcVar3;
      pcVar3 = pcVar3 + 1;
      iVar2 = iVar2 + -1;
      pcVar5 = pcVar6 + 1;
    } while (iVar2 != 0);
    *pcVar6 = '\0';
  }
  else {
    uVar4 = FUN_10094b30(iVar7,0);
    uVar4 = FUN_10094b30(*(undefined4 *)(iVar2 + 0xc),0,uVar4);
    StringCchPrintfA(local_64,100,"backbuf %s, adapter %s",uVar4);
  }
LAB_1007ecaf:
  if (puVar1[0xd] == 0) {
    local_c8[0] = 0;
  }
  else {
    uVar4 = FUN_10094b30(puVar1[0xe],0);
    StringCchPrintfA(local_c8,100," (%s)",uVar4);
  }
  iVar2 = puVar1[8];
  if (iVar2 == 0) {
    pcVar5 = local_12c;
    iVar7 = 100;
    iVar2 = (int)&DAT_100e59c9 - (int)pcVar5;
    do {
      if (pcVar5[iVar2] == '\0') goto LAB_1007ed41;
      *pcVar5 = pcVar5[iVar2];
      pcVar5 = pcVar5 + 1;
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
  }
  else {
    pcVar5 = local_12c;
    if (iVar2 != 1) {
      StringCchPrintfA(pcVar5,100," (%dx Multisample)",iVar2);
      goto LAB_1007ed49;
    }
    iVar7 = 100;
    do {
      if (pcVar5[(int)" (Nonmaskable Multisample)" - (int)local_12c] == '\0') goto LAB_1007ed41;
      *pcVar5 = pcVar5[(int)" (Nonmaskable Multisample)" - (int)local_12c];
      pcVar5 = pcVar5 + 1;
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
  }
LAB_1007ed45:
  pcVar5 = pcVar5 + -1;
LAB_1007ed46:
  *pcVar5 = '\0';
LAB_1007ed49:
  DXUTGetState();
  uVar4 = FUN_1007b1f0();
  StringCchPrintfA(uVar4,0x100,"%%.02f fps (%dx%d), %s%s%s",puVar1[4],puVar1[5],local_64,local_c8,
                   local_12c);
  return;
LAB_1007ed41:
  if (iVar7 == 0) goto LAB_1007ed45;
  goto LAB_1007ed46;
}

/* ---- 1007ed90 FUN_1007ed90  size=159  callers=1  [library] ----
 */
void FUN_1007ed90(void)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  float10 fVar5;
  code *local_14;
  undefined4 local_10;
  float local_c;
  float local_8;
  char local_4;
  
  fVar5 = (float10)FUN_1007d2d0();
  DXUTGetState();
  piVar1 = (int *)FUN_1007b130();
  if ((piVar1 != (int *)0x0) && (iVar4 = 0, 0 < piVar1[1])) {
    iVar3 = 0;
    do {
      puVar2 = (undefined4 *)(*piVar1 + iVar3);
      local_14 = (code *)*puVar2;
      local_10 = puVar2[1];
      local_c = (float)puVar2[2];
      local_4 = *(char *)(puVar2 + 4);
      if (local_4 != '\0') {
        local_8 = (float)puVar2[3] - (float)fVar5;
        if (local_8 < 0.0) {
          (*local_14)(iVar4,local_10);
          local_8 = local_c;
        }
        FUN_1007b960(iVar4,&local_14);
      }
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + 0x11;
    } while (iVar4 < piVar1[1]);
  }
  return;
}

/* ---- 1007ee80 FUN_1007ee80  size=106  callers=1  [library] ----
 */
undefined4 FUN_1007ee80(int param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  
  *param_2 = 0;
  FUN_1007de70(0);
  piVar2 = (int *)DXUTGetD3DObject();
  piVar3 = (int *)FUN_10081f90();
  iVar5 = 0;
  if (0 < piVar3[1]) {
    do {
      puVar1 = *(undefined4 **)(*piVar3 + iVar5 * 4);
      iVar4 = (**(code **)(*piVar2 + 0x3c))(piVar2,*puVar1);
      if (iVar4 == param_1) {
        *param_2 = *puVar1;
        return 0;
      }
      iVar5 = iVar5 + 1;
    } while (iVar5 < piVar3[1]);
  }
  return 0x80004005;
}

/* ---- 1007eef0 FUN_1007eef0  size=132  callers=0  [library] ----
 */
void FUN_1007eef0(undefined4 param_1,DWORD *param_2,DWORD *param_3)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  DEVMODEA *pDVar5;
  DEVMODEA local_1a8;
  CHAR local_108 [255];
  char local_9;
  
  FUN_1007de70(0);
  iVar2 = FUN_10082860(param_1);
  pDVar5 = &local_1a8;
  for (iVar4 = 0x27; iVar4 != 0; iVar4 = iVar4 + -1) {
    pDVar5->dmDeviceName[0] = '\0';
    pDVar5->dmDeviceName[1] = '\0';
    pDVar5->dmDeviceName[2] = '\0';
    pDVar5->dmDeviceName[3] = '\0';
    pDVar5 = (DEVMODEA *)(pDVar5->dmDeviceName + 4);
  }
  pcVar3 = (char *)(iVar2 + 0x404);
  local_1a8.dmSize = 0x9c;
  iVar2 = -(int)pcVar3;
  do {
    cVar1 = *pcVar3;
    pcVar3[(int)(local_108 + iVar2)] = cVar1;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '\0');
  local_9 = cVar1;
  EnumDisplaySettingsA(local_108,0xfffffffe,&local_1a8);
  *param_2 = local_1a8.dmPelsWidth;
  *param_3 = local_1a8.dmPelsHeight;
  return;
}

/* ---- 1007ef80 FUN_1007ef80  size=553  callers=2  [library] ----
 * strings: '\\winmm.dll'; 'timeBeginPeriod'
 */
undefined4 FUN_1007ef80(char param_1,undefined4 param_2,undefined4 param_3)

{
  UINT UVar1;
  char *pcVar2;
  HMODULE hModule;
  FARPROC pFVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  undefined4 local_110;
  undefined4 local_10c;
  CHAR local_108 [260];
  undefined1 auStack_4 [4];
  
  uVar10 = 1;
  DXUTGetState(1);
  FUN_10079730(uVar10);
  InitCommonControls();
  local_128 = 8;
  local_124 = 0;
  SystemParametersInfoA(0x3a,8,&local_128,0);
  uVar10 = local_128;
  uVar6 = local_124;
  DXUTGetState(local_128,local_124);
  FUN_10078ff0(uVar10,uVar6);
  local_130 = 8;
  local_12c = 0;
  SystemParametersInfoA(0x34,8,&local_130,0);
  uVar10 = local_130;
  uVar6 = local_12c;
  DXUTGetState(local_130,local_12c);
  FUN_10079040(uVar10,uVar6);
  local_118 = 0;
  local_114 = 0;
  local_110 = 0;
  local_120 = 0x18;
  local_11c = 0;
  local_10c = 0;
  SystemParametersInfoA(0x32,0x18,&local_120,0);
  uVar10 = local_120;
  uVar6 = local_11c;
  uVar7 = local_118;
  uVar8 = local_114;
  uVar9 = local_110;
  uVar11 = local_10c;
  DXUTGetState(local_120,local_11c,local_118,local_114,local_110,local_10c);
  FUN_10079090(uVar10,uVar6,uVar7,uVar8,uVar9,uVar11);
  UVar1 = GetSystemDirectoryA(local_108,0x105);
  if (UVar1 != 0) {
    iVar5 = 0x104;
    pcVar2 = local_108;
    do {
      if (*pcVar2 == '\0') {
        if (iVar5 != 0) {
          StringCopyWorkerA(auStack_4 + -iVar5,0x104 - (-iVar5 + 0x104),"\\winmm.dll");
        }
        break;
      }
      pcVar2 = pcVar2 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
    hModule = LoadLibraryA(local_108);
    if (hModule != (HMODULE)0x0) {
      pFVar3 = GetProcAddress(hModule,"timeBeginPeriod");
      if (pFVar3 != (FARPROC)0x0) {
        (*pFVar3)(1);
      }
      FreeLibrary(hModule);
    }
  }
  DXUTGetState(param_3);
  FUN_10079170(param_3);
  DXUTGetState(param_2);
  FUN_100790f0(param_2);
  if (param_1 != '\0') {
    FUN_1007d590();
  }
  iVar5 = D3DXCheckVersion(0x20,0x19);
  if (iVar5 != 0) {
    iVar5 = DXUTGetD3DObject();
    if (iVar5 == 0) {
      iVar4 = FUN_10098bf0(0x20);
      iVar5 = iVar4;
      DXUTGetState(iVar4);
      DXUTState::SetD3D(iVar5);
      if (iVar4 == 0) {
        DXUTDisplayErrorMessage(0x80040901);
        return 0x80040901;
      }
    }
    DXUTGetGlobalTimer();
    FUN_10092e80();
    uVar10 = 1;
    DXUTGetState(1);
    FUN_100795b0(uVar10);
    return 0;
  }
  DXUTDisplayErrorMessage(0x80040909);
  return 0x80040909;
}

/* ---- 1007f1b0 FUN_1007f1b0  size=26  callers=6  [library] ----
 */
undefined4 FUN_1007f1b0(undefined4 *param_1,undefined4 param_2,undefined4 *param_3)

{
  int iVar1;
  char cVar2;
  int *piVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  undefined4 *puVar7;
  float10 fVar8;
  int iStack_ac;
  int iStack_a8;
  float fStack_a4;
  int iStack_a0;
  undefined1 auStack_94 [12];
  int iStack_88;
  undefined4 auStack_84 [18];
  undefined4 auStack_3c [15];
  
  if (param_1 == (undefined4 *)0x0) {
    return 0x80070057;
  }
  FUN_1007de70(0);
  piVar3 = (int *)DXUTGetD3DObject();
  if (param_3 == (undefined4 *)0x0) {
    puVar7 = auStack_3c;
    for (iVar5 = 0xf; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar7 = 0;
      puVar7 = puVar7 + 1;
    }
    param_3 = auStack_3c;
  }
  FUN_1007ded0(auStack_84,param_2,param_3);
  fStack_a4 = -1.0;
  iStack_a0 = 0;
  piVar4 = (int *)FUN_10081f90();
  iStack_a8 = 0;
  if (0 < piVar4[1]) {
    do {
      puVar7 = *(undefined4 **)(*piVar4 + iStack_a8 * 4);
      (**(code **)(*piVar3 + 0x20))(piVar3,*puVar7,auStack_94);
      iStack_ac = 0;
      if (0 < (int)puVar7[0x158]) {
        do {
          iVar5 = *(int *)(puVar7[0x157] + iStack_ac * 4);
          iVar6 = 0;
          if (0 < *(int *)(iVar5 + 0x13c)) {
            do {
              iVar1 = *(int *)(*(int *)(iVar5 + 0x138) + iVar6 * 4);
              if ((((*(int *)(iVar1 + 0x10) == 0) || (*(int *)(iVar1 + 8) == iStack_88)) &&
                  (cVar2 = FUN_1007c3c0(iVar1,param_2,param_3), cVar2 != '\0')) &&
                 (fVar8 = (float10)FUN_1007c660(iVar1,auStack_84,auStack_94),
                 (float10)fStack_a4 < fVar8)) {
                fStack_a4 = (float)fVar8;
                iStack_a0 = iVar1;
              }
              iVar6 = iVar6 + 1;
            } while (iVar6 < *(int *)(iVar5 + 0x13c));
          }
          iStack_ac = iStack_ac + 1;
        } while (iStack_ac < (int)puVar7[0x158]);
      }
      iStack_a8 = iStack_a8 + 1;
    } while (iStack_a8 < piVar4[1]);
    if (iStack_a0 != 0) {
      FUN_1007e0c0(auStack_84,iStack_a0,param_2,param_3);
      puVar7 = auStack_84;
      for (iVar5 = 0x12; iVar5 != 0; iVar5 = iVar5 + -1) {
        *param_1 = *puVar7;
        puVar7 = puVar7 + 1;
        param_1 = param_1 + 1;
      }
      return 0;
    }
  }
  return 0x80040902;
}

/* ---- 1007f1ca FUN_1007f1ca  size=453  callers=0  [library] ----
 */
undefined4 FUN_1007f1ca(void)

{
  int iVar1;
  int iVar2;
  char cVar3;
  int *piVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  undefined4 *puVar8;
  float10 fVar9;
  int iStack00000004;
  float fStack00000008;
  int iStack0000000c;
  int in_stack_00000024;
  undefined4 *in_stack_000000b0;
  undefined4 in_stack_000000b4;
  undefined1 *in_stack_000000b8;
  
  FUN_1007de70(0);
  piVar4 = (int *)DXUTGetD3DObject();
  if (in_stack_000000b8 == (undefined1 *)0x0) {
    puVar8 = (undefined4 *)&stack0x00000070;
    for (iVar6 = 0xf; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar8 = 0;
      puVar8 = puVar8 + 1;
    }
    in_stack_000000b8 = &stack0x00000070;
  }
  FUN_1007ded0(&stack0x00000028,in_stack_000000b4,in_stack_000000b8);
  fStack00000008 = -1.0;
  iStack0000000c = 0;
  piVar5 = (int *)FUN_10081f90();
  iStack00000004 = 0;
  if (0 < piVar5[1]) {
    do {
      puVar8 = *(undefined4 **)(*piVar5 + iStack00000004 * 4);
      (**(code **)(*piVar4 + 0x20))(piVar4,*puVar8,&stack0x00000018);
      iVar6 = 0;
      if (0 < (int)puVar8[0x158]) {
        do {
          iVar1 = *(int *)(puVar8[0x157] + iVar6 * 4);
          iVar7 = 0;
          if (0 < *(int *)(iVar1 + 0x13c)) {
            do {
              iVar2 = *(int *)(*(int *)(iVar1 + 0x138) + iVar7 * 4);
              if ((((*(int *)(iVar2 + 0x10) == 0) || (*(int *)(iVar2 + 8) == in_stack_00000024)) &&
                  (cVar3 = FUN_1007c3c0(iVar2,in_stack_000000b4,in_stack_000000b8), cVar3 != '\0'))
                 && (fVar9 = (float10)FUN_1007c660(iVar2,&stack0x00000028,&stack0x00000018),
                    (float10)fStack00000008 < fVar9)) {
                fStack00000008 = (float)fVar9;
                iStack0000000c = iVar2;
              }
              iVar7 = iVar7 + 1;
            } while (iVar7 < *(int *)(iVar1 + 0x13c));
          }
          iVar6 = iVar6 + 1;
        } while (iVar6 < (int)puVar8[0x158]);
      }
      iStack00000004 = iStack00000004 + 1;
    } while (iStack00000004 < piVar5[1]);
    if (iStack0000000c != 0) {
      FUN_1007e0c0(&stack0x00000028,iStack0000000c,in_stack_000000b4,in_stack_000000b8);
      puVar8 = (undefined4 *)&stack0x00000028;
      for (iVar6 = 0x12; iVar6 != 0; iVar6 = iVar6 + -1) {
        *in_stack_000000b0 = *puVar8;
        puVar8 = puVar8 + 1;
        in_stack_000000b0 = in_stack_000000b0 + 1;
      }
      return 0;
    }
  }
  return 0x80040902;
}

/* ---- 1007f3a0 FUN_1007f3a0  size=572  callers=1  [library] ----
 */
int FUN_1007f3a0(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int iVar3;
  code *pcVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  int *piVar8;
  undefined4 local_4;
  
  local_4 = 0;
  DXUTGetState();
  puVar1 = (undefined4 *)DXUTState::GetCurrentDeviceSettings();
  if (param_1 == (int *)0x0) {
    piVar2 = (int *)DXUTGetD3DObject();
    iVar3 = *piVar2;
    param_1 = (int *)FUN_1007d210(puVar1[3],puVar1 + 4,&local_4);
    iVar3 = (**(code **)(iVar3 + 0x40))(piVar2,*puVar1,puVar1[1],param_1);
    if (iVar3 < 0) {
      return -0x7ffbf6fb;
    }
  }
  else {
    (**(code **)(*param_1 + 4))(param_1);
  }
  piVar2 = param_1;
  DXUTGetState(param_1);
  DXUTState::SetD3DDevice(param_1);
  if (puVar1[1] == 2) {
    DXUTGetState();
    iVar3 = FUN_10079570();
    if (iVar3 != 0) goto LAB_1007f42c;
    uVar6 = 0xb;
  }
  else {
LAB_1007f42c:
    if (puVar1[1] != 1) goto LAB_1007f451;
    DXUTGetState();
    iVar3 = FUN_10079570();
    if (iVar3 != 0xb) goto LAB_1007f451;
    uVar6 = 0;
  }
  DXUTGetState(uVar6);
  DXUTState::SetExitCode(uVar6);
LAB_1007f451:
  FUN_1007d010();
  FUN_1007de70(0);
  iVar3 = FUN_10082860(*puVar1);
  FUN_1007e8e0(puVar1[1],puVar1[3],iVar3 + 4);
  piVar8 = piVar2;
  DXUTGetGlobalResourceCache(piVar2);
  iVar3 = FUN_10093120(piVar2);
  if (iVar3 < 0) {
    return (uint)(iVar3 != -0x7ffbf6fd) * 4 + -0x7ffbf6fd;
  }
  uVar6 = FUN_1007d1e0();
  uVar7 = 1;
  DXUTGetState(1);
  DXUTState::SetInsideDeviceCallback(uVar7);
  DXUTGetState();
  pcVar4 = (code *)FUN_1007a7b0();
  iVar3 = 0;
  if (pcVar4 != (code *)0x0) {
    DXUTGetState();
    uVar7 = FUN_1007acf0();
    uVar7 = DXUTGetD3DDevice(uVar6,uVar7);
    iVar3 = (*pcVar4)(uVar7);
  }
  uVar7 = 0;
  DXUTGetState(0);
  DXUTState::SetInsideDeviceCallback(uVar7);
  iVar5 = DXUTGetD3DDevice();
  if (iVar5 != 0) {
    if (iVar3 < 0) {
      return (uint)(iVar3 != -0x7ffbf6fd) * 4 + -0x7ffbf6fd;
    }
    uVar7 = 1;
    DXUTGetState(1);
    DXUTState::SetDeviceObjectsCreated(uVar7);
    DXUTGetGlobalResourceCache(piVar8);
    iVar3 = FUN_10098440(piVar8);
    if (iVar3 < 0) {
      return -0x7ffbf6f8;
    }
    uVar7 = 1;
    DXUTGetState(1);
    DXUTState::SetInsideDeviceCallback(uVar7);
    DXUTGetState();
    pcVar4 = (code *)FUN_1007a830();
    iVar3 = 0;
    if (pcVar4 != (code *)0x0) {
      DXUTGetState();
      uVar7 = FUN_1007ad70();
      uVar6 = DXUTGetD3DDevice(uVar6,uVar7);
      iVar3 = (*pcVar4)(uVar6);
    }
    uVar6 = 0;
    DXUTGetState(0);
    DXUTState::SetInsideDeviceCallback(uVar6);
    iVar5 = DXUTGetD3DDevice();
    if (iVar5 != 0) {
      if (iVar3 < 0) {
        return ((iVar3 != -0x7ffbf6fd) - 1 & 0xfffffffb) + 0x80040908;
      }
      uVar6 = 1;
      DXUTGetState(1);
      DXUTState::SetDeviceObjectsReset(uVar6);
      return 0;
    }
  }
  return -0x7fffbffb;
}

/* ---- 1007f5e0 FUN_1007f5e0  size=2719  callers=9  [library] ----
 */
int FUN_1007f5e0(int *param_1,int param_2,char param_3,undefined4 param_4)

{
  int iVar1;
  bool bVar2;
  ushort uVar3;
  char cVar4;
  int *piVar5;
  int iVar6;
  int *_Memory;
  code *pcVar7;
  int *piVar8;
  undefined4 uVar9;
  LONG LVar10;
  HWND pHVar11;
  int iVar12;
  HMENU pHVar13;
  WINDOWPLACEMENT *lpwndpl;
  uint uVar14;
  WINDOWPLACEMENT *pWVar15;
  BOOL BVar16;
  DWORD DVar17;
  undefined4 *puVar18;
  int unaff_EBX;
  int iVar19;
  int unaff_EBP;
  int unaff_ESI;
  int iVar20;
  int unaff_EDI;
  undefined4 *puVar21;
  undefined4 unaff_retaddr;
  HWND hWndInsertAfter;
  int iVar22;
  LPRECT ptVar23;
  undefined4 uVar24;
  undefined1 *puVar25;
  tagRECT *ptVar26;
  UINT uFlags;
  int iVar27;
  int iVar28;
  char cStack_1fa;
  void *pvStack_1f8;
  tagRECT tStack_1f0;
  undefined1 auStack_1e0 [20];
  uint uStack_1cc;
  LONG LStack_1c8;
  int iStack_1c4;
  int iStack_1c0;
  int iStack_1bc;
  int iStack_1b8;
  undefined4 auStack_198 [5];
  int iStack_184;
  int iStack_180;
  int iStack_17c;
  int iStack_178;
  tagRECT tStack_150;
  undefined1 auStack_140 [16];
  undefined1 local_130 [304];
  
  DXUTGetState();
  piVar5 = (int *)DXUTState::GetCurrentDeviceSettings();
  tStack_1f0.right = (LONG)piVar5;
  iVar6 = DXUTGetD3DObject();
  if (iVar6 == 0) {
    return 1;
  }
  _Memory = crt::New(0x48);
  if (_Memory == (int *)0x0) {
    return -0x7ff8fff2;
  }
  piVar8 = _Memory;
  for (iVar6 = 0x12; iVar6 != 0; iVar6 = iVar6 + -1) {
    *piVar8 = *param_1;
    param_1 = param_1 + 1;
    piVar8 = piVar8 + 1;
  }
  DXUTGetState();
  pcVar7 = (code *)FUN_1007a730();
  if (pcVar7 != (code *)0x0) {
    piVar8 = (int *)DXUTGetD3DObject();
    (**(code **)(*piVar8 + 0x38))(piVar8,*_Memory,_Memory[1],local_130);
    DXUTGetState();
    uVar9 = FUN_1007ac70();
    cVar4 = (*pcVar7)(_Memory,auStack_140,uVar9);
    if (cVar4 == '\0') {
      if (piVar5 == (int *)0x0) {
        DXUTDisplayErrorMessage(0x80040902);
      }
      crt::Delete(_Memory);
      return -0x7fffbffc;
    }
    DXUTGetState();
    iVar6 = DXUTState::GetD3D();
    if (iVar6 == 0) {
      crt::Delete(_Memory);
      return 1;
    }
  }
  piVar8 = _Memory;
  DXUTGetState(_Memory);
  DXUTState::SetCurrentDeviceSettings(piVar8);
  FUN_1007ce50(1,1);
  uVar9 = 1;
  DXUTGetState(1);
  FUN_10078a50(uVar9);
  g_10102BF4 = (byte)((uint)_Memory[3] >> 2) & 1;
  if ((param_2 == 0) && (piVar5 == (int *)0x0)) {
    FUN_1007cd30(_Memory);
  }
  uVar3 = (ushort)tStack_1f0.top;
  tStack_1f0.top._0_3_ = (uint3)(ushort)tStack_1f0.top;
  if ((_Memory[4] == 0) && (_Memory[5] == 0)) {
    tStack_1f0.top._0_3_ = CONCAT12(1,uVar3);
  }
  if (_Memory[0xc] == 0) {
    if ((piVar5 == (int *)0x0) || (piVar5[0xc] != 0)) {
      DXUTGetState();
      lpwndpl = (WINDOWPLACEMENT *)FUN_10078810();
      pWVar15 = lpwndpl;
      for (iVar6 = 0xb; iVar6 != 0; iVar6 = iVar6 + -1) {
        pWVar15->length = 0;
        pWVar15 = (WINDOWPLACEMENT *)&pWVar15->flags;
      }
      lpwndpl->length = 0x2c;
      pHVar11 = (HWND)FUN_1007d230();
      GetWindowPlacement(pHVar11,lpwndpl);
      iVar6 = -0x10;
      pHVar11 = (HWND)FUN_1007d230();
      uVar14 = GetWindowLongA(pHVar11,iVar6);
      uVar14 = uVar14 & 0xdeffffff;
      DXUTGetState(uVar14);
      FUN_10078850(uVar14);
      if (piVar5 != (int *)0x0) {
        iVar6 = piVar5[4];
        DXUTGetState(iVar6);
        FUN_10078710(iVar6);
        iVar6 = piVar5[5];
        DXUTGetState(iVar6);
        FUN_10078790(iVar6);
      }
    }
    iVar6 = 0;
    pHVar11 = (HWND)FUN_1007d220();
    ShowWindow(pHVar11,iVar6);
    LVar10 = -0x7ff80000;
    iVar6 = -0x10;
    pHVar11 = (HWND)FUN_1007d220();
    SetWindowLongW(pHVar11,iVar6,LVar10);
    iVar6 = FUN_1007d230();
    iVar12 = FUN_1007d220();
    if (iVar12 == iVar6) {
      pHVar11 = (HWND)FUN_1007d220();
      pHVar13 = GetMenu(pHVar11);
      DXUTGetState(pHVar13);
      FUN_10078590(pHVar13);
      pHVar13 = (HMENU)0x0;
      pHVar11 = (HWND)FUN_1007d220();
      SetMenu(pHVar11,pHVar13);
    }
    puVar18 = (undefined4 *)(auStack_1e0 + 0x10);
    for (iVar6 = 0xb; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar18 = 0;
      puVar18 = puVar18 + 1;
    }
    pWVar15 = (WINDOWPLACEMENT *)(auStack_1e0 + 0x10);
    auStack_1e0._16_4_ = 0x2c;
    pHVar11 = (HWND)FUN_1007d220();
    GetWindowPlacement(pHVar11,pWVar15);
    pWVar15 = (WINDOWPLACEMENT *)(auStack_1e0 + 0x10);
    uStack_1cc = uStack_1cc & 0xfffffffd;
    LStack_1c8 = 9;
    pHVar11 = (HWND)FUN_1007d220();
    SetWindowPlacement(pHVar11,pWVar15);
  }
  else {
    if ((piVar5 != (int *)0x0) && (piVar5[0xc] == 0)) {
      iVar6 = piVar5[4];
      DXUTGetState(iVar6);
      FUN_10078610(iVar6);
      iVar6 = piVar5[5];
      DXUTGetState(iVar6);
      FUN_10078690(iVar6);
      DXUTGetState();
      LVar10 = FUN_10078890();
      iVar6 = -0x10;
      pHVar11 = (HWND)FUN_1007d230();
      SetWindowLongW(pHVar11,iVar6,LVar10);
    }
    iVar6 = FUN_1007d230();
    iVar12 = FUN_1007d220();
    if (iVar12 != iVar6) {
      iVar6 = 0;
      pHVar11 = (HWND)FUN_1007d220();
      ShowWindow(pHVar11,iVar6);
    }
    iVar6 = FUN_1007d230();
    iVar12 = FUN_1007d220();
    if (iVar12 == iVar6) {
      DXUTGetState();
      iVar6 = FUN_100785d0();
      if (iVar6 != 0) {
        DXUTGetState();
        pHVar13 = (HMENU)FUN_100785d0();
        pHVar11 = (HWND)FUN_1007d230();
        SetMenu(pHVar11,pHVar13);
      }
    }
  }
  if (param_3 == '\0') {
    if (param_2 != 0) {
      iVar6 = DXUTGetD3DDevice();
      if (param_2 != iVar6) goto LAB_1007fa39;
    }
    if (piVar5 == (int *)0x0) goto LAB_1007fa47;
    if (((*piVar5 != *_Memory) || (piVar5[1] != _Memory[1])) || (piVar5[3] != _Memory[3]))
    goto LAB_1007fa39;
    iVar6 = FUN_1007e750();
    if (iVar6 < 0) {
      if (iVar6 != -0x7789f798) {
        if ((iVar6 != -0x7ffbf6f8) && (iVar6 != -0x7ffbf6fd)) {
          piVar8 = piVar5;
          DXUTGetState(piVar5);
          DXUTState::SetCurrentDeviceSettings(piVar8);
          iVar6 = FUN_1007f5e0(_Memory,param_2,1,param_4);
          if (iVar6 < 0) {
            crt::Delete(piVar5);
            DXUTShutdown(0);
            return -0x7ffbf6fb;
          }
          crt::Delete(piVar5);
          return 0;
        }
        crt::Delete(piVar5);
        DXUTDisplayErrorMessage(iVar6);
        DXUTShutdown(0);
        return iVar6;
      }
      uVar9 = 1;
      DXUTGetState(1);
      FUN_10079cf0(uVar9);
    }
  }
  else {
LAB_1007fa39:
    if (piVar5 != (int *)0x0) {
      DXUTCleanup3DEnvironment(0);
    }
LAB_1007fa47:
    iVar6 = FUN_1007f3a0(param_2);
    if (iVar6 < 0) {
      if (piVar5 != (int *)0x0) {
        crt::Delete(piVar5);
      }
      DXUTCleanup3DEnvironment(1);
      DXUTDisplayErrorMessage(iVar6);
      FUN_1007ce50(0,0);
      uVar9 = 0;
      DXUTGetState(0);
      FUN_10078a50(uVar9);
      return iVar6;
    }
  }
  if (_Memory[0xc] == 0) {
    DXUTGetState();
    uVar9 = FUN_10078ef0();
  }
  else {
    DXUTGetState();
    uVar9 = FUN_10078f70();
  }
  DXUTAllowShortcutKeys(uVar9);
  piVar8 = (int *)DXUTGetD3DObject();
  uVar9 = (**(code **)(*piVar8 + 0x3c))(piVar8,*_Memory);
  DXUTGetState(uVar9);
  FUN_10078510(uVar9);
  FUN_1007ebf0();
  DXUTGetState();
  uVar9 = DXUTState::GetCaps();
  piVar8 = (int *)DXUTGetD3DDevice();
  (**(code **)(*piVar8 + 0x1c))(piVar8,uVar9);
  if (((piVar5 != (int *)0x0) && (piVar5[0xc] == 0)) && (_Memory[0xc] != 0)) {
    DXUTGetState();
    pWVar15 = (WINDOWPLACEMENT *)FUN_10078810();
    pHVar11 = (HWND)FUN_1007d230();
    SetWindowPlacement(pHVar11,pWVar15);
  }
  bVar2 = false;
  if ((_Memory[0xc] == 0) || (cStack_1fa != '\0')) goto LAB_10080006;
  pHVar11 = (HWND)FUN_1007d230();
  BVar16 = IsIconic(pHVar11);
  if (BVar16 == 0) {
    ptVar23 = (LPRECT)&stack0xfffffdf4;
    pHVar11 = (HWND)FUN_1007d230();
    GetClientRect(pHVar11,ptVar23);
    iVar6 = unaff_EBP - unaff_EDI;
    iVar12 = unaff_EBX - unaff_ESI;
  }
  else {
    puVar18 = (undefined4 *)auStack_1e0;
    for (iVar6 = 0xb; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar18 = 0;
      puVar18 = puVar18 + 1;
    }
    pWVar15 = (WINDOWPLACEMENT *)auStack_1e0;
    auStack_1e0._0_4_ = 0x2c;
    pHVar11 = (HWND)FUN_1007d230();
    GetWindowPlacement(pHVar11,pWVar15);
    if (((auStack_1e0[4] & 2) == 0) || (auStack_1e0._8_4_ != 2)) {
      unaff_ESI = 0;
      unaff_EBP = 0;
      unaff_EDI = 0;
      unaff_EBX = 0;
      DXUTGetState();
      iVar6 = FUN_100785d0();
      uVar14 = (uint)(iVar6 != 0);
      DXUTGetState();
      DVar17 = FUN_10078890();
      AdjustWindowRect((LPRECT)&stack0xfffffdf4,DVar17,uVar14);
      iVar6 = (iStack_1bc - iStack_1c4) + unaff_EDI;
      iVar12 = (iStack_1b8 - iStack_1c0) + unaff_ESI;
    }
    else {
      iVar6 = 9;
      pHVar11 = (HWND)FUN_1007d230();
      ShowWindow(pHVar11,iVar6);
      ptVar23 = (LPRECT)&stack0xfffffdf4;
      pHVar11 = (HWND)FUN_1007d230();
      GetClientRect(pHVar11,ptVar23);
      iVar22 = 6;
      iVar6 = unaff_EBP - unaff_EDI;
      iVar12 = unaff_EBX - unaff_ESI;
      pHVar11 = (HWND)FUN_1007d230();
      ShowWindow(pHVar11,iVar22);
    }
  }
  if ((iVar6 != _Memory[4]) || (iVar12 != _Memory[5])) {
    bVar2 = true;
  }
  if ((char)unaff_retaddr == '\0') {
LAB_1007fd21:
    if (!bVar2) goto LAB_10080006;
  }
  else {
    pHVar11 = (HWND)FUN_1007d230();
    BVar16 = IsIconic(pHVar11);
    if (BVar16 != 0) goto LAB_1007fd21;
    auStack_198[0] = 0x28;
    piVar5 = (int *)DXUTGetD3DObject();
    iVar6 = (**(code **)(*piVar5 + 0x3c))(piVar5,*_Memory);
    FUN_10077e00(iVar6,auStack_198);
    uVar24 = 1;
    uVar9 = DXUTGetHWND(1);
    iVar12 = FUN_10077d70(uVar9,uVar24);
    ptVar23 = (LPRECT)&stack0xfffffdf4;
    pHVar11 = (HWND)FUN_1007d230();
    GetWindowRect(pHVar11,ptVar23);
    if ((((iStack_184 <= unaff_EDI) && (unaff_EBP <= iStack_17c)) && (iStack_180 <= unaff_ESI)) &&
       (unaff_EBX <= iStack_178)) goto LAB_1007fd21;
    if (iVar12 == iVar6) {
      pHVar11 = (HWND)FUN_1007d230();
      BVar16 = IsZoomed(pHVar11);
      if (BVar16 != 0) goto LAB_1007fd21;
    }
  }
  pHVar11 = (HWND)FUN_1007d230();
  BVar16 = IsIconic(pHVar11);
  if (BVar16 != 0) {
    iVar6 = 9;
    pHVar11 = (HWND)FUN_1007d230();
    ShowWindow(pHVar11,iVar6);
  }
  pHVar11 = (HWND)FUN_1007d230();
  BVar16 = IsZoomed(pHVar11);
  if (BVar16 != 0) {
    iVar6 = 9;
    pHVar11 = (HWND)FUN_1007d230();
    ShowWindow(pHVar11,iVar6);
  }
  if ((char)unaff_retaddr == '\0') {
    iVar12 = _Memory[4];
    iVar22 = _Memory[5];
    iVar28 = 0;
    iVar27 = 0;
    DXUTGetState();
    iVar6 = FUN_100785d0();
    uVar14 = (uint)(iVar6 != 0);
    iVar6 = -0x10;
    pHVar11 = (HWND)FUN_1007d230();
    DVar17 = GetWindowLongA(pHVar11,iVar6);
    AdjustWindowRect((LPRECT)&stack0xfffffdf4,DVar17,uVar14);
    uFlags = 6;
    iVar12 = iVar12 - iVar27;
    iVar22 = iVar22 - iVar28;
    iVar27 = 0;
    iVar6 = 0;
  }
  else {
    auStack_198[0] = 0x28;
    piVar5 = (int *)DXUTGetD3DObject();
    puVar18 = auStack_198;
    uVar9 = (**(code **)(*piVar5 + 0x3c))(piVar5,*_Memory,puVar18);
    FUN_10077e00(uVar9,puVar18);
    puVar25 = auStack_1e0;
    uVar24 = 1;
    auStack_1e0._0_4_ = 0x28;
    uVar9 = DXUTGetHWND(1,puVar25);
    uVar9 = FUN_10077d70(uVar9,uVar24);
    FUN_10077e00(uVar9,puVar25);
    iVar28 = _Memory[4];
    iVar20 = iStack_17c - iStack_184;
    iVar19 = iStack_178 - iStack_180;
    iVar1 = _Memory[5];
    ptVar26 = &tStack_150;
    pHVar11 = (HWND)FUN_1007d230();
    GetWindowRect(pHVar11,ptVar26);
    iVar6 = 0;
    iVar27 = 0;
    DXUTGetState();
    iVar12 = FUN_100785d0();
    uVar14 = (uint)(iVar12 != 0);
    iVar12 = -0x10;
    pHVar11 = (HWND)FUN_1007d230();
    DVar17 = GetWindowLongA(pHVar11,iVar12);
    AdjustWindowRect((LPRECT)&stack0xfffffdf4,DVar17,uVar14);
    iVar12 = iVar28 - iVar6;
    iVar22 = iVar1 - iVar27;
    if (iVar20 < iVar12) {
      iVar12 = iVar20;
    }
    if (iVar19 < iVar22) {
      iVar22 = iVar19;
    }
    if (((iVar6 < iStack_184) || (iVar27 < iStack_180)) ||
       ((iStack_17c < iVar28 || (iStack_178 < iVar1)))) {
      iVar6 = (iVar20 - iVar12) / 2 + iStack_184;
      iVar27 = iStack_180 + (iVar19 - iVar22) / 2;
    }
    uFlags = 4;
  }
  hWndInsertAfter = (HWND)0x0;
  pHVar11 = (HWND)FUN_1007d230();
  SetWindowPos(pHVar11,hWndInsertAfter,iVar6,iVar27,iVar12,iVar22,uFlags);
  ptVar26 = &tStack_1f0;
  pHVar11 = (HWND)FUN_1007d230();
  GetClientRect(pHVar11,ptVar26);
  if ((tStack_1f0.right - tStack_1f0.left != _Memory[4]) ||
     (tStack_1f0.bottom - tStack_1f0.top != _Memory[5])) {
    puVar18 = (undefined4 *)FUN_1007d4a0(auStack_198);
    puVar21 = (undefined4 *)auStack_1e0;
    for (iVar6 = 0x12; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar21 = *puVar18;
      puVar18 = puVar18 + 1;
      puVar21 = puVar21 + 1;
    }
    auStack_1e0._16_4_ = 0;
    uStack_1cc = 0;
    iVar6 = FUN_1007f5e0(auStack_1e0,0,0,unaff_retaddr);
    if (iVar6 < 0) {
      if (pvStack_1f8 != (void *)0x0) {
        crt::Delete(pvStack_1f8);
      }
      DXUTCleanup3DEnvironment(1);
      FUN_1007ce50(0,0);
      uVar9 = 0;
      DXUTGetState(0);
      FUN_10078a50(uVar9);
      return iVar6;
    }
  }
LAB_10080006:
  pHVar11 = (HWND)DXUTGetHWND();
  BVar16 = IsWindowVisible(pHVar11);
  if (BVar16 == 0) {
    iVar6 = 5;
    pHVar11 = (HWND)DXUTGetHWND();
    ShowWindow(pHVar11,iVar6);
  }
  DXUTGetState();
  cVar4 = FUN_100792b0();
  if (cVar4 != '\0') {
    FUN_1007d520();
  }
  if (pvStack_1f8 != (void *)0x0) {
    crt::Delete(pvStack_1f8);
  }
  uVar9 = 0;
  DXUTGetState(0);
  FUN_10078a50(uVar9);
  FUN_1007ce50(0,0);
  uVar9 = 1;
  DXUTGetState(1);
  DXUTState::SetDeviceCreated(uVar9);
  return 0;
}

/* ---- 10080080 FUN_10080080  size=192  callers=1  [library] ----
 */
void FUN_10080080(void)

{
  char cVar1;
  int iVar2;
  HWND hWnd;
  undefined4 *puVar3;
  undefined4 *puVar4;
  tagRECT *lpRect;
  tagRECT local_a0;
  undefined4 local_90 [4];
  undefined4 local_80;
  undefined4 local_7c;
  undefined1 local_48 [72];
  
  lpRect = &local_a0;
  DXUTGetState();
  cVar1 = FUN_10078a90();
  if (cVar1 == '\0') {
    DXUTGetState();
    cVar1 = FUN_100796f0();
    if (cVar1 != '\0') {
      DXUTGetState();
      iVar2 = DXUTState::GetCurrentDeviceSettings();
      if (*(int *)(iVar2 + 0x30) != 0) {
        hWnd = (HWND)DXUTGetHWND();
        GetClientRect(hWnd,lpRect);
        DXUTGetState();
        iVar2 = DXUTState::GetCurrentDeviceSettings();
        if (local_a0.right == *(int *)(iVar2 + 0x10)) {
          DXUTGetState();
          iVar2 = DXUTState::GetCurrentDeviceSettings();
          if (local_a0.bottom == *(int *)(iVar2 + 0x14)) {
            return;
          }
        }
        puVar3 = (undefined4 *)FUN_1007d4a0(local_48);
        puVar4 = local_90;
        for (iVar2 = 0x12; iVar2 != 0; iVar2 = iVar2 + -1) {
          *puVar4 = *puVar3;
          puVar3 = puVar3 + 1;
          puVar4 = puVar4 + 1;
        }
        local_80 = 0;
        local_7c = 0;
        FUN_1007f5e0(local_90,0,0,0);
      }
    }
  }
  return;
}

/* ---- 10080140 FUN_10080140  size=353  callers=1  [library] ----
 */
void FUN_10080140(void)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_48 [18];
  
  DXUTGetState();
  cVar1 = FUN_100794b0();
  if (cVar1 != '\0') {
    DXUTGetState();
    cVar1 = FUN_10078a90();
    if (cVar1 == '\0') {
      DXUTGetState();
      cVar1 = FUN_100796f0();
      if (cVar1 != '\0') {
        DXUTGetState();
        iVar2 = DXUTState::GetCurrentDeviceSettings();
        if (*(int *)(iVar2 + 0x30) != 0) {
          uVar7 = 1;
          uVar3 = DXUTGetHWND(1);
          iVar2 = FUN_10077d70(uVar3,uVar7);
          DXUTGetState();
          iVar4 = FUN_10078550();
          if ((iVar2 != iVar4) && (iVar2 = FUN_1007ee80(iVar2,&local_94), -1 < iVar2)) {
            puVar5 = (undefined4 *)FUN_1007d4a0(&local_90);
            puVar6 = local_48;
            for (iVar2 = 0x12; iVar2 != 0; iVar2 = iVar2 + -1) {
              *puVar6 = *puVar5;
              puVar5 = puVar5 + 1;
              puVar6 = puVar6 + 1;
            }
            local_8c = 2;
            local_88 = 2;
            local_84 = 2;
            local_80 = 2;
            local_7c = 2;
            local_78 = 2;
            local_74 = 2;
            local_70 = 2;
            local_6c = 2;
            local_68 = 2;
            local_64 = 2;
            local_60 = 2;
            local_5c = 2;
            local_58 = 2;
            local_48[0] = local_94;
            local_90 = 1;
            iVar2 = FUN_1007f1b0(local_48,local_48,&local_90);
            if (-1 < iVar2) {
              iVar2 = FUN_1007f5e0(local_48,0,0,0);
              if (iVar2 == -0x7fffbffc) {
                uVar3 = 0;
                DXUTGetState(0);
                FUN_10079470(uVar3);
                return;
              }
              if (iVar2 < 0) {
                DXUTShutdown(0);
                FUN_1007ce50(0,0);
              }
            }
          }
        }
      }
    }
  }
  return;
}

/* ---- 100802b0 FUN_100802b0  size=441  callers=2  [library] ----
 */
int FUN_100802b0(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_48 [4];
  int local_38;
  int local_34;
  uint local_18;
  
  puVar1 = (undefined4 *)FUN_1007d4a0(&local_90);
  puVar5 = local_48;
  for (iVar4 = 0x12; iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar5 = *puVar1;
    puVar1 = puVar1 + 1;
    puVar5 = puVar5 + 1;
  }
  local_18 = (uint)(local_18 == 0);
  local_90 = 1;
  local_8c = 2;
  local_88 = 1;
  local_84 = 0;
  local_80 = 2;
  local_78 = 0;
  local_74 = 2;
  local_70 = 2;
  local_6c = 2;
  local_68 = 2;
  local_64 = 2;
  local_60 = 2;
  local_5c = 0;
  local_58 = 0;
  if (local_18 == 0) {
    DXUTGetState();
    iVar4 = FUN_10078650();
    DXUTGetState();
    iVar2 = FUN_100786d0();
  }
  else {
    DXUTGetState();
    iVar4 = FUN_10078750();
    DXUTGetState();
    iVar2 = FUN_100787d0();
  }
  if ((iVar4 == 0) || (iVar2 == 0)) {
    local_7c = 0;
  }
  else {
    local_7c = 2;
    local_38 = iVar4;
    local_34 = iVar2;
  }
  iVar4 = FUN_1007f1b0(local_48,local_48,&local_90);
  if (((-1 < iVar4) && (iVar4 = FUN_1007f5e0(local_48,0,0,0), iVar4 < 0)) && (iVar4 != -0x7fffbffc))
  {
    local_18 = (uint)(local_18 == 0);
    if (local_18 == 0) {
      DXUTGetState();
      iVar2 = FUN_10078650();
      DXUTGetState();
      iVar3 = FUN_100786d0();
    }
    else {
      DXUTGetState();
      iVar2 = FUN_10078750();
      DXUTGetState();
      iVar3 = FUN_100787d0();
    }
    if ((iVar2 == 0) || (iVar3 == 0)) {
      local_7c = 0;
    }
    else {
      local_7c = 2;
      local_38 = iVar2;
      local_34 = iVar3;
    }
    FUN_1007f1b0(local_48,local_48,&local_90);
    iVar2 = FUN_1007f5e0(local_48,0,0,0);
    if (iVar2 < 0) {
      DXUTShutdown(0);
    }
  }
  return iVar4;
}

/* ---- 10080470 FUN_10080470  size=270  callers=1  [library] ----
 */
int FUN_10080470(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  int local_48 [18];
  
  piVar1 = (int *)FUN_1007d4a0(&local_90);
  piVar4 = local_48;
  for (iVar3 = 0x12; iVar3 != 0; iVar3 = iVar3 + -1) {
    *piVar4 = *piVar1;
    piVar1 = piVar1 + 1;
    piVar4 = piVar4 + 1;
  }
  if (local_48[1] == 1) {
    local_48[1] = 2;
  }
  else if (local_48[1] == 2) {
    local_48[1] = 1;
  }
  local_90 = 1;
  local_8c = 1;
  local_88 = 2;
  local_84 = 2;
  local_80 = 2;
  local_7c = 2;
  local_78 = 2;
  local_74 = 2;
  local_70 = 2;
  local_6c = 2;
  local_68 = 2;
  local_64 = 2;
  local_60 = 2;
  local_5c = 2;
  local_58 = 2;
  iVar3 = FUN_1007f1b0(local_48,local_48,&local_90);
  if (((-1 < iVar3) && (iVar3 = FUN_1007f5e0(local_48,0,0,0), iVar3 < 0)) && (iVar3 != -0x7fffbffc))
  {
    if (local_48[1] == 1) {
      local_48[1] = 2;
    }
    else if (local_48[1] == 2) {
      local_48[1] = 1;
    }
    FUN_1007f1b0(local_48,local_48,&local_90);
    iVar2 = FUN_1007f5e0(local_48,0,0,0);
    if (iVar2 < 0) {
      DXUTShutdown(0);
    }
  }
  return iVar3;
}

/* ---- 10080580 FUN_10080580  size=924  callers=1  [library] ----
 */
void FUN_10080580(void)

{
  char cVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  code *pcVar7;
  int iVar8;
  undefined4 *puVar9;
  float10 fVar10;
  float10 fVar11;
  double dVar12;
  float fStack_ec;
  double dStack_e8;
  int iStack_dc;
  undefined4 uStack_d4;
  undefined4 uStack_d0;
  undefined4 uStack_cc;
  undefined4 uStack_c8;
  undefined4 uStack_c4;
  undefined4 uStack_c0;
  undefined4 uStack_bc;
  undefined4 uStack_b8;
  undefined4 uStack_b4;
  undefined4 uStack_b0;
  undefined4 uStack_ac;
  undefined4 uStack_a8;
  undefined4 uStack_a4;
  undefined4 uStack_a0;
  undefined4 uStack_9c;
  undefined4 auStack_98 [37];
  
  piVar2 = (int *)DXUTGetD3DDevice();
  if (piVar2 == (int *)0x0) {
    return;
  }
  DXUTGetState();
  cVar1 = FUN_10079d30();
  if ((cVar1 != '\0') || (cVar1 = FUN_1007d310(), cVar1 != '\0')) {
    Sleep(100);
  }
  DXUTGetState();
  cVar1 = FUN_10079af0();
  if (cVar1 == '\0') {
    Sleep(0x14);
  }
  DXUTGetState();
  cVar1 = FUN_10079d30();
  if (cVar1 != '\0') {
    DXUTGetState();
    cVar1 = FUN_10079b70();
    if (cVar1 == '\0') {
      iVar3 = (**(code **)(*piVar2 + 0xc))();
      if (iVar3 < 0) {
        if (iVar3 == -0x7789f798) {
LAB_10080733:
          Sleep(0x32);
          return;
        }
        cVar1 = DXUTIsWindowed();
        if (cVar1 != '\0') {
          piVar4 = (int *)DXUTGetD3DObject();
          DXUTGetState();
          iVar3 = DXUTState::GetCurrentDeviceSettings();
          (**(code **)(*piVar4 + 0x20))();
          if (*(int *)(iVar3 + 8) != iStack_dc) {
            uStack_d4 = 1;
            uStack_d0 = 1;
            uStack_cc = 1;
            uStack_c8 = 1;
            uStack_c4 = 2;
            uStack_c0 = 2;
            uStack_bc = 2;
            uStack_b8 = 2;
            uStack_b4 = 2;
            uStack_b0 = 2;
            uStack_ac = 2;
            uStack_a8 = 2;
            uStack_a4 = 2;
            uStack_a0 = 2;
            uStack_9c = 2;
            puVar5 = (undefined4 *)FUN_1007d4a0();
            puVar9 = auStack_98;
            for (iVar3 = 0x12; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar9 = *puVar5;
              puVar5 = puVar5 + 1;
              puVar9 = puVar9 + 1;
            }
            iVar3 = FUN_1007f1b0(auStack_98,auStack_98,&uStack_d4);
            if (iVar3 < 0) {
              DXUTDisplayErrorMessage();
              DXUTShutdown(0);
            }
            iVar3 = FUN_1007f5e0(auStack_98,0,0,0);
            if (-1 < iVar3) {
              return;
            }
            iVar3 = FUN_100802b0();
            if (-1 < iVar3) {
              return;
            }
            DXUTShutdown();
            return;
          }
        }
        iVar3 = FUN_1007e750();
        if (iVar3 < 0) {
          if (iVar3 == -0x7789f798) goto LAB_10080733;
          if ((iVar3 == -0x7ffbf6f8) || (iVar3 == -0x7ffbf6fd)) {
            DXUTDisplayErrorMessage();
            DXUTShutdown(0);
            return;
          }
          DXUTGetState();
          uVar6 = DXUTState::GetCurrentDeviceSettings();
          iVar3 = FUN_1007f5e0(uVar6,0,1,0);
          if (iVar3 < 0) goto LAB_100808f2;
        }
      }
      DXUTGetState();
      FUN_10079cf0();
    }
  }
  DXUTGetGlobalTimer();
  fVar10 = (float10)FUN_10093020();
  DXUTGetGlobalTimer();
  fVar11 = (float10)FUN_10093080();
  fStack_ec = (float)fVar11;
  DXUTGetState();
  cVar1 = FUN_10079330();
  if (cVar1 != '\0') {
    DXUTGetState();
    fVar11 = (float10)FUN_100793b0();
    fStack_ec = (float)fVar11;
    fVar10 = (float10)DXUTGetTime();
    fVar10 = fVar10 + (float10)fStack_ec;
  }
  dStack_e8 = (double)fVar10;
  dVar12 = dStack_e8;
  DXUTGetState(dStack_e8);
  FUN_10078ad0(dVar12);
  DXUTGetState();
  FUN_10078b60();
  FUN_1007cef0();
  FUN_1007ed90();
  DXUTGetState();
  pcVar7 = (code *)FUN_1007a9b0();
  if (pcVar7 != (code *)0x0) {
    DXUTGetState();
    uVar6 = FUN_1007aef0();
    (*pcVar7)(piVar2,dStack_e8,fStack_ec,uVar6);
    piVar2 = (int *)DXUTGetD3DDevice();
    if (piVar2 == (int *)0x0) {
      return;
    }
  }
  DXUTGetState();
  cVar1 = FUN_10079b70();
  if (cVar1 == '\0') {
    DXUTGetState();
    pcVar7 = (code *)FUN_1007aa30();
    if (pcVar7 != (code *)0x0) {
      DXUTGetState();
      uVar6 = FUN_1007af70();
      (*pcVar7)(piVar2,dStack_e8,fStack_ec,uVar6);
      piVar2 = (int *)DXUTGetD3DDevice();
      if (piVar2 == (int *)0x0) {
        return;
      }
    }
    iVar3 = (**(code **)(*piVar2 + 0x44))(piVar2,0,0,0,0);
    if ((iVar3 < 0) && ((iVar3 == -0x7789f798 || (iVar3 == -0x7789f7d9)))) {
      DXUTGetState();
      FUN_10079cf0();
    }
  }
  DXUTGetState();
  iVar3 = FUN_10078e30();
  DXUTGetState();
  FUN_10078df0();
  DXUTGetState();
  iVar8 = FUN_1007a630();
  if (iVar8 == 0) {
    return;
  }
  DXUTGetState();
  iVar8 = FUN_1007a630();
  if (iVar3 + 1 <= iVar8) {
    return;
  }
LAB_100808f2:
  DXUTShutdown();
  return;
}

/* ---- 10080920 FUN_10080920  size=2235  callers=0  [library] ----
 * strings: 'Direct3DWindowClass'
 */
/* WARNING: Type propagation algorithm not settling */

LRESULT FUN_10080920(HWND param_1,uint param_2,uint param_3,uint param_4)

{
  undefined1 uVar1;
  char cVar2;
  int iVar3;
  code *pcVar4;
  undefined1 *puVar5;
  HWND hWnd;
  HMENU hMenu;
  int *piVar6;
  LRESULT LVar7;
  byte bVar8;
  int iVar9;
  float10 fVar10;
  LPRECT lpRect;
  undefined8 uVar11;
  int local_1c;
  uint uStack_18;
  uint uStack_14;
  tagRECT tStack_10;
  
  if ((param_2 == 0x100) || (param_2 == 0x104)) {
    uVar1 = 1;
LAB_1008095b:
    DXUTGetState();
    iVar3 = FUN_1007b170();
    *(undefined1 *)(iVar3 + (param_3 & 0xff)) = uVar1;
    DXUTGetState();
    pcVar4 = (code *)FUN_1007aab0();
    if (pcVar4 != (code *)0x0) {
      DXUTGetState();
      FUN_1007aff0();
      (*pcVar4)(param_3,uVar1,param_4 >> 0x1d & 0xffffff01);
    }
  }
  else if ((param_2 == 0x101) || (param_2 == 0x105)) {
    uVar1 = 0;
    goto LAB_1008095b;
  }
  if ((((((param_2 == 0x201) || (param_2 == 0x202)) || (param_2 == 0x203)) ||
       (((param_2 == 0x207 || (param_2 == 0x208)) ||
        ((param_2 == 0x209 || ((param_2 == 0x204 || (param_2 == 0x205)))))))) || (param_2 == 0x206))
     || (param_2 == 0x20a)) {
LAB_10080a22:
    iVar3 = (int)(short)(param_4 >> 0x10);
    iVar9 = (int)(short)param_4;
    if (param_2 == 0x20a) {
      tStack_10.top = iVar3;
      tStack_10.left = (int)(short)param_4;
      ScreenToClient(param_1,(LPPOINT)&tStack_10);
      iVar3 = tStack_10.top;
      iVar9 = tStack_10.left;
    }
    local_1c = 0;
    if (param_2 == 0x20a) {
      local_1c = (int)(short)(param_3 >> 0x10);
    }
    bVar8 = (byte)((ushort)param_3 >> 1);
    uStack_14 = CONCAT31(uStack_14._1_3_,(char)param_3) & 0xffffff01;
    tStack_10._0_8_ = CONCAT71(tStack_10._1_7_,bVar8) & 0xffffffffffffff01;
    uStack_18 = CONCAT31(uStack_18._1_3_,(char)((ushort)param_3 >> 4)) & 0xffffff01;
    DXUTGetState();
    puVar5 = (undefined1 *)FUN_1007b1b0();
    *puVar5 = (undefined1)uStack_14;
    puVar5[1] = (undefined1)uStack_18;
    puVar5[2] = bVar8 & 1;
    puVar5[3] = 0;
    puVar5[4] = 0;
    DXUTGetState();
    pcVar4 = (code *)FUN_1007ab30();
    if (pcVar4 != (code *)0x0) {
      DXUTGetState();
      FUN_1007b070();
      (*pcVar4)(uStack_14,tStack_10.left,uStack_18,0,0,local_1c,iVar9,iVar3);
    }
  }
  else {
    DXUTGetState();
    cVar2 = FUN_10079db0();
    if ((cVar2 != '\0') && (param_2 == 0x200)) goto LAB_10080a22;
  }
  if (0x104 < param_2) {
    if (0x212 < param_2) {
      if (param_2 == 0x218) {
        if (param_3 == 0) {
          return 1;
        }
        if (param_3 == 7) {
          DXUTGetGlobalTimer();
          FUN_10092e80();
          uVar11 = 0;
          DXUTGetState(0);
          FUN_10078c60(uVar11);
          return 1;
        }
      }
      else if (param_2 == 0x231) {
        FUN_1007ce50(1);
        DXUTGetState();
        FUN_10079e70();
      }
      else if (param_2 == 0x232) {
        FUN_1007ce50(0);
        FUN_10080080();
        FUN_10080140();
        DXUTGetState();
        FUN_10079e70();
      }
      goto switchD_10080b1d_caseD_3;
    }
    if (param_2 != 0x212) {
      if (param_2 < 0x201) {
        if (param_2 == 0x200) {
          cVar2 = FUN_1007d310();
          if (((cVar2 == '\0') && (cVar2 = DXUTIsWindowed(), cVar2 == '\0')) &&
             (piVar6 = (int *)DXUTGetD3DDevice(), piVar6 != (int *)0x0)) {
            GetCursorPos((LPPOINT)&tStack_10);
            (**(code **)(*piVar6 + 0x2c))(piVar6,tStack_10.left,tStack_10.top);
          }
        }
        else if (param_2 == 0x112) {
          if (param_3 < 0xf031) {
            if ((param_3 != 0xf030) && ((param_3 != 0xf000 && (param_3 != 0xf010))))
            goto switchD_10080b1d_caseD_3;
          }
          else if ((param_3 != 0xf100) && (param_3 != 0xf170)) goto switchD_10080b1d_caseD_3;
          cVar2 = DXUTIsWindowed();
          if (cVar2 == '\0') {
            return 0;
          }
        }
        else if (param_2 == 0x120) {
          return 0x10000;
        }
      }
      else if (param_2 == 0x211) {
        FUN_1007ce50(1);
      }
      goto switchD_10080b1d_caseD_3;
    }
    goto LAB_100810f1;
  }
  if (param_2 == 0x104) {
    DXUTGetState();
    cVar2 = FUN_10079130();
    if (((cVar2 != '\0') && (param_3 == 0xd)) && ((param_4 & 0x20000000) != 0)) {
      FUN_1007ce50(1,1);
      FUN_100802b0();
      FUN_1007ce50(0,0);
      return 0;
    }
    goto switchD_10080b1d_caseD_3;
  }
  switch(param_2) {
  case 2:
    PostQuitMessage(0);
    break;
  case 5:
    if (param_3 == 1) {
      DXUTGetState();
      cVar2 = FUN_10079230();
      if ((cVar2 != '\0') && (cVar2 = DXUTIsWindowed(), cVar2 == '\0')) {
        ClipCursor((RECT *)0x0);
      }
      FUN_1007ce50(1);
      DXUTGetState();
      FUN_100788d0();
      DXUTGetState();
      FUN_10078950();
    }
    else {
      lpRect = &tStack_10;
      hWnd = (HWND)DXUTGetHWND();
      GetClientRect(hWnd,lpRect);
      if ((tStack_10.top != 0) || (tStack_10.bottom != 0)) {
        if (param_3 == 2) {
          DXUTGetState();
          cVar2 = FUN_10078910();
          if (cVar2 != '\0') {
            FUN_1007ce50(0);
          }
          DXUTGetState();
          FUN_100788d0();
        }
        else {
          if (param_3 != 0) break;
          DXUTGetState();
          cVar2 = FUN_10078990();
          if (cVar2 == '\0') {
            DXUTGetState();
            cVar2 = FUN_10078910();
            if (cVar2 == '\0') {
              DXUTGetState();
              cVar2 = FUN_10079eb0();
              if (cVar2 == '\0') {
                FUN_10080080();
                FUN_10080140();
              }
            }
            else {
              FUN_1007ce50(0);
              DXUTGetState();
              FUN_100788d0();
              FUN_10080080();
              FUN_10080140();
            }
            break;
          }
        }
        DXUTGetState();
        FUN_10078950();
        FUN_10080080();
        FUN_10080140();
      }
    }
    break;
  case 0xf:
    piVar6 = (int *)DXUTGetD3DDevice();
    if ((piVar6 != (int *)0x0) && (cVar2 = FUN_1007d310(), cVar2 != '\0')) {
      DXUTGetState();
      cVar2 = DXUTState::GetDeviceObjectsCreated();
      if (cVar2 != '\0') {
        DXUTGetState();
        cVar2 = DXUTState::GetDeviceObjectsReset();
        if (cVar2 != '\0') {
          fVar10 = (float10)DXUTGetTime();
          tStack_10._0_8_ = (BADTYPE)fVar10;
          fVar10 = (float10)FUN_1007d2d0();
          DXUTGetState();
          pcVar4 = (code *)FUN_1007aa30();
          if (pcVar4 != (code *)0x0) {
            DXUTGetState();
            FUN_1007af70();
            (*pcVar4)(piVar6,tStack_10._0_8_,(float)fVar10);
          }
          iVar3 = (**(code **)(*piVar6 + 0x44))(piVar6,0,0,0);
          if (iVar3 == -0x7789f798) {
            DXUTGetState();
            FUN_10079cf0();
          }
          else if (iVar3 == -0x7789f7d9) {
            DXUTGetState();
            FUN_10079cf0();
          }
        }
      }
    }
    break;
  case 0x10:
    hMenu = GetMenu(param_1);
    if (hMenu != (HMENU)0x0) {
      DestroyMenu(hMenu);
    }
    DestroyWindow(param_1);
    UnregisterClassA("Direct3DWindowClass",(HINSTANCE)0x0);
    DXUTGetState();
    FUN_10078390();
    DXUTGetState();
    FUN_10078410();
    DXUTGetState();
    FUN_10078490();
    return 0;
  case 0x1c:
    if (param_3 == 1) {
      DXUTGetState();
      cVar2 = FUN_10079af0();
      if (cVar2 == '\0') {
        DXUTGetState();
        FUN_10079ab0();
        cVar2 = DXUTIsWindowed();
        if (cVar2 == '\0') {
          DXUTGetState();
          cVar2 = FUN_100792b0();
          if (cVar2 != '\0') {
            FUN_1007d520();
          }
        }
        DXUTGetState();
        cVar2 = FUN_10078a10();
        if (cVar2 != '\0') {
          FUN_1007ce50(0);
          DXUTGetState();
          FUN_100789d0();
        }
        cVar2 = DXUTIsWindowed();
        if (cVar2 == '\0') {
          DXUTGetState();
          FUN_10078ef0();
          DXUTAllowShortcutKeys();
        }
        else {
          DXUTGetState();
          FUN_10078f70();
          DXUTAllowShortcutKeys();
        }
      }
    }
    else if (param_3 == 0) {
      DXUTGetState();
      cVar2 = FUN_10079af0();
      if (cVar2 != '\0') {
        DXUTGetState();
        FUN_10079ab0();
        cVar2 = DXUTIsWindowed();
        if (cVar2 == '\0') {
          ClipCursor((RECT *)0x0);
          FUN_1007ce50(1);
          DXUTGetState();
          FUN_100789d0();
        }
        DXUTAllowShortcutKeys();
      }
    }
    break;
  case 0x24:
    *(undefined4 *)(param_4 + 0x18) = 200;
    *(undefined4 *)(param_4 + 0x1c) = 200;
    break;
  case 0x84:
    cVar2 = DXUTIsWindowed();
    if (cVar2 == '\0') {
      return 1;
    }
    break;
  case 0x100:
    DXUTGetState();
    cVar2 = FUN_10079130();
    if (cVar2 == '\0') break;
    switch(param_3) {
    case 0x1b:
      SendMessageA(param_1,0x10,0,0);
    case 0x13:
      cVar2 = FUN_1007d330();
      if (cVar2 == '\0') {
        FUN_1007ce50(1);
      }
      else {
LAB_100810f1:
        FUN_1007ce50(0);
      }
      break;
    case 0x72:
      FUN_1007ce50(1);
      FUN_10080470();
      FUN_1007ce50(0);
      break;
    case 0x77:
      DXUTGetState();
      FUN_10079430();
      DXUTGetState();
      FUN_100793f0();
      piVar6 = (int *)DXUTGetD3DDevice();
      if (piVar6 != (int *)0x0) {
        (**(code **)(*piVar6 + 0xe4))();
      }
    }
  }
switchD_10080b1d_caseD_3:
  DXUTGetState();
  iVar3 = FUN_100785d0();
  if ((iVar3 == 0) && (((param_2 == 0x104 || (param_2 == 0x105)) && (param_3 == 0x79)))) {
    return 0;
  }
  LVar7 = DefWindowProcW(param_1,param_2,param_3,param_4);
  return LVar7;
}

/* ---- 10081380 FUN_10081380  size=792  callers=3  [library] ----
 * strings: 'Direct3DWindowClass'; 'Direct3DWindowClass'
 */
uint FUN_10081380(LPCSTR param_1,HMODULE param_2,HICON param_3,HMENU param_4,int param_5,int param_6
                 )

{
  char cVar1;
  ATOM AVar2;
  uint uVar3;
  int iVar4;
  char *pcVar5;
  HWND pHVar6;
  int yBottom;
  LPCSTR pCVar7;
  int xRight;
  HINSTANCE pHVar8;
  HWND pHVar9;
  undefined4 uVar10;
  tagRECT local_13c;
  WNDCLASSA local_12c;
  CHAR local_104 [260];
  
  DXUTGetState();
  cVar1 = FUN_100798f0();
  if (cVar1 != '\0') {
    return 0x80004005;
  }
  uVar10 = 1;
  DXUTGetState(1);
  FUN_100797b0(uVar10);
  DXUTGetState();
  cVar1 = FUN_100795f0();
  if (cVar1 == '\0') {
    DXUTGetState();
    cVar1 = FUN_10079770();
    if (cVar1 != '\0') {
      return 0x80004005;
    }
    uVar3 = FUN_1007ef80(1,1,1);
    if ((int)uVar3 < 0) {
      return uVar3;
    }
  }
  iVar4 = FUN_1007d210();
  if (iVar4 == 0) {
    if (param_2 == (HINSTANCE)0x0) {
      param_2 = GetModuleHandleA((LPCSTR)0x0);
    }
    pHVar8 = param_2;
    DXUTGetState(param_2);
    FUN_10078be0(pHVar8);
    GetModuleFileNameA((HMODULE)0x0,local_104,0x104);
    if (param_3 == (HICON)0x0) {
      param_3 = ExtractIconA(param_2,local_104,0);
    }
    local_12c.style = 8;
    local_12c.lpfnWndProc = FUN_10080920;
    local_12c.cbClsExtra = 0;
    local_12c.cbWndExtra = 0;
    local_12c.hInstance = param_2;
    local_12c.hIcon = param_3;
    local_12c.hCursor = LoadCursorA((HINSTANCE)0x0,(LPCSTR)0x7f00);
    local_12c.hbrBackground = GetStockObject(4);
    local_12c.lpszMenuName = (LPCSTR)0x0;
    local_12c.lpszClassName = "Direct3DWindowClass";
    AVar2 = RegisterClassA(&local_12c);
    if ((AVar2 != 0) || (uVar3 = GetLastError(), uVar3 == 0x582)) {
      DXUTGetState();
      iVar4 = FUN_1007a0b0();
      if (iVar4 != -1) {
        DXUTGetState();
        param_5 = FUN_1007a0b0();
      }
      DXUTGetState();
      iVar4 = FUN_1007a130();
      if (iVar4 != -1) {
        DXUTGetState();
        param_6 = FUN_1007a130();
      }
      uVar10 = 0;
      DXUTGetState(0);
      FUN_100794f0(uVar10);
      if ((param_5 == -0x80000000) && (param_6 == -0x80000000)) {
        uVar10 = 1;
        DXUTGetState(1);
        FUN_100794f0(uVar10);
      }
      xRight = 0x280;
      yBottom = 0x1e0;
      DXUTGetState();
      iVar4 = FUN_1007a1b0();
      if (iVar4 != 0) {
        DXUTGetState();
        xRight = FUN_1007a1b0();
      }
      DXUTGetState();
      iVar4 = FUN_1007a230();
      if (iVar4 != 0) {
        DXUTGetState();
        yBottom = FUN_1007a230();
      }
      SetRect(&local_13c,0,0,xRight,yBottom);
      AdjustWindowRect(&local_13c,0xcf0000,(uint)(param_4 != (HMENU)0x0));
      iVar4 = 0x100;
      DXUTGetState();
      pcVar5 = (char *)DXUTState::GetWindowTitle();
      pCVar7 = param_1;
      do {
        if (*pCVar7 == '\0') {
          if (iVar4 != 0) goto LAB_100815fc;
          break;
        }
        *pcVar5 = *pCVar7;
        pcVar5 = pcVar5 + 1;
        pCVar7 = pCVar7 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
      pcVar5 = pcVar5 + -1;
LAB_100815fc:
      *pcVar5 = '\0';
      pHVar6 = CreateWindowExA(0,"Direct3DWindowClass",param_1,0xcf0000,param_5,param_6,
                               local_13c.right - local_13c.left,local_13c.bottom - local_13c.top,
                               (HWND)0x0,param_4,param_2,(LPVOID)0x0);
      if (pHVar6 != (HWND)0x0) {
        uVar10 = 1;
        DXUTGetState(1);
        FUN_10079630(uVar10);
        pHVar9 = pHVar6;
        DXUTGetState(pHVar6);
        FUN_10078390(pHVar9);
        pHVar9 = pHVar6;
        DXUTGetState(pHVar6);
        FUN_10078410(pHVar9);
        DXUTGetState(pHVar6);
        FUN_10078490(pHVar6);
        goto LAB_1008168d;
      }
      uVar3 = GetLastError();
    }
    if (0 < (int)uVar3) {
      return uVar3 & 0xffff | 0x80070000;
    }
  }
  else {
LAB_1008168d:
    uVar3 = 0;
  }
  return uVar3;
}

/* ---- 100816b6 FUN_100816b6  size=306  callers=0  [library] ----
 */
uint FUN_100816b6(HWND param_1,int param_2,int param_3,char param_4)

{
  char cVar1;
  LONG LVar2;
  DWORD DVar3;
  uint uVar4;
  LPSTR lpString;
  undefined4 uVar5;
  
  uVar5 = 1;
  DXUTGetState(1);
  FUN_100797b0(uVar5);
  if (((param_1 == (HWND)0x0) || (param_2 == 0)) || (param_3 == 0)) {
    return 0x80070057;
  }
  if (param_4 != '\0') {
    LVar2 = SetWindowLongW(param_1,-4,0x10080920);
    DVar3 = GetLastError();
    if (LVar2 == 0) {
      if ((int)DVar3 < 1) {
        return DVar3;
      }
      return DVar3 & 0xffff | 0x80070000;
    }
  }
  DXUTGetState();
  cVar1 = FUN_100795f0();
  if (cVar1 == '\0') {
    DXUTGetState();
    cVar1 = FUN_10079770();
    if (cVar1 != '\0') {
      return 0x80004005;
    }
    uVar4 = FUN_1007ef80(1,1,1);
    if ((int)uVar4 < 0) {
      return uVar4;
    }
  }
  DXUTGetState();
  lpString = (LPSTR)DXUTState::GetWindowTitle();
  GetWindowTextA(param_1,lpString,0xff);
  lpString[0xff] = '\0';
  LVar2 = GetWindowLongA(param_1,-6);
  DXUTGetState(LVar2);
  FUN_10078be0(LVar2);
  uVar5 = 0;
  DXUTGetState(0);
  FUN_100794f0(uVar5);
  uVar5 = 1;
  DXUTGetState(1);
  FUN_10079630(uVar5);
  DXUTGetState(param_1);
  FUN_10078390(param_1);
  DXUTGetState(param_2);
  FUN_10078410(param_2);
  DXUTGetState(param_3);
  FUN_10078490(param_3);
  return 0;
}

/* ---- 100817f0 FUN_100817f0  size=730  callers=1  [library] ----
 * strings: 'Direct3D Window'
 */
uint FUN_100817f0(undefined4 param_1,byte param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,undefined4 param_7)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48 [5];
  undefined4 local_34;
  uint local_18;
  
  DXUTGetState();
  cVar1 = FUN_100798f0();
  if (cVar1 != '\0') {
    return 0x80004005;
  }
  DXUTGetState(param_5);
  FUN_1007a670(param_5);
  DXUTGetState(param_6);
  FUN_1007a6f0(param_6);
  uVar5 = param_7;
  DXUTGetState(param_7);
  FUN_1007abb0(uVar5);
  DXUTGetState(param_7);
  FUN_1007ac30(param_7);
  uVar5 = 1;
  DXUTGetState(1);
  FUN_10079830(uVar5);
  DXUTGetState();
  cVar1 = FUN_10079670();
  if (cVar1 == '\0') {
    DXUTGetState();
    cVar1 = FUN_100797f0();
    if (cVar1 != '\0') {
      return 0x80004005;
    }
    uVar2 = FUN_10081380("Direct3D Window",0,0,0,0x80000000,0x80000000);
    if ((int)uVar2 < 0) {
      return uVar2;
    }
  }
  FUN_1007de70(1);
  puVar4 = local_48;
  for (iVar3 = 0x12; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar4 = 0;
    puVar4 = puVar4 + 1;
  }
  local_18 = (uint)param_2;
  local_48[0] = param_1;
  local_84 = 1;
  local_80 = 0;
  local_7c = 1;
  local_78 = 0;
  local_74 = 0;
  local_70 = 2;
  local_6c = 0;
  local_68 = 0;
  local_64 = 0;
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_4c = 0;
  local_48[4] = param_3;
  local_34 = param_4;
  DXUTGetState();
  iVar3 = FUN_1007a1b0();
  if (iVar3 != 0) {
    DXUTGetState();
    local_48[4] = FUN_1007a1b0();
  }
  DXUTGetState();
  iVar3 = FUN_1007a230();
  if (iVar3 != 0) {
    DXUTGetState();
    local_34 = FUN_1007a230();
  }
  DXUTGetState();
  iVar3 = FUN_10079f30();
  if (iVar3 != -1) {
    DXUTGetState();
    local_48[0] = FUN_10079f30();
  }
  DXUTGetState();
  cVar1 = FUN_1007a030();
  if (cVar1 != '\0') {
    local_18 = 0;
    DXUTGetState();
    iVar3 = FUN_1007a1b0();
    if (iVar3 == 0) {
      DXUTGetState();
      iVar3 = FUN_1007a230();
      if (iVar3 == 0) {
        local_70 = 0;
      }
    }
  }
  DXUTGetState();
  cVar1 = FUN_10079fb0();
  if (cVar1 != '\0') {
    local_18 = 1;
  }
  DXUTGetState();
  cVar1 = FUN_1007a2b0();
  if (cVar1 != '\0') {
    local_48[1] = 1;
    local_80 = 1;
  }
  DXUTGetState();
  cVar1 = FUN_1007a330();
  if (cVar1 != '\0') {
    local_48[1] = 2;
    local_80 = 1;
  }
  DXUTGetState();
  cVar1 = FUN_1007a3b0();
  if (cVar1 == '\0') {
    DXUTGetState();
    cVar1 = FUN_1007a430();
    if (cVar1 == '\0') {
      DXUTGetState();
      cVar1 = FUN_1007a4b0();
      if (cVar1 == '\0') goto LAB_10081a76;
      local_48[3] = 0x20;
    }
    else {
      local_48[3] = 0x40;
    }
  }
  else {
    local_48[3] = 0x50;
  }
  local_74 = 1;
LAB_10081a76:
  uVar2 = FUN_1007f1b0(local_48,local_48,&local_84);
  if (-1 < (int)uVar2) {
    uVar2 = FUN_1007f5e0(local_48,0,0,1);
    return uVar2 & (-1 < (int)uVar2) - 1;
  }
  DXUTDisplayErrorMessage(uVar2);
  return uVar2;
}

/* ---- 10081ad0 FUN_10081ad0  size=360  callers=0  [library] ----
 * strings: 'Direct3D Window'
 */
uint FUN_10081ad0(int *param_1)

{
  char cVar1;
  uint uVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 unaff_ESI;
  undefined4 *puVar5;
  undefined4 uVar6;
  int *piVar7;
  int *piVar8;
  int local_14;
  int *apiStack_10 [4];
  
  if (param_1 == (int *)0x0) {
    return 0x80070057;
  }
  DXUTGetState();
  cVar1 = FUN_100798f0();
  if (cVar1 != '\0') {
    return 0x80004005;
  }
  DXUTGetState();
  FUN_10079830();
  DXUTGetState();
  cVar1 = FUN_10079670();
  if (cVar1 == '\0') {
    DXUTGetState();
    cVar1 = FUN_100797f0();
    if (cVar1 != '\0') {
      return 0x80004005;
    }
    uVar2 = FUN_10081380("Direct3D Window",0,0,0);
    if ((int)uVar2 < 0) {
      return uVar2;
    }
  }
  puVar3 = crt::New(0x48);
  if (puVar3 != (undefined4 *)0x0) {
    puVar5 = puVar3;
    for (iVar4 = 0x12; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = 0;
      puVar5 = puVar5 + 1;
    }
    piVar7 = &local_14;
    uVar6 = 0;
    local_14 = 0;
    iVar4 = (**(code **)(*param_1 + 0x48))(param_1,0,0);
    piVar8 = piVar7;
    if (-1 < iVar4) {
      apiStack_10[0] = (int *)0x0;
      iVar4 = (**(code **)(*piVar7 + 0x2c))(piVar7,&DAT_100edf04,apiStack_10);
      if ((-1 < iVar4) &&
         ((**(code **)(*apiStack_10[0] + 0x24))(apiStack_10[0],puVar3 + 4),
         apiStack_10[0] != (int *)0x0)) {
        (**(code **)(*apiStack_10[0] + 8))(apiStack_10[0]);
        apiStack_10[0] = (int *)0x0;
      }
      piVar8 = (int *)0x0;
      if (piVar7 != (int *)0x0) {
        (**(code **)(*piVar7 + 8))(piVar7);
        piVar8 = (int *)0x0;
      }
    }
    (**(code **)(*param_1 + 0x24))(param_1,&stack0xffffffdc);
    *puVar3 = uVar6;
    puVar3[1] = piVar8;
    FUN_1007e6d0(*puVar3,piVar8,puVar3[6],puVar3[0xc],puVar3 + 2);
    puVar3[3] = unaff_ESI;
    uVar2 = FUN_1007f5e0(puVar3,param_1,0,0);
    return uVar2 & (-1 < (int)uVar2) - 1;
  }
  return 0x8007000e;
}

/* ---- 10081c40 FUN_10081c40  size=246  callers=0  [library] ----
 * strings: 'Direct3D Window'
 */
uint FUN_10081c40(undefined4 param_1,char param_2,undefined4 param_3)

{
  char cVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  uVar3 = 1;
  DXUTGetState(1);
  FUN_10079830(uVar3);
  DXUTGetState();
  cVar1 = FUN_10079670();
  if (cVar1 == '\0') {
    DXUTGetState();
    cVar1 = FUN_100797f0();
    if (cVar1 != '\0') {
      return 0x80004005;
    }
    uVar2 = FUN_10081380("Direct3D Window",0,0,0,0x80000000,0x80000000);
    if ((int)uVar2 < 0) {
      return uVar2;
    }
  }
  if (param_2 == '\0') {
    local_3c = 2;
    local_38 = 2;
    local_34 = 2;
    local_30 = 2;
    local_2c = 2;
    local_28 = 2;
    local_24 = 2;
    local_20 = 2;
    local_1c = 2;
    local_18 = 2;
    local_14 = 2;
    local_10 = 2;
    local_c = 2;
    local_8 = 2;
    local_4 = 2;
    uVar2 = FUN_1007f1b0(param_1,param_1,&local_3c);
    if ((int)uVar2 < 0) {
      DXUTDisplayErrorMessage(uVar2);
      return uVar2;
    }
  }
  uVar2 = FUN_1007f5e0(param_1,0,0,param_3);
  return uVar2 & (-1 < (int)uVar2) - 1;
}

/* ---- 10081d40 FUN_10081d40  size=580  callers=0  [library] ----
 */
int FUN_10081d40(HACCEL param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  HWND hWnd;
  BOOL BVar4;
  undefined4 uVar5;
  tagMSG local_1c;
  
  DXUTGetState();
  cVar1 = FUN_100798f0();
  if (cVar1 == '\0') {
    DXUTGetState();
    cVar1 = FUN_10079970();
    if (cVar1 == '\0') {
      uVar5 = 1;
      DXUTGetState(1);
      FUN_10079930(uVar5);
      DXUTGetState();
      cVar1 = FUN_100796f0();
      if (cVar1 == '\0') {
        DXUTGetState();
        cVar1 = FUN_10079870();
        if (cVar1 != '\0') {
          DXUTGetState();
          iVar2 = FUN_10079570();
          if (iVar2 != 0) {
            DXUTGetState();
            iVar2 = FUN_10079570();
            if (iVar2 != 0xb) {
              return -0x7fffbffb;
            }
          }
          uVar5 = 1;
          DXUTGetState(1);
          DXUTState::SetExitCode(uVar5);
          return -0x7fffbffb;
        }
        iVar2 = FUN_100817f0(0,1,0x280,0x1e0,0,0,0);
        if (iVar2 < 0) {
          DXUTGetState();
          iVar3 = FUN_10079570();
          if (iVar3 != 0) {
            DXUTGetState();
            iVar3 = FUN_10079570();
            if (iVar3 != 0xb) {
              return iVar2;
            }
          }
          uVar5 = 1;
          DXUTGetState(1);
          DXUTState::SetExitCode(uVar5);
          return iVar2;
        }
      }
      hWnd = (HWND)DXUTGetHWND();
      DXUTGetState();
      cVar1 = FUN_100795f0();
      if (cVar1 != '\0') {
        DXUTGetState();
        cVar1 = FUN_10079670();
        if (cVar1 != '\0') {
          DXUTGetState();
          cVar1 = FUN_100796f0();
          if (cVar1 != '\0') {
            local_1c.message = 0;
            PeekMessageA(&local_1c,(HWND)0x0,0,0,0);
            while (local_1c.message != 0x12) {
              BVar4 = PeekMessageA(&local_1c,(HWND)0x0,0,0,1);
              if (BVar4 == 0) {
                FUN_10080580();
              }
              else if (((param_1 == (HACCEL)0x0) || (hWnd == (HWND)0x0)) ||
                      (iVar2 = TranslateAcceleratorA(hWnd,param_1,&local_1c), iVar2 == 0)) {
                TranslateMessage(&local_1c);
                DispatchMessageA(&local_1c);
              }
            }
            if (param_1 != (HACCEL)0x0) {
              DestroyAcceleratorTable(param_1);
            }
            uVar5 = 0;
            DXUTGetState(0);
            FUN_10079930(uVar5);
            return 0;
          }
        }
      }
      DXUTGetState();
      iVar2 = FUN_10079570();
      if (iVar2 != 0) {
        DXUTGetState();
        iVar2 = FUN_10079570();
        if (iVar2 != 0xb) {
          return -0x7fffbffb;
        }
      }
      uVar5 = 1;
      DXUTGetState(1);
      DXUTState::SetExitCode(uVar5);
      return -0x7fffbffb;
    }
  }
  DXUTGetState();
  iVar2 = FUN_10079570();
  if (iVar2 != 0) {
    DXUTGetState();
    iVar2 = FUN_10079570();
    if (iVar2 != 0xb) {
      return -0x7fffbffb;
    }
  }
  uVar5 = 1;
  DXUTGetState(1);
  DXUTState::SetExitCode(uVar5);
  return -0x7fffbffb;
}

/* ---- 10081f90 FUN_10081f90  size=4  callers=3  [library] ----
 */
int FUN_10081f90(void)

{
  int in_ECX;
  
  return in_ECX + 0x51;
}

/* ---- 10081fa0 FUN_10081fa0  size=58  callers=3  [library] ----
 */
undefined4 FUN_10081fa0(undefined4 param_1)

{
  switch(param_1) {
  case 0x14:
  case 0x15:
  case 0x16:
  case 0x20:
    return 8;
  case 0x17:
  case 0x18:
  case 0x19:
    return 5;
  case 0x1a:
  case 0x1e:
    return 4;
  case 0x1b:
  case 0x1d:
    return 2;
  default:
    return 0;
  case 0x1f:
  case 0x23:
    return 10;
  case 0x24:
    return 0x10;
  }
}

/* ---- 100820a0 FUN_100820a0  size=53  callers=2  [library] ----
 */
undefined4 FUN_100820a0(undefined4 param_1)

{
  switch(param_1) {
  case 0x46:
  case 0x50:
    return 0x10;
  case 0x47:
  case 0x52:
    return 0x20;
  default:
    return 0;
  case 0x49:
    return 0xf;
  case 0x4b:
  case 0x4d:
  case 0x4f:
  case 0x53:
    return 0x18;
  }
}

/* ---- 10082100 FUN_10082100  size=47  callers=2  [library] ----
 */
undefined4 FUN_10082100(undefined4 param_1)

{
  switch(param_1) {
  default:
    return 0;
  case 0x49:
    return 1;
  case 0x4b:
  case 0x53:
    return 8;
  case 0x4f:
    return 4;
  }
}

/* ---- 100821d0 FUN_100821d0  size=39  callers=1  [library] ----
 */
void FUN_100821d0(undefined1 *param_1,undefined1 *param_2,undefined1 *param_3,undefined1 *param_4)

{
  int in_ECX;
  
  *param_1 = *(undefined1 *)(in_ECX + 0x31);
  *param_2 = *(undefined1 *)(in_ECX + 0x32);
  *param_3 = *(undefined1 *)(in_ECX + 0x33);
  *param_4 = *(undefined1 *)(in_ECX + 0x34);
  return;
}

/* ---- 10082200 FUN_10082200  size=31  callers=1  [library] ----
 */
void FUN_10082200(undefined1 param_1,undefined1 param_2,undefined1 param_3,undefined1 param_4)

{
  int in_ECX;
  
  *(undefined1 *)(in_ECX + 0x31) = param_1;
  *(undefined1 *)(in_ECX + 0x32) = param_2;
  *(undefined1 *)(in_ECX + 0x33) = param_3;
  *(undefined1 *)(in_ECX + 0x34) = param_4;
  return;
}

/* ---- 10082350 FUN_10082350  size=142  callers=1  [library] ----
 */
undefined4 FUN_10082350(int param_1)

{
  int iVar1;
  void *pvVar2;
  undefined4 *in_ECX;
  int iVar3;
  
  if (param_1 < 0) {
    return 0x80070057;
  }
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[2] = 0;
    in_ECX[1] = 0;
    return 0;
  }
  if (((void *)*in_ECX == (void *)0x0) || ((int)in_ECX[2] < param_1)) {
    iVar1 = in_ECX[2];
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1;
    }
    if (param_1 <= iVar1 + iVar3) {
      param_1 = iVar1 + iVar3;
    }
    pvVar2 = crt::Realloc((void *)*in_ECX,param_1 * 4);
    if (pvVar2 == (void *)0x0) {
      return 0x8007000e;
    }
    *in_ECX = pvVar2;
    in_ECX[2] = param_1;
  }
  return 0;
}

/* ---- 100823e0 FUN_100823e0  size=142  callers=1  [library] ----
 */
undefined4 FUN_100823e0(int param_1)

{
  int iVar1;
  void *pvVar2;
  undefined4 *in_ECX;
  int iVar3;
  
  if (param_1 < 0) {
    return 0x80070057;
  }
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[2] = 0;
    in_ECX[1] = 0;
    return 0;
  }
  if (((void *)*in_ECX == (void *)0x0) || ((int)in_ECX[2] < param_1)) {
    iVar1 = in_ECX[2];
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1;
    }
    if (param_1 <= iVar1 + iVar3) {
      param_1 = iVar1 + iVar3;
    }
    pvVar2 = crt::Realloc((void *)*in_ECX,param_1 * 4);
    if (pvVar2 == (void *)0x0) {
      return 0x8007000e;
    }
    *in_ECX = pvVar2;
    in_ECX[2] = param_1;
  }
  return 0;
}

/* ---- 10082470 FUN_10082470  size=142  callers=1  [library] ----
 */
undefined4 FUN_10082470(int param_1)

{
  int iVar1;
  void *pvVar2;
  undefined4 *in_ECX;
  int iVar3;
  
  if (param_1 < 0) {
    return 0x80070057;
  }
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[2] = 0;
    in_ECX[1] = 0;
    return 0;
  }
  if (((void *)*in_ECX == (void *)0x0) || ((int)in_ECX[2] < param_1)) {
    iVar1 = in_ECX[2];
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1;
    }
    if (param_1 <= iVar1 + iVar3) {
      param_1 = iVar1 + iVar3;
    }
    pvVar2 = crt::Realloc((void *)*in_ECX,param_1 * 4);
    if (pvVar2 == (void *)0x0) {
      return 0x8007000e;
    }
    *in_ECX = pvVar2;
    in_ECX[2] = param_1;
  }
  return 0;
}

/* ---- 10082500 FUN_10082500  size=142  callers=1  [library] ----
 */
undefined4 FUN_10082500(int param_1)

{
  int iVar1;
  void *pvVar2;
  undefined4 *in_ECX;
  int iVar3;
  
  if (param_1 < 0) {
    return 0x80070057;
  }
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[2] = 0;
    in_ECX[1] = 0;
    return 0;
  }
  if (((void *)*in_ECX == (void *)0x0) || ((int)in_ECX[2] < param_1)) {
    iVar1 = in_ECX[2];
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1;
    }
    if (param_1 <= iVar1 + iVar3) {
      param_1 = iVar1 + iVar3;
    }
    pvVar2 = crt::Realloc((void *)*in_ECX,param_1 * 4);
    if (pvVar2 == (void *)0x0) {
      return 0x8007000e;
    }
    *in_ECX = pvVar2;
    in_ECX[2] = param_1;
  }
  return 0;
}

/* ---- 10082590 FUN_10082590  size=140  callers=1  [library] ----
 */
undefined4 FUN_10082590(int param_1)

{
  int iVar1;
  void *pvVar2;
  undefined4 *in_ECX;
  int iVar3;
  
  if (param_1 < 0) {
    return 0x80070057;
  }
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[2] = 0;
    in_ECX[1] = 0;
    return 0;
  }
  if (((void *)*in_ECX == (void *)0x0) || ((int)in_ECX[2] < param_1)) {
    iVar1 = in_ECX[2];
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1;
    }
    if (param_1 <= iVar1 + iVar3) {
      param_1 = iVar1 + iVar3;
    }
    pvVar2 = crt::Realloc((void *)*in_ECX,param_1 << 4);
    if (pvVar2 == (void *)0x0) {
      return 0x8007000e;
    }
    *in_ECX = pvVar2;
    in_ECX[2] = param_1;
  }
  return 0;
}

/* ---- 10082620 FUN_10082620  size=142  callers=1  [library] ----
 */
undefined4 FUN_10082620(int param_1)

{
  int iVar1;
  void *pvVar2;
  undefined4 *in_ECX;
  int iVar3;
  
  if (param_1 < 0) {
    return 0x80070057;
  }
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[2] = 0;
    in_ECX[1] = 0;
    return 0;
  }
  if (((void *)*in_ECX == (void *)0x0) || ((int)in_ECX[2] < param_1)) {
    iVar1 = in_ECX[2];
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1;
    }
    if (param_1 <= iVar1 + iVar3) {
      param_1 = iVar1 + iVar3;
    }
    pvVar2 = crt::Realloc((void *)*in_ECX,param_1 * 4);
    if (pvVar2 == (void *)0x0) {
      return 0x8007000e;
    }
    *in_ECX = pvVar2;
    in_ECX[2] = param_1;
  }
  return 0;
}

/* ---- 100826b0 FUN_100826b0  size=142  callers=1  [library] ----
 */
undefined4 FUN_100826b0(int param_1)

{
  int iVar1;
  void *pvVar2;
  undefined4 *in_ECX;
  int iVar3;
  
  if (param_1 < 0) {
    return 0x80070057;
  }
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[2] = 0;
    in_ECX[1] = 0;
    return 0;
  }
  if (((void *)*in_ECX == (void *)0x0) || ((int)in_ECX[2] < param_1)) {
    iVar1 = in_ECX[2];
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1;
    }
    if (param_1 <= iVar1 + iVar3) {
      param_1 = iVar1 + iVar3;
    }
    pvVar2 = crt::Realloc((void *)*in_ECX,param_1 * 4);
    if (pvVar2 == (void *)0x0) {
      return 0x8007000e;
    }
    *in_ECX = pvVar2;
    in_ECX[2] = param_1;
  }
  return 0;
}

/* ---- 10082740 FUN_10082740  size=142  callers=1  [library] ----
 */
undefined4 FUN_10082740(int param_1)

{
  int iVar1;
  void *pvVar2;
  undefined4 *in_ECX;
  int iVar3;
  
  if (param_1 < 0) {
    return 0x80070057;
  }
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[2] = 0;
    in_ECX[1] = 0;
    return 0;
  }
  if (((void *)*in_ECX == (void *)0x0) || ((int)in_ECX[2] < param_1)) {
    iVar1 = in_ECX[2];
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1;
    }
    if (param_1 <= iVar1 + iVar3) {
      param_1 = iVar1 + iVar3;
    }
    pvVar2 = crt::Realloc((void *)*in_ECX,param_1 * 4);
    if (pvVar2 == (void *)0x0) {
      return 0x8007000e;
    }
    *in_ECX = pvVar2;
    in_ECX[2] = param_1;
  }
  return 0;
}

/* ---- 100827d0 FUN_100827d0  size=142  callers=1  [library] ----
 */
undefined4 FUN_100827d0(int param_1)

{
  int iVar1;
  void *pvVar2;
  undefined4 *in_ECX;
  int iVar3;
  
  if (param_1 < 0) {
    return 0x80070057;
  }
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[2] = 0;
    in_ECX[1] = 0;
    return 0;
  }
  if (((void *)*in_ECX == (void *)0x0) || ((int)in_ECX[2] < param_1)) {
    iVar1 = in_ECX[2];
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1;
    }
    if (param_1 <= iVar1 + iVar3) {
      param_1 = iVar1 + iVar3;
    }
    pvVar2 = crt::Realloc((void *)*in_ECX,param_1 * 8);
    if (pvVar2 == (void *)0x0) {
      return 0x8007000e;
    }
    *in_ECX = pvVar2;
    in_ECX[2] = param_1;
  }
  return 0;
}

/* ---- 10082860 FUN_10082860  size=39  callers=4  [library] ----
 */
int * FUN_10082860(int param_1)

{
  int in_ECX;
  undefined4 *puVar1;
  int iVar2;
  
  iVar2 = 0;
  if (0 < *(int *)(in_ECX + 0x55)) {
    puVar1 = *(undefined4 **)(in_ECX + 0x51);
    do {
      if (*(int *)*puVar1 == param_1) {
        return (int *)*puVar1;
      }
      iVar2 = iVar2 + 1;
      puVar1 = puVar1 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x55));
  }
  return (int *)0x0;
}

/* ---- 10082890 FUN_10082890  size=60  callers=3  [library] ----
 */
int FUN_10082890(undefined4 param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  iVar1 = FUN_10082860(param_1);
  if (iVar1 != 0) {
    iVar2 = 0;
    if (0 < *(int *)(iVar1 + 0x560)) {
      piVar3 = *(int **)(iVar1 + 0x55c);
      do {
        if (*(int *)(*piVar3 + 4) == param_2) {
          return *piVar3;
        }
        iVar2 = iVar2 + 1;
        piVar3 = piVar3 + 1;
      } while (iVar2 < *(int *)(iVar1 + 0x560));
    }
  }
  return 0;
}

/* ---- 100828d0 FUN_100828d0  size=87  callers=4  [library] ----
 */
int FUN_100828d0(undefined4 param_1,undefined4 param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  
  iVar2 = FUN_10082890(param_1,param_2);
  if (iVar2 != 0) {
    iVar3 = 0;
    if (0 < *(int *)(iVar2 + 0x13c)) {
      piVar4 = *(int **)(iVar2 + 0x138);
      do {
        iVar1 = *piVar4;
        if (((*(int *)(iVar1 + 8) == param_3) && (*(int *)(iVar1 + 0xc) == param_4)) &&
           (*(int *)(iVar1 + 0x10) == param_5)) {
          return iVar1;
        }
        iVar3 = iVar3 + 1;
        piVar4 = piVar4 + 1;
      } while (iVar3 < *(int *)(iVar2 + 0x13c));
    }
  }
  return 0;
}

/* ---- 10082940 FUN_10082940  size=40  callers=3  [library] ----
 */
int FUN_10082940(undefined4 *param_1)

{
  int iVar1;
  int *in_ECX;
  
  iVar1 = FUN_10082350(in_ECX[1] + 1);
  if (-1 < iVar1) {
    *(undefined4 *)(*in_ECX + in_ECX[1] * 4) = *param_1;
    in_ECX[1] = in_ECX[1] + 1;
    iVar1 = 0;
  }
  return iVar1;
}

/* ---- 10082980 FUN_10082980  size=40  callers=2  [library] ----
 */
int FUN_10082980(undefined4 *param_1)

{
  int iVar1;
  int *in_ECX;
  
  iVar1 = FUN_100823e0(in_ECX[1] + 1);
  if (-1 < iVar1) {
    *(undefined4 *)(*in_ECX + in_ECX[1] * 4) = *param_1;
    in_ECX[1] = in_ECX[1] + 1;
    iVar1 = 0;
  }
  return iVar1;
}

/* ---- 100829c0 FUN_100829c0  size=40  callers=2  [library] ----
 */
int FUN_100829c0(undefined4 *param_1)

{
  int iVar1;
  int *in_ECX;
  
  iVar1 = FUN_10082470(in_ECX[1] + 1);
  if (-1 < iVar1) {
    *(undefined4 *)(*in_ECX + in_ECX[1] * 4) = *param_1;
    in_ECX[1] = in_ECX[1] + 1;
    iVar1 = 0;
  }
  return iVar1;
}

/* ---- 10082a00 FUN_10082a00  size=40  callers=1  [library] ----
 */
int FUN_10082a00(undefined4 *param_1)

{
  int iVar1;
  int *in_ECX;
  
  iVar1 = FUN_10082500(in_ECX[1] + 1);
  if (-1 < iVar1) {
    *(undefined4 *)(*in_ECX + in_ECX[1] * 4) = *param_1;
    in_ECX[1] = in_ECX[1] + 1;
    iVar1 = 0;
  }
  return iVar1;
}

/* ---- 10082a40 FUN_10082a40  size=62  callers=1  [library] ----
 */
int FUN_10082a40(undefined4 *param_1)

{
  int iVar1;
  int *in_ECX;
  undefined4 *puVar2;
  
  iVar1 = FUN_10082590(in_ECX[1] + 1);
  if (-1 < iVar1) {
    puVar2 = (undefined4 *)(in_ECX[1] * 0x10 + *in_ECX);
    *puVar2 = *param_1;
    puVar2[1] = param_1[1];
    puVar2[2] = param_1[2];
    puVar2[3] = param_1[3];
    in_ECX[1] = in_ECX[1] + 1;
    iVar1 = 0;
  }
  return iVar1;
}

/* ---- 10082a90 FUN_10082a90  size=40  callers=1  [library] ----
 */
int FUN_10082a90(undefined4 *param_1)

{
  int iVar1;
  int *in_ECX;
  
  iVar1 = FUN_10082620(in_ECX[1] + 1);
  if (-1 < iVar1) {
    *(undefined4 *)(*in_ECX + in_ECX[1] * 4) = *param_1;
    in_ECX[1] = in_ECX[1] + 1;
    iVar1 = 0;
  }
  return iVar1;
}

/* ---- 10082ad0 FUN_10082ad0  size=40  callers=1  [library] ----
 */
int FUN_10082ad0(undefined4 *param_1)

{
  int iVar1;
  int *in_ECX;
  
  iVar1 = FUN_100826b0(in_ECX[1] + 1);
  if (-1 < iVar1) {
    *(undefined4 *)(*in_ECX + in_ECX[1] * 4) = *param_1;
    in_ECX[1] = in_ECX[1] + 1;
    iVar1 = 0;
  }
  return iVar1;
}

/* ---- 10082b10 FUN_10082b10  size=40  callers=1  [library] ----
 */
int FUN_10082b10(undefined4 *param_1)

{
  int iVar1;
  int *in_ECX;
  
  iVar1 = FUN_10082740(in_ECX[1] + 1);
  if (-1 < iVar1) {
    *(undefined4 *)(*in_ECX + in_ECX[1] * 4) = *param_1;
    in_ECX[1] = in_ECX[1] + 1;
    iVar1 = 0;
  }
  return iVar1;
}

/* ---- 10082b50 FUN_10082b50  size=49  callers=1  [library] ----
 */
int FUN_10082b50(undefined4 *param_1)

{
  int iVar1;
  int iVar2;
  int *in_ECX;
  
  iVar2 = FUN_100827d0(in_ECX[1] + 1);
  if (-1 < iVar2) {
    iVar2 = in_ECX[1];
    iVar1 = *in_ECX;
    *(undefined4 *)(iVar1 + iVar2 * 8) = *param_1;
    *(undefined4 *)(iVar1 + 4 + iVar2 * 8) = param_1[1];
    in_ECX[1] = in_ECX[1] + 1;
    iVar2 = 0;
  }
  return iVar2;
}

/* ---- 10082b90 FUN_10082b90  size=113  callers=1  [library] ----
 */
void FUN_10082b90(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 *in_ECX;
  int iVar4;
  
  puVar2 = param_1;
  iVar4 = 0;
  if (0 < *(int *)((int)in_ECX + 0x11)) {
    do {
      uVar1 = *(undefined4 *)(*(int *)((int)in_ECX + 0xd) + iVar4 * 4);
      param_1 = (undefined4 *)uVar1;
      iVar3 = (**(code **)(*(int *)*in_ECX + 0x28))
                        ((int *)*in_ECX,*puVar2,puVar2[1],puVar2[2],2,1,uVar1);
      if ((-1 < iVar3) &&
         (iVar3 = (**(code **)(*(int *)*in_ECX + 0x30))
                            ((int *)*in_ECX,*puVar2,puVar2[1],puVar2[2],puVar2[3],uVar1), -1 < iVar3
         )) {
        FUN_10082940(&param_1);
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < *(int *)((int)in_ECX + 0x11));
  }
  return;
}

/* ---- 10082c10 FUN_10082c10  size=121  callers=1  [library] ----
 */
void FUN_10082c10(undefined4 *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *in_ECX;
  int iVar4;
  undefined4 local_4;
  
  puVar1 = param_1;
  iVar4 = 0;
  if (0 < *(int *)((int)in_ECX + 0x1d)) {
    do {
      local_4 = *(undefined4 *)(*(int *)((int)in_ECX + 0x19) + iVar4 * 4);
      iVar2 = (**(code **)(*(int *)*in_ECX + 0x2c))
                        ((int *)*in_ECX,*puVar1,puVar1[1],puVar1[3],puVar1[4],local_4,&param_1);
      if (-1 < iVar2) {
        FUN_10082980(&local_4);
        puVar3 = (undefined4 *)(*(int *)((int)in_ECX + 0x4d) + 1);
        if (puVar3 < param_1) {
          param_1 = puVar3;
        }
        FUN_10082b10(&param_1);
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < *(int *)((int)in_ECX + 0x1d));
  }
  return;
}

/* ---- 10082c90 FUN_10082c90  size=150  callers=1  [library] ----
 */
void FUN_10082c90(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *in_ECX;
  int iVar4;
  int local_18;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  local_18 = 0;
  if (0 < (int)param_1[6]) {
    do {
      uVar1 = *(undefined4 *)(param_1[5] + local_18 * 4);
      iVar4 = 0;
      if (0 < (int)param_1[9]) {
        do {
          uVar2 = *(undefined4 *)(param_1[8] + iVar4 * 4);
          iVar3 = (**(code **)(*(int *)*in_ECX + 0x2c))
                            ((int *)*in_ECX,*param_1,param_1[1],uVar1,param_1[4],uVar2,0);
          if (iVar3 < 0) {
            uStack_10 = uVar1;
            uStack_c = uVar2;
            FUN_10082b50(&uStack_10);
          }
          iVar4 = iVar4 + 1;
        } while (iVar4 < (int)param_1[9]);
      }
      local_18 = local_18 + 1;
    } while (local_18 < (int)param_1[6]);
  }
  return;
}

/* ---- 10082d30 FUN_10082d30  size=92  callers=1  [library] ----
 */
void FUN_10082d30(int param_1,uint param_2)

{
  int iVar1;
  int in_ECX;
  int iVar2;
  
  iVar1 = param_2;
  iVar2 = 0;
  if (0 < *(int *)(in_ECX + 0x29)) {
    do {
      param_2 = *(uint *)(*(int *)(in_ECX + 0x25) + iVar2 * 4);
      if (((*(int *)(iVar1 + 0x10) == 0) || (((param_2 != 2 && (param_2 != 4)) && (param_2 != 8))))
         && ((param_2 == 0 || ((*(uint *)(param_1 + 0x1c) & param_2) != 0)))) {
        FUN_100829c0(&param_2);
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x29));
  }
  return;
}

/* ---- 10082e20 FUN_10082e20  size=137  callers=1  [library] ----
 */
void FUN_10082e20(void)

{
  undefined4 local_4;
  
  thunk_FUN_10082350(0);
  local_4 = 0x50;
  FUN_10082940(&local_4);
  local_4 = 0x49;
  FUN_10082940(&local_4);
  local_4 = 0x4d;
  FUN_10082940(&local_4);
  local_4 = 0x4b;
  FUN_10082940(&local_4);
  local_4 = 0x4f;
  FUN_10082940(&local_4);
  local_4 = 0x47;
  FUN_10082940(&local_4);
  return;
}

/* ---- 10082eb0 FUN_10082eb0  size=357  callers=1  [library] ----
 */
void FUN_10082eb0(void)

{
  undefined4 local_4;
  
  thunk_FUN_100823e0(0);
  local_4 = 0;
  FUN_10082980(&local_4);
  local_4 = 1;
  FUN_10082980(&local_4);
  local_4 = 2;
  FUN_10082980(&local_4);
  local_4 = 3;
  FUN_10082980(&local_4);
  local_4 = 4;
  FUN_10082980(&local_4);
  local_4 = 5;
  FUN_10082980(&local_4);
  local_4 = 6;
  FUN_10082980(&local_4);
  local_4 = 7;
  FUN_10082980(&local_4);
  local_4 = 8;
  FUN_10082980(&local_4);
  local_4 = 9;
  FUN_10082980(&local_4);
  local_4 = 10;
  FUN_10082980(&local_4);
  local_4 = 0xb;
  FUN_10082980(&local_4);
  local_4 = 0xc;
  FUN_10082980(&local_4);
  local_4 = 0xd;
  FUN_10082980(&local_4);
  local_4 = 0xe;
  FUN_10082980(&local_4);
  local_4 = 0xf;
  FUN_10082980(&local_4);
  local_4 = 0x10;
  FUN_10082980(&local_4);
  return;
}

/* ---- 10083020 FUN_10083020  size=137  callers=1  [library] ----
 */
void FUN_10083020(void)

{
  undefined4 local_4;
  
  thunk_FUN_10082470(0);
  local_4 = 0x80000000;
  FUN_100829c0(&local_4);
  local_4 = 0;
  FUN_100829c0(&local_4);
  local_4 = 1;
  FUN_100829c0(&local_4);
  local_4 = 2;
  FUN_100829c0(&local_4);
  local_4 = 4;
  FUN_100829c0(&local_4);
  local_4 = 8;
  FUN_100829c0(&local_4);
  return;
}

/* ---- 100830b0 FUN_100830b0  size=8  callers=2  [library] ----
 */
void FUN_100830b0(void)

{
  thunk_FUN_10082350(0);
  return;
}

/* ---- 100830c0 FUN_100830c0  size=8  callers=1  [library] ----
 */
void FUN_100830c0(void)

{
  thunk_FUN_100823e0(0);
  return;
}

/* ---- 100830d0 FUN_100830d0  size=8  callers=1  [library] ----
 */
void FUN_100830d0(void)

{
  thunk_FUN_10082470(0);
  return;
}

/* ---- 100830e0 FUN_100830e0  size=8  callers=1  [library] ----
 */
void FUN_100830e0(void)

{
  thunk_FUN_10082500(0);
  return;
}

/* ---- 100830f0 FUN_100830f0  size=8  callers=1  [library] ----
 */
void FUN_100830f0(void)

{
  thunk_FUN_10082590(0);
  return;
}

/* ---- 10083100 FUN_10083100  size=8  callers=1  [library] ----
 */
void FUN_10083100(void)

{
  thunk_FUN_10082620(0);
  return;
}

/* ---- 10083110 FUN_10083110  size=8  callers=1  [library] ----
 */
void FUN_10083110(void)

{
  thunk_FUN_100826b0(0);
  return;
}

/* ---- 10083140 FUN_10083140  size=120  callers=1  [library] ----
 */
void FUN_10083140(void)

{
  undefined4 *in_ECX;
  
  *(undefined4 *)((int)in_ECX + 0xd) = 0;
  *(undefined4 *)((int)in_ECX + 0x11) = 0;
  *(undefined4 *)((int)in_ECX + 0x15) = 0;
  *(undefined4 *)((int)in_ECX + 0x19) = 0;
  *(undefined4 *)((int)in_ECX + 0x1d) = 0;
  *(undefined4 *)((int)in_ECX + 0x21) = 0;
  *(undefined4 *)((int)in_ECX + 0x25) = 0;
  *(undefined4 *)((int)in_ECX + 0x29) = 0;
  *(undefined4 *)((int)in_ECX + 0x2d) = 0;
  *(undefined4 *)((int)in_ECX + 0x51) = 0;
  *(undefined4 *)((int)in_ECX + 0x55) = 0;
  *(undefined4 *)((int)in_ECX + 0x59) = 0;
  *in_ECX = 0;
  in_ECX[1] = 0;
  in_ECX[2] = 0;
  *(undefined1 *)(in_ECX + 3) = 1;
  *(undefined4 *)((int)in_ECX + 0x35) = 0;
  *(undefined4 *)((int)in_ECX + 0x3d) = 0;
  *(undefined4 *)((int)in_ECX + 0x39) = 0xffffffff;
  *(undefined4 *)((int)in_ECX + 0x41) = 0xffffffff;
  *(undefined4 *)((int)in_ECX + 0x45) = 0;
  *(undefined4 *)((int)in_ECX + 0x49) = 0xffffffff;
  *(undefined4 *)((int)in_ECX + 0x4d) = 0xffff;
  FUN_10082e20();
  FUN_10082eb0();
  FUN_10083020();
  FUN_10082200(1,1,1,0);
  return;
}

/* ---- 10083250 FUN_10083250  size=55  callers=1  [library] ----
 */
void FUN_10083250(void)

{
  thunk_FUN_100827d0(0);
  thunk_FUN_10082470(0);
  thunk_FUN_10082740(0);
  thunk_FUN_100823e0(0);
  thunk_FUN_10082350(0);
  return;
}

/* ---- 10083290 FUN_10083290  size=30  callers=0  [library] ----
 */
void FUN_10083290(byte param_1)

{
  void *in_ECX;
  
  FUN_10083250();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 100832b0 FUN_100832b0  size=176  callers=3  [library] ----
 */
void FUN_100832b0(void)

{
  void *_Memory;
  void **ppvVar1;
  int in_ECX;
  int iVar2;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e439e;
  local_c = ExceptionList;
  iVar2 = 0;
  local_4 = 0;
  ExceptionList = &local_c;
  ppvVar1 = &local_c;
  if (0 < *(int *)(in_ECX + 0x13c)) {
    do {
      _Memory = *(void **)(*(int *)(in_ECX + 0x138) + iVar2 * 4);
      if (_Memory != (void *)0x0) {
        thunk_FUN_100827d0(0);
        thunk_FUN_10082470(0);
        thunk_FUN_10082740(0);
        thunk_FUN_100823e0(0);
        thunk_FUN_10082350(0);
        crt::Delete(_Memory);
      }
      iVar2 = iVar2 + 1;
      ppvVar1 = ExceptionList;
    } while (iVar2 < *(int *)(in_ECX + 0x13c));
  }
  ExceptionList = ppvVar1;
  thunk_FUN_100826b0(0);
  thunk_FUN_100826b0(0);
  ExceptionList = local_c;
  return;
}

/* ---- 10083360 FUN_10083360  size=30  callers=0  [library] ----
 */
void FUN_10083360(byte param_1)

{
  void *in_ECX;
  
  FUN_100832b0();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10083380 FUN_10083380  size=572  callers=1  [library] ----
 */
undefined4 FUN_10083380(undefined4 *param_1,int param_2,int *param_3)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  char cVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *in_ECX;
  undefined4 *_Memory;
  uint local_24;
  int local_20;
  undefined4 *puStack_1c;
  undefined4 local_18 [6];
  
  iVar3 = param_2;
  local_18[0] = 0x15;
  local_18[1] = 0x16;
  local_18[2] = 0x23;
  local_18[3] = 0x17;
  local_18[4] = 0x19;
  local_18[5] = 0x18;
  local_20 = 0;
  if (0 < param_3[1]) {
    do {
      uVar1 = *(undefined4 *)(*param_3 + local_20 * 4);
      local_24 = 0;
      do {
        uVar2 = local_18[local_24];
        param_2 = 0;
        do {
          if ((((param_2 != 0) || (param_1[0x155] != 0)) &&
              (iVar5 = (**(code **)(*(int *)*in_ECX + 0x24))
                                 ((int *)*in_ECX,*param_1,*(undefined4 *)(iVar3 + 4),uVar1,uVar2,
                                  param_2), -1 < iVar5)) &&
             (((*(char *)(in_ECX + 3) == '\0' ||
               (iVar5 = (**(code **)(*(int *)*in_ECX + 0x28))
                                  ((int *)*in_ECX,*param_1,*(undefined4 *)(iVar3 + 4),uVar1,0x80000,
                                   3,uVar2), -1 < iVar5)) &&
              (((code *)in_ECX[1] == (code *)0x0 ||
               (cVar4 = (*(code *)in_ECX[1])
                                  (iVar3 + 8,uVar1,uVar2,
                                   CONCAT31((int3)((uint)param_2 >> 8),param_2 != 0),in_ECX[2]),
               cVar4 != '\0')))))) {
            puVar6 = crt::New(0x58);
            _Memory = (undefined4 *)0x0;
            if (puVar6 != (undefined4 *)0x0) {
              puVar6[5] = 0;
              puVar6[6] = 0;
              puVar6[7] = 0;
              puVar6[8] = 0;
              puVar6[9] = 0;
              puVar6[10] = 0;
              puVar6[0xb] = 0;
              puVar6[0xc] = 0;
              puVar6[0xd] = 0;
              puVar6[0xe] = 0;
              puVar6[0xf] = 0;
              puVar6[0x10] = 0;
              puVar6[0x11] = 0;
              puVar6[0x12] = 0;
              puVar6[0x13] = 0;
              _Memory = puVar6;
            }
            if (_Memory == (undefined4 *)0x0) {
              return 0x8007000e;
            }
            *_Memory = *param_1;
            _Memory[1] = *(undefined4 *)(iVar3 + 4);
            _Memory[2] = uVar1;
            _Memory[3] = uVar2;
            _Memory[4] = (uint)(param_2 != 0);
            puStack_1c = _Memory;
            FUN_10082b90(_Memory);
            FUN_10082c10(_Memory);
            if (_Memory[9] == 0) {
              thunk_FUN_100827d0(0);
              thunk_FUN_10082470(0);
              thunk_FUN_10082740(0);
              thunk_FUN_100823e0(0);
              thunk_FUN_10082350(0);
              crt::Delete(_Memory);
            }
            else {
              FUN_10082c90(_Memory);
              FUN_10082d30(iVar3,_Memory);
              _Memory[0x14] = param_1;
              _Memory[0x15] = iVar3;
              FUN_10082ad0(&puStack_1c);
            }
          }
          param_2 = param_2 + 1;
        } while (param_2 < 2);
        local_24 = local_24 + 1;
      } while (local_24 < 6);
      local_20 = local_20 + 1;
    } while (local_20 < param_3[1]);
  }
  return 0;
}

/* ---- 100835c0 FUN_100835c0  size=146  callers=3  [library] ----
 */
void FUN_100835c0(void)

{
  void *_Memory;
  void **ppvVar1;
  int in_ECX;
  int iVar2;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e43cc;
  local_c = ExceptionList;
  iVar2 = 0;
  local_4 = 1;
  ExceptionList = &local_c;
  ppvVar1 = &local_c;
  if (0 < *(int *)(in_ECX + 0x560)) {
    do {
      _Memory = *(void **)(*(int *)(in_ECX + 0x55c) + iVar2 * 4);
      if (_Memory != (void *)0x0) {
        FUN_100832b0();
        crt::Delete(_Memory);
      }
      iVar2 = iVar2 + 1;
      ppvVar1 = ExceptionList;
    } while (iVar2 < *(int *)(in_ECX + 0x560));
  }
  ExceptionList = ppvVar1;
  thunk_FUN_10082620(0);
  thunk_FUN_10082620(0);
  thunk_FUN_10082590(0);
  ExceptionList = local_c;
  return;
}

/* ---- 10083660 FUN_10083660  size=30  callers=0  [library] ----
 */
void FUN_10083660(byte param_1)

{
  void *in_ECX;
  
  FUN_100835c0();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10083680 FUN_10083680  size=228  callers=1  [library] ----
 */
undefined4 FUN_10083680(undefined4 *param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 *in_ECX;
  undefined4 *_Memory;
  uint local_10;
  undefined4 local_c [3];
  
  puVar2 = param_1;
  local_c[0] = 1;
  local_c[1] = 3;
  local_c[2] = 2;
  local_10 = 0;
  do {
    puVar3 = crt::New(0x144);
    _Memory = (undefined4 *)0x0;
    if (puVar3 != (undefined4 *)0x0) {
      puVar3[0x4e] = 0;
      puVar3[0x4f] = 0;
      puVar3[0x50] = 0;
      _Memory = puVar3;
    }
    if (_Memory == (undefined4 *)0x0) {
      return 0x8007000e;
    }
    uVar1 = local_c[local_10];
    _Memory[1] = uVar1;
    param_1 = _Memory;
    iVar4 = (**(code **)(*(int *)*in_ECX + 0x38))((int *)*in_ECX,*puVar2,uVar1,_Memory + 2);
    if (((iVar4 < 0) || (iVar4 = FUN_10083380(puVar2,_Memory,param_2), iVar4 < 0)) ||
       ((int)_Memory[0x4f] < 1)) {
      FUN_100832b0();
      crt::Delete(_Memory);
    }
    else {
      FUN_10082a90(&param_1);
    }
    local_10 = local_10 + 1;
  } while (local_10 < 3);
  return 0;
}

/* ---- 10083770 FUN_10083770  size=64  callers=2  [library] ----
 */
void FUN_10083770(void)

{
  void *_Memory;
  int in_ECX;
  int iVar1;
  
  iVar1 = 0;
  if (0 < *(int *)(in_ECX + 0x55)) {
    do {
      _Memory = *(void **)(*(int *)(in_ECX + 0x51) + iVar1 * 4);
      if (_Memory != (void *)0x0) {
        FUN_100835c0();
        crt::Delete(_Memory);
      }
      iVar1 = iVar1 + 1;
    } while (iVar1 < *(int *)(in_ECX + 0x55));
  }
  thunk_FUN_10082500(0);
  return;
}

/* ---- 100837b0 FUN_100837b0  size=98  callers=0  [library] ----
 */
void FUN_100837b0(void)

{
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e440c;
  local_c = ExceptionList;
  local_4 = 3;
  ExceptionList = &local_c;
  FUN_10083770();
  thunk_FUN_10082500(0);
  thunk_FUN_10082470(0);
  thunk_FUN_100823e0(0);
  thunk_FUN_10082350(0);
  ExceptionList = local_c;
  return;
}

/* ---- 10083820 FUN_10083820  size=1003  callers=1  [library] ----
 * strings: ' (#%d)'
 */
int FUN_10083820(int *param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  bool bVar4;
  int iVar5;
  int iVar6;
  char *pcVar7;
  char *pcVar8;
  undefined4 *in_ECX;
  uint uVar9;
  uint unaff_ESI;
  int iVar10;
  int iVar11;
  uint uVar12;
  int iStack_c4;
  uint *puStack_bc;
  undefined4 local_b8;
  uint local_b4;
  uint local_b0;
  uint *puStack_ac;
  uint uStack_a8;
  undefined1 auStack_a4 [4];
  undefined4 auStack_a0 [4];
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined1 auStack_74 [4];
  char acStack_70 [100];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e442b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  if ((param_1 == (int *)0x0) &&
     (ExceptionList = &local_c, param_1 = (int *)DXUTGetD3DObject(), param_1 == (int *)0x0)) {
    iVar5 = -0x7ffbf6ff;
  }
  else {
    in_ECX[2] = param_3;
    *in_ECX = param_1;
    in_ECX[1] = param_2;
    FUN_10083770();
    local_b8 = 0;
    local_b4 = 0;
    local_b0 = 0;
    local_4 = 0;
    local_90 = 0x16;
    local_8c = 0x18;
    local_88 = 0x17;
    local_84 = 0x23;
    uStack_a8 = (**(code **)(*param_1 + 0x10))(param_1);
    uVar9 = 0;
    if (uStack_a8 != 0) {
      do {
        puStack_bc = crt::New(0x568);
        if (puStack_bc == (uint *)0x0) {
          puStack_bc = (uint *)0x0;
        }
        else {
          puStack_bc[0x154] = 0;
          puStack_bc[0x155] = 0;
          puStack_bc[0x156] = 0;
          puStack_bc[0x157] = 0;
          puStack_bc[0x158] = 0;
          puStack_bc[0x159] = 0;
        }
        puStack_ac = puStack_bc;
        if (puStack_bc == (uint *)0x0) {
          thunk_FUN_10082350(0);
          ExceptionList = local_c;
          return -0x7ff8fff2;
        }
        *puStack_bc = uVar9;
        (**(code **)(*param_1 + 0x14))(param_1,uVar9,0,puStack_bc + 1);
        thunk_FUN_10082350(0);
        uVar12 = 0;
        do {
          uVar2 = auStack_a0[uVar12];
          local_b4 = (**(code **)(*param_1 + 0x18))(param_1,uVar9,uVar2);
          uVar9 = 0;
          if (local_b4 != 0) {
            do {
              (**(code **)(*param_1 + 0x1c))(param_1,unaff_ESI,uVar2,uVar9,&local_b0);
              if (((((*(uint *)((int)in_ECX + 0x35) <= local_b0) &&
                    (*(uint **)((int)in_ECX + 0x3d) <= puStack_ac)) &&
                   (local_b0 <= *(uint *)((int)in_ECX + 0x39))) &&
                  ((puStack_ac <= *(uint **)((int)in_ECX + 0x41) &&
                   (*(uint *)((int)in_ECX + 0x45) <= uStack_a8)))) &&
                 ((uStack_a8 <= *(uint *)((int)in_ECX + 0x49) &&
                  ((FUN_10082a40(&local_b0), iStack_c4 < 1 ||
                   (iVar5 = FUN_1007b890(auStack_a4,0,iStack_c4), iVar5 == -1)))))) {
                FUN_10082940(auStack_a4);
              }
              uVar9 = uVar9 + 1;
            } while (uVar9 < local_b4);
          }
          uVar12 = uVar12 + 1;
          uVar9 = unaff_ESI;
        } while (uVar12 < 4);
        (**(code **)(*param_1 + 0x20))(param_1,unaff_ESI,&local_90);
        if (((int)local_b4 < 1) || (iVar5 = FUN_1007b890(auStack_74,0,local_b4), iVar5 == -1)) {
          FUN_10082940(auStack_74);
        }
        _qsort((void *)puStack_bc[0x154],puStack_bc[0x155],0x10,(_PtFuncCompare *)&LAB_10082160);
        iVar5 = FUN_10083680(puStack_bc,&local_b8);
        if ((iVar5 < 0) || ((int)puStack_bc[0x158] < 1)) {
          FUN_100835c0();
          crt::Delete(puStack_bc);
        }
        else {
          iVar5 = FUN_10082a00(&puStack_ac);
          if (iVar5 < 0) {
            thunk_FUN_10082350(0);
            ExceptionList = local_c;
            return iVar5;
          }
        }
        uVar9 = unaff_ESI + 1;
      } while (uVar9 < uStack_a8);
    }
    iVar5 = 1;
    bVar4 = true;
    iStack_c4 = 0;
    if (0 < *(int *)((int)in_ECX + 0x55)) {
      do {
        iVar11 = *(int *)(*(int *)((int)in_ECX + 0x51) + iStack_c4 * 4);
        if (iVar5 < *(int *)((int)in_ECX + 0x55)) {
          iVar10 = iVar5;
          do {
            iVar6 = crt::stricmp((char *)(iVar11 + 0x204),
                                 (char *)(*(int *)(*(int *)((int)in_ECX + 0x51) + iVar10 * 4) +
                                         0x204));
            if (iVar6 == 0) {
              bVar4 = false;
              goto LAB_10083b37;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < *(int *)((int)in_ECX + 0x55));
        }
        iStack_c4 = iStack_c4 + 1;
        iVar5 = iVar5 + 1;
      } while (iStack_c4 < *(int *)((int)in_ECX + 0x55));
    }
LAB_10083b37:
    iVar5 = 0;
    if (0 < *(int *)((int)in_ECX + 0x55)) {
LAB_10083b44:
      puVar3 = *(undefined4 **)(*(int *)((int)in_ECX + 0x51) + iVar5 * 4);
      pcVar8 = (char *)(puVar3 + 0x114);
      pcVar7 = (char *)(puVar3 + 0x81);
      iVar11 = (int)pcVar8 - (int)pcVar7;
      do {
        cVar1 = *pcVar7;
        pcVar7[iVar11] = cVar1;
        pcVar7 = pcVar7 + 1;
      } while (cVar1 != '\0');
      *(undefined1 *)(puVar3 + 0x12d) = 0;
      if (!bVar4) {
        StringCchPrintfA(acStack_70,100," (#%d)",*puVar3);
        iVar11 = 0x100;
        pcVar7 = pcVar8;
        do {
          if (*pcVar7 == '\0') {
            if (iVar11 != 0) {
              iVar10 = 0x100 - (0x100 - iVar11);
              pcVar8 = pcVar8 + (0x100 - iVar11);
              if (iVar10 != 0) {
                iVar11 = -(int)pcVar8;
                goto LAB_10083bc0;
              }
            }
            break;
          }
          pcVar7 = pcVar7 + 1;
          iVar11 = iVar11 + -1;
        } while (iVar11 != 0);
      }
      goto LAB_10083bd7;
    }
LAB_10083be3:
    thunk_FUN_10082350(0);
    iVar5 = 0;
  }
  ExceptionList = local_c;
  return iVar5;
  while( true ) {
    *pcVar8 = pcVar8[(int)(acStack_70 + iVar11)];
    pcVar8 = pcVar8 + 1;
    iVar10 = iVar10 + -1;
    if (iVar10 == 0) break;
LAB_10083bc0:
    if (pcVar8[(int)(acStack_70 + iVar11)] == '\0') {
      if (iVar10 != 0) goto LAB_10083bd4;
      break;
    }
  }
  pcVar8 = pcVar8 + -1;
LAB_10083bd4:
  *pcVar8 = '\0';
LAB_10083bd7:
  iVar5 = iVar5 + 1;
  if (*(int *)((int)in_ECX + 0x55) <= iVar5) goto LAB_10083be3;
  goto LAB_10083b44;
}

/* ---- 10083c10 FUN_10083c10  size=58  callers=6  [library] ----
 */
undefined * FUN_10083c10(void)

{
  if ((DAT_10141548 & 1) == 0) {
    DAT_10141548 = DAT_10141548 | 1;
    FUN_10083140();
    AtExit((_func_4879 *)&LAB_100e4c40);
  }
  return &DAT_101414e8;
}

/* ---- 10083c80 FUN_10083c80  size=317  callers=0  [library] ----
 */
uint FUN_10083c80(void)

{
  int iVar1;
  float *in_ECX;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  if (*in_ECX < 1.0) {
    if (*in_ECX < 0.0 == (*in_ECX == 0.0)) {
      uVar3 = FUN_100c7c84();
    }
    else {
      uVar3 = 0;
    }
  }
  else {
    uVar3 = 0xff;
  }
  if (in_ECX[1] < 1.0) {
    if (in_ECX[1] < 0.0 == (in_ECX[1] == 0.0)) {
      uVar2 = FUN_100c7c84();
    }
    else {
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 0xff;
  }
  if (in_ECX[2] < 1.0) {
    if (in_ECX[2] < 0.0 == (in_ECX[2] == 0.0)) {
      uVar4 = FUN_100c7c84();
    }
    else {
      uVar4 = 0;
    }
  }
  else {
    uVar4 = 0xff;
  }
  if (1.0 <= in_ECX[3]) {
    return ((uVar3 | 0xff00) << 8 | uVar2) << 8 | uVar4;
  }
  if (in_ECX[3] < 0.0 != (in_ECX[3] == 0.0)) {
    return (uVar3 << 8 | uVar2) << 8 | uVar4;
  }
  iVar1 = FUN_100c7c84();
  return ((iVar1 << 8 | uVar3) << 8 | uVar2) << 8 | uVar4;
}

/* ---- 10083e10 StringCopyWorkerW  size=92  callers=4  [reversed] ----
 */
/* samp-re: reversed */

undefined4 StringCopyWorkerW(short *param_1,int param_2,short *param_3)

{
  undefined4 uVar1;
  short *psVar2;
  
  uVar1 = 0;
  if (param_2 == 0) {
    return 0x80070057;
  }
  do {
    psVar2 = param_1;
    if (*param_3 == 0) {
      if (param_2 == 0) {
        psVar2 = psVar2 + -1;
        uVar1 = 0x8007007a;
      }
      *psVar2 = 0;
      return uVar1;
    }
    *psVar2 = *param_3;
    param_3 = param_3 + 1;
    param_2 = param_2 + -1;
    param_1 = psVar2 + 1;
  } while (param_2 != 0);
  *psVar2 = 0;
  return 0x8007007a;
}

/* ---- 10083e70 StringVPrintfWorkerW  size=90  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 StringVPrintfWorkerW(wchar_t *param_1,int param_2,wchar_t *param_3,va_list param_4)

{
  uint _Count;
  uint uVar1;
  undefined4 uVar2;
  
  if (param_2 == 0) {
    return 0x80070057;
  }
  _Count = param_2 - 1;
  uVar1 = FID_conflict_vswprintf(param_1,_Count,param_3,param_4);
  if (((int)uVar1 < 0) || (_Count < uVar1)) {
    uVar2 = 0x8007007a;
    param_1[_Count] = L'\0';
  }
  else {
    uVar2 = 0;
    if (uVar1 == _Count) {
      param_1[_Count] = L'\0';
      return uVar2;
    }
  }
  return uVar2;
}

/* ---- 10083f40 CDXUTControl::OnFocusIn  size=5  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTControl::OnFocusIn(void)

{
  int in_ECX;
  
  *(undefined1 *)(in_ECX + 6) = 1;
  return;
}

/* ---- 10083f50 CDXUTControl::OnFocusOut  size=5  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTControl::OnFocusOut(void)

{
  int in_ECX;
  
  *(undefined1 *)(in_ECX + 6) = 0;
  return;
}

/* ---- 10084050 Dummy_ScriptApplyDigitSubstitution  size=8  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ScriptApplyDigitSubstitution(void)

{
  return 0x80004001;
}

/* ---- 10084060 Dummy_ScriptStringAnalyse  size=8  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ScriptStringAnalyse(void)

{
  return 0x80004001;
}

/* ---- 10084070 Dummy_ScriptStringCPtoX  size=8  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ScriptStringCPtoX(void)

{
  return 0x80004001;
}

/* ---- 10084080 Dummy_ScriptStringXtoCP  size=8  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ScriptStringXtoCP(void)

{
  return 0x80004001;
}

/* ---- 10084090 Dummy_ScriptStringFree  size=8  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ScriptStringFree(void)

{
  return 0x80004001;
}

/* ---- 100840a0 Dummy_ScriptString_pLogAttr  size=5  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ScriptString_pLogAttr(void)

{
  return 0;
}

/* ---- 100840b0 Dummy_ScriptString_pcOutChars  size=5  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ScriptString_pcOutChars(void)

{
  return 0;
}

/* ---- 100840c0 Dummy_ImmLockIMC  size=5  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ImmLockIMC(void)

{
  return 0;
}

/* ---- 100840d0 Dummy_ImmUnlockIMC  size=5  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ImmUnlockIMC(void)

{
  return 0;
}

/* ---- 100840e0 Dummy_ImmLockIMCC  size=5  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ImmLockIMCC(void)

{
  return 0;
}

/* ---- 100840f0 Dummy_ImmUnlockIMCC  size=5  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ImmUnlockIMCC(void)

{
  return 0;
}

/* ---- 10084100 Dummy_ImmDisableTextFrameService  size=8  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ImmDisableTextFrameService(void)

{
  return 1;
}

/* ---- 10084110 Dummy_ImmGetCompositionStringW  size=8  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ImmGetCompositionStringW(void)

{
  return 0xfffffffe;
}

/* ---- 10084120 Dummy_ImmGetCandidateListW  size=5  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ImmGetCandidateListW(void)

{
  return 0;
}

/* ---- 10084130 Dummy_ImmGetContext  size=5  callers=8  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ImmGetContext(void)

{
  return 0;
}

/* ---- 10084140 Dummy_ImmReleaseContext  size=5  callers=8  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ImmReleaseContext(void)

{
  return 0;
}

/* ---- 10084150 Dummy_ImmAssociateContext  size=5  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ImmAssociateContext(void)

{
  return 0;
}

/* ---- 10084160 Dummy_ImmGetOpenStatus  size=5  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ImmGetOpenStatus(void)

{
  return 0;
}

/* ---- 10084170 Dummy_ImmSetOpenStatus  size=5  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ImmSetOpenStatus(void)

{
  return 0;
}

/* ---- 10084180 Dummy_ImmGetConversionStatus  size=5  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ImmGetConversionStatus(void)

{
  return 0;
}

/* ---- 10084190 Dummy_ImmGetDefaultIMEWnd  size=5  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ImmGetDefaultIMEWnd(void)

{
  return 0;
}

/* ---- 100841a0 Dummy_ImmGetIMEFileNameA  size=5  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ImmGetIMEFileNameA(void)

{
  return 0;
}

/* ---- 100841b0 Dummy_ImmGetVirtualKey  size=5  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ImmGetVirtualKey(void)

{
  return 0;
}

/* ---- 100841c0 Dummy_ImmNotifyIME  size=5  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ImmNotifyIME(void)

{
  return 0;
}

/* ---- 100841d0 Dummy_ImmSetConversionStatus  size=5  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ImmSetConversionStatus(void)

{
  return 0;
}

/* ---- 100841e0 Dummy_ImmSimulateHotKey  size=5  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ImmSimulateHotKey(void)

{
  return 0;
}

/* ---- 100841f0 Dummy_ImmIsIME  size=5  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ImmIsIME(void)

{
  return 0;
}

/* ---- 10084200 Dummy_GetReadingString  size=1  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_GetReadingString(void)

{
  return 0;
}

/* ---- 10084210 Dummy_ShowReadingWindow  size=5  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_ShowReadingWindow(void)

{
  return 0;
}

/* ---- 10084220 Dummy_VerQueryValueA  size=5  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_VerQueryValueA(void)

{
  return 0;
}

/* ---- 10084230 Dummy_GetFileVersionInfoA  size=5  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_GetFileVersionInfoA(void)

{
  return 0;
}

/* ---- 10084240 Dummy_GetFileVersionInfoSizeA  size=5  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 Dummy_GetFileVersionInfoSizeA(void)

{
  return 0;
}

/* ---- 100842b0 CDXUTDialog::SetCallback  size=23  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTDialog::SetCallback(undefined4 param_1,undefined4 param_2)

{
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 0x13e) = param_1;
  *(undefined4 *)(in_ECX + 0x142) = param_2;
  return;
}

/* ---- 100842d0 CDXUTDialog::SendEvent  size=49  callers=17  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTDialog::SendEvent(undefined4 param_1,char param_2,int param_3)

{
  char *in_ECX;
  
  if ((*(code **)(in_ECX + 0x13e) != (code *)0x0) && ((param_2 != '\0' || (*in_ECX != '\0')))) {
    (**(code **)(in_ECX + 0x13e))
              (param_1,*(undefined4 *)(param_3 + 0x2c),param_3,*(undefined4 *)(in_ECX + 0x142));
  }
  return;
}

/* ---- 10084320 CDXUTDialog::RequestFocus  size=57  callers=13  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTDialog::RequestFocus(int *param_1)

{
  char cVar1;
  
  if (g_101424D0 != param_1) {
    cVar1 = (**(code **)(*param_1 + 0x1c))();
    if (cVar1 != '\0') {
      if (g_101424D0 != (int *)0x0) {
        (**(code **)(*g_101424D0 + 0x24))();
      }
      (**(code **)(*param_1 + 0x20))();
      g_101424D0 = param_1;
    }
  }
  return;
}

/* ---- 10084360 CDXUTDialog::DrawRect  size=505  callers=3  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTDialog::DrawRect(int *param_1,undefined4 param_2)

{
  int *piVar1;
  int in_ECX;
  int *piVar2;
  undefined4 uVar3;
  undefined4 uStack_a4;
  int *piStack_a0;
  undefined4 uStack_9c;
  tagRECT local_80;
  float local_70;
  float local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  float local_54;
  float local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  float local_38;
  float local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  float local_1c;
  float local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  local_80.left = *param_1;
  local_80.top = param_1[1];
  local_80.right = param_1[2];
  local_80.bottom = param_1[3];
  uStack_9c = 0x100843a7;
  OffsetRect(&local_80,*(int *)(in_ECX + 0x116),*(int *)(in_ECX + 0x11a));
  if (*(char *)(in_ECX + 0x14) != '\0') {
    uStack_9c = 0x100843be;
    OffsetRect(&local_80,0,*(int *)(in_ECX + 0x126));
  }
  local_60 = param_2;
  local_70 = (float)local_80.left - 0.5;
  local_44 = param_2;
  local_28 = param_2;
  local_c = param_2;
  local_68 = 0x3f000000;
  local_64 = 0x3f800000;
  local_5c = 0;
  local_58 = 0;
  local_6c = (float)local_80.top - 0.5;
  local_4c = 0x3f000000;
  local_48 = 0x3f800000;
  local_40 = 0;
  local_3c = 0;
  local_30 = 0x3f000000;
  local_2c = 0x3f800000;
  local_24 = 0;
  local_54 = (float)local_80.right - 0.5;
  local_20 = 0;
  local_14 = 0x3f000000;
  local_10 = 0x3f800000;
  local_8 = 0;
  local_4 = 0;
  local_34 = (float)local_80.bottom - 0.5;
  piVar1 = *(int **)(*(int *)(in_ECX + 0x13a) + 0x20);
  local_50 = local_6c;
  local_38 = local_54;
  local_1c = local_70;
  local_18 = local_34;
  (**(code **)(**(int **)(*(int *)(in_ECX + 0x13a) + 4) + 0x28))();
  uStack_9c = 0x100844d4;
  (**(code **)(*piVar1 + 0x160))();
  uStack_9c = g_10102BF8;
  uStack_a4 = 0x100844e4;
  piStack_a0 = piVar1;
  (**(code **)(*piVar1 + 0x164))();
  uStack_a4 = 3;
  (**(code **)(*piVar1 + 0x10c))(piVar1,0,1);
  (**(code **)(*piVar1 + 0x10c))(piVar1,0,4,3);
  (**(code **)(*piVar1 + 0x14c))(piVar1,6,2,&uStack_a4,0x1c);
  (**(code **)(*piVar1 + 0x10c))(piVar1,0,1,4);
  uVar3 = 4;
  piVar2 = piVar1;
  (**(code **)(*piVar1 + 0x10c))(piVar1,0,4,4);
  (**(code **)(*piVar1 + 0x15c))(piVar1,uVar3);
  (**(code **)(*piVar2 + 8))(piVar2);
  return 0;
}

/* ---- 10084690 CDXUTDialog::SetBackgroundColors  size=43  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTDialog::SetBackgroundColors
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 0x12a) = param_1;
  *(undefined4 *)(in_ECX + 0x12e) = param_2;
  *(undefined4 *)(in_ECX + 0x132) = param_3;
  *(undefined4 *)(in_ECX + 0x136) = param_4;
  return;
}

/* ---- 100846f0 CDXUTDialog::ClearFocus  size=31  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTDialog::ClearFocus(void)

{
  if (g_101424D0 != (int *)0x0) {
    (**(code **)(*g_101424D0 + 0x24))();
    g_101424D0 = (int *)0x0;
  }
                    /* WARNING: Could not recover jumptable at 0x10084709. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  ReleaseCapture();
  return;
}

/* ---- 10084710 CDXUTControl::UpdateRects  size=33  callers=4  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTControl::UpdateRects(void)

{
  int in_ECX;
  
  SetRect((LPRECT)(in_ECX + 0x3d),*(int *)(in_ECX + 8),*(int *)(in_ECX + 0xc),
          *(int *)(in_ECX + 0x10) + *(int *)(in_ECX + 8),
          *(int *)(in_ECX + 0x14) + *(int *)(in_ECX + 0xc));
  return;
}

/* ---- 10084740 CDXUTButton::HandleKeyboard  size=96  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTButton::HandleKeyboard(int param_1,int param_2)

{
  int in_ECX;
  
  if ((*(char *)(in_ECX + 0x3c) != '\0') && (*(char *)(in_ECX + 4) != '\0')) {
    if (param_1 == 0x100) {
      if (param_2 == 0x20) {
        *(undefined1 *)(in_ECX + 0x151) = 1;
        return 1;
      }
    }
    else if ((param_1 == 0x101) && (param_2 == 0x20)) {
      if (*(char *)(in_ECX + 0x151) == '\x01') {
        *(undefined1 *)(in_ECX + 0x151) = 0;
        CDXUTDialog::SendEvent(0x101,1,in_ECX);
      }
      return 1;
    }
  }
  return 0;
}

/* ---- 100847a0 CDXUTButton::HandleMouse  size=199  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTButton::HandleMouse(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  HWND hWnd;
  int *in_ECX;
  
  if ((char)in_ECX[0xf] == '\0') {
    return 0;
  }
  if ((char)in_ECX[1] == '\0') {
    return 0;
  }
  if (param_1 != 0x201) {
    if (param_1 == 0x202) {
      if (*(char *)((int)in_ECX + 0x151) == '\0') {
        return 0;
      }
      *(undefined1 *)((int)in_ECX + 0x151) = 0;
      ReleaseCapture();
      if (*(char *)(in_ECX[6] + 1) == '\0') {
        CDXUTDialog::ClearFocus();
      }
      iVar1 = (**(code **)(*in_ECX + 0x34))(param_2,param_3);
      if (iVar1 != 0) {
        CDXUTDialog::SendEvent(0x101,1,in_ECX);
      }
      return 1;
    }
    if (param_1 != 0x203) {
      return 0;
    }
  }
  iVar1 = (**(code **)(*in_ECX + 0x34))(param_2,param_3);
  if (iVar1 == 0) {
    return 0;
  }
  *(undefined1 *)((int)in_ECX + 0x151) = 1;
  hWnd = (HWND)DXUTGetHWND();
  SetCapture(hWnd);
  CDXUTDialog::SendEvent(0x102,1,in_ECX);
  if (*(char *)((int)in_ECX + 6) == '\0') {
    CDXUTDialog::RequestFocus(in_ECX);
  }
  return 1;
}

/* ---- 100848e0 FUN_100848e0  size=173  callers=0  [library] ----
 */
undefined4 FUN_100848e0(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  HWND hWnd;
  int *in_ECX;
  
  if ((char)in_ECX[0xf] == '\0') {
    return 0;
  }
  if ((char)in_ECX[1] == '\0') {
    return 0;
  }
  if (param_1 != 0x201) {
    if (param_1 == 0x202) {
      if (*(char *)((int)in_ECX + 0x151) == '\0') {
        return 0;
      }
      *(undefined1 *)((int)in_ECX + 0x151) = 0;
      ReleaseCapture();
      iVar1 = (**(code **)(*in_ECX + 0x34))(param_2,param_3);
      if (iVar1 != 0) {
        (**(code **)(*in_ECX + 0x50))(*(char *)((int)in_ECX + 0x152) == '\0',1);
      }
      return 1;
    }
    if (param_1 != 0x203) {
      return 0;
    }
  }
  iVar1 = (**(code **)(*in_ECX + 0x34))(param_2,param_3);
  if (iVar1 == 0) {
    return 0;
  }
  *(undefined1 *)((int)in_ECX + 0x151) = 1;
  hWnd = (HWND)DXUTGetHWND();
  SetCapture(hWnd);
  if (*(char *)((int)in_ECX + 6) == '\0') {
    CDXUTDialog::RequestFocus(in_ECX);
  }
  return 1;
}

/* ---- 100849b0 FUN_100849b0  size=66  callers=0  [library] ----
 */
undefined4 FUN_100849b0(LONG param_1,LONG param_2)

{
  POINT pt;
  POINT pt_00;
  BOOL BVar1;
  int in_ECX;
  
  pt.y = param_2;
  pt.x = param_1;
  BVar1 = PtInRect((RECT *)(in_ECX + 0x3d),pt);
  if (BVar1 == 0) {
    pt_00.y = param_2;
    pt_00.x = param_1;
    BVar1 = PtInRect((RECT *)(in_ECX + 0x153),pt_00);
    if (BVar1 == 0) {
      return 0;
    }
  }
  return 1;
}

/* ---- 10084aa0 CDXUTSlider::ContainsPoint  size=63  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTSlider::ContainsPoint(LONG param_1,LONG param_2)

{
  POINT pt;
  POINT pt_00;
  BOOL BVar1;
  int in_ECX;
  
  pt.y = param_2;
  pt.x = param_1;
  BVar1 = PtInRect((RECT *)(in_ECX + 0x3d),pt);
  if (BVar1 == 0) {
    pt_00.y = param_2;
    pt_00.x = param_1;
    BVar1 = PtInRect((RECT *)(in_ECX + 0x66),pt_00);
    if (BVar1 == 0) {
      return 0;
    }
  }
  return 1;
}

/* ---- 10084ae0 CDXUTSlider::UpdateRects  size=149  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTSlider::UpdateRects(void)

{
  LPRECT lprc;
  int iVar1;
  int in_ECX;
  
  CDXUTControl::UpdateRects();
  lprc = (LPRECT)(in_ECX + 0x66);
  lprc->left = *(LONG *)(in_ECX + 0x3d);
  *(undefined4 *)(in_ECX + 0x6a) = *(undefined4 *)(in_ECX + 0x41);
  *(undefined4 *)(in_ECX + 0x6e) = *(undefined4 *)(in_ECX + 0x45);
  *(undefined4 *)(in_ECX + 0x72) = *(undefined4 *)(in_ECX + 0x49);
  iVar1 = lprc->left;
  *(int *)(in_ECX + 0x6e) = (*(int *)(in_ECX + 0x72) - *(int *)(in_ECX + 0x6a)) + iVar1;
  OffsetRect(lprc,-((*(int *)(in_ECX + 0x6e) - iVar1) / 2),0);
  iVar1 = FUN_100c7c84();
  *(int *)(in_ECX + 0x61) = iVar1;
  OffsetRect(lprc,iVar1,0);
  return;
}

/* ---- 10084b80 CDXUTSlider::ValueFromPos  size=73  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTSlider::ValueFromPos(void)

{
  int in_ECX;
  
  FUN_100c7c84(*(int *)(in_ECX + 0x45) - *(int *)(in_ECX + 0x3d),*(undefined4 *)(in_ECX + 0x51));
  return;
}

/* ---- 10084bd0 CDXUTSlider::SetValueInternal  size=63  callers=4  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTSlider::SetValueInternal(int param_1,undefined4 param_2)

{
  int *in_ECX;
  
  if (param_1 < *(int *)((int)in_ECX + 0x51)) {
    param_1 = *(int *)((int)in_ECX + 0x51);
  }
  if (*(int *)((int)in_ECX + 0x55) < param_1) {
    param_1 = *(int *)((int)in_ECX + 0x55);
  }
  if (param_1 != *(int *)((int)in_ECX + 0x4d)) {
    *(int *)((int)in_ECX + 0x4d) = param_1;
    (**(code **)(*in_ECX + 0x4c))();
    CDXUTDialog::SendEvent(0x501,param_2,in_ECX);
  }
  return;
}

/* ---- 10084c10 CDXUTScrollBar::UpdateThumbRect  size=143  callers=13  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTScrollBar::UpdateThumbRect(void)

{
  int iVar1;
  int iVar2;
  int in_ECX;
  int iVar3;
  
  iVar2 = *(int *)(in_ECX + 0x92);
  iVar3 = *(int *)(in_ECX + 0x9a) - *(int *)(in_ECX + 0x96);
  if (iVar2 < iVar3) {
    if (((*(int *)(in_ECX + 0x7a) - *(int *)(in_ECX + 0x72)) * iVar2) / iVar3 < 9) {
      iVar1 = 8;
    }
    else {
      iVar1 = ((*(int *)(in_ECX + 0x7a) - *(int *)(in_ECX + 0x72)) * iVar2) / iVar3;
    }
    *(undefined1 *)(in_ECX + 0x4d) = 1;
    iVar2 = (((*(int *)(in_ECX + 0x7a) - *(int *)(in_ECX + 0x72)) - iVar1) *
            (*(int *)(in_ECX + 0x8e) - *(int *)(in_ECX + 0x96))) / (iVar3 - iVar2) +
            *(int *)(in_ECX + 0x72);
    *(int *)(in_ECX + 0x82) = iVar2;
    *(int *)(in_ECX + 0x8a) = iVar2 + iVar1;
    return;
  }
  *(undefined1 *)(in_ECX + 0x4d) = 0;
  *(undefined4 *)(in_ECX + 0x8a) = *(undefined4 *)(in_ECX + 0x82);
  return;
}

/* ---- 10084ca0 CDXUTScrollBar::ShowItem  size=64  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTScrollBar::ShowItem(int param_1)

{
  int in_ECX;
  
  if (param_1 < 0) {
    param_1 = 0;
  }
  if (*(int *)(in_ECX + 0x9a) <= param_1) {
    param_1 = *(int *)(in_ECX + 0x9a) + -1;
  }
  if (*(int *)(in_ECX + 0x8e) <= param_1) {
    if (param_1 < *(int *)(in_ECX + 0x8e) + *(int *)(in_ECX + 0x92)) goto LAB_10084cd7;
    param_1 = (param_1 - *(int *)(in_ECX + 0x92)) + 1;
  }
  *(int *)(in_ECX + 0x8e) = param_1;
LAB_10084cd7:
  UpdateThumbRect();
  return;
}

/* ---- 10084ce0 CDXUTScrollBar::HandleKeyboard  size=5  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined1 CDXUTScrollBar::HandleKeyboard(void)

{
  return 0;
}

/* ---- 10084cf0 CDXUTScrollBar::Cap  size=67  callers=10  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTScrollBar::Cap(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 0x96);
  if (iVar1 <= *(int *)(in_ECX + 0x8e)) {
    iVar2 = *(int *)(in_ECX + 0x9a);
    iVar3 = *(int *)(in_ECX + 0x92);
    if (iVar3 < iVar2 - iVar1) {
      if (iVar3 + *(int *)(in_ECX + 0x8e) <= iVar2) {
        return;
      }
      *(int *)(in_ECX + 0x8e) = iVar2 - iVar3;
      return;
    }
  }
  *(int *)(in_ECX + 0x8e) = iVar1;
  return;
}

/* ---- 10084d60 CDXUTEditBox::PlaceCaret  size=209  callers=8  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTEditBox::PlaceCaret(int param_1)

{
  int iVar1;
  int in_ECX;
  int iVar2;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  undefined1 local_4 [4];
  
  iVar2 = param_1;
  *(int *)(in_ECX + 0x119) = param_1;
  CUniBuffer::CPtoX(*(undefined4 *)(in_ECX + 0x122),0,&local_c);
  CUniBuffer::CPtoX(iVar2,0,&local_10);
  iVar1 = lstrlenW(*(LPCWSTR *)(in_ECX + 0x4d));
  if (iVar2 == iVar1) {
    local_14 = local_10;
  }
  else {
    CUniBuffer::CPtoX(iVar2,1,&local_14);
  }
  if (local_10 < local_c) {
    *(int *)(in_ECX + 0x122) = iVar2;
    return;
  }
  if ((*(int *)(in_ECX + 0x70) - *(int *)(in_ECX + 0x68)) + local_c < local_14) {
    iVar2 = (*(int *)(in_ECX + 0x68) - *(int *)(in_ECX + 0x70)) + local_14;
    CUniBuffer::XtoCP(iVar2,&param_1,local_4);
    CUniBuffer::CPtoX(param_1,0,&local_8);
    if (local_8 < iVar2) {
      param_1 = param_1 + 1;
    }
    *(int *)(in_ECX + 0x122) = param_1;
  }
  return;
}

/* ---- 10084e40 FUN_10084e40  size=42  callers=0  [library] ----
 */
void FUN_10084e40(void)

{
  int in_ECX;
  
  FUN_1009b2f0();
  *(undefined4 *)(in_ECX + 0x122) = 0;
  CDXUTEditBox::PlaceCaret(0);
  *(undefined4 *)(in_ECX + 0x11e) = 0;
  return;
}

/* ---- 10084e70 CDXUTEditBox::SetText  size=84  callers=7  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTEditBox::SetText(undefined4 param_1,char param_2)

{
  int iVar1;
  int in_ECX;
  
  CUniBuffer::SetTextAnsi(param_1);
  *(undefined4 *)(in_ECX + 0x122) = 0;
  iVar1 = lstrlenW(*(LPCWSTR *)(in_ECX + 0x4d));
  PlaceCaret(iVar1);
  if (param_2 != '\0') {
    *(undefined4 *)(in_ECX + 0x11e) = 0;
    return;
  }
  *(undefined4 *)(in_ECX + 0x11e) = *(undefined4 *)(in_ECX + 0x119);
  return;
}

/* ---- 10084ed0 WideToAnsi  size=101  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 * WideToAnsi(LPCWSTR param_1)

{
  int cchWideChar;
  int iVar1;
  undefined4 *puVar2;
  LPSTR pCVar3;
  int iVar4;
  LPCSTR pCVar5;
  LPBOOL pBVar6;
  
  pBVar6 = (LPBOOL)0x0;
  pCVar5 = (LPCSTR)0x0;
  iVar4 = 0;
  pCVar3 = (LPSTR)0x0;
  puVar2 = &g_10141A78;
  for (iVar1 = 0x200; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  iVar1 = FUN_100cb36e(param_1);
  iVar1 = WideCharToMultiByte(0,0,param_1,iVar1,pCVar3,iVar4,pCVar5,pBVar6);
  if (iVar1 < 0x801) {
    pBVar6 = (LPBOOL)0x0;
    pCVar5 = (LPCSTR)0x0;
    pCVar3 = (LPSTR)&g_10141A78;
    iVar4 = iVar1;
    cchWideChar = FUN_100cb36e(param_1);
    WideCharToMultiByte(0,0,param_1,cchWideChar,pCVar3,iVar4,pCVar5,pBVar6);
    *(undefined1 *)((int)&g_10141A78 + iVar1) = 0;
  }
  return &g_10141A78;
}

/* ---- 10084f40 CDXUTEditBox::GetText  size=13  callers=4  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTEditBox::GetText(void)

{
  int in_ECX;
  
  WideToAnsi(*(undefined4 *)(in_ECX + 0x4d));
  return;
}

/* ---- 10084f50 CDXUTEditBox::DeleteSelectionText  size=79  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTEditBox::DeleteSelectionText(void)

{
  int iVar1;
  int in_ECX;
  int iVar2;
  int iVar3;
  
  iVar1 = *(int *)(in_ECX + 0x119);
  iVar2 = *(int *)(in_ECX + 0x11e);
  iVar3 = iVar1;
  if ((iVar2 <= iVar1) && (iVar3 = iVar2, iVar2 < iVar1)) {
    iVar2 = iVar1;
  }
  PlaceCaret(iVar3);
  *(undefined4 *)(in_ECX + 0x11e) = *(undefined4 *)(in_ECX + 0x119);
  if (iVar3 < iVar2) {
    iVar2 = iVar2 - iVar3;
    do {
      CUniBuffer::RemoveChar(iVar3);
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return;
}

/* ---- 10084fa0 CDXUTEditBox::UpdateRects  size=304  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTEditBox::UpdateRects(void)

{
  LONG *pLVar1;
  LPRECT lprc;
  int in_ECX;
  
  CDXUTControl::UpdateRects();
  pLVar1 = (LONG *)(in_ECX + 0x3d);
  lprc = (LPRECT)(in_ECX + 0x68);
  lprc->left = *pLVar1;
  *(undefined4 *)(in_ECX + 0x6c) = *(undefined4 *)(in_ECX + 0x41);
  *(undefined4 *)(in_ECX + 0x70) = *(undefined4 *)(in_ECX + 0x45);
  *(undefined4 *)(in_ECX + 0x74) = *(undefined4 *)(in_ECX + 0x49);
  InflateRect(lprc,-*(int *)(in_ECX + 0x60),-*(int *)(in_ECX + 0x60));
  *(LONG *)(in_ECX + 0x78) = lprc->left;
  *(undefined4 *)(in_ECX + 0x7c) = *(undefined4 *)(in_ECX + 0x6c);
  *(undefined4 *)(in_ECX + 0x80) = *(undefined4 *)(in_ECX + 0x70);
  *(undefined4 *)(in_ECX + 0x84) = *(undefined4 *)(in_ECX + 0x74);
  SetRect((LPRECT)(in_ECX + 0x88),*pLVar1,*(int *)(in_ECX + 0x41),lprc->left,*(int *)(in_ECX + 0x6c)
         );
  SetRect((LPRECT)(in_ECX + 0x98),lprc->left,*(int *)(in_ECX + 0x41),*(int *)(in_ECX + 0x70),
          *(int *)(in_ECX + 0x6c));
  SetRect((LPRECT)(in_ECX + 0xa8),*(int *)(in_ECX + 0x70),*(int *)(in_ECX + 0x41),
          *(int *)(in_ECX + 0x45),*(int *)(in_ECX + 0x6c));
  SetRect((LPRECT)(in_ECX + 0xb8),*pLVar1,*(int *)(in_ECX + 0x6c),lprc->left,*(int *)(in_ECX + 0x74)
         );
  SetRect((LPRECT)(in_ECX + 200),*(int *)(in_ECX + 0x70),*(int *)(in_ECX + 0x6c),
          *(int *)(in_ECX + 0x45),*(int *)(in_ECX + 0x74));
  SetRect((LPRECT)(in_ECX + 0xd8),*pLVar1,*(int *)(in_ECX + 0x74),lprc->left,*(int *)(in_ECX + 0x49)
         );
  SetRect((LPRECT)(in_ECX + 0xe8),lprc->left,*(int *)(in_ECX + 0x74),*(int *)(in_ECX + 0x70),
          *(int *)(in_ECX + 0x49));
  SetRect((LPRECT)(in_ECX + 0xf8),*(int *)(in_ECX + 0x70),*(int *)(in_ECX + 0x74),
          *(int *)(in_ECX + 0x45),*(int *)(in_ECX + 0x49));
  InflateRect(lprc,-*(int *)(in_ECX + 100),-*(int *)(in_ECX + 100));
  return;
}

/* ---- 100850d0 CDXUTEditBox::CopyToClipboard  size=185  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTEditBox::CopyToClipboard(void)

{
  BOOL BVar1;
  int iVar2;
  HGLOBAL hMem;
  undefined4 *puVar3;
  int in_ECX;
  uint uVar4;
  uint uVar5;
  int iVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  int iVar6;
  
  if ((*(int *)(in_ECX + 0x119) != *(int *)(in_ECX + 0x11e)) &&
     (BVar1 = OpenClipboard((HWND)0x0), BVar1 != 0)) {
    EmptyClipboard();
    iVar2 = lstrlenW(*(LPCWSTR *)(in_ECX + 0x4d));
    hMem = GlobalAlloc(2,iVar2 * 2 + 2);
    if (hMem != (HGLOBAL)0x0) {
      puVar3 = GlobalLock(hMem);
      if (puVar3 != (undefined4 *)0x0) {
        iVar2 = *(int *)(in_ECX + 0x119);
        iVar6 = *(int *)(in_ECX + 0x11e);
        iVar7 = iVar2;
        if ((iVar6 <= iVar2) && (iVar7 = iVar6, iVar6 < iVar2)) {
          iVar6 = iVar2;
        }
        uVar5 = iVar6 - iVar7;
        if (0 < (int)uVar5) {
          puVar8 = (undefined4 *)(*(int *)(in_ECX + 0x4d) + iVar7 * 2);
          puVar9 = puVar3;
          for (uVar4 = (uVar5 & 0x7fffffff) >> 1; uVar4 != 0; uVar4 = uVar4 - 1) {
            *puVar9 = *puVar8;
            puVar8 = puVar8 + 1;
            puVar9 = puVar9 + 1;
          }
          for (uVar4 = uVar5 * 2 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
            *(undefined1 *)puVar9 = *(undefined1 *)puVar8;
            puVar8 = (undefined4 *)((int)puVar8 + 1);
            puVar9 = (undefined4 *)((int)puVar9 + 1);
          }
        }
        *(undefined2 *)((int)puVar3 + uVar5 * 2) = 0;
        GlobalUnlock(hMem);
      }
      SetClipboardData(0xd,hMem);
    }
    CloseClipboard();
    if (hMem != (HGLOBAL)0x0) {
      GlobalFree(hMem);
    }
  }
  return;
}

/* ---- 10085190 CDXUTEditBox::PasteFromClipboard  size=122  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTEditBox::PasteFromClipboard(void)

{
  char cVar1;
  BOOL BVar2;
  HANDLE hMem;
  LPCWSTR lpString;
  int iVar3;
  int in_ECX;
  
  DeleteSelectionText();
  BVar2 = OpenClipboard((HWND)0x0);
  if (BVar2 == 0) {
    return;
  }
  hMem = GetClipboardData(0xd);
  if ((hMem != (HANDLE)0x0) && (lpString = GlobalLock(hMem), lpString != (LPCWSTR)0x0)) {
    cVar1 = CUniBuffer::InsertString(*(undefined4 *)(in_ECX + 0x119),lpString,0xffffffff);
    if (cVar1 != '\0') {
      iVar3 = lstrlenW(lpString);
      PlaceCaret(iVar3 + *(int *)(in_ECX + 0x119));
    }
    *(undefined4 *)(in_ECX + 0x11e) = *(undefined4 *)(in_ECX + 0x119);
    GlobalUnlock(hMem);
  }
                    /* WARNING: Could not recover jumptable at 0x10085202. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  CloseClipboard();
  return;
}

/* ---- 10085210 PasswordMask  size=87  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined2 * PasswordMask(undefined4 param_1)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  undefined4 *puVar5;
  
  puVar5 = (undefined4 *)&g_101422C0;
  for (iVar2 = 0x7f; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar5 = 0;
    puVar5 = puVar5 + 1;
  }
  *(undefined2 *)puVar5 = 0;
  *(undefined1 *)((int)puVar5 + 2) = 0;
  uVar1 = FUN_100cb36e(param_1);
  if ((int)uVar1 < 0x100) {
    uVar3 = 0;
    if (uVar1 != 0) {
      puVar5 = (undefined4 *)&g_101422C0;
      for (uVar3 = uVar1 >> 1; uVar3 != 0; uVar3 = uVar3 - 1) {
        *puVar5 = 0x25cf25cf;
        puVar5 = puVar5 + 1;
      }
      for (uVar4 = (uint)((uVar1 & 1) != 0); uVar3 = uVar1, uVar4 != 0; uVar4 = uVar4 - 1) {
        *(undefined2 *)puVar5 = 0x25cf;
        puVar5 = (undefined4 *)((int)puVar5 + 2);
      }
    }
    (&g_101422C0)[uVar3] = 0;
  }
  return &g_101422C0;
}

/* ---- 10085270 FUN_10085270  size=20  callers=0  [library] ----
 */
void FUN_10085270(void)

{
  CUniBuffer::CUniBuffer(1);
  return;
}

/* ---- 100852a0 CDXUTIMEEditBox::SendKey  size=33  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTIMEEditBox::SendKey(BYTE param_1)

{
  keybd_event(param_1,'\0',0,0);
  keybd_event(param_1,'\0',2,0);
  return;
}

/* ---- 100852d0 CDXUTIMEEditBox::StaticOnCreateDevice  size=41  callers=3  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 CDXUTIMEEditBox::StaticOnCreateDevice(void)

{
  (*(code *)PTR_Dummy_ImmDisableTextFrameService_10102c28)(0xffffffff);
  g_10141568 = (*(code *)PTR_Dummy_ImmGetContext_10102c34)(_DAT_00c97c1c);
  (*(code *)PTR_Dummy_ImmReleaseContext_10102c38)(_DAT_00c97c1c,g_10141568);
  return 0;
}

/* ---- 10085300 CDXUTIMEEditBox::UpdateRects  size=99  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTIMEEditBox::UpdateRects(void)

{
  int iVar1;
  int in_ECX;
  
  if (g_10141570 != '\0') {
    iVar1 = *(int *)(in_ECX + 0x10);
    *(int *)(in_ECX + 0x10) = iVar1 + (*(int *)(in_ECX + 0x60) * -2 - *(int *)(in_ECX + 0x180));
    CDXUTEditBox::UpdateRects();
    *(int *)(in_ECX + 0x10) = iVar1;
    SetRect((LPRECT)(in_ECX + 0x184),*(int *)(in_ECX + 0x45),*(int *)(in_ECX + 0x41),
            *(int *)(in_ECX + 8) + iVar1,*(int *)(in_ECX + 0x49));
    *(int *)(in_ECX + 0x45) = *(int *)(in_ECX + 0x3d) + *(int *)(in_ECX + 0x10);
    return;
  }
  CDXUTEditBox::UpdateRects();
  return;
}

/* ---- 10085370 CDXUTIMEEditBox::GetImeId  size=606  callers=4  [reversed] ----
 * strings: 'TINTLGNT.IME'; 'CINTLGNT.IME'; 'MSTCIPHA.IME'; 'PINTLGNT.IME'
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 CDXUTIMEEditBox::GetImeId(uint param_1)

{
  int iVar1;
  SIZE_T SVar2;
  HANDLE pvVar3;
  LPVOID lpMem;
  uint uVar4;
  DWORD DVar5;
  SIZE_T dwBytes;
  uint uStack_420;
  undefined1 *puStack_41c;
  undefined4 uStack_418;
  CHAR aCStack_40c [12];
  undefined1 local_400 [1008];
  uint uStack_10;
  
  if (1 < param_1) {
    return 0;
  }
  if (g_10143944 == g_101424C0) goto LAB_100855bf;
  g_10143944 = g_101424C0;
  if (((g_101424C0 != 0xe0080404) && (g_101424C0 != 0xe0090404)) && (g_101424C0 != 0xe00e0804)) {
LAB_100853bb:
    _DAT_10143940 = 0;
    _g_1014393C = 0;
    return *(undefined4 *)(&g_1014393C + param_1 * 4);
  }
  uStack_418 = 0x3ff;
  puStack_41c = local_400;
  uStack_420 = g_101424C0;
  iVar1 = (*(code *)PTR_Dummy_ImmGetIMEFileNameA_10102c50)();
  if (iVar1 == 0) goto LAB_100853bb;
  if ((((PTR_Dummy_GetReadingString_10102c68 == (undefined *)0x0) &&
       (iVar1 = CompareStringA(0x409,1,aCStack_40c,-1,"TINTLGNT.IME",-1), iVar1 != 2)) &&
      ((iVar1 = CompareStringA(0x409,1,aCStack_40c,-1,"CINTLGNT.IME",-1), iVar1 != 2 &&
       ((iVar1 = CompareStringA(0x409,1,aCStack_40c,-1,"MSTCIPHA.IME",-1), iVar1 != 2 &&
        (iVar1 = CompareStringA(0x409,1,aCStack_40c,-1,"PINTLGNT.IME",-1), iVar1 != 2)))))) &&
     (iVar1 = CompareStringA(0x409,1,aCStack_40c,-1,"MSSCIPYA.IME",-1), iVar1 != 2)) {
    _DAT_10143940 = 0;
    _g_1014393C = 0;
    return *(undefined4 *)(&g_1014393C + param_1 * 4);
  }
  SVar2 = (*(code *)PTR_Dummy_GetFileVersionInfoSizeA_10102c78)(aCStack_40c,&stack0xfffffbec);
  if (SVar2 == 0) goto LAB_100855bf;
  DVar5 = 0;
  dwBytes = SVar2;
  pvVar3 = GetProcessHeap();
  lpMem = HeapAlloc(pvVar3,DVar5,dwBytes);
  param_1 = uStack_10;
  if (lpMem == (LPVOID)0x0) goto LAB_100855bf;
  iVar1 = (*(code *)PTR_Dummy_GetFileVersionInfoA_10102c74)
                    (&stack0xfffffbec,puStack_41c,SVar2,lpMem);
  if ((iVar1 == 0) ||
     (iVar1 = (*(code *)PTR_Dummy_VerQueryValueA_10102c70)
                        (lpMem,&DAT_100e635c,&uStack_420,&uStack_418), iVar1 == 0))
  goto LAB_100855aa;
  uVar4 = ((*(uint *)(uStack_420 + 8) & 0xff) << 8 | *(uint *)(uStack_420 + 8) & 0xffff0000) * 0x100
  ;
  if (PTR_Dummy_GetReadingString_10102c68 == (undefined *)0x0) {
    if ((short)g_101424C0 == 0x404) {
      if ((((uVar4 == 0x4020000) || (uVar4 == 0x4030000)) || (uVar4 == 0x4040000)) ||
         (((uVar4 == 0x5000000 || (uVar4 == 0x5010000)) ||
          ((uVar4 == 0x5020000 || (uVar4 == 0x6000000)))))) goto LAB_10085597;
    }
    else if (((short)g_101424C0 == 0x804) &&
            (((uVar4 == 0x4010000 || (uVar4 == 0x4020000)) || (uVar4 == 0x5030000))))
    goto LAB_10085597;
  }
  else {
LAB_10085597:
    _g_1014393C = g_101424C0 & 0xffff | uVar4;
    _DAT_10143940 = *(undefined4 *)(uStack_420 + 0xc);
  }
LAB_100855aa:
  DVar5 = 0;
  pvVar3 = GetProcessHeap();
  HeapFree(pvVar3,DVar5,lpMem);
  param_1 = uStack_10;
LAB_100855bf:
  return *(undefined4 *)(&g_1014393C + param_1 * 4);
}

/* ---- 100855d0 CDXUTIMEEditBox::CheckInputLocale  size=247  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTIMEEditBox::CheckInputLocale(void)

{
  wint_t wVar1;
  int iVar2;
  uint uVar3;
  WCHAR local_c;
  wint_t local_a;
  
  g_101424C0 = GetKeyboardLayout(0);
  if (g_10143948 == g_101424C0) {
    return;
  }
  uVar3 = (uint)g_101424C0 & 0x3ff;
  g_10143948 = g_101424C0;
  if (uVar3 == 4) {
    uVar3 = ((uint)g_101424C0 & 0xffff) >> 10;
    g_10141571 = '\x01';
    if (uVar3 == 1) {
      g_10102C9C = &DAT_10102c88;
      return;
    }
    if (uVar3 == 2) {
      g_10102C9C = &DAT_10102c82;
      iVar2 = GetImeId(0);
      g_10141571 = '\x01' - (iVar2 != 0);
      if ((undefined2 *)g_10102C9C != &g_10102C7C) {
        return;
      }
      goto LAB_1008567f;
    }
  }
  else {
    if (uVar3 == 0x11) {
      g_10102C9C = &DAT_10102c94;
      g_10141571 = 1;
      return;
    }
    if (uVar3 == 0x12) {
      g_10102C9C = &DAT_10102c8e;
      g_10141571 = 0;
      return;
    }
  }
  g_10102C9C = (undefined *)&g_10102C7C;
LAB_1008567f:
  GetLocaleInfoW((uint)g_101424C0 & 0xffff,3,&local_c,5);
  *(WCHAR *)g_10102C9C = local_c;
  wVar1 = dxut::ime::ToLower(local_a);
  *(wint_t *)(g_10102C9C + 2) = wVar1;
  return;
}

/* ---- 100856d0 CDXUTIMEEditBox::CheckToggleState  size=217  callers=3  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CDXUTIMEEditBox::CheckToggleState(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  CheckInputLocale();
  iVar1 = (*(code *)PTR_Dummy_ImmIsIME_10102c64)(g_101424C0);
  if (((g_101424C0 & 0x3ff) != 4) || (g_10142279 = '\x01', iVar1 == 0)) {
    g_10142279 = '\0';
  }
  iVar2 = (*(code *)PTR_Dummy_ImmGetContext_10102c34)(_DAT_00c97c1c);
  if (iVar2 == 0) {
    g_101424DC = 0;
    return;
  }
  if (g_10142279 != '\0') {
    uVar3 = 0;
    (*(code *)PTR_Dummy_ImmGetConversionStatus_10102c48)(iVar2,&stack0xfffffff0);
    g_101424DC = 2 - (uint)((uVar3 & 1) != 0);
    (*(code *)PTR_Dummy_ImmReleaseContext_10102c38)(_DAT_00c97c1c,iVar2);
    return;
  }
  if (iVar1 != 0) {
    iVar1 = (*(code *)PTR_Dummy_ImmGetOpenStatus_10102c40)(iVar2);
    g_101424DC = 1;
    if (iVar1 != 0) goto LAB_10085785;
  }
  g_101424DC = 0;
LAB_10085785:
  (*(code *)PTR_Dummy_ImmReleaseContext_10102c38)(_DAT_00c97c1c,iVar2);
  return;
}

/* ---- 100857b0 CDXUTIMEEditBox::EnableImeSystem  size=10  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTIMEEditBox::EnableImeSystem(undefined1 param_1)

{
  g_10141570 = param_1;
  return;
}

/* ---- 100857c0 CDXUTIMEEditBox::SetupImeApi  size=129  callers=1  [reversed] ----
 * strings: 'GetReadingString'; 'ShowReadingWindow'
 */
/* samp-re: reversed */

void CDXUTIMEEditBox::SetupImeApi(void)

{
  int iVar1;
  undefined1 *puStack_114;
  undefined4 uStack_110;
  undefined1 local_108 [264];
  
  uStack_110 = 0x104;
  puStack_114 = local_108;
  PTR_Dummy_GetReadingString_10102c68 = (undefined *)0x0;
  PTR_Dummy_ShowReadingWindow_10102c6c = (undefined *)0x0;
  iVar1 = (*(code *)PTR_Dummy_ImmGetIMEFileNameA_10102c50)(g_101424C0);
  if (iVar1 != 0) {
    if (g_10141574 != (HMODULE)0x0) {
      FreeLibrary(g_10141574);
    }
    g_10141574 = LoadLibraryA((LPCSTR)&puStack_114);
    if (g_10141574 != (HMODULE)0x0) {
      PTR_Dummy_GetReadingString_10102c68 = GetProcAddress(g_10141574,"GetReadingString");
      PTR_Dummy_ShowReadingWindow_10102c6c = GetProcAddress(g_10141574,"ShowReadingWindow");
    }
  }
  return;
}

/* ---- 10085850 CDXUTIMEEditBox::ResetCompositionString  size=42  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTIMEEditBox::ResetCompositionString(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  g_10141550 = 0;
  CUniBuffer::SetText(&DAT_100eb044);
  puVar2 = (undefined4 *)&g_10141578;
  for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  return;
}

/* ---- 10085880 CDXUTIMEEditBox::TruncateCompString  size=264  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CDXUTIMEEditBox::TruncateCompString(char param_1,int param_2)

{
  int iVar1;
  int in_ECX;
  int iVar2;
  
  if (g_10141555 != '\0') {
    iVar1 = lstrlenW(g_101424EC);
    iVar2 = 0;
    if (iVar1 != g_10141550 && -1 < iVar1 - g_10141550) {
      do {
        SendMessageA(_DAT_00c97c1c,0x100,0x27,0);
        iVar2 = iVar2 + 1;
      } while (iVar2 < iVar1 - g_10141550);
    }
    SendMessageA(_DAT_00c97c1c,0x101,0x27,0);
    if ((param_1 != '\0') || (*(char *)(in_ECX + 0x11d) != '\0')) {
      param_2 = 0;
    }
    if (param_2 < iVar1) {
      iVar1 = iVar1 - param_2;
      if (0 < iVar1) {
        do {
          SendMessageA(_DAT_00c97c1c,0x100,8,0);
          SendMessageW(_DAT_00c97c1c,0x102,8,0);
          iVar1 = iVar1 + -1;
        } while (iVar1 != 0);
      }
      SendMessageA(_DAT_00c97c1c,0x101,8,0);
      iVar1 = param_2;
    }
    if (0 < iVar1) {
      do {
        SendMessageA(_DAT_00c97c1c,0x100,0x25,0);
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
    SendMessageA(_DAT_00c97c1c,0x101,0x25,0);
  }
  return;
}

/* ---- 10085990 CDXUTIMEEditBox::SendCompString  size=79  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTIMEEditBox::SendCompString(void)

{
  int iVar1;
  undefined2 *puVar2;
  int *in_ECX;
  int iVar3;
  
  iVar3 = 0;
  iVar1 = lstrlenW(g_101424EC);
  if (0 < iVar1) {
    do {
      puVar2 = (undefined2 *)CUniBuffer::At(iVar3);
      (**(code **)(*in_ECX + 0x10))(0x102,*puVar2,0);
      iVar3 = iVar3 + 1;
      iVar1 = lstrlenW(g_101424EC);
    } while (iVar3 < iVar1);
  }
  return;
}

/* ---- 100859e0 CDXUTIMEEditBox::FinalizeString  size=204  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CDXUTIMEEditBox::FinalizeString(void)

{
  int iVar1;
  int iVar2;
  short *psVar3;
  undefined2 *puVar4;
  char unaff_retaddr;
  
  iVar1 = (*(code *)PTR_Dummy_ImmGetContext_10102c34)(_DAT_00c97c1c);
  if (iVar1 != 0) {
    if (g_1014394C != '\0') {
      (*(code *)PTR_Dummy_ImmReleaseContext_10102c38)(_DAT_00c97c1c,iVar1);
      return;
    }
    g_1014394C = 1;
    if ((g_10141555 == '\0') && (unaff_retaddr != '\0')) {
      iVar2 = lstrlenW(g_101424EC);
      if ((short)g_101424C0 == 0x404) {
        psVar3 = (short *)CUniBuffer::At(iVar2 + -1);
        if (*psVar3 == 0x3000) {
          puVar4 = (undefined2 *)CUniBuffer::At(iVar2 + -1);
          *puVar4 = 0;
        }
      }
      SendCompString();
    }
    ResetCompositionString();
    (*(code *)PTR_Dummy_ImmNotifyIME_10102c58)(iVar1,0x15,4,0);
    (*(code *)PTR_Dummy_ImmNotifyIME_10102c58)(iVar1,0x11,0,0);
    (*(code *)PTR_Dummy_ImmReleaseContext_10102c38)(_DAT_00c97c1c,iVar1);
    g_1014394C = '\0';
  }
  return;
}

/* ---- 10085ab0 FUN_10085ab0  size=127  callers=0  [library] ----
 */
void FUN_10085ab0(void)

{
  BOOL BVar1;
  tagMSG local_1c;
  
  BVar1 = PeekMessageW(&local_1c,(HWND)0x0,0,0,0);
  if (BVar1 != 0) {
    while (BVar1 = GetMessageW(&local_1c,(HWND)0x0,0,0), BVar1 != 0) {
      TranslateMessage(&local_1c);
      DispatchMessageA(&local_1c);
      BVar1 = PeekMessageW(&local_1c,(HWND)0x0,0,0,0);
      if (BVar1 == 0) {
        return;
      }
    }
    PostQuitMessage(local_1c.wParam);
  }
  return;
}

/* ---- 10085b30 CDXUTIMEEditBox::OnFocusOut  size=35  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CDXUTIMEEditBox::OnFocusOut(void)

{
  int in_ECX;
  
  *(undefined1 *)(in_ECX + 6) = 0;
  if (g_10141570 != '\0') {
    FinalizeString(0);
    (*(code *)PTR_Dummy_ImmAssociateContext_10102c3c)(_DAT_00c97c1c,0);
  }
  return;
}

/* ---- 10085b60 CDXUTEditBox::ResetCaretBlink  size=30  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTEditBox::ResetCaretBlink(void)

{
  int in_ECX;
  float10 fVar1;
  
  *(undefined1 *)(in_ECX + 0x118) = 1;
  DXUTGetGlobalTimer();
  fVar1 = (float10)CDXUTTimer::GetAbsoluteTime();
  *(double *)(in_ECX + 0x110) = (double)fVar1;
  return;
}

/* ---- 10085b80 FUN_10085b80  size=329  callers=1  [library] ----
 */
void FUN_10085b80(void)

{
  if (g_101424C4 != (HMODULE)0x0) {
    g_10102C18 = Dummy_ImmLockIMC;
    PTR_Dummy_ImmUnlockIMC_10102c1c = Dummy_ImmUnlockIMC;
    PTR_Dummy_ImmLockIMCC_10102c20 = Dummy_ImmLockIMCC;
    PTR_Dummy_ImmUnlockIMCC_10102c24 = Dummy_ImmUnlockIMCC;
    PTR_Dummy_ImmDisableTextFrameService_10102c28 = Dummy_ImmDisableTextFrameService;
    PTR_Dummy_ImmGetCompositionStringW_10102c2c = Dummy_ImmGetCompositionStringW;
    PTR_Dummy_ImmGetCandidateListW_10102c30 = Dummy_ImmGetCandidateListW;
    PTR_Dummy_ImmGetContext_10102c34 = Dummy_ImmGetContext;
    PTR_Dummy_ImmReleaseContext_10102c38 = Dummy_ImmReleaseContext;
    PTR_Dummy_ImmAssociateContext_10102c3c = Dummy_ImmAssociateContext;
    PTR_Dummy_ImmGetOpenStatus_10102c40 = Dummy_ImmGetOpenStatus;
    PTR_Dummy_ImmSetOpenStatus_10102c44 = Dummy_ImmSetOpenStatus;
    PTR_Dummy_ImmGetConversionStatus_10102c48 = Dummy_ImmGetConversionStatus;
    PTR_Dummy_ImmGetDefaultIMEWnd_10102c4c = Dummy_ImmGetDefaultIMEWnd;
    PTR_Dummy_ImmGetIMEFileNameA_10102c50 = Dummy_ImmGetIMEFileNameA;
    PTR_Dummy_ImmGetVirtualKey_10102c54 = Dummy_ImmGetVirtualKey;
    PTR_Dummy_ImmNotifyIME_10102c58 = Dummy_ImmNotifyIME;
    PTR_Dummy_ImmSetConversionStatus_10102c5c = Dummy_ImmSetConversionStatus;
    PTR_Dummy_ImmSimulateHotKey_10102c60 = Dummy_ImmSimulateHotKey;
    PTR_Dummy_ImmIsIME_10102c64 = Dummy_ImmIsIME;
    FreeLibrary(g_101424C4);
    g_101424C4 = (HMODULE)0x0;
  }
  if (g_10141574 != (HMODULE)0x0) {
    PTR_Dummy_GetReadingString_10102c68 = Dummy_GetReadingString;
    PTR_Dummy_ShowReadingWindow_10102c6c = Dummy_ShowReadingWindow;
    FreeLibrary(g_10141574);
    g_10141574 = (HMODULE)0x0;
  }
  if (g_10141564 != (HMODULE)0x0) {
    PTR_Dummy_VerQueryValueA_10102c70 = Dummy_VerQueryValueA;
    PTR_Dummy_GetFileVersionInfoA_10102c74 = Dummy_GetFileVersionInfoA;
    PTR_Dummy_GetFileVersionInfoSizeA_10102c78 = Dummy_GetFileVersionInfoSizeA;
    FreeLibrary(g_10141564);
    g_10141564 = (HMODULE)0x0;
  }
  return;
}

/* ---- 10085cd0 CDXUTIMEEditBox::IsImeActive  size=42  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

bool CDXUTIMEEditBox::IsImeActive(void)

{
  DWORD DVar1;
  
  if ((DAT_1014392b == '\0') && (g_10141556 == '\0')) {
    DVar1 = GetTickCount();
    return (int)(DVar1 - _g_10141558) < 300;
  }
  return true;
}

/* ---- 10085d00 DXUTBlendColor::Init  size=166  callers=7  [reversed] ----
 */
/* samp-re: reversed */

void DXUTBlendColor::Init(undefined4 param_1,undefined4 param_2,uint param_3)

{
  undefined4 *in_ECX;
  
  *in_ECX = param_1;
  in_ECX[1] = param_1;
  in_ECX[2] = param_1;
  in_ECX[3] = param_1;
  in_ECX[4] = param_1;
  in_ECX[5] = param_1;
  in_ECX[1] = param_2;
  in_ECX[2] = param_3;
  in_ECX[6] = (float)(param_3 >> 0x10 & 0xff) * 0.003921569;
  in_ECX[7] = (float)(param_3 >> 8 & 0xff) * 0.003921569;
  in_ECX[8] = (float)(param_3 & 0xff) * 0.003921569;
  in_ECX[9] = (float)(param_3 >> 0x18) * 0.003921569;
  return;
}

/* ---- 10085db0 DXUTBlendColor::Blend  size=201  callers=9  [reversed] ----
 */
/* samp-re: reversed */

void DXUTBlendColor::Blend(int param_1)

{
  uint uVar1;
  int in_ECX;
  float10 fVar2;
  
  uVar1 = *(uint *)(in_ECX + param_1 * 4);
  fVar2 = (float10)FUN_100cb0b0();
  fVar2 = (float10)1.0 - fVar2;
  *(float *)(in_ECX + 0x18) =
       (float)(((float10)((float)(uVar1 >> 0x10 & 0xff) * 0.003921569) -
               (float10)*(float *)(in_ECX + 0x18)) * fVar2 + (float10)*(float *)(in_ECX + 0x18));
  *(float *)(in_ECX + 0x1c) =
       (float)(((float10)((float)(uVar1 >> 8 & 0xff) * 0.003921569) -
               (float10)*(float *)(in_ECX + 0x1c)) * fVar2 + (float10)*(float *)(in_ECX + 0x1c));
  *(float *)(in_ECX + 0x20) =
       (float)(((float10)((float)(uVar1 & 0xff) * 0.003921569) - (float10)*(float *)(in_ECX + 0x20))
               * fVar2 + (float10)*(float *)(in_ECX + 0x20));
  *(float *)(in_ECX + 0x24) =
       (float)(((float10)((float)(uVar1 >> 0x18) * 0.003921569) - (float10)*(float *)(in_ECX + 0x24)
               ) * fVar2 + (float10)*(float *)(in_ECX + 0x24));
  return;
}

/* ---- 10085e80 CDXUTElement::SetTexture  size=75  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTElement::SetTexture(undefined4 param_1,LONG *param_2,undefined4 param_3)

{
  undefined4 *in_ECX;
  
  *in_ECX = param_1;
  if (param_2 == (LONG *)0x0) {
    SetRectEmpty((LPRECT)(in_ECX + 3));
  }
  else {
    ((LPRECT)(in_ECX + 3))->left = *param_2;
    in_ECX[4] = param_2[1];
    in_ECX[5] = param_2[2];
    in_ECX[6] = param_2[3];
  }
  DXUTBlendColor::Init(param_3,0xc8808080,0);
  return;
}

/* ---- 10085ed0 CDXUTElement::SetFont  size=37  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTElement::SetFont(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 4) = param_1;
  *(undefined4 *)(in_ECX + 8) = param_3;
  DXUTBlendColor::Init(param_2,0xc8808080,0);
  return;
}

/* ---- 10085f00 CDXUTElement::Refresh  size=245  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTElement::Refresh(void)

{
  uint uVar1;
  int in_ECX;
  
  uVar1 = *(uint *)(in_ECX + 0x24);
  *(float *)(in_ECX + 0x34) = (float)(uVar1 >> 0x10 & 0xff) * 0.003921569;
  *(float *)(in_ECX + 0x38) = (float)(uVar1 >> 8 & 0xff) * 0.003921569;
  *(float *)(in_ECX + 0x3c) = (float)(uVar1 & 0xff) * 0.003921569;
  *(float *)(in_ECX + 0x40) = (float)(uVar1 >> 0x18) * 0.003921569;
  uVar1 = *(uint *)(in_ECX + 0x4c);
  *(float *)(in_ECX + 0x5c) = (float)(uVar1 >> 0x10 & 0xff) * 0.003921569;
  *(float *)(in_ECX + 0x60) = (float)(uVar1 >> 8 & 0xff) * 0.003921569;
  *(float *)(in_ECX + 100) = (float)(uVar1 & 0xff) * 0.003921569;
  *(float *)(in_ECX + 0x68) = (float)(uVar1 >> 0x18) * 0.003921569;
  return;
}

/* ---- 10086190 FUN_10086190  size=68  callers=0  [library] ----
 */
undefined4 FUN_10086190(int param_1)

{
  void *_Dst;
  int *in_ECX;
  
  if ((-1 < param_1) && (param_1 < in_ECX[1])) {
    _Dst = (void *)(*in_ECX + param_1 * 4);
    _memmove(_Dst,(void *)((int)_Dst + 4),(in_ECX[1] - param_1) * 4 - 4);
    in_ECX[1] = in_ECX[1] + -1;
    return 0;
  }
  return 0x80070057;
}

/* ---- 100861e0 FUN_100861e0  size=68  callers=1  [library] ----
 */
undefined4 FUN_100861e0(int param_1)

{
  void *_Dst;
  int *in_ECX;
  
  if ((-1 < param_1) && (param_1 < in_ECX[1])) {
    _Dst = (void *)(*in_ECX + param_1 * 4);
    _memmove(_Dst,(void *)((int)_Dst + 4),(in_ECX[1] - param_1) * 4 - 4);
    in_ECX[1] = in_ECX[1] + -1;
    return 0;
  }
  return 0x80070057;
}

/* ---- 10086230 FUN_10086230  size=68  callers=0  [library] ----
 */
undefined4 FUN_10086230(int param_1)

{
  void *_Dst;
  int *in_ECX;
  
  if ((-1 < param_1) && (param_1 < in_ECX[1])) {
    _Dst = (void *)(*in_ECX + param_1 * 4);
    _memmove(_Dst,(void *)((int)_Dst + 4),(in_ECX[1] - param_1) * 4 - 4);
    in_ECX[1] = in_ECX[1] + -1;
    return 0;
  }
  return 0x80070057;
}

/* ---- 10086280 ControlArray::SetSizeInternal  size=142  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 ControlArray::SetSizeInternal(int param_1)

{
  int iVar1;
  void *pvVar2;
  undefined4 *in_ECX;
  int iVar3;
  
  if (param_1 < 0) {
    return 0x80070057;
  }
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[2] = 0;
    in_ECX[1] = 0;
    return 0;
  }
  if (((void *)*in_ECX == (void *)0x0) || ((int)in_ECX[2] < param_1)) {
    iVar1 = in_ECX[2];
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1;
    }
    if (param_1 <= iVar1 + iVar3) {
      param_1 = iVar1 + iVar3;
    }
    pvVar2 = crt::Realloc((void *)*in_ECX,param_1 * 4);
    if (pvVar2 == (void *)0x0) {
      return 0x8007000e;
    }
    *in_ECX = pvVar2;
    in_ECX[2] = param_1;
  }
  return 0;
}

/* ---- 10086310 ElementHolderArray::SetSizeInternal  size=142  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 ElementHolderArray::SetSizeInternal(int param_1)

{
  int iVar1;
  void *pvVar2;
  undefined4 *in_ECX;
  int iVar3;
  
  if (param_1 < 0) {
    return 0x80070057;
  }
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[2] = 0;
    in_ECX[1] = 0;
    return 0;
  }
  if (((void *)*in_ECX == (void *)0x0) || ((int)in_ECX[2] < param_1)) {
    iVar1 = in_ECX[2];
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1;
    }
    if (param_1 <= iVar1 + iVar3) {
      param_1 = iVar1 + iVar3;
    }
    pvVar2 = crt::Realloc((void *)*in_ECX,param_1 * 4);
    if (pvVar2 == (void *)0x0) {
      return 0x8007000e;
    }
    *in_ECX = pvVar2;
    in_ECX[2] = param_1;
  }
  return 0;
}

/* ---- 100863a0 TextureNodeArray::SetSizeInternal  size=142  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 TextureNodeArray::SetSizeInternal(int param_1)

{
  int iVar1;
  void *pvVar2;
  undefined4 *in_ECX;
  int iVar3;
  
  if (param_1 < 0) {
    return 0x80070057;
  }
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[2] = 0;
    in_ECX[1] = 0;
    return 0;
  }
  if (((void *)*in_ECX == (void *)0x0) || ((int)in_ECX[2] < param_1)) {
    iVar1 = in_ECX[2];
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1;
    }
    if (param_1 <= iVar1 + iVar3) {
      param_1 = iVar1 + iVar3;
    }
    pvVar2 = crt::Realloc((void *)*in_ECX,param_1 * 4);
    if (pvVar2 == (void *)0x0) {
      return 0x8007000e;
    }
    *in_ECX = pvVar2;
    in_ECX[2] = param_1;
  }
  return 0;
}

/* ---- 10086430 FontNodeArray::SetSizeInternal  size=142  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 FontNodeArray::SetSizeInternal(int param_1)

{
  int iVar1;
  void *pvVar2;
  undefined4 *in_ECX;
  int iVar3;
  
  if (param_1 < 0) {
    return 0x80070057;
  }
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[2] = 0;
    in_ECX[1] = 0;
    return 0;
  }
  if (((void *)*in_ECX == (void *)0x0) || ((int)in_ECX[2] < param_1)) {
    iVar1 = in_ECX[2];
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1;
    }
    if (param_1 <= iVar1 + iVar3) {
      param_1 = iVar1 + iVar3;
    }
    pvVar2 = crt::Realloc((void *)*in_ECX,param_1 * 4);
    if (pvVar2 == (void *)0x0) {
      return 0x8007000e;
    }
    *in_ECX = pvVar2;
    in_ECX[2] = param_1;
  }
  return 0;
}

/* ---- 100864c0 ElementArray::SetSizeInternal  size=142  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 ElementArray::SetSizeInternal(int param_1)

{
  int iVar1;
  void *pvVar2;
  undefined4 *in_ECX;
  int iVar3;
  
  if (param_1 < 0) {
    return 0x80070057;
  }
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[2] = 0;
    in_ECX[1] = 0;
    return 0;
  }
  if (((void *)*in_ECX == (void *)0x0) || ((int)in_ECX[2] < param_1)) {
    iVar1 = in_ECX[2];
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1;
    }
    if (param_1 <= iVar1 + iVar3) {
      param_1 = iVar1 + iVar3;
    }
    pvVar2 = crt::Realloc((void *)*in_ECX,param_1 * 4);
    if (pvVar2 == (void *)0x0) {
      return 0x8007000e;
    }
    *in_ECX = pvVar2;
    in_ECX[2] = param_1;
  }
  return 0;
}

/* ---- 10086550 ListItemArray::SetSizeInternal  size=142  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 ListItemArray::SetSizeInternal(int param_1)

{
  int iVar1;
  void *pvVar2;
  undefined4 *in_ECX;
  int iVar3;
  
  if (param_1 < 0) {
    return 0x80070057;
  }
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[2] = 0;
    in_ECX[1] = 0;
    return 0;
  }
  if (((void *)*in_ECX == (void *)0x0) || ((int)in_ECX[2] < param_1)) {
    iVar1 = in_ECX[2];
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1;
    }
    if (param_1 <= iVar1 + iVar3) {
      param_1 = iVar1 + iVar3;
    }
    pvVar2 = crt::Realloc((void *)*in_ECX,param_1 * 4);
    if (pvVar2 == (void *)0x0) {
      return 0x8007000e;
    }
    *in_ECX = pvVar2;
    in_ECX[2] = param_1;
  }
  return 0;
}

/* ---- 100865e0 FUN_100865e0  size=142  callers=1  [library] ----
 */
undefined4 FUN_100865e0(int param_1)

{
  int iVar1;
  void *pvVar2;
  undefined4 *in_ECX;
  int iVar3;
  
  if (param_1 < 0) {
    return 0x80070057;
  }
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[2] = 0;
    in_ECX[1] = 0;
    return 0;
  }
  if (((void *)*in_ECX == (void *)0x0) || ((int)in_ECX[2] < param_1)) {
    iVar1 = in_ECX[2];
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1;
    }
    if (param_1 <= iVar1 + iVar3) {
      param_1 = iVar1 + iVar3;
    }
    pvVar2 = crt::Realloc((void *)*in_ECX,param_1 * 4);
    if (pvVar2 == (void *)0x0) {
      return 0x8007000e;
    }
    *in_ECX = pvVar2;
    in_ECX[2] = param_1;
  }
  return 0;
}

/* ---- 10086670 LocaleArray::SetSizeInternal  size=143  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 LocaleArray::SetSizeInternal(int param_1)

{
  int iVar1;
  void *pvVar2;
  undefined4 *in_ECX;
  int iVar3;
  
  if (param_1 < 0) {
    return 0x80070057;
  }
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[2] = 0;
    in_ECX[1] = 0;
    return 0;
  }
  if (((void *)*in_ECX == (void *)0x0) || ((int)in_ECX[2] < param_1)) {
    iVar1 = in_ECX[2];
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1;
    }
    if (param_1 <= iVar1 + iVar3) {
      param_1 = iVar1 + iVar3;
    }
    pvVar2 = crt::Realloc((void *)*in_ECX,param_1 * 0x8a);
    if (pvVar2 == (void *)0x0) {
      return 0x8007000e;
    }
    *in_ECX = pvVar2;
    in_ECX[2] = param_1;
  }
  return 0;
}

/* ---- 10086720 StringCchPrintfW  size=39  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 StringCchPrintfW(undefined4 param_1,uint param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  if (0x7fffffff < param_2) {
    return 0x80070057;
  }
  uVar1 = StringVPrintfWorkerW(param_1,param_2,param_3,&stack0x00000010);
  return uVar1;
}

/* ---- 10086870 CDXUTDialogResourceManager::OnResetDevice  size=81  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTDialogResourceManager::OnResetDevice(void)

{
  int *piVar1;
  int in_ECX;
  int iVar2;
  
  iVar2 = 0;
  if (0 < *(int *)(in_ECX + 0x18)) {
    do {
      piVar1 = *(int **)(*(int *)(*(int *)(in_ECX + 0x14) + iVar2 * 4) + 0x104);
      if (piVar1 != (int *)0x0) {
        (**(code **)(*piVar1 + 0x44))(piVar1);
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x18));
  }
  piVar1 = *(int **)(in_ECX + 4);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 0x34))(piVar1);
  }
  (**(code **)(**(int **)(in_ECX + 0x20) + 0xec))(*(int **)(in_ECX + 0x20),1);
  return 0;
}

/* ---- 100868d0 CDXUTDialogResourceManager::OnLostDevice  size=82  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTDialogResourceManager::OnLostDevice(void)

{
  int *piVar1;
  int *in_ECX;
  int iVar2;
  
  iVar2 = 0;
  if (0 < in_ECX[6]) {
    do {
      piVar1 = *(int **)(*(int *)(in_ECX[5] + iVar2 * 4) + 0x104);
      if (piVar1 != (int *)0x0) {
        (**(code **)(*piVar1 + 0x40))(piVar1);
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < in_ECX[6]);
  }
  piVar1 = (int *)in_ECX[1];
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 0x30))(piVar1);
  }
  piVar1 = (int *)*in_ECX;
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *in_ECX = 0;
  }
  return;
}

/* ---- 10086930 FUN_10086930  size=121  callers=0  [library] ----
 */
void FUN_10086930(void)

{
  int iVar1;
  int *piVar2;
  int in_ECX;
  int iVar3;
  
  iVar3 = 0;
  if (0 < *(int *)(in_ECX + 0x18)) {
    do {
      iVar1 = *(int *)(*(int *)(in_ECX + 0x14) + iVar3 * 4);
      piVar2 = *(int **)(iVar1 + 0x104);
      if (piVar2 != (int *)0x0) {
        (**(code **)(*piVar2 + 8))(piVar2);
        *(undefined4 *)(iVar1 + 0x104) = 0;
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < *(int *)(in_ECX + 0x18));
  }
  iVar3 = 0;
  if (0 < *(int *)(in_ECX + 0xc)) {
    do {
      iVar1 = *(int *)(*(int *)(in_ECX + 8) + iVar3 * 4);
      piVar2 = *(int **)(iVar1 + 0x104);
      if (piVar2 != (int *)0x0) {
        (**(code **)(*piVar2 + 8))(piVar2);
        *(undefined4 *)(iVar1 + 0x104) = 0;
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < *(int *)(in_ECX + 0xc));
  }
  piVar2 = *(int **)(in_ECX + 4);
  if (piVar2 != (int *)0x0) {
    (**(code **)(*piVar2 + 8))(piVar2);
    *(undefined4 *)(in_ECX + 4) = 0;
  }
  return;
}

/* ---- 100869b0 CDXUTDialog::GetFont  size=35  callers=14  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTDialog::GetFont(int param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x13a) == 0) {
    return 0;
  }
  return *(undefined4 *)
          (*(int *)(*(int *)(in_ECX + 0x13a) + 0x14) +
          *(int *)(*(int *)(in_ECX + 0x152) + param_1 * 4) * 4);
}

/* ---- 100869e0 CDXUTDialog::GetTexture  size=35  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTDialog::GetTexture(int param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x13a) == 0) {
    return 0;
  }
  return *(undefined4 *)
          (*(int *)(*(int *)(in_ECX + 0x13a) + 8) +
          *(int *)(*(int *)(in_ECX + 0x146) + param_1 * 4) * 4);
}

/* ---- 10086a10 CDXUTDialog::GetControlAtPoint  size=105  callers=2  [reversed] ----
 */
/* samp-re: reversed */

int * CDXUTDialog::GetControlAtPoint(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  char cVar2;
  int iVar3;
  int in_ECX;
  int iVar4;
  
  iVar4 = 0;
  if (0 < *(int *)(in_ECX + 0x162)) {
    do {
      piVar1 = *(int **)(*(int *)(in_ECX + 0x15e) + iVar4 * 4);
      if ((((piVar1 != (int *)0x0) &&
           (iVar3 = (**(code **)(*piVar1 + 0x34))(param_1,param_2), iVar3 != 0)) &&
          (cVar2 = (**(code **)(*piVar1 + 0x3c))(), cVar2 != '\0')) &&
         (cVar2 = (**(code **)(*piVar1 + 0x44))(), cVar2 != '\0')) {
        return piVar1;
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < *(int *)(in_ECX + 0x162));
  }
  return (int *)0x0;
}

/* ---- 10086a90 CDXUTDialog::OnMouseMove  size=58  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTDialog::OnMouseMove(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  int *piVar2;
  int in_ECX;
  
  piVar2 = (int *)GetControlAtPoint(param_1,param_2);
  piVar1 = *(int **)(in_ECX + 0xf);
  if (piVar2 != piVar1) {
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 0x2c))();
    }
    *(int **)(in_ECX + 0xf) = piVar2;
    if (piVar2 != (int *)0x0) {
      (**(code **)(*piVar2 + 0x28))();
    }
  }
  return;
}

/* ---- 10086b30 CDXUTDialog::GetControl  size=46  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int CDXUTDialog::GetControl(int param_1)

{
  int in_ECX;
  int *piVar1;
  int iVar2;
  
  iVar2 = 0;
  if (0 < *(int *)(in_ECX + 0x162)) {
    piVar1 = *(int **)(in_ECX + 0x15e);
    do {
      if (*(int *)(*piVar1 + 0x2c) == param_1) {
        return *piVar1;
      }
      iVar2 = iVar2 + 1;
      piVar1 = piVar1 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x162));
  }
  return 0;
}

/* ---- 10086b60 CDXUTDialog::GetControlOfType  size=60  callers=38  [reversed] ----
 */
/* samp-re: reversed */

int CDXUTDialog::GetControlOfType(int param_1,int param_2)

{
  int iVar1;
  int in_ECX;
  int *piVar2;
  int iVar3;
  
  iVar3 = 0;
  if (0 < *(int *)(in_ECX + 0x162)) {
    piVar2 = *(int **)(in_ECX + 0x15e);
    do {
      iVar1 = *piVar2;
      if ((*(int *)(iVar1 + 0x2c) == param_1) && (*(int *)(iVar1 + 0x30) == param_2)) {
        return iVar1;
      }
      iVar3 = iVar3 + 1;
      piVar2 = piVar2 + 1;
    } while (iVar3 < *(int *)(in_ECX + 0x162));
  }
  return 0;
}

/* ---- 10086ba0 CDXUTDialog::GetNextControl  size=61  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTDialog::GetNextControl(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(param_1 + 0x18);
  iVar2 = *(int *)(param_1 + 0x1c) + 1;
  if (iVar2 < *(int *)(iVar1 + 0x162)) {
    return *(undefined4 *)(*(int *)(iVar1 + 0x15e) + iVar2 * 4);
  }
  do {
    iVar1 = *(int *)(iVar1 + 0x1e2);
  } while (*(int *)(iVar1 + 0x162) < 1);
  return **(undefined4 **)(iVar1 + 0x15e);
}

/* ---- 10086bf0 CDXUTDialog::GetPrevControl  size=57  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTDialog::GetPrevControl(int param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = *(int *)(param_1 + 0x1c) + -1;
  iVar2 = *(int *)(param_1 + 0x18);
  iVar3 = iVar2;
  if (iVar4 < 0) {
    do {
      piVar1 = (int *)(iVar3 + 0x1e6);
      iVar3 = *piVar1;
      if (*piVar1 == 0) {
        iVar3 = iVar2;
      }
      iVar4 = *(int *)(iVar3 + 0x162) + -1;
    } while (iVar4 < 0);
    return *(undefined4 *)(*(int *)(iVar3 + 0x15e) + iVar4 * 4);
  }
  return *(undefined4 *)(*(int *)(iVar2 + 0x15e) + iVar4 * 4);
}

/* ---- 10086c30 FUN_10086c30  size=74  callers=2  [library] ----
 */
void FUN_10086c30(int param_1)

{
  int *piVar1;
  int in_ECX;
  int iVar2;
  
  iVar2 = 0;
  if (0 < *(int *)(in_ECX + 0x162)) {
    do {
      piVar1 = *(int **)(*(int *)(in_ECX + 0x15e) + iVar2 * 4);
      if ((piVar1[0xc] == 3) && (*(int *)((int)piVar1 + 0x173) == param_1)) {
        (**(code **)(*piVar1 + 0x54))(0,0,0);
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x162));
  }
  return;
}

/* ---- 10086c90 CDXUTDialog::DrawSprite  size=691  callers=8  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTDialog::DrawSprite(undefined4 *param_1,int *param_2)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  int in_ECX;
  int unaff_EBX;
  uint uVar4;
  float unaff_ESI;
  float unaff_EDI;
  uint uVar5;
  uint uVar6;
  float fStack_94;
  float fStack_90;
  undefined4 uStack_8c;
  float local_88;
  float local_84;
  int local_80;
  undefined1 auStack_78 [8];
  tagRECT local_70;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  undefined1 local_50 [76];
  
  if ((float)param_1[0x10] == 0.0) {
    return 0;
  }
  local_60 = param_1[3];
  local_5c = param_1[4];
  local_58 = param_1[5];
  local_54 = param_1[6];
  local_70.left = *param_2;
  local_70.top = param_2[1];
  local_70.right = param_2[2];
  local_70.bottom = param_2[3];
  OffsetRect(&local_70,*(int *)(in_ECX + 0x116),*(int *)(in_ECX + 0x11a));
  if (*(char *)(in_ECX + 0x14) != '\0') {
    OffsetRect(&local_70,0,*(int *)(in_ECX + 0x126));
  }
  local_80 = GetTexture(*param_1);
  uVar4 = 0;
  if (local_80 == 0) {
    return 0x80004005;
  }
  local_84 = (float)(local_70.right - local_70.left) / (float)(local_58 - local_60);
  local_88 = (float)(local_70.bottom - local_70.top) / (float)(local_54 - local_5c);
  D3DXMatrixScaling(local_50,local_84,local_88,0x3f800000);
  piVar1 = *(int **)(*(int *)(in_ECX + 0x13a) + 4);
  (**(code **)(*piVar1 + 0x14))(piVar1,&local_60);
  uStack_8c = 0;
  fStack_94 = (float)(int)local_88 / unaff_ESI;
  fStack_90 = (float)(int)local_84 / unaff_EDI;
  if ((float)param_1[0xd] < 1.0) {
    if ((float)param_1[0xd] < 0.0 == ((float)param_1[0xd] == 0.0)) {
      uVar5 = FUN_100c7c84();
    }
    else {
      uVar5 = 0;
    }
  }
  else {
    uVar5 = 0xff;
  }
  if ((float)param_1[0xe] < 1.0) {
    if ((float)param_1[0xe] < 0.0 == ((float)param_1[0xe] == 0.0)) {
      uVar6 = FUN_100c7c84();
    }
    else {
      uVar6 = 0;
    }
  }
  else {
    uVar6 = 0xff;
  }
  if ((float)param_1[0xf] < 1.0) {
    if ((float)param_1[0xf] < 0.0 == ((float)param_1[0xf] == 0.0)) {
      uVar4 = FUN_100c7c84();
    }
  }
  else {
    uVar4 = 0xff;
  }
  if ((float)param_1[0x10] < 1.0) {
    if ((float)param_1[0x10] < 0.0 == ((float)param_1[0x10] == 0.0)) {
      iVar2 = FUN_100c7c84();
    }
    else {
      iVar2 = 0;
    }
  }
  else {
    iVar2 = 0xff;
  }
  piVar1 = *(int **)(*(int *)(in_ECX + 0x13a) + 4);
  uVar3 = (**(code **)(*piVar1 + 0x24))
                    (piVar1,*(undefined4 *)(unaff_EBX + 0x104),auStack_78,0,&fStack_94,
                     ((iVar2 << 8 | uVar5) << 8 | uVar6) << 8 | uVar4);
  return uVar3;
}

/* ---- 100870d0 CDXUTDialog::CalcTextRectWide  size=378  callers=4  [reversed] ----
 */
/* samp-re: reversed */

uint CDXUTDialog::CalcTextRectWide
               (undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  iVar1 = GetFont(*(undefined4 *)(param_2 + 4));
  if (iVar1 == 0) {
    return 0x80004005;
  }
  uVar3 = *(uint *)(param_2 + 8);
  if (*(float *)(param_2 + 0x5c) < 1.0) {
    if (*(float *)(param_2 + 0x5c) < 0.0 == (*(float *)(param_2 + 0x5c) == 0.0)) {
      uVar5 = FUN_100c7c84();
    }
    else {
      uVar5 = 0;
    }
  }
  else {
    uVar5 = 0xff;
  }
  if (*(float *)(param_2 + 0x60) < 1.0) {
    if (*(float *)(param_2 + 0x60) < 0.0 == (*(float *)(param_2 + 0x60) == 0.0)) {
      uVar4 = FUN_100c7c84();
    }
    else {
      uVar4 = 0;
    }
  }
  else {
    uVar4 = 0xff;
  }
  if (*(float *)(param_2 + 100) < 1.0) {
    if (*(float *)(param_2 + 100) < 0.0 == (*(float *)(param_2 + 100) == 0.0)) {
      uVar6 = FUN_100c7c84();
    }
    else {
      uVar6 = 0;
    }
  }
  else {
    uVar6 = 0xff;
  }
  if (*(float *)(param_2 + 0x68) < 1.0) {
    if (*(float *)(param_2 + 0x68) < 0.0 == (*(float *)(param_2 + 0x68) == 0.0)) {
      iVar2 = FUN_100c7c84();
    }
    else {
      iVar2 = 0;
    }
  }
  else {
    iVar2 = 0xff;
  }
  uVar3 = (**(code **)(**(int **)(iVar1 + 0x104) + 0x3c))
                    (*(int **)(iVar1 + 0x104),0,param_1,param_4,param_3,uVar3 | 0x400,
                     ((iVar2 << 8 | uVar5) << 8 | uVar4) << 8 | uVar6);
  return uVar3 & (-1 < (int)uVar3) - 1;
}

/* ---- 10087250 CDXUTDialog::FocusDefaultControl  size=60  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTDialog::FocusDefaultControl(void)

{
  int *piVar1;
  int iVar2;
  int in_ECX;
  int *piVar3;
  
  iVar2 = 0;
  if (0 < *(int *)(in_ECX + 0x162)) {
    piVar3 = *(int **)(in_ECX + 0x15e);
    do {
      piVar1 = (int *)*piVar3;
      if (*(char *)((int)piVar1 + 7) != '\0') {
        ClearFocus();
                    /* WARNING: Could not recover jumptable at 0x10087289. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        g_101424D0 = piVar1;
        (**(code **)(*piVar1 + 0x20))();
        return;
      }
      iVar2 = iVar2 + 1;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x162));
  }
  return;
}

/* ---- 10087290 CDXUTDialog::OnCycleFocus  size=139  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTDialog::OnCycleFocus(char param_1)

{
  char cVar1;
  int *piVar2;
  int in_ECX;
  int iVar3;
  int *piVar4;
  
  if ((g_101424D0 == (int *)0x0) || (g_101424D0[6] != in_ECX)) {
    return 0;
  }
  iVar3 = 0;
  piVar2 = g_101424D0;
  piVar4 = g_101424D0;
  while( true ) {
    if (param_1 == '\0') {
      piVar2 = (int *)GetPrevControl(piVar2);
    }
    else {
      piVar2 = (int *)GetNextControl();
    }
    if (piVar2 == piVar4) break;
    if ((*(char *)(piVar2[6] + 1) != '\0') &&
       (cVar1 = (**(code **)(*piVar2 + 0x1c))(), piVar4 = g_101424D0, cVar1 != '\0')) {
      (**(code **)(*g_101424D0 + 0x24))();
      g_101424D0 = piVar2;
      (**(code **)(*piVar2 + 0x20))();
      return 1;
    }
    iVar3 = iVar3 + 1;
    if (0xfffe < iVar3) {
      return 0;
    }
  }
  return 1;
}

/* ---- 10087320 CDXUTDialogResourceManager::CreateTexture  size=134  callers=2  [reversed] ----
 */
/* samp-re: reversed */

int CDXUTDialogResourceManager::CreateTexture(int param_1)

{
  char *pcVar1;
  int iVar2;
  int in_ECX;
  undefined4 local_120;
  undefined4 local_11c;
  undefined1 local_104 [260];
  
  pcVar1 = *(char **)(*(int *)(in_ECX + 8) + param_1 * 4);
  if (*pcVar1 != '\0') {
    iVar2 = DXUTFindDXSDKMediaFileCch(local_104,0x104,pcVar1);
    if (iVar2 < 0) {
      return iVar2;
    }
    iVar2 = D3DXCreateTextureFromFileExA
                      (*(undefined4 *)(in_ECX + 0x20),local_104,0xffffffff,0xffffffff,0xffffffff,0,0
                       ,1,0xffffffff,0xffffffff,0,&local_120,0,pcVar1 + 0x104);
    if (iVar2 < 0) {
      return iVar2;
    }
    *(undefined4 *)(pcVar1 + 0x108) = local_120;
    *(undefined4 *)(pcVar1 + 0x10c) = local_11c;
  }
  return 0;
}

/* ---- 100873b0 CDXUTControl::SetTextColor  size=19  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTControl::SetTextColor(undefined4 param_1)

{
  int in_ECX;
  
  if (**(int **)(in_ECX + 0x20) != 0) {
    *(undefined4 *)(**(int **)(in_ECX + 0x20) + 0x44) = param_1;
  }
  return;
}

/* ---- 100873d0 CDXUTControl::Refresh  size=43  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTControl::Refresh(void)

{
  int in_ECX;
  int iVar1;
  
  iVar1 = 0;
  *(undefined1 *)(in_ECX + 5) = 0;
  *(undefined1 *)(in_ECX + 6) = 0;
  if (0 < *(int *)(in_ECX + 0x24)) {
    do {
      CDXUTElement::Refresh();
      iVar1 = iVar1 + 1;
    } while (iVar1 < *(int *)(in_ECX + 0x24));
  }
  return;
}

/* ---- 10087430 CDXUTStatic::SetText  size=66  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTStatic::SetText(int param_1)

{
  char *pcVar1;
  char *pcVar2;
  int in_ECX;
  int iVar3;
  
  if (param_1 == 0) {
    *(undefined1 *)(in_ECX + 0x4d) = 0;
    return 0;
  }
  iVar3 = 0x104;
  pcVar1 = (char *)(in_ECX + 0x4d);
  do {
    pcVar2 = pcVar1;
    if (pcVar2[param_1 - (in_ECX + 0x4d)] == '\0') {
      if (iVar3 == 0) {
        pcVar2 = pcVar2 + -1;
      }
      *pcVar2 = '\0';
      return 0;
    }
    *pcVar2 = pcVar2[param_1 - (in_ECX + 0x4d)];
    iVar3 = iVar3 + -1;
    pcVar1 = pcVar2 + 1;
  } while (iVar3 != 0);
  *pcVar2 = '\0';
  return 0;
}

/* ---- 10087480 FUN_10087480  size=134  callers=0  [library] ----
 */
undefined4 FUN_10087480(int param_1,int param_2)

{
  int in_ECX;
  
  if ((*(char *)(in_ECX + 0x3c) != '\0') && (*(char *)(in_ECX + 4) != '\0')) {
    if (param_1 == 0x100) {
      if (param_2 == 0x20) {
        *(undefined1 *)(in_ECX + 0x151) = 1;
        return 1;
      }
    }
    else if ((param_1 == 0x101) && (param_2 == 0x20)) {
      if (*(char *)(in_ECX + 0x151) == '\x01') {
        *(undefined1 *)(in_ECX + 0x151) = 0;
        FUN_10086c30(*(undefined4 *)(in_ECX + 0x173));
        *(bool *)(in_ECX + 0x152) = *(char *)(in_ECX + 0x152) == '\0';
        CDXUTDialog::SendEvent(0x301,1,in_ECX);
      }
      return 1;
    }
  }
  return 0;
}

/* ---- 10087510 FUN_10087510  size=200  callers=0  [library] ----
 */
undefined4 FUN_10087510(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  HWND hWnd;
  int *in_ECX;
  
  if ((char)in_ECX[0xf] == '\0') {
    return 0;
  }
  if ((char)in_ECX[1] == '\0') {
    return 0;
  }
  if (param_1 != 0x201) {
    if (param_1 == 0x202) {
      if (*(char *)((int)in_ECX + 0x151) == '\0') {
        return 0;
      }
      *(undefined1 *)((int)in_ECX + 0x151) = 0;
      ReleaseCapture();
      iVar1 = (**(code **)(*in_ECX + 0x34))(param_2,param_3);
      if (iVar1 != 0) {
        FUN_10086c30(*(undefined4 *)((int)in_ECX + 0x173));
        *(bool *)((int)in_ECX + 0x152) = *(char *)((int)in_ECX + 0x152) == '\0';
        CDXUTDialog::SendEvent(0x301,1,in_ECX);
      }
      return 1;
    }
    if (param_1 != 0x203) {
      return 0;
    }
  }
  iVar1 = (**(code **)(*in_ECX + 0x34))(param_2,param_3);
  if (iVar1 == 0) {
    return 0;
  }
  *(undefined1 *)((int)in_ECX + 0x151) = 1;
  hWnd = (HWND)DXUTGetHWND();
  SetCapture(hWnd);
  if (*(char *)((int)in_ECX + 6) == '\0') {
    CDXUTDialog::RequestFocus(in_ECX);
  }
  return 1;
}

/* ---- 10087860 FUN_10087860  size=381  callers=0  [library] ----
 */
undefined4 FUN_10087860(int param_1,undefined4 param_2,uint param_3)

{
  char cVar1;
  int iVar2;
  int in_ECX;
  bool bVar3;
  
  if ((*(char *)(in_ECX + 0x3c) == '\0') || (*(char *)(in_ECX + 4) == '\0')) {
    return 0;
  }
  cVar1 = (**(code **)(*(int *)(in_ECX + 0x15e) + 0x14))(param_1,param_2,param_3);
  if (cVar1 != '\0') {
    return 1;
  }
  if (param_1 == 0x100) {
    switch(param_2) {
    case 0xd:
      if (*(char *)(in_ECX + 0x214) == '\0') {
        return 0;
      }
      if (*(int *)(in_ECX + 0x152) != *(int *)(in_ECX + 0x156)) {
        *(int *)(in_ECX + 0x152) = *(int *)(in_ECX + 0x156);
        CDXUTDialog::SendEvent(0x201,1,in_ECX);
      }
      *(undefined1 *)(in_ECX + 0x214) = 0;
      cVar1 = *(char *)(*(int *)(in_ECX + 0x18) + 1);
      break;
    default:
      goto switchD_100878bd_caseD_e;
    case 0x25:
    case 0x26:
      if (*(int *)(in_ECX + 0x156) < 1) {
        return 1;
      }
      iVar2 = *(int *)(in_ECX + 0x156) + -1;
      *(int *)(in_ECX + 0x156) = iVar2;
      *(int *)(in_ECX + 0x152) = iVar2;
      if (*(char *)(in_ECX + 0x214) != '\0') {
        return 1;
      }
      CDXUTDialog::SendEvent(0x201,1,in_ECX);
      return 1;
    case 0x27:
    case 0x28:
      iVar2 = *(int *)(in_ECX + 0x156) + 1;
      if (*(int *)(in_ECX + 0x259) <= iVar2) {
        return 1;
      }
      *(int *)(in_ECX + 0x156) = iVar2;
      *(int *)(in_ECX + 0x152) = iVar2;
      if (*(char *)(in_ECX + 0x214) != '\0') {
        return 1;
      }
      CDXUTDialog::SendEvent(0x201,1,in_ECX);
      return 1;
    case 0x73:
      if ((param_3 & 0x40000000) != 0) {
        return 1;
      }
      bVar3 = *(char *)(in_ECX + 0x214) == '\0';
      *(bool *)(in_ECX + 0x214) = bVar3;
      if (bVar3) {
        return 1;
      }
      CDXUTDialog::SendEvent(0x201,1,in_ECX);
      cVar1 = *(char *)(*(int *)(in_ECX + 0x18) + 1);
    }
    if (cVar1 == '\0') {
      CDXUTDialog::ClearFocus();
    }
    return 1;
  }
switchD_100878bd_caseD_e:
  return 0;
}

/* ---- 10087a60 FUN_10087a60  size=96  callers=0  [library] ----
 */
void FUN_10087a60(void)

{
  int in_ECX;
  int iVar1;
  
  if ((*(char *)(in_ECX + 0x214) == '\0') && (*(int *)(in_ECX + 0x152) != -1)) {
    CDXUTDialog::RequestFocus(in_ECX);
    iVar1 = *(int *)(in_ECX + 0x152) + 1;
    *(int *)(in_ECX + 0x152) = iVar1;
    if (*(int *)(in_ECX + 0x259) <= iVar1) {
      *(undefined4 *)(in_ECX + 0x152) = 0;
    }
    *(undefined4 *)(in_ECX + 0x156) = *(undefined4 *)(in_ECX + 0x152);
    CDXUTDialog::SendEvent(0x201,1,in_ECX);
  }
  return;
}

/* ---- 10087ac0 FUN_10087ac0  size=123  callers=1  [library] ----
 */
int FUN_10087ac0(byte *param_1,int param_2)

{
  byte bVar1;
  int in_ECX;
  byte *pbVar2;
  int iVar3;
  byte *pbVar4;
  undefined4 *puVar5;
  bool bVar6;
  
  if (param_1 == (byte *)0x0) {
    return -1;
  }
  if (param_2 < *(int *)(in_ECX + 0x259)) {
    puVar5 = (undefined4 *)(*(int *)(in_ECX + 0x255) + param_2 * 4);
    do {
      pbVar2 = (byte *)*puVar5;
      pbVar4 = param_1;
      do {
        bVar1 = *pbVar2;
        bVar6 = bVar1 < *pbVar4;
        if (bVar1 != *pbVar4) {
LAB_10087b1a:
          iVar3 = (1 - (uint)bVar6) - (uint)(bVar6 != 0);
          goto LAB_10087b1f;
        }
        if (bVar1 == 0) break;
        bVar1 = pbVar2[1];
        bVar6 = bVar1 < pbVar4[1];
        if (bVar1 != pbVar4[1]) goto LAB_10087b1a;
        pbVar2 = pbVar2 + 2;
        pbVar4 = pbVar4 + 2;
      } while (bVar1 != 0);
      iVar3 = 0;
LAB_10087b1f:
      if (iVar3 == 0) {
        return param_2;
      }
      param_2 = param_2 + 1;
      puVar5 = puVar5 + 1;
    } while (param_2 < *(int *)(in_ECX + 0x259));
  }
  return -1;
}

/* ---- 10087b40 FUN_10087b40  size=29  callers=11  [library] ----
 */
undefined4 FUN_10087b40(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x152) < 0) {
    return 0;
  }
  return *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x255) + *(int *)(in_ECX + 0x152) * 4) + 0x100);
}

/* ---- 10087c80 FUN_10087c80  size=95  callers=8  [library] ----
 */
undefined4 FUN_10087c80(int param_1)

{
  int iVar1;
  int in_ECX;
  int *piVar2;
  
  iVar1 = 0;
  if (0 < *(int *)(in_ECX + 0x259)) {
    piVar2 = *(int **)(in_ECX + 0x255);
    do {
      if (*(int *)(*piVar2 + 0x100) == param_1) {
        *(int *)(in_ECX + 0x152) = iVar1;
        *(int *)(in_ECX + 0x156) = iVar1;
        CDXUTDialog::SendEvent(0x201,0,in_ECX);
        return 0;
      }
      iVar1 = iVar1 + 1;
      piVar2 = piVar2 + 1;
    } while (iVar1 < *(int *)(in_ECX + 0x259));
  }
  return 0x80004005;
}

/* ---- 10087cf0 CDXUTSlider::HandleKeyboard  size=114  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTSlider::HandleKeyboard(int param_1,int param_2)

{
  int in_ECX;
  
  if (((*(char *)(in_ECX + 0x3c) != '\0') && (*(char *)(in_ECX + 4) != '\0')) && (param_1 == 0x100))
  {
    switch(param_2 + -0x21) {
    case 0:
    case 4:
    case 7:
      SetValueInternal(*(int *)(in_ECX + 0x4d) + -1,1);
      return 1;
    case 1:
    case 5:
    case 6:
      SetValueInternal(*(int *)(in_ECX + 0x4d) + 1,1);
      return 1;
    case 2:
      SetValueInternal(*(undefined4 *)(in_ECX + 0x55),1);
      return 1;
    case 3:
      SetValueInternal(*(undefined4 *)(in_ECX + 0x51),1);
      return 1;
    }
  }
  return 0;
}

/* ---- 10087d90 CDXUTSlider::HandleMouse  size=353  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTSlider::HandleMouse(undefined4 param_1,int param_2,LONG param_3)

{
  POINT pt;
  POINT pt_00;
  BOOL BVar1;
  HWND hWnd;
  int iVar2;
  undefined4 uVar3;
  int in_ECX;
  undefined4 uVar4;
  
  if ((*(char *)(in_ECX + 0x3c) == '\0') || (*(char *)(in_ECX + 4) == '\0')) {
    return 0;
  }
  switch(param_1) {
  case 0x200:
    if (*(char *)(in_ECX + 0x65) != '\0') {
      uVar4 = 1;
      uVar3 = ValueFromPos(*(int *)(in_ECX + 0x5d) + *(int *)(in_ECX + 8) + param_2);
      SetValueInternal(uVar3,uVar4);
      return 1;
    }
    break;
  case 0x201:
  case 0x203:
    pt.y = param_3;
    pt.x = param_2;
    BVar1 = PtInRect((RECT *)(in_ECX + 0x66),pt);
    if (BVar1 != 0) {
      *(undefined1 *)(in_ECX + 0x65) = 1;
      hWnd = (HWND)DXUTGetHWND();
      SetCapture(hWnd);
      *(int *)(in_ECX + 0x59) = param_2;
      *(int *)(in_ECX + 0x5d) = *(int *)(in_ECX + 0x61) - param_2;
      if (*(char *)(in_ECX + 6) != '\0') {
        return 1;
      }
      CDXUTDialog::RequestFocus(in_ECX);
      return 1;
    }
    pt_00.y = param_3;
    pt_00.x = param_2;
    BVar1 = PtInRect((RECT *)(in_ECX + 0x3d),pt_00);
    if (BVar1 != 0) {
      *(int *)(in_ECX + 0x59) = param_2;
      *(undefined4 *)(in_ECX + 0x5d) = 0;
      *(undefined1 *)(in_ECX + 0x65) = 1;
      if (*(char *)(in_ECX + 6) == '\0') {
        CDXUTDialog::RequestFocus(in_ECX);
      }
      iVar2 = *(int *)(in_ECX + 0x61) + *(int *)(in_ECX + 8);
      if (iVar2 < param_2) {
        SetValueInternal(*(int *)(in_ECX + 0x4d) + 1,1);
        return 1;
      }
      if (param_2 < iVar2) {
        SetValueInternal(*(int *)(in_ECX + 0x4d) + -1,1);
        return 1;
      }
    }
    break;
  case 0x202:
    if (*(char *)(in_ECX + 0x65) != '\0') {
      *(undefined1 *)(in_ECX + 0x65) = 0;
      ReleaseCapture();
      CDXUTDialog::SendEvent(0x501,1,in_ECX);
      SetValueInternal(0,0);
      return 1;
    }
  }
  return 0;
}

/* ---- 10087f10 CDXUTSlider::SetRange  size=34  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTSlider::SetRange(undefined4 param_1,undefined4 param_2)

{
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 0x51) = param_1;
  *(undefined4 *)(in_ECX + 0x55) = param_2;
  SetValueInternal();
  return;
}

/* ---- 10087f40 CDXUTSlider::Render  size=219  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTSlider::Render(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int iVar2;
  int in_ECX;
  undefined4 uVar3;
  undefined4 uStack_4;
  
  uVar3 = 0;
  if (*(char *)(in_ECX + 4) == '\0') {
    uVar3 = 2;
  }
  else if (*(char *)(in_ECX + 0x3c) == '\0') {
    uVar3 = 1;
  }
  else {
    if (*(char *)(in_ECX + 0x65) != '\0') {
      uVar3 = 5;
      uStack_4 = 0;
      goto LAB_10087f5d;
    }
    if (*(char *)(in_ECX + 5) == '\0') {
      if (*(char *)(in_ECX + 6) != '\0') {
        uVar3 = 3;
      }
    }
    else {
      uVar3 = 4;
    }
  }
  uStack_4 = 0x3f4ccccd;
LAB_10087f5d:
  uVar1 = **(undefined4 **)(in_ECX + 0x20);
  DXUTBlendColor::Blend(uVar3,param_2,uStack_4);
  CDXUTDialog::DrawSprite(uVar1,in_ECX + 0x3d);
  iVar2 = *(int *)(*(int *)(in_ECX + 0x20) + 4);
  if (*(char *)(in_ECX + 0x76) == '\0') {
    DXUTBlendColor::Blend(uVar3,param_2,uStack_4);
  }
  else {
    *(undefined4 *)(iVar2 + 0x34) = *(undefined4 *)(in_ECX + 0x77);
    *(undefined4 *)(iVar2 + 0x38) = *(undefined4 *)(in_ECX + 0x7b);
    *(undefined4 *)(iVar2 + 0x3c) = *(undefined4 *)(in_ECX + 0x7f);
    *(undefined4 *)(iVar2 + 0x40) = *(undefined4 *)(in_ECX + 0x83);
  }
  CDXUTDialog::DrawSprite(iVar2,in_ECX + 0x66);
  return;
}

/* ---- 10088020 CDXUTScrollBar::UpdateRects  size=116  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTScrollBar::UpdateRects(void)

{
  LPRECT lprc;
  int in_ECX;
  
  CDXUTControl::UpdateRects();
  lprc = (LPRECT)(in_ECX + 0x4e);
  SetRect(lprc,*(int *)(in_ECX + 0x3d),*(int *)(in_ECX + 0x41),*(int *)(in_ECX + 0x45),
          (*(int *)(in_ECX + 0x45) - *(int *)(in_ECX + 0x3d)) + *(int *)(in_ECX + 0x41));
  SetRect((LPRECT)(in_ECX + 0x5e),*(int *)(in_ECX + 0x3d),
          (*(int *)(in_ECX + 0x3d) - *(int *)(in_ECX + 0x45)) + *(int *)(in_ECX + 0x49),
          *(int *)(in_ECX + 0x45),*(int *)(in_ECX + 0x49));
  SetRect((LPRECT)(in_ECX + 0x6e),lprc->left,*(int *)(in_ECX + 0x5a),*(int *)(in_ECX + 0x66),
          *(int *)(in_ECX + 0x62));
  *(LONG *)(in_ECX + 0x7e) = lprc->left;
  *(undefined4 *)(in_ECX + 0x86) = *(undefined4 *)(in_ECX + 0x56);
  UpdateThumbRect();
  return;
}

/* ---- 100880a0 CDXUTScrollBar::Scroll  size=31  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTScrollBar::Scroll(int param_1)

{
  int in_ECX;
  
  *(int *)(in_ECX + 0x8e) = *(int *)(in_ECX + 0x8e) + param_1;
  Cap();
  UpdateThumbRect();
  return;
}

/* ---- 100880c0 CDXUTScrollBar::HandleMouse  size=615  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTScrollBar::HandleMouse(undefined4 param_1,int param_2,int param_3)

{
  POINT pt;
  POINT pt_00;
  POINT pt_01;
  BOOL BVar1;
  HWND pHVar2;
  int in_ECX;
  int iVar3;
  int iVar4;
  float10 fVar5;
  
  *(int *)(in_ECX + 0x9e) = param_2;
  *(int *)(in_ECX + 0xa2) = param_3;
  switch(param_1) {
  case 0x200:
    if (g_1014394D == '\0') {
      return 0;
    }
    iVar3 = param_3 - g_10143950;
    *(int *)(in_ECX + 0x8a) =
         *(int *)(in_ECX + 0x8a) + ((param_3 - *(int *)(in_ECX + 0x82)) - g_10143950);
    *(int *)(in_ECX + 0x82) = iVar3;
    if (iVar3 < *(int *)(in_ECX + 0x72)) {
      iVar3 = *(int *)(in_ECX + 0x72) - iVar3;
    }
    else {
      if (*(int *)(in_ECX + 0x8a) <= *(int *)(in_ECX + 0x7a)) goto LAB_100882cd;
      iVar3 = *(int *)(in_ECX + 0x7a) - *(int *)(in_ECX + 0x8a);
    }
    OffsetRect((LPRECT)(in_ECX + 0x7e),0,iVar3);
LAB_100882cd:
    iVar3 = ((*(int *)(in_ECX + 0x82) - *(int *)(in_ECX + 0x8a)) - *(int *)(in_ECX + 0x72)) +
            *(int *)(in_ECX + 0x7a);
    iVar4 = (*(int *)(in_ECX + 0x9a) - *(int *)(in_ECX + 0x92)) - *(int *)(in_ECX + 0x96);
    *(int *)(in_ECX + 0x8e) =
         (((iVar3 / (iVar4 * 2) - *(int *)(in_ECX + 0x72)) + *(int *)(in_ECX + 0x82)) * iVar4) /
         iVar3 + *(int *)(in_ECX + 0x96);
    return 1;
  case 0x201:
  case 0x203:
    pt.y = param_3;
    pt.x = param_2;
    BVar1 = PtInRect((RECT *)(in_ECX + 0x4e),pt);
    if (BVar1 != 0) {
      pHVar2 = (HWND)DXUTGetHWND();
      SetCapture(pHVar2);
      if (*(int *)(in_ECX + 0x96) < *(int *)(in_ECX + 0x8e)) {
        *(int *)(in_ECX + 0x8e) = *(int *)(in_ECX + 0x8e) + -1;
      }
      UpdateThumbRect();
      *(undefined4 *)(in_ECX + 0xa6) = 1;
      fVar5 = (float10)DXUTGetTime();
      *(double *)(in_ECX + 0xaa) = (double)fVar5;
      return 1;
    }
    pt_00.y = param_3;
    pt_00.x = param_2;
    BVar1 = PtInRect((RECT *)(in_ECX + 0x5e),pt_00);
    if (BVar1 != 0) {
      pHVar2 = (HWND)DXUTGetHWND();
      SetCapture(pHVar2);
      if (*(int *)(in_ECX + 0x92) + *(int *)(in_ECX + 0x8e) < *(int *)(in_ECX + 0x9a)) {
        *(int *)(in_ECX + 0x8e) = *(int *)(in_ECX + 0x8e) + 1;
      }
      UpdateThumbRect();
      *(undefined4 *)(in_ECX + 0xa6) = 2;
      fVar5 = (float10)DXUTGetTime();
      *(double *)(in_ECX + 0xaa) = (double)fVar5;
      return 1;
    }
    pt_01.y = param_3;
    pt_01.x = param_2;
    BVar1 = PtInRect((RECT *)(in_ECX + 0x7e),pt_01);
    if (BVar1 != 0) {
      pHVar2 = (HWND)DXUTGetHWND();
      SetCapture(pHVar2);
      g_10143950 = param_3 - *(int *)(in_ECX + 0x82);
      g_1014394D = 1;
      return 1;
    }
    if ((*(int *)(in_ECX + 0x7e) <= param_2) && (param_2 < *(int *)(in_ECX + 0x86))) {
      pHVar2 = (HWND)DXUTGetHWND();
      SetCapture(pHVar2);
      if ((param_3 < *(int *)(in_ECX + 0x82)) && (*(int *)(in_ECX + 0x72) <= param_3)) {
        Scroll(1 - *(int *)(in_ECX + 0x92));
        return 1;
      }
      if ((*(int *)(in_ECX + 0x8a) <= param_3) && (param_3 < *(int *)(in_ECX + 0x7a))) {
        Scroll(*(int *)(in_ECX + 0x92) + -1);
        return 1;
      }
    }
    break;
  case 0x202:
    g_1014394D = '\0';
    ReleaseCapture();
    UpdateThumbRect();
    *(undefined4 *)(in_ECX + 0xa6) = 0;
  }
  return 0;
}

/* ---- 10088340 CDXUTScrollBar::Render  size=507  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTScrollBar::Render(undefined4 param_1,undefined4 param_2)

{
  double dVar1;
  undefined4 uVar2;
  BOOL BVar3;
  int in_ECX;
  undefined4 uVar4;
  float10 fVar5;
  
  if (*(int *)(in_ECX + 0xa6) != 0) {
    fVar5 = (float10)DXUTGetTime();
    dVar1 = (double)fVar5;
    BVar3 = PtInRect((RECT *)(in_ECX + 0x4e),*(POINT *)(in_ECX + 0x9e));
    if (BVar3 == 0) {
      BVar3 = PtInRect((RECT *)(in_ECX + 0x5e),*(POINT *)(in_ECX + 0x9e));
      if (BVar3 == 0) goto LAB_10088467;
      if (*(int *)(in_ECX + 0xa6) == 2) {
        if (dVar1 - *(double *)(in_ECX + 0xaa) <= 0.33) goto LAB_10088467;
        Scroll(1);
        *(undefined4 *)(in_ECX + 0xa6) = 4;
      }
      else {
        if ((*(int *)(in_ECX + 0xa6) != 4) || (dVar1 - *(double *)(in_ECX + 0xaa) <= 0.05))
        goto LAB_10088467;
        Scroll(1);
      }
    }
    else if (*(int *)(in_ECX + 0xa6) == 1) {
      if (dVar1 - *(double *)(in_ECX + 0xaa) <= 0.33) goto LAB_10088467;
      Scroll(0xffffffff);
      *(undefined4 *)(in_ECX + 0xa6) = 3;
    }
    else {
      if ((*(int *)(in_ECX + 0xa6) != 3) || (dVar1 - *(double *)(in_ECX + 0xaa) <= 0.05))
      goto LAB_10088467;
      Scroll(0xffffffff);
    }
    *(double *)(in_ECX + 0xaa) = dVar1;
  }
LAB_10088467:
  uVar4 = 0;
  if (*(char *)(in_ECX + 4) == '\0') {
    uVar4 = 2;
  }
  else if ((*(char *)(in_ECX + 0x3c) == '\0') || (*(char *)(in_ECX + 0x4d) == '\0')) {
    uVar4 = 1;
  }
  else if (*(char *)(in_ECX + 5) == '\0') {
    if (*(char *)(in_ECX + 6) != '\0') {
      uVar4 = 3;
    }
  }
  else {
    uVar4 = 4;
  }
  uVar2 = **(undefined4 **)(in_ECX + 0x20);
  DXUTBlendColor::Blend(uVar4,param_2,0x3f4ccccd);
  CDXUTDialog::DrawSprite(uVar2,in_ECX + 0x6e);
  uVar2 = *(undefined4 *)(*(int *)(in_ECX + 0x20) + 4);
  DXUTBlendColor::Blend(uVar4,param_2,0x3f4ccccd);
  CDXUTDialog::DrawSprite(uVar2,in_ECX + 0x4e);
  uVar2 = *(undefined4 *)(*(int *)(in_ECX + 0x20) + 8);
  DXUTBlendColor::Blend(uVar4,param_2,0x3f4ccccd);
  CDXUTDialog::DrawSprite(uVar2,in_ECX + 0x5e);
  uVar2 = *(undefined4 *)(*(int *)(in_ECX + 0x20) + 0xc);
  DXUTBlendColor::Blend(uVar4,param_2,0x3f4ccccd);
  CDXUTDialog::DrawSprite(uVar2,in_ECX + 0x7e);
  return;
}

/* ---- 10088540 CDXUTScrollBar::SetTrackRange  size=33  callers=6  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTScrollBar::SetTrackRange(undefined4 param_1,undefined4 param_2)

{
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 0x96) = param_1;
  *(undefined4 *)(in_ECX + 0x9a) = param_2;
  Cap();
  UpdateThumbRect();
  return;
}

/* ---- 10088570 CDXUTListBox::UpdateRects  size=256  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTListBox::UpdateRects(void)

{
  LPRECT lprc;
  undefined4 uVar1;
  int iVar2;
  int in_ECX;
  
  CDXUTControl::UpdateRects();
  lprc = (LPRECT)(in_ECX + 0x11f);
  lprc->left = *(LONG *)(in_ECX + 0x3d);
  *(undefined4 *)(in_ECX + 0x123) = *(undefined4 *)(in_ECX + 0x41);
  *(undefined4 *)(in_ECX + 0x127) = *(undefined4 *)(in_ECX + 0x45);
  *(undefined4 *)(in_ECX + 299) = *(undefined4 *)(in_ECX + 0x49);
  *(int *)(in_ECX + 0x127) = *(int *)(in_ECX + 0x127) - *(int *)(in_ECX + 0x12f);
  InflateRect(lprc,-*(int *)(in_ECX + 0x133),-*(int *)(in_ECX + 0x133));
  uVar1 = *(undefined4 *)(in_ECX + 0x123);
  ((LPRECT)(in_ECX + 0x10f))->left = lprc->left;
  *(undefined4 *)(in_ECX + 0x113) = uVar1;
  *(undefined4 *)(in_ECX + 0x117) = *(undefined4 *)(in_ECX + 0x127);
  *(undefined4 *)(in_ECX + 0x11b) = *(undefined4 *)(in_ECX + 299);
  InflateRect((LPRECT)(in_ECX + 0x10f),-*(int *)(in_ECX + 0x137),0);
  *(int *)(in_ECX + 0x65) = *(int *)(in_ECX + 0x45) - *(int *)(in_ECX + 0x12f);
  *(undefined4 *)(in_ECX + 0x69) = *(undefined4 *)(in_ECX + 0x41);
  (**(code **)(*(int *)(in_ECX + 0x5d) + 0x4c))();
  *(undefined4 *)(in_ECX + 0x6d) = *(undefined4 *)(in_ECX + 0x12f);
  *(undefined4 *)(in_ECX + 0x71) = *(undefined4 *)(in_ECX + 0x14);
  (**(code **)(*(int *)(in_ECX + 0x5d) + 0x4c))();
  iVar2 = CDXUTDialog::GetFont(*(undefined4 *)(**(int **)(in_ECX + 0x20) + 4));
  if ((iVar2 != 0) && (*(int *)(iVar2 + 0x108) != 0)) {
    *(int *)(in_ECX + 0xef) =
         (*(int *)(in_ECX + 0x11b) - *(int *)(in_ECX + 0x113)) / *(int *)(iVar2 + 0x108);
    CDXUTScrollBar::Cap();
    CDXUTScrollBar::UpdateThumbRect();
    CDXUTScrollBar::ShowItem(*(undefined4 *)(in_ECX + 0x143));
  }
  return;
}

/* ---- 10088670 FUN_10088670  size=113  callers=0  [library] ----
 */
void FUN_10088670(int param_1)

{
  int in_ECX;
  
  if ((-1 < param_1) && (param_1 < *(int *)(in_ECX + 0x150))) {
    crt::Delete(*(void **)(*(int *)(in_ECX + 0x14c) + param_1 * 4));
    FUN_100861e0(param_1);
    CDXUTScrollBar::SetTrackRange(0,*(undefined4 *)(in_ECX + 0x150));
    if (*(int *)(in_ECX + 0x150) <= *(int *)(in_ECX + 0x143)) {
      *(int *)(in_ECX + 0x143) = *(int *)(in_ECX + 0x150) + -1;
    }
    CDXUTDialog::SendEvent(0x702,1,in_ECX);
  }
  return;
}

/* ---- 100886f0 CDXUTListBox::SetItemColumn  size=106  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTListBox::SetItemColumn(int param_1,int param_2,char *param_3)

{
  int in_ECX;
  int iVar1;
  undefined4 *puVar2;
  
  if ((((-1 < param_1) && (param_1 < *(int *)(in_ECX + 0x150))) && (-1 < param_2)) &&
     (param_2 < *(int *)(in_ECX + 0x4d))) {
    puVar2 = (undefined4 *)
             (*(int *)(*(int *)(in_ECX + 0x14c) + param_1 * 4) + 0x101 + param_2 * 0x81);
    for (iVar1 = 0x20; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar2 = 0;
      puVar2 = puVar2 + 1;
    }
    _strncpy((char *)(*(int *)(*(int *)(in_ECX + 0x14c) + param_1 * 4) + 0x101 + param_2 * 0x81),
             param_3,0x80);
  }
  return;
}

/* ---- 10088760 CDXUTListBox::GetSelectedIndex  size=85  callers=3  [reversed] ----
 */
/* samp-re: reversed */

int CDXUTListBox::GetSelectedIndex(int param_1)

{
  int in_ECX;
  int *piVar1;
  
  if (param_1 < -1) {
    return -1;
  }
  if ((*(byte *)(in_ECX + 0x13f) & 1) != 0) {
    param_1 = param_1 + 1;
    if (param_1 < *(int *)(in_ECX + 0x150)) {
      piVar1 = (int *)(*(int *)(in_ECX + 0x14c) + param_1 * 4);
      do {
        if (*(char *)(*piVar1 + 0x298) != '\0') {
          return param_1;
        }
        param_1 = param_1 + 1;
        piVar1 = piVar1 + 1;
      } while (param_1 < *(int *)(in_ECX + 0x150));
    }
    return -1;
  }
  return *(int *)(in_ECX + 0x143);
}

/* ---- 100887e0 CDXUTEditBox::HandleKeyboard  size=538  callers=0  [reversed] ----
 */
/* samp-re: reversed */

bool CDXUTEditBox::HandleKeyboard(int param_1,int param_2)

{
  int *piVar1;
  char cVar2;
  SHORT SVar3;
  int iVar4;
  int in_ECX;
  int iVar5;
  bool bVar6;
  
  if ((*(char *)(in_ECX + 0x3c) == '\0') || (*(char *)(in_ECX + 4) == '\0')) {
    return false;
  }
  bVar6 = false;
  if (param_1 == 0x100) {
    switch(param_2) {
    default:
      bVar6 = param_2 != 0x1b;
    case 9:
      break;
    case 0x23:
      iVar5 = lstrlenW(*(LPCWSTR *)(in_ECX + 0x4d));
      PlaceCaret(iVar5);
      SVar3 = GetKeyState(0x10);
      if (-1 < SVar3) {
        *(undefined4 *)(in_ECX + 0x11e) = *(undefined4 *)(in_ECX + 0x119);
      }
      ResetCaretBlink();
      return true;
    case 0x24:
      PlaceCaret(0);
      SVar3 = GetKeyState(0x10);
      if (-1 < SVar3) {
        *(undefined4 *)(in_ECX + 0x11e) = *(undefined4 *)(in_ECX + 0x119);
      }
      ResetCaretBlink();
      return true;
    case 0x25:
      SVar3 = GetKeyState(0x11);
      piVar1 = (int *)(in_ECX + 0x119);
      if (SVar3 < 0) {
        CUniBuffer::GetPriorItemPos(*piVar1,piVar1);
        iVar5 = *piVar1;
      }
      else {
        if (*piVar1 < 1) goto LAB_10088961;
        iVar5 = *piVar1 + -1;
      }
      PlaceCaret(iVar5);
LAB_10088961:
      SVar3 = GetKeyState(0x10);
      if (-1 < SVar3) {
        *(int *)(in_ECX + 0x11e) = *piVar1;
      }
      ResetCaretBlink();
      return true;
    case 0x26:
    case 0x28:
      return true;
    case 0x27:
      SVar3 = GetKeyState(0x11);
      piVar1 = (int *)(in_ECX + 0x119);
      if (SVar3 < 0) {
        CUniBuffer::GetNextItemPos(*piVar1,piVar1);
        iVar5 = *piVar1;
      }
      else {
        iVar5 = *piVar1;
        iVar4 = lstrlenW(*(LPCWSTR *)(in_ECX + 0x4d));
        if (iVar4 <= iVar5) goto LAB_100889c3;
        iVar5 = iVar5 + 1;
      }
      PlaceCaret(iVar5);
LAB_100889c3:
      SVar3 = GetKeyState(0x10);
      if (-1 < SVar3) {
        *(int *)(in_ECX + 0x11e) = *piVar1;
      }
      ResetCaretBlink();
      return true;
    case 0x2d:
      SVar3 = GetKeyState(0x11);
      if (SVar3 < 0) {
        CopyToClipboard();
        return false;
      }
      SVar3 = GetKeyState(0x10);
      if (-1 < SVar3) {
        *(bool *)(in_ECX + 0x11d) = *(char *)(in_ECX + 0x11d) == '\0';
        return false;
      }
      PasteFromClipboard();
      return false;
    case 0x2e:
      if (*(int *)(in_ECX + 0x119) == *(int *)(in_ECX + 0x11e)) {
        cVar2 = CUniBuffer::RemoveChar(*(int *)(in_ECX + 0x119));
        if (cVar2 == '\0') goto LAB_1008891c;
      }
      else {
        DeleteSelectionText();
      }
      CDXUTDialog::SendEvent(0x602,1,in_ECX);
LAB_1008891c:
      ResetCaretBlink();
      return true;
    }
  }
  return bVar6;
}

/* ---- 10088a50 CDXUTEditBox::HandleMouse  size=410  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTEditBox::HandleMouse(int param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  HWND hWnd;
  int iVar2;
  int *in_ECX;
  int unaff_EBX;
  int unaff_ESI;
  int local_8;
  int local_4;
  
  if (((char)in_ECX[0xf] == '\0') || ((char)in_ECX[1] == '\0')) {
    return 0;
  }
  switch(param_1) {
  case 0x200:
    if (*(char *)((int)in_ECX + 0x137) != '\0') {
      CUniBuffer::CPtoX(*(undefined4 *)((int)in_ECX + 0x122),0,&local_4);
      iVar2 = CUniBuffer::XtoCP((local_4 - in_ECX[0x1a]) + param_2,&param_1,&local_8);
      if (-1 < iVar2) {
        if ((local_8 != 0) && (iVar2 = lstrlenW(*(LPCWSTR *)((int)in_ECX + 0x4d)), param_1 < iVar2))
        {
          PlaceCaret(param_1 + 1);
          return 0;
        }
        PlaceCaret(param_1);
      }
    }
    break;
  case 0x201:
  case 0x203:
    if (*(char *)((int)in_ECX + 6) == '\0') {
      CDXUTDialog::RequestFocus(in_ECX);
    }
    iVar2 = param_2;
    iVar1 = (**(code **)(*in_ECX + 0x34))(param_2,param_3);
    if (iVar1 != 0) {
      *(undefined1 *)((int)in_ECX + 0x137) = 1;
      hWnd = (HWND)DXUTGetHWND();
      SetCapture(hWnd);
      CUniBuffer::CPtoX(*(undefined4 *)((int)in_ECX + 0x122),0,&stack0xfffffff0);
      iVar2 = CUniBuffer::XtoCP((iVar2 - in_ECX[0x1a]) + unaff_EBX,&local_4,&stack0xfffffff4);
      if (-1 < iVar2) {
        if ((unaff_ESI != 0) &&
           (iVar2 = lstrlenW(*(LPCWSTR *)((int)in_ECX + 0x4d)), local_4 < iVar2)) {
          local_4 = local_4 + 1;
        }
        PlaceCaret(local_4);
        *(undefined4 *)((int)in_ECX + 0x11e) = *(undefined4 *)((int)in_ECX + 0x119);
        ResetCaretBlink();
      }
      return 1;
    }
    break;
  case 0x202:
    ReleaseCapture();
    *(undefined1 *)((int)in_ECX + 0x137) = 0;
    return 0;
  }
  return 0;
}

/* ---- 10088c00 CDXUTEditBox::OnFocusIn  size=9  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTEditBox::OnFocusIn(void)

{
  int in_ECX;
  
  *(undefined1 *)(in_ECX + 6) = 1;
  ResetCaretBlink();
  return;
}

/* ---- 10088c10 CDXUTEditBox::MsgProc  size=545  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTEditBox::MsgProc(int param_1,uint param_2)

{
  char *pcVar1;
  char cVar2;
  int iVar3;
  char *pcVar4;
  int iVar5;
  ushort *puVar6;
  int in_ECX;
  ushort uVar7;
  
  if ((*(char *)(in_ECX + 0x3c) == '\0') || (*(char *)(in_ECX + 4) == '\0')) {
    return 0;
  }
  if (param_1 == 0x101) {
    if (param_2 != 0xd) {
      return 0;
    }
    CDXUTDialog::SendEvent(0x601,1,in_ECX);
    return 1;
  }
  if (param_1 != 0x102) {
    return 0;
  }
  uVar7 = (ushort)param_2;
  switch(param_2 & 0xffff) {
  case 1:
    if (*(int *)(in_ECX + 0x11e) == *(int *)(in_ECX + 0x119)) {
      *(undefined4 *)(in_ECX + 0x11e) = 0;
      iVar3 = lstrlenW(*(LPCWSTR *)(in_ECX + 0x4d));
      PlaceCaret(iVar3);
      return 1;
    }
    break;
  case 2:
  case 4:
  case 5:
  case 6:
  case 7:
  case 9:
  case 10:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xe:
  case 0xf:
  case 0x10:
  case 0x11:
  case 0x12:
  case 0x13:
  case 0x14:
  case 0x15:
  case 0x17:
  case 0x19:
  case 0x1a:
  case 0x1b:
  case 0x1c:
  case 0x1d:
    break;
  case 3:
  case 0x18:
    CopyToClipboard();
    if (uVar7 == 0x18) {
      DeleteSelectionText();
      goto LAB_10088cd7;
    }
    break;
  case 8:
    iVar3 = *(int *)(in_ECX + 0x119);
    if (iVar3 == *(int *)(in_ECX + 0x11e)) {
      if (iVar3 < 1) goto LAB_10088ca8;
      PlaceCaret(iVar3 + -1);
      *(undefined4 *)(in_ECX + 0x11e) = *(undefined4 *)(in_ECX + 0x119);
      CUniBuffer::RemoveChar(*(undefined4 *)(in_ECX + 0x119));
    }
    else {
      DeleteSelectionText();
    }
    CDXUTDialog::SendEvent(0x602,1,in_ECX);
LAB_10088ca8:
    ResetCaretBlink();
    return 1;
  case 0x16:
    PasteFromClipboard();
LAB_10088cd7:
    CDXUTDialog::SendEvent(0x602,1,in_ECX);
    return 1;
  default:
    if (*(int *)(in_ECX + 0x119) != *(int *)(in_ECX + 0x11e)) {
      DeleteSelectionText();
    }
    pcVar4 = (char *)GetText();
    pcVar1 = pcVar4 + 1;
    do {
      cVar2 = *pcVar4;
      pcVar4 = pcVar4 + 1;
    } while (cVar2 != '\0');
    if (0x7f < (uint)((int)pcVar4 - (int)pcVar1)) {
      return 1;
    }
    if (*(char *)(in_ECX + 0x11d) == '\0') {
      iVar3 = *(int *)(in_ECX + 0x119);
      iVar5 = lstrlenW(*(LPCWSTR *)(in_ECX + 0x4d));
      if (iVar5 <= iVar3) goto LAB_10088db1;
      if (uVar7 < 0x100) {
        cVar2 = CUniBuffer::SetCharAnsi(iVar3,param_2);
        goto LAB_10088dcf;
      }
      puVar6 = (ushort *)CUniBuffer::At(iVar3);
      *puVar6 = uVar7;
      PlaceCaret(*(int *)(in_ECX + 0x119) + 1);
      *(undefined4 *)(in_ECX + 0x11e) = *(undefined4 *)(in_ECX + 0x119);
    }
    else {
LAB_10088db1:
      if (uVar7 < 0x100) {
        cVar2 = CUniBuffer::InsertCharAnsi(*(undefined4 *)(in_ECX + 0x119),param_2);
      }
      else {
        cVar2 = CUniBuffer::InsertChar(*(undefined4 *)(in_ECX + 0x119),param_2);
      }
LAB_10088dcf:
      if (cVar2 != '\0') {
        PlaceCaret(*(int *)(in_ECX + 0x119) + 1);
        *(undefined4 *)(in_ECX + 0x11e) = *(undefined4 *)(in_ECX + 0x119);
      }
    }
    ResetCaretBlink();
    CDXUTDialog::SendEvent(0x602,1,in_ECX);
  }
  return 1;
}

/* ---- 10088f20 CDXUTIMEEditBox::OnFocusIn  size=94  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CDXUTIMEEditBox::OnFocusIn(void)

{
  int iVar1;
  
  CDXUTEditBox::OnFocusIn();
  if (g_10141570 != '\0') {
    (*(code *)PTR_Dummy_ImmAssociateContext_10102c3c)(_DAT_00c97c1c,g_10141568);
    CheckToggleState();
    iVar1 = (*(code *)PTR_Dummy_ImmGetContext_10102c34)(_DAT_00c97c1c);
    if (iVar1 != 0) {
      if (g_10141570 == '\0') {
        g_101424DC = 0;
      }
      (*(code *)PTR_Dummy_ImmReleaseContext_10102c38)(_DAT_00c97c1c,iVar1);
      CheckToggleState();
      return;
    }
  }
  return;
}

/* ---- 10088f80 CDXUTIMEEditBox::HandleMouse  size=837  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4
CDXUTIMEEditBox::HandleMouse(int param_1,int param_2,int param_3,undefined4 param_4,int param_5)

{
  int *piVar1;
  bool bVar2;
  POINT pt;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  BOOL BVar7;
  int in_ECX;
  uint uVar8;
  LPCWSTR lpString;
  undefined4 uVar9;
  undefined4 *puVar10;
  
  iVar5 = param_3;
  iVar6 = param_2;
  if ((*(char *)(in_ECX + 0x3c) == '\0') || (*(char *)(in_ECX + 4) == '\0')) {
    return 0;
  }
  if ((param_1 != 0x201) && (param_1 != 0x203)) {
LAB_100892a3:
    uVar9 = CDXUTEditBox::HandleMouse(param_1,iVar6,iVar5,param_4,param_5);
    return uVar9;
  }
  iVar3 = CDXUTDialog::GetFont(*(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x20) + 0x24) + 4));
  puVar10 = &param_2;
  uVar9 = 0;
  iVar4 = lstrlenW(g_101424EC);
  CUniBuffer::CPtoX(iVar4,uVar9,puVar10);
  if ((iVar6 < g_1014155C) ||
     (((iVar5 < DAT_10141560 || (param_2 + g_1014155C <= iVar6)) ||
      (*(int *)(iVar3 + 0x108) + DAT_10141560 <= iVar5)))) {
    if ((DAT_1014392b == '\0') ||
       (pt.y = iVar5, pt.x = iVar6, BVar7 = PtInRect((RECT *)&DAT_1014392c,pt), BVar7 == 0))
    goto LAB_100892a3;
    if (g_10141571 == '\0') {
      CUniBuffer::XtoCP(iVar6 - DAT_1014392c,&param_1,&param_5);
      iVar5 = 0;
      iVar6 = DAT_1014391b - 1;
      if (DAT_1014391b != 0) {
        lpString = (LPCWSTR)&g_10142500;
        uVar8 = 0;
        do {
          if (param_1 < iVar5) {
            iVar6 = uVar8 - 1;
            break;
          }
          iVar3 = lstrlenW(lpString);
          iVar5 = iVar5 + 1 + iVar3;
          uVar8 = uVar8 + 1;
          lpString = lpString + 0x100;
        } while (uVar8 < DAT_1014391b);
      }
      if (((g_101424C0 & 0x3ff) == 4) || ((g_101424C0 & 0x3ff) == 0x12)) {
        SendKey(CONCAT31((int3)((uint)iVar6 >> 8),(char)iVar6 + '1'));
        return 1;
      }
    }
    else {
      iVar6 = (iVar5 - DAT_10143930) / *(int *)(iVar3 + 0x108);
      if (iVar6 < (int)DAT_1014391b) {
        uVar8 = g_101424C0 & 0x3ff;
        if (uVar8 != 4) {
          if (uVar8 == 0x11) {
            param_1 = CONCAT31(param_1._1_3_,(DAT_1014391f < iVar6) * '\x02' + '&');
            uVar9 = param_1;
            uVar8 = iVar6 - DAT_1014391f >> 0x1f;
            iVar6 = (iVar6 - DAT_1014391f ^ uVar8) - uVar8;
            if (0 < iVar6) {
              do {
                SendKey(uVar9);
                iVar6 = iVar6 + -1;
              } while (iVar6 != 0);
            }
            SendKey(0x27);
            SendKey(0x25);
            return 1;
          }
          if (uVar8 != 0x12) {
            return 1;
          }
        }
        SendKey(CONCAT31((int3)((uint)iVar6 >> 8),(char)iVar6 + '1'));
        return 1;
      }
    }
  }
  else {
    CUniBuffer::XtoCP(iVar6 - g_1014155C,&param_1,&param_5);
    iVar6 = param_1;
    if ((param_5 != 0) && (iVar5 = lstrlenW(g_101424EC), iVar6 = param_1, param_1 < iVar5)) {
      iVar6 = param_1 + 1;
    }
    iVar5 = (*(code *)PTR_Dummy_ImmGetContext_10102c34)(_DAT_00c97c1c);
    if (iVar5 != 0) {
      iVar3 = 0;
      (*(code *)PTR_Dummy_ImmNotifyIME_10102c58)(iVar5,0x11,0);
      (*(code *)PTR_Dummy_ImmReleaseContext_10102c38)(_DAT_00c97c1c,iVar5);
      if ((g_101424C0 & 0x3ff) != 4) {
        if ((g_101424C0 & 0x3ff) != 0x11) {
          return 1;
        }
        if (g_1014156C != -1) {
          iVar5 = 0;
          iVar6 = DAT_1014167c;
          while (iVar6 <= iVar3) {
            piVar1 = &DAT_10141680 + iVar5;
            iVar5 = iVar5 + 1;
            iVar6 = *piVar1;
          }
          iVar3 = 0;
          iVar6 = DAT_1014167c;
          while (iVar6 <= g_1014156C) {
            piVar1 = &DAT_10141680 + iVar3;
            iVar3 = iVar3 + 1;
            iVar6 = *piVar1;
          }
          uVar8 = iVar5 - iVar3 >> 0x1f;
          iVar6 = (iVar5 - iVar3 ^ uVar8) - uVar8;
          if (iVar6 < 1) {
            return 1;
          }
          do {
            SendKey((iVar3 < iVar5) * '\x02' + '%');
            iVar6 = iVar6 + -1;
          } while (iVar6 != 0);
          return 1;
        }
      }
      bVar2 = g_10141550 < iVar6;
      uVar8 = iVar6 - g_10141550 >> 0x1f;
      iVar6 = (iVar6 - g_10141550 ^ uVar8) - uVar8;
      if (0 < iVar6) {
        do {
          SendKey(bVar2 * '\x02' + '%');
          iVar6 = iVar6 + -1;
        } while (iVar6 != 0);
        return 1;
      }
    }
  }
  return 1;
}

/* ---- 10089300 ControlArray::Add  size=40  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int ControlArray::Add(undefined4 *param_1)

{
  int iVar1;
  int *in_ECX;
  
  iVar1 = SetSizeInternal(in_ECX[1] + 1);
  if (-1 < iVar1) {
    *(undefined4 *)(*in_ECX + in_ECX[1] * 4) = *param_1;
    in_ECX[1] = in_ECX[1] + 1;
    iVar1 = 0;
  }
  return iVar1;
}

/* ---- 10089340 ElementHolderArray::Add  size=40  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int ElementHolderArray::Add(undefined4 *param_1)

{
  int iVar1;
  int *in_ECX;
  
  iVar1 = SetSizeInternal(in_ECX[1] + 1);
  if (-1 < iVar1) {
    *(undefined4 *)(*in_ECX + in_ECX[1] * 4) = *param_1;
    in_ECX[1] = in_ECX[1] + 1;
    iVar1 = 0;
  }
  return iVar1;
}

/* ---- 10089380 TextureNodeArray::Add  size=40  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int TextureNodeArray::Add(undefined4 *param_1)

{
  int iVar1;
  int *in_ECX;
  
  iVar1 = SetSizeInternal(in_ECX[1] + 1);
  if (-1 < iVar1) {
    *(undefined4 *)(*in_ECX + in_ECX[1] * 4) = *param_1;
    in_ECX[1] = in_ECX[1] + 1;
    iVar1 = 0;
  }
  return iVar1;
}

/* ---- 100893c0 FontNodeArray::Add  size=40  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int FontNodeArray::Add(undefined4 *param_1)

{
  int iVar1;
  int *in_ECX;
  
  iVar1 = SetSizeInternal(in_ECX[1] + 1);
  if (-1 < iVar1) {
    *(undefined4 *)(*in_ECX + in_ECX[1] * 4) = *param_1;
    in_ECX[1] = in_ECX[1] + 1;
    iVar1 = 0;
  }
  return iVar1;
}

/* ---- 10089400 ElementArray::Add  size=40  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int ElementArray::Add(undefined4 *param_1)

{
  int iVar1;
  int *in_ECX;
  
  iVar1 = SetSizeInternal(in_ECX[1] + 1);
  if (-1 < iVar1) {
    *(undefined4 *)(*in_ECX + in_ECX[1] * 4) = *param_1;
    in_ECX[1] = in_ECX[1] + 1;
    iVar1 = 0;
  }
  return iVar1;
}

/* ---- 10089440 ListItemArray::Add  size=40  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int ListItemArray::Add(undefined4 *param_1)

{
  int iVar1;
  int *in_ECX;
  
  iVar1 = SetSizeInternal(in_ECX[1] + 1);
  if (-1 < iVar1) {
    *(undefined4 *)(*in_ECX + in_ECX[1] * 4) = *param_1;
    in_ECX[1] = in_ECX[1] + 1;
    iVar1 = 0;
  }
  return iVar1;
}

/* ---- 100894e0 FUN_100894e0  size=40  callers=1  [library] ----
 */
int FUN_100894e0(undefined4 *param_1)

{
  int iVar1;
  int *in_ECX;
  
  iVar1 = FUN_100865e0(in_ECX[1] + 1);
  if (-1 < iVar1) {
    *(undefined4 *)(*in_ECX + in_ECX[1] * 4) = *param_1;
    in_ECX[1] = in_ECX[1] + 1;
    iVar1 = 0;
  }
  return iVar1;
}

/* ---- 10089520 LocaleArray::Add  size=60  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int LocaleArray::Add(undefined4 *param_1)

{
  int iVar1;
  int *in_ECX;
  undefined4 *puVar2;
  
  iVar1 = SetSizeInternal(in_ECX[1] + 1);
  if (-1 < iVar1) {
    puVar2 = (undefined4 *)(in_ECX[1] * 0x8a + *in_ECX);
    for (iVar1 = 0x22; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar2 = *param_1;
      param_1 = param_1 + 1;
      puVar2 = puVar2 + 1;
    }
    *(undefined2 *)puVar2 = *(undefined2 *)param_1;
    in_ECX[1] = in_ECX[1] + 1;
    iVar1 = 0;
  }
  return iVar1;
}

/* ---- 100895c0 CDXUTDialog::Refresh  size=115  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTDialog::Refresh(void)

{
  int in_ECX;
  int iVar1;
  
  if (g_101424D0 != (int *)0x0) {
    (**(code **)(*g_101424D0 + 0x24))();
  }
  if (*(int **)(in_ECX + 0xf) != (int *)0x0) {
    (**(code **)(**(int **)(in_ECX + 0xf) + 0x2c))();
  }
  g_101424D0 = (int *)0x0;
  g_101424D4 = 0;
  iVar1 = 0;
  *(undefined4 *)(in_ECX + 0xf) = 0;
  if (0 < *(int *)(in_ECX + 0x162)) {
    do {
      (**(code **)(**(int **)(*(int *)(in_ECX + 0x15e) + iVar1 * 4) + 8))();
      iVar1 = iVar1 + 1;
    } while (iVar1 < *(int *)(in_ECX + 0x162));
  }
  if (*(char *)(in_ECX + 1) == '\0') {
    return;
  }
  FocusDefaultControl();
  return;
}

/* ---- 10089640 CDXUTDialogResourceManager::AddTexture  size=185  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int CDXUTDialogResourceManager::AddTexture(char *param_1)

{
  char *_Str2;
  int iVar1;
  char *pcVar2;
  int in_ECX;
  int iVar3;
  
  _Str2 = param_1;
  iVar3 = 0;
  if (0 < *(int *)(in_ECX + 0xc)) {
    do {
      iVar1 = __strnicmp(*(char **)(*(int *)(in_ECX + 8) + iVar3 * 4),_Str2,0x103);
      if (iVar1 == 0) {
        return iVar3;
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < *(int *)(in_ECX + 0xc));
  }
  param_1 = crt::New(0x110);
  if (param_1 == (char *)0x0) {
    return -1;
  }
  pcVar2 = param_1;
  for (iVar3 = 0x44; iVar3 != 0; iVar3 = iVar3 + -1) {
    pcVar2[0] = '\0';
    pcVar2[1] = '\0';
    pcVar2[2] = '\0';
    pcVar2[3] = '\0';
    pcVar2 = pcVar2 + 4;
  }
  pcVar2 = param_1;
  for (iVar3 = 0x44; iVar3 != 0; iVar3 = iVar3 + -1) {
    pcVar2[0] = '\0';
    pcVar2[1] = '\0';
    pcVar2[2] = '\0';
    pcVar2[3] = '\0';
    pcVar2 = pcVar2 + 4;
  }
  iVar3 = 0x104;
  pcVar2 = param_1;
  do {
    if (pcVar2[(int)_Str2 - (int)param_1] == '\0') {
      if (iVar3 != 0) goto LAB_100896cd;
      break;
    }
    *pcVar2 = pcVar2[(int)_Str2 - (int)param_1];
    pcVar2 = pcVar2 + 1;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  pcVar2 = pcVar2 + -1;
LAB_100896cd:
  *pcVar2 = '\0';
  TextureNodeArray::Add(&param_1);
  iVar3 = *(int *)(in_ECX + 0xc) + -1;
  if (*(int *)(in_ECX + 0x20) != 0) {
    CreateTexture(iVar3);
  }
  return iVar3;
}

/* ---- 10089700 CDXUTDialog::SetTexture  size=100  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTDialog::SetTexture(uint param_1,undefined4 param_2)

{
  uint uVar1;
  int in_ECX;
  int iVar2;
  
  uVar1 = param_1;
  if (*(uint *)(in_ECX + 0x14a) <= param_1) {
    iVar2 = param_1 - *(uint *)(in_ECX + 0x14a);
    param_1 = 0xffffffff;
    iVar2 = iVar2 + 1;
    do {
      IntArray::Add(&param_1);
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  param_1 = CDXUTDialogResourceManager::AddTexture(param_2);
  IntArray::SetAt(uVar1,&param_1);
  return 0;
}

/* ---- 10089770 CDXUTDialog::MsgProc  size=830  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTDialog::MsgProc(undefined4 param_1,uint param_2,int param_3,undefined4 param_4)

{
  char cVar1;
  ushort uVar2;
  undefined4 uVar3;
  int *piVar4;
  int in_ECX;
  int iVar5;
  int iVar6;
  
  if (*(char *)(in_ECX + 0x13) == '\0') {
    return 0;
  }
  cVar1 = DXUTGetKeyboardFlag();
  if ((cVar1 != '\0') && (((param_2 == 0x201 || (param_2 == 0x203)) || (param_2 == 0x100)))) {
    *(undefined1 *)(in_ECX + 1) = 1;
  }
  if (*(char *)(in_ECX + 0x15) != '\0') {
    return 0;
  }
  if (((g_101424D0 != (int *)0x0) && (g_101424D0[6] == in_ECX)) &&
     ((cVar1 = (**(code **)(*g_101424D0 + 0x3c))(), cVar1 != '\0' &&
      (cVar1 = (**(code **)(*g_101424D0 + 0x10))(param_2,param_3,param_4), cVar1 != '\0')))) {
    return 1;
  }
  if (param_2 < 0x102) {
    if (param_2 < 0x100) {
      if ((param_2 == 3) || (param_2 == 5)) {
        OnMouseMove(0xffffffff,0xffffffff);
        return 0;
      }
      if (param_2 != 0x1c) {
        return 0;
      }
      if (g_101424D0 == (int *)0x0) {
        return 0;
      }
      if (g_101424D0[6] != in_ECX) {
        return 0;
      }
      cVar1 = (**(code **)(*g_101424D0 + 0x3c))();
      if (cVar1 == '\0') {
        return 0;
      }
      if (param_3 == 0) {
        (**(code **)(*g_101424D0 + 0x24))();
        return 0;
      }
      (**(code **)(*g_101424D0 + 0x20))();
      return 0;
    }
  }
  else {
    if (0x20c < param_2) {
      return 0;
    }
    if (0x1ff < param_2) {
      if (*(char *)(in_ECX + 2) == '\0') {
        return 0;
      }
      iVar6 = (int)(short)param_4 - *(int *)(in_ECX + 0x116);
      iVar5 = (int)(short)((uint)param_4 >> 0x10) - *(int *)(in_ECX + 0x11a);
      if (*(char *)(in_ECX + 0x14) != '\0') {
        iVar5 = iVar5 - *(int *)(in_ECX + 0x126);
      }
      if ((((g_101424D0 != (int *)0x0) && (g_101424D0[6] == in_ECX)) &&
          (cVar1 = (**(code **)(*g_101424D0 + 0x3c))(), cVar1 != '\0')) &&
         (cVar1 = (**(code **)(*g_101424D0 + 0x18))(param_2,iVar6,iVar5,param_3,param_4),
         cVar1 != '\0')) {
        return 1;
      }
      piVar4 = (int *)GetControlAtPoint(iVar6,iVar5);
      if ((piVar4 == (int *)0x0) || (cVar1 = (**(code **)(*piVar4 + 0x3c))(), cVar1 == '\0')) {
        if (param_2 == 0x201) {
          if (g_101424D0 == (int *)0x0) {
            return 0;
          }
          if (g_101424D0[6] != in_ECX) {
            return 0;
          }
          (**(code **)(*g_101424D0 + 0x24))();
          g_101424D0 = (int *)0x0;
          return 0;
        }
      }
      else {
        cVar1 = (**(code **)(*piVar4 + 0x18))(param_2,iVar6,iVar5,param_3,param_4);
        if (cVar1 != '\0') {
          return 1;
        }
      }
      if (param_2 != 0x200) {
        return 0;
      }
      OnMouseMove(iVar6,iVar5);
      return 0;
    }
    if (param_2 < 0x104) {
      return 0;
    }
    if (0x105 < param_2) {
      return 0;
    }
  }
  if (((g_101424D0 != (int *)0x0) && (g_101424D0[6] == in_ECX)) &&
     ((cVar1 = (**(code **)(*g_101424D0 + 0x3c))(), cVar1 != '\0' &&
      (cVar1 = (**(code **)(*g_101424D0 + 0x14))(param_2,param_3,param_4), cVar1 != '\0')))) {
    return 1;
  }
  if (param_2 == 0x100) {
    if (((g_101424D0 == (int *)0x0) || ((g_101424D0[0xc] != 6 && (g_101424D0[0xc] != 7)))) &&
       (iVar5 = 0, 0 < *(int *)(in_ECX + 0x162))) {
      piVar4 = *(int **)(in_ECX + 0x15e);
      do {
        if (((int *)*piVar4)[0xd] == param_3) {
          (**(code **)(*(int *)*piVar4 + 0x30))();
          return 1;
        }
        iVar5 = iVar5 + 1;
        piVar4 = piVar4 + 1;
      } while (iVar5 < *(int *)(in_ECX + 0x162));
    }
    if (*(char *)(in_ECX + 1) != '\0') {
      switch(param_3) {
      case 9:
        if (g_101424D0 != (int *)0x0) {
          uVar2 = GetAsyncKeyState(0x10);
          uVar3 = OnCycleFocus((uVar2 & 0x8000) == 0);
          return uVar3;
        }
        FocusDefaultControl();
        return 1;
      case 0x25:
      case 0x26:
        if (g_101424D0 != (int *)0x0) {
          uVar3 = OnCycleFocus(0);
          return uVar3;
        }
        break;
      case 0x27:
      case 0x28:
        if (g_101424D0 != (int *)0x0) {
          uVar3 = OnCycleFocus(1);
          return uVar3;
        }
      }
    }
  }
  return 0;
}

/* ---- 10089b00 FUN_10089b00  size=29  callers=3  [library] ----
 */
void FUN_10089b00(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  
  piVar1 = (int *)CDXUTDialog::GetControl(param_1);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 0x38))(param_2);
  }
  return;
}

/* ---- 10089b20 CDXUTDialog::SetDefaultElement  size=148  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTDialog::SetDefaultElement(int param_1,int *param_2,int *param_3)

{
  int in_ECX;
  int iVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  
  iVar2 = (int)param_2;
  iVar1 = 0;
  if (0 < *(int *)(in_ECX + 0x16e)) {
    piVar3 = *(int **)(in_ECX + 0x16a);
    do {
      piVar4 = (int *)*piVar3;
      if ((*piVar4 == param_1) && ((int *)piVar4[1] == param_2)) {
        piVar3 = piVar4 + 2;
        for (iVar2 = 0x1b; iVar2 != 0; iVar2 = iVar2 + -1) {
          *piVar3 = *param_3;
          param_3 = param_3 + 1;
          piVar3 = piVar3 + 1;
        }
        return 0;
      }
      iVar1 = iVar1 + 1;
      piVar3 = piVar3 + 1;
    } while (iVar1 < *(int *)(in_ECX + 0x16e));
  }
  param_2 = crt::New(0x74);
  if (param_2 == (int *)0x0) {
    return 0x8007000e;
  }
  *param_2 = param_1;
  param_2[1] = iVar2;
  piVar3 = param_3;
  piVar4 = param_2 + 2;
  for (iVar2 = 0x1b; iVar2 != 0; iVar2 = iVar2 + -1) {
    *piVar4 = *piVar3;
    piVar3 = piVar3 + 1;
    piVar4 = piVar4 + 1;
  }
  ElementHolderArray::Add(&param_2);
  return 0;
}

/* ---- 10089bc0 CDXUTControl::SetElement  size=147  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int CDXUTControl::SetElement(uint param_1,undefined4 *param_2)

{
  void *_Memory;
  int iVar1;
  void *in_ECX;
  uint uVar2;
  undefined4 *puVar3;
  void *local_4;
  
  if (param_2 == (undefined4 *)0x0) {
    return -0x7ff8ffa9;
  }
  uVar2 = *(uint *)((int)in_ECX + 0x24);
  local_4 = in_ECX;
  while( true ) {
    if (param_1 < uVar2) {
      puVar3 = *(undefined4 **)(*(int *)((int)in_ECX + 0x20) + param_1 * 4);
      for (iVar1 = 0x1b; iVar1 != 0; iVar1 = iVar1 + -1) {
        *puVar3 = *param_2;
        param_2 = param_2 + 1;
        puVar3 = puVar3 + 1;
      }
      return 0;
    }
    _Memory = crt::New(0x6c);
    if (_Memory == (void *)0x0) break;
    local_4 = _Memory;
    iVar1 = ElementArray::Add(&local_4);
    if (iVar1 < 0) {
      crt::Delete(_Memory);
      return iVar1;
    }
    uVar2 = uVar2 + 1;
  }
  return -0x7ff8fff2;
}

/* ---- 10089c60 FUN_10089c60  size=768  callers=0  [library] ----
 */
undefined4
FUN_10089c60(undefined4 param_1,undefined4 param_2,LONG param_3,undefined4 param_4,
            undefined4 param_5)

{
  POINT pt;
  POINT pt_00;
  POINT pt_01;
  POINT pt_02;
  char cVar1;
  int iVar2;
  HWND hWnd;
  BOOL BVar3;
  int iVar4;
  int *in_ECX;
  LONG unaff_EBP;
  int unaff_EDI;
  bool bVar5;
  
  if (((char)in_ECX[0xf] == '\0') || ((char)in_ECX[1] == '\0')) {
    return 0;
  }
  cVar1 = (**(code **)(*(int *)((int)in_ECX + 0x15e) + 0x18))
                    (param_1,param_2,param_3,param_4,param_5);
  if (cVar1 != '\0') {
    return 1;
  }
  switch(unaff_EDI) {
  case 0x200:
    if (((char)in_ECX[0x85] != '\0') &&
       (pt_01.y = param_3, pt_01.x = unaff_EBP,
       BVar3 = PtInRect((RECT *)((int)in_ECX + 0x235),pt_01), BVar3 != 0)) {
      iVar2 = 0;
      if (*(int *)((int)in_ECX + 0x259) < 1) {
        return 1;
      }
      do {
        iVar4 = *(int *)(*(int *)((int)in_ECX + 0x255) + iVar2 * 4);
        if ((*(char *)(iVar4 + 0x114) != '\0') &&
           (pt_02.y = param_3, pt_02.x = unaff_EBP, BVar3 = PtInRect((RECT *)(iVar4 + 0x104),pt_02),
           BVar3 != 0)) {
          *(int *)((int)in_ECX + 0x156) = iVar2;
        }
        iVar2 = iVar2 + 1;
      } while (iVar2 < *(int *)((int)in_ECX + 0x259));
      return 1;
    }
    break;
  case 0x201:
  case 0x203:
    iVar2 = (**(code **)(*in_ECX + 0x34))(unaff_EBP,param_3);
    if (iVar2 != 0) {
      *(undefined1 *)((int)in_ECX + 0x151) = 1;
      hWnd = (HWND)DXUTGetHWND();
      SetCapture(hWnd);
      if ((*(char *)((int)in_ECX + 6) == '\0') &&
         (CDXUTDialog::RequestFocus(in_ECX), *(char *)((int)in_ECX + 6) == '\0')) {
        return 1;
      }
      bVar5 = (char)in_ECX[0x85] == '\0';
      *(bool *)(in_ECX + 0x85) = bVar5;
      if (bVar5) {
        return 1;
      }
LAB_10089d9f:
      if (*(char *)(in_ECX[6] + 1) != '\0') {
        return 1;
      }
      CDXUTDialog::ClearFocus();
      return 1;
    }
    if ((char)in_ECX[0x85] != '\0') {
      pt.y = param_3;
      pt.x = unaff_EBP;
      BVar3 = PtInRect((RECT *)((int)in_ECX + 0x235),pt);
      if (BVar3 != 0) {
        iVar2 = in_ECX[0x7b];
        if (*(int *)((int)in_ECX + 0x259) <= iVar2) {
          return 1;
        }
        while ((iVar4 = *(int *)(*(int *)((int)in_ECX + 0x255) + iVar2 * 4),
               *(char *)(iVar4 + 0x114) == '\0' ||
               (pt_00.y = param_3, pt_00.x = unaff_EBP,
               BVar3 = PtInRect((RECT *)(iVar4 + 0x104),pt_00), BVar3 == 0))) {
          iVar2 = iVar2 + 1;
          if (*(int *)((int)in_ECX + 0x259) <= iVar2) {
            return 1;
          }
        }
        *(int *)((int)in_ECX + 0x152) = iVar2;
        *(int *)((int)in_ECX + 0x156) = iVar2;
        CDXUTDialog::SendEvent(0x201,1,in_ECX);
        *(undefined1 *)(in_ECX + 0x85) = 0;
        goto LAB_10089d9f;
      }
      if ((char)in_ECX[0x85] != '\0') {
        *(undefined4 *)((int)in_ECX + 0x156) = *(undefined4 *)((int)in_ECX + 0x152);
        CDXUTDialog::SendEvent(0x201,1,in_ECX);
        *(undefined1 *)(in_ECX + 0x85) = 0;
      }
    }
    *(undefined1 *)((int)in_ECX + 0x151) = 0;
    if (*(char *)(in_ECX[6] + 1) == '\0') {
      CDXUTDialog::ClearFocus();
    }
    break;
  case 0x202:
    if ((*(char *)((int)in_ECX + 0x151) != '\0') &&
       (iVar2 = (**(code **)(*in_ECX + 0x34))(unaff_EBP,param_3), iVar2 != 0)) {
      *(undefined1 *)((int)in_ECX + 0x151) = 0;
      ReleaseCapture();
      return 1;
    }
    break;
  case 0x20a:
    iVar2 = (int)(short)((uint)param_4 >> 0x10) / 0x78;
    if ((char)in_ECX[0x85] != '\0') {
      SystemParametersInfoA(0x68,0,&stack0xfffffff0,0);
      CDXUTScrollBar::Scroll(-(unaff_EDI * iVar2));
      return 1;
    }
    iVar4 = *(int *)((int)in_ECX + 0x156);
    if (iVar2 < 1) {
      iVar4 = iVar4 + 1;
      if (*(int *)((int)in_ECX + 0x259) <= iVar4) {
        return 1;
      }
    }
    else {
      if (iVar4 < 1) {
        return 1;
      }
      iVar4 = iVar4 + -1;
    }
    *(int *)((int)in_ECX + 0x152) = iVar4;
    *(int *)((int)in_ECX + 0x156) = iVar4;
    CDXUTDialog::SendEvent(0x201,1,in_ECX);
    return 1;
  }
  return 0;
}

/* ---- 10089f90 FUN_10089f90  size=196  callers=12  [library] ----
 */
undefined4 FUN_10089f90(char *param_1,undefined4 param_2)

{
  int iVar1;
  char *pcVar2;
  int in_ECX;
  int iVar3;
  
  iVar1 = (int)param_1;
  if (param_1 == (char *)0x0) {
    return 0x80070057;
  }
  param_1 = crt::New(0x115);
  if (param_1 == (char *)0x0) {
    return 0x8007000e;
  }
  pcVar2 = param_1;
  for (iVar3 = 0x45; iVar3 != 0; iVar3 = iVar3 + -1) {
    pcVar2[0] = '\0';
    pcVar2[1] = '\0';
    pcVar2[2] = '\0';
    pcVar2[3] = '\0';
    pcVar2 = pcVar2 + 4;
  }
  *pcVar2 = '\0';
  iVar3 = 0x100;
  pcVar2 = param_1;
  do {
    if (pcVar2[iVar1 - (int)param_1] == '\0') {
      if (iVar3 != 0) goto LAB_10089ff5;
      break;
    }
    *pcVar2 = pcVar2[iVar1 - (int)param_1];
    pcVar2 = pcVar2 + 1;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  pcVar2 = pcVar2 + -1;
LAB_10089ff5:
  *pcVar2 = '\0';
  *(undefined4 *)(param_1 + 0x100) = param_2;
  FUN_100894e0(&param_1);
  CDXUTScrollBar::SetTrackRange(0,*(undefined4 *)(in_ECX + 0x259));
  if (*(int *)(in_ECX + 0x259) == 1) {
    *(undefined4 *)(in_ECX + 0x152) = 0;
    *(undefined4 *)(in_ECX + 0x156) = 0;
    CDXUTDialog::SendEvent(0x201,0,in_ECX);
  }
  return 0;
}

/* ---- 1008a0c0 FUN_1008a0c0  size=28  callers=12  [library] ----
 */
bool FUN_1008a0c0(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = FUN_10087ac0(param_1,param_2);
  return iVar1 != -1;
}

/* ---- 1008a0e0 CDXUTListBox::AddItem  size=254  callers=4  [reversed] ----
 */
/* samp-re: reversed */

int CDXUTListBox::AddItem(int param_1,undefined4 param_2,undefined4 param_3)

{
  char *_Memory;
  char *pcVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  char *local_8;
  int local_4;
  
  _Memory = crt::New(0x29e);
  if (_Memory == (char *)0x0) {
    return -0x7ff8fff2;
  }
  iVar3 = 0x100;
  pcVar1 = _Memory;
  do {
    if (pcVar1[param_1 - (int)_Memory] == '\0') {
      if (iVar3 != 0) goto LAB_1008a134;
      break;
    }
    *pcVar1 = pcVar1[param_1 - (int)_Memory];
    pcVar1 = pcVar1 + 1;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  pcVar1 = pcVar1 + -1;
LAB_1008a134:
  *pcVar1 = '\0';
  *(undefined4 *)(_Memory + 0x284) = param_2;
  local_8 = _Memory;
  SetRect((LPRECT)(_Memory + 0x288),0,0,0,0);
  _Memory[0x298] = '\0';
  *(undefined4 *)(_Memory + 0x299) = param_3;
  _Memory[0x29d] = '\0';
  iVar3 = 3;
  pcVar1 = _Memory + 0x101;
  do {
    iVar3 = iVar3 + -1;
    pcVar4 = pcVar1;
    for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
      pcVar4[0] = '\0';
      pcVar4[1] = '\0';
      pcVar4[2] = '\0';
      pcVar4[3] = '\0';
      pcVar4 = pcVar4 + 4;
    }
    pcVar1 = pcVar1 + 0x81;
  } while (iVar3 != 0);
  iVar3 = ListItemArray::Add(&local_8);
  if (-1 < iVar3) {
    CDXUTScrollBar::SetTrackRange(0,*(undefined4 *)(local_4 + 0x150));
    return iVar3;
  }
  crt::Delete(_Memory);
  return iVar3;
}

/* ---- 1008a2b0 CDXUTListBox::GetItem  size=33  callers=4  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTListBox::GetItem(int param_1)

{
  int in_ECX;
  
  if ((-1 < param_1) && (param_1 < *(int *)(in_ECX + 0x150))) {
    return *(undefined4 *)(*(int *)(in_ECX + 0x14c) + param_1 * 4);
  }
  return 0;
}

/* ---- 1008a2e0 CDXUTListBox::SelectItem  size=134  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTListBox::SelectItem(int param_1)

{
  int iVar1;
  int iVar2;
  int in_ECX;
  
  iVar1 = *(int *)(in_ECX + 0x150);
  if (iVar1 != 0) {
    iVar2 = *(int *)(in_ECX + 0x143);
    *(int *)(in_ECX + 0x143) = param_1;
    if (param_1 < 0) {
      *(undefined4 *)(in_ECX + 0x143) = 0;
    }
    if (iVar1 <= *(int *)(in_ECX + 0x143)) {
      *(int *)(in_ECX + 0x143) = iVar1 + -1;
    }
    if (iVar2 != *(int *)(in_ECX + 0x143)) {
      if ((*(byte *)(in_ECX + 0x13f) & 1) != 0) {
        *(undefined1 *)(*(int *)(*(int *)(in_ECX + 0x14c) + *(int *)(in_ECX + 0x143) * 4) + 0x298) =
             1;
      }
      *(undefined4 *)(in_ECX + 0x147) = *(undefined4 *)(in_ECX + 0x143);
      CDXUTScrollBar::ShowItem(*(undefined4 *)(in_ECX + 0x143));
    }
    CDXUTDialog::SendEvent(0x702,1,in_ECX);
  }
  return;
}

/* ---- 1008a370 CDXUTListBox::HandleKeyboard  size=143  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTListBox::HandleKeyboard(int param_1,int param_2,undefined4 param_3)

{
  char cVar1;
  undefined4 uVar2;
  int in_ECX;
  
  if ((*(char *)(in_ECX + 0x3c) != '\0') && (*(char *)(in_ECX + 4) != '\0')) {
    cVar1 = (**(code **)(*(int *)(in_ECX + 0x5d) + 0x14))(param_1,param_2,param_3);
    if (cVar1 != '\0') {
      return 1;
    }
    if (param_1 == 0x100) {
      switch(param_2) {
      case 0x21:
      case 0x22:
      case 0x23:
      case 0x24:
      case 0x26:
      case 0x28:
        if (*(int *)(in_ECX + 0x150) == 0) {
          return 1;
        }
                    /* WARNING: Could not recover jumptable at 0x1008a3ea. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        uVar2 = (*(code *)(&PTR_DAT_1008a530)[param_2 + -0x21])();
        return uVar2;
      }
    }
    return 0;
  }
  return 0;
}

/* ---- 1008a550 CDXUTListBox::HandleMouse  size=1116  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4
CDXUTListBox::HandleMouse
          (int param_1,undefined4 param_2,int param_3,uint param_4,undefined4 param_5)

{
  undefined1 uVar1;
  POINT pt;
  char cVar2;
  BOOL BVar3;
  HWND hWnd;
  int iVar4;
  int in_ECX;
  int iVar5;
  int iVar6;
  int iVar7;
  LONG unaff_EBP;
  int unaff_EDI;
  
  if ((*(char *)(in_ECX + 0x3c) == '\0') || (*(char *)(in_ECX + 4) == '\0')) {
    return 0;
  }
  if ((param_1 == 0x201) && (*(char *)(in_ECX + 6) == '\0')) {
    CDXUTDialog::RequestFocus();
  }
  cVar2 = (**(code **)(*(int *)(in_ECX + 0x5d) + 0x18))(param_1,param_2,param_3,param_4,param_5);
  if (cVar2 != '\0') {
    return 1;
  }
  switch(unaff_EDI) {
  case 0x200:
    if (*(char *)(in_ECX + 0x14b) == '\0') {
      return 0;
    }
    if (*(int *)(in_ECX + 0x13b) == 0) {
      iVar6 = -1;
    }
    else {
      iVar6 = (param_3 - *(int *)(in_ECX + 0x113)) / *(int *)(in_ECX + 0x13b) +
              *(int *)(in_ECX + 0xeb);
    }
    iVar5 = *(int *)(in_ECX + 0xeb);
    if (iVar6 < iVar5) {
LAB_1008a92c:
      CDXUTScrollBar::Scroll(0xffffffff);
      iVar6 = *(int *)(in_ECX + 0xeb);
    }
    else if ((*(int *)(in_ECX + 0x150) <= iVar6) || (*(int *)(in_ECX + 0xef) + iVar5 <= iVar6)) {
      if (iVar5 <= iVar6) {
        if (iVar6 < *(int *)(in_ECX + 0xef) + iVar5) {
          return 0;
        }
        CDXUTScrollBar::Scroll(1);
        iVar6 = *(int *)(in_ECX + 0xef) + *(int *)(in_ECX + 0xeb);
        if (*(int *)(in_ECX + 0x150) < iVar6) {
          iVar6 = *(int *)(in_ECX + 0x150);
        }
        *(int *)(in_ECX + 0x143) = iVar6 + -1;
        break;
      }
      goto LAB_1008a92c;
    }
    *(int *)(in_ECX + 0x143) = iVar6;
    break;
  case 0x201:
  case 0x203:
    if (*(int *)(in_ECX + 0x150) < 1) {
      return 0;
    }
    pt.y = param_3;
    pt.x = unaff_EBP;
    BVar3 = PtInRect((RECT *)(in_ECX + 0x11f),pt);
    if (BVar3 == 0) {
      return 0;
    }
    if (*(int *)(in_ECX + 0x13b) == 0) {
      iVar6 = -1;
    }
    else {
      iVar6 = (param_3 - *(int *)(in_ECX + 0x113)) / *(int *)(in_ECX + 0x13b) +
              *(int *)(in_ECX + 0xeb);
    }
    if (iVar6 < *(int *)(in_ECX + 0xeb)) {
      return 1;
    }
    if (*(int *)(in_ECX + 0x150) <= iVar6) {
      return 1;
    }
    if (*(int *)(in_ECX + 0xef) + *(int *)(in_ECX + 0xeb) <= iVar6) {
      return 1;
    }
    hWnd = (HWND)DXUTGetHWND();
    SetCapture(hWnd);
    if (unaff_EDI == 0x203) {
      CDXUTDialog::SendEvent(0x701,1,in_ECX);
      return 1;
    }
    *(int *)(in_ECX + 0x143) = iVar6;
    if ((param_4 & 4) == 0) {
      *(int *)(in_ECX + 0x147) = iVar6;
    }
    if ((*(byte *)(in_ECX + 0x13f) & 1) != 0) {
      iVar5 = *(int *)(*(int *)(in_ECX + 0x14c) + iVar6 * 4);
      param_4 = param_4 & 0xc;
      if (param_4 == 8) {
        *(bool *)(iVar5 + 0x298) = *(char *)(iVar5 + 0x298) == '\0';
        CDXUTDialog::SendEvent(0x702,1,in_ECX);
        return 1;
      }
      if (param_4 == 4) {
        iVar5 = *(int *)(in_ECX + 0x147);
        iVar4 = iVar5;
        if ((iVar6 <= iVar5) && (iVar4 = iVar6, iVar6 < iVar5)) {
          iVar6 = iVar5;
        }
        iVar5 = 0;
        if (0 < iVar4) {
          do {
            iVar7 = iVar5 * 4;
            iVar5 = iVar5 + 1;
            *(undefined1 *)(*(int *)(*(int *)(in_ECX + 0x14c) + iVar7) + 0x298) = 0;
          } while (iVar5 < iVar4);
        }
        iVar5 = iVar6 + 1;
        if (iVar5 < *(int *)(in_ECX + 0x150)) {
          do {
            *(undefined1 *)(*(int *)(*(int *)(in_ECX + 0x14c) + iVar5 * 4) + 0x298) = 0;
            iVar5 = iVar5 + 1;
          } while (iVar5 < *(int *)(in_ECX + 0x150));
        }
        if (iVar4 <= iVar6) {
          do {
            iVar5 = iVar4 * 4;
            iVar4 = iVar4 + 1;
            *(undefined1 *)(*(int *)(*(int *)(in_ECX + 0x14c) + iVar5) + 0x298) = 1;
          } while (iVar4 <= iVar6);
          CDXUTDialog::SendEvent(0x702,1,in_ECX);
          return 1;
        }
      }
      else {
        if (param_4 == 0xc) {
          iVar4 = *(int *)(in_ECX + 0x147);
          iVar7 = iVar4;
          if ((iVar6 <= iVar4) && (iVar7 = iVar6, iVar6 < iVar4)) {
            iVar6 = iVar4;
          }
          uVar1 = *(undefined1 *)(*(int *)(*(int *)(in_ECX + 0x14c) + iVar4 * 4) + 0x298);
          while (iVar7 = iVar7 + 1, iVar7 < iVar6) {
            *(undefined1 *)(*(int *)(*(int *)(in_ECX + 0x14c) + iVar7 * 4) + 0x298) = uVar1;
          }
          *(undefined1 *)(iVar5 + 0x298) = 1;
          *(undefined4 *)(in_ECX + 0x143) = *(undefined4 *)(in_ECX + 0x147);
          CDXUTDialog::SendEvent(0x702,1,in_ECX);
          return 1;
        }
        iVar6 = 0;
        if (0 < *(int *)(in_ECX + 0x150)) {
          do {
            *(undefined1 *)(*(int *)(*(int *)(in_ECX + 0x14c) + iVar6 * 4) + 0x298) = 0;
            iVar6 = iVar6 + 1;
          } while (iVar6 < *(int *)(in_ECX + 0x150));
        }
        *(undefined1 *)(iVar5 + 0x298) = 1;
      }
    }
    CDXUTDialog::SendEvent(0x702,1,in_ECX);
    return 1;
  case 0x202:
    ReleaseCapture();
    iVar6 = *(int *)(in_ECX + 0x143);
    *(undefined1 *)(in_ECX + 0x14b) = 0;
    if (*(int *)(in_ECX + 0x150) <= iVar6) {
      return 0;
    }
    if (iVar6 == -1) {
      return 0;
    }
    iVar5 = *(int *)(in_ECX + 0x147);
    iVar4 = iVar5;
    if ((iVar5 <= iVar6) && (iVar4 = iVar6, iVar5 < iVar6)) {
      iVar6 = iVar5;
    }
    while (iVar6 = iVar6 + 1, iVar6 < iVar4) {
      *(undefined1 *)(*(int *)(*(int *)(in_ECX + 0x14c) + iVar6 * 4) + 0x298) =
           *(undefined1 *)
            (*(int *)(*(int *)(in_ECX + 0x14c) + *(int *)(in_ECX + 0x147) * 4) + 0x298);
    }
    *(undefined1 *)(*(int *)(*(int *)(in_ECX + 0x14c) + *(int *)(in_ECX + 0x143) * 4) + 0x298) =
         *(undefined1 *)(*(int *)(*(int *)(in_ECX + 0x14c) + *(int *)(in_ECX + 0x147) * 4) + 0x298);
    if (*(int *)(in_ECX + 0x147) == *(int *)(in_ECX + 0x143)) {
      return 0;
    }
    break;
  default:
    goto switchD_1008a5cb_caseD_204;
  case 0x20a:
    SystemParametersInfoA(0x68,0,&stack0xfffffff0,0);
    iVar6 = (int)(short)(param_4 >> 0x10);
    iVar6 = (int)((ulonglong)((longlong)iVar6 * 0x77777777) >> 0x20) - iVar6;
    CDXUTScrollBar::Scroll(((iVar6 >> 6) - (iVar6 >> 0x1f)) * unaff_EDI);
    return 1;
  }
  CDXUTDialog::SendEvent(0x702,1,in_ECX);
switchD_1008a5cb_caseD_204:
  return 0;
}

/* ---- 1008a9f0 FUN_1008a9f0  size=230  callers=0  [library] ----
 * strings: '%.4f '
 */
void FUN_1008a9f0(int param_1,int param_2)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined1 local_248 [63];
  char acStack_209 [2];
  undefined4 local_207;
  undefined1 auStack_8 [4];
  
  acStack_209[1] = 0;
  puVar5 = &local_207;
  for (iVar3 = 0x7f; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar5 = 0;
    puVar5 = puVar5 + 1;
  }
  *(undefined2 *)puVar5 = 0;
  *(undefined1 *)((int)puVar5 + 2) = 0;
  if (param_1 != 0) {
    iVar3 = 0;
    if (0 < param_2) {
      do {
        StringCchPrintfA(local_248,0x40,"%.4f ",(double)*(float *)(param_1 + iVar3 * 4));
        iVar4 = 0x200;
        pcVar2 = acStack_209;
        do {
          pcVar2 = pcVar2 + 1;
          if (*pcVar2 == '\0') {
            if (iVar4 != 0) {
              StringCopyWorkerA(auStack_8 + -iVar4,0x200 - (-iVar4 + 0x200),local_248);
            }
            break;
          }
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
        iVar3 = iVar3 + 1;
      } while (iVar3 < param_2);
      if (0 < param_2) {
        pcVar2 = acStack_209 + 1;
        do {
          cVar1 = *pcVar2;
          pcVar2 = pcVar2 + 1;
        } while (cVar1 != '\0');
        if (pcVar2 != (char *)&local_207) {
          pcVar2 = acStack_209;
          do {
            pcVar2 = pcVar2 + 1;
          } while (*pcVar2 != '\0');
          pcVar2[-1] = '\0';
        }
      }
    }
    CDXUTEditBox::SetText(acStack_209 + 1,0);
  }
  return;
}

/* ---- 1008aae0 CDXUTIMEEditBox::GetReadingWindowOrientation  size=349  callers=2  [reversed] ----
 * strings: 'software\\microsoft\\windows\\currentversion\\'; 'MSTCIPH'; 'TINTLGNT'; 'TINTLGNT'; 'Keyboard Mapping'
 */
/* samp-re: reversed */

void CDXUTIMEEditBox::GetReadingWindowOrientation(uint param_1)

{
  char *pcVar1;
  char *pcVar2;
  LSTATUS LVar3;
  int iVar4;
  int iVar5;
  HKEY local_114;
  byte local_110 [4];
  DWORD local_10c;
  DWORD local_108;
  char local_104 [260];
  
  if (((g_101424C0 == -0x1ff1f7fc) || (g_101424C0 == -0x1ff6fbfc)) || (param_1 == 0)) {
    g_1014227A = 1;
    return;
  }
  g_1014227A = 0;
  if ((param_1 & 0xffff) == 0x404) {
    param_1 = param_1 & 0xffff0000;
    pcVar1 = local_104;
    iVar5 = 0x104;
    iVar4 = (int)"software\\microsoft\\windows\\currentversion\\" - (int)pcVar1;
    do {
      if (pcVar1[iVar4] == '\0') {
        if (iVar5 != 0) goto LAB_1008ab62;
        break;
      }
      *pcVar1 = pcVar1[iVar4];
      pcVar1 = pcVar1 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
    pcVar1 = pcVar1 + -1;
LAB_1008ab62:
    *pcVar1 = '\0';
    pcVar1 = "MSTCIPH";
    if (param_1 < 0x5010000) {
      pcVar1 = "TINTLGNT";
    }
    iVar4 = 0x104;
    pcVar2 = local_104;
    do {
      if (*pcVar2 == '\0') {
        if (iVar4 != 0) {
          StringCopyWorkerA(&stack0x00000000 + -iVar4,0x104 - (-iVar4 + 0x104),pcVar1);
        }
        break;
      }
      pcVar2 = pcVar2 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
    LVar3 = RegOpenKeyExA((HKEY)0x80000001,local_104,0,0x20019,&local_114);
    if (LVar3 == 0) {
      local_10c = 4;
      LVar3 = RegQueryValueExA(local_114,"Keyboard Mapping",(LPDWORD)0x0,&local_108,local_110,
                               &local_10c);
      if ((LVar3 == 0) &&
         (((param_1 < 0x5000001 && ((local_110[0] == 0x22 || (local_110[0] == 0x23)))) ||
          (((param_1 == 0x5010000 || (param_1 == 0x5020000)) &&
           ((0x21 < local_110[0] && (local_110[0] < 0x25)))))))) {
        g_1014227A = 1;
      }
      RegCloseKey(local_114);
    }
  }
  return;
}

/* ---- 1008ac40 CDXUTIMEEditBox::GetPrivateReadingString  size=1321  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CDXUTIMEEditBox::GetPrivateReadingString(void)

{
  BYTE *lpMultiByteStr;
  uint uVar1;
  DWORD *pDVar2;
  int iVar3;
  HANDLE pvVar4;
  undefined1 *puVar5;
  ulong CodePage;
  BOOL BVar6;
  short *psVar7;
  undefined2 *puVar8;
  uint unaff_EBX;
  undefined1 *puVar9;
  undefined1 *puVar10;
  int unaff_ESI;
  undefined4 *puVar11;
  LPWSTR unaff_EDI;
  bool bVar12;
  bool bVar13;
  DWORD DVar14;
  LPWSTR lpWideCharStr;
  SIZE_T dwBytes;
  undefined1 *puStack_168;
  DWORD *pDStack_164;
  undefined1 *puStack_15c;
  DWORD *pDVar15;
  int iStack_148;
  uint local_144;
  WCHAR aWStack_140 [2];
  undefined1 auStack_13c [4];
  undefined4 uStack_138;
  DWORD *pDStack_134;
  _OSVERSIONINFOW _Stack_130;
  
  puVar10 = (undefined1 *)0x0;
  uVar1 = GetImeId();
  if (uVar1 == 0) {
    g_10141556 = 0;
    return;
  }
  local_144 = uVar1;
  pDVar2 = (DWORD *)(*(code *)PTR_Dummy_ImmGetContext_10102c34)();
  if (pDVar2 == (DWORD *)0x0) {
    g_10141556 = 0;
    return;
  }
  bVar13 = false;
  pDVar15 = (DWORD *)0x0;
  uStack_138 = 0;
  _Stack_130.dwOSVersionInfoSize = 0;
  pDStack_134 = pDVar2;
  if (PTR_Dummy_GetReadingString_10102c68 != (undefined *)0x0) {
    pDStack_164 = &_Stack_130.dwMajorVersion;
    puStack_168 = auStack_13c;
    iVar3 = (*(code *)PTR_Dummy_GetReadingString_10102c68)(pDVar2,0,0,&stack0xfffffeb0);
    puVar10 = (undefined1 *)0x0;
    if (iVar3 != 0) {
      dwBytes = iVar3 * 2;
      DVar14 = 0;
      pvVar4 = GetProcessHeap();
      pDVar15 = HeapAlloc(pvVar4,DVar14,dwBytes);
      pDStack_164 = pDVar15;
      if (pDVar15 == (DWORD *)0x0) {
        (*(code *)PTR_Dummy_ImmReleaseContext_10102c38)(_DAT_00c97c1c,pDVar2);
        return;
      }
      puVar10 = (undefined1 *)
                (*(code *)PTR_Dummy_GetReadingString_10102c68)
                          (pDVar2,iVar3,pDVar15,&puStack_168,&stack0xfffffeac,&local_144);
    }
    g_1014227A = unaff_ESI == 0;
    bVar13 = true;
    goto LAB_1008adcf;
  }
  puStack_168 = (undefined1 *)0x1008ad44;
  pDStack_164 = pDVar2;
  iStack_148 = (*(code *)g_10102C18)();
  if (0x4040404 < uVar1) {
    if (uVar1 < 0x5020405) {
      if (uVar1 != 0x5020404) {
        if (uVar1 == 0x5000404) {
          iVar3 = (*(code *)PTR_Dummy_ImmLockIMCC_10102c20)(*(undefined4 *)(iStack_148 + 0x124));
          if ((*(int *)(iVar3 + 0xc) != 0) &&
             (iVar3 = *(int *)(*(int *)(iVar3 + 0xc) + 0x20), iVar3 != 0)) {
            puVar10 = *(undefined1 **)(iVar3 + 0x50);
            puStack_168 = *(undefined1 **)(iVar3 + 0x54);
            pDStack_164 = (DWORD *)(iVar3 + 0x40);
            bVar13 = false;
          }
          goto LAB_1008adcf;
        }
        if (uVar1 != 0x5010404) goto LAB_1008adcf;
      }
    }
    else if (uVar1 != 0x5030804) goto LAB_1008adcf;
    iVar3 = (*(code *)PTR_Dummy_ImmLockIMCC_10102c20)(*(undefined4 *)(iStack_148 + 0x124));
    if ((*(int *)(iVar3 + 4) != 0) && (iVar3 = *(int *)(*(int *)(iVar3 + 4) + 0x18), iVar3 != 0)) {
      puVar10 = *(undefined1 **)(iVar3 + 0x60);
      puStack_168 = *(undefined1 **)(iVar3 + 100);
      pDStack_164 = (DWORD *)(iVar3 + 0x40);
      bVar13 = true;
    }
    goto LAB_1008adcf;
  }
  if (uVar1 != 0x4040404) {
    if (uVar1 < 0x4020805) {
      if (uVar1 == 0x4020804) {
        _Stack_130.dwOSVersionInfoSize = 0x114;
        GetVersionExW(&_Stack_130);
        bVar12 = _Stack_130.dwPlatformId == 2;
        iVar3 = (*(code *)PTR_Dummy_ImmLockIMCC_10102c20)(*(undefined4 *)(iStack_148 + 0x124));
        iVar3 = *(int *)(iVar3 + 0x20);
        uVar1 = unaff_EBX;
        if (iVar3 != 0) {
          puVar10 = *(undefined1 **)((bVar12 + 5) * 0x10 + iVar3);
          puStack_168 = *(undefined1 **)((bVar12 + 1) * 0x10 + 0x44 + iVar3);
          pDStack_164 = (DWORD *)(iVar3 + 0x40);
          bVar13 = _Stack_130.dwPlatformId == 2;
        }
        goto LAB_1008adcf;
      }
      if (uVar1 == 0x4010804) {
        uVar1 = GetImeId(1);
        iVar3 = (*(code *)PTR_Dummy_ImmLockIMCC_10102c20)(*(undefined4 *)(iStack_148 + 0x124));
        iVar3 = *(int *)(iVar3 + (8 - (uint)(uVar1 < 2)) * 4);
        uVar1 = unaff_EBX;
        if (iVar3 != 0) {
          puVar10 = *(undefined1 **)(iVar3 + 0x9c);
          puStack_168 = *(undefined1 **)(iVar3 + 0xa0);
          if (puVar10 <= *(undefined1 **)(iVar3 + 0xa0)) {
            puStack_168 = puVar10;
          }
          pDStack_164 = (DWORD *)(iVar3 + 0x38);
          bVar13 = true;
        }
        goto LAB_1008adcf;
      }
      if (uVar1 != 0x4020404) goto LAB_1008adcf;
    }
    else if (uVar1 != 0x4030404) goto LAB_1008adcf;
  }
  iVar3 = (*(code *)PTR_Dummy_ImmLockIMCC_10102c20)(*(undefined4 *)(iStack_148 + 0x124));
  iVar3 = *(int *)(iVar3 + 0x18);
  if (iVar3 != 0) {
    puVar10 = *(undefined1 **)(iVar3 + 0x9c);
    puStack_168 = *(undefined1 **)(iVar3 + 0xa0);
    pDStack_164 = (DWORD *)(iVar3 + 0x38);
    bVar13 = true;
  }
LAB_1008adcf:
  puVar5 = (undefined1 *)0x0;
  g_10142500._0_2_ = 0;
  DAT_10142700 = 0;
  DAT_10142900 = 0;
  DAT_10142b00 = 0;
  DAT_1014391f = (undefined1 *)0xffffffff;
  DAT_1014391b = puVar10;
  if (bVar13) {
    if (puVar10 != (undefined1 *)0x0) {
      puVar8 = (undefined2 *)((int)&g_10142500 + 2);
      do {
        if ((puStack_168 <= puVar5) && (DAT_1014391f == (undefined1 *)0xffffffff)) {
          DAT_1014391f = puVar5;
        }
        puVar8[-1] = *(undefined2 *)((int)pDStack_164 + (int)puVar5 * 2);
        *puVar8 = 0;
        puVar5 = puVar5 + 1;
        puVar8 = puVar8 + 0x100;
      } while (puVar5 < puVar10);
    }
    *(undefined2 *)(&g_10142500 + (int)puVar5 * 0x80) = 0;
  }
  else {
    puVar9 = (undefined1 *)0x0;
    puStack_15c = (undefined1 *)0x0;
    if (puVar10 != (undefined1 *)0x0) {
      unaff_EDI = (LPWSTR)&g_10142500;
      do {
        CodePage = 0;
        if ((puStack_168 <= puVar9) && (DAT_1014391f == (undefined1 *)0xffffffff)) {
          DAT_1014391f = puStack_15c;
        }
        iVar3 = GetLocaleInfoW((uint)(ushort)g_101424C0,0x1004,aWStack_140,8);
        if (iVar3 != 0) {
          CodePage = _wcstoul(aWStack_140,(wchar_t **)0x0,0);
        }
        lpMultiByteStr = puVar9 + (int)pDStack_164;
        iVar3 = 1;
        lpWideCharStr = unaff_EDI;
        BVar6 = IsDBCSLeadByteEx(CodePage,*lpMultiByteStr);
        MultiByteToWideChar(CodePage,0,(LPCSTR)lpMultiByteStr,(BVar6 != 0) + 1,lpWideCharStr,iVar3);
        BVar6 = IsDBCSLeadByteEx(CodePage,*lpMultiByteStr);
        if (BVar6 != 0) {
          puVar9 = puVar9 + 1;
        }
        puVar9 = puVar9 + 1;
        puVar5 = puStack_15c + 1;
        unaff_EDI = unaff_EDI + 0x100;
        uVar1 = unaff_EBX;
        puStack_15c = puVar5;
      } while (puVar9 < puVar10);
    }
    *(undefined2 *)(&g_10142500 + (int)puVar5 * 0x80) = 0;
    DAT_1014391b = puVar5;
  }
  puVar10 = (undefined1 *)0x0;
  if (PTR_Dummy_GetReadingString_10102c68 == (undefined *)0x0) {
    (*(code *)PTR_Dummy_ImmUnlockIMCC_10102c24)(*(undefined4 *)(iStack_148 + 0x124));
    (*(code *)PTR_Dummy_ImmUnlockIMC_10102c1c)(pDVar15);
    GetReadingWindowOrientation(uVar1);
  }
  (*(code *)PTR_Dummy_ImmReleaseContext_10102c38)(_DAT_00c97c1c,0);
  if (unaff_EDI != (LPWSTR)0x0) {
    DVar14 = 0;
    pvVar4 = GetProcessHeap();
    HeapFree(pvVar4,DVar14,unaff_EDI);
  }
  g_10141556 = DAT_1014391b != (undefined1 *)0x0;
  if (g_1014227A != '\0') {
    _DAT_10143927 = -1;
    g_10142280 = 0;
    if (DAT_1014391b != (undefined1 *)0x0) {
      puVar11 = &g_10142500;
      do {
        if (DAT_1014391f == puVar10) {
          _DAT_10143927 = lstrlenW(&g_10142280);
        }
        iVar3 = 0x20;
        psVar7 = &g_10142280;
        do {
          if (*psVar7 == 0) {
            if (iVar3 != 0) {
              StringCopyWorkerW(&g_10142280 + (0x20 - iVar3),0x20 - (0x20 - iVar3),puVar11);
            }
            break;
          }
          psVar7 = psVar7 + 1;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
        puVar10 = puVar10 + 1;
        puVar11 = puVar11 + 0x80;
      } while (puVar10 < DAT_1014391b);
    }
  }
  DAT_10143923 = 10;
  return;
}

/* ---- 1008b170 CDXUTIMEEditBox::MsgProc  size=2442  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined1 CDXUTIMEEditBox::MsgProc(uint param_1,int param_2,uint param_3)

{
  short sVar1;
  LPCWSTR pWVar2;
  undefined1 uVar3;
  SHORT SVar4;
  uint uVar5;
  HWND hWnd;
  SIZE_T SVar6;
  HANDLE pvVar7;
  LPVOID lpMem;
  short *psVar8;
  WCHAR *pWVar9;
  int iVar10;
  undefined4 uVar11;
  int iVar12;
  int iVar13;
  undefined2 *puVar14;
  short *psVar15;
  int in_ECX;
  short *psVar16;
  int *piVar17;
  undefined4 unaff_EBP;
  undefined2 *puVar18;
  undefined4 *puVar19;
  bool bVar20;
  UINT Msg;
  WPARAM wParam;
  DWORD DVar21;
  SIZE_T dwBytes;
  uint uStack_24c;
  WCHAR aWStack_240 [31];
  undefined2 uStack_202;
  WCHAR WStack_200;
  undefined4 auStack_1fe [127];
  
  if ((*(char *)(in_ECX + 0x3c) == '\0') || (*(char *)(in_ECX + 4) == '\0')) {
    return 0;
  }
  if (g_10141570 == '\0') {
    uVar3 = CDXUTEditBox::MsgProc(param_1,param_2,param_3);
    return uVar3;
  }
  if (0x105 < param_1) {
    if (param_1 == 0x10e) {
      TruncateCompString(1,0);
      ResetCompositionString();
      g_10141554 = 0;
      g_10141556 = 0;
      _g_10141558 = GetTickCount();
      return 0;
    }
    if (param_1 == 0x10f) {
      iVar10 = (*(code *)PTR_Dummy_ImmGetContext_10102c34)(_DAT_00c97c1c);
      if (iVar10 == 0) {
        return 1;
      }
      if (((char)param_3 < '\0') &&
         (g_10141550 = (*(code *)PTR_Dummy_ImmGetCompositionStringW_10102c2c)(iVar10,0x80,0,0),
         g_10141550 < 0)) {
        g_10141550 = 0;
      }
      if (((param_3 & 0x800) != 0) &&
         (uVar5 = (*(code *)PTR_Dummy_ImmGetCompositionStringW_10102c2c)
                            (iVar10,0x800,&WStack_200,0x200), 0 < (int)uVar5)) {
        *(undefined2 *)((int)auStack_1fe + ((uVar5 & 0xfffffffe) - 2)) = 0;
        uVar11 = FUN_100cb36e(&WStack_200);
        TruncateCompString(0,uVar11);
        CUniBuffer::SetText(&WStack_200);
        SendCompString();
        ResetCompositionString();
      }
      uVar3 = (undefined1)((uint)unaff_EBP >> 0x18);
      if ((param_3 & 8) != 0) {
        uVar5 = (*(code *)PTR_Dummy_ImmGetCompositionStringW_10102c2c)(iVar10,8,&WStack_200,0x200);
        uVar3 = (undefined1)((uint)unaff_EBP >> 0x18);
        if (0 < (int)uVar5) {
          *(undefined2 *)((int)auStack_1fe + ((uVar5 & 0xfffffffe) - 2)) = 0;
          uVar11 = FUN_100cb36e(&WStack_200);
          TruncateCompString(0,uVar11);
          CUniBuffer::SetText(&WStack_200);
          if (((short)g_101424C0 == 0x404) && (iVar12 = GetImeId(0), iVar12 == 0)) {
            iVar12 = lstrlenW(g_101424EC);
            if (iVar12 == 0) {
              DAT_1014391b = 0;
              g_10141556 = '\0';
            }
            else {
              DAT_1014391b = 4;
              DAT_1014391f = 0xffffffff;
              iVar12 = 3;
              puVar18 = &DAT_10142b00;
              do {
                iVar13 = lstrlenW(g_101424EC);
                if (iVar13 + -1 < iVar12) {
                  *puVar18 = 0;
                }
                else {
                  puVar14 = (undefined2 *)CUniBuffer::At(iVar12);
                  *puVar18 = *puVar14;
                  puVar18[1] = 0;
                }
                puVar18 = puVar18 + -0x100;
                iVar12 = iVar12 + -1;
              } while (0x101424ff < (int)puVar18);
              DAT_10143923 = 10;
              pWVar2 = g_101424EC;
              pWVar2[0] = L'\0';
              pWVar2[1] = L'\0';
              pWVar2[2] = L'\0';
              pWVar2[3] = L'\0';
              g_10141556 = '\x01';
              GetReadingWindowOrientation(0);
              if (g_1014227A != '\0') {
                uVar5 = 0;
                _DAT_10143927 = -1;
                g_10142280 = 0;
                if (DAT_1014391b != 0) {
                  puVar19 = &g_10142500;
                  do {
                    if (DAT_1014391f == uVar5) {
                      _DAT_10143927 = lstrlenW(&g_10142280);
                    }
                    iVar12 = 0x20;
                    psVar15 = &g_10142280;
                    do {
                      if (*psVar15 == 0) {
                        if (iVar12 != 0) {
                          StringCopyWorkerW(&g_10142280 + (0x20 - iVar12),0x20 - (0x20 - iVar12),
                                            puVar19);
                        }
                        break;
                      }
                      psVar15 = psVar15 + 1;
                      iVar12 = iVar12 + -1;
                    } while (iVar12 != 0);
                    uVar5 = uVar5 + 1;
                    puVar19 = puVar19 + 0x80;
                  } while (uVar5 < DAT_1014391b);
                }
              }
            }
          }
          uVar3 = (undefined1)((uint)unaff_EBP >> 0x18);
          if (g_10141555 != '\0') {
            SendCompString();
            iVar12 = lstrlenW(g_101424EC + g_10141550);
            uVar3 = (undefined1)((uint)unaff_EBP >> 0x18);
            if (0 < iVar12) {
              do {
                SendMessageA(_DAT_00c97c1c,0x100,0x25,0);
                uVar3 = (undefined1)((uint)unaff_EBP >> 0x18);
                iVar12 = iVar12 + -1;
              } while (iVar12 != 0);
            }
            SendMessageA(_DAT_00c97c1c,0x101,0x25,0);
          }
        }
        CDXUTEditBox::ResetCaretBlink();
      }
      if (((param_3 & 0x10) != 0) &&
         (iVar12 = (*(code *)PTR_Dummy_ImmGetCompositionStringW_10102c2c)
                             (iVar10,0x10,&g_10141578,0x100), 0 < iVar12)) {
        (&g_10141578)[iVar12] = 0;
      }
      if ((param_3 & 0x20) != 0) {
        uVar5 = (*(code *)PTR_Dummy_ImmGetCompositionStringW_10102c2c)
                          (iVar10,0x20,&g_10141678,0x400);
        *(undefined4 *)(&g_10141678 + (uVar5 & 0xfffffffc)) = 0;
      }
      (*(code *)PTR_Dummy_ImmReleaseContext_10102c38)(_DAT_00c97c1c,iVar10);
      return uVar3;
    }
    if (param_1 == 0x282) {
      switch(param_2) {
      case 3:
      case 5:
        goto switchD_1008b332_caseD_3;
      case 4:
        DAT_1014392b = 0;
        _g_10141558 = GetTickCount();
        if (g_10141556 != '\0') {
          return 1;
        }
        DAT_1014391b = 0;
        puVar19 = &g_10142500;
        for (iVar10 = 0x500; iVar10 != 0; iVar10 = iVar10 + -1) {
          *puVar19 = 0;
          puVar19 = puVar19 + 1;
        }
        return 1;
      case 6:
      case 8:
        CheckToggleState();
        return 0;
      default:
        return 1;
      case 0xe:
        if (DAT_1014392b == '\0') {
          GetPrivateReadingString();
        }
        uVar5 = GetImeId(0);
        if (uVar5 < 0x5000405) {
          if (uVar5 != 0x5000404) {
            if (uVar5 < 0x4020805) {
              if (((uVar5 != 0x4020804) && (uVar5 != 0x4010804)) && (uVar5 != 0x4020404)) {
                return 0;
              }
            }
            else if ((uVar5 != 0x4030404) && (uVar5 != 0x4040404)) {
              return 0;
            }
            if ((param_3 != 1) && (param_3 != 2)) {
              return 0;
            }
            return 1;
          }
        }
        else if (uVar5 < 0x5030805) {
          if (((uVar5 != 0x5030804) && (uVar5 != 0x5010404)) && (uVar5 != 0x5020404)) {
            return 0;
          }
        }
        else if (uVar5 != 0x6000404) {
          return 0;
        }
        if ((((param_3 != 0x10) && (param_3 != 0x11)) && (param_3 != 0x1a)) &&
           ((param_3 != 0x1b && (param_3 != 0x1c)))) {
          return 0;
        }
        return 1;
      }
    }
    goto LAB_1008b2f8;
  }
  if (param_1 == 0x105) {
LAB_1008b207:
    if ((((g_10102CB8 & 0x80000000) == 0) && (param_2 != 0x12)) &&
       (SVar4 = GetAsyncKeyState(0x12), -1 < SVar4)) {
      uVar5 = g_10102CB8 & 0x1ff0000 | 0xc0000001;
      wParam = 0x12;
    }
    else if ((((g_10102CB4 & 0x80000000) == 0) && (param_2 != 0x11)) &&
            (SVar4 = GetAsyncKeyState(0x11), -1 < SVar4)) {
      uVar5 = g_10102CB4 & 0x1ff0000 | 0xc0000001;
      wParam = 0x11;
    }
    else {
      if ((((g_10102CB0 & 0x80000000) != 0) || (param_2 == 0x10)) ||
         (SVar4 = GetAsyncKeyState(0x10), SVar4 < 0)) goto LAB_1008b2a4;
      uVar5 = g_10102CB0 & 0x1ff0000 | 0xc0000001;
      wParam = 0x10;
    }
    Msg = 0x101;
    hWnd = GetFocus();
    PostMessageW(hWnd,Msg,wParam,uVar5);
  }
  else if (param_1 != 0x100) {
    if (param_1 == 0x101) goto LAB_1008b207;
    if (param_1 != 0x104) goto LAB_1008b2f8;
  }
LAB_1008b2a4:
  if (param_2 == 0x10) {
    g_10102CB0 = param_3;
  }
  else if (param_2 == 0x11) {
    g_10102CB4 = param_3;
  }
  else if (param_2 == 0x12) {
    g_10102CB8 = param_3;
  }
LAB_1008b2f8:
  uVar3 = CDXUTEditBox::MsgProc(param_1,param_2,param_3);
  return uVar3;
switchD_1008b332_caseD_3:
  DAT_1014392b = 1;
  _g_10141558 = GetTickCount();
  iVar10 = (*(code *)PTR_Dummy_ImmGetContext_10102c34)(_DAT_00c97c1c);
  if (iVar10 == 0) {
    return 1;
  }
  g_10141556 = 0;
  SVar6 = (*(code *)PTR_Dummy_ImmGetCandidateListW_10102c30)(iVar10,0,0,0);
  if (SVar6 == 0) {
    return 1;
  }
  DVar21 = 0;
  dwBytes = SVar6;
  pvVar7 = GetProcessHeap();
  lpMem = HeapAlloc(pvVar7,DVar21,dwBytes);
  (*(code *)PTR_Dummy_ImmGetCandidateListW_10102c30)(iVar10,0,lpMem,SVar6);
  if (lpMem == (LPVOID)0x0) {
    return 1;
  }
  DAT_1014391f = *(uint *)((int)lpMem + 0xc);
  DAT_1014391b = *(undefined4 *)((int)lpMem + 8);
  DAT_10143923 = *(uint *)((int)lpMem + 0x14);
  if (9 < DAT_10143923) {
    DAT_10143923 = 10;
  }
  if ((g_101424C0 & 0x3ff) == 0x11) {
    uVar5 = (DAT_1014391f / DAT_10143923) * DAT_10143923;
  }
  else {
    uVar5 = *(uint *)((int)lpMem + 0x10);
  }
  if (((short)g_101424C0 == 0x804) && (iVar12 = GetImeId(0), iVar12 == 0)) {
    DAT_1014391f = 0xffffffff;
  }
  else {
    DAT_1014391f = DAT_1014391f - uVar5;
  }
  puVar19 = &g_10142500;
  for (iVar12 = 0x500; iVar12 != 0; iVar12 = iVar12 + -1) {
    *puVar19 = 0;
    puVar19 = puVar19 + 1;
  }
  uStack_24c = 0;
  if (uVar5 < *(uint *)((int)lpMem + 8)) {
    iVar12 = 1 - uVar5;
    psVar15 = (short *)((int)&g_10142500 + 2);
    piVar17 = (int *)((int)lpMem + uVar5 * 4 + 0x18);
    do {
      if (DAT_10143923 <= uStack_24c) break;
      bVar20 = g_10141571 != '\0';
      psVar15[-1] = (short)((ulonglong)(iVar12 + uVar5) % 10) + 0x30;
      psVar8 = psVar15;
      if (bVar20) {
        *psVar15 = 0x20;
        psVar8 = psVar15 + 1;
      }
      psVar16 = (short *)(*piVar17 + (int)lpMem);
      sVar1 = *(short *)(*piVar17 + (int)lpMem);
      while (sVar1 != 0) {
        *psVar8 = sVar1;
        psVar16 = psVar16 + 1;
        psVar8 = psVar8 + 1;
        sVar1 = *psVar16;
      }
      if (g_10141571 == '\0') {
        *psVar8 = 0x20;
        psVar8 = psVar8 + 1;
      }
      uStack_24c = uStack_24c + 1;
      piVar17 = piVar17 + 1;
      psVar15 = psVar15 + 0x100;
      *psVar8 = 0;
      uVar5 = uVar5 + 1;
    } while (uVar5 < *(uint *)((int)lpMem + 8));
  }
  DAT_1014391b = *(int *)((int)lpMem + 8) - *(int *)((int)lpMem + 0x10);
  if (*(uint *)((int)lpMem + 0x14) < DAT_1014391b) {
    DAT_1014391b = *(uint *)((int)lpMem + 0x14);
  }
  DVar21 = 0;
  pvVar7 = GetProcessHeap();
  HeapFree(pvVar7,DVar21,lpMem);
  (*(code *)PTR_Dummy_ImmReleaseContext_10102c38)(_DAT_00c97c1c,iVar10);
  if (((g_101424C0 & 0x3ff) == 0x12) ||
     (((short)g_101424C0 == 0x404 && (iVar10 = GetImeId(0), iVar10 == 0)))) {
    DAT_1014391f = 0xffffffff;
  }
  if (g_10141571 != '\0') {
    return 1;
  }
  WStack_200 = L'\0';
  puVar19 = auStack_1fe;
  for (iVar10 = 0x7f; iVar10 != 0; iVar10 = iVar10 + -1) {
    *puVar19 = 0;
    puVar19 = puVar19 + 1;
  }
  *(undefined2 *)puVar19 = 0;
  DAT_10143913 = 0;
  DAT_10143917 = 0;
  uVar5 = 0;
  psVar15 = (short *)&g_10142500;
  do {
    if (*psVar15 == 0) break;
    StringCchPrintfW(aWStack_240,0x20,&DAT_100eb0ac,psVar15);
    if (DAT_1014391f == uVar5) {
      DAT_10143913 = lstrlenW(&WStack_200);
      iVar10 = lstrlenW(aWStack_240);
      DAT_10143917 = iVar10 + -1;
    }
    iVar10 = 0x100;
    pWVar9 = &WStack_200;
    do {
      if (*pWVar9 == L'\0') {
        if (iVar10 != 0) {
          StringCopyWorkerW((int)auStack_1fe + (0x100 - iVar10) * 2 + -2,0x100 - (0x100 - iVar10),
                            aWStack_240);
        }
        break;
      }
      pWVar9 = pWVar9 + 1;
      iVar10 = iVar10 + -1;
    } while (iVar10 != 0);
    uVar5 = uVar5 + 1;
    psVar15 = psVar15 + 0x100;
  } while (uVar5 < 10);
  iVar10 = lstrlenW(&WStack_200);
  (&uStack_202)[iVar10] = 0;
  CUniBuffer::SetText(&WStack_200);
  return 1;
}

/* ---- 1008bb30 CDXUTIMEEditBox::Initialize  size=774  callers=1  [reversed] ----
 * strings: '\\imm32.dll'; 'ImmLockIMC'; 'ImmUnlockIMC'; 'ImmLockIMCC'; 'ImmUnlockIMCC'; 'ImmDisableTextFrameService'; 'ImmGetCompositionStringW'; 'ImmGetCandidateListW'
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CDXUTIMEEditBox::Initialize(void)

{
  UINT UVar1;
  char *pcVar2;
  FARPROC pFVar3;
  int iVar4;
  CHAR local_108 [260];
  undefined1 auStack_4 [4];
  
  if (g_101424C4 == (HMODULE)0x0) {
    _g_10141558 = GetTickCount();
    CUniBuffer::SetBufferSize(0x100);
    UVar1 = GetSystemDirectoryA(local_108,0x105);
    if (UVar1 != 0) {
      iVar4 = 0x104;
      pcVar2 = local_108;
      do {
        if (*pcVar2 == '\0') {
          if (iVar4 != 0) {
            StringCopyWorkerA(auStack_4 + -iVar4,0x104 - (-iVar4 + 0x104),"\\imm32.dll");
          }
          break;
        }
        pcVar2 = pcVar2 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
      g_101424C4 = LoadLibraryA(local_108);
      if (g_101424C4 != (HMODULE)0x0) {
        pFVar3 = GetProcAddress(g_101424C4,"ImmLockIMC");
        if (pFVar3 != (FARPROC)0x0) {
          g_10102C18 = pFVar3;
        }
        pFVar3 = GetProcAddress(g_101424C4,"ImmUnlockIMC");
        if (pFVar3 != (FARPROC)0x0) {
          PTR_Dummy_ImmUnlockIMC_10102c1c = pFVar3;
        }
        pFVar3 = GetProcAddress(g_101424C4,"ImmLockIMCC");
        if (pFVar3 != (FARPROC)0x0) {
          PTR_Dummy_ImmLockIMCC_10102c20 = pFVar3;
        }
        pFVar3 = GetProcAddress(g_101424C4,"ImmUnlockIMCC");
        if (pFVar3 != (FARPROC)0x0) {
          PTR_Dummy_ImmUnlockIMCC_10102c24 = pFVar3;
        }
        pFVar3 = GetProcAddress(g_101424C4,"ImmDisableTextFrameService");
        if (pFVar3 != (FARPROC)0x0) {
          PTR_Dummy_ImmDisableTextFrameService_10102c28 = pFVar3;
        }
        pFVar3 = GetProcAddress(g_101424C4,"ImmGetCompositionStringW");
        if (pFVar3 != (FARPROC)0x0) {
          PTR_Dummy_ImmGetCompositionStringW_10102c2c = pFVar3;
        }
        pFVar3 = GetProcAddress(g_101424C4,"ImmGetCandidateListW");
        if (pFVar3 != (FARPROC)0x0) {
          PTR_Dummy_ImmGetCandidateListW_10102c30 = pFVar3;
        }
        pFVar3 = GetProcAddress(g_101424C4,"ImmGetContext");
        if (pFVar3 != (FARPROC)0x0) {
          PTR_Dummy_ImmGetContext_10102c34 = pFVar3;
        }
        pFVar3 = GetProcAddress(g_101424C4,"ImmReleaseContext");
        if (pFVar3 != (FARPROC)0x0) {
          PTR_Dummy_ImmReleaseContext_10102c38 = pFVar3;
        }
        pFVar3 = GetProcAddress(g_101424C4,"ImmAssociateContext");
        if (pFVar3 != (FARPROC)0x0) {
          PTR_Dummy_ImmAssociateContext_10102c3c = pFVar3;
        }
        pFVar3 = GetProcAddress(g_101424C4,"ImmGetOpenStatus");
        if (pFVar3 != (FARPROC)0x0) {
          PTR_Dummy_ImmGetOpenStatus_10102c40 = pFVar3;
        }
        pFVar3 = GetProcAddress(g_101424C4,"ImmSetOpenStatus");
        if (pFVar3 != (FARPROC)0x0) {
          PTR_Dummy_ImmSetOpenStatus_10102c44 = pFVar3;
        }
        pFVar3 = GetProcAddress(g_101424C4,"ImmGetConversionStatus");
        if (pFVar3 != (FARPROC)0x0) {
          PTR_Dummy_ImmGetConversionStatus_10102c48 = pFVar3;
        }
        pFVar3 = GetProcAddress(g_101424C4,"ImmGetDefaultIMEWnd");
        if (pFVar3 != (FARPROC)0x0) {
          PTR_Dummy_ImmGetDefaultIMEWnd_10102c4c = pFVar3;
        }
        pFVar3 = GetProcAddress(g_101424C4,"ImmGetIMEFileNameA");
        if (pFVar3 != (FARPROC)0x0) {
          PTR_Dummy_ImmGetIMEFileNameA_10102c50 = pFVar3;
        }
        pFVar3 = GetProcAddress(g_101424C4,"ImmGetVirtualKey");
        if (pFVar3 != (FARPROC)0x0) {
          PTR_Dummy_ImmGetVirtualKey_10102c54 = pFVar3;
        }
        pFVar3 = GetProcAddress(g_101424C4,"ImmNotifyIME");
        if (pFVar3 != (FARPROC)0x0) {
          PTR_Dummy_ImmNotifyIME_10102c58 = pFVar3;
        }
        pFVar3 = GetProcAddress(g_101424C4,"ImmSetConversionStatus");
        if (pFVar3 != (FARPROC)0x0) {
          PTR_Dummy_ImmSetConversionStatus_10102c5c = pFVar3;
        }
        pFVar3 = GetProcAddress(g_101424C4,"ImmSimulateHotKey");
        if (pFVar3 != (FARPROC)0x0) {
          PTR_Dummy_ImmSimulateHotKey_10102c60 = pFVar3;
        }
        pFVar3 = GetProcAddress(g_101424C4,"ImmIsIME");
        if (pFVar3 != (FARPROC)0x0) {
          PTR_Dummy_ImmIsIME_10102c64 = pFVar3;
        }
      }
      UVar1 = GetSystemDirectoryA(local_108,0x105);
      if (UVar1 != 0) {
        pcVar2 = local_108;
        iVar4 = 0x104;
        do {
          if (*pcVar2 == '\0') {
            if (iVar4 != 0) {
              StringCopyWorkerA(auStack_4 + -iVar4,0x104 - (-iVar4 + 0x104),"\\version.dll");
            }
            break;
          }
          pcVar2 = pcVar2 + 1;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
        g_10141564 = LoadLibraryA(local_108);
        if (g_10141564 != (HMODULE)0x0) {
          pFVar3 = GetProcAddress(g_10141564,"VerQueryValueA");
          if (pFVar3 != (FARPROC)0x0) {
            PTR_Dummy_VerQueryValueA_10102c70 = pFVar3;
          }
          pFVar3 = GetProcAddress(g_10141564,"GetFileVersionInfoA");
          if (pFVar3 != (FARPROC)0x0) {
            PTR_Dummy_GetFileVersionInfoA_10102c74 = pFVar3;
          }
          pFVar3 = GetProcAddress(g_10141564,"GetFileVersionInfoSizeA");
          if (pFVar3 != (FARPROC)0x0) {
            PTR_Dummy_GetFileVersionInfoSizeA_10102c78 = pFVar3;
          }
        }
      }
    }
  }
  return;
}

/* ---- 1008bec0 CDXUTDialog::RemoveAllControls  size=119  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTDialog::RemoveAllControls(void)

{
  undefined4 *puVar1;
  int in_ECX;
  int iVar2;
  
  if ((g_101424D0 != 0) && (*(int *)(g_101424D0 + 0x18) == in_ECX)) {
    g_101424D0 = 0;
  }
  if ((g_101424D4 != 0) && (*(int *)(g_101424D4 + 0x18) == in_ECX)) {
    g_101424D4 = 0;
  }
  iVar2 = 0;
  *(undefined4 *)(in_ECX + 0xf) = 0;
  if (0 < *(int *)(in_ECX + 0x162)) {
    do {
      puVar1 = *(undefined4 **)(*(int *)(in_ECX + 0x15e) + iVar2 * 4);
      if (puVar1 != (undefined4 *)0x0) {
        (**(code **)*puVar1)(1);
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x162));
  }
  ControlArray::SetSize(0);
  return;
}

/* ---- 1008bf40 CDXUTDialog::InitControl  size=98  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTDialog::InitControl(int param_1)

{
  int *piVar1;
  int in_ECX;
  int iVar2;
  
  if (param_1 != 0) {
    *(undefined4 *)(param_1 + 0x1c) = *(undefined4 *)(in_ECX + 0x162);
    iVar2 = 0;
    if (0 < *(int *)(in_ECX + 0x16e)) {
      do {
        piVar1 = *(int **)(*(int *)(in_ECX + 0x16a) + iVar2 * 4);
        if (*piVar1 == *(int *)(param_1 + 0x30)) {
          CDXUTControl::SetElement(piVar1[1],piVar1 + 2);
        }
        iVar2 = iVar2 + 1;
      } while (iVar2 < *(int *)(in_ECX + 0x16e));
    }
    return 0;
  }
  return 0x80070057;
}

/* ---- 1008bfb0 CDXUTDialog::AddControl  size=47  callers=8  [reversed] ----
 */
/* samp-re: reversed */

uint CDXUTDialog::AddControl(undefined4 param_1)

{
  uint uVar1;
  
  uVar1 = InitControl(param_1);
  if (-1 < (int)uVar1) {
    uVar1 = ControlArray::Add(&param_1);
    uVar1 = uVar1 & (-1 < (int)uVar1) - 1;
  }
  return uVar1;
}

/* ---- 1008bfe0 CDXUTDialogResourceManager::CreateFont  size=159  callers=4  [reversed] ----
 * strings: 'CDXUTDialogResourceManager::CreateFont(pFont=0x%X,pD3DDevice=0x%X)'
 */
/* samp-re: reversed */

undefined4 CDXUTDialogResourceManager::CreateFont(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  int *piVar3;
  undefined4 *puVar4;
  int in_ECX;
  char acStack_104 [260];
  
  iVar2 = *(int *)(*(int *)(in_ECX + 0x14) + param_1 * 4);
  piVar3 = *(int **)(iVar2 + 0x104);
  puVar1 = (undefined4 *)(iVar2 + 0x104);
  if (piVar3 != (int *)0x0) {
    (**(code **)(*piVar3 + 8))(piVar3);
    *puVar1 = 0;
  }
  D3DXCreateFontA(*(undefined4 *)(in_ECX + 0x20),*(undefined4 *)(iVar2 + 0x108),0,
                  *(undefined4 *)(iVar2 + 0x10c),1,0,1,0,0,0,iVar2,puVar1);
  puVar4 = crt::New(8);
  if (puVar4 == (undefined4 *)0x0) {
    puVar4 = (undefined4 *)0x0;
  }
  else {
    *puVar4 = &PTR_FontQueryInterface_100ea3b8;
  }
  puVar4[1] = *puVar1;
  *puVar1 = puVar4;
  PrintStats(acStack_104,"CDXUTDialogResourceManager::CreateFont(pFont=0x%X,pD3DDevice=0x%X)",puVar4
             ,*(undefined4 *)(in_ECX + 0x20));
  return 0;
}

/* ---- 1008c080 FUN_1008c080  size=95  callers=9  [library] ----
 */
void FUN_1008c080(void)

{
  void *_Memory;
  int in_ECX;
  int iVar1;
  
  iVar1 = 0;
  if (0 < *(int *)(in_ECX + 0x259)) {
    do {
      _Memory = *(void **)(*(int *)(in_ECX + 0x255) + iVar1 * 4);
      if (_Memory != (void *)0x0) {
        crt::Delete(_Memory);
      }
      iVar1 = iVar1 + 1;
    } while (iVar1 < *(int *)(in_ECX + 0x259));
  }
  thunk_FUN_100865e0(0);
  CDXUTScrollBar::SetTrackRange(0,1);
  *(undefined4 *)(in_ECX + 0x152) = 0xffffffff;
  *(undefined4 *)(in_ECX + 0x156) = 0xffffffff;
  return;
}

/* ---- 1008c0e0 CDXUTListBox::RemoveAllItems  size=73  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTListBox::RemoveAllItems(void)

{
  int in_ECX;
  int iVar1;
  
  iVar1 = 0;
  if (0 < *(int *)(in_ECX + 0x150)) {
    do {
      crt::Delete(*(void **)(*(int *)(in_ECX + 0x14c) + iVar1 * 4));
      iVar1 = iVar1 + 1;
    } while (iVar1 < *(int *)(in_ECX + 0x150));
  }
  ListItemArray::SetSize(0);
  CDXUTScrollBar::SetTrackRange(0,1);
  return;
}

/* ---- 1008c130 CDXUTIMEEditBox::StaticMsgProc  size=659  callers=2  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 CDXUTIMEEditBox::StaticMsgProc(uint param_1,int param_2)

{
  ushort uVar1;
  int iVar2;
  HKL *lpList;
  short *psVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  undefined4 *puVar7;
  undefined *puVar8;
  HKL pHStack_198;
  WCHAR WStack_194;
  wint_t wStack_192;
  undefined2 uStack_190;
  undefined1 auStack_18e [134];
  WCHAR WStack_108;
  undefined4 auStack_106 [64];
  
  if (g_10141570 != '\0') {
    if (param_1 < 0x10e) {
      if (param_1 == 0x10d) {
        ResetCompositionString();
        g_10141554 = 1;
        return 1;
      }
      if (param_1 == 0x1c) {
        if (param_2 != 0) {
          uVar6 = GetKeyboardLayoutList(0,(HKL *)0x0);
          LocaleArray::SetSize(0);
          lpList = crt::NewArray(uVar6 * 4);
          if (lpList != (HKL *)0x0) {
            GetKeyboardLayoutList(uVar6,lpList);
            uVar5 = 0;
            if (uVar6 != 0) {
              do {
                uVar1 = *(ushort *)(lpList + uVar5) & 0x3ff;
                if ((((uVar1 != 4) && (uVar1 != 0x11)) && (uVar1 != 0x12)) ||
                   (iVar2 = (*(code *)PTR_Dummy_ImmIsIME_10102c64)(lpList[uVar5]), iVar2 != 0)) {
                  iVar2 = 0;
                  if (0 < DAT_101424e4) {
                    psVar3 = g_101424E0;
                    do {
                      if (*psVar3 == *(short *)(lpList + uVar5)) goto LAB_1008c38a;
                      iVar2 = iVar2 + 1;
                      psVar3 = psVar3 + 0x45;
                    } while (iVar2 < DAT_101424e4);
                  }
                  pHStack_198 = lpList[uVar5];
                  WStack_108 = L'\0';
                  puVar7 = auStack_106;
                  for (iVar2 = 0x3f; iVar2 != 0; iVar2 = iVar2 + -1) {
                    *puVar7 = 0;
                    puVar7 = puVar7 + 1;
                  }
                  uVar1 = *(ushort *)(lpList + uVar5);
                  *(undefined2 *)puVar7 = 0;
                  uVar4 = uVar1 & 0x3ff;
                  if (uVar4 == 4) {
                    if (uVar1 >> 10 == 1) {
                      puVar8 = &DAT_10102c88;
                    }
                    else {
                      if (uVar1 >> 10 != 2) goto LAB_1008c2c0;
                      puVar8 = &DAT_10102c82;
                    }
LAB_1008c33b:
                    StringCopyWorkerW(&WStack_194,3,puVar8);
                  }
                  else {
                    if (uVar4 == 0x11) {
                      puVar8 = &DAT_10102c94;
                      goto LAB_1008c33b;
                    }
                    if (uVar4 == 0x12) {
                      puVar8 = &DAT_10102c8e;
                      goto LAB_1008c33b;
                    }
LAB_1008c2c0:
                    GetLocaleInfoW((uint)uVar1,3,&WStack_108,0x80);
                    WStack_194 = WStack_108;
                    wStack_192 = dxut::ime::ToLower((wint_t)auStack_106[0]);
                    uStack_190 = 0;
                  }
                  GetLocaleInfoW((uint)*(ushort *)(lpList + uVar5),2,&WStack_108,0x80);
                  StringCopyWorkerW(auStack_18e,0x40,&WStack_108);
                  LocaleArray::Add(&pHStack_198);
                }
                uVar5 = uVar5 + 1;
              } while (uVar5 < uVar6);
            }
LAB_1008c38a:
            crt::Delete(lpList);
            return 0;
          }
        }
      }
      else if (param_1 == 0x51) {
        uVar6 = g_101424C0 & 0x3ff;
        CheckToggleState();
        if (uVar6 != (g_101424C0 & 0x3ff)) {
          g_10141555 = (g_101424C0 & 0x3ff) == 0x12;
        }
        SetupImeApi();
        if (PTR_Dummy_ShowReadingWindow_10102c6c == (undefined *)0x0) {
          return 1;
        }
        iVar2 = (*(code *)PTR_Dummy_ImmGetContext_10102c34)(_DAT_00c97c1c);
        if (iVar2 == 0) {
          return 1;
        }
        (*(code *)PTR_Dummy_ShowReadingWindow_10102c6c)(iVar2,0);
        (*(code *)PTR_Dummy_ImmReleaseContext_10102c38)(_DAT_00c97c1c,iVar2);
        return 1;
      }
    }
    else if (param_1 == 0x10f) {
      return 1;
    }
  }
  return 0;
}

/* ---- 1008c3d0 FUN_1008c3d0  size=8  callers=1  [library] ----
 */
void FUN_1008c3d0(void)

{
  ControlArray::SetSize(0);
  return;
}

/* ---- 1008c3e0 FUN_1008c3e0  size=8  callers=1  [library] ----
 */
void FUN_1008c3e0(void)

{
  ElementHolderArray::SetSize(0);
  return;
}

/* ---- 1008c3f0 FUN_1008c3f0  size=8  callers=1  [library] ----
 */
void FUN_1008c3f0(void)

{
  TextureNodeArray::SetSizeInternal(0);
  return;
}

/* ---- 1008c400 FUN_1008c400  size=8  callers=1  [library] ----
 */
void FUN_1008c400(void)

{
  FontNodeArray::SetSizeInternal(0);
  return;
}

/* ---- 1008c450 CDXUTDialog::CDXUTDialog  size=206  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTDialog::CDXUTDialog(void)

{
  undefined1 *in_ECX;
  
  *(undefined4 *)(in_ECX + 0x146) = 0;
  *(undefined4 *)(in_ECX + 0x14a) = 0;
  *(undefined4 *)(in_ECX + 0x14e) = 0;
  *(undefined4 *)(in_ECX + 0x152) = 0;
  *(undefined4 *)(in_ECX + 0x156) = 0;
  *(undefined4 *)(in_ECX + 0x15a) = 0;
  *(undefined4 *)(in_ECX + 0x15e) = 0;
  *(undefined4 *)(in_ECX + 0x162) = 0;
  *(undefined4 *)(in_ECX + 0x166) = 0;
  *(undefined4 *)(in_ECX + 0x16a) = 0;
  *(undefined4 *)(in_ECX + 0x16e) = 0;
  *(undefined4 *)(in_ECX + 0x172) = 0;
  *(undefined8 *)(in_ECX + 7) = 0;
  *(undefined4 *)(in_ECX + 0x116) = 0;
  *(undefined4 *)(in_ECX + 0x11a) = 0;
  *(undefined4 *)(in_ECX + 0x11e) = 0;
  *(undefined4 *)(in_ECX + 0x122) = 0;
  *(undefined4 *)(in_ECX + 0x13a) = 0;
  in_ECX[0x13] = 1;
  in_ECX[0x14] = 0;
  in_ECX[0x15] = 0;
  in_ECX[0x16] = 0;
  *(undefined4 *)(in_ECX + 0x126) = 0x12;
  *(undefined4 *)(in_ECX + 0x12a) = 0;
  *(undefined4 *)(in_ECX + 0x12e) = 0;
  *(undefined4 *)(in_ECX + 0x132) = 0;
  *(undefined4 *)(in_ECX + 0x136) = 0;
  *(undefined4 *)(in_ECX + 0x13e) = 0;
  *(undefined4 *)(in_ECX + 0x142) = 0;
  *(undefined4 *)(in_ECX + 0xf) = 0;
  *(undefined1 **)(in_ECX + 0x1e2) = in_ECX;
  *(undefined1 **)(in_ECX + 0x1e6) = in_ECX;
  *(undefined4 *)(in_ECX + 3) = 0xffff;
  *in_ECX = 0;
  in_ECX[1] = 0;
  in_ECX[2] = 1;
  return;
}

/* ---- 1008c520 CDXUTDialog::~CDXUTDialog  size=196  callers=4  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTDialog::~CDXUTDialog(void)

{
  void *_Memory;
  int in_ECX;
  int iVar1;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e4478;
  local_c = ExceptionList;
  local_4 = 3;
  ExceptionList = &local_c;
  RemoveAllControls();
  IntArray::SetSize(0);
  IntArray::SetSize(0);
  iVar1 = 0;
  if (0 < *(int *)(in_ECX + 0x16e)) {
    do {
      _Memory = *(void **)(*(int *)(in_ECX + 0x16a) + iVar1 * 4);
      if (_Memory != (void *)0x0) {
        crt::Delete(_Memory);
      }
      iVar1 = iVar1 + 1;
    } while (iVar1 < *(int *)(in_ECX + 0x16e));
  }
  ElementHolderArray::SetSize(0);
  ElementHolderArray::SetSize(0);
  ControlArray::SetSize(0);
  IntArray::SetSize(0);
  IntArray::SetSize(0);
  ExceptionList = local_c;
  return;
}

/* ---- 1008c5f0 CDXUTDialogResourceManager::CDXUTDialogResourceManager  size=31  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTDialogResourceManager::CDXUTDialogResourceManager(void)

{
  undefined4 *in_ECX;
  
  in_ECX[2] = 0;
  in_ECX[3] = 0;
  in_ECX[4] = 0;
  in_ECX[5] = 0;
  in_ECX[6] = 0;
  in_ECX[7] = 0;
  in_ECX[8] = 0;
  *in_ECX = 0;
  in_ECX[1] = 0;
  return;
}

/* ---- 1008c610 FUN_1008c610  size=181  callers=0  [library] ----
 */
void FUN_1008c610(void)

{
  void *pvVar1;
  void **ppvVar2;
  int in_ECX;
  int iVar3;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e44a6;
  local_c = ExceptionList;
  iVar3 = 0;
  local_4 = 1;
  ExceptionList = &local_c;
  ppvVar2 = &local_c;
  if (0 < *(int *)(in_ECX + 0x18)) {
    do {
      pvVar1 = *(void **)(*(int *)(in_ECX + 0x14) + iVar3 * 4);
      if (pvVar1 != (void *)0x0) {
        crt::Delete(pvVar1);
      }
      iVar3 = iVar3 + 1;
      ppvVar2 = ExceptionList;
    } while (iVar3 < *(int *)(in_ECX + 0x18));
  }
  ExceptionList = ppvVar2;
  FontNodeArray::SetSizeInternal(0);
  iVar3 = 0;
  if (0 < *(int *)(in_ECX + 0xc)) {
    do {
      pvVar1 = *(void **)(*(int *)(in_ECX + 8) + iVar3 * 4);
      if (pvVar1 != (void *)0x0) {
        crt::Delete(pvVar1);
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < *(int *)(in_ECX + 0xc));
  }
  TextureNodeArray::SetSizeInternal(0);
  FUN_1009b040();
  FUN_10085b80();
  FontNodeArray::SetSizeInternal(0);
  TextureNodeArray::SetSizeInternal(0);
  ExceptionList = local_c;
  return;
}

/* ---- 1008c6d0 CDXUTDialogResourceManager::OnCreateDevice  size=97  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int CDXUTDialogResourceManager::OnCreateDevice(undefined4 param_1)

{
  int iVar1;
  int in_ECX;
  int iVar2;
  
  iVar2 = 0;
  *(undefined4 *)(in_ECX + 0x20) = param_1;
  if (0 < *(int *)(in_ECX + 0x18)) {
    do {
      iVar1 = CreateFont(iVar2);
      if (iVar1 < 0) {
        return iVar1;
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x18));
  }
  iVar2 = 0;
  if (0 < *(int *)(in_ECX + 0xc)) {
    do {
      iVar1 = CreateTexture(iVar2);
      if (iVar1 < 0) {
        return iVar1;
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0xc));
  }
  iVar2 = dx::CreateSprite(param_1,in_ECX + 4);
  if (-1 < iVar2) {
    CDXUTIMEEditBox::StaticOnCreateDevice();
    iVar2 = 0;
  }
  return iVar2;
}

/* ---- 1008c760 CDXUTDialogResourceManager::AddFont  size=233  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int CDXUTDialogResourceManager::AddFont(char *param_1,int param_2,int param_3)

{
  char *_Str2;
  int iVar1;
  char *pcVar2;
  int in_ECX;
  int iVar3;
  
  _Str2 = param_1;
  iVar3 = 0;
  if (0 < *(int *)(in_ECX + 0x18)) {
    do {
      pcVar2 = *(char **)(*(int *)(in_ECX + 0x14) + iVar3 * 4);
      iVar1 = __strnicmp(pcVar2,_Str2,0x103);
      if (((iVar1 == 0) && (*(int *)(pcVar2 + 0x108) == param_2)) &&
         (*(int *)(pcVar2 + 0x10c) == param_3)) {
        return iVar3;
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < *(int *)(in_ECX + 0x18));
  }
  param_1 = crt::New(0x110);
  if (param_1 == (char *)0x0) {
    return -1;
  }
  pcVar2 = param_1;
  for (iVar3 = 0x44; iVar3 != 0; iVar3 = iVar3 + -1) {
    pcVar2[0] = '\0';
    pcVar2[1] = '\0';
    pcVar2[2] = '\0';
    pcVar2[3] = '\0';
    pcVar2 = pcVar2 + 4;
  }
  pcVar2 = param_1;
  for (iVar3 = 0x44; iVar3 != 0; iVar3 = iVar3 + -1) {
    pcVar2[0] = '\0';
    pcVar2[1] = '\0';
    pcVar2[2] = '\0';
    pcVar2[3] = '\0';
    pcVar2 = pcVar2 + 4;
  }
  iVar3 = 0x104;
  pcVar2 = param_1;
  do {
    if (pcVar2[(int)_Str2 - (int)param_1] == '\0') {
      if (iVar3 != 0) goto LAB_1008c809;
      break;
    }
    *pcVar2 = pcVar2[(int)_Str2 - (int)param_1];
    pcVar2 = pcVar2 + 1;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  pcVar2 = pcVar2 + -1;
LAB_1008c809:
  *pcVar2 = '\0';
  *(int *)(param_1 + 0x108) = param_2;
  *(int *)(param_1 + 0x10c) = param_3;
  FontNodeArray::Add(&param_1);
  iVar3 = *(int *)(in_ECX + 0x18) + -1;
  if (*(int *)(in_ECX + 0x20) != 0) {
    CreateFont(iVar3);
  }
  return iVar3;
}

/* ---- 1008c8c0 CDXUTDialog::SetFont  size=110  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4
CDXUTDialog::SetFont(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  int in_ECX;
  int iVar2;
  
  uVar1 = param_1;
  if (*(uint *)(in_ECX + 0x156) <= param_1) {
    iVar2 = param_1 - *(uint *)(in_ECX + 0x156);
    param_1 = 0xffffffff;
    iVar2 = iVar2 + 1;
    do {
      IntArray::Add(&param_1);
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  param_1 = CDXUTDialogResourceManager::AddFont(param_2,param_3,param_4);
  IntArray::SetAt(uVar1,&param_1);
  return 0;
}

/* ---- 1008c950 CDXUTDialog::DrawText  size=878  callers=5  [reversed] ----
 */
/* samp-re: reversed */

uint CDXUTDialog::DrawText
               (undefined4 param_1,int param_2,LONG *param_3,char param_4,undefined4 param_5)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int in_ECX;
  uint uVar5;
  uint uStack_80;
  uint uStack_7c;
  LONG LStack_78;
  LONG LStack_74;
  undefined1 local_70 [12];
  LONG local_64;
  LONG LStack_60;
  LONG LStack_5c;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  uVar5 = 0;
  if (*(float *)(param_2 + 0x68) == 0.0) {
    return 0;
  }
  local_70._0_4_ = *param_3;
  local_70._4_4_ = param_3[1];
  local_70._8_4_ = param_3[2];
  local_64 = param_3[3];
  OffsetRect((LPRECT)local_70,*(int *)(in_ECX + 0x116),*(int *)(in_ECX + 0x11a));
  if (*(char *)(in_ECX + 0x14) != '\0') {
    OffsetRect((LPRECT)local_70,0,*(int *)(in_ECX + 0x126));
  }
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  local_24 = 0;
  local_2c = 0;
  local_30 = 0;
  local_34 = 0;
  local_38 = 0;
  local_40 = 0;
  local_44 = 0;
  local_48 = 0;
  local_4c = 0;
  local_14 = 0x3f800000;
  local_28 = 0x3f800000;
  local_3c = 0x3f800000;
  local_50 = 0x3f800000;
  piVar1 = *(int **)(*(int *)(in_ECX + 0x13a) + 4);
  (**(code **)(*piVar1 + 0x14))(piVar1,&local_50);
  iVar2 = GetFont(*(undefined4 *)(param_2 + 4));
  if (param_4 != '\0') {
    local_64 = LStack_74;
    local_70._8_4_ = LStack_78;
    LStack_60 = local_70._0_4_;
    LStack_5c = local_70._4_4_;
    OffsetRect((LPRECT)(local_70 + 8),1,1);
    if (*(int **)(iVar2 + 0x104) == (int *)0x0) {
      CDXUTDialogResourceManager::CreateFont(*(undefined4 *)(param_2 + 4));
    }
    else {
      iVar4 = **(int **)(iVar2 + 0x104);
      iVar3 = FUN_100c7c84();
      uVar5 = (**(code **)(iVar4 + 0x38))
                        (*(undefined4 *)(iVar2 + 0x104),
                         *(undefined4 *)(*(int *)(in_ECX + 0x13a) + 4),param_1,param_5,local_70 + 8,
                         *(undefined4 *)(param_2 + 8),iVar3 << 0x18);
      if ((int)uVar5 < 0) {
        return uVar5;
      }
    }
  }
  if (*(int *)(iVar2 + 0x104) != 0) {
    if (*(float *)(param_2 + 0x5c) < 1.0) {
      if (*(float *)(param_2 + 0x5c) < 0.0 == (*(float *)(param_2 + 0x5c) == 0.0)) {
        uVar5 = FUN_100c7c84();
      }
      else {
        uVar5 = 0;
      }
    }
    else {
      uVar5 = 0xff;
    }
    if (*(float *)(param_2 + 0x60) < 1.0) {
      if (*(float *)(param_2 + 0x60) < 0.0 == (*(float *)(param_2 + 0x60) == 0.0)) {
        uStack_80 = FUN_100c7c84();
      }
      else {
        uStack_80 = 0;
      }
    }
    else {
      uStack_80 = 0xff;
    }
    if (*(float *)(param_2 + 100) < 1.0) {
      if (*(float *)(param_2 + 100) < 0.0 == (*(float *)(param_2 + 100) == 0.0)) {
        uStack_7c = FUN_100c7c84();
      }
      else {
        uStack_7c = 0;
      }
    }
    else {
      uStack_7c = 0xff;
    }
    if (*(float *)(param_2 + 0x68) < 1.0) {
      if (*(float *)(param_2 + 0x68) < 0.0 == (*(float *)(param_2 + 0x68) == 0.0)) {
        iVar4 = FUN_100c7c84();
      }
      else {
        iVar4 = 0;
      }
    }
    else {
      iVar4 = 0xff;
    }
    uVar5 = (**(code **)(**(int **)(iVar2 + 0x104) + 0x38))
                      (*(int **)(iVar2 + 0x104),*(undefined4 *)(*(int *)(in_ECX + 0x13a) + 4),
                       param_1,param_5,&LStack_78,*(undefined4 *)(param_2 + 8),
                       ((iVar4 << 8 | uVar5) << 8 | uStack_80) << 8 | uStack_7c);
    return (-1 < (int)uVar5) - 1 & uVar5;
  }
  CDXUTDialogResourceManager::CreateFont(*(undefined4 *)(param_2 + 4));
  return (-1 < (int)uVar5) - 1 & uVar5;
}

/* ---- 1008ccc0 CDXUTDialog::DrawTextWide  size=878  callers=4  [reversed] ----
 */
/* samp-re: reversed */

uint CDXUTDialog::DrawTextWide
               (undefined4 param_1,int param_2,LONG *param_3,char param_4,undefined4 param_5)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int in_ECX;
  uint uVar5;
  uint uStack_80;
  uint uStack_7c;
  LONG LStack_78;
  LONG LStack_74;
  undefined1 local_70 [12];
  LONG local_64;
  LONG LStack_60;
  LONG LStack_5c;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  uVar5 = 0;
  if (*(float *)(param_2 + 0x68) == 0.0) {
    return 0;
  }
  local_70._0_4_ = *param_3;
  local_70._4_4_ = param_3[1];
  local_70._8_4_ = param_3[2];
  local_64 = param_3[3];
  OffsetRect((LPRECT)local_70,*(int *)(in_ECX + 0x116),*(int *)(in_ECX + 0x11a));
  if (*(char *)(in_ECX + 0x14) != '\0') {
    OffsetRect((LPRECT)local_70,0,*(int *)(in_ECX + 0x126));
  }
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  local_24 = 0;
  local_2c = 0;
  local_30 = 0;
  local_34 = 0;
  local_38 = 0;
  local_40 = 0;
  local_44 = 0;
  local_48 = 0;
  local_4c = 0;
  local_14 = 0x3f800000;
  local_28 = 0x3f800000;
  local_3c = 0x3f800000;
  local_50 = 0x3f800000;
  piVar1 = *(int **)(*(int *)(in_ECX + 0x13a) + 4);
  (**(code **)(*piVar1 + 0x14))(piVar1,&local_50);
  iVar2 = GetFont(*(undefined4 *)(param_2 + 4));
  if (param_4 != '\0') {
    local_64 = LStack_74;
    local_70._8_4_ = LStack_78;
    LStack_60 = local_70._0_4_;
    LStack_5c = local_70._4_4_;
    OffsetRect((LPRECT)(local_70 + 8),1,1);
    if (*(int **)(iVar2 + 0x104) == (int *)0x0) {
      CDXUTDialogResourceManager::CreateFont(*(undefined4 *)(param_2 + 4));
    }
    else {
      iVar4 = **(int **)(iVar2 + 0x104);
      iVar3 = FUN_100c7c84();
      uVar5 = (**(code **)(iVar4 + 0x3c))
                        (*(undefined4 *)(iVar2 + 0x104),
                         *(undefined4 *)(*(int *)(in_ECX + 0x13a) + 4),param_1,param_5,local_70 + 8,
                         *(undefined4 *)(param_2 + 8),iVar3 << 0x18);
      if ((int)uVar5 < 0) {
        return uVar5;
      }
    }
  }
  if (*(int *)(iVar2 + 0x104) != 0) {
    if (*(float *)(param_2 + 0x5c) < 1.0) {
      if (*(float *)(param_2 + 0x5c) < 0.0 == (*(float *)(param_2 + 0x5c) == 0.0)) {
        uVar5 = FUN_100c7c84();
      }
      else {
        uVar5 = 0;
      }
    }
    else {
      uVar5 = 0xff;
    }
    if (*(float *)(param_2 + 0x60) < 1.0) {
      if (*(float *)(param_2 + 0x60) < 0.0 == (*(float *)(param_2 + 0x60) == 0.0)) {
        uStack_80 = FUN_100c7c84();
      }
      else {
        uStack_80 = 0;
      }
    }
    else {
      uStack_80 = 0xff;
    }
    if (*(float *)(param_2 + 100) < 1.0) {
      if (*(float *)(param_2 + 100) < 0.0 == (*(float *)(param_2 + 100) == 0.0)) {
        uStack_7c = FUN_100c7c84();
      }
      else {
        uStack_7c = 0;
      }
    }
    else {
      uStack_7c = 0xff;
    }
    if (*(float *)(param_2 + 0x68) < 1.0) {
      if (*(float *)(param_2 + 0x68) < 0.0 == (*(float *)(param_2 + 0x68) == 0.0)) {
        iVar4 = FUN_100c7c84();
      }
      else {
        iVar4 = 0;
      }
    }
    else {
      iVar4 = 0xff;
    }
    uVar5 = (**(code **)(**(int **)(iVar2 + 0x104) + 0x3c))
                      (*(int **)(iVar2 + 0x104),*(undefined4 *)(*(int *)(in_ECX + 0x13a) + 4),
                       param_1,param_5,&LStack_78,*(undefined4 *)(param_2 + 8),
                       ((iVar4 << 8 | uVar5) << 8 | uStack_80) << 8 | uStack_7c);
    return (-1 < (int)uVar5) - 1 & uVar5;
  }
  CDXUTDialogResourceManager::CreateFont(*(undefined4 *)(param_2 + 4));
  return (-1 < (int)uVar5) - 1 & uVar5;
}

/* ---- 1008d030 CDXUTDialog::SetFonts  size=60  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTDialog::SetFonts(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  
  iVar1 = game::GetLargeFontSize();
  uVar2 = game::GetFontWeight();
  iVar5 = iVar1;
  uVar4 = uVar2;
  uVar3 = game::GetFontFace(iVar1,uVar2);
  SetFont(0,uVar3,iVar5,uVar4);
  iVar1 = iVar1 + -2;
  uVar4 = game::GetFontFace(iVar1,uVar2);
  SetFont(1,uVar4,iVar1,uVar2);
  return;
}

/* ---- 1008d070 CDXUTDialog::InitDefaultElements  size=2745  callers=1  [reversed] ----
 * strings: 'sampgui.png'
 */
/* samp-re: reversed */

void CDXUTDialog::InitDefaultElements(void)

{
  int in_ECX;
  tagRECT local_7c;
  undefined1 local_6c [28];
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_18;
  undefined4 local_14;
  
  SetTexture(0,"sampgui.png");
  SetFonts();
  CDXUTElement::SetFont(1,0xffffffff,5);
  SetRect(&local_7c,0x11,0x10d,0xf1,0x11f);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  *(undefined4 *)(in_ECX + 0x192) = 0xc80a0a0a;
  *(undefined4 *)(in_ECX + 0x1ba) = 0xffd2d2d2;
  CDXUTElement::SetFont(1,0xffd2d2d2,4);
  DXUTBlendColor::Blend(0,0x41200000,0x3f333333);
  DXUTBlendColor::Blend(0,0x41200000,0x3f333333);
  CDXUTElement::SetFont(1,0xffffffff,5);
  CDXUTElement::SetFont(1,0xffbebebe,0x44);
  local_24 = 0xc8c8c8c8;
  SetDefaultElement(1,0,local_6c);
  SetRect(&local_7c,0,0,0x88,0x36);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  CDXUTElement::SetFont(0,0xffffffff,5);
  local_50 = 0xc8ffffff;
  local_3c = 0xff95b0d0;
  local_40 = 0xffb92228;
  local_18 = 0xffffffff;
  local_28 = 0xffc8c8c8;
  SetDefaultElement(0,0,local_6c);
  SetRect(&local_7c,0,0,0x88,0x36);
  CDXUTElement::SetTexture(0,&local_7c,0xffffff);
  local_40 = 0xffb92228;
  local_3c = 0x3c505050;
  local_44 = 0xc8ffffff;
  SetDefaultElement(0,1,local_6c);
  SetRect(&local_7c,0,0x36,0x1b,0x51);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  CDXUTElement::SetFont(0,0xffffffff,4);
  local_24 = 0xc8c8c8c8;
  local_50 = 0x96ffffff;
  local_44 = 0xc8ffffff;
  local_3c = 0xffffffff;
  SetDefaultElement(2,0,local_6c);
  SetRect(&local_7c,0x1b,0x36,0x36,0x51);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  SetDefaultElement(2,1,local_6c);
  SetRect(&local_7c,0x36,0x36,0x51,0x51);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  CDXUTElement::SetFont(0,0xffffffff,4);
  local_24 = 0xc8c8c8c8;
  local_50 = 0x96ffffff;
  local_44 = 0xc8ffffff;
  local_3c = 0xffffffff;
  SetDefaultElement(3,0,local_6c);
  SetRect(&local_7c,0x51,0x36,0x6c,0x51);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  SetDefaultElement(3,1,local_6c);
  SetRect(&local_7c,7,0x51,0xf7,0x7b);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  CDXUTElement::SetFont(0,0xffffffff,5);
  local_50 = 0xc8ffffff;
  local_40 = 0xffb92228;
  local_44 = 0xffb92228;
  local_4c = 0x46c8c8c8;
  local_18 = 0xffffffff;
  local_14 = 0xff000000;
  local_24 = 0xc8c8c8c8;
  SetDefaultElement(4,0,local_6c);
  SetRect(&local_7c,0x110,0,0x145,0x31);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  local_50 = 0xc8ffffff;
  local_3c = 0xff969696;
  local_44 = 0xff969696;
  local_4c = 0x46ffffff;
  SetDefaultElement(4,1,local_6c);
  SetRect(&local_7c,7,0x7b,0xf1,0x109);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  CDXUTElement::SetFont(0,0xffffffff,0);
  DXUTBlendColor::Init(0xffb92228,0xc8808080,0);
  SetDefaultElement(4,2,local_6c);
  SetRect(&local_7c,7,0x10a,0xf1,0x121);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  CDXUTElement::SetFont(0,0xffffffff,0);
  DXUTBlendColor::Init(0xffc8c8c8,0xc8808080,0);
  SetDefaultElement(4,3,local_6c);
  SetRect(&local_7c,1,0x122,0x118,0x14b);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  local_50 = 0x96ffffff;
  local_44 = 0xc8ffffff;
  local_4c = 0x46ffffff;
  SetDefaultElement(5,0,local_6c);
  SetRect(&local_7c,0x36,0x36,0x51,0x51);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  DXUTBlendColor::Init(0xffb92228,0xff95b0d0,0);
  local_40 = 0xfff0f0f0;
  local_3c = 0xffb92228;
  local_44 = 0xffdcdcdc;
  SetDefaultElement(5,1,local_6c);
  SetRect(&local_7c,0xf3,0x90,0x109,0x9b);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  DXUTBlendColor::Init(0xffffffff,0xffffffff,0);
  SetDefaultElement(9,0,local_6c);
  SetRect(&local_7c,0xf3,0x7c,0x109,0x90);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  DXUTBlendColor::Init(0xffffffff,0xffffffff,0);
  SetDefaultElement(9,1,local_6c);
  SetRect(&local_7c,0xf3,0x9b,0x109,0xb0);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  DXUTBlendColor::Init(0xffffffff,0xffffffff,0);
  SetDefaultElement(9,2,local_6c);
  SetRect(&local_7c,0x10a,0x7b,0x11e,0xa7);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  DXUTBlendColor::Init(0xffb92228,0xff95b0d0,0);
  SetDefaultElement(9,3,local_6c);
  CDXUTElement::SetFont(0,0xff000000,4);
  SetRect(&local_7c,0xe,0x5a,0xf1,0x71);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  SetDefaultElement(6,0,local_6c);
  SetRect(&local_7c,8,0x52,0xe,0x5a);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  SetDefaultElement(6,1,local_6c);
  SetRect(&local_7c,0xe,0x52,0xf1,0x5a);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  SetDefaultElement(6,2,local_6c);
  SetRect(&local_7c,0xf1,0x52,0xf6,0x5a);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  SetDefaultElement(6,3,local_6c);
  SetRect(&local_7c,8,0x5a,0xe,0x71);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  SetDefaultElement(6,4,local_6c);
  SetRect(&local_7c,0xf1,0x5a,0xf6,0x71);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  SetDefaultElement(6,5,local_6c);
  SetRect(&local_7c,8,0x71,0xe,0x79);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  SetDefaultElement(6,6,local_6c);
  SetRect(&local_7c,0xe,0x71,0xf1,0x79);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  SetDefaultElement(6,7,local_6c);
  SetRect(&local_7c,0xf1,0x71,0xf6,0x79);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  SetDefaultElement(6,8,local_6c);
  CDXUTElement::SetFont(0,0xff000000,4);
  SetRect(&local_7c,0xe,0x5a,0xf1,0x71);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  SetDefaultElement(7,0,local_6c);
  SetRect(&local_7c,8,0x52,0xe,0x5a);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  SetDefaultElement(7,1,local_6c);
  SetRect(&local_7c,0xe,0x52,0xf1,0x5a);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  SetDefaultElement(7,2,local_6c);
  SetRect(&local_7c,0xf1,0x52,0xf6,0x5a);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  SetDefaultElement(7,3,local_6c);
  SetRect(&local_7c,8,0x5a,0xe,0x71);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  SetDefaultElement(7,4,local_6c);
  SetRect(&local_7c,0xf1,0x5a,0xf6,0x71);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  SetDefaultElement(7,5,local_6c);
  SetRect(&local_7c,8,0x71,0xe,0x79);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  SetDefaultElement(7,6,local_6c);
  SetRect(&local_7c,0xe,0x71,0xf1,0x79);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  SetDefaultElement(7,7,local_6c);
  SetRect(&local_7c,0xf1,0x71,0xf6,0x79);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  SetDefaultElement(7,8,local_6c);
  SetRect(&local_7c,0,0,0x88,0x36);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  CDXUTElement::SetFont(0,0xffffffff,5);
  SetDefaultElement(7,9,local_6c);
  SetRect(&local_7c,0xd,0x7c,0xf1,0x109);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  CDXUTElement::SetFont(1,0xffffffff,0x40);
  SetDefaultElement(8,0,local_6c);
  SetRect(&local_7c,0x11,0x10d,0xf1,0x11f);
  CDXUTElement::SetTexture(0,&local_7c,0xffffffff);
  CDXUTElement::SetFont(1,0xffffffff,0x40);
  DXUTBlendColor::Init(0xffb92228,0xc8808080,0);
  SetDefaultElement(8,1,local_6c);
  return;
}

/* ---- 1008db30 CDXUTControl::CDXUTControl  size=80  callers=5  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTControl::CDXUTControl(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = &PTR_ScalarDelete_100eb2e0;
  in_ECX[8] = 0;
  in_ECX[9] = 0;
  in_ECX[10] = 0;
  *(undefined1 *)(in_ECX + 0xf) = 1;
  *(undefined1 *)(in_ECX + 1) = 1;
  in_ECX[0xc] = 0;
  in_ECX[0xb] = 0;
  in_ECX[7] = 0;
  in_ECX[0xe] = 0;
  *(undefined1 *)((int)in_ECX + 5) = 0;
  *(undefined1 *)((int)in_ECX + 6) = 0;
  *(undefined1 *)((int)in_ECX + 7) = 0;
  in_ECX[6] = 0;
  in_ECX[2] = 0;
  in_ECX[3] = 0;
  in_ECX[4] = 0;
  in_ECX[5] = 0;
  *(undefined4 *)((int)in_ECX + 0x3d) = 0;
  *(undefined4 *)((int)in_ECX + 0x41) = 0;
  *(undefined4 *)((int)in_ECX + 0x45) = 0;
  *(undefined4 *)((int)in_ECX + 0x49) = 0;
  return;
}

/* ---- 1008db80 CDXUTControl::OnInit  size=3  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTControl::OnInit(void)

{
  return 0;
}

/* ---- 1008db90 CDXUTControl::Render  size=3  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTControl::Render(void)

{
  return;
}

/* ---- 1008dba0 CDXUTControl::MsgProc  size=5  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined1 CDXUTControl::MsgProc(void)

{
  return 0;
}

/* ---- 1008dbb0 CDXUTControl::HandleKeyboard  size=5  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined1 CDXUTControl::HandleKeyboard(void)

{
  return 0;
}

/* ---- 1008dbc0 CDXUTControl::HandleMouse  size=5  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined1 CDXUTControl::HandleMouse(void)

{
  return 0;
}

/* ---- 1008dbd0 CDXUTControl::CanHaveFocus  size=3  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined1 CDXUTControl::CanHaveFocus(void)

{
  return 0;
}

/* ---- 1008dbe0 CDXUTControl::OnMouseEnter  size=5  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTControl::OnMouseEnter(void)

{
  int in_ECX;
  
  *(undefined1 *)(in_ECX + 5) = 1;
  return;
}

/* ---- 1008dbf0 CDXUTControl::OnMouseLeave  size=5  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTControl::OnMouseLeave(void)

{
  int in_ECX;
  
  *(undefined1 *)(in_ECX + 5) = 0;
  return;
}

/* ---- 1008dc00 CDXUTControl::OnHotkey  size=1  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTControl::OnHotkey(void)

{
  return;
}

/* ---- 1008dc10 CDXUTControl::ContainsPoint  size=23  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTControl::ContainsPoint(LONG param_1,LONG param_2)

{
  POINT pt;
  int in_ECX;
  
  pt.y = param_2;
  pt.x = param_1;
  PtInRect((RECT *)(in_ECX + 0x3d),pt);
  return;
}

/* ---- 1008dc30 CDXUTControl::SetEnabled  size=10  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTControl::SetEnabled(undefined1 param_1)

{
  int in_ECX;
  
  *(undefined1 *)(in_ECX + 0x3c) = param_1;
  return;
}

/* ---- 1008dc40 CDXUTControl::GetEnabled  size=4  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined1 CDXUTControl::GetEnabled(void)

{
  int in_ECX;
  
  return *(undefined1 *)(in_ECX + 0x3c);
}

/* ---- 1008dc50 CDXUTControl::SetVisible  size=10  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTControl::SetVisible(undefined1 param_1)

{
  int in_ECX;
  
  *(undefined1 *)(in_ECX + 4) = param_1;
  return;
}

/* ---- 1008dc60 CDXUTControl::GetVisible  size=4  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined1 CDXUTControl::GetVisible(void)

{
  int in_ECX;
  
  return *(undefined1 *)(in_ECX + 4);
}

/* ---- 1008dc70 CDXUTControl::~CDXUTControl  size=66  callers=7  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTControl::~CDXUTControl(void)

{
  undefined4 *in_ECX;
  int iVar1;
  
  iVar1 = 0;
  *in_ECX = &PTR_ScalarDelete_100eb2e0;
  if (0 < (int)in_ECX[9]) {
    do {
      crt::Delete(*(void **)(in_ECX[8] + iVar1 * 4));
      iVar1 = iVar1 + 1;
    } while (iVar1 < (int)in_ECX[9]);
  }
  ElementArray::SetSize(0);
  ElementArray::SetSize(0);
  return;
}

/* ---- 1008dcc0 CDXUTStatic::CDXUTStatic  size=96  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTStatic::CDXUTStatic(undefined4 param_1)

{
  void *_Memory;
  undefined4 *in_ECX;
  int iVar1;
  undefined4 *puVar2;
  
  CDXUTControl::CDXUTControl(0);
  in_ECX[6] = param_1;
  *in_ECX = &PTR_ScalarDelete_100eb330;
  in_ECX[0xc] = 1;
  puVar2 = (undefined4 *)((int)in_ECX + 0x4d);
  for (iVar1 = 0x41; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  iVar1 = 0;
  if (0 < (int)in_ECX[9]) {
    do {
      _Memory = *(void **)(in_ECX[8] + iVar1 * 4);
      if (_Memory != (void *)0x0) {
        crt::Delete(_Memory);
      }
      iVar1 = iVar1 + 1;
    } while (iVar1 < (int)in_ECX[9]);
  }
  ElementArray::SetSize(0);
  return;
}

/* ---- 1008dd20 CDXUTStatic::ContainsPoint  size=5  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTStatic::ContainsPoint(void)

{
  return 0;
}

/* ---- 1008dd40 CDXUTStatic::Render  size=75  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTStatic::Render(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int in_ECX;
  
  if (*(char *)(in_ECX + 4) != '\0') {
    uVar1 = **(undefined4 **)(in_ECX + 0x20);
    DXUTBlendColor::Blend(*(char *)(in_ECX + 0x3c) == '\0',param_2,0x3f333333);
    CDXUTDialog::DrawText(in_ECX + 0x4d,uVar1,in_ECX + 0x3d,1,0xffffffff);
  }
  return;
}

/* ---- 1008dd90 CDXUTButton::CDXUTButton  size=50  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTButton::CDXUTButton(undefined4 param_1)

{
  undefined4 *in_ECX;
  
  CDXUTStatic::CDXUTStatic(0);
  in_ECX[6] = param_1;
  *in_ECX = &PTR_ScalarDelete_100eb380;
  in_ECX[0xc] = 0;
  *(undefined1 *)((int)in_ECX + 0x151) = 0;
  in_ECX[0xd] = 0;
  return;
}

/* ---- 1008ddd0 CDXUTButton::ContainsPoint  size=23  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTButton::ContainsPoint(LONG param_1,LONG param_2)

{
  POINT pt;
  int in_ECX;
  
  pt.y = param_2;
  pt.x = param_1;
  PtInRect((RECT *)(in_ECX + 0x3d),pt);
  return;
}

/* ---- 1008ddf0 CDXUTButton::CanHaveFocus  size=23  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTButton::CanHaveFocus(void)

{
  int in_ECX;
  
  if ((*(char *)(in_ECX + 4) != '\0') && (*(char *)(in_ECX + 0x3c) != '\0')) {
    return 1;
  }
  return 0;
}

/* ---- 1008de10 CDXUTButton::OnHotkey  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTButton::OnHotkey(void)

{
  undefined4 in_ECX;
  
  CDXUTDialog::RequestFocus(in_ECX);
  CDXUTDialog::SendEvent(0x101,1,in_ECX);
  return;
}

/* ---- 1008de40 CDXUTButton::Render  size=325  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTButton::Render(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int dx;
  int in_ECX;
  int dy;
  int iVar2;
  undefined4 local_14;
  tagRECT local_10;
  
  dx = 0;
  dy = 0;
  iVar2 = 0;
  if (*(char *)(in_ECX + 4) == '\0') {
    iVar2 = 2;
  }
  else if (*(char *)(in_ECX + 0x3c) == '\0') {
    iVar2 = 1;
  }
  else if (*(char *)(in_ECX + 0x151) == '\0') {
    if (*(char *)(in_ECX + 5) == '\0') {
      if (*(char *)(in_ECX + 6) != '\0') {
        iVar2 = 3;
      }
    }
    else {
      iVar2 = 4;
      dx = -1;
      dy = -2;
    }
  }
  else {
    iVar2 = 5;
    dx = 1;
    dy = 2;
  }
  uVar1 = **(undefined4 **)(in_ECX + 0x20);
  local_14 = 0;
  if (iVar2 != 5) {
    local_14 = 0x3f4ccccd;
  }
  local_10.left = *(LONG *)(in_ECX + 0x3d);
  local_10.top = *(LONG *)(in_ECX + 0x41);
  local_10.right = *(LONG *)(in_ECX + 0x45);
  local_10.bottom = *(LONG *)(in_ECX + 0x49);
  OffsetRect(&local_10,dx,dy);
  DXUTBlendColor::Blend(iVar2,param_2,local_14);
  DXUTBlendColor::Blend(iVar2,param_2,local_14);
  CDXUTDialog::DrawSprite(uVar1,&local_10);
  CDXUTDialog::DrawText(in_ECX + 0x4d,uVar1,&local_10,0,0xffffffff);
  uVar1 = *(undefined4 *)(*(int *)(in_ECX + 0x20) + 4);
  DXUTBlendColor::Blend(iVar2,param_2,local_14);
  DXUTBlendColor::Blend(iVar2,param_2,local_14);
  CDXUTDialog::DrawSprite(uVar1,&local_10);
  CDXUTDialog::DrawText(in_ECX + 0x4d,uVar1,&local_10,0,0xffffffff);
  return;
}

/* ---- 1008dfc0 FUN_1008dfc0  size=35  callers=0  [library] ----
 */
void FUN_1008dfc0(void)

{
  int *in_ECX;
  
  CDXUTDialog::RequestFocus(in_ECX);
  (**(code **)(*in_ECX + 0x50))(*(char *)((int)in_ECX + 0x152) == '\0',1);
  return;
}

/* ---- 1008e120 FUN_1008e120  size=27  callers=0  [library] ----
 */
void FUN_1008e120(void)

{
  int *in_ECX;
  
  CDXUTDialog::RequestFocus(in_ECX);
  (**(code **)(*in_ECX + 0x54))(1,1,1);
  return;
}

/* ---- 1008e140 FUN_1008e140  size=1033  callers=0  [library] ----
 */
void FUN_1008e140(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int in_ECX;
  int iVar7;
  undefined4 uVar8;
  int iVar9;
  int iVar10;
  int iStack_30;
  undefined4 uStack_2c;
  tagRECT tStack_20;
  tagRECT tStack_10;
  
  uVar8 = 0;
  if (*(char *)(in_ECX + 0x214) == '\0') {
    uVar8 = 2;
  }
  iVar1 = *(int *)(*(int *)(in_ECX + 0x20) + 8);
  if (DAT_10143954 == '\0') {
    iVar2 = *(int *)(*(int *)(*(int *)(*(int *)(*(int *)(in_ECX + 0x18) + 0x13a) + 0x14) +
                             *(int *)(iVar1 + 4) * 4) + 0x108);
    iVar6 = *(int *)(in_ECX + 0x251) - *(int *)(in_ECX + 0x249);
    if (iVar2 != 0) {
      iVar6 = iVar6 / iVar2;
    }
    *(int *)(in_ECX + 0x1f0) = iVar6;
    CDXUTScrollBar::Cap();
    CDXUTScrollBar::UpdateThumbRect();
    DAT_10143954 = '\x01';
  }
  if (*(char *)(in_ECX + 0x214) != '\0') {
    (**(code **)(*(int *)(in_ECX + 0x15e) + 0xc))(param_1,param_2);
  }
  DXUTBlendColor::Blend(uVar8,param_2,0x3f333333);
  DXUTBlendColor::Blend(uVar8,param_2,0x3f333333);
  CDXUTDialog::DrawSprite(iVar1,in_ECX + 0x235);
  iVar2 = *(int *)(*(int *)(in_ECX + 0x20) + 0xc);
  *(undefined4 *)(iVar2 + 0x34) = *(undefined4 *)(iVar1 + 0x34);
  *(undefined4 *)(iVar2 + 0x38) = *(undefined4 *)(iVar1 + 0x38);
  *(undefined4 *)(iVar2 + 0x3c) = *(undefined4 *)(iVar1 + 0x3c);
  *(undefined4 *)(iVar2 + 0x40) = *(undefined4 *)(iVar1 + 0x40);
  uVar3 = *(uint *)(iVar2 + 0x44);
  tStack_20.left = (LONG)((float)(uVar3 >> 0x10 & 0xff) * 0.003921569);
  tStack_20.top = (LONG)((float)(uVar3 >> 8 & 0xff) * 0.003921569);
  *(LONG *)(iVar2 + 0x5c) = tStack_20.left;
  tStack_20.right = (LONG)((float)(uVar3 & 0xff) * 0.003921569);
  *(LONG *)(iVar2 + 0x60) = tStack_20.top;
  *(LONG *)(iVar2 + 100) = tStack_20.right;
  tStack_20.bottom = (LONG)((float)(uVar3 >> 0x18) * 0.003921569);
  *(LONG *)(iVar2 + 0x68) = tStack_20.bottom;
  iVar6 = CDXUTDialog::GetFont(*(undefined4 *)(iVar1 + 4));
  if (iVar6 != 0) {
    param_1 = *(int *)(in_ECX + 0x249);
    iVar9 = *(int *)(in_ECX + 0x251) - param_1;
    iVar7 = *(int *)(in_ECX + 0x1ec);
    if (iVar7 < *(int *)(in_ECX + 0x259)) {
      do {
        iVar4 = *(int *)(*(int *)(in_ECX + 0x255) + iVar7 * 4);
        iVar9 = iVar9 - *(int *)(iVar6 + 0x108);
        if (iVar9 < 0) {
          *(undefined1 *)(iVar4 + 0x114) = 0;
        }
        else {
          SetRect((LPRECT)(iVar4 + 0x104),*(int *)(in_ECX + 0x245),param_1,*(int *)(in_ECX + 0x24d),
                  *(int *)(iVar6 + 0x108) + param_1);
          param_1 = param_1 + *(int *)(iVar6 + 0x108);
          *(undefined1 *)(iVar4 + 0x114) = 1;
          if (*(char *)(in_ECX + 0x214) != '\0') {
            iVar10 = iVar1;
            if (iVar7 == *(int *)(in_ECX + 0x156)) {
              SetRect(&tStack_20,*(int *)(in_ECX + 0x235),*(int *)(iVar4 + 0x108) + -2,
                      *(int *)(in_ECX + 0x23d),*(int *)(iVar4 + 0x110) + 2);
              CDXUTDialog::DrawSprite(iVar2,&tStack_20);
              iVar10 = iVar2;
            }
            CDXUTDialog::DrawText(iVar4,iVar10,(LPRECT)(iVar4 + 0x104),0,0xffffffff);
          }
        }
        iVar7 = iVar7 + 1;
      } while (iVar7 < *(int *)(in_ECX + 0x259));
    }
  }
  uVar8 = 0;
  iStack_30 = 0;
  param_1 = 0;
  if (*(char *)(in_ECX + 4) == '\0') {
    uVar8 = 2;
  }
  else if (*(char *)(in_ECX + 0x3c) == '\0') {
    uVar8 = 1;
  }
  else {
    if (*(char *)(in_ECX + 0x151) != '\0') {
      uVar8 = 5;
      iStack_30 = 1;
      param_1 = 2;
      uStack_2c = 0;
      goto LAB_1008e402;
    }
    if (*(char *)(in_ECX + 5) == '\0') {
      if (*(char *)(in_ECX + 6) != '\0') {
        uVar8 = 3;
      }
    }
    else {
      uVar8 = 4;
      iStack_30 = -1;
      param_1 = -2;
    }
  }
  uStack_2c = 0x3f4ccccd;
LAB_1008e402:
  uVar5 = *(undefined4 *)(*(int *)(in_ECX + 0x20) + 4);
  DXUTBlendColor::Blend(uVar8,param_2,uStack_2c);
  tStack_10.left = *(LONG *)(in_ECX + 0x225);
  tStack_10.top = *(LONG *)(in_ECX + 0x229);
  tStack_10.right = *(LONG *)(in_ECX + 0x22d);
  tStack_10.bottom = *(LONG *)(in_ECX + 0x231);
  OffsetRect(&tStack_10,iStack_30,param_1);
  CDXUTDialog::DrawSprite(uVar5,&tStack_10);
  if (*(char *)(in_ECX + 0x214) != '\0') {
    uVar8 = 5;
  }
  uVar5 = **(undefined4 **)(in_ECX + 0x20);
  DXUTBlendColor::Blend(uVar8,param_2,uStack_2c);
  DXUTBlendColor::Blend(uVar8,param_2,uStack_2c);
  CDXUTDialog::DrawSprite(uVar5,in_ECX + 0x215);
  iVar1 = *(int *)(in_ECX + 0x152);
  if (((-1 < iVar1) && (iVar1 < *(int *)(in_ECX + 0x259))) &&
     (iVar1 = *(int *)(*(int *)(in_ECX + 0x255) + iVar1 * 4), iVar1 != 0)) {
    CDXUTDialog::DrawText(iVar1,uVar5,in_ECX + 0x215,0,0xffffffff);
  }
  return;
}

/* ---- 1008e550 CDXUTSlider::CDXUTSlider  size=65  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTSlider::CDXUTSlider(undefined4 param_1)

{
  undefined4 *in_ECX;
  
  CDXUTControl::CDXUTControl(0);
  in_ECX[6] = param_1;
  *in_ECX = &PTR_ScalarDelete_100eb480;
  in_ECX[0xc] = 5;
  *(undefined4 *)((int)in_ECX + 0x51) = 0;
  *(undefined4 *)((int)in_ECX + 0x55) = 100;
  *(undefined4 *)((int)in_ECX + 0x4d) = 0x32;
  *(undefined1 *)((int)in_ECX + 0x65) = 0;
  *(undefined1 *)((int)in_ECX + 0x76) = 0;
  return;
}

/* ---- 1008e5a0 CDXUTSlider::CanHaveFocus  size=23  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTSlider::CanHaveFocus(void)

{
  int in_ECX;
  
  if ((*(char *)(in_ECX + 4) != '\0') && (*(char *)(in_ECX + 0x3c) != '\0')) {
    return 1;
  }
  return 0;
}

/* ---- 1008e5c0 CDXUTScrollBar::CDXUTScrollBar  size=166  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTScrollBar::CDXUTScrollBar(undefined4 param_1)

{
  undefined4 *in_ECX;
  
  CDXUTControl::CDXUTControl(0);
  *in_ECX = &PTR_ScalarDelete_100eb4d0;
  in_ECX[0xc] = 9;
  in_ECX[6] = param_1;
  *(undefined1 *)((int)in_ECX + 0x4d) = 1;
  SetRect((LPRECT)((int)in_ECX + 0x4e),0,0,0,0);
  SetRect((LPRECT)((int)in_ECX + 0x5e),0,0,0,0);
  SetRect((LPRECT)((int)in_ECX + 0x6e),0,0,0,0);
  SetRect((LPRECT)((int)in_ECX + 0x7e),0,0,0,0);
  *(undefined8 *)((int)in_ECX + 0xaa) = 0;
  *(undefined4 *)((int)in_ECX + 0x8e) = 0;
  *(undefined4 *)((int)in_ECX + 0x92) = 1;
  *(undefined4 *)((int)in_ECX + 0x96) = 0;
  *(undefined4 *)((int)in_ECX + 0x9a) = 1;
  *(undefined4 *)((int)in_ECX + 0xa6) = 0;
  return;
}

/* ---- 1008e670 CDXUTScrollBar::~CDXUTScrollBar  size=11  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTScrollBar::~CDXUTScrollBar(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = &PTR_ScalarDelete_100eb4d0;
  CDXUTControl::~CDXUTControl();
  return;
}

/* ---- 1008e680 CDXUTListBox::CDXUTListBox  size=144  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTListBox::CDXUTListBox(undefined4 param_1)

{
  undefined4 *in_ECX;
  
  CDXUTControl::CDXUTControl(0);
  *in_ECX = &PTR_ScalarDelete_100eb520;
  CDXUTScrollBar::CDXUTScrollBar(param_1);
  in_ECX[0x53] = 0;
  in_ECX[0x54] = 0;
  in_ECX[0x55] = 0;
  in_ECX[6] = param_1;
  *(undefined4 *)((int)in_ECX + 0x13f) = 0;
  *(undefined4 *)((int)in_ECX + 0x147) = 0;
  *(undefined1 *)((int)in_ECX + 0x14b) = 0;
  *(undefined4 *)((int)in_ECX + 0x13b) = 0;
  *(undefined4 *)((int)in_ECX + 0x4d) = 0;
  in_ECX[0xc] = 8;
  *(undefined4 *)((int)in_ECX + 0x12f) = 0x10;
  *(undefined4 *)((int)in_ECX + 0x143) = 0xffffffff;
  *(undefined4 *)((int)in_ECX + 0x133) = 6;
  *(undefined4 *)((int)in_ECX + 0x137) = 5;
  *(undefined4 *)((int)in_ECX + 0x51) = 0;
  *(undefined4 *)((int)in_ECX + 0x55) = 0;
  *(undefined4 *)((int)in_ECX + 0x59) = 0;
  return;
}

/* ---- 1008e710 CDXUTListBox::CanHaveFocus  size=23  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTListBox::CanHaveFocus(void)

{
  int in_ECX;
  
  if ((*(char *)(in_ECX + 4) != '\0') && (*(char *)(in_ECX + 0x3c) != '\0')) {
    return 1;
  }
  return 0;
}

/* ---- 1008e730 CDXUTListBox::OnInit  size=13  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTListBox::OnInit(void)

{
  int in_ECX;
  
  CDXUTDialog::InitControl(in_ECX + 0x5d);
  return;
}

/* ---- 1008e740 CDXUTListBox::~CDXUTListBox  size=43  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTListBox::~CDXUTListBox(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = &PTR_ScalarDelete_100eb520;
  RemoveAllItems();
  ListItemArray::SetSize(0);
  CDXUTScrollBar::~CDXUTScrollBar();
  CDXUTControl::~CDXUTControl();
  return;
}

/* ---- 1008e770 CDXUTListBox::Render  size=1001  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTListBox::Render(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  int in_ECX;
  char cVar5;
  int iVar6;
  int *piVar7;
  int iVar8;
  int local_38;
  tagRECT local_30;
  float local_20;
  float local_1c;
  float local_18;
  float local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  int local_4;
  
  if (*(char *)(in_ECX + 4) != '\0') {
    iVar1 = **(int **)(in_ECX + 0x20);
    DXUTBlendColor::Blend(0,param_2,0x3f333333);
    DXUTBlendColor::Blend(0,param_2,0x3f333333);
    uVar2 = *(undefined4 *)(*(int *)(in_ECX + 0x20) + 4);
    DXUTBlendColor::Blend(0,param_2,0x3f333333);
    DXUTBlendColor::Blend(0,param_2,0x3f333333);
    CDXUTDialog::DrawSprite(iVar1,in_ECX + 0x3d);
    if (0 < *(int *)(in_ECX + 0x150)) {
      local_30.left = *(int *)(in_ECX + 0x10f);
      iVar8 = *(int *)(in_ECX + 0x113);
      local_30.right = *(LONG *)(in_ECX + 0x117);
      local_30.bottom = *(LONG *)(in_ECX + 0x11b);
      local_10 = *(undefined4 *)(in_ECX + 0x11f);
      local_c = *(int *)(in_ECX + 0x123);
      local_8 = *(undefined4 *)(in_ECX + 0x127);
      local_4 = *(int *)(in_ECX + 299);
      local_30.top = iVar8;
      iVar3 = CDXUTDialog::GetFont(*(undefined4 *)(iVar1 + 4));
      local_30.bottom = *(int *)(iVar3 + 0x108) + iVar8;
      *(LONG *)(in_ECX + 0x13b) = local_30.bottom - iVar8;
      if (*(int *)(in_ECX + 0xeb) < 0) {
        *(undefined4 *)(in_ECX + 0xeb) = 0;
        CDXUTScrollBar::Cap();
        CDXUTScrollBar::UpdateThumbRect();
      }
      if (g_10143955 == '\0') {
        if (*(int *)(in_ECX + 0x13b) == 0) {
          *(int *)(in_ECX + 0xef) = *(int *)(in_ECX + 0x11b) - *(int *)(in_ECX + 0x113);
        }
        else {
          *(int *)(in_ECX + 0xef) =
               (*(int *)(in_ECX + 0x11b) - *(int *)(in_ECX + 0x113)) / *(int *)(in_ECX + 0x13b);
        }
        CDXUTScrollBar::Cap();
        CDXUTScrollBar::UpdateThumbRect();
        g_10143955 = '\x01';
      }
      local_30.right = *(LONG *)(in_ECX + 0x117);
      iVar8 = *(int *)(in_ECX + 0xeb);
      if (iVar8 < *(int *)(in_ECX + 0x150)) {
        do {
          if (*(int *)(in_ECX + 0x11b) < local_30.bottom) break;
          iVar3 = *(int *)(*(int *)(in_ECX + 0x14c) + iVar8 * 4);
          cVar5 = '\0';
          uVar4 = *(uint *)(in_ECX + 0x13f) & 1;
          if ((uVar4 == 0) && (iVar8 == *(int *)(in_ECX + 0x143))) {
LAB_1008e967:
            cVar5 = '\x01';
          }
          else if (uVar4 != 0) {
            if (*(char *)(in_ECX + 0x14b) == '\0') {
LAB_1008e95d:
              if (*(char *)(iVar3 + 0x298) != '\0') goto LAB_1008e967;
            }
            else {
              if (iVar8 < *(int *)(in_ECX + 0x143)) {
LAB_1008e948:
                iVar6 = *(int *)(in_ECX + 0x147);
                if (iVar8 <= iVar6) goto LAB_1008e95d;
              }
              else {
                iVar6 = *(int *)(in_ECX + 0x147);
                if (iVar6 <= iVar8) {
                  if (*(int *)(in_ECX + 0x143) < iVar8) goto LAB_1008e95d;
                  goto LAB_1008e948;
                }
              }
              cVar5 = *(char *)(*(int *)(*(int *)(in_ECX + 0x14c) + iVar6 * 4) + 0x298);
            }
          }
          if ((*(char *)(iVar3 + 0x29d) == '\0') && (cVar5 != '\0')) {
            local_4 = local_30.bottom;
            local_c = local_30.top;
            CDXUTDialog::DrawSprite(uVar2,&local_10);
            CDXUTDialog::DrawText(iVar3,uVar2,&local_30,0,0xffffffff);
            if (0 < *(int *)(in_ECX + 0x4d)) {
              iVar6 = 0;
              local_38 = local_30.left;
              if (0 < *(int *)(in_ECX + 0x4d)) {
                iVar3 = iVar3 + 0x101;
                piVar7 = (int *)(in_ECX + 0x51);
                do {
                  local_30.left = local_30.left + *piVar7;
                  CDXUTDialog::DrawText(iVar3,uVar2,&local_30,0,0xffffffff);
                  iVar6 = iVar6 + 1;
                  piVar7 = piVar7 + 1;
                  iVar3 = iVar3 + 0x81;
                } while (iVar6 < *(int *)(in_ECX + 0x4d));
              }
LAB_1008eb18:
              local_30.left = local_38;
            }
          }
          else {
            uVar4 = *(uint *)(iVar3 + 0x299);
            if (uVar4 != 0) {
              local_20 = (float)(uVar4 >> 0x10 & 0xff) * 0.003921569;
              local_1c = (float)(uVar4 >> 8 & 0xff) * 0.003921569;
              *(float *)(iVar1 + 0x5c) = local_20;
              local_18 = (float)(uVar4 & 0xff) * 0.003921569;
              *(float *)(iVar1 + 0x60) = local_1c;
              *(float *)(iVar1 + 100) = local_18;
              local_14 = (float)(uVar4 >> 0x18) * 0.003921569;
              *(float *)(iVar1 + 0x68) = local_14;
            }
            CDXUTDialog::DrawText(iVar3,iVar1,&local_30,0,0xffffffff);
            if (0 < *(int *)(in_ECX + 0x4d)) {
              iVar6 = 0;
              local_38 = local_30.left;
              if (0 < *(int *)(in_ECX + 0x4d)) {
                iVar3 = iVar3 + 0x101;
                piVar7 = (int *)(in_ECX + 0x51);
                do {
                  local_30.left = local_30.left + *piVar7;
                  CDXUTDialog::DrawText(iVar3,iVar1,&local_30,0,0xffffffff);
                  iVar6 = iVar6 + 1;
                  piVar7 = piVar7 + 1;
                  iVar3 = iVar3 + 0x81;
                } while (iVar6 < *(int *)(in_ECX + 0x4d));
              }
              goto LAB_1008eb18;
            }
          }
          OffsetRect(&local_30,0,*(int *)(in_ECX + 0x13b));
          iVar8 = iVar8 + 1;
        } while (iVar8 < *(int *)(in_ECX + 0x150));
      }
    }
    (**(code **)(*(int *)(in_ECX + 0x5d) + 0xc))(param_1,param_2);
  }
  return;
}

/* ---- 1008eb70 CDXUTEditBox::CDXUTEditBox  size=256  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTEditBox::CDXUTEditBox(undefined4 param_1)

{
  float fVar1;
  UINT UVar2;
  undefined4 *in_ECX;
  float10 fVar3;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e44c3;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  CDXUTControl::CDXUTControl(0);
  local_4 = 0;
  *in_ECX = &PTR_ScalarDelete_100eb570;
  CUniBuffer::CUniBuffer(1);
  local_4 = CONCAT31(local_4._1_3_,1);
  in_ECX[0xc] = 6;
  in_ECX[6] = param_1;
  in_ECX[0x18] = 5;
  in_ECX[0x19] = 4;
  *(undefined1 *)(in_ECX + 0x46) = 1;
  UVar2 = GetCaretBlinkTime();
  fVar1 = (float)(int)UVar2;
  if ((int)UVar2 < 0) {
    fVar1 = fVar1 + 4.2949673e+09;
  }
  *(double *)(in_ECX + 0x42) = (double)(fVar1 * 0.001);
  DXUTGetGlobalTimer();
  fVar3 = (float10)CDXUTTimer::GetAbsoluteTime();
  *(double *)(in_ECX + 0x44) = (double)fVar3;
  g_10141554 = 0;
  *(undefined4 *)((int)in_ECX + 0x122) = 0;
  *(undefined4 *)((int)in_ECX + 0x11e) = 0;
  *(undefined4 *)((int)in_ECX + 0x119) = 0;
  *(undefined1 *)((int)in_ECX + 0x137) = 0;
  *(undefined1 *)((int)in_ECX + 0x126) = 0;
  *(undefined4 *)((int)in_ECX + 0x127) = 0xff101010;
  *(undefined4 *)((int)in_ECX + 299) = 0xffffffff;
  *(undefined4 *)((int)in_ECX + 0x12f) = 0xff28325c;
  *(undefined4 *)((int)in_ECX + 0x133) = 0xff000000;
  *(undefined1 *)((int)in_ECX + 0x11d) = 1;
  ExceptionList = local_c;
  return;
}

/* ---- 1008ec70 CDXUTEditBox::CanHaveFocus  size=23  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTEditBox::CanHaveFocus(void)

{
  int in_ECX;
  
  if ((*(char *)(in_ECX + 4) != '\0') && (*(char *)(in_ECX + 0x3c) != '\0')) {
    return 1;
  }
  return 0;
}

/* ---- 1008ec90 CDXUTEditBox::SetTextColor  size=13  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTEditBox::SetTextColor(undefined4 param_1)

{
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 0x127) = param_1;
  return;
}

/* ---- 1008eca0 CDXUTEditBox::~CDXUTEditBox  size=74  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTEditBox::~CDXUTEditBox(void)

{
  undefined4 *in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e44d8;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  *in_ECX = &PTR_ScalarDelete_100eb570;
  local_4 = 0;
  CUniBuffer::~CUniBuffer();
  CDXUTControl::~CDXUTControl();
  ExceptionList = local_c;
  return;
}

/* ---- 1008ecf0 CDXUTEditBox::Render  size=1246  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTEditBox::Render(undefined4 param_1,uint param_2)

{
  int *piVar1;
  uint uVar2;
  undefined4 uVar3;
  int in_ECX;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  tagRECT *ptVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  int local_2c;
  int local_28;
  int local_24;
  float local_20;
  float local_1c;
  float local_18;
  float local_14;
  tagRECT local_10;
  
  if (*(char *)(in_ECX + 4) == '\0') {
    return;
  }
  iVar6 = 0;
  local_28 = 0;
  local_2c = 0;
  if (**(int **)(in_ECX + 0x20) != 0) {
    uVar3 = CDXUTDialog::GetFont(*(undefined4 *)(**(int **)(in_ECX + 0x20) + 4));
    *(undefined4 *)(in_ECX + 0x56) = uVar3;
    PlaceCaret(*(undefined4 *)(in_ECX + 0x119));
  }
  iVar5 = in_ECX + 0x78;
  do {
    uVar3 = *(undefined4 *)(iVar6 + *(int *)(in_ECX + 0x20));
    DXUTBlendColor::Blend(0,param_2,0x3f333333);
    CDXUTDialog::DrawSprite(uVar3,iVar5);
    iVar6 = iVar6 + 4;
    iVar5 = iVar5 + 0x10;
  } while (iVar6 < 0x24);
  piVar1 = (int *)(in_ECX + 0x4d);
  CUniBuffer::CPtoX(*(undefined4 *)(in_ECX + 0x122),0,&local_24);
  CUniBuffer::CPtoX(*(undefined4 *)(in_ECX + 0x119),0,&local_2c);
  if (*(int *)(in_ECX + 0x119) == *(int *)(in_ECX + 0x11e)) {
    local_28 = local_2c;
  }
  else {
    CUniBuffer::CPtoX(*(int *)(in_ECX + 0x11e),0,&local_28);
  }
  if (*(int *)(in_ECX + 0x119) != *(int *)(in_ECX + 0x11e)) {
    iVar6 = local_28;
    iVar5 = local_2c;
    if (local_28 < local_2c) {
      iVar6 = local_2c;
      iVar5 = local_28;
    }
    SetRect(&local_10,iVar5,*(int *)(in_ECX + 0x6c),iVar6,*(int *)(in_ECX + 0x74));
    OffsetRect(&local_10,*(int *)(in_ECX + 0x68) - local_24,0);
    IntersectRect(&local_10,(RECT *)(in_ECX + 0x68),&local_10);
    CDXUTDialog::DrawRect(&local_10,*(undefined4 *)(in_ECX + 0x12f));
  }
  uVar2 = *(uint *)(in_ECX + 0x127);
  if (*(char *)(in_ECX + 0x126) == '\0') {
    local_20 = (float)(uVar2 >> 0x10 & 0xff) * 0.003921569;
    local_1c = (float)(uVar2 >> 8 & 0xff) * 0.003921569;
    param_2 = uVar2 >> 0x18;
    iVar6 = **(int **)(in_ECX + 0x20);
    local_18 = (float)(uVar2 & 0xff) * 0.003921569;
    *(float *)(iVar6 + 0x5c) = local_20;
    *(float *)(iVar6 + 0x60) = local_1c;
    *(float *)(iVar6 + 100) = local_18;
    local_14 = (float)param_2 * 0.003921569;
    *(float *)(iVar6 + 0x68) = local_14;
    CDXUTDialog::DrawTextWide
              (*piVar1 + *(int *)(in_ECX + 0x122) * 2,**(undefined4 **)(in_ECX + 0x20),in_ECX + 0x68
               ,0,0xffffffff);
    iVar5 = *(int *)(in_ECX + 0x119);
    iVar6 = *(int *)(in_ECX + 0x11e);
    if (iVar6 == iVar5) goto LAB_1008f150;
    iVar4 = iVar6;
    if (iVar5 <= iVar6) {
      iVar4 = iVar5;
    }
    iVar7 = *(int *)(in_ECX + 0x122);
    if (((*(int *)(in_ECX + 0x122) <= iVar4) && (iVar7 = iVar5, iVar4 = iVar6, iVar6 < iVar5)) ||
       (iVar4 = iVar7, iVar6 <= iVar5)) {
      iVar6 = iVar5;
    }
    uVar2 = *(uint *)(in_ECX + 299);
    local_20 = (float)(uVar2 >> 0x10 & 0xff) * 0.003921569;
    param_2 = uVar2 >> 0x18;
    local_1c = (float)(uVar2 >> 8 & 0xff) * 0.003921569;
    iVar5 = **(int **)(in_ECX + 0x20);
    local_18 = (float)(uVar2 & 0xff) * 0.003921569;
    *(float *)(iVar5 + 0x5c) = local_20;
    *(float *)(iVar5 + 0x60) = local_1c;
    *(float *)(iVar5 + 100) = local_18;
    local_14 = (float)param_2 * 0.003921569;
    iVar6 = iVar6 - iVar4;
    uVar9 = 0;
    *(float *)(iVar5 + 0x68) = local_14;
    uVar3 = **(undefined4 **)(in_ECX + 0x20);
    ptVar8 = &local_10;
    iVar5 = *piVar1 + iVar4 * 2;
  }
  else {
    local_20 = (float)(uVar2 >> 0x10 & 0xff) * 0.003921569;
    local_1c = (float)(uVar2 >> 8 & 0xff) * 0.003921569;
    param_2 = uVar2 >> 0x18;
    uVar11 = 0xffffffff;
    uVar10 = 0;
    iVar5 = **(int **)(in_ECX + 0x20);
    local_18 = (float)(uVar2 & 0xff) * 0.003921569;
    *(float *)(iVar5 + 0x5c) = local_20;
    *(float *)(iVar5 + 0x60) = local_1c;
    *(float *)(iVar5 + 100) = local_18;
    iVar6 = in_ECX + 0x68;
    local_14 = (float)param_2 * 0.003921569;
    *(float *)(iVar5 + 0x68) = local_14;
    uVar3 = **(undefined4 **)(in_ECX + 0x20);
    uVar9 = PasswordMask(*piVar1 + *(int *)(in_ECX + 0x122) * 2,uVar3,iVar6,0,0xffffffff);
    CDXUTDialog::DrawTextWide(uVar9,uVar3,iVar6,uVar10,uVar11);
    iVar5 = *(int *)(in_ECX + 0x119);
    iVar6 = *(int *)(in_ECX + 0x11e);
    if (iVar6 == iVar5) goto LAB_1008f150;
    iVar4 = iVar6;
    if (iVar5 <= iVar6) {
      iVar4 = iVar5;
    }
    iVar7 = *(int *)(in_ECX + 0x122);
    if (((*(int *)(in_ECX + 0x122) <= iVar4) && (iVar7 = iVar5, iVar4 = iVar6, iVar6 < iVar5)) ||
       (iVar4 = iVar7, iVar6 <= iVar5)) {
      iVar6 = iVar5;
    }
    uVar2 = *(uint *)(in_ECX + 299);
    local_20 = (float)(uVar2 >> 0x10 & 0xff) * 0.003921569;
    param_2 = uVar2 >> 0x18;
    local_1c = (float)(uVar2 >> 8 & 0xff) * 0.003921569;
    iVar6 = iVar6 - iVar4;
    uVar9 = 0;
    ptVar8 = &local_10;
    iVar5 = **(int **)(in_ECX + 0x20);
    local_18 = (float)(uVar2 & 0xff) * 0.003921569;
    *(float *)(iVar5 + 0x5c) = local_20;
    *(float *)(iVar5 + 0x60) = local_1c;
    *(float *)(iVar5 + 100) = local_18;
    local_14 = (float)param_2 * 0.003921569;
    *(float *)(iVar5 + 0x68) = local_14;
    uVar3 = **(undefined4 **)(in_ECX + 0x20);
    iVar5 = PasswordMask(*piVar1 + iVar4 * 2,uVar3,ptVar8,0,iVar6);
  }
  CDXUTDialog::DrawTextWide(iVar5,uVar3,ptVar8,uVar9,iVar6);
LAB_1008f150:
  if ((*(char *)(in_ECX + 4) != '\0') && (*(char *)(in_ECX + 0x3c) != '\0')) {
    iVar6 = (*(int *)(in_ECX + 0x68) - local_24) + local_2c;
    local_1c = *(float *)(in_ECX + 0x6c);
    local_20 = (float)(iVar6 + -1);
    local_18 = (float)(iVar6 + 1);
    local_14 = *(float *)(in_ECX + 0x74);
    if (*(char *)(in_ECX + 0x11d) == '\0') {
      CUniBuffer::CPtoX(*(undefined4 *)(in_ECX + 0x119),1,&param_2);
      local_18 = (float)((*(int *)(in_ECX + 0x68) - local_24) + param_2);
    }
    CDXUTDialog::DrawRect(&local_20,*(undefined4 *)(in_ECX + 0x133));
  }
  return;
}

/* ---- 1008f1e0 CDXUTIMEEditBox::CDXUTIMEEditBox  size=256  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTIMEEditBox::CDXUTIMEEditBox(undefined4 param_1)

{
  undefined4 *in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e44f8;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  CDXUTEditBox::CDXUTEditBox(0);
  local_4 = 0;
  *in_ECX = &PTR_ScalarDelete_100eb5c0;
  Initialize();
  in_ECX[6] = param_1;
  in_ECX[0xc] = 7;
  g_10141570 = 0;
  in_ECX[0x4f] = 0xf0000000;
  in_ECX[0x53] = 0xf0000000;
  in_ECX[0x57] = 0xf0000000;
  in_ECX[0x5a] = 0xff969696;
  in_ECX[0x5c] = 0xff969696;
  in_ECX[0x54] = 0xffffffff;
  in_ECX[0x58] = 0xffffffff;
  in_ECX[0x59] = 0xffffffff;
  in_ECX[0x5e] = 0xffffffff;
  in_ECX[0x5f] = 0xffffffff;
  in_ECX[0x60] = 0;
  in_ECX[0x4e] = 0xf0ffffff;
  in_ECX[0x50] = 0xffff0000;
  in_ECX[0x51] = 0xf0505050;
  in_ECX[0x52] = 0xffc8c8c8;
  in_ECX[0x55] = 0xf09e9e9e;
  in_ECX[0x56] = 0xffc8c8ff;
  in_ECX[0x5b] = 0xffffff00;
  in_ECX[0x5d] = 0xffc8c8ff;
  ExceptionList = local_c;
  return;
}

/* ---- 1008f2e0 CDXUTIMEEditBox::~CDXUTIMEEditBox  size=11  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTIMEEditBox::~CDXUTIMEEditBox(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = &PTR_ScalarDelete_100eb5c0;
  CDXUTEditBox::~CDXUTEditBox();
  return;
}

/* ---- 1008f2f0 CDXUTIMEEditBox::RenderCandidateReadingWindow  size=1551  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CDXUTIMEEditBox::RenderCandidateReadingWindow
               (undefined4 param_1,undefined4 param_2,uint param_3)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int in_ECX;
  int yTop;
  uint uVar5;
  short *psVar6;
  undefined4 *puVar7;
  uint uVar8;
  undefined2 *puVar9;
  undefined4 uVar10;
  int local_54;
  int local_4c;
  uint local_48;
  undefined4 local_44;
  uint local_40;
  int local_3c;
  undefined1 local_38 [4];
  undefined1 local_34 [4];
  tagRECT local_30;
  float local_20;
  float local_1c;
  float local_18;
  float local_14;
  float local_10;
  float local_c;
  float local_8;
  float local_4;
  
  cVar1 = (char)param_3;
  uVar2 = (-(uint)((char)param_3 != '\0') & 0xfffffffa) + 10;
  CUniBuffer::CPtoX(*(undefined4 *)(in_ECX + 0x119),0,local_38);
  CUniBuffer::CPtoX(*(undefined4 *)(in_ECX + 0x122),0,local_34);
  if (cVar1 == '\0') {
    local_48 = *(uint *)(in_ECX + 0x148);
    local_3c = *(int *)(in_ECX + 0x14c);
    uVar5 = *(uint *)(in_ECX + 0x150);
    local_44 = *(undefined4 *)(in_ECX + 0x154);
  }
  else {
    local_48 = *(uint *)(in_ECX + 0x138);
    local_3c = *(int *)(in_ECX + 0x13c);
    uVar5 = *(uint *)(in_ECX + 0x140);
    local_44 = *(undefined4 *)(in_ECX + 0x144);
  }
  if (((short)g_101424C0 == 0x404) && (iVar3 = GetImeId(0), iVar3 == 0)) {
    local_4c = 0;
  }
  else {
    uVar10 = g_10141550;
    if ((g_101424C0 & 0x3ff) == 0x11) {
      uVar10 = g_1014156C;
    }
    CUniBuffer::CPtoX(uVar10,0,&local_4c);
  }
  iVar3 = 0;
  local_54 = 0;
  if (((g_10141571 == '\0') || ((char)param_3 != '\0')) &&
     ((g_1014227A != '\0' || ((char)param_3 == '\0')))) {
    SetRect(&local_30,0,0,0,0);
    puVar9 = DAT_10143900;
    if ((char)param_3 != '\0') {
      puVar9 = &g_10142280;
    }
    CDXUTDialog::CalcTextRectWide
              (puVar9,*(undefined4 *)(*(int *)(in_ECX + 0x20) + 4),&local_30,0xffffffff);
    iVar3 = local_30.right - local_30.left;
    iVar4 = local_30.bottom - local_30.top;
    local_54 = iVar4;
  }
  else {
    local_40 = 0;
    if (uVar2 != 0) {
      psVar6 = (short *)&g_10142500;
      do {
        if (*psVar6 == 0) break;
        SetRect(&local_30,0,0,0,0);
        CDXUTDialog::CalcTextRectWide
                  (psVar6,*(undefined4 *)(*(int *)(in_ECX + 0x20) + 4),&local_30,0xffffffff);
        if (iVar3 <= local_30.right - local_30.left) {
          iVar3 = local_30.right - local_30.left;
        }
        if (local_54 <= local_30.bottom - local_30.top) {
          local_54 = local_30.bottom - local_30.top;
        }
        local_40 = local_40 + 1;
        psVar6 = psVar6 + 0x100;
      } while (local_40 < uVar2);
    }
    iVar4 = local_54 * uVar2;
  }
  yTop = (*(int *)(in_ECX + 0x74) - *(int *)(in_ECX + 0x6c)) + DAT_10141560;
  SetRect(&local_30,g_1014155C + local_4c,yTop,iVar3 + g_1014155C + local_4c,iVar4 + yTop);
  iVar3 = *(int *)(in_ECX + 0x18);
  if (*(int *)(iVar3 + 0x11e) < local_30.right) {
    local_30.left = local_30.left + (*(int *)(iVar3 + 0x11e) - local_30.right);
    local_30.right = *(int *)(iVar3 + 0x11e);
  }
  if ((char)param_3 == '\0') {
    DAT_1014392c = local_30.left;
    DAT_10143930 = local_30.top;
    _DAT_10143938 = local_30.bottom;
    _DAT_10143934 = local_30.right;
  }
  CDXUTDialog::DrawRect(&local_30,local_3c);
  if (((g_10141571 == '\0') || ((char)param_3 != '\0')) &&
     ((g_1014227A != '\0' || ((char)param_3 == '\0')))) {
    local_10 = (float)(local_48 >> 0x10 & 0xff) * 0.003921569;
    uVar2 = local_48 >> 0x18;
    local_c = (float)(local_48 >> 8 & 0xff) * 0.003921569;
    iVar3 = *(int *)(*(int *)(in_ECX + 0x20) + 4);
    local_8 = (float)(local_48 & 0xff) * 0.003921569;
    *(float *)(iVar3 + 0x5c) = local_10;
    *(float *)(iVar3 + 0x60) = local_c;
    *(float *)(iVar3 + 100) = local_8;
    local_4 = (float)uVar2 * 0.003921569;
    *(float *)(iVar3 + 0x68) = local_4;
    uVar10 = *(undefined4 *)(*(int *)(in_ECX + 0x20) + 4);
    param_3 = uVar2;
    if ((char)param_3 != '\0') {
      CDXUTDialog::DrawTextWide(&g_10142280,uVar10,&local_30,0,0xffffffff);
      return;
    }
    CDXUTDialog::DrawTextWide(DAT_10143900,uVar10,&local_30,0,0xffffffff);
    CUniBuffer::CPtoX(DAT_10143913,0,&local_3c);
    CUniBuffer::CPtoX(DAT_10143917 + DAT_10143913,0,&param_3);
    local_30.right = param_3 + local_30.left;
    local_30.left = local_30.left + local_3c;
    CDXUTDialog::DrawRect(&local_30,local_44);
    local_10 = (float)(uVar5 >> 0x10 & 0xff) * 0.003921569;
    iVar3 = *(int *)(*(int *)(in_ECX + 0x20) + 4);
    local_c = (float)(uVar5 >> 8 & 0xff) * 0.003921569;
    local_40 = uVar5 >> 0x18;
    *(float *)(iVar3 + 0x5c) = local_10;
    *(float *)(iVar3 + 0x60) = local_c;
    local_8 = (float)(uVar5 & 0xff) * 0.003921569;
    *(float *)(iVar3 + 100) = local_8;
    local_4 = (float)local_40 * 0.003921569;
    *(float *)(iVar3 + 0x68) = local_4;
    CDXUTDialog::DrawTextWide
              (DAT_10143900 + DAT_10143913,*(undefined4 *)(*(int *)(in_ECX + 0x20) + 4),&local_30,0,
               DAT_10143917);
  }
  else {
    uVar8 = 0;
    if (uVar2 != 0) {
      puVar7 = &g_10142500;
      do {
        local_30.bottom = local_30.top + local_54;
        if (DAT_1014391f == uVar8) {
          CDXUTDialog::DrawRect(&local_30,local_44);
          local_20 = (float)(uVar5 >> 0x10 & 0xff) * 0.003921569;
          local_1c = (float)(uVar5 >> 8 & 0xff) * 0.003921569;
          iVar3 = *(int *)(*(int *)(in_ECX + 0x20) + 4);
          param_3 = uVar5 >> 0x18;
          local_18 = (float)(uVar5 & 0xff) * 0.003921569;
          *(float *)(iVar3 + 0x5c) = local_20;
          *(float *)(iVar3 + 0x60) = local_1c;
          *(float *)(iVar3 + 100) = local_18;
          local_14 = (float)param_3 * 0.003921569;
          *(float *)(iVar3 + 0x68) = local_14;
        }
        else {
          local_10 = (float)(local_48 >> 0x10 & 0xff) * 0.003921569;
          local_c = (float)(local_48 >> 8 & 0xff) * 0.003921569;
          param_3 = local_48 >> 0x18;
          iVar3 = *(int *)(*(int *)(in_ECX + 0x20) + 4);
          local_8 = (float)(local_48 & 0xff) * 0.003921569;
          *(float *)(iVar3 + 0x5c) = local_10;
          *(float *)(iVar3 + 0x60) = local_c;
          *(float *)(iVar3 + 100) = local_8;
          local_4 = (float)param_3 * 0.003921569;
          *(float *)(iVar3 + 0x68) = local_4;
        }
        CDXUTDialog::DrawTextWide
                  (puVar7,*(undefined4 *)(*(int *)(in_ECX + 0x20) + 4),&local_30,0,0xffffffff);
        local_30.top = local_30.top + local_54;
        uVar8 = uVar8 + 1;
        puVar7 = puVar7 + 0x80;
      } while (uVar8 < uVar2);
      return;
    }
  }
  return;
}

/* ---- 1008f910 CDXUTIMEEditBox::RenderComposition  size=1591  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTIMEEditBox::RenderComposition(void)

{
  int iVar1;
  int in_ECX;
  uint uVar2;
  LPCWSTR pWVar3;
  undefined4 uVar4;
  char *pcVar5;
  int local_70;
  int local_6c;
  char *local_68;
  uint local_64;
  int local_60;
  uint local_5c;
  int local_58;
  uint local_54;
  tagRECT local_50;
  int local_40;
  float local_3c;
  int local_38;
  float local_34;
  float local_30;
  float local_2c;
  float local_28;
  float local_24;
  float local_20;
  float local_1c;
  float local_18;
  float local_14;
  int local_10;
  float local_c;
  int local_8;
  float local_4;
  
  local_40 = 0;
  local_3c = 0.0;
  local_38 = 0;
  local_34 = 0.0;
  CUniBuffer::CPtoX(*(undefined4 *)(in_ECX + 0x119),0,&local_60);
  CUniBuffer::CPtoX(*(undefined4 *)(in_ECX + 0x122),0,&local_70);
  iVar1 = *(int *)(*(int *)(in_ECX + 0x20) + 4);
  local_50.top = *(LONG *)(in_ECX + 0x6c);
  local_50.left = local_60 + (*(int *)(in_ECX + 0x68) - local_70);
  local_50.bottom = *(LONG *)(in_ECX + 0x74);
  local_6c = iVar1;
  local_50.right = local_50.left;
  CDXUTDialog::CalcTextRectWide(g_101424EC,iVar1,&local_50,0xffffffff);
  if (*(int *)(in_ECX + 0x70) < local_50.right) {
    OffsetRect(&local_50,*(int *)(in_ECX + 0x68) - local_50.left,local_50.bottom - local_50.top);
  }
  g_1014155C = (float)local_50.left;
  DAT_10141560 = (float)local_50.top;
  uVar2 = *(uint *)(in_ECX + 0x158);
  local_20 = (float)local_50.left;
  local_18 = (float)local_50.right;
  local_1c = (float)local_50.top;
  local_14 = (float)local_50.bottom;
  local_30 = (float)(uVar2 >> 0x10 & 0xff) * 0.003921569;
  local_2c = (float)(uVar2 >> 8 & 0xff) * 0.003921569;
  local_5c = uVar2 >> 0x18;
  *(float *)(iVar1 + 0x5c) = local_30;
  *(float *)(iVar1 + 0x60) = local_2c;
  local_28 = (float)(uVar2 & 0xff) * 0.003921569;
  *(float *)(iVar1 + 100) = local_28;
  local_24 = (float)local_5c * 0.003921569;
  *(float *)(iVar1 + 0x68) = local_24;
  pWVar3 = g_101424EC;
  local_68 = (char *)lstrlenW(g_101424EC);
  do {
    pcVar5 = local_68;
    CUniBuffer::XtoCP(*(int *)(in_ECX + 0x70) - local_50.left,&local_5c,&local_54);
    if ((int)local_5c <= (int)pcVar5) {
      pcVar5 = (char *)local_5c;
    }
    CDXUTDialog::CalcTextRectWide(pWVar3,local_6c,&local_50,pcVar5);
    if ((g_101424C0 & 0x3ff) == 0x12) {
      if (*(char *)(in_ECX + 0x118) != '\0') {
        uVar4 = *(undefined4 *)(in_ECX + 0x15c);
        goto LAB_1008fb00;
      }
      uVar2 = *(uint *)(**(int **)(in_ECX + 0x20) + 0x44);
    }
    else {
      uVar4 = *(undefined4 *)(in_ECX + 0x15c);
LAB_1008fb00:
      CDXUTDialog::DrawRect(&local_50,uVar4);
    }
    local_30 = (float)(uVar2 >> 0x10 & 0xff) * 0.003921569;
    local_2c = (float)(uVar2 >> 8 & 0xff) * 0.003921569;
    local_64 = uVar2 >> 0x18;
    *(float *)(local_6c + 0x5c) = local_30;
    *(float *)(local_6c + 0x60) = local_2c;
    local_28 = (float)(uVar2 & 0xff) * 0.003921569;
    *(float *)(local_6c + 100) = local_28;
    local_24 = (float)local_64 * 0.003921569;
    *(float *)(local_6c + 0x68) = local_24;
    CDXUTDialog::DrawTextWide(pWVar3,local_6c,&local_50,0,pcVar5);
    local_68 = (char *)((int)local_68 - (int)pcVar5);
    pWVar3 = pWVar3 + (int)pcVar5;
    if ((int)local_68 < 1) break;
    OffsetRect(&local_50,*(int *)(in_ECX + 0x68) - local_50.left,local_50.bottom - local_50.top);
  } while( true );
  local_50.left = (LONG)local_20;
  local_50.top = (LONG)local_1c;
  local_50.right = (LONG)local_18;
  local_50.bottom = (LONG)local_14;
  local_70 = 0;
  g_1014156C = 0xffffffff;
  local_68 = &g_10141578;
  if (*g_101424EC != L'\0') {
    local_64 = 0;
    pWVar3 = g_101424EC;
    do {
      CUniBuffer::CPtoX((int)pWVar3 - (int)g_101424EC >> 1,0,&local_58);
      CUniBuffer::CPtoX((int)pWVar3 - (int)g_101424EC >> 1,1,&local_5c);
      if (*(int *)(in_ECX + 0x70) - local_50.left < (int)(local_5c - local_70)) {
        OffsetRect(&local_50,*(int *)(in_ECX + 0x68) - local_50.left,local_50.bottom - local_50.top)
        ;
        CUniBuffer::CPtoX((int)pWVar3 - (int)g_101424EC >> 1,0,&local_70);
      }
      if (g_10141550 == (int)pWVar3 - (int)g_101424EC >> 1) {
        local_3c = (float)local_50.top;
        local_34 = (float)local_50.bottom;
        local_40 = local_50.left + -1 + (local_58 - local_70);
        local_38 = local_40 + 2;
      }
      if (*local_68 == '\x01') {
        uVar2 = *(uint *)(in_ECX + 0x164);
        local_20 = (float)(uVar2 >> 0x10 & 0xff) * 0.003921569;
        local_1c = (float)(uVar2 >> 8 & 0xff) * 0.003921569;
        local_54 = uVar2 >> 0x18;
        local_18 = (float)(uVar2 & 0xff) * 0.003921569;
        *(float *)(local_6c + 0x5c) = local_20;
        *(float *)(local_6c + 0x60) = local_1c;
        *(float *)(local_6c + 100) = local_18;
        local_14 = (float)local_54 * 0.003921569;
        *(float *)(local_6c + 0x68) = local_14;
        uVar4 = *(undefined4 *)(in_ECX + 0x168);
LAB_1008fe45:
        local_8 = (local_5c - local_70) + local_50.left;
        local_10 = (local_58 - local_70) + local_50.left;
        local_4 = (float)local_50.bottom;
        local_c = (float)local_50.top;
        CDXUTDialog::DrawRect(&local_10,uVar4);
        CDXUTDialog::DrawTextWide(pWVar3,local_6c,&local_10,0,1);
        if (g_1014156C == 0xffffffff) {
          g_1014156C = local_64;
        }
      }
      else if (*local_68 == '\x03') {
        uVar2 = *(uint *)(in_ECX + 0x16c);
        local_30 = (float)(uVar2 >> 0x10 & 0xff) * 0.003921569;
        local_2c = (float)(uVar2 >> 8 & 0xff) * 0.003921569;
        local_54 = uVar2 >> 0x18;
        local_28 = (float)(uVar2 & 0xff) * 0.003921569;
        *(float *)(local_6c + 0x5c) = local_30;
        *(float *)(local_6c + 0x60) = local_2c;
        *(float *)(local_6c + 100) = local_28;
        local_24 = (float)local_54 * 0.003921569;
        *(float *)(local_6c + 0x68) = local_24;
        uVar4 = *(undefined4 *)(in_ECX + 0x170);
        goto LAB_1008fe45;
      }
      pWVar3 = pWVar3 + 1;
      local_68 = local_68 + 1;
      local_64 = local_64 + 1;
    } while (*pWVar3 != L'\0');
  }
  if (*(char *)(in_ECX + 0x118) != '\0') {
    iVar1 = lstrlenW(g_101424EC);
    if (g_10141550 == iVar1) {
      CUniBuffer::CPtoX(g_10141550,0,&local_60);
      local_3c = (float)local_50.top;
      local_34 = (float)local_50.bottom;
      local_40 = local_50.left + -1 + (local_60 - local_70);
      local_38 = local_40 + 2;
    }
    CDXUTDialog::DrawRect(&local_40,*(undefined4 *)(in_ECX + 0x160));
  }
  return;
}

/* ---- 1008ff50 CDXUTIMEEditBox::RenderIndicator  size=332  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTIMEEditBox::RenderIndicator(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  uint uVar2;
  int in_ECX;
  undefined2 *puVar3;
  tagRECT local_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  iVar1 = *(int *)(*(int *)(in_ECX + 0x20) + 0x24);
  DXUTBlendColor::Blend(0,param_2,0x3f333333);
  CDXUTDialog::DrawSprite(iVar1,(LONG *)(in_ECX + 0x184));
  local_20.top = *(LONG *)(in_ECX + 0x188);
  local_20.left = *(LONG *)(in_ECX + 0x184);
  local_20.right = *(LONG *)(in_ECX + 0x18c);
  local_20.bottom = *(LONG *)(in_ECX + 400);
  InflateRect(&local_20,-*(int *)(in_ECX + 100),-*(int *)(in_ECX + 100));
  if ((g_101424DC == 1) && (g_10141570 != '\0')) {
    uVar2 = *(uint *)(in_ECX + 0x174);
  }
  else {
    uVar2 = *(uint *)(in_ECX + 0x178);
  }
  *(float *)(iVar1 + 0x5c) = (float)(uVar2 >> 0x10 & 0xff) * 0.003921569;
  *(float *)(iVar1 + 0x60) = (float)(uVar2 >> 8 & 0xff) * 0.003921569;
  *(float *)(iVar1 + 100) = (float)(uVar2 & 0xff) * 0.003921569;
  *(float *)(iVar1 + 0x68) = (float)(uVar2 >> 0x18) * 0.003921569;
  local_10 = 0;
  local_c = 0;
  local_8 = 0;
  local_4 = 0;
  puVar3 = (undefined2 *)g_10102C9C;
  if (g_10141570 == '\0') {
    puVar3 = &g_10102C7C;
  }
  CDXUTDialog::CalcTextRectWide(puVar3,iVar1,&local_10,0xffffffff);
  CDXUTDialog::DrawTextWide(puVar3,iVar1,&local_20,0,0xffffffff);
  return;
}

/* ---- 100900a0 CDXUTIMEEditBox::Render  size=270  callers=0  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CDXUTIMEEditBox::Render(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int *in_ECX;
  undefined2 *puVar2;
  int local_10 [4];
  
  if ((char)in_ECX[1] != '\0') {
    if (in_ECX[0x60] == 0) {
      puVar2 = &g_10102C7C;
      do {
        local_10[0] = 0;
        local_10[1] = 0;
        local_10[2] = 0;
        local_10[3] = 0;
        CDXUTDialog::CalcTextRectWide(puVar2,*(undefined4 *)(in_ECX[8] + 0x24),local_10,0xffffffff);
        iVar1 = local_10[2] - local_10[0];
        if (local_10[2] - local_10[0] < in_ECX[0x60]) {
          iVar1 = in_ECX[0x60];
        }
        puVar2 = puVar2 + 3;
        in_ECX[0x60] = iVar1;
      } while ((int)puVar2 < 0x10102c9a);
      (**(code **)(*in_ECX + 0x4c))();
    }
    CDXUTEditBox::Render(param_1,param_2);
    iVar1 = *(int *)(in_ECX[8] + 4);
    if (iVar1 != 0) {
      _DAT_101424f5 = CDXUTDialog::GetFont(*(undefined4 *)(iVar1 + 4));
      _DAT_10143909 = CDXUTDialog::GetFont(*(undefined4 *)(iVar1 + 4));
    }
    if (g_10141570 != '\0') {
      (**(code **)(*in_ECX + 0x58))(param_1,param_2);
      (**(code **)(*in_ECX + 0x54))(param_1,param_2);
      if (g_10141556 != '\0') {
        (**(code **)(*in_ECX + 0x50))(param_1,param_2,1);
        return;
      }
      if (DAT_1014392b != '\0') {
        (**(code **)(*in_ECX + 0x50))(param_1,param_2,0);
      }
    }
  }
  return;
}

/* ---- 100901b0 CDXUTDialog::Init  size=18  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTDialog::Init(undefined4 param_1)

{
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 0x13a) = param_1;
  InitDefaultElements();
  return;
}

/* ---- 100901d0 CDXUTDialog::OnRender  size=891  callers=6  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 CDXUTDialog::OnRender(void)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  int **ppiVar5;
  int in_ECX;
  int *piVar6;
  int iVar7;
  float10 fVar8;
  undefined4 uStack_294;
  int iStack_290;
  undefined4 uStack_28c;
  int *piStack_288;
  undefined4 uStack_284;
  undefined4 uStack_280;
  undefined4 uStack_27c;
  int *piStack_278;
  undefined4 uStack_274;
  undefined4 uStack_270;
  undefined4 uStack_26c;
  int *piStack_268;
  undefined4 uStack_264;
  undefined4 uStack_260;
  undefined4 uStack_25c;
  int *piStack_258;
  undefined4 uStack_254;
  undefined4 uStack_250;
  undefined4 uStack_24c;
  int *piStack_248;
  int *piStack_244;
  undefined4 uStack_240;
  undefined4 uStack_23c;
  int *piStack_238;
  undefined4 uStack_234;
  int *piStack_230;
  undefined4 uStack_22c;
  int *piStack_228;
  undefined4 uStack_224;
  undefined4 uStack_220;
  int *piStack_21c;
  undefined4 uStack_218;
  int *piStack_214;
  undefined4 uStack_210;
  int *piStack_20c;
  undefined4 uStack_208;
  undefined4 uStack_204;
  undefined4 uStack_200;
  int *piStack_1fc;
  undefined4 uStack_1f8;
  undefined4 uStack_1f4;
  undefined4 uStack_1f0;
  int *piStack_1ec;
  undefined4 uStack_1e8;
  undefined4 uStack_1e4;
  undefined4 uStack_1e0;
  int *piStack_1dc;
  undefined4 uStack_1d8;
  undefined4 uStack_1d4;
  undefined4 uStack_1d0;
  int *piStack_1cc;
  undefined4 uStack_1c8;
  undefined4 uStack_1c4;
  int *piStack_1c0;
  undefined4 uStack_1bc;
  undefined4 uStack_1b8;
  int *piStack_1b4;
  undefined4 uStack_1b0;
  undefined4 uStack_1ac;
  int *piStack_1a8;
  undefined4 uStack_1a4;
  undefined4 uStack_1a0;
  int *piStack_19c;
  undefined4 uStack_198;
  int *piStack_194;
  
  if (*(double *)(in_ECX + 7) < _g_101424C8) {
    fVar8 = (float10)DXUTGetTime();
    *(double *)(in_ECX + 7) = (double)fVar8;
    Refresh();
  }
  if (*(char *)(in_ECX + 0x13) != '\0') {
    piVar2 = (int *)(*(undefined4 **)(in_ECX + 0x13a))[8];
    piStack_194 = (int *)**(undefined4 **)(in_ECX + 0x13a);
    uStack_198 = 0x10090303;
    (**(code **)(*piStack_194 + 0x10))();
    piStack_19c = *(int **)(*(int *)(in_ECX + 0x13a) + 4);
    uStack_198 = 1;
    uStack_1a0 = 0x10090314;
    (**(code **)(*piStack_19c + 0x20))();
    uStack_1a0 = 1;
    uStack_1a4 = 0x1b;
    uStack_1ac = 0x10090321;
    piStack_1a8 = piVar2;
    (**(code **)(*piVar2 + 0xe4))();
    uStack_1ac = 5;
    uStack_1b0 = 0x13;
    uStack_1b8 = 0x1009032e;
    piStack_1b4 = piVar2;
    (**(code **)(*piVar2 + 0xe4))();
    uStack_1b8 = 6;
    uStack_1bc = 0x14;
    uStack_1c4 = 0x1009033b;
    piStack_1c0 = piVar2;
    (**(code **)(*piVar2 + 0xe4))();
    uStack_1c4 = 0;
    uStack_1c8 = 0xf;
    uStack_1d0 = 0x10090349;
    piStack_1cc = piVar2;
    (**(code **)(*piVar2 + 0xe4))();
    uStack_1d0 = 3;
    uStack_1d4 = 1;
    uStack_1d8 = 0;
    uStack_1e0 = 0x10090357;
    piStack_1dc = piVar2;
    (**(code **)(*piVar2 + 0x10c))();
    uStack_1e0 = 0;
    uStack_1e4 = 3;
    uStack_1e8 = 0;
    uStack_1f0 = 0x10090364;
    piStack_1ec = piVar2;
    (**(code **)(*piVar2 + 0x10c))();
    uStack_1f0 = 2;
    uStack_1f4 = 4;
    uStack_1f8 = 0;
    uStack_200 = 0x10090372;
    piStack_1fc = piVar2;
    (**(code **)(*piVar2 + 0x10c))();
    uStack_200 = 0;
    uStack_204 = 5;
    uStack_208 = 0;
    uStack_210 = 0x1009037f;
    piStack_20c = piVar2;
    (**(code **)(*piVar2 + 0x10c))();
    uStack_210 = 0;
    uStack_218 = 0x10090389;
    piStack_214 = piVar2;
    (**(code **)(*piVar2 + 0x170))();
    uStack_218 = 0;
    uStack_220 = 0x10090393;
    piStack_21c = piVar2;
    (**(code **)(*piVar2 + 0x1ac))();
    uStack_220 = 0;
    uStack_224 = 7;
    uStack_22c = 0x1009039f;
    piStack_228 = piVar2;
    (**(code **)(*piVar2 + 0xe4))();
    if (*(char *)(in_ECX + 0x15) == '\0') {
      uStack_22c = g_10102BF8;
      uStack_234 = 0x100903b6;
      piStack_230 = piVar2;
      (**(code **)(*piVar2 + 0x164))();
      uStack_234 = 0x1c;
      piStack_238 = &uStack_210;
      uStack_23c = 2;
      uStack_240 = 6;
      piStack_248 = (int *)0x100903ca;
      piStack_244 = piVar2;
      (**(code **)(*piVar2 + 0x14c))();
    }
    uStack_22c = 4;
    piStack_230 = (int *)0x1;
    uStack_234 = 0;
    uStack_23c = 0x100903d8;
    piStack_238 = piVar2;
    (**(code **)(*piVar2 + 0x10c))();
    uStack_23c = 2;
    uStack_240 = 2;
    piStack_244 = (int *)0x0;
    uStack_24c = 0x100903e6;
    piStack_248 = piVar2;
    (**(code **)(*piVar2 + 0x10c))();
    uStack_24c = 0;
    uStack_250 = 3;
    uStack_254 = 0;
    uStack_25c = 0x100903f3;
    piStack_258 = piVar2;
    (**(code **)(*piVar2 + 0x10c))();
    uStack_25c = 4;
    uStack_260 = 4;
    uStack_264 = 0;
    uStack_26c = 0x10090401;
    piStack_268 = piVar2;
    (**(code **)(*piVar2 + 0x10c))();
    uStack_26c = 2;
    uStack_270 = 5;
    uStack_274 = 0;
    uStack_27c = 0x1009040f;
    piStack_278 = piVar2;
    (**(code **)(*piVar2 + 0x10c))();
    uStack_27c = 0;
    uStack_280 = 6;
    uStack_284 = 0;
    uStack_28c = 0x1009041c;
    piStack_288 = piVar2;
    (**(code **)(*piVar2 + 0x10c))();
    uStack_28c = 2;
    iStack_290 = 6;
    uStack_294 = 0;
    (**(code **)(*piVar2 + 0x114))(piVar2);
    iVar7 = *piVar2;
    iVar4 = GetTexture(0);
    (**(code **)(iVar7 + 0x104))(piVar2,0,*(undefined4 *)(iVar4 + 0x104));
    if (*(char *)(in_ECX + 0x14) != '\0') {
      uStack_28c = *(undefined4 *)(in_ECX + 0x11e);
      iStack_290 = -*(int *)(in_ECX + 0x126);
      uStack_294 = 0;
      piStack_288 = (int *)0x0;
      DrawSprite(in_ECX + 0x176,&uStack_294);
      ppiVar5 = &piStack_214;
      uStack_294 = 5;
      iVar4 = 0x100;
      iVar7 = (in_ECX + 0x16) - (int)ppiVar5;
      do {
        cVar1 = *(char *)((int)ppiVar5 + iVar7);
        if (cVar1 == '\0') {
          if (iVar4 != 0) goto LAB_100904aa;
          break;
        }
        *(char *)ppiVar5 = cVar1;
        ppiVar5 = (int **)((int)ppiVar5 + 1);
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
      ppiVar5 = (int **)((int)ppiVar5 + -1);
LAB_100904aa:
      *(char *)ppiVar5 = '\0';
      DrawText(&piStack_214,in_ECX + 0x176,&uStack_294,0,0xffffffff);
    }
    if (*(char *)(in_ECX + 0x15) == '\0') {
      iVar7 = 0;
      piVar6 = g_101424D0;
      if (0 < *(int *)(in_ECX + 0x162)) {
        do {
          piVar3 = *(int **)(*(int *)(in_ECX + 0x15e) + iVar7 * 4);
          if (piVar3 != piVar6) {
            (**(code **)(*piVar3 + 0xc))(piVar2,0x3f800000);
            piVar6 = g_101424D0;
          }
          iVar7 = iVar7 + 1;
        } while (iVar7 < *(int *)(in_ECX + 0x162));
      }
      if ((piVar6 != (int *)0x0) && (piVar6[6] == in_ECX)) {
        (**(code **)(*piVar6 + 0xc))(piVar2,0x3f800000);
      }
    }
    piVar2 = *(int **)(*(int *)(in_ECX + 0x13a) + 4);
    (**(code **)(*piVar2 + 0x2c))(piVar2);
    (**(code **)(*(int *)**(undefined4 **)(in_ECX + 0x13a) + 0x14))
              ((int *)**(undefined4 **)(in_ECX + 0x13a));
  }
  return 0;
}

/* ---- 10090600 CDXUTDialog::AddButton  size=153  callers=2  [reversed] ----
 */
/* samp-re: reversed */

int CDXUTDialog::AddButton
              (int param_1,undefined4 param_2,int param_3,int param_4,int param_5,int param_6,
              int param_7,undefined1 param_8,undefined4 *param_9)

{
  void *pvVar1;
  int *piVar2;
  int iVar3;
  undefined4 in_ECX;
  
  pvVar1 = crt::New(0x152);
  if (pvVar1 == (void *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)CDXUTButton::CDXUTButton(in_ECX);
  }
  if (param_9 != (undefined4 *)0x0) {
    *param_9 = piVar2;
  }
  if (piVar2 == (int *)0x0) {
    return -0x7ff8fff2;
  }
  iVar3 = AddControl(piVar2);
  if (-1 < iVar3) {
    piVar2[0xb] = param_1;
    CDXUTStatic::SetText(param_2);
    piVar2[2] = param_3;
    piVar2[3] = param_4;
    (**(code **)(*piVar2 + 0x4c))();
    piVar2[5] = param_6;
    piVar2[4] = param_5;
    (**(code **)(*piVar2 + 0x4c))();
    piVar2[0xd] = param_7;
    *(undefined1 *)((int)piVar2 + 7) = param_8;
    iVar3 = 0;
  }
  return iVar3;
}

/* ---- 10090810 CDXUTDialog::AddSlider  size=165  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int CDXUTDialog::AddSlider
              (int param_1,int param_2,int param_3,int param_4,int param_5,undefined4 param_6,
              undefined4 param_7,undefined4 param_8,undefined1 param_9,undefined4 *param_10)

{
  void *pvVar1;
  int *piVar2;
  int iVar3;
  undefined4 in_ECX;
  
  pvVar1 = crt::New(0x87);
  if (pvVar1 == (void *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)CDXUTSlider::CDXUTSlider(in_ECX);
  }
  if (param_10 != (undefined4 *)0x0) {
    *param_10 = piVar2;
  }
  if (piVar2 == (int *)0x0) {
    return -0x7ff8fff2;
  }
  iVar3 = AddControl(piVar2);
  if (-1 < iVar3) {
    piVar2[0xb] = param_1;
    piVar2[2] = param_2;
    piVar2[3] = param_3;
    (**(code **)(*piVar2 + 0x4c))();
    piVar2[4] = param_4;
    piVar2[5] = param_5;
    (**(code **)(*piVar2 + 0x4c))();
    *(undefined1 *)((int)piVar2 + 7) = param_9;
    CDXUTSlider::SetRange(param_6,param_7);
    CDXUTSlider::SetValueInternal(param_8,0);
    iVar3 = 0;
  }
  return iVar3;
}

/* ---- 100908c0 FUN_100908c0  size=222  callers=0  [library] ----
 */
int FUN_100908c0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,
                undefined1 param_7,undefined4 *param_8)

{
  void *pvVar1;
  int *piVar2;
  int iVar3;
  undefined4 in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e451b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  pvVar1 = crt::New(0x138);
  local_4 = 0;
  if (pvVar1 == (void *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)CDXUTEditBox::CDXUTEditBox(in_ECX);
  }
  local_4 = 0xffffffff;
  if (param_8 != (undefined4 *)0x0) {
    *param_8 = piVar2;
  }
  if (piVar2 == (int *)0x0) {
    ExceptionList = local_c;
    return -0x7ff8fff2;
  }
  iVar3 = CDXUTDialog::AddControl(piVar2);
  if (-1 < iVar3) {
    piVar2[0xb] = param_1;
    piVar2[2] = param_3;
    piVar2[3] = param_4;
    (**(code **)(*piVar2 + 0x4c))();
    piVar2[4] = param_5;
    piVar2[5] = param_6;
    (**(code **)(*piVar2 + 0x4c))();
    *(undefined1 *)((int)piVar2 + 7) = param_7;
    if (param_2 != 0) {
      CDXUTEditBox::SetText(param_2,0);
    }
    iVar3 = 0;
  }
  ExceptionList = local_c;
  return iVar3;
}

/* ---- 100909a0 CDXUTDialog::AddEditBox  size=222  callers=2  [reversed] ----
 */
/* samp-re: reversed */

int CDXUTDialog::AddEditBox
              (int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,
              undefined1 param_7,undefined4 *param_8)

{
  void *pvVar1;
  int *piVar2;
  int iVar3;
  undefined4 in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e453b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  pvVar1 = crt::New(0x194);
  local_4 = 0;
  if (pvVar1 == (void *)0x0) {
    piVar2 = (int *)0x0;
  }
  else {
    piVar2 = (int *)CDXUTIMEEditBox::CDXUTIMEEditBox(in_ECX);
  }
  local_4 = 0xffffffff;
  if (param_8 != (undefined4 *)0x0) {
    *param_8 = piVar2;
  }
  if (piVar2 == (int *)0x0) {
    ExceptionList = local_c;
    return -0x7ff8fff2;
  }
  iVar3 = AddControl(piVar2);
  if (-1 < iVar3) {
    piVar2[0xb] = param_1;
    piVar2[2] = param_3;
    piVar2[3] = param_4;
    (**(code **)(*piVar2 + 0x4c))();
    piVar2[4] = param_5;
    piVar2[5] = param_6;
    (**(code **)(*piVar2 + 0x4c))();
    *(undefined1 *)((int)piVar2 + 7) = param_7;
    if (param_2 != 0) {
      CDXUTEditBox::SetText(param_2,0);
    }
    iVar3 = 0;
  }
  ExceptionList = local_c;
  return iVar3;
}

/* ---- 10090b10 CDXUTControl::ScalarDelete  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTControl::ScalarDelete(byte param_1)

{
  void *in_ECX;
  
  ~CDXUTControl();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10090b30 CDXUTStatic::ScalarDelete  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTStatic::ScalarDelete(byte param_1)

{
  void *in_ECX;
  
  ~CDXUTStatic();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10090b50 CDXUTButton::ScalarDelete  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTButton::ScalarDelete(byte param_1)

{
  void *in_ECX;
  
  ~CDXUTButton();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10090b70 FUN_10090b70  size=30  callers=0  [library] ----
 */
void FUN_10090b70(byte param_1)

{
  void *in_ECX;
  
  CDXUTControl::~CDXUTControl();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10090b90 FUN_10090b90  size=30  callers=0  [library] ----
 */
void FUN_10090b90(byte param_1)

{
  void *in_ECX;
  
  CDXUTControl::~CDXUTControl();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10090bc0 FUN_10090bc0  size=112  callers=0  [library] ----
 */
void FUN_10090bc0(undefined4 param_1)

{
  undefined4 *in_ECX;
  
  CDXUTButton::CDXUTButton(0);
  *in_ECX = &PTR_FUN_100eb620;
  CDXUTScrollBar::CDXUTScrollBar(param_1);
  *(undefined4 *)((int)in_ECX + 0x255) = 0;
  *(undefined4 *)((int)in_ECX + 0x259) = 0;
  *(undefined4 *)((int)in_ECX + 0x25d) = 0;
  in_ECX[6] = param_1;
  *(undefined4 *)((int)in_ECX + 0x152) = 0xffffffff;
  *(undefined4 *)((int)in_ECX + 0x156) = 0xffffffff;
  *(undefined1 *)(in_ECX + 0x85) = 0;
  in_ECX[0xc] = 4;
  *(undefined4 *)((int)in_ECX + 0x15a) = 100;
  in_ECX[0x84] = 0x10;
  return;
}

/* ---- 10090c60 FUN_10090c60  size=46  callers=1  [library] ----
 */
void FUN_10090c60(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = &PTR_FUN_100eb620;
  FUN_1008c080();
  thunk_FUN_100865e0(0);
  CDXUTScrollBar::~CDXUTScrollBar();
  CDXUTControl::~CDXUTControl();
  return;
}

/* ---- 10090c90 CDXUTSlider::ScalarDelete  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTSlider::ScalarDelete(byte param_1)

{
  void *in_ECX;
  
  ~CDXUTSlider();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10090cc0 CDXUTScrollBar::ScalarDelete  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTScrollBar::ScalarDelete(byte param_1)

{
  void *in_ECX;
  
  ~CDXUTScrollBar();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10090ce0 CDXUTListBox::ScalarDelete  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTListBox::ScalarDelete(byte param_1)

{
  void *in_ECX;
  
  ~CDXUTListBox();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10090d00 CDXUTEditBox::ScalarDelete  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTEditBox::ScalarDelete(byte param_1)

{
  void *in_ECX;
  
  ~CDXUTEditBox();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10090d20 CDXUTIMEEditBox::ScalarDelete  size=30  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTIMEEditBox::ScalarDelete(byte param_1)

{
  void *in_ECX;
  
  ~CDXUTIMEEditBox();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10090dd0 FUN_10090dd0  size=30  callers=0  [library] ----
 */
void FUN_10090dd0(byte param_1)

{
  void *in_ECX;
  
  FUN_10090c60();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10090e50 FUN_10090e50  size=286  callers=0  [library] ----
 */
undefined4 FUN_10090e50(undefined4 param_1,uint param_2)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int in_ECX;
  uint uVar4;
  int *local_8;
  int local_4;
  
  piVar1 = *(int **)(in_ECX + 0x204);
  uVar4 = 0;
  local_8 = (int *)0x0;
  local_4 = 0;
  if (piVar1 != (int *)0x0) {
    iVar3 = *piVar1;
    uVar2 = (**(code **)(iVar3 + 0x24))(piVar1,param_2,param_1,&local_8);
    iVar3 = (**(code **)(iVar3 + 0x2c))(*(undefined4 *)(in_ECX + 0x204),uVar2);
    if (iVar3 < 0) {
      return 0x80004005;
    }
  }
  piVar1 = *(int **)(in_ECX + 0x208);
  if (piVar1 != (int *)0x0) {
    iVar3 = *piVar1;
    uVar2 = (**(code **)(iVar3 + 0x24))(piVar1,param_2,param_1,&local_4);
    iVar3 = (**(code **)(iVar3 + 0x2c))(*(undefined4 *)(in_ECX + 0x208),uVar2);
    if (iVar3 < 0) {
      if (local_8 != (int *)0x0) {
        (**(code **)(*local_8 + 8))(local_8);
      }
      return 0x80004005;
    }
  }
  piVar1 = *(int **)(in_ECX + 0x204);
  if (piVar1 != (int *)0x0) {
    uVar4 = (**(code **)(*piVar1 + 0x18))(piVar1);
  }
  piVar1 = *(int **)(in_ECX + 0x204);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *(undefined4 *)(in_ECX + 0x204) = 0;
  }
  piVar1 = *(int **)(in_ECX + 0x208);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *(undefined4 *)(in_ECX + 0x208) = 0;
  }
  if (local_8 != (int *)0x0) {
    *(int **)(in_ECX + 0x204) = local_8;
  }
  if (local_4 != 0) {
    *(int *)(in_ECX + 0x208) = local_4;
  }
  if (((uVar4 & 0x10) == 0) && ((param_2 & 0x10) != 0)) {
    if (*(int *)(in_ECX + 0x204) != 0) {
      D3DXComputeNormals(*(int *)(in_ECX + 0x204),0);
    }
    if (*(int *)(in_ECX + 0x208) != 0) {
      D3DXComputeNormals(*(int *)(in_ECX + 0x208),0);
    }
  }
  return 0;
}

/* ---- 10090f70 FUN_10090f70  size=437  callers=0  [library] ----
 */
undefined4 FUN_10090f70(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  bool bVar2;
  bool bVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  int in_ECX;
  uint uVar7;
  int *local_420;
  int local_41c;
  undefined1 auStack_418 [6];
  char acStack_412 [514];
  undefined1 auStack_210 [6];
  char acStack_20a [518];
  
  piVar1 = *(int **)(in_ECX + 0x204);
  local_420 = (int *)0x0;
  local_41c = 0;
  if (piVar1 != (int *)0x0) {
    iVar5 = *piVar1;
    uVar4 = (**(code **)(iVar5 + 0x24))(piVar1,param_2,param_1,&local_420);
    iVar5 = (**(code **)(iVar5 + 0x30))(*(undefined4 *)(in_ECX + 0x204),uVar4);
    if (iVar5 < 0) {
      return 0x80004005;
    }
  }
  piVar1 = *(int **)(in_ECX + 0x208);
  if (piVar1 != (int *)0x0) {
    iVar5 = *piVar1;
    uVar4 = (**(code **)(iVar5 + 0x24))(piVar1,param_2,param_1,&local_41c);
    iVar5 = (**(code **)(iVar5 + 0x30))(*(undefined4 *)(in_ECX + 0x208),uVar4);
    if (iVar5 < 0) {
      if (local_420 != (int *)0x0) {
        (**(code **)(*local_420 + 8))(local_420);
      }
      return 0x80004005;
    }
  }
  piVar1 = *(int **)(in_ECX + 0x204);
  bVar2 = false;
  if ((piVar1 != (int *)0x0) &&
     (iVar5 = (**(code **)(*piVar1 + 0x1c))(piVar1,auStack_418), -1 < iVar5)) {
    uVar7 = 0;
    iVar5 = D3DXGetDeclLength(auStack_418);
    if (iVar5 != 0) {
      do {
        if (acStack_412[uVar7 * 8] == '\x03') {
          bVar2 = true;
          break;
        }
        uVar7 = uVar7 + 1;
        uVar6 = D3DXGetDeclLength(auStack_418);
      } while (uVar7 < uVar6);
    }
  }
  bVar3 = false;
  if (((local_420 != (int *)0x0) &&
      (iVar5 = (**(code **)(*local_420 + 0x1c))(local_420,auStack_210), -1 < iVar5)) &&
     (iVar5 = D3DXGetDeclLength(auStack_210), iVar5 != 0)) {
    uVar7 = 0;
    do {
      if (acStack_20a[uVar7 * 8] == '\x03') {
        bVar3 = true;
        break;
      }
      uVar7 = uVar7 + 1;
      uVar6 = D3DXGetDeclLength(auStack_210);
    } while (uVar7 < uVar6);
  }
  piVar1 = *(int **)(in_ECX + 0x204);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *(undefined4 *)(in_ECX + 0x204) = 0;
  }
  piVar1 = *(int **)(in_ECX + 0x208);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *(undefined4 *)(in_ECX + 0x208) = 0;
  }
  if (((local_420 != (int *)0x0) && (*(int **)(in_ECX + 0x204) = local_420, !bVar2)) && (bVar3)) {
    D3DXComputeNormals(local_420,0);
  }
  if (((local_41c != 0) && (*(int *)(in_ECX + 0x208) = local_41c, !bVar2)) && (bVar3)) {
    D3DXComputeNormals(local_41c,0);
  }
  return 0;
}

/* ---- 10091130 FUN_10091130  size=104  callers=1  [library] ----
 */
uint FUN_10091130(undefined4 param_1)

{
  int *piVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x204) == 0) {
    return 0x80004005;
  }
  piVar1 = *(int **)(in_ECX + 0x204);
  iVar4 = *piVar1;
  uVar2 = (**(code **)(*piVar1 + 0x18))(piVar1,param_1,in_ECX + 0x208);
  uVar3 = (**(code **)(*piVar1 + 0x24))(piVar1,uVar2);
  iVar4 = (**(code **)(iVar4 + 0x2c))(*(undefined4 *)(in_ECX + 0x204),uVar3 & 0xfffffeef | 0x220);
  return (-1 < iVar4) - 1 & 0x80004005;
}

/* ---- 100911a0 FUN_100911a0  size=33  callers=2  [library] ----
 */
undefined4 FUN_100911a0(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 0x208);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *(undefined4 *)(in_ECX + 0x208) = 0;
  }
  return 0;
}

/* ---- 100911d0 FUN_100911d0  size=154  callers=2  [library] ----
 */
undefined4 FUN_100911d0(void)

{
  int *piVar1;
  int in_ECX;
  uint uVar2;
  
  FUN_100911a0();
  uVar2 = 0;
  if (*(int *)(in_ECX + 0x20c) != 0) {
    do {
      piVar1 = *(int **)(*(int *)(in_ECX + 0x214) + uVar2 * 4);
      if (piVar1 != (int *)0x0) {
        (**(code **)(*piVar1 + 8))(piVar1);
        *(undefined4 *)(*(int *)(in_ECX + 0x214) + uVar2 * 4) = 0;
      }
      uVar2 = uVar2 + 1;
    } while (uVar2 < *(uint *)(in_ECX + 0x20c));
  }
  if (*(void **)(in_ECX + 0x214) != (void *)0x0) {
    crt::Delete(*(void **)(in_ECX + 0x214));
    *(undefined4 *)(in_ECX + 0x214) = 0;
  }
  if (*(void **)(in_ECX + 0x210) != (void *)0x0) {
    crt::Delete(*(void **)(in_ECX + 0x210));
    *(undefined4 *)(in_ECX + 0x210) = 0;
  }
  piVar1 = *(int **)(in_ECX + 0x204);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *(undefined4 *)(in_ECX + 0x204) = 0;
  }
  *(undefined4 *)(in_ECX + 0x20c) = 0;
  return 0;
}

/* ---- 10091270 FUN_10091270  size=267  callers=0  [library] ----
 */
undefined4 FUN_10091270(int *param_1,char param_2,char param_3)

{
  int in_ECX;
  uint uVar1;
  int iVar2;
  
  if (*(int *)(in_ECX + 0x208) == 0) {
    return 0x80004005;
  }
  if ((param_2 != '\0') && (uVar1 = 0, *(int *)(in_ECX + 0x20c) != 0)) {
    iVar2 = 0;
    do {
      if (*(char *)(in_ECX + 0x218) == '\0') {
LAB_100912e6:
        (**(code **)(**(int **)(in_ECX + 0x208) + 0xc))(*(int **)(in_ECX + 0x208),uVar1);
      }
      else if (1.0 <= *(float *)(*(int *)(in_ECX + 0x210) + 0xc + iVar2)) {
        (**(code **)(*param_1 + 0xc4))(param_1,*(int *)(in_ECX + 0x210) + iVar2);
        (**(code **)(*param_1 + 0x104))
                  (param_1,0,*(undefined4 *)(*(int *)(in_ECX + 0x214) + uVar1 * 4));
        goto LAB_100912e6;
      }
      uVar1 = uVar1 + 1;
      iVar2 = iVar2 + 0x44;
    } while (uVar1 < *(uint *)(in_ECX + 0x20c));
  }
  if (((param_3 != '\0') && (*(char *)(in_ECX + 0x218) != '\0')) &&
     (uVar1 = 0, *(int *)(in_ECX + 0x20c) != 0)) {
    iVar2 = 0;
    do {
      if (*(int *)(*(int *)(in_ECX + 0x210) + 0xc + iVar2) != 0x3f800000) {
        (**(code **)(*param_1 + 0xc4))(param_1,*(int *)(in_ECX + 0x210) + iVar2);
        (**(code **)(*param_1 + 0x104))
                  (param_1,0,*(undefined4 *)(*(int *)(in_ECX + 0x214) + uVar1 * 4));
        (**(code **)(**(int **)(in_ECX + 0x208) + 0xc))(*(int **)(in_ECX + 0x208),uVar1);
      }
      uVar1 = uVar1 + 1;
      iVar2 = iVar2 + 0x44;
    } while (uVar1 < *(uint *)(in_ECX + 0x20c));
  }
  return 0;
}

/* ---- 100916b0 FUN_100916b0  size=63  callers=1  [library] ----
 */
void FUN_100916b0(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = &PTR_FUN_100eb670;
  if ((undefined4 *)in_ECX[0x93] != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)in_ECX[0x93])(1);
    in_ECX[0x93] = 0;
  }
  if ((undefined4 *)in_ECX[0x92] != (undefined4 *)0x0) {
    (*(code *)**(undefined4 **)in_ECX[0x92])(1);
    in_ECX[0x92] = 0;
  }
  return;
}

/* ---- 10091740 FUN_10091740  size=91  callers=1  [library] ----
 */
int FUN_10091740(LPCSTR param_1)

{
  int iVar1;
  int in_ECX;
  
  if ((*(int *)(in_ECX + 0x244) != 0) &&
     (iVar1 = lstrcmpiA((LPCSTR)(*(int *)(in_ECX + 0x244) + 4),param_1), iVar1 == 0)) {
    return *(int *)(in_ECX + 0x244);
  }
  if ((*(int *)(in_ECX + 0x24c) != 0) && (iVar1 = FUN_10091740(param_1), iVar1 != 0)) {
    return iVar1;
  }
  if ((*(int *)(in_ECX + 0x248) != 0) && (iVar1 = FUN_10091740(param_1), iVar1 != 0)) {
    return iVar1;
  }
  return 0;
}

/* ---- 100917f0 FUN_100917f0  size=130  callers=1  [library] ----
 */
undefined4 FUN_100917f0(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x244) != 0) {
    FUN_100911d0();
  }
  if (*(int *)(in_ECX + 0x24c) != 0) {
    FUN_100917f0();
  }
  if (*(int *)(in_ECX + 0x248) != 0) {
    FUN_100917f0();
  }
  if (*(undefined4 **)(in_ECX + 0x244) != (undefined4 *)0x0) {
    (**(code **)**(undefined4 **)(in_ECX + 0x244))(1);
    *(undefined4 *)(in_ECX + 0x244) = 0;
  }
  if (*(undefined4 **)(in_ECX + 0x248) != (undefined4 *)0x0) {
    (**(code **)**(undefined4 **)(in_ECX + 0x248))(1);
    *(undefined4 *)(in_ECX + 0x248) = 0;
  }
  if (*(undefined4 **)(in_ECX + 0x24c) != (undefined4 *)0x0) {
    (**(code **)**(undefined4 **)(in_ECX + 0x24c))(1);
    *(undefined4 *)(in_ECX + 0x24c) = 0;
  }
  return 0;
}

/* ---- 10091880 FUN_10091880  size=63  callers=1  [library] ----
 */
undefined4 FUN_10091880(undefined4 param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x244) != 0) {
    FUN_10091130(param_1);
  }
  if (*(int *)(in_ECX + 0x24c) != 0) {
    FUN_10091880(param_1);
  }
  if (*(int *)(in_ECX + 0x248) != 0) {
    FUN_10091880(param_1);
  }
  return 0;
}

/* ---- 100918c0 FUN_100918c0  size=52  callers=1  [library] ----
 */
undefined4 FUN_100918c0(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x244) != 0) {
    FUN_100911a0();
  }
  if (*(int *)(in_ECX + 0x24c) != 0) {
    FUN_100918c0();
  }
  if (*(int *)(in_ECX + 0x248) != 0) {
    FUN_100918c0();
  }
  return 0;
}

/* ---- 10091ae0 FUN_10091ae0  size=94  callers=1  [library] ----
 */
void FUN_10091ae0(int param_1)

{
  undefined4 *in_ECX;
  char *pcVar1;
  int iVar2;
  
  pcVar1 = (char *)(in_ECX + 1);
  param_1 = param_1 - (int)pcVar1;
  *in_ECX = &PTR_FUN_100eb674;
  iVar2 = 0x200;
  do {
    if (pcVar1[param_1] == '\0') {
      if (iVar2 != 0) goto LAB_10091b14;
      break;
    }
    *pcVar1 = pcVar1[param_1];
    pcVar1 = pcVar1 + 1;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  pcVar1 = pcVar1 + -1;
LAB_10091b14:
  *pcVar1 = '\0';
  in_ECX[0x81] = 0;
  in_ECX[0x82] = 0;
  in_ECX[0x83] = 0;
  in_ECX[0x84] = 0;
  in_ECX[0x85] = 0;
  *(undefined1 *)(in_ECX + 0x86) = 1;
  return;
}

/* ---- 10091b50 FUN_10091b50  size=11  callers=1  [library] ----
 */
void FUN_10091b50(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = &PTR_FUN_100eb674;
  FUN_100911d0();
  return;
}

/* ---- 10091b60 FUN_10091b60  size=176  callers=1  [library] ----
 */
void FUN_10091b60(int param_1)

{
  undefined4 *in_ECX;
  char *pcVar1;
  int iVar2;
  
  pcVar1 = (char *)(in_ECX + 1);
  param_1 = param_1 - (int)pcVar1;
  *in_ECX = &PTR_FUN_100eb670;
  iVar2 = 0x200;
  do {
    if (pcVar1[param_1] == '\0') {
      if (iVar2 != 0) goto LAB_10091b94;
      break;
    }
    *pcVar1 = pcVar1[param_1];
    pcVar1 = pcVar1 + 1;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  pcVar1 = pcVar1 + -1;
LAB_10091b94:
  *pcVar1 = '\0';
  in_ECX[0x8f] = 0;
  in_ECX[0x8e] = 0;
  in_ECX[0x8d] = 0;
  in_ECX[0x8c] = 0;
  in_ECX[0x8a] = 0;
  in_ECX[0x89] = 0;
  in_ECX[0x88] = 0;
  in_ECX[0x87] = 0;
  in_ECX[0x85] = 0;
  in_ECX[0x84] = 0;
  in_ECX[0x83] = 0;
  in_ECX[0x82] = 0;
  in_ECX[0x90] = 0x3f800000;
  in_ECX[0x8b] = 0x3f800000;
  in_ECX[0x86] = 0x3f800000;
  in_ECX[0x81] = 0x3f800000;
  in_ECX[0x91] = 0;
  in_ECX[0x93] = 0;
  in_ECX[0x92] = 0;
  return;
}

/* ---- 10091c20 FUN_10091c20  size=30  callers=0  [library] ----
 */
void FUN_10091c20(byte param_1)

{
  void *in_ECX;
  
  FUN_100916b0();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10091c40 FUN_10091c40  size=30  callers=0  [library] ----
 */
void FUN_10091c40(byte param_1)

{
  void *in_ECX;
  
  FUN_10091b50();
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 10091c60 FUN_10091c60  size=650  callers=1  [library] ----
 */
undefined4 FUN_10091c60(undefined4 param_1,undefined4 param_2,undefined4 param_3,int *param_4)

{
  char cVar1;
  int iVar2;
  void *pvVar3;
  char *pcVar4;
  int *piVar5;
  int in_ECX;
  int iVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  int iVar9;
  undefined4 *puVar10;
  int unaff_retaddr;
  int *piVar11;
  int *piStack_238;
  uint uStack_234;
  undefined4 *puStack_230;
  undefined4 *puStack_22c;
  undefined1 auStack_228 [20];
  int iStack_214;
  char acStack_20c [260];
  char acStack_108 [259];
  char cStack_5;
  
  if ((param_4 == (int *)0x0) || (*(int *)(in_ECX + 0x20c) == 0)) {
    return 0;
  }
  iVar2 = (**(code **)(*param_4 + 0xc))();
  pvVar3 = crt::New(*(int *)(in_ECX + 0x20c) * 0x44);
  *(void **)(in_ECX + 0x210) = pvVar3;
  if (pvVar3 != (void *)0x0) {
    pvVar3 = crt::New(*(int *)(in_ECX + 0x20c) << 2);
    *(void **)(in_ECX + 0x214) = pvVar3;
    if (pvVar3 != (void *)0x0) {
      uStack_234 = 0;
      if (*(int *)(in_ECX + 0x20c) == 0) {
        return 0;
      }
      piVar11 = (int *)0x0;
      puVar7 = (undefined4 *)(iVar2 + 0x44);
      do {
        puVar8 = puVar7 + -0x11;
        puVar10 = (undefined4 *)(*(int *)(in_ECX + 0x210) + (int)piVar11);
        for (iVar2 = 0x11; iVar2 != 0; iVar2 = iVar2 + -1) {
          *puVar10 = *puVar8;
          puVar8 = puVar8 + 1;
          puVar10 = puVar10 + 1;
        }
        iVar2 = uStack_234 * 4;
        *(undefined4 *)(iVar2 + *(int *)(in_ECX + 0x214)) = 0;
        pcVar4 = (char *)*puVar7;
        if (pcVar4 != (char *)0x0) {
          iVar6 = -(int)pcVar4;
          do {
            cVar1 = *pcVar4;
            pcVar4[(int)(acStack_108 + iVar6)] = cVar1;
            pcVar4 = pcVar4 + 1;
          } while (cVar1 != '\0');
          pcVar4 = acStack_20c;
          cStack_5 = cVar1;
          iVar9 = 0x104;
          iVar6 = unaff_retaddr - (int)pcVar4;
          do {
            if (pcVar4[iVar6] == '\0') {
              if (iVar9 != 0) goto LAB_10091d69;
              break;
            }
            *pcVar4 = pcVar4[iVar6];
            pcVar4 = pcVar4 + 1;
            iVar9 = iVar9 + -1;
          } while (iVar9 != 0);
          pcVar4 = pcVar4 + -1;
LAB_10091d69:
          *pcVar4 = '\0';
          iVar6 = 0x104;
          pcVar4 = acStack_20c;
          do {
            if (*pcVar4 == '\0') {
              if (iVar6 != 0) {
                StringCopyWorkerA(acStack_108 + -iVar6,0x104 - (-iVar6 + 0x104),acStack_108);
              }
              break;
            }
            pcVar4 = pcVar4 + 1;
            iVar6 = iVar6 + -1;
          } while (iVar6 != 0);
          iVar6 = D3DXGetImageInfoFromFileA(acStack_20c,auStack_228);
          if (iVar6 < 0) {
            iVar6 = DXUTFindDXSDKMediaFileCch(acStack_20c,0x104,acStack_108);
            if (iVar6 < 0) goto LAB_10091eb6;
            D3DXGetImageInfoFromFileA(acStack_20c,auStack_228);
          }
          if (iStack_214 == 3) {
            iVar6 = D3DXCreateTextureFromFileA(param_1,acStack_20c,&piStack_238);
            if (-1 < iVar6) {
              (**(code **)*piStack_238)(piStack_238,&DAT_100edf84,*(int *)(in_ECX + 0x214) + iVar2);
              piVar5 = param_4;
LAB_10091eb0:
              (**(code **)(*piVar5 + 8))(piVar5);
            }
          }
          else if (iStack_214 == 4) {
            iVar6 = D3DXCreateVolumeTextureFromFileA(param_1,acStack_20c,&puStack_22c);
            if (-1 < iVar6) {
              (**(code **)*puStack_22c)(puStack_22c,&DAT_100edf84,*(int *)(in_ECX + 0x214) + iVar2);
              (**(code **)(*piStack_238 + 8))(piStack_238);
            }
          }
          else if ((iStack_214 == 5) &&
                  (iVar6 = D3DXCreateCubeTextureFromFileA(param_1,acStack_20c,&puStack_230),
                  -1 < iVar6)) {
            (**(code **)*puStack_230)(puStack_230,&DAT_100edf84,*(int *)(in_ECX + 0x214) + iVar2);
            piVar5 = piVar11;
            goto LAB_10091eb0;
          }
        }
LAB_10091eb6:
        uStack_234 = uStack_234 + 1;
        piVar11 = piVar11 + 0x11;
        puVar7 = puVar7 + 0x12;
        if (*(uint *)(in_ECX + 0x20c) <= uStack_234) {
          return 0;
        }
      } while( true );
    }
  }
  return 0x8007000e;
}

/* ---- 10092020 FUN_10092020  size=243  callers=1  [library] ----
 */
int FUN_10092020(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  int in_ECX;
  int unaff_retaddr;
  int *piVar3;
  int *piVar4;
  int *local_8;
  undefined4 local_4;
  
  local_4 = 0;
  local_8 = (int *)0x0;
  iVar1 = D3DXLoadMeshFromXof(param_2,0x110,param_1,&local_8,&local_4,0,in_ECX + 0x20c,
                              (undefined4 *)(in_ECX + 0x204));
  if (-1 < iVar1) {
    piVar4 = (int *)0x0;
    piVar3 = local_8;
    uVar2 = (**(code **)(*local_8 + 0xc))(local_8,0,0,0);
    iVar1 = (**(code **)(unaff_retaddr + 0x6c))(*(undefined4 *)(in_ECX + 0x204),0x7000000,uVar2);
    if (iVar1 < 0) {
      if (piVar3 != (int *)0x0) {
        (**(code **)(*piVar3 + 8))(piVar3);
      }
      if (piVar4 != (int *)0x0) {
        (**(code **)(*piVar4 + 8))(piVar4);
      }
      return iVar1;
    }
    iVar1 = FUN_10091c60(&DAT_100e59c9,param_1,piVar3,piVar4);
    if (piVar3 != (int *)0x0) {
      (**(code **)(*piVar3 + 8))(piVar3);
    }
    if (piVar4 != (int *)0x0) {
      (**(code **)(*piVar4 + 8))(piVar4);
    }
  }
  return iVar1;
}

/* ---- 10092120 FUN_10092120  size=200  callers=1  [library] ----
 */
int FUN_10092120(undefined4 param_1,int *param_2,int param_3)

{
  char cVar1;
  void *pvVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 local_40c;
  undefined1 local_408;
  undefined4 local_407;
  char acStack_214 [511];
  char cStack_15;
  
  if (*(int *)(param_3 + 0x244) != 0) {
    return -0x7fffbffb;
  }
  local_408 = 0;
  puVar4 = &local_407;
  for (iVar3 = 0x7f; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar4 = 0;
    puVar4 = puVar4 + 1;
  }
  *(undefined2 *)puVar4 = 0;
  *(undefined1 *)((int)puVar4 + 2) = 0;
  local_40c = 0x200;
  iVar3 = (**(code **)(*param_2 + 0x10))(param_2,&local_408,&local_40c);
  if (-1 < iVar3) {
    iVar3 = 0;
    do {
      cVar1 = (&stack0xfffffbec)[iVar3];
      acStack_214[iVar3] = cVar1;
      iVar3 = iVar3 + 1;
    } while (cVar1 != '\0');
    cStack_15 = cVar1;
    pvVar2 = crt::New(0x219);
    if (pvVar2 == (void *)0x0) {
      iVar3 = 0;
    }
    else {
      iVar3 = FUN_10091ae0(acStack_214);
    }
    *(int *)(param_3 + 0x244) = iVar3;
    if (iVar3 == 0) {
      return -0x7ff8fff2;
    }
    FUN_10092020(param_1,param_2);
    iVar3 = 0;
  }
  return iVar3;
}

/* ---- 100921f0 FUN_100921f0  size=470  callers=1  [library] ----
 */
int FUN_100921f0(undefined4 param_1,int *param_2,int param_3)

{
  char cVar1;
  int iVar2;
  void *pvVar3;
  int iVar4;
  undefined4 *unaff_EBX;
  int *piVar5;
  int *piVar6;
  undefined4 *puVar7;
  bool bVar8;
  char *pcVar9;
  int *piStack_448;
  char *pcStack_444;
  char acStack_428 [4];
  int local_424 [2];
  char local_41c [8];
  undefined1 auStack_414 [4];
  undefined1 uStack_410;
  undefined4 uStack_40f;
  char acStack_21c [511];
  char cStack_1d;
  
  pcStack_444 = local_41c;
  piStack_448 = param_2;
  iVar2 = (**(code **)(*param_2 + 0x20))();
  if (-1 < iVar2) {
    iVar2 = 4;
    bVar8 = true;
    piVar5 = local_424;
    piVar6 = &DAT_100ef7b4;
    do {
      if (iVar2 == 0) break;
      iVar2 = iVar2 + -1;
      bVar8 = *piVar5 == *piVar6;
      piVar5 = piVar5 + 1;
      piVar6 = piVar6 + 1;
    } while (bVar8);
    if ((!bVar8) || (iVar2 = FUN_10092120(param_1,param_2,param_3), -1 < iVar2)) {
      iVar2 = 4;
      bVar8 = true;
      piVar5 = local_424;
      piVar6 = &DAT_100ef754;
      do {
        if (iVar2 == 0) break;
        iVar2 = iVar2 + -1;
        bVar8 = *piVar5 == *piVar6;
        piVar5 = piVar5 + 1;
        piVar6 = piVar6 + 1;
      } while (bVar8);
      if (bVar8) {
        iVar2 = (**(code **)(*param_2 + 0x18))(param_2,auStack_414,&stack0xfffffbc8);
        if (iVar2 < 0) {
          return iVar2;
        }
        puVar7 = (undefined4 *)(param_3 + 0x204);
        for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
          *puVar7 = *unaff_EBX;
          unaff_EBX = unaff_EBX + 1;
          puVar7 = puVar7 + 1;
        }
      }
      iVar2 = 4;
      bVar8 = true;
      piVar5 = local_424;
      piVar6 = &DAT_100ef764;
      do {
        if (iVar2 == 0) break;
        iVar2 = iVar2 + -1;
        bVar8 = *piVar5 == *piVar6;
        piVar5 = piVar5 + 1;
        piVar6 = piVar6 + 1;
      } while (bVar8);
      if (bVar8) {
        uStack_410 = 0;
        puVar7 = &uStack_40f;
        for (iVar2 = 0x7f; iVar2 != 0; iVar2 = iVar2 + -1) {
          *puVar7 = 0;
          puVar7 = puVar7 + 1;
        }
        iVar2 = *param_2;
        *(undefined2 *)puVar7 = 0;
        pcVar9 = acStack_428;
        *(undefined1 *)((int)puVar7 + 2) = 0;
        acStack_428[0] = '\0';
        acStack_428[1] = '\x02';
        acStack_428[2] = '\0';
        acStack_428[3] = '\0';
        iVar2 = (**(code **)(iVar2 + 0x10))(param_2,&uStack_410);
        if (iVar2 < 0) {
          return iVar2;
        }
        iVar2 = 0;
        do {
          cVar1 = acStack_21c[iVar2];
          local_41c[iVar2] = cVar1;
          iVar2 = iVar2 + 1;
        } while (cVar1 != '\0');
        cStack_1d = cVar1;
        pvVar3 = crt::New(0x250);
        if ((pvVar3 == (void *)0x0) || (iVar2 = FUN_10091b60(acStack_21c), iVar2 == 0)) {
          return -0x7ff8fff2;
        }
        *(undefined4 *)(iVar2 + 0x248) = *(undefined4 *)(param_3 + 0x24c);
        *(int *)(param_3 + 0x24c) = iVar2;
        (**(code **)(*param_2 + 0x28))(param_2,&pcStack_444);
        pcStack_444 = (char *)0x0;
        if (pcVar9 != (char *)0x0) {
          do {
            iVar4 = (**(code **)(*param_2 + 0x2c))(param_2,pcStack_444,&piStack_448);
            if (iVar4 < 0) {
              return iVar4;
            }
            iVar4 = FUN_100921f0(param_1,piStack_448,iVar2);
            if (piStack_448 != (int *)0x0) {
              (**(code **)(*piStack_448 + 8))(piStack_448);
              piStack_448 = (int *)0x0;
            }
            if (iVar4 < 0) {
              return iVar4;
            }
            pcStack_444 = pcStack_444 + 1;
          } while (pcStack_444 < pcVar9);
        }
      }
      iVar2 = 0;
    }
  }
  return iVar2;
}

/* ---- 10092a50 FUN_10092a50  size=89  callers=0  [library] ----
 */
void FUN_10092a50(float *param_1,float *param_2,float *param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  
  fVar1 = param_2[2];
  fVar2 = *param_3;
  fVar3 = param_3[2];
  fVar4 = *param_2;
  fVar5 = *param_2;
  fVar6 = param_3[1];
  fVar7 = *param_3;
  fVar8 = param_2[1];
  *param_1 = param_3[2] * param_2[1] - param_2[2] * param_3[1];
  param_1[1] = fVar1 * fVar2 - fVar3 * fVar4;
  param_1[2] = fVar5 * fVar6 - fVar7 * fVar8;
  return;
}

/* ---- 10092b00 FUN_10092b00  size=85  callers=0  [library] ----
 */
void FUN_10092b00(int param_1,int param_2,undefined4 param_3)

{
  int in_ECX;
  
  *(int *)(in_ECX + 200) = param_1;
  *(int *)(in_ECX + 0xcc) = param_2;
  *(undefined4 *)(in_ECX + 0xd8) = param_3;
  *(float *)(in_ECX + 0xd0) = (float)param_1 * 0.5;
  *(float *)(in_ECX + 0xd4) = (float)param_2 * 0.5;
  return;
}

/* ---- 10092c10 FUN_10092c10  size=141  callers=0  [library] ----
 */
void FUN_10092c10(int param_1,int param_2,undefined4 param_3)

{
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 0x238) = param_3;
  *(int *)(in_ECX + 0x228) = param_1;
  *(float *)(in_ECX + 0x230) = (float)param_1 * 0.5;
  *(int *)(in_ECX + 0x22c) = param_2;
  *(float *)(in_ECX + 0x234) = (float)param_2 * 0.5;
  *(int *)(in_ECX + 0x358) = param_1;
  *(int *)(in_ECX + 0x35c) = param_2;
  *(undefined4 *)(in_ECX + 0x368) = param_3;
  *(float *)(in_ECX + 0x360) = (float)param_1 * 0.5;
  *(float *)(in_ECX + 0x364) = (float)param_2 * 0.5;
  return;
}

/* ---- 10092e30 CDXUTTimer::CDXUTTimer  size=77  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTTimer::CDXUTTimer(void)

{
  BOOL BVar1;
  undefined1 *in_ECX;
  LARGE_INTEGER local_8;
  
  *in_ECX = 0;
  *(undefined4 *)(in_ECX + 2) = 0;
  *(undefined4 *)(in_ECX + 6) = 0;
  *(undefined4 *)(in_ECX + 10) = 0;
  *(undefined4 *)(in_ECX + 0xe) = 0;
  *(undefined4 *)(in_ECX + 0x12) = 0;
  *(undefined4 *)(in_ECX + 0x16) = 0;
  *(undefined4 *)(in_ECX + 0x1a) = 0;
  *(undefined4 *)(in_ECX + 0x1e) = 0;
  in_ECX[1] = 1;
  BVar1 = QueryPerformanceFrequency(&local_8);
  *(LONG *)(in_ECX + 6) = local_8.s.HighPart;
  *in_ECX = BVar1 != 0;
  *(DWORD *)(in_ECX + 2) = local_8.s.LowPart;
  return;
}

/* ---- 10092e80 FUN_10092e80  size=77  callers=2  [library] ----
 */
void FUN_10092e80(void)

{
  undefined4 uVar1;
  char *in_ECX;
  undefined4 uVar2;
  LARGE_INTEGER local_8;
  
  if (*in_ECX != '\0') {
    uVar1 = *(int *)(in_ECX + 0xe);
    uVar2 = *(DWORD *)(in_ECX + 10);
    if (*(DWORD *)(in_ECX + 10) == 0 && *(int *)(in_ECX + 0xe) == 0) {
      QueryPerformanceCounter(&local_8);
      uVar1 = local_8.s.HighPart;
      uVar2 = local_8.s.LowPart;
    }
    *(undefined4 *)(in_ECX + 0x1a) = uVar2;
    *(undefined4 *)(in_ECX + 0x1e) = uVar1;
    *(undefined4 *)(in_ECX + 0x12) = uVar2;
    *(undefined4 *)(in_ECX + 0x16) = uVar1;
    in_ECX[10] = '\0';
    in_ECX[0xb] = '\0';
    in_ECX[0xc] = '\0';
    in_ECX[0xd] = '\0';
    in_ECX[0xe] = '\0';
    in_ECX[0xf] = '\0';
    in_ECX[0x10] = '\0';
    in_ECX[0x11] = '\0';
    in_ECX[1] = '\0';
  }
  return;
}

/* ---- 10092ed0 FUN_10092ed0  size=100  callers=1  [library] ----
 */
void FUN_10092ed0(void)

{
  uint uVar1;
  char *in_ECX;
  uint uVar2;
  LARGE_INTEGER local_8;
  
  if (*in_ECX != '\0') {
    QueryPerformanceCounter(&local_8);
    if (in_ECX[1] != '\0') {
      uVar2 = local_8.s.LowPart - *(uint *)(in_ECX + 10);
      uVar1 = *(uint *)(in_ECX + 0x1a);
      *(uint *)(in_ECX + 0x1a) = uVar1 + uVar2;
      *(uint *)(in_ECX + 0x1e) =
           *(int *)(in_ECX + 0x1e) +
           ((local_8.s.HighPart - *(int *)(in_ECX + 0xe)) -
           (uint)(local_8.s.LowPart < *(uint *)(in_ECX + 10))) + (uint)CARRY4(uVar1,uVar2);
    }
    in_ECX[10] = '\0';
    in_ECX[0xb] = '\0';
    in_ECX[0xc] = '\0';
    in_ECX[0xd] = '\0';
    in_ECX[0xe] = '\0';
    in_ECX[0xf] = '\0';
    in_ECX[0x10] = '\0';
    in_ECX[0x11] = '\0';
    *(DWORD *)(in_ECX + 0x12) = local_8.s.LowPart;
    *(LONG *)(in_ECX + 0x16) = local_8.s.HighPart;
    in_ECX[1] = '\0';
  }
  return;
}

/* ---- 10092f40 FUN_10092f40  size=70  callers=1  [library] ----
 */
void FUN_10092f40(void)

{
  undefined4 uVar1;
  char *in_ECX;
  undefined4 uVar2;
  LARGE_INTEGER local_8;
  
  if ((*in_ECX != '\0') && (in_ECX[1] == '\0')) {
    uVar1 = *(int *)(in_ECX + 0xe);
    uVar2 = *(DWORD *)(in_ECX + 10);
    if (*(DWORD *)(in_ECX + 10) == 0 && *(int *)(in_ECX + 0xe) == 0) {
      QueryPerformanceCounter(&local_8);
      uVar1 = local_8.s.HighPart;
      uVar2 = local_8.s.LowPart;
    }
    *(undefined4 *)(in_ECX + 10) = uVar2;
    *(undefined4 *)(in_ECX + 0xe) = uVar1;
    *(undefined4 *)(in_ECX + 0x12) = uVar2;
    *(undefined4 *)(in_ECX + 0x16) = uVar1;
    in_ECX[1] = '\x01';
  }
  return;
}

/* ---- 10092f90 FUN_10092f90  size=43  callers=0  [library] ----
 */
void FUN_10092f90(void)

{
  uint uVar1;
  char *in_ECX;
  undefined8 uVar2;
  
  if (*in_ECX != '\0') {
    uVar2 = __alldiv(*(undefined4 *)(in_ECX + 2),*(undefined4 *)(in_ECX + 6),10,0);
    uVar1 = *(uint *)(in_ECX + 10);
    *(uint *)(in_ECX + 10) = uVar1 + (uint)uVar2;
    *(uint *)(in_ECX + 0xe) =
         *(int *)(in_ECX + 0xe) + (int)((ulonglong)uVar2 >> 0x20) + (uint)CARRY4(uVar1,(uint)uVar2);
  }
  return;
}

/* ---- 10092fc0 CDXUTTimer::GetAbsoluteTime  size=81  callers=3  [reversed] ----
 */
/* samp-re: reversed */

float10 CDXUTTimer::GetAbsoluteTime(void)

{
  char *in_ECX;
  LARGE_INTEGER local_8;
  
  if (*in_ECX == '\0') {
    return (float10)-1.0;
  }
  if ((int)*(longlong *)(in_ECX + 10) != 0 || *(int *)(in_ECX + 0xe) != 0) {
    return (float10)*(longlong *)(in_ECX + 10) / (float10)*(longlong *)(in_ECX + 2);
  }
  QueryPerformanceCounter(&local_8);
  return (float10)CONCAT44(local_8.s.HighPart,local_8.s.LowPart) /
         (float10)*(longlong *)(in_ECX + 2);
}

/* ---- 10093020 FUN_10093020  size=81  callers=1  [library] ----
 */
float10 FUN_10093020(void)

{
  undefined4 uVar1;
  char *in_ECX;
  undefined4 uVar2;
  LARGE_INTEGER local_8;
  
  if (*in_ECX == '\0') {
    return (float10)-1.0;
  }
  uVar1 = *(int *)(in_ECX + 0xe);
  uVar2 = *(uint *)(in_ECX + 10);
  if (*(uint *)(in_ECX + 10) == 0 && *(int *)(in_ECX + 0xe) == 0) {
    QueryPerformanceCounter(&local_8);
    uVar1 = local_8.s.HighPart;
    uVar2 = local_8.s.LowPart;
  }
  return (float10)CONCAT44((uVar1 - *(int *)(in_ECX + 0x1e)) -
                           (uint)((uint)uVar2 < *(uint *)(in_ECX + 0x1a)),
                           uVar2 - *(uint *)(in_ECX + 0x1a)) / (float10)*(longlong *)(in_ECX + 2);
}

/* ---- 10093080 FUN_10093080  size=99  callers=1  [library] ----
 */
float10 FUN_10093080(void)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  char *in_ECX;
  undefined4 uVar4;
  LARGE_INTEGER local_8;
  
  if (*in_ECX == '\0') {
    return (float10)-1.0;
  }
  uVar3 = *(int *)(in_ECX + 0xe);
  uVar4 = *(uint *)(in_ECX + 10);
  if (*(uint *)(in_ECX + 10) == 0 && *(int *)(in_ECX + 0xe) == 0) {
    QueryPerformanceCounter(&local_8);
    uVar3 = local_8.s.HighPart;
    uVar4 = local_8.s.LowPart;
  }
  iVar1 = *(int *)(in_ECX + 0x16);
  uVar2 = *(uint *)(in_ECX + 0x12);
  *(undefined4 *)(in_ECX + 0x12) = uVar4;
  *(undefined4 *)(in_ECX + 0x16) = uVar3;
  return (float10)CONCAT44((uVar3 - iVar1) - (uint)((uint)uVar4 < uVar2),uVar4 - uVar2) /
         (float10)*(longlong *)(in_ECX + 2);
}

/* ---- 100930f0 FUN_100930f0  size=4  callers=0  [library] ----
 */
undefined1 FUN_100930f0(void)

{
  int in_ECX;
  
  return *(undefined1 *)(in_ECX + 1);
}

/* ---- 10093100 DXUTMediaSearchPath  size=6  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined * DXUTMediaSearchPath(void)

{
  return &g_10143988;
}

/* ---- 10093120 FUN_10093120  size=5  callers=1  [library] ----
 */
undefined4 FUN_10093120(void)

{
  return 0;
}

/* ---- 10093130 FUN_10093130  size=265  callers=2  [library] ----
 */
void FUN_10093130(void)

{
  undefined4 *in_ECX;
  
  in_ECX[0x3a] = 0;
  in_ECX[0x39] = 0;
  in_ECX[0x38] = 0;
  in_ECX[0x3b] = 0x3f800000;
  in_ECX[0x3e] = 0;
  in_ECX[0x3d] = 0;
  in_ECX[0x3c] = 0;
  in_ECX[0x3f] = 0x3f800000;
  in_ECX[0xe] = 0;
  in_ECX[0xd] = 0;
  in_ECX[0xc] = 0;
  in_ECX[0xb] = 0;
  in_ECX[9] = 0;
  in_ECX[8] = 0;
  in_ECX[7] = 0;
  in_ECX[6] = 0;
  in_ECX[4] = 0;
  in_ECX[3] = 0;
  in_ECX[2] = 0;
  in_ECX[1] = 0;
  in_ECX[0xf] = 0x3f800000;
  in_ECX[10] = 0x3f800000;
  in_ECX[5] = 0x3f800000;
  *in_ECX = 0x3f800000;
  in_ECX[0x1e] = 0;
  in_ECX[0x1d] = 0;
  in_ECX[0x1c] = 0;
  in_ECX[0x1b] = 0;
  in_ECX[0x19] = 0;
  in_ECX[0x18] = 0;
  in_ECX[0x17] = 0;
  in_ECX[0x16] = 0;
  in_ECX[0x14] = 0;
  in_ECX[0x13] = 0;
  in_ECX[0x12] = 0;
  in_ECX[0x11] = 0;
  in_ECX[0x1f] = 0x3f800000;
  in_ECX[0x1a] = 0x3f800000;
  in_ECX[0x15] = 0x3f800000;
  in_ECX[0x10] = 0x3f800000;
  in_ECX[0x2e] = 0;
  in_ECX[0x2d] = 0;
  in_ECX[0x2c] = 0;
  in_ECX[0x2b] = 0;
  in_ECX[0x29] = 0;
  in_ECX[0x28] = 0;
  in_ECX[0x27] = 0;
  in_ECX[0x26] = 0;
  in_ECX[0x24] = 0;
  in_ECX[0x23] = 0;
  in_ECX[0x22] = 0;
  in_ECX[0x21] = 0;
  in_ECX[0x2f] = 0x3f800000;
  in_ECX[0x2a] = 0x3f800000;
  in_ECX[0x25] = 0x3f800000;
  in_ECX[0x20] = 0x3f800000;
  *(undefined1 *)(in_ECX + 0x40) = 0;
  in_ECX[0x37] = 0x3f800000;
  in_ECX[0x36] = 0x3f800000;
  return;
}

/* ---- 10093240 FUN_10093240  size=202  callers=2  [library] ----
 */
void FUN_10093240(float *param_1,float param_2,float param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  int in_ECX;
  
  fVar1 = -(((param_2 - (float)*(int *)(in_ECX + 0xc0)) - (float)(*(int *)(in_ECX + 200) / 2)) /
           ((float)*(int *)(in_ECX + 200) * *(float *)(in_ECX + 0xd8) * 0.5));
  fVar3 = ((param_3 - (float)*(int *)(in_ECX + 0xc4)) - (float)(*(int *)(in_ECX + 0xcc) / 2)) /
          ((float)*(int *)(in_ECX + 0xcc) * *(float *)(in_ECX + 0xd8) * 0.5);
  fVar2 = fVar1 * fVar1 + fVar3 * fVar3;
  if (1.0 < fVar2) {
    param_1[2] = 0.0;
    *param_1 = (1.0 / SQRT(fVar2)) * fVar1;
    param_1[1] = (1.0 / SQRT(fVar2)) * fVar3;
    return;
  }
  *param_1 = fVar1;
  param_1[2] = SQRT(1.0 - fVar2);
  param_1[1] = fVar3;
  return;
}

/* ---- 10093310 FUN_10093310  size=126  callers=1  [library] ----
 */
void FUN_10093310(float *param_1,float *param_2,float *param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  
  fVar1 = param_2[1];
  fVar2 = param_3[1];
  fVar3 = *param_2;
  fVar4 = *param_3;
  fVar5 = param_3[2];
  fVar6 = param_2[2];
  fVar7 = param_2[1];
  fVar8 = param_3[2];
  fVar9 = param_2[2];
  fVar10 = param_3[1];
  fVar11 = *param_2;
  fVar12 = param_3[1];
  fVar13 = param_2[1];
  fVar14 = *param_3;
  param_1[1] = *param_3 * param_2[2] - param_3[2] * *param_2;
  *param_1 = fVar7 * fVar8 - fVar9 * fVar10;
  param_1[2] = fVar11 * fVar12 - fVar13 * fVar14;
  param_1[3] = fVar5 * fVar6 + fVar3 * fVar4 + fVar1 * fVar2;
  return;
}

/* ---- 10093390 FUN_10093390  size=162  callers=1  [library] ----
 */
void FUN_10093390(int param_1,int param_2)

{
  undefined4 *puVar1;
  int in_ECX;
  undefined1 local_c [12];
  
  if ((*(int *)(in_ECX + 0xc0) <= param_1) &&
     (param_1 < *(int *)(in_ECX + 200) + *(int *)(in_ECX + 0xc0))) {
    if ((*(int *)(in_ECX + 0xc4) <= param_2) &&
       (param_2 < *(int *)(in_ECX + 0xcc) + *(int *)(in_ECX + 0xc4))) {
      *(undefined4 *)(in_ECX + 0xe0) = *(undefined4 *)(in_ECX + 0xf0);
      *(undefined4 *)(in_ECX + 0xe4) = *(undefined4 *)(in_ECX + 0xf4);
      *(undefined4 *)(in_ECX + 0xe8) = *(undefined4 *)(in_ECX + 0xf8);
      *(undefined4 *)(in_ECX + 0xec) = *(undefined4 *)(in_ECX + 0xfc);
      *(undefined1 *)(in_ECX + 0x100) = 1;
      puVar1 = (undefined4 *)FUN_10093240(local_c,(float)param_1,(float)param_2);
      *(undefined4 *)(in_ECX + 0x109) = *puVar1;
      *(undefined4 *)(in_ECX + 0x10d) = puVar1[1];
      *(undefined4 *)(in_ECX + 0x111) = puVar1[2];
    }
  }
  return;
}

/* ---- 10093440 FUN_10093440  size=149  callers=1  [library] ----
 */
void FUN_10093440(int param_1,int param_2)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int in_ECX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 local_20 [4];
  undefined1 local_10 [16];
  
  if (*(char *)(in_ECX + 0x100) != '\0') {
    puVar1 = (undefined4 *)FUN_10093240(local_20,(float)param_1,(float)param_2);
    *(undefined4 *)(in_ECX + 0x115) = *puVar1;
    *(undefined4 *)(in_ECX + 0x119) = puVar1[1];
    *(undefined4 *)(in_ECX + 0x11d) = puVar1[2];
    uVar2 = FUN_10093310(local_10,in_ECX + 0x109,(undefined4 *)(in_ECX + 0x115));
    D3DXQuaternionMultiply(local_20,in_ECX + 0xe0);
    *(undefined4 *)(in_ECX + 0xf0) = uVar2;
    *(undefined4 *)(in_ECX + 0xf4) = unaff_EDI;
    *(undefined4 *)(in_ECX + 0xf8) = unaff_ESI;
    *(undefined4 *)(in_ECX + 0xfc) = local_20[0];
  }
  return;
}

/* ---- 100934e0 FUN_100934e0  size=8  callers=1  [library] ----
 */
void FUN_100934e0(void)

{
  int in_ECX;
  
  *(undefined1 *)(in_ECX + 0x100) = 0;
  return;
}

/* ---- 10093680 FUN_10093680  size=244  callers=2  [library] ----
 */
void FUN_10093680(undefined4 *param_1,undefined4 *param_2)

{
  int in_ECX;
  float10 fVar1;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined1 local_40 [20];
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  
  if ((param_1 != (undefined4 *)0x0) && (param_2 != (undefined4 *)0x0)) {
    *(undefined4 *)(in_ECX + 0xc3) = *param_1;
    *(undefined4 *)(in_ECX + 199) = param_1[1];
    *(undefined4 *)(in_ECX + 0xcb) = param_1[2];
    *(undefined4 *)(in_ECX + 0xab) = *param_1;
    *(undefined4 *)(in_ECX + 0xaf) = param_1[1];
    *(undefined4 *)(in_ECX + 0xb3) = param_1[2];
    *(undefined4 *)(in_ECX + 0xcf) = *param_2;
    *(undefined4 *)(in_ECX + 0xd3) = param_2[1];
    *(undefined4 *)(in_ECX + 0xd7) = param_2[2];
    *(undefined4 *)(in_ECX + 0xb7) = *param_2;
    *(undefined4 *)(in_ECX + 0xbb) = param_2[1];
    *(undefined4 *)(in_ECX + 0xbf) = param_2[2];
    local_4c = 0;
    local_48 = 0x3f800000;
    local_44 = 0;
    D3DXMatrixLookAtLH(in_ECX + 4,param_1,param_2,&local_4c);
    MatrixInverse(local_40,0,in_ECX + 4);
    fVar1 = (float10)fpatan((float10)fStack_2c,(float10)fStack_24);
    *(float *)(in_ECX + 0xdb) = (float)fVar1;
    fVar1 = (float10)fpatan((float10)fStack_28,
                            SQRT((float10)fStack_2c * (float10)fStack_2c +
                                 (float10)fStack_24 * (float10)fStack_24));
    *(float *)(in_ECX + 0xdf) = (float)-fVar1;
  }
  return;
}

/* ---- 10093780 FUN_10093780  size=70  callers=1  [library] ----
 */
void FUN_10093780(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 0x11c) = param_1;
  *(undefined4 *)(in_ECX + 0x120) = param_2;
  *(undefined4 *)(in_ECX + 0x124) = param_3;
  *(undefined4 *)(in_ECX + 0x128) = param_4;
  D3DXMatrixPerspectiveFovLH(in_ECX + 0x44,param_1,param_2,param_3,param_4);
  return;
}

/* ---- 100937d0 FUN_100937d0  size=588  callers=0  [library] ----
 */
undefined4 FUN_100937d0(HWND param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  byte *pbVar1;
  POINT pt;
  POINT pt_00;
  POINT pt_01;
  uint uVar2;
  int iVar3;
  BOOL BVar4;
  int *in_ECX;
  int iVar5;
  
  if (0x205 < param_2) {
    switch(param_2) {
    case 0x206:
    case 0x207:
    case 0x209:
      goto switchD_10093977_caseD_206;
    case 0x208:
      goto switchD_10093977_caseD_208;
    case 0x20a:
      *(int *)((int)in_ECX + 0x9b) = (int)(short)((uint)param_3 >> 0x10) / 0x78;
      return 0;
    default:
      return 0;
    }
  }
  if (param_2 == 0x205) goto switchD_10093977_caseD_208;
  if (param_2 < 0x202) {
    if (param_2 != 0x201) {
      if (param_2 == 0x100) {
        iVar3 = (**(code **)(*in_ECX + 0x18))(param_3);
        if (iVar3 == 0xff) {
          return 0;
        }
        if ((*(byte *)(iVar3 + 0x84 + (int)in_ECX) & 1) != 0) {
          return 0;
        }
        *(undefined1 *)(iVar3 + 0x84 + (int)in_ECX) = 0x81;
        return 0;
      }
      if (param_2 != 0x101) {
        return 0;
      }
      uVar2 = (**(code **)(*in_ECX + 0x18))(param_3);
      if (uVar2 == 0xff) {
        return 0;
      }
      if (7 < uVar2) {
        return 0;
      }
      pbVar1 = (byte *)(uVar2 + 0x84 + (int)in_ECX);
      *pbVar1 = *pbVar1 & 0xfe;
      return 0;
    }
switchD_10093977_caseD_206:
    iVar5 = (int)(short)param_4;
    iVar3 = (int)(short)((uint)param_4 >> 0x10);
    if (((param_2 == 0x201) || (param_2 == 0x203)) &&
       (pt.y = iVar3, pt.x = iVar5, BVar4 = PtInRect((RECT *)((int)in_ECX + 0xe3),pt), BVar4 != 0))
    {
      *(undefined1 *)(in_ECX + 0x25) = 1;
      *(uint *)((int)in_ECX + 0x97) = *(uint *)((int)in_ECX + 0x97) | 1;
    }
    if (((param_2 == 0x207) || (param_2 == 0x209)) &&
       (pt_00.y = iVar3, pt_00.x = iVar5, BVar4 = PtInRect((RECT *)((int)in_ECX + 0xe3),pt_00),
       BVar4 != 0)) {
      *(undefined1 *)((int)in_ECX + 0x95) = 1;
      *(uint *)((int)in_ECX + 0x97) = *(uint *)((int)in_ECX + 0x97) | 2;
    }
    if (((param_2 == 0x204) || (param_2 == 0x206)) &&
       (pt_01.y = iVar3, pt_01.x = iVar5, BVar4 = PtInRect((RECT *)((int)in_ECX + 0xe3),pt_01),
       BVar4 != 0)) {
      *(undefined1 *)((int)in_ECX + 0x96) = 1;
      *(uint *)((int)in_ECX + 0x97) = *(uint *)((int)in_ECX + 0x97) | 4;
    }
    SetCapture(param_1);
    GetCursorPos((LPPOINT)(in_ECX + 0x23));
    return 1;
  }
  if (param_2 != 0x202) {
    if (param_2 < 0x203) {
      return 0;
    }
    if (0x204 < param_2) {
      return 0;
    }
    goto switchD_10093977_caseD_206;
  }
LAB_10093986:
  *(undefined1 *)(in_ECX + 0x25) = 0;
  uVar2 = *(uint *)((int)in_ECX + 0x97) & 0xfffffffe;
  goto LAB_100939c7;
switchD_10093977_caseD_208:
  if (param_2 == 0x202) goto LAB_10093986;
  if (param_2 == 0x208) {
    *(undefined1 *)((int)in_ECX + 0x95) = 0;
    uVar2 = *(uint *)((int)in_ECX + 0x97) & 0xfffffffd;
  }
  else {
    if (param_2 != 0x205) goto LAB_100939cd;
    *(undefined1 *)((int)in_ECX + 0x96) = 0;
    uVar2 = *(uint *)((int)in_ECX + 0x97) & 0xfffffffb;
  }
LAB_100939c7:
  *(uint *)((int)in_ECX + 0x97) = uVar2;
LAB_100939cd:
  if ((((char)in_ECX[0x25] == '\0') && (*(char *)((int)in_ECX + 0x96) == '\0')) &&
     (*(char *)((int)in_ECX + 0x95) == '\0')) {
    ReleaseCapture();
    return 0;
  }
  return 0;
}

/* ---- 10093a30 FUN_10093a30  size=272  callers=0  [library] ----
 */
void FUN_10093a30(void)

{
  int iVar1;
  int iVar2;
  float fVar3;
  HWND hWnd;
  int in_ECX;
  int Y;
  int X;
  tagRECT *lpRect;
  tagPOINT local_18;
  tagRECT local_10;
  
  GetCursorPos(&local_18);
  iVar1 = *(int *)(in_ECX + 0x8c);
  iVar2 = *(int *)(in_ECX + 0x90);
  *(LONG *)(in_ECX + 0x8c) = local_18.x;
  *(LONG *)(in_ECX + 0x90) = local_18.y;
  if (*(char *)(in_ECX + 0x150) != '\0') {
    lpRect = &local_10;
    hWnd = GetDesktopWindow();
    GetWindowRect(hWnd,lpRect);
    Y = (local_10.bottom - local_10.top) / 2;
    X = (local_10.right - local_10.left) / 2;
    SetCursorPos(X,Y);
    *(int *)(in_ECX + 0x8c) = X;
    *(int *)(in_ECX + 0x90) = Y;
  }
  fVar3 = 1.0 / *(float *)(in_ECX + 0xa7);
  *(float *)(in_ECX + 0x9f) =
       (1.0 - fVar3) * *(float *)(in_ECX + 0x9f) + (float)(local_18.x - iVar1) * fVar3;
  *(float *)(in_ECX + 0xa3) =
       (1.0 - fVar3) * *(float *)(in_ECX + 0xa3) + (float)(local_18.y - iVar2) * fVar3;
  *(float *)(in_ECX + 0x114) = *(float *)(in_ECX + 300) * *(float *)(in_ECX + 0x9f);
  *(float *)(in_ECX + 0x118) = *(float *)(in_ECX + 300) * *(float *)(in_ECX + 0xa3);
  return;
}

/* ---- 10093b40 FUN_10093b40  size=574  callers=0  [library] ----
 */
void FUN_10093b40(void)

{
  float fVar1;
  float fVar2;
  int in_ECX;
  float fVar3;
  float fVar4;
  float unaff_ESI;
  float local_18;
  float local_14;
  float local_10;
  float fStack_4;
  
  local_18 = 0.0;
  local_14 = 0.0;
  local_10 = 0.0;
  if (*(char *)(in_ECX + 0x135) != '\0') {
    if ((*(byte *)(in_ECX + 0x86) & 1) != 0) {
      local_10 = 1.0;
    }
    if ((*(byte *)(in_ECX + 0x87) & 1) != 0) {
      local_10 = local_10 - 1.0;
    }
    if (*(char *)(in_ECX + 0x136) != '\0') {
      if ((*(byte *)(in_ECX + 0x88) & 1) != 0) {
        local_14 = 1.0;
      }
      if ((*(byte *)(in_ECX + 0x89) & 1) != 0) {
        local_14 = local_14 - 1.0;
      }
    }
    if ((*(byte *)(in_ECX + 0x85) & 1) != 0) {
      local_18 = 1.0;
    }
    if ((*(byte *)(in_ECX + 0x84) & 1) != 0) {
      local_18 = local_18 - 1.0;
    }
  }
  D3DXVec3Normalize(&local_18);
  fVar2 = *(float *)(in_ECX + 0x130);
  fVar3 = (float)&local_18 * fVar2;
  fVar4 = unaff_ESI * fVar2;
  fVar2 = fVar2 * local_18;
  if (*(char *)(in_ECX + 0xff) != '\0') {
    if (0.0 < fVar2 * fVar2 + fVar4 * fVar4 + fVar3 * fVar3) {
      *(float *)(in_ECX + 0x10c) = *(float *)(in_ECX + 0x110);
      fVar1 = 1.0 / *(float *)(in_ECX + 0x110);
      *(float *)(in_ECX + 0xf3) = fVar3;
      *(float *)(in_ECX + 0xf7) = fVar4;
      *(float *)(in_ECX + 0xfb) = fVar2;
      *(float *)(in_ECX + 0x100) = fVar3 * fVar1;
      *(float *)(in_ECX + 0x104) = fVar4 * fVar1;
      *(float *)(in_ECX + 0x108) = fVar1 * fVar2;
      return;
    }
    if (0.0 < *(float *)(in_ECX + 0x10c)) {
      *(float *)(in_ECX + 0xf3) = *(float *)(in_ECX + 0xf3) - fStack_4 * *(float *)(in_ECX + 0x100);
      *(float *)(in_ECX + 0xf7) = *(float *)(in_ECX + 0xf7) - fStack_4 * *(float *)(in_ECX + 0x104);
      *(float *)(in_ECX + 0xfb) = *(float *)(in_ECX + 0xfb) - fStack_4 * *(float *)(in_ECX + 0x108);
      *(float *)(in_ECX + 0x10c) = *(float *)(in_ECX + 0x10c) - fStack_4;
      return;
    }
    fVar3 = 0.0;
    fVar4 = 0.0;
    fVar2 = 0.0;
  }
  *(float *)(in_ECX + 0xf3) = fVar3;
  *(float *)(in_ECX + 0xf7) = fVar4;
  *(float *)(in_ECX + 0xfb) = fVar2;
  return;
}

/* ---- 10093d80 FUN_10093d80  size=195  callers=0  [library] ----
 */
void FUN_10093d80(float *param_1)

{
  float fVar1;
  float fVar2;
  float fVar3;
  int in_ECX;
  
  if (*param_1 <= *(float *)(in_ECX + 0x138)) {
    fVar1 = *(float *)(in_ECX + 0x138);
  }
  else {
    fVar1 = *param_1;
  }
  *param_1 = fVar1;
  if (param_1[1] <= *(float *)(in_ECX + 0x13c)) {
    fVar2 = *(float *)(in_ECX + 0x13c);
  }
  else {
    fVar2 = param_1[1];
  }
  param_1[1] = fVar2;
  if (param_1[2] <= *(float *)(in_ECX + 0x140)) {
    fVar3 = *(float *)(in_ECX + 0x140);
  }
  else {
    fVar3 = param_1[2];
  }
  param_1[2] = fVar3;
  if (*(float *)(in_ECX + 0x144) <= fVar1) {
    fVar1 = *(float *)(in_ECX + 0x144);
  }
  *param_1 = fVar1;
  if (*(float *)(in_ECX + 0x148) <= fVar2) {
    fVar2 = *(float *)(in_ECX + 0x148);
  }
  param_1[1] = fVar2;
  if (*(float *)(in_ECX + 0x14c) <= fVar3) {
    param_1[2] = *(float *)(in_ECX + 0x14c);
    return;
  }
  param_1[2] = fVar3;
  return;
}

/* ---- 10093f30 FUN_10093f30  size=20  callers=1  [library] ----
 */
void FUN_10093f30(void)

{
  int *in_ECX;
  
  (**(code **)(*in_ECX + 0xc))((int)in_ECX + 0xab,(int)in_ECX + 0xb7);
  return;
}

/* ---- 10094520 FUN_10094520  size=434  callers=0  [library] ----
 */
void FUN_10094520(void)

{
  int in_ECX;
  
  FUN_10093f30();
  *(undefined4 *)(in_ECX + 0x484) = 0;
  *(undefined4 *)(in_ECX + 0x480) = 0;
  *(undefined4 *)(in_ECX + 0x47c) = 0;
  *(undefined4 *)(in_ECX + 0x478) = 0;
  *(undefined4 *)(in_ECX + 0x470) = 0;
  *(undefined4 *)(in_ECX + 0x46c) = 0;
  *(undefined4 *)(in_ECX + 0x468) = 0;
  *(undefined4 *)(in_ECX + 0x464) = 0;
  *(undefined4 *)(in_ECX + 0x45c) = 0;
  *(undefined4 *)(in_ECX + 0x458) = 0;
  *(undefined4 *)(in_ECX + 0x454) = 0;
  *(undefined4 *)(in_ECX + 0x450) = 0;
  *(undefined4 *)(in_ECX + 0x488) = 0x3f800000;
  *(undefined4 *)(in_ECX + 0x474) = 0x3f800000;
  *(undefined4 *)(in_ECX + 0x460) = 0x3f800000;
  *(undefined4 *)(in_ECX + 0x44c) = 0x3f800000;
  *(undefined4 *)(in_ECX + 0x448) = 0x3f800000;
  *(undefined4 *)(in_ECX + 0x434) = 0x3f800000;
  *(undefined4 *)(in_ECX + 0x420) = 0x3f800000;
  *(undefined4 *)(in_ECX + 0x40c) = 0x3f800000;
  *(undefined4 *)(in_ECX + 0x444) = 0;
  *(undefined4 *)(in_ECX + 0x440) = 0;
  *(undefined4 *)(in_ECX + 0x43c) = 0;
  *(undefined4 *)(in_ECX + 0x438) = 0;
  *(undefined4 *)(in_ECX + 0x430) = 0;
  *(undefined4 *)(in_ECX + 0x42c) = 0;
  *(undefined4 *)(in_ECX + 0x428) = 0;
  *(undefined4 *)(in_ECX + 0x424) = 0;
  *(undefined4 *)(in_ECX + 0x41c) = 0;
  *(undefined4 *)(in_ECX + 0x418) = 0;
  *(undefined4 *)(in_ECX + 0x414) = 0;
  *(undefined4 *)(in_ECX + 0x410) = 0;
  *(undefined4 *)(in_ECX + 0x408) = 0x3f800000;
  *(undefined4 *)(in_ECX + 0x3f4) = 0x3f800000;
  *(undefined4 *)(in_ECX + 0x3e0) = 0x3f800000;
  *(undefined4 *)(in_ECX + 0x3cc) = 0x3f800000;
  *(undefined4 *)(in_ECX + 0x404) = 0;
  *(undefined4 *)(in_ECX + 0x400) = 0;
  *(undefined4 *)(in_ECX + 0x3fc) = 0;
  *(undefined4 *)(in_ECX + 0x3f8) = 0;
  *(undefined4 *)(in_ECX + 0x3f0) = 0;
  *(undefined4 *)(in_ECX + 0x3ec) = 0;
  *(undefined4 *)(in_ECX + 1000) = 0;
  *(undefined4 *)(in_ECX + 0x3e4) = 0;
  *(undefined4 *)(in_ECX + 0x3dc) = 0;
  *(undefined4 *)(in_ECX + 0x3d8) = 0;
  *(undefined4 *)(in_ECX + 0x3d4) = 0;
  *(undefined4 *)(in_ECX + 0x3d0) = 0;
  *(undefined4 *)(in_ECX + 0x4e7) = 0x3f800000;
  *(undefined4 *)(in_ECX + 0x4d3) = 0x3f800000;
  *(undefined4 *)(in_ECX + 0x4bf) = 0x3f800000;
  *(undefined4 *)(in_ECX + 0x4ab) = 0x3f800000;
  *(undefined4 *)(in_ECX + 0x4e3) = 0;
  *(undefined4 *)(in_ECX + 0x4df) = 0;
  *(undefined4 *)(in_ECX + 0x4db) = 0;
  *(undefined4 *)(in_ECX + 0x4d7) = 0;
  *(undefined4 *)(in_ECX + 0x4cf) = 0;
  *(undefined4 *)(in_ECX + 0x4cb) = 0;
  *(undefined4 *)(in_ECX + 0x4c7) = 0;
  *(undefined4 *)(in_ECX + 0x4c3) = 0;
  *(undefined4 *)(in_ECX + 0x4bb) = 0;
  *(undefined4 *)(in_ECX + 0x4b7) = 0;
  *(undefined4 *)(in_ECX + 0x4b3) = 0;
  *(undefined4 *)(in_ECX + 0x4af) = 0;
  *(undefined4 *)(in_ECX + 0x49a) = *(undefined4 *)(in_ECX + 0x49e);
  FUN_10093130();
  FUN_10093130();
  return;
}

/* ---- 100946e0 FUN_100946e0  size=204  callers=0  [library] ----
 */
void FUN_100946e0(float *param_1,float *param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  int in_ECX;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 uStack_5c;
  undefined1 local_50 [76];
  
  FUN_10093680(param_1,param_2);
  local_6c = 0;
  local_68 = 0x3f800000;
  local_64 = 0;
  D3DXMatrixLookAtLH(local_50,param_1,param_2,&local_6c);
  D3DXQuaternionRotationMatrix(&local_60,local_50);
  *(undefined4 *)(in_ECX + 0x380) = local_68;
  *(undefined4 *)(in_ECX + 900) = local_64;
  *(undefined4 *)(in_ECX + 0x388) = local_60;
  *(undefined4 *)(in_ECX + 0x38c) = uStack_5c;
  fVar1 = *param_2;
  fVar2 = *param_1;
  fVar3 = param_2[1];
  fVar4 = param_1[1];
  fVar5 = param_2[2];
  fVar6 = param_1[2];
  *(undefined4 *)(in_ECX + 0x4a2) = 0x3f800000;
  *(undefined4 *)(in_ECX + 0x4a6) = 0x7f7fffff;
  *(undefined1 *)(in_ECX + 0x4aa) = 1;
  fVar1 = SQRT((fVar1 - fVar2) * (fVar1 - fVar2) +
               (fVar3 - fVar4) * (fVar3 - fVar4) + (fVar5 - fVar6) * (fVar5 - fVar6));
  *(float *)(in_ECX + 0x49a) = fVar1;
  *(float *)(in_ECX + 0x49e) = fVar1;
  return;
}

/* ---- 100949d0 FUN_100949d0  size=328  callers=0  [library] ----
 */
void FUN_100949d0(undefined4 *param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50 [19];
  
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  switch(param_2) {
  case 0:
    local_68 = 0x3f800000;
    local_6c = 0;
    break;
  case 1:
    local_60 = 0;
    local_68 = 0xbf800000;
    local_6c = local_60;
    break;
  case 2:
    local_74 = 0;
    local_6c = 0;
    local_70 = 0x3f800000;
    local_64 = 0;
    local_60 = 0xbf800000;
    goto LAB_10094ac1;
  case 3:
    local_74 = 0;
    local_6c = 0;
    local_70 = 0xbf800000;
    local_64 = 0;
    local_60 = 0x3f800000;
    goto LAB_10094ac1;
  case 4:
    local_60 = 0x3f800000;
    goto LAB_10094a9d;
  case 5:
    local_60 = 0xbf800000;
LAB_10094a9d:
    local_68 = 0;
    local_6c = local_60;
    break;
  default:
    goto switchD_100949f9_default;
  }
  local_70 = 0;
  local_64 = 0x3f800000;
  local_60 = 0;
  local_74 = local_68;
LAB_10094ac1:
  local_68 = 0;
  local_80 = 0;
  local_7c = local_64;
  local_78 = local_60;
switchD_100949f9_default:
  D3DXMatrixLookAtLH(local_50,&local_5c,&local_74,&local_80);
  puVar2 = local_50;
  for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
    *param_1 = *puVar2;
    puVar2 = puVar2 + 1;
    param_1 = param_1 + 1;
  }
  return;
}

/* ---- 10094b30 FUN_10094b30  size=738  callers=4  [library] ----
 * strings: 'D3DFMT_UNKNOWN'; 'D3DFMT_R8G8B8'; 'D3DFMT_A8R8G8B8'; 'D3DFMT_X8R8G8B8'; 'D3DFMT_R5G6B5'; 'D3DFMT_X1R5G5B5'; 'D3DFMT_A1R5G5B5'; 'D3DFMT_A4R4G4B4'
 */
char * FUN_10094b30(int param_1,char param_2)

{
  char *pcVar1;
  int iVar2;
  char *_Str;
  
  if (param_1 < 0x44) {
    if (param_1 == 0x43) {
      _Str = "D3DFMT_A2W10V10U10";
      goto LAB_10094de5;
    }
    switch(param_1) {
    case 0:
      _Str = "D3DFMT_UNKNOWN";
      break;
    default:
      goto switchD_10094b54_caseD_1;
    case 0x14:
      _Str = "D3DFMT_R8G8B8";
      break;
    case 0x15:
      _Str = "D3DFMT_A8R8G8B8";
      break;
    case 0x16:
      _Str = "D3DFMT_X8R8G8B8";
      break;
    case 0x17:
      _Str = "D3DFMT_R5G6B5";
      break;
    case 0x18:
      _Str = "D3DFMT_X1R5G5B5";
      break;
    case 0x19:
      _Str = "D3DFMT_A1R5G5B5";
      break;
    case 0x1a:
      _Str = "D3DFMT_A4R4G4B4";
      break;
    case 0x1b:
      _Str = "D3DFMT_R3G3B2";
      break;
    case 0x1c:
      _Str = "D3DFMT_A8";
      break;
    case 0x1d:
      _Str = "D3DFMT_A8R3G3B2";
      break;
    case 0x1e:
      _Str = "D3DFMT_X4R4G4B4";
      break;
    case 0x1f:
      _Str = "D3DFMT_A2B10G10R10";
      break;
    case 0x20:
      _Str = "D3DFMT_A8B8G8R8";
      break;
    case 0x21:
      _Str = "D3DFMT_X8B8G8R8";
      break;
    case 0x22:
      _Str = "D3DFMT_G16R16";
      break;
    case 0x23:
      _Str = "D3DFMT_A2R10G10B10";
      break;
    case 0x24:
      _Str = "D3DFMT_A16B16G16R16";
      break;
    case 0x28:
      _Str = "D3DFMT_A8P8";
      break;
    case 0x29:
      _Str = "D3DFMT_P8";
      break;
    case 0x32:
      _Str = "D3DFMT_L8";
      break;
    case 0x33:
      _Str = "D3DFMT_A8L8";
      break;
    case 0x34:
      _Str = "D3DFMT_A4L4";
      break;
    case 0x3c:
      _Str = "D3DFMT_V8U8";
      break;
    case 0x3d:
      _Str = "D3DFMT_L6V5U5";
      break;
    case 0x3e:
      _Str = "D3DFMT_X8L8V8U8";
      break;
    case 0x3f:
      _Str = "D3DFMT_Q8W8V8U8";
      break;
    case 0x40:
      _Str = "D3DFMT_V16U16";
    }
    goto LAB_10094de5;
  }
  if (param_1 < 0x65) {
    if (param_1 == 100) {
      _Str = "D3DFMT_VERTEXDATA";
      goto LAB_10094de5;
    }
    switch(param_1) {
    case 0x46:
      _Str = "D3DFMT_D16_LOCKABLE";
      break;
    case 0x47:
      _Str = "D3DFMT_D32";
      break;
    default:
      goto switchD_10094b54_caseD_1;
    case 0x49:
      _Str = "D3DFMT_D15S1";
      break;
    case 0x4b:
      _Str = "D3DFMT_D24S8";
      break;
    case 0x4d:
      _Str = "D3DFMT_D24X8";
      break;
    case 0x4f:
      _Str = "D3DFMT_D24X4S4";
      break;
    case 0x50:
      _Str = "D3DFMT_D16";
      break;
    case 0x51:
      _Str = "D3DFMT_L16";
    }
    goto LAB_10094de5;
  }
  if (param_1 < 0x76) {
    if (param_1 == 0x75) {
      _Str = "D3DFMT_CxV8U8";
      goto LAB_10094de5;
    }
    switch(param_1) {
    case 0x65:
      _Str = "D3DFMT_INDEX16";
      break;
    case 0x66:
      _Str = "D3DFMT_INDEX32";
      break;
    default:
      goto switchD_10094b54_caseD_1;
    case 0x6e:
      _Str = "D3DFMT_Q16W16V16U16";
      break;
    case 0x6f:
      _Str = "D3DFMT_R16F";
      break;
    case 0x70:
      _Str = "D3DFMT_G16R16F";
      break;
    case 0x71:
      _Str = "D3DFMT_A16B16G16R16F";
      break;
    case 0x72:
      _Str = "D3DFMT_R32F";
      break;
    case 0x73:
      _Str = "D3DFMT_G32R32F";
      break;
    case 0x74:
      _Str = "D3DFMT_A32B32G32R32F";
    }
  }
  else {
    if (param_1 < 0x33545845) {
      if (param_1 == 0x33545844) {
        _Str = "D3DFMT_DXT3";
        goto LAB_10094de5;
      }
      if (param_1 < 0x32545845) {
        if (param_1 == 0x32545844) {
          _Str = "D3DFMT_DXT2";
          goto LAB_10094de5;
        }
        if (param_1 == 0x3154454d) {
          _Str = "D3DFMT_MULTI2_ARGB8";
          goto LAB_10094de5;
        }
        if (param_1 == 0x31545844) {
          _Str = "D3DFMT_DXT1";
          goto LAB_10094de5;
        }
      }
      else if (param_1 == 0x32595559) {
        _Str = "D3DFMT_YUY2";
        goto LAB_10094de5;
      }
    }
    else {
      if (param_1 == 0x34545844) {
        _Str = "D3DFMT_DXT4";
        goto LAB_10094de5;
      }
      if (param_1 == 0x35545844) {
        _Str = "D3DFMT_DXT5";
        goto LAB_10094de5;
      }
      if (param_1 == 0x59565955) {
        _Str = "D3DFMT_UYVY";
        goto LAB_10094de5;
      }
    }
switchD_10094b54_caseD_1:
    _Str = "Unknown format";
  }
LAB_10094de5:
  if ((param_2 == '\0') && (pcVar1 = _strstr(_Str,"D3DFMT_"), pcVar1 != (char *)0x0)) {
    iVar2 = lstrlenA("D3DFMT_");
    return _Str + iVar2;
  }
  return _Str;
}

/* ---- 10094f50 FUN_10094f50  size=1  callers=1  [library] ----
 */
void FUN_10094f50(void)

{
  return;
}

/* ---- 10095010 FUN_10095010  size=379  callers=0  [library] ----
 */
int FUN_10095010(undefined4 param_1)

{
  int iVar1;
  int *in_ECX;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  tagRECT local_10;
  
  if (*in_ECX == 0) {
    return -0x7ff8ffa9;
  }
  SetRect(&local_10,in_ECX[6],in_ECX[7],0,0);
  if ((float)in_ECX[2] < 1.0) {
    if ((float)in_ECX[2] < 0.0 == ((float)in_ECX[2] == 0.0)) {
      uVar3 = FUN_100c7c84();
    }
    else {
      uVar3 = 0;
    }
  }
  else {
    uVar3 = 0xff;
  }
  if ((float)in_ECX[3] < 1.0) {
    if ((float)in_ECX[3] < 0.0 == ((float)in_ECX[3] == 0.0)) {
      uVar2 = FUN_100c7c84();
    }
    else {
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 0xff;
  }
  if ((float)in_ECX[4] < 1.0) {
    if ((float)in_ECX[4] < 0.0 == ((float)in_ECX[4] == 0.0)) {
      uVar4 = FUN_100c7c84();
    }
    else {
      uVar4 = 0;
    }
  }
  else {
    uVar4 = 0xff;
  }
  if ((float)in_ECX[5] < 1.0) {
    if ((float)in_ECX[5] < 0.0 == ((float)in_ECX[5] == 0.0)) {
      iVar1 = FUN_100c7c84();
    }
    else {
      iVar1 = 0;
    }
  }
  else {
    iVar1 = 0xff;
  }
  iVar1 = (**(code **)(*(int *)*in_ECX + 0x38))
                    ((int *)*in_ECX,in_ECX[1],param_1,0xffffffff,&local_10,0x100,
                     ((iVar1 << 8 | uVar3) << 8 | uVar2) << 8 | uVar4);
  if (-1 < iVar1) {
    in_ECX[7] = in_ECX[7] + in_ECX[8];
    iVar1 = 0;
  }
  return iVar1;
}

/* ---- 10095320 FUN_10095320  size=95  callers=0  [library] ----
 */
undefined4 FUN_10095320(int param_1)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = *(int *)(param_1 + 0x1c);
  *(undefined4 *)(in_ECX + 0x158) = *(undefined4 *)(param_1 + 0x18);
  *(int *)(in_ECX + 0x15c) = iVar1;
  *(undefined4 *)(in_ECX + 0x168) = 0x3f666666;
  *(float *)(in_ECX + 0x160) = (float)*(int *)(in_ECX + 0x158) * 0.5;
  *(float *)(in_ECX + 0x164) = (float)iVar1 * 0.5;
  return 0;
}

/* ---- 100953e0 FUN_100953e0  size=529  callers=0  [library] ----
 * strings: 'RenderWith1LightNoTexture'; 'g_MaterialDiffuseColor'
 */
undefined4 FUN_100953e0(void)

{
  float fVar1;
  int in_ECX;
  int iVar2;
  int **ppiVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *in_stack_00000014;
  undefined4 in_stack_00000018;
  int *in_stack_0000001c;
  undefined1 *puVar6;
  undefined1 *puStack_2d0;
  char **ppcStack_2cc;
  char **ppcStack_2c8;
  undefined1 *puStack_2c4;
  undefined4 uStack_2c0;
  undefined1 *puStack_2bc;
  int *apiStack_2b8 [2];
  char *pcStack_2b0;
  undefined1 *puStack_2ac;
  int *piStack_2a8;
  char *pcStack_2a4;
  undefined4 auStack_28c [3];
  undefined1 auStack_280 [16];
  undefined1 auStack_270 [32];
  undefined4 auStack_250 [4];
  undefined1 auStack_240 [8];
  undefined1 auStack_238 [4];
  undefined1 auStack_234 [36];
  undefined4 auStack_210 [6];
  undefined4 auStack_1f8 [16];
  undefined1 auStack_1b8 [44];
  undefined1 auStack_18c [32];
  undefined1 auStack_16c [16];
  undefined1 auStack_15c [48];
  undefined1 auStack_12c [32];
  undefined4 auStack_10c [18];
  undefined4 uStack_c4;
  undefined1 auStack_c0 [20];
  undefined1 auStack_ac [168];
  
  puVar4 = in_stack_00000014;
  puVar5 = (undefined4 *)(in_ECX + 0x1d8);
  for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar5 = *puVar4;
    puVar4 = puVar4 + 1;
    puVar5 = puVar5 + 1;
  }
  pcStack_2a4 = "RenderWith1LightNoTexture";
  piStack_2a8 = DAT_1014395c;
  puStack_2ac = (undefined1 *)0x10095418;
  (**(code **)(*DAT_1014395c + 0xe8))();
  puStack_2ac = &stack0x00000004;
  pcStack_2b0 = "g_MaterialDiffuseColor";
  apiStack_2b8[1] = DAT_1014395c;
  apiStack_2b8[0] = (int *)0x1009542f;
  (**(code **)(*DAT_1014395c + 0x88))();
  apiStack_2b8[0] = in_stack_0000001c;
  puStack_2bc = auStack_270;
  uStack_2c0 = 0x1009543d;
  D3DXVec3Normalize();
  uStack_2c0 = 0x40490fdb;
  puStack_2c4 = auStack_ac;
  piStack_2a8 = (int *)0x0;
  pcStack_2a4 = (char *)0x0;
  ppcStack_2c8 = (char **)0x1009547f;
  D3DXMatrixRotationX();
  ppcStack_2c8 = &pcStack_2a4;
  ppcStack_2cc = &pcStack_2b0;
  puStack_2d0 = (undefined1 *)(in_ECX + 0x1cc);
  D3DXMatrixLookAtLH(auStack_234);
  puStack_2d0 = auStack_234;
  ppcStack_2cc = (char **)0x0;
  ppcStack_2c8 = (char **)puStack_2d0;
  MatrixInverse();
  MatrixMultiply(auStack_280,auStack_c0,auStack_240);
  fVar1 = *(float *)(in_ECX + 0x80);
  pcStack_2b0 = (char *)(fVar1 * *(float *)(in_ECX + 0x1cc));
  puVar4 = auStack_28c;
  puVar5 = auStack_10c;
  for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar5 = *puVar4;
    puVar4 = puVar4 + 1;
    puVar5 = puVar5 + 1;
  }
  puStack_2ac = (undefined1 *)(fVar1 * *(float *)(in_ECX + 0x1d0));
  D3DXMatrixTranslation(auStack_18c,pcStack_2b0,puStack_2ac,fVar1 * *(float *)(in_ECX + 0x1d4));
  fVar1 = *(float *)(in_ECX + 0x80) * 0.2;
  D3DXMatrixScaling(auStack_15c,fVar1,fVar1,fVar1);
  puVar6 = auStack_12c;
  MatrixMultiply(&puStack_2ac,puVar6,auStack_16c);
  ppiVar3 = apiStack_2b8;
  puVar4 = auStack_1f8;
  for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = *ppiVar3;
    ppiVar3 = ppiVar3 + 1;
    puVar4 = puVar4 + 1;
  }
  MatrixMultiply(auStack_238,auStack_1f8,auStack_1b8);
  puVar4 = auStack_250 + 3;
  puVar5 = &uStack_c4;
  for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar5 = *puVar4;
    puVar4 = puVar4 + 1;
    puVar5 = puVar5 + 1;
  }
  MatrixMultiply(auStack_250 + 3,&uStack_c4,puVar6);
  puVar4 = auStack_250;
  puVar5 = auStack_210;
  for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar5 = *puVar4;
    puVar4 = puVar4 + 1;
    puVar5 = puVar5 + 1;
  }
  MatrixMultiply(&puStack_2d0,auStack_210,in_stack_00000018);
  return 0;
}

/* ---- 10095600 FUN_10095600  size=470  callers=1  [library] ----
 */
undefined4 FUN_10095600(void)

{
  float *pfVar1;
  float *in_ECX;
  int iVar2;
  undefined4 *puVar3;
  float *pfVar4;
  undefined4 *puVar5;
  float *pfStack_278;
  undefined1 *puStack_274;
  undefined4 uStack_270;
  float *pfStack_26c;
  undefined1 *puStack_268;
  undefined4 uStack_264;
  float *pfStack_260;
  undefined1 local_240 [20];
  undefined1 auStack_22c [12];
  float afStack_220 [13];
  undefined4 auStack_1ec [3];
  undefined1 auStack_1e0 [40];
  undefined4 auStack_1b8 [3];
  undefined1 auStack_1ac [52];
  undefined4 auStack_178 [19];
  undefined4 auStack_12c [10];
  undefined4 auStack_104 [3];
  undefined1 auStack_f8 [88];
  undefined1 auStack_a0 [20];
  undefined1 auStack_8c [8];
  undefined4 auStack_84 [33];
  
  uStack_264 = 0;
  puStack_268 = local_240;
  pfStack_26c = (float *)0x1009561f;
  pfStack_260 = in_ECX + 0x76;
  MatrixInverse();
  pfStack_26c = in_ECX + 0x10;
  uStack_270 = 0;
  puStack_274 = auStack_8c;
  afStack_220[3] = 0.0;
  afStack_220[2] = 0.0;
  afStack_220[1] = 0.0;
  pfStack_278 = (float *)0x1009564a;
  MatrixInverse();
  pfStack_278 = in_ECX + 0x60;
  pfVar1 = (float *)D3DXMatrixRotationQuaternion(in_ECX + 0x24);
  pfVar4 = afStack_220;
  for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
    *pfVar4 = *pfVar1;
    pfVar1 = pfVar1 + 1;
    pfVar4 = pfVar4 + 1;
  }
  pfVar1 = afStack_220;
  pfVar4 = in_ECX + 0x10;
  for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
    *pfVar4 = *pfVar1;
    pfVar1 = pfVar1 + 1;
    pfVar4 = pfVar4 + 1;
  }
  MatrixMultiply(auStack_1e0,in_ECX + 0x76,auStack_a0);
  puVar3 = auStack_1ec;
  puVar5 = auStack_12c;
  for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar5 = *puVar3;
    puVar3 = puVar3 + 1;
    puVar5 = puVar5 + 1;
  }
  MatrixMultiply(auStack_1ac,auStack_12c,auStack_22c);
  puVar3 = auStack_1b8;
  puVar5 = auStack_178;
  for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar5 = *puVar3;
    puVar3 = puVar3 + 1;
    puVar5 = puVar5 + 1;
  }
  MatrixMultiply(auStack_f8,auStack_178,&pfStack_278);
  puVar3 = auStack_104;
  puVar5 = auStack_84;
  for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar5 = *puVar3;
    puVar3 = puVar3 + 1;
    puVar5 = puVar5 + 1;
  }
  MatrixMultiply();
  pfVar1 = in_ECX + 4;
  D3DXVec3Normalize();
  *pfVar1 = in_ECX[9] * in_ECX[2] - in_ECX[10] * in_ECX[1];
  in_ECX[5] = in_ECX[10] * *in_ECX - in_ECX[8] * in_ECX[2];
  in_ECX[6] = in_ECX[8] * in_ECX[1] - *in_ECX * in_ECX[9];
  D3DXVec3Normalize(pfVar1,pfVar1);
  in_ECX[8] = in_ECX[6] * in_ECX[1] - in_ECX[5] * in_ECX[2];
  in_ECX[9] = *pfVar1 * in_ECX[2] - in_ECX[6] * *in_ECX;
  in_ECX[10] = *in_ECX * in_ECX[5] - *pfVar1 * in_ECX[1];
  D3DXVec3TransformNormal(in_ECX + 0x73,in_ECX + 0x70);
  return 0;
}

/* ---- 100958d0 CacheTextureArray::Remove  size=84  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CacheTextureArray::Remove(int param_1)

{
  int *in_ECX;
  void *_Dst;
  
  if ((-1 < param_1) && (param_1 < in_ECX[1])) {
    _Dst = (void *)(param_1 * 0x130 + *in_ECX);
    _memmove(_Dst,(void *)((int)_Dst + 0x130),(in_ECX[1] - param_1) * 0x130 - 0x130);
    in_ECX[1] = in_ECX[1] + -1;
    return 0;
  }
  return 0x80070057;
}

/* ---- 10095930 CacheEffectArray::Remove  size=84  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CacheEffectArray::Remove(int param_1)

{
  int *in_ECX;
  void *_Dst;
  
  if ((-1 < param_1) && (param_1 < in_ECX[1])) {
    _Dst = (void *)(param_1 * 0x114 + *in_ECX);
    _memmove(_Dst,(void *)((int)_Dst + 0x114),(in_ECX[1] - param_1) * 0x114 - 0x114);
    in_ECX[1] = in_ECX[1] + -1;
    return 0;
  }
  return 0x80070057;
}

/* ---- 10095990 CacheFontArray::Remove  size=73  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CacheFontArray::Remove(int param_1)

{
  int *in_ECX;
  void *_Dst;
  
  if ((-1 < param_1) && (param_1 < in_ECX[1])) {
    _Dst = (void *)(param_1 * 0x3c + *in_ECX);
    _memmove(_Dst,(void *)((int)_Dst + 0x3c),(in_ECX[1] - param_1) * 0x3c - 0x3c);
    in_ECX[1] = in_ECX[1] + -1;
    return 0;
  }
  return 0x80070057;
}

/* ---- 10095a10 CacheTextureArray::SetSizeInternal  size=143  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CacheTextureArray::SetSizeInternal(int param_1)

{
  int iVar1;
  void *pvVar2;
  undefined4 *in_ECX;
  int iVar3;
  
  if (param_1 < 0) {
    return 0x80070057;
  }
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[2] = 0;
    in_ECX[1] = 0;
    return 0;
  }
  if (((void *)*in_ECX == (void *)0x0) || ((int)in_ECX[2] < param_1)) {
    iVar1 = in_ECX[2];
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1;
    }
    if (param_1 <= iVar1 + iVar3) {
      param_1 = iVar1 + iVar3;
    }
    pvVar2 = crt::Realloc((void *)*in_ECX,param_1 * 0x130);
    if (pvVar2 == (void *)0x0) {
      return 0x8007000e;
    }
    *in_ECX = pvVar2;
    in_ECX[2] = param_1;
  }
  return 0;
}

/* ---- 10095aa0 CacheEffectArray::SetSizeInternal  size=143  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CacheEffectArray::SetSizeInternal(int param_1)

{
  int iVar1;
  void *pvVar2;
  undefined4 *in_ECX;
  int iVar3;
  
  if (param_1 < 0) {
    return 0x80070057;
  }
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[2] = 0;
    in_ECX[1] = 0;
    return 0;
  }
  if (((void *)*in_ECX == (void *)0x0) || ((int)in_ECX[2] < param_1)) {
    iVar1 = in_ECX[2];
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1;
    }
    if (param_1 <= iVar1 + iVar3) {
      param_1 = iVar1 + iVar3;
    }
    pvVar2 = crt::Realloc((void *)*in_ECX,param_1 * 0x114);
    if (pvVar2 == (void *)0x0) {
      return 0x8007000e;
    }
    *in_ECX = pvVar2;
    in_ECX[2] = param_1;
  }
  return 0;
}

/* ---- 10095b30 CacheFontArray::SetSizeInternal  size=140  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CacheFontArray::SetSizeInternal(int param_1)

{
  int iVar1;
  void *pvVar2;
  undefined4 *in_ECX;
  int iVar3;
  
  if (param_1 < 0) {
    return 0x80070057;
  }
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[2] = 0;
    in_ECX[1] = 0;
    return 0;
  }
  if (((void *)*in_ECX == (void *)0x0) || ((int)in_ECX[2] < param_1)) {
    iVar1 = in_ECX[2];
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1;
    }
    if (param_1 <= iVar1 + iVar3) {
      param_1 = iVar1 + iVar3;
    }
    pvVar2 = crt::Realloc((void *)*in_ECX,param_1 * 0x3c);
    if (pvVar2 == (void *)0x0) {
      return 0x8007000e;
    }
    *in_ECX = pvVar2;
    in_ECX[2] = param_1;
  }
  return 0;
}

/* ---- 10095bc0 FUN_10095bc0  size=142  callers=1  [library] ----
 */
undefined4 FUN_10095bc0(int param_1)

{
  int iVar1;
  void *pvVar2;
  undefined4 *in_ECX;
  int iVar3;
  
  if (param_1 < 0) {
    return 0x80070057;
  }
  if (param_1 == 0) {
    if ((void *)*in_ECX != (void *)0x0) {
      crt::free((void *)*in_ECX);
      *in_ECX = 0;
    }
    in_ECX[2] = 0;
    in_ECX[1] = 0;
    return 0;
  }
  if (((void *)*in_ECX == (void *)0x0) || ((int)in_ECX[2] < param_1)) {
    iVar1 = in_ECX[2];
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1;
    }
    if (param_1 <= iVar1 + iVar3) {
      param_1 = iVar1 + iVar3;
    }
    pvVar2 = crt::Realloc((void *)*in_ECX,param_1 * 4);
    if (pvVar2 == (void *)0x0) {
      return 0x8007000e;
    }
    *in_ECX = pvVar2;
    in_ECX[2] = param_1;
  }
  return 0;
}

/* ---- 10095ca0 DXUTGetGlobalTimer  size=37  callers=7  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined * DXUTGetGlobalTimer(void)

{
  if ((_g_10143AB0 & 1) == 0) {
    _g_10143AB0 = _g_10143AB0 | 1;
    CDXUTTimer::CDXUTTimer();
  }
  return &g_10143A8C;
}

/* ---- 10096030 DXUTFindMediaSearchTypicalDirs  size=346  callers=1  [reversed] ----
 * strings: '..\\%s'; '..\\..\\%s'; '..\\..\\%s'; '%s\\%s'; '%s\\..\\%s'; '%s\\..\\..\\%s'; '%s\\..\\%s\\%s'; '%s\\..\\..\\%s\\%s'
 */
/* samp-re: reversed */

undefined4
DXUTFindMediaSearchTypicalDirs
          (LPCSTR param_1,uint param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5)

{
  DWORD DVar1;
  char *pcVar2;
  
  if (param_2 < 0x80000000) {
    StringCopyWorkerA(param_1,param_2,param_3);
  }
  DVar1 = GetFileAttributesA(param_1);
  if (DVar1 == 0xffffffff) {
    StringCchPrintfA(param_1,param_2,"..\\%s",param_3);
    DVar1 = GetFileAttributesA(param_1);
    if (DVar1 == 0xffffffff) {
      StringCchPrintfA(param_1,param_2,"..\\..\\%s",param_3);
      DVar1 = GetFileAttributesA(param_1);
      if (DVar1 == 0xffffffff) {
        StringCchPrintfA(param_1,param_2,"..\\..\\%s",param_3);
        DVar1 = GetFileAttributesA(param_1);
        if (DVar1 == 0xffffffff) {
          StringCchPrintfA(param_1,param_2,"%s\\%s",param_4,param_3);
          DVar1 = GetFileAttributesA(param_1);
          if (DVar1 == 0xffffffff) {
            StringCchPrintfA(param_1,param_2,"%s\\..\\%s",param_4,param_3);
            DVar1 = GetFileAttributesA(param_1);
            if (DVar1 == 0xffffffff) {
              StringCchPrintfA(param_1,param_2,"%s\\..\\..\\%s",param_4,param_3);
              DVar1 = GetFileAttributesA(param_1);
              if (DVar1 == 0xffffffff) {
                StringCchPrintfA(param_1,param_2,"%s\\..\\%s\\%s",param_4,param_5,param_3);
                DVar1 = GetFileAttributesA(param_1);
                if (DVar1 == 0xffffffff) {
                  StringCchPrintfA(param_1,param_2,"%s\\..\\..\\%s\\%s",param_4,param_5,param_3);
                  DVar1 = GetFileAttributesA(param_1);
                  if (DVar1 == 0xffffffff) {
                    pcVar2 = (char *)DXUTMediaSearchPath();
                    if (*pcVar2 != '\0') {
                      StringCchPrintfA(param_1,param_2,&DAT_100ea8ac,pcVar2,param_3);
                      DVar1 = GetFileAttributesA(param_1);
                      if (DVar1 != 0xffffffff) {
                        return 1;
                      }
                    }
                    return 0;
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  return 1;
}

/* ---- 10096190 DXUTFindMediaSearchParentDirs  size=306  callers=1  [reversed] ----
 * strings: '%s\\%s'; '%s\\..'
 */
/* samp-re: reversed */

undefined4
DXUTFindMediaSearchParentDirs(undefined4 param_1,uint param_2,LPCSTR param_3,undefined4 param_4)

{
  DWORD DVar1;
  int iVar2;
  undefined4 *puVar3;
  LPSTR local_324;
  CHAR local_320;
  undefined4 local_31f;
  CHAR local_218;
  undefined4 local_217;
  CHAR local_110;
  undefined4 local_10f;
  
  local_320 = '\0';
  puVar3 = &local_31f;
  for (iVar2 = 0x40; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  *(undefined2 *)puVar3 = 0;
  *(undefined1 *)((int)puVar3 + 2) = 0;
  local_218 = '\0';
  puVar3 = &local_217;
  for (iVar2 = 0x40; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  *(undefined2 *)puVar3 = 0;
  *(undefined1 *)((int)puVar3 + 2) = 0;
  local_110 = '\0';
  puVar3 = &local_10f;
  for (iVar2 = 0x40; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  *(undefined2 *)puVar3 = 0;
  *(undefined1 *)((int)puVar3 + 2) = 0;
  local_324 = (char *)0x0;
  GetFullPathNameA(param_3,0x104,&local_320,&local_324);
  while ((local_324 != (char *)0x0 && (*local_324 != '\0'))) {
    StringCchPrintfA(&local_218,0x104,"%s\\%s",&local_320,param_4);
    DVar1 = GetFileAttributesA(&local_218);
    if (DVar1 != 0xffffffff) {
      if (param_2 < 0x80000000) {
        StringCopyWorkerA(param_1,param_2,&local_218);
      }
      return 1;
    }
    StringCchPrintfA(&local_110,0x104,"%s\\..",&local_320);
    GetFullPathNameA(&local_110,0x104,&local_320,&local_324);
  }
  return 0;
}

/* ---- 100962d0 FUN_100962d0  size=228  callers=2  [library] ----
 */
void FUN_100962d0(void)

{
  HWND hWnd;
  int in_ECX;
  tagRECT *lpRect;
  tagRECT local_10;
  
  FUN_10093130();
  *(undefined4 *)(in_ECX + 0x109) = 0;
  *(undefined4 *)(in_ECX + 0x10d) = 0;
  *(undefined4 *)(in_ECX + 0x111) = 0;
  *(undefined4 *)(in_ECX + 0x115) = 0;
  *(undefined4 *)(in_ECX + 0x119) = 0;
  *(undefined4 *)(in_ECX + 0x11d) = 0;
  lpRect = &local_10;
  *(undefined4 *)(in_ECX + 0xc4) = 0;
  *(undefined4 *)(in_ECX + 0xc0) = 0;
  hWnd = GetForegroundWindow();
  GetClientRect(hWnd,lpRect);
  *(LONG *)(in_ECX + 200) = local_10.right;
  *(LONG *)(in_ECX + 0xcc) = local_10.bottom;
  *(undefined4 *)(in_ECX + 0xd8) = 0x3f666666;
  *(float *)(in_ECX + 0xd0) = (float)local_10.right * 0.5;
  *(float *)(in_ECX + 0xd4) = (float)local_10.bottom * 0.5;
  return;
}

/* ---- 100963c0 FUN_100963c0  size=482  callers=2  [library] ----
 */
void FUN_100963c0(void)

{
  undefined4 *in_ECX;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  *in_ECX = &PTR_FUN_100ebb44;
  in_ECX[0x21] = 0;
  in_ECX[0x22] = 0;
  local_c = 0;
  local_8 = 0;
  local_4 = 0;
  local_18 = 0;
  local_14 = 0;
  local_10 = 0x3f800000;
  FUN_10093680(&local_c,&local_18);
  FUN_10093780(0x3f490fdb,0x3f800000,0x3f800000,0x447a0000);
  GetCursorPos((LPPOINT)(in_ECX + 0x23));
  *(undefined1 *)(in_ECX + 0x25) = 0;
  *(undefined1 *)((int)in_ECX + 0x95) = 0;
  *(undefined1 *)((int)in_ECX + 0x96) = 0;
  *(undefined4 *)((int)in_ECX + 0x97) = 0;
  *(undefined4 *)((int)in_ECX + 0x9b) = 0;
  *(undefined4 *)((int)in_ECX + 0xdb) = 0;
  *(undefined4 *)((int)in_ECX + 0xdf) = 0;
  SetRect((LPRECT)((int)in_ECX + 0xe3),-0x80000000,-0x80000000,0x7fffffff,0x7fffffff);
  *(undefined4 *)((int)in_ECX + 0xf3) = 0;
  *(undefined4 *)((int)in_ECX + 0xf7) = 0;
  *(undefined4 *)((int)in_ECX + 0xfb) = 0;
  in_ECX[0x40] = 0;
  in_ECX[0x41] = 0;
  in_ECX[0x42] = 0;
  *(undefined1 *)((int)in_ECX + 0x136) = 1;
  *(undefined1 *)((int)in_ECX + 0x135) = 1;
  *(undefined1 *)((int)in_ECX + 0xff) = 0;
  in_ECX[0x43] = 0;
  in_ECX[0x44] = 0x3e800000;
  in_ECX[0x45] = 0;
  in_ECX[0x46] = 0;
  in_ECX[0x4b] = 0x3c23d70a;
  in_ECX[0x4c] = 0x40a00000;
  *(undefined1 *)(in_ECX + 0x4d) = 0;
  *(undefined4 *)((int)in_ECX + 0x9f) = 0;
  *(undefined4 *)((int)in_ECX + 0xa3) = 0;
  *(undefined4 *)((int)in_ECX + 0xa7) = 0x40000000;
  in_ECX[0x4e] = 0xbf800000;
  in_ECX[0x4f] = 0xbf800000;
  in_ECX[0x50] = 0xbf800000;
  in_ECX[0x51] = 0x3f800000;
  in_ECX[0x52] = 0x3f800000;
  *(undefined1 *)((int)in_ECX + 0x137) = 0;
  *(undefined1 *)(in_ECX + 0x54) = 0;
  in_ECX[0x53] = 0x3f800000;
  return;
}

/* ---- 100965b0 FUN_100965b0  size=28  callers=0  [library] ----
 */
void FUN_100965b0(void)

{
  undefined4 *in_ECX;
  
  FUN_100963c0();
  *in_ECX = &PTR_FUN_100ebb60;
  *(undefined4 *)((int)in_ECX + 0x191) = 7;
  return;
}

/* ---- 10096830 FUN_10096830  size=555  callers=0  [library] ----
 */
void FUN_10096830(void)

{
  undefined4 *in_ECX;
  
  FUN_100963c0();
  *in_ECX = &PTR_LAB_100ebb84;
  FUN_100962d0();
  FUN_100962d0();
  in_ECX[0x121] = 0;
  in_ECX[0x120] = 0;
  in_ECX[0x11f] = 0;
  in_ECX[0x11e] = 0;
  in_ECX[0x11c] = 0;
  in_ECX[0x11b] = 0;
  in_ECX[0x11a] = 0;
  in_ECX[0x119] = 0;
  in_ECX[0x117] = 0;
  in_ECX[0x116] = 0;
  in_ECX[0x115] = 0;
  in_ECX[0x114] = 0;
  in_ECX[0x122] = 0x3f800000;
  in_ECX[0x11d] = 0x3f800000;
  in_ECX[0x118] = 0x3f800000;
  in_ECX[0x113] = 0x3f800000;
  in_ECX[0x111] = 0;
  in_ECX[0x110] = 0;
  in_ECX[0x10f] = 0;
  in_ECX[0x10e] = 0;
  in_ECX[0x10c] = 0;
  in_ECX[0x10b] = 0;
  in_ECX[0x10a] = 0;
  in_ECX[0x109] = 0;
  in_ECX[0x107] = 0;
  in_ECX[0x106] = 0;
  in_ECX[0x105] = 0;
  in_ECX[0x104] = 0;
  in_ECX[0x112] = 0x3f800000;
  in_ECX[0x10d] = 0x3f800000;
  in_ECX[0x108] = 0x3f800000;
  in_ECX[0x103] = 0x3f800000;
  in_ECX[0x101] = 0;
  in_ECX[0x100] = 0;
  in_ECX[0xff] = 0;
  in_ECX[0xfe] = 0;
  in_ECX[0xfc] = 0;
  in_ECX[0xfb] = 0;
  in_ECX[0xfa] = 0;
  in_ECX[0xf9] = 0;
  in_ECX[0xf7] = 0;
  in_ECX[0xf6] = 0;
  in_ECX[0xf5] = 0;
  in_ECX[0xf4] = 0;
  in_ECX[0x102] = 0x3f800000;
  in_ECX[0xfd] = 0x3f800000;
  in_ECX[0xf8] = 0x3f800000;
  in_ECX[0xf3] = 0x3f800000;
  *(undefined4 *)((int)in_ECX + 0x4e3) = 0;
  *(undefined4 *)((int)in_ECX + 0x4df) = 0;
  *(undefined4 *)((int)in_ECX + 0x4db) = 0;
  *(undefined4 *)((int)in_ECX + 0x4d7) = 0;
  *(undefined4 *)((int)in_ECX + 0x4cf) = 0;
  *(undefined4 *)((int)in_ECX + 0x4cb) = 0;
  *(undefined4 *)((int)in_ECX + 0x4c7) = 0;
  *(undefined4 *)((int)in_ECX + 0x4c3) = 0;
  *(undefined4 *)((int)in_ECX + 0x4bb) = 0;
  *(undefined4 *)((int)in_ECX + 0x4b7) = 0;
  *(undefined4 *)((int)in_ECX + 0x4b3) = 0;
  *(undefined4 *)((int)in_ECX + 0x4af) = 0;
  *(undefined4 *)((int)in_ECX + 0x4e7) = 0x3f800000;
  *(undefined4 *)((int)in_ECX + 0x4d3) = 0x3f800000;
  *(undefined4 *)((int)in_ECX + 0x4bf) = 0x3f800000;
  *(undefined4 *)((int)in_ECX + 0x4ab) = 0x3f800000;
  in_ECX[0xf0] = 0;
  in_ECX[0xf1] = 0;
  *(undefined1 *)((int)in_ECX + 0x499) = 0;
  *(undefined1 *)((int)in_ECX + 0x135) = 0;
  *(undefined1 *)(in_ECX + 0x126) = 0;
  in_ECX[0xf2] = 0;
  in_ECX[0x123] = 1;
  *(undefined1 *)((int)in_ECX + 0x4aa) = 1;
  *(undefined4 *)((int)in_ECX + 0x49a) = 0x40a00000;
  *(undefined4 *)((int)in_ECX + 0x49e) = 0x40a00000;
  *(undefined4 *)((int)in_ECX + 0x4a2) = 0x3f800000;
  *(undefined4 *)((int)in_ECX + 0x4a6) = 0x7f7fffff;
  in_ECX[0x124] = 8;
  in_ECX[0x125] = 4;
  return;
}

/* ---- 10096a60 FUN_10096a60  size=225  callers=0  [library] ----
 */
int FUN_10096a60(void)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  int *in_ECX;
  char cVar5;
  int iVar6;
  
  if (in_ECX[4] == 0) {
    return -0x7ff8ffa9;
  }
  bVar1 = false;
  cVar5 = '\0';
  iVar6 = 0;
  bVar2 = false;
  if (0 < in_ECX[1]) {
    do {
      iVar4 = *(int *)(*in_ECX + iVar6 * 4);
      if (iVar4 != 0) {
        if (bVar1) {
          if ((*(float *)(iVar4 + 8) != 0.0) || (bVar1 = bVar2, cVar5 != *(char *)(iVar4 + 0xc))) {
            iVar3 = (**(code **)(*(int *)in_ECX[4] + 0x44))((int *)in_ECX[4]);
            if (iVar3 < 0) {
              return iVar3;
            }
            goto LAB_10096ac6;
          }
        }
        else {
LAB_10096ac6:
          (**(code **)(*(int *)in_ECX[4] + 0x2c))((int *)in_ECX[4],*(undefined4 *)(iVar4 + 8));
          (**(code **)(*(int *)in_ECX[4] + 0x34))((int *)in_ECX[4],*(undefined1 *)(iVar4 + 0xc));
          cVar5 = *(char *)(iVar4 + 0xc);
          iVar3 = (**(code **)(*(int *)in_ECX[4] + 0x10))((int *)in_ECX[4]);
          if (iVar3 < 0) {
            return iVar3;
          }
          bVar1 = true;
        }
        iVar4 = (**(code **)(*(int *)in_ECX[4] + 0x14))
                          ((int *)in_ECX[4],*(undefined4 *)(iVar4 + 0x11),
                           *(undefined4 *)(iVar4 + 0x15),*(undefined4 *)(iVar4 + 4));
        bVar2 = bVar1;
        if (iVar4 < 0) {
          return iVar4;
        }
      }
      iVar6 = iVar6 + 1;
    } while (iVar6 < in_ECX[1]);
    if ((bVar1) && (iVar6 = (**(code **)(*(int *)in_ECX[4] + 0x44))((int *)in_ECX[4]), iVar6 < 0)) {
      return iVar6;
    }
  }
  return 0;
}

/* ---- 10096c70 FUN_10096c70  size=302  callers=0  [library] ----
 */
void FUN_10096c70(void)

{
  undefined4 *in_ECX;
  
  FUN_100962d0();
  in_ECX[0x21] = 4;
  in_ECX[0x20] = 0x3f800000;
  in_ECX[0x70] = 0;
  in_ECX[0x71] = 0x3f800000;
  in_ECX[0x72] = 0;
  in_ECX[0x73] = 0;
  in_ECX[0x74] = 0x3f800000;
  in_ECX[0x75] = 0;
  in_ECX[0x84] = 0;
  in_ECX[0x83] = 0;
  in_ECX[0x82] = 0;
  in_ECX[0x81] = 0;
  in_ECX[0x7f] = 0;
  in_ECX[0x7e] = 0;
  in_ECX[0x7d] = 0;
  in_ECX[0x7c] = 0;
  in_ECX[0x7a] = 0;
  in_ECX[0x79] = 0;
  in_ECX[0x78] = 0;
  in_ECX[0x77] = 0;
  in_ECX[0x85] = 0x3f800000;
  in_ECX[0x80] = 0x3f800000;
  in_ECX[0x7b] = 0x3f800000;
  in_ECX[0x76] = 0x3f800000;
  in_ECX[0xe] = 0;
  in_ECX[0xd] = 0;
  in_ECX[0xc] = 0;
  in_ECX[0xb] = 0;
  in_ECX[9] = 0;
  in_ECX[8] = 0;
  in_ECX[7] = 0;
  in_ECX[6] = 0;
  in_ECX[4] = 0;
  in_ECX[3] = 0;
  in_ECX[2] = 0;
  in_ECX[1] = 0;
  in_ECX[0xf] = 0x3f800000;
  in_ECX[10] = 0x3f800000;
  in_ECX[5] = 0x3f800000;
  *in_ECX = 0x3f800000;
  in_ECX[0x1e] = 0;
  in_ECX[0x1d] = 0;
  in_ECX[0x1c] = 0;
  in_ECX[0x1b] = 0;
  in_ECX[0x19] = 0;
  in_ECX[0x18] = 0;
  in_ECX[0x17] = 0;
  in_ECX[0x16] = 0;
  in_ECX[0x14] = 0;
  in_ECX[0x13] = 0;
  in_ECX[0x12] = 0;
  in_ECX[0x11] = 0;
  in_ECX[0x1f] = 0x3f800000;
  in_ECX[0x1a] = 0x3f800000;
  in_ECX[0x15] = 0x3f800000;
  in_ECX[0x10] = 0x3f800000;
  return;
}

/* ---- 10096da0 FUN_10096da0  size=261  callers=0  [library] ----
 */
undefined4 FUN_10096da0(HWND param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  short sVar2;
  int in_ECX;
  
  sVar2 = (short)((uint)param_4 >> 0x10);
  switch(param_2) {
  case 0x200:
    if (*(char *)(in_ECX + 400) != '\0') {
      FUN_10093440((int)(short)param_4,(int)sVar2);
      FUN_10095600();
    }
    break;
  case 0x201:
  case 0x204:
  case 0x207:
    uVar1 = *(uint *)(in_ECX + 0x84);
    if (((((uVar1 & 1) != 0) && (param_2 == 0x201)) || (((uVar1 & 2) != 0 && (param_2 == 0x207))))
       || (((uVar1 & 4) != 0 && (param_2 == 0x204)))) {
      FUN_10093390((int)(short)param_4,(int)sVar2);
      SetCapture(param_1);
    }
    return 1;
  case 0x202:
  case 0x205:
  case 0x208:
    uVar1 = *(uint *)(in_ECX + 0x84);
    if (((((uVar1 & 1) != 0) && (param_2 == 0x202)) || (((uVar1 & 2) != 0 && (param_2 == 0x208))))
       || (((uVar1 & 4) != 0 && (param_2 == 0x205)))) {
      FUN_100934e0();
      ReleaseCapture();
    }
    FUN_10095600();
    return 1;
  default:
    return 0;
  }
  return 1;
}

/* ---- 10096f30 FUN_10096f30  size=58  callers=0  [library] ----
 */
int FUN_10096f30(undefined4 *param_1)

{
  int iVar1;
  int *in_ECX;
  undefined4 *puVar2;
  
  iVar1 = CacheTextureArray::SetSizeInternal(in_ECX[1] + 1);
  if (-1 < iVar1) {
    puVar2 = (undefined4 *)(in_ECX[1] * 0x130 + *in_ECX);
    for (iVar1 = 0x4c; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar2 = *param_1;
      param_1 = param_1 + 1;
      puVar2 = puVar2 + 1;
    }
    in_ECX[1] = in_ECX[1] + 1;
    iVar1 = 0;
  }
  return iVar1;
}

/* ---- 10096f80 FUN_10096f80  size=58  callers=0  [library] ----
 */
int FUN_10096f80(undefined4 *param_1)

{
  int iVar1;
  int *in_ECX;
  undefined4 *puVar2;
  
  iVar1 = CacheEffectArray::SetSizeInternal(in_ECX[1] + 1);
  if (-1 < iVar1) {
    puVar2 = (undefined4 *)(in_ECX[1] * 0x114 + *in_ECX);
    for (iVar1 = 0x45; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar2 = *param_1;
      param_1 = param_1 + 1;
      puVar2 = puVar2 + 1;
    }
    in_ECX[1] = in_ECX[1] + 1;
    iVar1 = 0;
  }
  return iVar1;
}

/* ---- 10096fd0 FUN_10096fd0  size=55  callers=1  [library] ----
 */
int FUN_10096fd0(undefined4 *param_1)

{
  int iVar1;
  int *in_ECX;
  undefined4 *puVar2;
  
  iVar1 = CacheFontArray::SetSizeInternal(in_ECX[1] + 1);
  if (-1 < iVar1) {
    puVar2 = (undefined4 *)(in_ECX[1] * 0x3c + *in_ECX);
    for (iVar1 = 0xf; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar2 = *param_1;
      param_1 = param_1 + 1;
      puVar2 = puVar2 + 1;
    }
    in_ECX[1] = in_ECX[1] + 1;
    iVar1 = 0;
  }
  return iVar1;
}

/* ---- 10097020 FUN_10097020  size=40  callers=1  [library] ----
 */
int FUN_10097020(undefined4 *param_1)

{
  int iVar1;
  int *in_ECX;
  
  iVar1 = FUN_10095bc0(in_ECX[1] + 1);
  if (-1 < iVar1) {
    *(undefined4 *)(*in_ECX + in_ECX[1] * 4) = *param_1;
    in_ECX[1] = in_ECX[1] + 1;
    iVar1 = 0;
  }
  return iVar1;
}

/* ---- 10097050 FUN_10097050  size=205  callers=0  [library] ----
 */
int FUN_10097050(int param_1)

{
  char *pcVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  
  pcVar1 = (char *)DXUTMediaSearchPath();
  iVar2 = 0;
  iVar4 = 0x104;
  pcVar3 = pcVar1;
  do {
    if (pcVar3[param_1 - (int)pcVar1] == '\0') {
      if (iVar4 != 0) goto LAB_10097089;
      break;
    }
    *pcVar3 = pcVar3[param_1 - (int)pcVar1];
    pcVar3 = pcVar3 + 1;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  pcVar3 = pcVar3 + -1;
  iVar2 = -0x7ff8ff86;
LAB_10097089:
  *pcVar3 = '\0';
  if (-1 < iVar2) {
    if (pcVar1 != (char *)0x0) {
      iVar4 = 0x104;
      iVar2 = 0;
      pcVar3 = pcVar1;
      do {
        if (*pcVar3 == '\0') {
          if (iVar4 != 0) {
            iVar4 = 0x104 - iVar4;
            goto LAB_100970b3;
          }
          break;
        }
        pcVar3 = pcVar3 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
    iVar2 = -0x7ff8ffa9;
    iVar4 = param_1;
LAB_100970b3:
    if ((-1 < iVar2) && (pcVar1[iVar4 + -1] != '\\')) {
      iVar4 = 0x104;
      iVar2 = 0;
      pcVar3 = pcVar1;
      do {
        if (*pcVar3 == '\0') {
          if (iVar4 == 0) {
            iVar2 = -0x7ff8ffa9;
          }
          else {
            param_1 = 0x104 - iVar4;
          }
          goto LAB_100970fe;
        }
        pcVar3 = pcVar3 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
      iVar2 = -0x7ff8ffa9;
LAB_100970fe:
      if (-1 < iVar2) {
        iVar2 = StringCopyWorkerA(pcVar1 + param_1,0x104 - param_1,&DAT_100e635c);
      }
    }
  }
  return iVar2;
}

/* ---- 10097120 DXUTFindDXSDKMediaFileCch  size=567  callers=2  [reversed] ----
 * strings: 'media\\%s'; 'media\\%s'
 */
/* samp-re: reversed */

undefined4 DXUTFindDXSDKMediaFileCch(int param_1,int param_2,char *param_3)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  char *pcVar4;
  int iVar5;
  undefined4 *puVar6;
  CHAR local_428;
  undefined4 local_427;
  undefined1 local_325;
  char local_320;
  undefined4 local_31f;
  char local_218;
  undefined4 local_217;
  undefined1 local_110 [268];
  
  if ((((param_3 == (char *)0x0) || (*param_3 == '\0')) || (param_1 == 0)) || (param_2 < 10)) {
    return 0x80070057;
  }
  local_428 = '\0';
  puVar6 = &local_427;
  for (iVar3 = 0x40; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
  *(undefined2 *)puVar6 = 0;
  *(undefined1 *)((int)puVar6 + 2) = 0;
  local_218 = '\0';
  puVar6 = &local_217;
  for (iVar3 = 0x40; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
  *(undefined2 *)puVar6 = 0;
  *(undefined1 *)((int)puVar6 + 2) = 0;
  GetModuleFileNameA((HMODULE)0x0,&local_428,0x104);
  local_325 = 0;
  pcVar2 = _strrchr(&local_428,0x5c);
  if (pcVar2 != (char *)0x0) {
    pcVar4 = &local_218;
    iVar5 = 0x104;
    iVar3 = 1 - (int)pcVar4;
    do {
      if (pcVar4[(int)(pcVar2 + iVar3)] == '\0') {
        if (iVar5 != 0) goto LAB_100971dc;
        break;
      }
      *pcVar4 = pcVar4[(int)(pcVar2 + iVar3)];
      pcVar4 = pcVar4 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
    pcVar4 = pcVar4 + -1;
LAB_100971dc:
    *pcVar4 = '\0';
    *pcVar2 = '\0';
    pcVar2 = _strrchr(&local_218,0x2e);
    if (pcVar2 != (char *)0x0) {
      *pcVar2 = '\0';
    }
  }
  cVar1 = DXUTFindMediaSearchTypicalDirs(param_1,param_2,param_3,&local_428,&local_218);
  if (cVar1 == '\0') {
    StringCchPrintfA(local_110,0x104,"media\\%s",param_3);
    local_320 = DXUTFindMediaSearchTypicalDirs(param_1,param_2,local_110,&local_428,&local_218);
    if (local_320 == '\0') {
      puVar6 = &local_31f;
      for (iVar3 = 0x40; iVar3 != 0; iVar3 = iVar3 + -1) {
        *puVar6 = 0;
        puVar6 = puVar6 + 1;
      }
      *(undefined2 *)puVar6 = 0;
      *(undefined1 *)((int)puVar6 + 2) = 0;
      pcVar2 = &local_320;
      iVar5 = 0x104;
      iVar3 = (int)param_3 - (int)pcVar2;
      do {
        if (pcVar2[iVar3] == '\0') {
          if (iVar5 != 0) goto LAB_100972a4;
          break;
        }
        *pcVar2 = pcVar2[iVar3];
        pcVar2 = pcVar2 + 1;
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
      pcVar2 = pcVar2 + -1;
LAB_100972a4:
      *pcVar2 = '\0';
      cVar1 = DXUTFindMediaSearchParentDirs(param_1,param_2,&DAT_100e632c,&local_320);
      if ((cVar1 == '\0') &&
         (cVar1 = DXUTFindMediaSearchParentDirs(param_1,param_2,&local_428,&local_320),
         cVar1 == '\0')) {
        StringCchPrintfA(&local_320,0x104,"media\\%s",param_3);
        cVar1 = DXUTFindMediaSearchParentDirs(param_1,param_2,&DAT_100e632c,&local_320);
        if ((cVar1 == '\0') &&
           (cVar1 = DXUTFindMediaSearchParentDirs(param_1,param_2,&local_428,&local_320),
           cVar1 == '\0')) {
          StringCchCopyA(param_1,param_2,param_3);
          return 0x80040903;
        }
      }
    }
  }
  return 0;
}

/* ---- 100980a0 FUN_100980a0  size=257  callers=1  [library] ----
 */
int FUN_100980a0(undefined4 param_1,int *param_2,undefined4 *param_3)

{
  int iVar1;
  int in_ECX;
  int iVar2;
  int *piVar3;
  int *piVar4;
  int local_40;
  int local_3c [14];
  int *local_4;
  
  iVar2 = 0;
  local_40 = 0;
  if (0 < *(int *)(in_ECX + 0x1c)) {
    do {
      piVar3 = (int *)(*(int *)(in_ECX + 0x18) + iVar2);
      if ((((((*(int *)(*(int *)(in_ECX + 0x18) + 4 + iVar2) == param_2[1]) && (*piVar3 == *param_2)
             ) && (piVar3[2] == param_2[2])) &&
           ((piVar3[3] == param_2[3] && (piVar3[4] == param_2[4])))) &&
          (((char)piVar3[5] == (char)param_2[5] &&
           ((*(char *)((int)piVar3 + 0x15) == *(char *)((int)param_2 + 0x15) &&
            (*(char *)((int)piVar3 + 0x16) == *(char *)((int)param_2 + 0x16))))))) &&
         ((*(char *)((int)piVar3 + 0x17) == *(char *)((int)param_2 + 0x17) &&
          (iVar1 = CompareStringA(0x400,1,(PCNZCH)(piVar3 + 6),-1,(PCNZCH)(param_2 + 6),-1),
          iVar1 == 2)))) {
        (**(code **)(*(int *)piVar3[0xe] + 4))((int *)piVar3[0xe]);
        *param_2 = piVar3[0xe];
        return 0;
      }
      local_40 = local_40 + 1;
      iVar2 = iVar2 + 0x3c;
    } while (local_40 < *(int *)(in_ECX + 0x1c));
  }
  iVar2 = D3DXCreateFontIndirectA(param_1,param_2,param_3);
  if (-1 < iVar2) {
    piVar3 = (int *)*param_3;
    piVar4 = local_3c;
    for (iVar2 = 0xe; iVar2 != 0; iVar2 = iVar2 + -1) {
      *piVar4 = *param_2;
      param_2 = param_2 + 1;
      piVar4 = piVar4 + 1;
    }
    local_4 = piVar3;
    (**(code **)(*piVar3 + 4))(piVar3);
    FUN_10096fd0(&local_40);
    iVar2 = 0;
  }
  return iVar2;
}

/* ---- 10098440 FUN_10098440  size=96  callers=2  [library] ----
 */
undefined4 FUN_10098440(void)

{
  int *piVar1;
  int in_ECX;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  if (0 < *(int *)(in_ECX + 0x10)) {
    iVar2 = 0;
    do {
      piVar1 = *(int **)(*(int *)(in_ECX + 0xc) + 0x110 + iVar2);
      (**(code **)(*piVar1 + 0x118))(piVar1);
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + 0x114;
    } while (iVar3 < *(int *)(in_ECX + 0x10));
  }
  iVar3 = 0;
  if (0 < *(int *)(in_ECX + 0x1c)) {
    iVar2 = 0;
    do {
      piVar1 = *(int **)(iVar2 + 0x38 + *(int *)(in_ECX + 0x18));
      (**(code **)(*piVar1 + 0x44))(piVar1);
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + 0x3c;
    } while (iVar3 < *(int *)(in_ECX + 0x1c));
  }
  return 0;
}

/* ---- 100984a0 CDXUTResourceCache::OnLostDevice  size=174  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTResourceCache::OnLostDevice(void)

{
  int *piVar1;
  int *in_ECX;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  if (0 < in_ECX[4]) {
    iVar2 = 0;
    do {
      piVar1 = *(int **)(iVar2 + 0x110 + in_ECX[3]);
      (**(code **)(*piVar1 + 0x114))(piVar1);
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + 0x114;
    } while (iVar3 < in_ECX[4]);
  }
  iVar3 = 0;
  if (0 < in_ECX[7]) {
    iVar2 = 0;
    do {
      piVar1 = *(int **)(iVar2 + 0x38 + in_ECX[6]);
      (**(code **)(*piVar1 + 0x40))(piVar1);
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + 0x3c;
    } while (iVar3 < in_ECX[7]);
  }
  iVar3 = in_ECX[1] + -1;
  if (-1 < iVar3) {
    iVar2 = iVar3 * 0x130;
    do {
      if (*(int *)(iVar2 + 0x124 + *in_ECX) == 0) {
        piVar1 = *(int **)(iVar2 + *in_ECX + 300);
        if (piVar1 != (int *)0x0) {
          (**(code **)(*piVar1 + 8))(piVar1);
          *(undefined4 *)(iVar2 + 300 + *in_ECX) = 0;
        }
        CacheTextureArray::Remove(iVar3);
      }
      iVar3 = iVar3 + -1;
      iVar2 = iVar2 + -0x130;
    } while (-1 < iVar3);
  }
  return 0;
}

/* ---- 10098560 CDXUTResourceCache::OnDestroyDevice  size=213  callers=2  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CDXUTResourceCache::OnDestroyDevice(void)

{
  int *piVar1;
  int *in_ECX;
  int iVar2;
  int iVar3;
  
  iVar3 = in_ECX[4] + -1;
  if (-1 < iVar3) {
    iVar2 = iVar3 * 0x114;
    do {
      piVar1 = *(int **)(in_ECX[3] + 0x110 + iVar2);
      if (piVar1 != (int *)0x0) {
        (**(code **)(*piVar1 + 8))(piVar1);
        *(undefined4 *)(in_ECX[3] + 0x110 + iVar2) = 0;
      }
      CacheEffectArray::Remove(iVar3);
      iVar3 = iVar3 + -1;
      iVar2 = iVar2 + -0x114;
    } while (-1 < iVar3);
  }
  iVar3 = in_ECX[7] + -1;
  if (-1 < iVar3) {
    iVar2 = iVar3 * 0x3c;
    do {
      piVar1 = *(int **)(in_ECX[6] + 0x38 + iVar2);
      if (piVar1 != (int *)0x0) {
        (**(code **)(*piVar1 + 8))(piVar1);
        *(undefined4 *)(in_ECX[6] + 0x38 + iVar2) = 0;
      }
      CacheFontArray::Remove(iVar3);
      iVar3 = iVar3 + -1;
      iVar2 = iVar2 + -0x3c;
    } while (-1 < iVar3);
  }
  iVar3 = in_ECX[1] + -1;
  if (-1 < iVar3) {
    iVar2 = iVar3 * 0x130;
    do {
      piVar1 = *(int **)(iVar2 + 300 + *in_ECX);
      if (piVar1 != (int *)0x0) {
        (**(code **)(*piVar1 + 8))(piVar1);
        *(undefined4 *)(iVar2 + 300 + *in_ECX) = 0;
      }
      CacheTextureArray::Remove(iVar3);
      iVar3 = iVar3 + -1;
      iVar2 = iVar2 + -0x130;
    } while (-1 < iVar3);
  }
  return 0;
}

/* ---- 10098640 FUN_10098640  size=625  callers=1  [library] ----
 */
undefined4
FUN_10098640(undefined4 *param_1,int param_2,uint param_3,undefined4 param_4,undefined4 param_5,
            float param_6,undefined1 param_7)

{
  float fVar1;
  int iVar2;
  int iVar3;
  undefined4 *_Memory;
  void *pvVar4;
  float *pfVar5;
  int in_ECX;
  int iVar6;
  uint uVar7;
  undefined4 *local_1c [2];
  float local_14;
  float local_10;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e455b;
  local_c = ExceptionList;
  if ((param_2 == 0) || (param_3 == 0)) {
    return 0x80070057;
  }
  ExceptionList = &local_c;
  _Memory = crt::New(0x19);
  if (_Memory != (undefined4 *)0x0) {
    *_Memory = 0;
    _Memory[1] = 0;
    _Memory[2] = 0;
    _Memory[3] = 0;
    _Memory[4] = 0;
    _Memory[5] = 0;
    *(undefined1 *)(_Memory + 6) = 0;
    *_Memory = *(undefined4 *)(in_ECX + 4);
    _Memory[1] = param_4;
    _Memory[2] = param_5;
    *(undefined1 *)(_Memory + 3) = param_7;
    *(uint *)((int)_Memory + 0x15) = param_3;
    if (param_1 != (undefined4 *)0x0) {
      *param_1 = *_Memory;
    }
    local_1c[0] = _Memory;
    pvVar4 = crt::New(param_3 * 8);
    local_4 = 0;
    if (pvVar4 == (void *)0x0) {
      pvVar4 = (void *)0x0;
    }
    else {
      msvc71::VectorConstructorIterator(pvVar4,8,param_3,&LAB_10071420);
    }
    local_4 = 0xffffffff;
    *(void **)((int)_Memory + 0x11) = pvVar4;
    if (pvVar4 != (void *)0x0) {
      uVar7 = 0;
      if (3 < (int)param_3) {
        iVar3 = -param_2;
        iVar6 = (param_3 - 4 >> 2) + 1;
        uVar7 = iVar6 * 4;
        pfVar5 = (float *)(param_2 + 0x14);
        do {
          iVar2 = *(int *)((int)_Memory + 0x11);
          fVar1 = pfVar5[-4];
          *(float *)((int)pfVar5 + iVar2 + iVar3 + -0x14) = param_6 * pfVar5[-5];
          *(float *)((int)pfVar5 + iVar2 + iVar3 + -0x10) = param_6 * fVar1;
          iVar2 = *(int *)((int)_Memory + 0x11);
          fVar1 = pfVar5[-2];
          *(float *)((int)pfVar5 + iVar2 + iVar3 + -0xc) = param_6 * pfVar5[-3];
          *(float *)((int)pfVar5 + iVar2 + iVar3 + -8) = param_6 * fVar1;
          iVar2 = *(int *)((int)_Memory + 0x11);
          fVar1 = *pfVar5;
          *(float *)((int)pfVar5 + iVar2 + -param_2 + -4) = param_6 * pfVar5[-1];
          *(float *)((int)pfVar5 + iVar2 + -param_2) = param_6 * fVar1;
          local_14 = param_6 * pfVar5[1];
          iVar2 = *(int *)((int)_Memory + 0x11);
          iVar6 = iVar6 + -1;
          local_10 = param_6 * pfVar5[2];
          *(float *)((int)pfVar5 + iVar2 + -param_2 + 4) = local_14;
          *(float *)((int)pfVar5 + iVar2 + -param_2 + 8) = local_10;
          pfVar5 = pfVar5 + 8;
        } while (iVar6 != 0);
      }
      while (uVar7 < param_3) {
        iVar3 = *(int *)((int)_Memory + 0x11);
        local_14 = param_6 * *(float *)(param_2 + uVar7 * 8);
        uVar7 = uVar7 + 1;
        local_10 = param_6 * *(float *)(param_2 + -4 + uVar7 * 8);
        *(float *)(iVar3 + -8 + uVar7 * 8) = local_14;
        *(float *)(iVar3 + -4 + uVar7 * 8) = local_10;
      }
      FUN_10097020(local_1c);
      ExceptionList = local_c;
      return 0;
    }
    crt::Delete(_Memory);
  }
  ExceptionList = local_c;
  return 0x8007000e;
}

/* ---- 100988c0 FUN_100988c0  size=288  callers=0  [library] ----
 */
void FUN_100988c0(undefined4 param_1,int param_2,int param_3,int param_4,int param_5,
                 undefined4 param_6,float param_7,undefined4 param_8,undefined4 param_9)

{
  float local_40;
  float local_3c;
  float local_38;
  float local_34;
  float local_30;
  float local_2c;
  float local_28;
  float local_24;
  float local_20;
  float local_1c;
  float local_18;
  float local_14;
  float local_10;
  float local_c;
  float local_8;
  float local_4;
  
  local_40 = (float)param_2;
  local_3c = (float)param_3;
  local_38 = local_40;
  if (2.0 < param_7) {
    local_14 = local_3c - param_7 * 0.5;
    local_34 = (float)param_5 + param_7 * 0.5;
    local_2c = (float)param_5 - 0.5;
    local_28 = (float)param_4;
    local_c = local_3c;
    local_3c = local_14;
    local_30 = local_40;
    local_24 = local_2c;
    local_20 = local_28;
    local_1c = local_34;
    local_18 = local_28;
    local_10 = local_28;
    local_8 = local_40;
    local_4 = local_c;
    FUN_10098640(param_1,&local_40,8,param_6,param_7,param_8,param_9);
    return;
  }
  local_34 = (float)param_5;
  local_30 = (float)param_4;
  local_2c = local_34;
  local_28 = local_30;
  local_24 = local_3c;
  local_20 = local_40;
  local_1c = local_3c;
  FUN_10098640(param_1,&local_40,5,param_6,param_7,param_8,param_9);
  return;
}

/* ---- 10098ad0 FUN_10098ad0  size=282  callers=1  [library] ----
 * strings: '\\d3d9.dll'; 'Direct3DCreate9'; 'D3DPERF_BeginEvent'; 'D3DPERF_EndEvent'; 'D3DPERF_SetMarker'; 'D3DPERF_SetRegion'; 'D3DPERF_QueryRepeatFrame'; 'D3DPERF_SetOptions'
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_10098ad0(void)

{
  UINT UVar1;
  char *pcVar2;
  int iVar3;
  CHAR local_108 [260];
  undefined1 auStack_4 [4];
  
  if (DAT_10143964 != (HMODULE)0x0) {
    return 1;
  }
  pcVar2 = local_108;
  UVar1 = GetSystemDirectoryA(local_108,0x105);
  if (UVar1 != 0) {
    iVar3 = 0x104;
    do {
      if (*pcVar2 == '\0') {
        if (iVar3 != 0) {
          StringCopyWorkerA(auStack_4 + -iVar3,0x104 - (-iVar3 + 0x104),"\\d3d9.dll");
        }
        break;
      }
      pcVar2 = pcVar2 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
    DAT_10143964 = LoadLibraryA(local_108);
    if (DAT_10143964 != (HMODULE)0x0) {
      DAT_10143968 = GetProcAddress(DAT_10143964,"Direct3DCreate9");
      _DAT_1014396c = GetProcAddress(DAT_10143964,"D3DPERF_BeginEvent");
      _DAT_10143970 = GetProcAddress(DAT_10143964,"D3DPERF_EndEvent");
      _DAT_10143974 = GetProcAddress(DAT_10143964,"D3DPERF_SetMarker");
      _DAT_10143978 = GetProcAddress(DAT_10143964,"D3DPERF_SetRegion");
      _DAT_1014397c = GetProcAddress(DAT_10143964,"D3DPERF_QueryRepeatFrame");
      _DAT_10143980 = GetProcAddress(DAT_10143964,"D3DPERF_SetOptions");
      _DAT_10143984 = GetProcAddress(DAT_10143964,"D3DPERF_GetStatus");
      return 1;
    }
  }
  return 0;
}

/* ---- 10098bf0 FUN_10098bf0  size=25  callers=1  [library] ----
 */
undefined4 FUN_10098bf0(void)

{
  char cVar1;
  undefined4 uVar2;
  
  cVar1 = FUN_10098ad0();
  if ((cVar1 != '\0') && (DAT_10143968 != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x10098c02. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar2 = (*DAT_10143968)();
    return uVar2;
  }
  return 0;
}

/* ---- 10098e70 FUN_10098e70  size=147  callers=0  [library] ----
 */
void FUN_10098e70(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,undefined1 param_7,undefined1 param_8,
                 undefined1 param_9,undefined1 param_10,int param_11,undefined4 param_12)

{
  char *pcVar1;
  int iVar2;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined1 local_24;
  undefined1 local_23;
  undefined1 local_22;
  undefined1 local_21;
  char local_20 [32];
  
  local_38 = param_2;
  local_30 = param_4;
  local_34 = param_3;
  local_28 = param_6;
  local_2c = param_5;
  local_23 = param_8;
  local_24 = param_7;
  local_21 = param_10;
  pcVar1 = local_20;
  local_22 = param_9;
  iVar2 = 0x20;
  param_11 = param_11 - (int)pcVar1;
  do {
    if (pcVar1[param_11] == '\0') {
      if (iVar2 != 0) goto LAB_10098ee4;
      break;
    }
    *pcVar1 = pcVar1[param_11];
    pcVar1 = pcVar1 + 1;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  pcVar1 = pcVar1 + -1;
LAB_10098ee4:
  *pcVar1 = '\0';
  FUN_100980a0(param_1,&local_38,param_12);
  return;
}

/* ---- 10098f10 FUN_10098f10  size=80  callers=1  [library] ----
 */
undefined4 FUN_10098f10(void)

{
  void *_Memory;
  int *in_ECX;
  int iVar1;
  
  iVar1 = 0;
  if (0 < in_ECX[1]) {
    do {
      _Memory = *(void **)(*in_ECX + iVar1 * 4);
      if (_Memory != (void *)0x0) {
        if (*(void **)((int)_Memory + 0x11) != (void *)0x0) {
          crt::Delete(*(void **)((int)_Memory + 0x11));
          *(undefined4 *)((int)_Memory + 0x11) = 0;
        }
        crt::Delete(_Memory);
      }
      iVar1 = iVar1 + 1;
    } while (iVar1 < in_ECX[1]);
  }
  thunk_FUN_10095bc0(0);
  return 0;
}

/* ---- 10098f60 FUN_10098f60  size=8  callers=1  [library] ----
 */
void FUN_10098f60(void)

{
  CacheTextureArray::SetSize(0);
  return;
}

/* ---- 10098f70 FUN_10098f70  size=8  callers=1  [library] ----
 */
void FUN_10098f70(void)

{
  CacheEffectArray::SetSize(0);
  return;
}

/* ---- 10098f80 FUN_10098f80  size=8  callers=1  [library] ----
 */
void FUN_10098f80(void)

{
  CacheFontArray::SetSize(0);
  return;
}

/* ---- 10098f90 FUN_10098f90  size=8  callers=1  [library] ----
 */
void FUN_10098f90(void)

{
  thunk_FUN_10095bc0(0);
  return;
}

/* ---- 10098fc0 CDXUTResourceCache::~CDXUTResourceCache  size=122  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CDXUTResourceCache::~CDXUTResourceCache(void)

{
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e458e;
  local_c = ExceptionList;
  local_4 = 2;
  ExceptionList = &local_c;
  OnDestroyDevice();
  CacheTextureArray::SetSize(0);
  CacheEffectArray::SetSize(0);
  CacheFontArray::SetSize(0);
  CacheFontArray::SetSize(0);
  CacheEffectArray::SetSize(0);
  CacheTextureArray::SetSize(0);
  ExceptionList = local_c;
  return;
}

/* ---- 10099060 FUN_10099060  size=32  callers=1  [library] ----
 */
undefined4 FUN_10099060(void)

{
  int *piVar1;
  int in_ECX;
  
  FUN_10098f10();
  piVar1 = *(int **)(in_ECX + 0x10);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *(undefined4 *)(in_ECX + 0x10) = 0;
  }
  return 0;
}

/* ---- 10099080 FUN_10099080  size=67  callers=0  [library] ----
 */
void FUN_10099080(void)

{
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e45a8;
  local_c = ExceptionList;
  local_4 = 0;
  ExceptionList = &local_c;
  FUN_10099060();
  thunk_FUN_10095bc0(0);
  ExceptionList = local_c;
  return;
}

/* ---- 100990d0 DXUTGetGlobalResourceCache  size=95  callers=4  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined * DXUTGetGlobalResourceCache(void)

{
  if ((g_10143AD8 & 1) == 0) {
    g_10143AD8 = g_10143AD8 | 1;
    _g_10143AB4 = 0;
    _DAT_10143ab8 = 0;
    _DAT_10143abc = 0;
    _DAT_10143ac0 = 0;
    _DAT_10143ac4 = 0;
    _DAT_10143ac8 = 0;
    _DAT_10143acc = 0;
    _DAT_10143ad0 = 0;
    _DAT_10143ad4 = 0;
    AtExit(DestroyResourceCache);
  }
  return &g_10143AB4;
}

/* ---- 10099190 FUN_10099190  size=28  callers=0  [library] ----
 */
void FUN_10099190(void)

{
  undefined4 *in_ECX;
  
  CDXUTDialog::CDXUTDialog();
  *in_ECX = 0;
  *(undefined1 *)((int)in_ECX + 0x1ee) = 0;
  return;
}

/* ---- 100991b0 FUN_100991b0  size=113  callers=0  [library] ----
 */
undefined4 FUN_100991b0(void)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  int in_ECX;
  
  iVar2 = FUN_1007d1e0();
  *(undefined4 *)(in_ECX + 0x11a) = 0;
  *(undefined4 *)(in_ECX + 0x11e) = 0;
  uVar1 = *(undefined4 *)(iVar2 + 0x1c);
  *(undefined4 *)(in_ECX + 0x122) = *(undefined4 *)(iVar2 + 0x18);
  *(undefined4 *)(in_ECX + 0x126) = uVar1;
  CDXUTDialog::SetBackgroundColors(0xff628ace,0xff3669c0,0xff3669c0,0xff0a49b3);
  piVar3 = (int *)DXUTGetD3DDevice();
  (**(code **)(*piVar3 + 0xf0))(piVar3);
  (**(code **)(*piVar3 + 0xe4))(piVar3,8,3);
  (**(code **)(*piVar3 + 0xf4))(piVar3);
  return 0;
}

/* ---- 10099230 FUN_10099230  size=109  callers=0  [library] ----
 */
undefined4 FUN_10099230(void)

{
  int *piVar1;
  int iVar2;
  undefined4 *in_ECX;
  int *piVar3;
  
  piVar1 = (int *)DXUTGetD3DDevice();
  (**(code **)(*piVar1 + 0xac))(piVar1,0,0,1,0x3f3f,0x3f800000,0);
  iVar2 = (**(code **)(*piVar1 + 0xa4))(piVar1);
  if (-1 < iVar2) {
    piVar3 = (int *)*in_ECX;
    (**(code **)(*piVar3 + 0x10))(piVar3);
    (**(code **)(*piVar1 + 0xe4))(piVar1,8,3);
    CDXUTDialog::OnRender(piVar3);
    (**(code **)(*(int *)*in_ECX + 0x14))((int *)*in_ECX);
    (**(code **)(*piVar1 + 0xa8))(piVar1);
  }
  return 0;
}

/* ---- 100992a0 FUN_100992a0  size=25  callers=0  [library] ----
 */
undefined4 FUN_100992a0(void)

{
  int *piVar1;
  int *in_ECX;
  
  piVar1 = (int *)*in_ECX;
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    *in_ECX = 0;
  }
  return 0;
}

/* ---- 100992c0 FUN_100992c0  size=8  callers=1  [library] ----
 */
undefined4 FUN_100992c0(void)

{
  CDXUTDialog::ClearFocus();
  return 0;
}

/* ---- 100993a0 FUN_100993a0  size=20  callers=3  [library] ----
 */
void FUN_100993a0(void)

{
  FUN_10083c10();
  FUN_10082860(DAT_10143ae0);
  return;
}

/* ---- 100993c0 FUN_100993c0  size=27  callers=4  [library] ----
 */
void FUN_100993c0(void)

{
  FUN_10083c10();
  FUN_10082890(DAT_10143ae0,DAT_10143ae4);
  return;
}

/* ---- 100993e0 FUN_100993e0  size=56  callers=2  [library] ----
 */
void FUN_100993e0(void)

{
  FUN_10083c10();
  FUN_100828d0(DAT_10143ae0,DAT_10143ae4,DAT_10143ae8,DAT_10143af8,DAT_10143b10 == 1);
  return;
}

/* ---- 10099420 FUN_10099420  size=52  callers=1  [library] ----
 */
void FUN_10099420(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  
  CDXUTDialog::GetControlOfType(3,4);
  cVar1 = FUN_1008a0c0(param_1,0);
  if (cVar1 == '\0') {
    FUN_10089f90(param_1,param_2);
  }
  return;
}

/* ---- 10099460 FUN_10099460  size=19  callers=1  [library] ----
 */
void FUN_10099460(void)

{
  CDXUTDialog::GetControlOfType(3,4);
  FUN_10087b40();
  return;
}

/* ---- 10099480 FUN_10099480  size=19  callers=1  [library] ----
 */
void FUN_10099480(void)

{
  CDXUTDialog::GetControlOfType(4,4);
  FUN_10087b40();
  return;
}

/* ---- 100994a0 FUN_100994a0  size=65  callers=3  [library] ----
 */
void FUN_100994a0(undefined4 param_1)

{
  int *piVar1;
  
  piVar1 = (int *)CDXUTDialog::GetControlOfType(5,3);
  (**(code **)(*piVar1 + 0x54))(param_1,1,0);
  piVar1 = (int *)CDXUTDialog::GetControlOfType(6,3);
  (**(code **)(*piVar1 + 0x54))((char)param_1 == '\0',1,0);
  return;
}

/* ---- 100994f0 FUN_100994f0  size=19  callers=2  [library] ----
 */
undefined1 FUN_100994f0(void)

{
  int iVar1;
  
  iVar1 = CDXUTDialog::GetControlOfType(5,3);
  return *(undefined1 *)(iVar1 + 0x152);
}

/* ---- 10099510 FUN_10099510  size=70  callers=2  [library] ----
 */
void FUN_10099510(undefined4 param_1)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  CDXUTDialog::GetControlOfType(7,4);
  uVar3 = 0;
  uVar2 = FUN_10094b30(param_1,1,0);
  cVar1 = FUN_1008a0c0(uVar2,uVar3);
  if (cVar1 == '\0') {
    uVar2 = FUN_10094b30(param_1,1,param_1);
    FUN_10089f90(uVar2,param_1);
  }
  return;
}

/* ---- 10099560 FUN_10099560  size=19  callers=1  [library] ----
 */
void FUN_10099560(void)

{
  CDXUTDialog::GetControlOfType(7,4);
  FUN_10087b40();
  return;
}

/* ---- 10099580 FUN_10099580  size=40  callers=1  [library] ----
 */
void FUN_10099580(uint *param_1,uint *param_2)

{
  uint uVar1;
  
  CDXUTDialog::GetControlOfType(9,4);
  uVar1 = FUN_10087b40();
  *param_1 = uVar1 & 0xffff;
  *param_2 = uVar1 >> 0x10;
  return;
}

/* ---- 100995b0 FUN_100995b0  size=19  callers=1  [library] ----
 */
void FUN_100995b0(void)

{
  CDXUTDialog::GetControlOfType(0xb,4);
  FUN_10087b40();
  return;
}

/* ---- 100995d0 FUN_100995d0  size=70  callers=2  [library] ----
 */
void FUN_100995d0(undefined4 param_1)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  CDXUTDialog::GetControlOfType(0xd,4);
  uVar3 = 0;
  uVar2 = FUN_10094b30(param_1,1,0);
  cVar1 = FUN_1008a0c0(uVar2,uVar3);
  if (cVar1 == '\0') {
    uVar2 = FUN_10094b30(param_1,1,param_1);
    FUN_10089f90(uVar2,param_1);
  }
  return;
}

/* ---- 10099620 FUN_10099620  size=19  callers=1  [library] ----
 */
void FUN_10099620(void)

{
  CDXUTDialog::GetControlOfType(0xd,4);
  FUN_10087b40();
  return;
}

/* ---- 10099640 FUN_10099640  size=70  callers=2  [library] ----
 */
void FUN_10099640(undefined4 param_1)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  CDXUTDialog::GetControlOfType(0xe,4);
  uVar3 = 0;
  uVar2 = FUN_10094b30(param_1,1,0);
  cVar1 = FUN_1008a0c0(uVar2,uVar3);
  if (cVar1 == '\0') {
    uVar2 = FUN_10094b30(param_1,1,param_1);
    FUN_10089f90(uVar2,param_1);
  }
  return;
}

/* ---- 10099690 FUN_10099690  size=19  callers=1  [library] ----
 */
void FUN_10099690(void)

{
  CDXUTDialog::GetControlOfType(0xe,4);
  FUN_10087b40();
  return;
}

/* ---- 100996b0 FUN_100996b0  size=19  callers=1  [library] ----
 */
void FUN_100996b0(void)

{
  CDXUTDialog::GetControlOfType(0xf,4);
  FUN_10087b40();
  return;
}

/* ---- 100996d0 FUN_100996d0  size=19  callers=1  [library] ----
 */
void FUN_100996d0(void)

{
  CDXUTDialog::GetControlOfType(0x10,4);
  FUN_10087b40();
  return;
}

/* ---- 100996f0 FUN_100996f0  size=19  callers=1  [library] ----
 */
void FUN_100996f0(void)

{
  CDXUTDialog::GetControlOfType(0x11,4);
  FUN_10087b40();
  return;
}

/* ---- 10099710 FUN_10099710  size=19  callers=1  [library] ----
 */
void FUN_10099710(void)

{
  CDXUTDialog::GetControlOfType(0x12,4);
  FUN_10087b40();
  return;
}

/* ---- 10099730 FUN_10099730  size=29  callers=2  [library] ----
 */
void FUN_10099730(undefined4 param_1)

{
  int *piVar1;
  
  piVar1 = (int *)CDXUTDialog::GetControlOfType(0x13,2);
  (**(code **)(*piVar1 + 0x50))(param_1,0);
  return;
}

/* ---- 10099750 FUN_10099750  size=19  callers=1  [library] ----
 */
undefined1 FUN_10099750(void)

{
  int iVar1;
  
  iVar1 = CDXUTDialog::GetControlOfType(0x13,2);
  return *(undefined1 *)(iVar1 + 0x152);
}

/* ---- 10099770 FUN_10099770  size=37  callers=1  [library] ----
 * strings: 'Unknown devType'; 'D3DDEVTYPE_SW'; 'D3DDEVTYPE_REF'; 'D3DDEVTYPE_HA'
 */
char * FUN_10099770(int param_1)

{
  if (param_1 == 1) {
    return "D3DDEVTYPE_HA";
  }
  if (param_1 != 2) {
    if (param_1 != 3) {
      return "Unknown devType";
    }
    return "D3DDEVTYPE_SW";
  }
  return "D3DDEVTYPE_REF";
}

/* ---- 100997a0 FUN_100997a0  size=124  callers=1  [library] ----
 * strings: 'D3DMULTISAMPLE_NONE'; 'D3DMULTISAMPLE_NONMASKABLE'; 'D3DMULTISAMPLE_2_SAMPLES'; 'D3DMULTISAMPLE_3_SAMPLES'; 'D3DMULTISAMPLE_4_SAMPLES'; 'D3DMULTISAMPLE_5_SAMPLES'; 'D3DMULTISAMPLE_6_SAMPLES'; 'D3DMULTISAMPLE_7_SAMPLES'
 */
char * FUN_100997a0(undefined4 param_1)

{
  switch(param_1) {
  case 0:
    return "D3DMULTISAMPLE_NONE";
  case 1:
    return "D3DMULTISAMPLE_NONMASKABLE";
  case 2:
    return "D3DMULTISAMPLE_2_SAMPLES";
  case 3:
    return "D3DMULTISAMPLE_3_SAMPLES";
  case 4:
    return "D3DMULTISAMPLE_4_SAMPLES";
  case 5:
    return "D3DMULTISAMPLE_5_SAMPLES";
  case 6:
    return "D3DMULTISAMPLE_6_SAMPLES";
  case 7:
    return "D3DMULTISAMPLE_7_SAMPLES";
  case 8:
    return "D3DMULTISAMPLE_8_SAMPLES";
  case 9:
    return "D3DMULTISAMPLE_9_SAMPLES";
  case 10:
    return "D3DMULTISAMPLE_10_SAMPLES";
  case 0xb:
    return "D3DMULTISAMPLE_11_SAMPLES";
  case 0xc:
    return "D3DMULTISAMPLE_12_SAMPLES";
  case 0xd:
    return "D3DMULTISAMPLE_13_SAMPLES";
  case 0xe:
    return "D3DMULTISAMPLE_14_SAMPLES";
  case 0xf:
    return "D3DMULTISAMPLE_15_SAMPLES";
  case 0x10:
    return "D3DMULTISAMPLE_16_SAMPLES";
  default:
    return "Unknown Multisample Type";
  }
}

/* ---- 10099860 FUN_10099860  size=56  callers=1  [library] ----
 * strings: 'Software vertex processing'; 'Mixed vertex processing'; 'Hardware vertex processing'; 'Pure hardware vertex processing'; 'Unknown vertex processing type'
 */
char * FUN_10099860(undefined4 param_1)

{
  switch(param_1) {
  case 0x10:
    return "Pure hardware vertex processing";
  default:
    return "Unknown vertex processing type";
  case 0x20:
    return "Software vertex processing";
  case 0x40:
    return "Hardware vertex processing";
  case 0x80:
    return "Mixed vertex processing";
  }
}

/* ---- 10099920 FUN_10099920  size=76  callers=1  [library] ----
 * strings: 'D3DPRESENT_INTERVAL_TWO'; 'D3DPRESENT_INTERVAL_ONE'; 'D3DPRESENT_INTERVAL_DEFAULT'; 'D3DPRESENT_INTERVAL_THREE'; 'Unknown PresentInterval'; 'D3DPRESENT_INTERVAL_IMMEDIATE'; 'D3DPRESENT_INTERVAL_FOUR'
 */
char * FUN_10099920(uint param_1)

{
  if (param_1 < 5) {
    if (param_1 == 4) {
      return "D3DPRESENT_INTERVAL_THREE";
    }
    if (param_1 == 0) {
      return "D3DPRESENT_INTERVAL_DEFAULT";
    }
    if (param_1 == 1) {
      return "D3DPRESENT_INTERVAL_ONE";
    }
    if (param_1 == 2) {
      return "D3DPRESENT_INTERVAL_TWO";
    }
  }
  else {
    if (param_1 == 8) {
      return "D3DPRESENT_INTERVAL_FOUR";
    }
    if (param_1 == 0x80000000) {
      return "D3DPRESENT_INTERVAL_IMMEDIATE";
    }
  }
  return "Unknown PresentInterval";
}

/* ---- 10099990 FUN_10099990  size=74  callers=0  [library] ----
 */
void FUN_10099990(void)

{
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e45cb;
  local_c = ExceptionList;
  local_4 = 0;
  ExceptionList = &local_c;
  FUN_100992c0();
  local_4 = 0xffffffff;
  CDXUTDialog::~CDXUTDialog();
  ExceptionList = local_c;
  return;
}

/* ---- 10099e00 FUN_10099e00  size=13  callers=2  [library] ----
 */
undefined4 FUN_10099e00(void)

{
  DAT_10143b20 = FUN_100995b0();
  return 0;
}

/* ---- 10099e10 FUN_10099e10  size=13  callers=1  [library] ----
 */
undefined4 FUN_10099e10(void)

{
  DAT_10143b04 = FUN_100996d0();
  return 0;
}

/* ---- 10099e20 FUN_10099e20  size=36  callers=1  [library] ----
 */
undefined4 FUN_10099e20(void)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = DAT_10143aec & 0xffffff0f;
  uVar1 = FUN_100996f0();
  if ((uVar1 & 0x10) != 0) {
    uVar1 = uVar1 | 0x40;
  }
  DAT_10143aec = uVar1 | uVar2;
  return 0;
}

/* ---- 10099e50 FUN_10099e50  size=13  callers=1  [library] ----
 */
undefined4 FUN_10099e50(void)

{
  DAT_10143b24 = FUN_10099710();
  return 0;
}

/* ---- 10099e60 FUN_10099e60  size=36  callers=0  [library] ----
 */
undefined4 FUN_10099e60(void)

{
  char cVar1;
  
  cVar1 = FUN_10099750();
  if (cVar1 != '\0') {
    DAT_10143b1c = DAT_10143b1c | 4;
    return 0;
  }
  DAT_10143b1c = DAT_10143b1c & 0xfffffffb;
  return 0;
}

/* ---- 10099e90 FUN_10099e90  size=61  callers=2  [library] ----
 */
void FUN_10099e90(undefined4 param_1)

{
  char cVar1;
  undefined4 uVar2;
  
  CDXUTDialog::GetControlOfType(4,4);
  uVar2 = FUN_10099770(param_1);
  cVar1 = FUN_1008a0c0(uVar2,0);
  if (cVar1 == '\0') {
    FUN_10089f90(uVar2,param_1);
  }
  return;
}

/* ---- 10099ed0 FUN_10099ed0  size=101  callers=3  [library] ----
 * strings: '%d by %d'
 */
void FUN_10099ed0(uint param_1,int param_2)

{
  char cVar1;
  undefined1 local_34 [52];
  
  CDXUTDialog::GetControlOfType(9,4);
  StringCchPrintfA(local_34,0x32,"%d by %d",param_1,param_2);
  cVar1 = FUN_1008a0c0(local_34,0);
  if (cVar1 == '\0') {
    FUN_10089f90(local_34,param_2 << 0x10 | param_1 & 0xffff);
  }
  return;
}

/* ---- 10099f40 FUN_10099f40  size=139  callers=3  [library] ----
 * strings: 'Default Rate'; '%d Hz'
 */
void FUN_10099f40(int param_1)

{
  char *pcVar1;
  char cVar2;
  char *pcVar3;
  int iVar4;
  char local_34 [52];
  
  CDXUTDialog::GetControlOfType(0xb,4);
  if (param_1 == 0) {
    iVar4 = 0x32;
    pcVar1 = local_34;
    do {
      pcVar3 = pcVar1;
      if (pcVar3[(int)"Default Rate" - (int)local_34] == '\0') {
        if (iVar4 == 0) {
          pcVar3 = pcVar3 + -1;
        }
        *pcVar3 = '\0';
        goto LAB_10099fa4;
      }
      *pcVar3 = pcVar3[(int)"Default Rate" - (int)local_34];
      iVar4 = iVar4 + -1;
      pcVar1 = pcVar3 + 1;
    } while (iVar4 != 0);
    *pcVar3 = '\0';
  }
  else {
    StringCchPrintfA(local_34,0x32,"%d Hz",param_1);
  }
LAB_10099fa4:
  cVar2 = FUN_1008a0c0(local_34,0);
  if (cVar2 == '\0') {
    FUN_10089f90(local_34,param_1);
  }
  return;
}

/* ---- 10099fd0 FUN_10099fd0  size=61  callers=2  [library] ----
 */
void FUN_10099fd0(undefined4 param_1)

{
  char cVar1;
  undefined4 uVar2;
  
  CDXUTDialog::GetControlOfType(0xf,4);
  uVar2 = FUN_100997a0(param_1);
  cVar1 = FUN_1008a0c0(uVar2,0);
  if (cVar1 == '\0') {
    FUN_10089f90(uVar2,param_1);
  }
  return;
}

/* ---- 1009a010 FUN_1009a010  size=83  callers=2  [library] ----
 */
void FUN_1009a010(undefined4 param_1)

{
  char cVar1;
  undefined1 local_34 [52];
  
  CDXUTDialog::GetControlOfType(0x10,4);
  StringCchPrintfA(local_34,0x32,&DAT_100ea654,param_1);
  cVar1 = FUN_1008a0c0(local_34,0);
  if (cVar1 == '\0') {
    FUN_10089f90(local_34,param_1);
  }
  return;
}

/* ---- 1009a070 FUN_1009a070  size=61  callers=2  [library] ----
 */
void FUN_1009a070(undefined4 param_1)

{
  char cVar1;
  undefined4 uVar2;
  
  CDXUTDialog::GetControlOfType(0x11,4);
  uVar2 = FUN_10099860(param_1);
  cVar1 = FUN_1008a0c0(uVar2,0);
  if (cVar1 == '\0') {
    FUN_10089f90(uVar2,param_1);
  }
  return;
}

/* ---- 1009a0b0 FUN_1009a0b0  size=61  callers=2  [library] ----
 */
void FUN_1009a0b0(undefined4 param_1)

{
  char cVar1;
  undefined4 uVar2;
  
  CDXUTDialog::GetControlOfType(0x12,4);
  uVar2 = FUN_10099920(param_1);
  cVar1 = FUN_1008a0c0(uVar2,0);
  if (cVar1 == '\0') {
    FUN_10089f90(uVar2,param_1);
  }
  return;
}

/* ---- 1009a110 FUN_1009a110  size=250  callers=2  [library] ----
 */
uint FUN_1009a110(void)

{
  int iVar1;
  int *piVar2;
  uint uVar3;
  int iVar4;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  undefined4 local_18;
  undefined4 local_14;
  int local_8;
  
  iVar1 = FUN_100993a0();
  if (iVar1 != 0) {
    FUN_10099580(&local_28,&local_24);
    local_14 = DAT_10143b20;
    DAT_10143af0 = local_28;
    DAT_10143af4 = local_24;
    local_18 = CDXUTDialog::GetControlOfType(0xb,4);
    FUN_1008c080();
    local_1c = DAT_10143ae8;
    local_20 = 0;
    if (0 < *(int *)(iVar1 + 0x554)) {
      iVar4 = 0;
      do {
        piVar2 = (int *)(*(int *)(iVar1 + 0x550) + iVar4);
        local_8 = piVar2[2];
        if (((piVar2[3] == local_1c) && (*piVar2 == local_28)) && (piVar2[1] == local_24)) {
          FUN_10099f40(local_8);
        }
        local_20 = local_20 + 1;
        iVar4 = iVar4 + 0x10;
      } while (local_20 < *(int *)(iVar1 + 0x554));
    }
    FUN_10087c80(local_14);
    uVar3 = FUN_10099e00();
    return uVar3 & (-1 < (int)uVar3) - 1;
  }
  return 0x80004005;
}

/* ---- 1009a210 FUN_1009a210  size=148  callers=1  [library] ----
 */
uint FUN_1009a210(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int *piVar5;
  uint uVar6;
  
  iVar1 = FUN_100996b0();
  DAT_10143b00 = iVar1;
  iVar2 = FUN_100993e0();
  if (iVar2 == 0) {
    return 0x80004005;
  }
  uVar4 = 0;
  iVar3 = 0;
  if (0 < *(int *)(iVar2 + 0x24)) {
    piVar5 = *(int **)(iVar2 + 0x20);
    do {
      if (*piVar5 == iVar1) {
        uVar4 = *(uint *)(*(int *)(iVar2 + 0x2c) + iVar3 * 4);
        break;
      }
      iVar3 = iVar3 + 1;
      piVar5 = piVar5 + 1;
    } while (iVar3 < *(int *)(iVar2 + 0x24));
  }
  CDXUTDialog::GetControlOfType(0x10,4);
  FUN_1008c080();
  uVar6 = 0;
  if (uVar4 != 0) {
    do {
      FUN_1009a010(uVar6);
      uVar6 = uVar6 + 1;
    } while (uVar6 < uVar4);
  }
  FUN_10087c80(DAT_10143b04);
  uVar4 = FUN_10099e10();
  return uVar4 & (-1 < (int)uVar4) - 1;
}

/* ---- 1009a310 FUN_1009a310  size=638  callers=2  [library] ----
 */
uint FUN_1009a310(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  byte bVar5;
  int *piVar6;
  uint uVar7;
  undefined4 *puVar8;
  int iVar9;
  bool bVar10;
  uint local_48;
  undefined2 local_3c;
  undefined2 local_38;
  int local_30;
  int iStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined1 auStack_10 [16];
  
  bVar5 = FUN_100994f0();
  bVar10 = bVar5 == 0;
  DAT_10143b10 = (uint)bVar5;
  FUN_10089b00(8,bVar10);
  FUN_10089b00(10,bVar10);
  FUN_10089b00(0xc,bVar10);
  FUN_10089b00(7,bVar10);
  FUN_10089b00(9,bVar10);
  FUN_10089b00(0xb,bVar10);
  FUN_10089b00(0x13,bVar5);
  local_48 = CONCAT31(local_48._1_3_,(char)(DAT_10143b1c >> 2)) & 0xffffff01;
  if (DAT_10143b10 != 0) {
    piVar6 = (int *)DXUTGetD3DObject();
    if (piVar6 == (int *)0x0) {
      return 0x80004005;
    }
    uVar7 = (**(code **)(*piVar6 + 0x20))(piVar6,DAT_10143ae0,&local_30);
    if ((int)uVar7 < 0) {
      return uVar7;
    }
    puVar8 = (undefined4 *)FUN_1007d280(auStack_10);
    uStack_20 = *puVar8;
    uStack_1c = puVar8[1];
    DAT_10143af0 = puVar8[2];
    DAT_10143af4 = puVar8[3];
    if ((DAT_10143af0 == 0) || (DAT_10143af4 == 0)) {
      DAT_10143af0 = local_30;
      DAT_10143af4 = iStack_2c;
    }
    DAT_10143ae8 = uStack_24;
    DAT_10143b20 = uStack_28;
  }
  uVar4 = DAT_10143b20;
  iVar3 = DAT_10143af4;
  iVar2 = DAT_10143af0;
  uVar1 = DAT_10143ae8;
  FUN_10099730(local_48);
  iVar9 = CDXUTDialog::GetControlOfType(7,4);
  if (iVar9 != 0) {
    FUN_1008c080();
    iVar9 = FUN_100993c0();
    if (iVar9 != 0) {
      if (bVar5 == 0) {
        local_48 = 0;
        if (0 < *(int *)(iVar9 + 0x13c)) {
          do {
            FUN_10099510(*(undefined4 *)(*(int *)(*(int *)(iVar9 + 0x138) + local_48 * 4) + 8));
            local_48 = local_48 + 1;
          } while ((int)local_48 < *(int *)(iVar9 + 0x13c));
        }
      }
      else {
        FUN_10099510(uVar1);
      }
      FUN_10087c80(uVar1);
      uVar7 = FUN_1009aa40();
      if (-1 < (int)uVar7) {
        CDXUTDialog::GetControlOfType(9,4);
        if (bVar5 != 0) {
          FUN_1008c080();
          FUN_10099ed0(iVar2,iVar3);
        }
        local_3c = (undefined2)iVar3;
        local_38 = (undefined2)iVar2;
        FUN_10087c80(CONCAT22(local_3c,local_38));
        uVar7 = FUN_1009a110();
        if (-1 < (int)uVar7) {
          CDXUTDialog::GetControlOfType(0xb,4);
          if (bVar5 != 0) {
            FUN_1008c080();
            FUN_10099f40(uVar4);
          }
          FUN_10087c80(uVar4);
          uVar7 = FUN_10099e00();
          uVar7 = uVar7 & (-1 < (int)uVar7) - 1;
        }
      }
      return uVar7;
    }
  }
  return 0x80004005;
}

/* ---- 1009a590 FUN_1009a590  size=226  callers=1  [library] ----
 */
uint FUN_1009a590(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  uint uVar5;
  int iVar6;
  int local_c;
  
  iVar2 = FUN_10099690();
  if (DAT_10143b14 != 0) {
    DAT_10143b18 = iVar2;
  }
  iVar3 = FUN_100993e0();
  if (iVar3 == 0) {
    return 0x80004005;
  }
  CDXUTDialog::GetControlOfType(0xf,4);
  FUN_1008c080();
  local_c = 0;
  if (0 < *(int *)(iVar3 + 0x24)) {
    do {
      iVar1 = *(int *)(*(int *)(iVar3 + 0x20) + local_c * 4);
      iVar6 = 0;
      if (0 < *(int *)(iVar3 + 0x48)) {
        piVar4 = *(int **)(iVar3 + 0x44);
        do {
          if ((*piVar4 == iVar2) && (piVar4[1] == iVar1)) goto LAB_1009a62f;
          iVar6 = iVar6 + 1;
          piVar4 = piVar4 + 2;
        } while (iVar6 < *(int *)(iVar3 + 0x48));
      }
      FUN_10099fd0(iVar1);
LAB_1009a62f:
      local_c = local_c + 1;
    } while (local_c < *(int *)(iVar3 + 0x24));
  }
  CDXUTDialog::GetControlOfType(0xf,4);
  FUN_10087c80(DAT_10143b00);
  uVar5 = FUN_1009a210();
  return uVar5 & (-1 < (int)uVar5) - 1;
}

/* ---- 1009a680 FUN_1009a680  size=176  callers=1  [library] ----
 */
uint FUN_1009a680(void)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  bool bVar6;
  uint local_4;
  
  DAT_10143ae4 = FUN_10099480();
  bVar6 = false;
  local_4 = local_4 & 0xffffff00;
  iVar1 = FUN_100993c0();
  if (iVar1 != 0) {
    iVar5 = *(int *)(iVar1 + 0x13c);
    if (0 < iVar5) {
      piVar2 = *(int **)(iVar1 + 0x138);
      do {
        if (*(int *)(*piVar2 + 0x10) == 0) {
          local_4 = CONCAT31(local_4._1_3_,1);
        }
        else {
          bVar6 = true;
        }
        piVar2 = piVar2 + 1;
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
    }
    FUN_10089b00(5,bVar6);
    FUN_10089b00(6,local_4);
    if ((DAT_10143b10 == 0) || (!bVar6)) {
      uVar3 = 0;
    }
    else {
      uVar3 = 1;
    }
    FUN_100994a0(uVar3);
    uVar4 = FUN_1009a310();
    return uVar4 & (-1 < (int)uVar4) - 1;
  }
  return 0x80004005;
}

/* ---- 1009a730 FUN_1009a730  size=615  callers=1  [library] ----
 * strings: '(not used)'; '(not used)'
 */
int FUN_1009a730(void)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  char *pcVar5;
  char *pcVar6;
  char *pcVar7;
  char *pcVar8;
  undefined4 uVar9;
  char local_14;
  char local_13;
  char local_12;
  char local_11;
  int local_10;
  int local_c;
  int local_8;
  int local_4;
  
  DAT_10143af8 = FUN_10099620();
  local_8 = DAT_10143ae8;
  local_4 = DAT_10143af8;
  iVar2 = FUN_100993c0();
  if (iVar2 == 0) {
    return -0x7fffbffb;
  }
  pcVar8 = &local_11;
  pcVar7 = &local_12;
  pcVar6 = &local_13;
  pcVar5 = &local_14;
  local_10 = iVar2;
  FUN_10083c10(pcVar5,pcVar6,pcVar7,pcVar8);
  FUN_100821d0(pcVar5,pcVar6,pcVar7,pcVar8);
  local_c = 0;
  if (0 < *(int *)(iVar2 + 0x13c)) {
    do {
      iVar4 = *(int *)(*(int *)(iVar2 + 0x138) + local_c * 4);
      if (((*(uint *)(iVar4 + 0x10) == (uint)(DAT_10143b10 == 1)) &&
          (*(int *)(iVar4 + 8) == local_8)) && (*(int *)(iVar4 + 0xc) == local_4)) {
        piVar3 = (int *)CDXUTDialog::GetControlOfType(0xe,4);
        FUN_1008c080();
        (**(code **)(*piVar3 + 0x38))(DAT_10143b14 == 1);
        if (DAT_10143b14 == 0) {
          cVar1 = FUN_1008a0c0("(not used)",0);
          if (cVar1 == '\0') {
            FUN_10089f90("(not used)",0);
          }
        }
        else {
          iVar2 = 0;
          if (0 < *(int *)(iVar4 + 0x18)) {
            do {
              FUN_10099640(*(undefined4 *)(*(int *)(iVar4 + 0x14) + iVar2 * 4));
              iVar2 = iVar2 + 1;
            } while (iVar2 < *(int *)(iVar4 + 0x18));
          }
          FUN_10087c80(DAT_10143b18);
        }
        iVar2 = FUN_1009a590();
        if (iVar2 < 0) {
          return iVar2;
        }
        CDXUTDialog::GetControlOfType(0x11,4);
        FUN_1008c080();
        if (local_14 != '\0') {
          FUN_1009a070(0x20);
        }
        iVar2 = local_10;
        if ((local_13 != '\0') && ((*(uint *)(local_10 + 0x24) & 0x10000) != 0)) {
          FUN_1009a070(0x40);
        }
        if ((local_12 != '\0') && ((*(uint *)(iVar2 + 0x24) & 0x100000) != 0)) {
          FUN_1009a070(0x10);
        }
        if ((local_11 != '\0') && ((*(uint *)(iVar2 + 0x24) & 0x10000) != 0)) {
          FUN_1009a070(0x80);
        }
        if (((byte)DAT_10143aec & 0x10) == 0) {
          if (((byte)DAT_10143aec & 0x20) != 0) {
            uVar9 = 0x20;
            goto LAB_1009a916;
          }
          if (((byte)DAT_10143aec & 0x40) != 0) {
            uVar9 = 0x40;
            goto LAB_1009a916;
          }
          if ((char)(byte)DAT_10143aec < '\0') {
            uVar9 = 0x80;
            goto LAB_1009a916;
          }
        }
        else {
          uVar9 = 0x10;
LAB_1009a916:
          FUN_10087c80(uVar9);
        }
        iVar2 = FUN_10099e20();
        if (iVar2 < 0) {
          return iVar2;
        }
        CDXUTDialog::GetControlOfType(0x12,4);
        FUN_1008c080();
        iVar2 = 0;
        if (0 < *(int *)(iVar4 + 0x3c)) {
          do {
            FUN_1009a0b0(*(undefined4 *)(*(int *)(iVar4 + 0x38) + iVar2 * 4));
            iVar2 = iVar2 + 1;
          } while (iVar2 < *(int *)(iVar4 + 0x3c));
        }
        FUN_10087c80(DAT_10143b24);
        iVar4 = FUN_10099e50();
        iVar2 = local_10;
        if (iVar4 < 0) {
          return iVar4;
        }
      }
      local_c = local_c + 1;
    } while (local_c < *(int *)(iVar2 + 0x13c));
  }
  return 0;
}

/* ---- 1009a9a0 FUN_1009a9a0  size=139  callers=1  [library] ----
 */
uint FUN_1009a9a0(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  DAT_10143ae0 = FUN_10099460();
  CDXUTDialog::GetControlOfType(4,4);
  FUN_1008c080();
  iVar1 = FUN_100993a0();
  if (iVar1 != 0) {
    iVar3 = 0;
    if (0 < *(int *)(iVar1 + 0x560)) {
      do {
        FUN_10099e90(*(undefined4 *)(*(int *)(*(int *)(iVar1 + 0x55c) + iVar3 * 4) + 4));
        iVar3 = iVar3 + 1;
      } while (iVar3 < *(int *)(iVar1 + 0x560));
    }
    FUN_10087c80(DAT_10143ae4);
    uVar2 = FUN_1009a680();
    return uVar2 & (-1 < (int)uVar2) - 1;
  }
  return 0x80004005;
}

/* ---- 1009aa40 FUN_1009aa40  size=423  callers=1  [library] ----
 */
int FUN_1009aa40(void)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  uint uVar6;
  int iVar7;
  int local_1c;
  
  iVar3 = FUN_10099560();
  DAT_10143ae8 = iVar3;
  CDXUTDialog::GetControlOfType(9,4);
  FUN_1008c080();
  iVar4 = FUN_100993a0();
  if (iVar4 == 0) {
    return -0x7fffbffb;
  }
  local_1c = 0;
  if (0 < *(int *)(iVar4 + 0x554)) {
    iVar7 = 0;
    do {
      puVar5 = (undefined4 *)(*(int *)(iVar4 + 0x550) + iVar7);
      if (puVar5[3] == iVar3) {
        FUN_10099ed0(*puVar5,puVar5[1]);
      }
      local_1c = local_1c + 1;
      iVar7 = iVar7 + 0x10;
    } while (local_1c < *(int *)(iVar4 + 0x554));
  }
  FUN_10087c80(CONCAT22((undefined2)DAT_10143af4,(undefined2)DAT_10143af0));
  iVar3 = FUN_1009a110();
  if (-1 < iVar3) {
    CDXUTDialog::GetControlOfType(0xd,4);
    FUN_1008c080();
    iVar3 = FUN_100993c0();
    if (iVar3 == 0) {
      return -0x7fffbffb;
    }
    uVar6 = FUN_100994f0();
    bVar1 = false;
    iVar4 = 0;
    bVar2 = false;
    if (0 < *(int *)(iVar3 + 0x13c)) {
      do {
        bVar1 = bVar2;
        iVar7 = *(int *)(*(int *)(iVar3 + 0x138) + iVar4 * 4);
        if ((*(uint *)(iVar7 + 0x10) == (uVar6 & 0xff)) && (*(int *)(iVar7 + 8) == DAT_10143ae8)) {
          FUN_100995d0(*(undefined4 *)(iVar7 + 0xc));
          bVar1 = true;
        }
        iVar4 = iVar4 + 1;
        bVar2 = bVar1;
      } while (iVar4 < *(int *)(iVar3 + 0x13c));
    }
    FUN_10087c80(DAT_10143af8);
    iVar3 = FUN_1009a730();
    if (-1 < iVar3) {
      if ((!bVar1) && (FUN_10089b00(5,0), DAT_10143b10 != 0)) {
        FUN_100994a0(0);
        iVar3 = FUN_1009a310();
        if (iVar3 < 0) {
          return iVar3;
        }
      }
      iVar3 = 0;
    }
  }
  return iVar3;
}

/* ---- 1009abf0 FUN_1009abf0  size=459  callers=0  [library] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_1009abf0(void)

{
  undefined4 *puVar1;
  int *piVar2;
  int iVar3;
  undefined4 *puVar4;
  float10 fVar5;
  undefined4 uVar6;
  undefined1 local_48 [72];
  
  FUN_10083c10();
  puVar1 = (undefined4 *)FUN_1007d4a0(local_48);
  puVar4 = &DAT_10143ae0;
  for (iVar3 = 0x12; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar4 = *puVar1;
    puVar1 = puVar1 + 1;
    puVar4 = puVar4 + 1;
  }
  FUN_10099e90(DAT_10143ae4);
  FUN_100994a0(DAT_10143b10 != 0);
  FUN_10099730(DAT_10143b1c >> 2 & 0xffffff01);
  FUN_10099510(DAT_10143ae8);
  FUN_10099ed0(DAT_10143af0,DAT_10143af4);
  FUN_10099f40(DAT_10143b20);
  FUN_100995d0(DAT_10143af8);
  FUN_10099640(DAT_10143b18);
  FUN_10099fd0(DAT_10143b00);
  FUN_1009a010(DAT_10143b04);
  if (((byte)DAT_10143aec & 0x10) == 0) {
    if (((byte)DAT_10143aec & 0x40) == 0) {
      if (((byte)DAT_10143aec & 0x20) == 0) {
        if (-1 < (char)(byte)DAT_10143aec) goto LAB_1009ace4;
        uVar6 = 0x80;
      }
      else {
        uVar6 = 0x20;
      }
    }
    else {
      uVar6 = 0x40;
    }
  }
  else {
    uVar6 = 0x10;
  }
  FUN_1009a070(uVar6);
LAB_1009ace4:
  FUN_1009a0b0(DAT_10143b24);
  iVar3 = FUN_100828d0(DAT_10143ae0,DAT_10143ae4,DAT_10143ae8,DAT_10143af8,DAT_10143b10 != 0);
  if (iVar3 == 0) {
    return -0x7ff8ffa9;
  }
  piVar2 = (int *)FUN_10081f90();
  if (piVar2[1] != 0) {
    CDXUTDialog::GetControlOfType(3,4);
    FUN_1008c080();
    iVar3 = 0;
    if (0 < piVar2[1]) {
      do {
        puVar1 = *(undefined4 **)(*piVar2 + iVar3 * 4);
        FUN_10099420(puVar1 + 0x114,*puVar1);
        iVar3 = iVar3 + 1;
      } while (iVar3 < piVar2[1]);
    }
    FUN_10087c80(DAT_10143ae0);
    iVar3 = FUN_1009a9a0();
    if (-1 < iVar3) {
      fVar5 = (float10)DXUTGetTime();
      _g_101424C8 = (double)fVar5;
      iVar3 = 0;
    }
    return iVar3;
  }
  return -0x7ffbf6fe;
}

/* ---- 1009b040 FUN_1009b040  size=97  callers=1  [library] ----
 */
void FUN_1009b040(void)

{
  if (g_101424D8 != (HMODULE)0x0) {
    g_10102BFC = Dummy_ScriptApplyDigitSubstitution;
    g_10102C00 = Dummy_ScriptStringAnalyse;
    g_10102C04 = Dummy_ScriptStringCPtoX;
    g_10102C08 = Dummy_ScriptStringXtoCP;
    g_10102C0C = Dummy_ScriptStringFree;
    g_10102C10 = Dummy_ScriptString_pLogAttr;
    g_10102C14 = Dummy_ScriptString_pcOutChars;
    FreeLibrary(g_101424D8);
    g_101424D8 = (HMODULE)0x0;
  }
  return;
}

/* ---- 1009b0b0 CUniBuffer::SetBufferSize  size=203  callers=5  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CUniBuffer::SetBufferSize(int param_1)

{
  undefined4 *puVar1;
  undefined4 *in_ECX;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  
  iVar3 = in_ECX[1];
  if (iVar3 == 0xffff) {
    return 0;
  }
  if (((param_1 == -1) || (param_1 < iVar3 * 2)) && (param_1 = iVar3, iVar3 == 0)) {
    uVar5 = 0x100;
  }
  else {
    uVar5 = param_1 * 2;
    if (0xffff < (int)uVar5) {
      uVar5 = 0xffff;
    }
  }
  puVar1 = crt::NewArray(uVar5 * 2);
  if (puVar1 != (undefined4 *)0x0) {
    if ((undefined4 *)*in_ECX == (undefined4 *)0x0) {
      puVar6 = puVar1;
      for (uVar4 = (uVar5 & 0x7fffffff) >> 1; uVar4 != 0; uVar4 = uVar4 - 1) {
        *puVar6 = 0;
        puVar6 = puVar6 + 1;
      }
      for (uVar4 = uVar5 * 2 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
        *(undefined1 *)puVar6 = 0;
        puVar6 = (undefined4 *)((int)puVar6 + 1);
      }
      *in_ECX = puVar1;
      in_ECX[1] = uVar5;
      return 1;
    }
    uVar4 = in_ECX[1];
    puVar6 = (undefined4 *)*in_ECX;
    puVar7 = puVar1;
    for (uVar2 = (uVar4 & 0x7fffffff) >> 1; uVar2 != 0; uVar2 = uVar2 - 1) {
      *puVar7 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar7 = puVar7 + 1;
    }
    for (iVar3 = (uVar4 & 1) << 1; iVar3 != 0; iVar3 = iVar3 + -1) {
      *(undefined1 *)puVar7 = *(undefined1 *)puVar6;
      puVar6 = (undefined4 *)((int)puVar6 + 1);
      puVar7 = (undefined4 *)((int)puVar7 + 1);
    }
    crt::Delete((void *)*in_ECX);
    *in_ECX = puVar1;
    in_ECX[1] = uVar5;
    return 1;
  }
  return 0;
}

/* ---- 1009b180 CUniBuffer::Analyse  size=298  callers=4  [reversed] ----
 */
/* samp-re: reversed */

int CUniBuffer::Analyse(void)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  LPCWSTR pWVar5;
  undefined4 uVar6;
  undefined4 *in_ECX;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined1 *puVar10;
  undefined2 **ppuVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined4 uVar14;
  undefined2 *puVar15;
  undefined2 *puStack_14;
  undefined2 local_8 [2];
  undefined4 local_4;
  
  puVar15 = (undefined2 *)((int)in_ECX + 0xe);
  if (*(int *)((int)in_ECX + 0xe) != 0) {
    puStack_14 = puVar15;
    (*(code *)g_10102C0C)();
  }
  puStack_14 = local_8;
  local_4 = 0;
  local_8[0] = 0;
  (*(code *)g_10102BFC)(0,&local_4);
  iVar3 = *(int *)((int)in_ECX + 9);
  if (iVar3 == 0) {
    return -0x7fffbffb;
  }
  piVar1 = *(int **)(iVar3 + 0x104);
  if (*(char *)((int)in_ECX + 0x12) == '\0') {
    if (piVar1 == (int *)0x0) {
      uVar2 = 0;
    }
    else {
      uVar2 = (**(code **)(*piVar1 + 0x20))(piVar1);
    }
    uVar14 = 0;
    uVar13 = 0;
    uVar12 = 0;
    ppuVar11 = &puStack_14;
    puVar10 = &stack0xfffffff0;
    uVar9 = 0;
    uVar8 = 0x10e0;
    uVar7 = 0xffffffff;
    iVar3 = lstrlenW((LPCWSTR)*in_ECX);
    iVar3 = (iVar3 * 3) / 2 + 0x10;
    iVar4 = lstrlenW((LPCWSTR)*in_ECX);
    uVar6 = *in_ECX;
    iVar4 = iVar4 + 1;
  }
  else {
    if (piVar1 == (int *)0x0) {
      uVar2 = 0;
    }
    else {
      uVar2 = (**(code **)(**(int **)(iVar3 + 0x104) + 0x20))(*(int **)(iVar3 + 0x104));
    }
    uVar14 = 0;
    uVar13 = 0;
    uVar12 = 0;
    ppuVar11 = &puStack_14;
    puVar10 = &stack0xfffffff0;
    uVar9 = 0;
    uVar8 = 0x10e0;
    uVar7 = 0xffffffff;
    pWVar5 = (LPCWSTR)PasswordMask(*in_ECX,0xffffffff,0x10e0,0,puVar10,ppuVar11,0,0,0,puVar15);
    iVar3 = lstrlenW(pWVar5);
    iVar3 = (iVar3 * 3) / 2 + 0x10;
    pWVar5 = (LPCWSTR)PasswordMask(*in_ECX,iVar3);
    iVar4 = lstrlenW(pWVar5);
    iVar4 = iVar4 + 1;
    uVar6 = PasswordMask(*in_ECX,iVar4);
  }
  iVar3 = (*(code *)g_10102C00)
                    (uVar2,uVar6,iVar4,iVar3,uVar7,uVar8,uVar9,puVar10,ppuVar11,uVar12,uVar13,uVar14
                     ,puVar15);
  if (-1 < iVar3) {
    *(undefined1 *)((int)in_ECX + 0xd) = 0;
  }
  return iVar3;
}

/* ---- 1009b2b0 CUniBuffer::~CUniBuffer  size=33  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CUniBuffer::~CUniBuffer(void)

{
  undefined4 *in_ECX;
  
  crt::Delete((void *)*in_ECX);
  if (*(int *)((int)in_ECX + 0xe) != 0) {
    (*(code *)g_10102C0C)((int)in_ECX + 0xe);
  }
  return;
}

/* ---- 1009b2e0 CUniBuffer::At  size=16  callers=4  [reversed] ----
 */
/* samp-re: reversed */

int CUniBuffer::At(int param_1)

{
  int *in_ECX;
  
  *(undefined1 *)((int)in_ECX + 0xd) = 1;
  return *in_ECX + param_1 * 2;
}

/* ---- 1009b2f0 FUN_1009b2f0  size=12  callers=1  [library] ----
 */
void FUN_1009b2f0(void)

{
  undefined4 *in_ECX;
  
  *(undefined2 *)*in_ECX = 0;
  *(undefined1 *)((int)in_ECX + 0xd) = 1;
  return;
}

/* ---- 1009b300 CUniBuffer::InsertChar  size=143  callers=3  [reversed] ----
 */
/* samp-re: reversed */

uint CUniBuffer::InsertChar(int param_1,undefined2 param_2)

{
  LPCWSTR lpString;
  uint in_EAX;
  int iVar1;
  LPCWSTR pWVar2;
  int *in_ECX;
  WCHAR *pWVar3;
  
  if ((-1 < param_1) && (in_EAX = lstrlenW((LPCWSTR)*in_ECX), param_1 <= (int)in_EAX)) {
    iVar1 = lstrlenW((LPCWSTR)*in_ECX);
    in_EAX = iVar1 + 1;
    if (((int)in_EAX < 0xffff) &&
       ((iVar1 = lstrlenW((LPCWSTR)*in_ECX), iVar1 + 1 < in_ECX[1] ||
        (in_EAX = SetBufferSize(0xffffffff), (char)in_EAX != '\0')))) {
      lpString = (LPCWSTR)*in_ECX;
      iVar1 = lstrlenW(lpString);
      pWVar2 = lpString + iVar1 + 1;
      pWVar3 = pWVar2;
      for (; lpString + param_1 < pWVar2; pWVar2 = pWVar2 + -1) {
        pWVar3 = pWVar3 + -1;
        *pWVar2 = *pWVar3;
      }
      *(undefined2 *)(*in_ECX + param_1 * 2) = param_2;
      *(undefined1 *)((int)in_ECX + 0xd) = 1;
      return CONCAT31((int3)((uint)pWVar2 >> 8),1);
    }
  }
  return in_EAX & 0xffffff00;
}

/* ---- 1009b390 CUniBuffer::InsertCharAnsi  size=175  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CUniBuffer::InsertCharAnsi(undefined4 param_1,undefined4 param_2)

{
  BOOL BVar1;
  int in_ECX;
  char local_8;
  BYTE local_7;
  undefined1 local_6;
  undefined4 local_4;
  
  local_8 = *(char *)(in_ECX + 8);
  local_4 = 0;
  if (local_8 != '\0') {
    local_7 = (BYTE)param_2;
    local_6 = 0;
    MultiByteToWideChar(0,0,&local_8,2,(LPWSTR)&local_4,1);
    InsertChar(param_1,local_4);
    *(undefined1 *)(in_ECX + 8) = 0;
    return 1;
  }
  BVar1 = IsDBCSLeadByteEx(0,(BYTE)param_2);
  if (BVar1 != 0) {
    *(BYTE *)(in_ECX + 8) = (BYTE)param_2;
    return 0;
  }
  MultiByteToWideChar(0,0,(LPCSTR)&param_2,1,(LPWSTR)&local_4,1);
  InsertChar(param_1,local_4);
  return 1;
}

/* ---- 1009b440 CUniBuffer::RemoveChar  size=86  callers=3  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CUniBuffer::RemoveChar(int param_1)

{
  LPCWSTR _Dst;
  int iVar1;
  undefined4 *in_ECX;
  
  iVar1 = lstrlenW((LPCWSTR)*in_ECX);
  if ((iVar1 != 0) && (-1 < param_1)) {
    iVar1 = lstrlenW((LPCWSTR)*in_ECX);
    if (param_1 < iVar1) {
      _Dst = (LPCWSTR)*in_ECX + param_1;
      iVar1 = lstrlenW((LPCWSTR)*in_ECX);
      _memmove(_Dst,_Dst + 1,(iVar1 - param_1) * 2);
      *(undefined1 *)((int)in_ECX + 0xd) = 1;
      return 1;
    }
  }
  return 0;
}

/* ---- 1009b4a0 CUniBuffer::InsertString  size=196  callers=1  [reversed] ----
 */
/* samp-re: reversed */

uint CUniBuffer::InsertString(int param_1,LPCWSTR param_2,uint param_3)

{
  LPCWSTR lpString;
  uint uVar1;
  int iVar2;
  int *in_ECX;
  undefined4 *puVar3;
  
  uVar1 = lstrlenW((LPCWSTR)*in_ECX);
  if ((int)uVar1 < param_1) {
    return uVar1 & 0xffffff00;
  }
  if (param_3 == 0xffffffff) {
    param_3 = lstrlenW(param_2);
  }
  iVar2 = lstrlenW((LPCWSTR)*in_ECX);
  uVar1 = iVar2 + param_3;
  if (0xfffe < (int)uVar1) {
LAB_1009b4e1:
    return uVar1 & 0xffffff00;
  }
  iVar2 = lstrlenW((LPCWSTR)*in_ECX);
  if (in_ECX[1] <= (int)(iVar2 + param_3)) {
    iVar2 = lstrlenW((LPCWSTR)*in_ECX);
    uVar1 = SetBufferSize(iVar2 + 1 + param_3);
    if ((char)uVar1 == '\0') goto LAB_1009b4e1;
  }
  lpString = (LPCWSTR)*in_ECX;
  iVar2 = lstrlenW(lpString);
  _memmove(lpString + param_1 + param_3,lpString + param_1,(iVar2 + (1 - param_1)) * 2);
  puVar3 = (undefined4 *)(*in_ECX + param_1 * 2);
  for (uVar1 = (param_3 & 0x7fffffff) >> 1; uVar1 != 0; uVar1 = uVar1 - 1) {
    *puVar3 = *(undefined4 *)param_2;
    param_2 = param_2 + 2;
    puVar3 = puVar3 + 1;
  }
  for (uVar1 = param_3 * 2 & 3; uVar1 != 0; uVar1 = uVar1 - 1) {
    *(char *)puVar3 = (char)*param_2;
    param_2 = (LPCWSTR)((int)param_2 + 1);
    puVar3 = (undefined4 *)((int)puVar3 + 1);
  }
  *(undefined1 *)((int)in_ECX + 0xd) = 1;
  return CONCAT31((int3)(param_3 * 2 >> 8),1);
}

/* ---- 1009b570 AnsiToWide  size=108  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void AnsiToWide(LPCSTR param_1,LPWSTR param_2,uint param_3)

{
  char cVar1;
  LPCSTR pCVar2;
  int cchWideChar;
  uint uVar3;
  LPWSTR pWVar4;
  
  pWVar4 = param_2;
  for (uVar3 = (param_3 & 0x7fffffff) >> 1; uVar3 != 0; uVar3 = uVar3 - 1) {
    pWVar4[0] = L'\0';
    pWVar4[1] = L'\0';
    pWVar4 = pWVar4 + 2;
  }
  for (uVar3 = param_3 * 2 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
    *(undefined1 *)pWVar4 = 0;
    pWVar4 = (LPWSTR)((int)pWVar4 + 1);
  }
  pCVar2 = param_1;
  do {
    cVar1 = *pCVar2;
    pCVar2 = pCVar2 + 1;
  } while (cVar1 != '\0');
  cchWideChar = MultiByteToWideChar(0,0,param_1,(int)pCVar2 - (int)(param_1 + 1),(LPWSTR)0x0,0);
  if (cchWideChar < (int)param_3) {
    pCVar2 = param_1;
    do {
      cVar1 = *pCVar2;
      pCVar2 = pCVar2 + 1;
    } while (cVar1 != '\0');
    MultiByteToWideChar(0,0,param_1,(int)pCVar2 - (int)(param_1 + 1),param_2,cchWideChar);
  }
  return;
}

/* ---- 1009b5e0 CUniBuffer::CPtoX  size=56  callers=6  [reversed] ----
 */
/* samp-re: reversed */

void CUniBuffer::CPtoX(undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  int iVar1;
  int in_ECX;
  
  *param_3 = 0;
  if ((*(char *)(in_ECX + 0xd) != '\0') && (iVar1 = Analyse(), iVar1 < 0)) {
    return;
  }
  (*(code *)g_10102C04)(*(undefined4 *)(in_ECX + 0xe),param_1,param_2,param_3);
  return;
}

/* ---- 1009b620 CUniBuffer::XtoCP  size=138  callers=4  [reversed] ----
 */
/* samp-re: reversed */

int CUniBuffer::XtoCP(undefined4 param_1,int *param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  undefined4 *in_ECX;
  
  *param_2 = 0;
  *param_3 = 0;
  if (*(char *)((int)in_ECX + 0xd) != '\0') {
    iVar1 = Analyse();
    if (iVar1 < 0) goto LAB_1009b65f;
  }
  iVar1 = (*(code *)g_10102C08)(*(undefined4 *)((int)in_ECX + 0xe),param_1,param_2,param_3);
LAB_1009b65f:
  if ((*param_2 == -1) && (*param_3 == 1)) {
    *param_2 = 0;
    *param_3 = 0;
    return iVar1;
  }
  iVar2 = lstrlenW((LPCWSTR)*in_ECX);
  if ((iVar2 < *param_2) && (*param_3 == 0)) {
    iVar2 = lstrlenW((LPCWSTR)*in_ECX);
    *param_2 = iVar2;
    *param_3 = 1;
  }
  return iVar1;
}

/* ---- 1009b6b0 CUniBuffer::GetPriorItemPos  size=143  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CUniBuffer::GetPriorItemPos(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int in_ECX;
  
  *param_2 = param_1;
  if ((((*(char *)(in_ECX + 0xd) == '\0') || (iVar1 = Analyse(), -1 < iVar1)) &&
      (iVar1 = (*(code *)g_10102C10)(*(undefined4 *)(in_ECX + 0xe)), iVar1 != 0)) &&
     (iVar2 = (*(code *)g_10102C14)(*(undefined4 *)(in_ECX + 0xe)), iVar2 != 0)) {
    piVar3 = (int *)(*(code *)g_10102C14)(*(undefined4 *)(in_ECX + 0xe));
    iVar2 = *piVar3;
    if (param_1 + -1 < *piVar3) {
      iVar2 = param_1 + -1;
    }
    for (; 0 < iVar2; iVar2 = iVar2 + -1) {
      if (((*(byte *)(iVar2 + iVar1) & 8) != 0) ||
         (((*(byte *)(iVar2 + iVar1) & 2) == 0 && ((*(byte *)(iVar2 + -1 + iVar1) & 2) != 0)))) {
        *param_2 = iVar2;
        return;
      }
    }
    *param_2 = 0;
  }
  return;
}

/* ---- 1009b740 CUniBuffer::GetNextItemPos  size=200  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CUniBuffer::GetNextItemPos(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int in_ECX;
  int *unaff_EBP;
  int *unaff_EDI;
  
  *param_2 = param_1;
  if ((((*(char *)(in_ECX + 0xd) == '\0') || (iVar1 = Analyse(), -1 < iVar1)) &&
      (iVar1 = (*(code *)g_10102C10)(*(undefined4 *)(in_ECX + 0xe)), iVar1 != 0)) &&
     (iVar2 = (*(code *)g_10102C14)(*(undefined4 *)(in_ECX + 0xe)), iVar2 != 0)) {
    piVar3 = (int *)(*(code *)g_10102C14)(*(undefined4 *)(in_ECX + 0xe));
    iVar2 = *piVar3;
    if (param_1 + 1 < *piVar3) {
      iVar2 = param_1 + 1;
    }
    piVar3 = (int *)(*(code *)g_10102C14)(*(undefined4 *)(in_ECX + 0xe));
    if (iVar2 < *piVar3 + -1) {
      do {
        if ((*(byte *)(iVar2 + iVar1) & 8) != 0) {
          *unaff_EDI = iVar2;
          return;
        }
        if (((*(byte *)(iVar2 + iVar1) & 2) != 0) && ((*(byte *)(iVar2 + 1 + iVar1) & 2) == 0)) {
          *unaff_EDI = iVar2 + 1;
          return;
        }
        iVar2 = iVar2 + 1;
        piVar3 = (int *)(*(code *)g_10102C14)(*(undefined4 *)(in_ECX + 0xe));
      } while (iVar2 < *piVar3 + -1);
    }
    piVar3 = (int *)(*(code *)g_10102C14)(*(undefined4 *)(in_ECX + 0xe));
    *unaff_EBP = *piVar3 + -1;
  }
  return;
}

/* ---- 1009b810 CUniBuffer::SetText  size=93  callers=3  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CUniBuffer::SetText(LPCWSTR param_1)

{
  int iVar1;
  uint uVar2;
  char cVar3;
  int iVar4;
  undefined4 *in_ECX;
  
  iVar4 = lstrlenW(param_1);
  iVar4 = iVar4 + 1;
  if (iVar4 < 0xffff) {
    iVar1 = in_ECX[1];
    while ((iVar1 < iVar4 && (cVar3 = SetBufferSize(0xffffffff), cVar3 != '\0'))) {
      iVar1 = in_ECX[1];
    }
    uVar2 = in_ECX[1];
    if (iVar4 <= (int)uVar2) {
      if (uVar2 < 0x80000000) {
        StringCopyWorkerW(*in_ECX,uVar2,param_1);
      }
      *(undefined1 *)((int)in_ECX + 0xd) = 1;
      return 1;
    }
  }
  return 0;
}

/* ---- 1009b870 CUniBuffer::SetTextAnsi  size=92  callers=1  [reversed] ----
 */
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* samp-re: reversed */

undefined4 CUniBuffer::SetTextAnsi(LPCSTR param_1)

{
  int iVar1;
  undefined1 local_1004 [4096];
  undefined4 uStack_4;
  
  uStack_4 = 0x1009b87a;
  iVar1 = lstrlenA(param_1);
  if (0x400 < iVar1) {
    return 0;
  }
  AnsiToWide(param_1,local_1004,0x800);
  SetText(local_1004);
  return 1;
}

/* ---- 1009b8d0 CUniBuffer::Initialize  size=333  callers=1  [reversed] ----
 * strings: '\\usp10.dll'; '\\usp10.dll'; 'ScriptApplyDigitSubstitution'; 'ScriptStringAnalyse'; 'ScriptStringCPtoX'; 'ScriptStringXtoCP'; 'ScriptStringFree'; 'ScriptString_pLogAttr'
 */
/* samp-re: reversed */

void CUniBuffer::Initialize(void)

{
  UINT UVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  FARPROC pFVar5;
  CHAR local_108 [260];
  undefined1 auStack_4 [4];
  
  if (g_101424D8 == (HMODULE)0x0) {
    UVar1 = GetSystemDirectoryA(local_108,0x105);
    if (UVar1 != 0) {
      iVar2 = lstrlenA(local_108);
      iVar3 = lstrlenA("\\usp10.dll");
      if (iVar3 + iVar2 < 0x105) {
        iVar2 = 0x104;
        pcVar4 = local_108;
        do {
          if (*pcVar4 == '\0') {
            if (iVar2 != 0) {
              StringCopyWorkerA(auStack_4 + -iVar2,0x104 - (-iVar2 + 0x104),"\\usp10.dll");
            }
            break;
          }
          pcVar4 = pcVar4 + 1;
          iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
        g_101424D8 = LoadLibraryA(local_108);
        if (g_101424D8 != (HMODULE)0x0) {
          pFVar5 = GetProcAddress(g_101424D8,"ScriptApplyDigitSubstitution");
          if (pFVar5 != (FARPROC)0x0) {
            g_10102BFC = pFVar5;
          }
          pFVar5 = GetProcAddress(g_101424D8,"ScriptStringAnalyse");
          if (pFVar5 != (FARPROC)0x0) {
            g_10102C00 = pFVar5;
          }
          pFVar5 = GetProcAddress(g_101424D8,"ScriptStringCPtoX");
          if (pFVar5 != (FARPROC)0x0) {
            g_10102C04 = pFVar5;
          }
          pFVar5 = GetProcAddress(g_101424D8,"ScriptStringXtoCP");
          if (pFVar5 != (FARPROC)0x0) {
            g_10102C08 = pFVar5;
          }
          pFVar5 = GetProcAddress(g_101424D8,"ScriptStringFree");
          if (pFVar5 != (FARPROC)0x0) {
            g_10102C0C = pFVar5;
          }
          pFVar5 = GetProcAddress(g_101424D8,"ScriptString_pLogAttr");
          if (pFVar5 != (FARPROC)0x0) {
            g_10102C10 = pFVar5;
          }
          pFVar5 = GetProcAddress(g_101424D8,"ScriptString_pcOutChars");
          if (pFVar5 != (FARPROC)0x0) {
            g_10102C14 = pFVar5;
          }
        }
      }
    }
  }
  return;
}

/* ---- 1009ba20 CUniBuffer::CUniBuffer  size=53  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CUniBuffer::CUniBuffer(int param_1)

{
  undefined4 *in_ECX;
  
  Initialize();
  in_ECX[1] = 0;
  *in_ECX = 0;
  *(undefined1 *)((int)in_ECX + 0xd) = 1;
  *(undefined4 *)((int)in_ECX + 0xe) = 0;
  *(undefined4 *)((int)in_ECX + 9) = 0;
  *(undefined1 *)(in_ECX + 2) = 0;
  *(undefined1 *)((int)in_ECX + 0x12) = 0;
  if (0 < param_1) {
    SetBufferSize(param_1);
  }
  return;
}

/* ---- 1009ba60 CUniBuffer::SetCharAnsi  size=234  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CUniBuffer::SetCharAnsi(int param_1,undefined4 param_2)

{
  BOOL BVar1;
  int in_ECX;
  undefined4 *puVar2;
  char local_1c;
  BYTE local_1b;
  undefined1 local_1a;
  uint local_18;
  undefined4 local_13;
  undefined4 local_f;
  undefined4 local_b;
  undefined4 local_7;
  undefined2 local_3;
  undefined1 local_1;
  
  local_1c = *(char *)(in_ECX + 8);
  local_18 = 0;
  if (local_1c != '\0') {
    local_1b = (BYTE)param_2;
    local_1a = 0;
    MultiByteToWideChar(0,0,&local_1c,2,(LPWSTR)&local_18,1);
    InsertChar(param_1,local_18);
    *(undefined1 *)(in_ECX + 8) = 0;
    return 1;
  }
  BVar1 = IsDBCSLeadByteEx(0,(BYTE)param_2);
  if (BVar1 != 0) {
    *(BYTE *)(in_ECX + 8) = (BYTE)param_2;
    return 0;
  }
  MultiByteToWideChar(0,0,(LPCSTR)&param_2,1,(LPWSTR)&local_18,1);
  CUniBuffer(local_18 & 0xffff);
  puVar2 = (undefined4 *)(param_1 * 0x13 + in_ECX);
  *puVar2 = local_13;
  puVar2[1] = local_f;
  puVar2[2] = local_b;
  puVar2[3] = local_7;
  *(undefined2 *)(puVar2 + 4) = local_3;
  *(undefined1 *)((int)puVar2 + 0x12) = local_1;
  ~CUniBuffer();
  return 1;
}

/* ---- 1009bb70 FUN_1009bb70  size=7  callers=10  [library] ----
 */
void FUN_1009bb70(void)

{
  undefined4 *in_ECX;
  
  *in_ECX = &PTR_ScalarDelete_100ec28c;
  return;
}

/* ---- 1009bb80 CEntity::ScalarDelete  size=31  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CEntity::ScalarDelete(byte param_1)

{
  undefined4 *in_ECX;
  
  *in_ECX = &PTR_ScalarDelete_100ec28c;
  if ((param_1 & 1) != 0) {
    crt::Delete(in_ECX);
  }
  return;
}

/* ---- 1009bba0 CActorPed::Construct  size=322  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CActorPed::Construct(undefined4 param_1,float param_2,float param_3,float param_4)

{
  undefined4 uVar1;
  undefined4 *in_ECX;
  int iVar2;
  undefined4 *puVar3;
  undefined4 local_14 [2];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e4608;
  local_c = ExceptionList;
  puVar3 = in_ECX;
  ExceptionList = &local_c;
  for (iVar2 = 0xf; puVar3 = puVar3 + 1, iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
  }
  *in_ECX = &PTR_ScalarDelete_100ec298;
  in_ECX[0x12] = 0;
  in_ECX[0x11] = 0;
  *(undefined1 *)((int)in_ECX + 0x55) = 0;
  local_4 = 0;
  local_14[0] = 0;
  iVar2 = CGame::IsModelLoaded(param_1);
  if (iVar2 == 0) {
    CGame::RequestModel(param_1,2);
    CGame::LoadRequestedModels();
    iVar2 = CGame::IsModelLoaded(param_1);
    while (iVar2 == 0) {
      Sleep(1);
      iVar2 = CGame::IsModelLoaded(param_1);
    }
  }
  game::ScriptCommand(&DAT_100ec200,5,param_1,(double)param_2,(double)param_3,
                      (double)(param_4 - 1.0),local_14);
  game::ScriptCommand();
  in_ECX[0x11] = local_14[0];
  uVar1 = game::GetPedFromRef(local_14[0]);
  in_ECX[0x12] = uVar1;
  in_ECX[0x10] = uVar1;
  game::ScriptCommand(&DAT_100ec228,in_ECX[0x11],0);
  game::ScriptCommand();
  ExceptionList = local_c;
  return;
}

/* ---- 1009bcf0 CActorPed::DestroyPed  size=83  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CActorPed::DestroyPed(void)

{
  undefined4 *puVar1;
  int iVar2;
  int in_ECX;
  
  puVar1 = *(undefined4 **)(in_ECX + 0x48);
  if (puVar1 != (undefined4 *)0x0) {
    iVar2 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
    if ((iVar2 != 0) && (**(int **)(in_ECX + 0x48) != 0x863c40)) {
      (**(code **)*puVar1)(1);
      *(undefined4 *)(in_ECX + 0x48) = 0;
      *(undefined4 *)(in_ECX + 0x40) = 0;
      return;
    }
  }
  *(undefined4 *)(in_ECX + 0x44) = 0;
  *(undefined4 *)(in_ECX + 0x48) = 0;
  *(undefined4 *)(in_ECX + 0x40) = 0;
  return;
}

/* ---- 1009bd50 CActorPed::ApplyAnimation  size=203  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CActorPed::ApplyAnimation
               (undefined4 param_1,char *param_2,float param_3,undefined4 param_4,undefined4 param_5
               ,undefined4 param_6,undefined4 param_7,undefined4 param_8)

{
  int iVar1;
  int in_ECX;
  int iVar2;
  
  iVar2 = 0;
  if (((*(int *)(in_ECX + 0x48) != 0) &&
      (iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44)), iVar1 != 0)) &&
     (iVar1 = crt::stricmp(param_2,"SEX"), iVar1 != 0)) {
    iVar1 = CGame::Unk_100A0560(param_2);
    if (iVar1 == 0) {
      CGame::Unk_100A0540(param_2);
      iVar1 = CGame::Unk_100A0560(param_2);
      while (iVar1 == 0) {
        Sleep(1);
        iVar2 = iVar2 + 1;
        if (iVar2 == 0xf) {
          return;
        }
        iVar1 = CGame::Unk_100A0560(param_2);
      }
    }
    game::ScriptCommand(&DAT_100ec264,*(undefined4 *)(in_ECX + 0x44),param_1,param_2,(double)param_3
                        ,param_4,param_5,param_6,param_7,param_8);
  }
  return;
}

/* ---- 1009be20 game::FlushActorTasks  size=27  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 game::FlushActorTasks(void)

{
  (*(code *)0x601640)(1);
  return 1;
}

/* ---- 1009be40 CActorPed::ClearAnimations  size=19  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CActorPed::ClearAnimations(void)

{
  int in_ECX;
  
  DAT_10143d1c = *(int *)(in_ECX + 0x48);
  if (DAT_10143d1c != 0) {
    game::FlushActorTasks();
    return;
  }
  return;
}

/* ---- 1009be60 CActorPed::SetFacingAngle  size=49  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CActorPed::SetFacingAngle(undefined4 param_1)

{
  int iVar1;
  int in_ECX;
  float10 fVar2;
  
  if (*(int *)(in_ECX + 0x48) != 0) {
    iVar1 = game::GetPedFromRef(*(undefined4 *)(in_ECX + 0x44));
    if (iVar1 != 0) {
      fVar2 = (float10)game::DegToHeading(param_1);
      *(float *)(*(int *)(in_ECX + 0x48) + 0x55c) = (float)fVar2;
    }
  }
  return;
}

/* ---- 1009bea0 CActorPed::GetHealth  size=21  callers=0  [reversed] ----
 */
/* samp-re: reversed */

float10 CActorPed::GetHealth(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x48) == 0) {
    return (float10)0.0;
  }
  return (float10)*(float *)(*(int *)(in_ECX + 0x48) + 0x540);
}

/* ---- 1009bec0 CActorPed::SetHealth  size=59  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CActorPed::SetHealth(undefined4 param_1)

{
  float fVar1;
  int in_ECX;
  
  if ((*(int *)(in_ECX + 0x48) != 0) &&
     (*(undefined4 *)(*(int *)(in_ECX + 0x48) + 0x540) = param_1,
     fVar1 = *(float *)(*(int *)(in_ECX + 0x48) + 0x540), fVar1 < 0.0 != (fVar1 == 0.0))) {
    game::ScriptCommand(&DAT_100ec250,*(undefined4 *)(in_ECX + 0x44));
  }
  return;
}

/* ---- 1009bf00 CActorPed::GetArmour  size=21  callers=0  [reversed] ----
 */
/* samp-re: reversed */

float10 CActorPed::GetArmour(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x48) == 0) {
    return (float10)0.0;
  }
  return (float10)*(float *)(*(int *)(in_ECX + 0x48) + 0x548);
}

/* ---- 1009bf20 CActorPed::SetArmour  size=20  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CActorPed::SetArmour(undefined4 param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x48) != 0) {
    *(undefined4 *)(*(int *)(in_ECX + 0x48) + 0x548) = param_1;
  }
  return;
}

/* ---- 1009bf40 CActorPed::GetPedFlags  size=15  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CActorPed::GetPedFlags(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x48) == 0) {
    return 0;
  }
  return *(undefined4 *)(*(int *)(in_ECX + 0x48) + 0x46c);
}

/* ---- 1009bf50 CActorPed::SetPedFlags  size=20  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CActorPed::SetPedFlags(undefined4 param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x48) != 0) {
    *(undefined4 *)(*(int *)(in_ECX + 0x48) + 0x46c) = param_1;
  }
  return;
}

/* ---- 1009bf70 CActorPed::IsDead  size=35  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CActorPed::IsDead(void)

{
  int in_ECX;
  
  if ((*(int *)(in_ECX + 0x48) != 0) && (0.0 < *(float *)(*(int *)(in_ECX + 0x48) + 0x540))) {
    return 0;
  }
  return 1;
}

/* ---- 1009bfa0 CActorPed::GetState  size=10  callers=0  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CActorPed::GetState(void)

{
  int in_ECX;
  
  return CONCAT31((int3)((uint)*(int *)(in_ECX + 0x48) >> 8),
                  *(undefined1 *)(*(int *)(in_ECX + 0x48) + 0x530));
}

/* ---- 1009bfb0 CActorPed::SetState  size=21  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CActorPed::SetState(byte param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x48) != 0) {
    *(uint *)(*(int *)(in_ECX + 0x48) + 0x530) = (uint)param_1;
  }
  return;
}

/* ---- 1009bfd0 CActorPed::IsInVehicle  size=21  callers=0  [reversed] ----
 */
/* samp-re: reversed */

uint CActorPed::IsInVehicle(void)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x48) == 0) {
    return 0;
  }
  return *(uint *)(*(int *)(in_ECX + 0x48) + 0x46c) >> 8 & 1;
}

/* ---- 1009bff0 CActorPed::SetInvulnerable  size=78  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CActorPed::SetInvulnerable(char param_1)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x48) != 0) {
    *(char *)(in_ECX + 0x55) = param_1;
    if (param_1 != '\0') {
      game::ScriptCommand(&DAT_100ec214,*(undefined4 *)(in_ECX + 0x44),1,1,1,1,1);
      return;
    }
    game::ScriptCommand(&DAT_100ec214,*(undefined4 *)(in_ECX + 0x44),0,0,0,1,0);
  }
  return;
}

