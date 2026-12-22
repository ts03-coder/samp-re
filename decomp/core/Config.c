/*
 * Module: core/Config (own)
 * Range: 0x10065800-0x10065D10
 * Notes: CConfig ctor 0x10065C70, '%s="%s"'
 * Functions: 7
 */

/* ---- 10065860 CConfig::Save  size=163  callers=3  [reversed] ----
 * strings: '%s=%f\n'; '%s="%s"\n'; '%s=%d\n'
 */
/* samp-re: reversed */

undefined4 CConfig::Save(void)

{
  int iVar1;
  FILE *_File;
  int in_ECX;
  int iVar2;
  int *piVar3;
  int *piVar4;
  char *_Format;
  undefined8 uVar5;
  
  _File = (FILE *)crt::fopen(in_ECX + 0x8200,&DAT_100e9b44);
  if (_File == (FILE *)0x0) {
    return 0;
  }
  piVar3 = (int *)(in_ECX + 0x39);
  piVar4 = (int *)(in_ECX + 0x7a00);
  iVar2 = 0x200;
  do {
    if (*piVar4 != 0) {
      iVar1 = piVar3[-3];
      if (iVar1 == 1) {
        uVar5 = CONCAT44(piVar3[-2],(int)piVar3 + -0x39);
        _Format = "%s=%d\n";
LAB_100658de:
        _fprintf(_File,_Format,uVar5);
      }
      else if (iVar1 == 2) {
        if (*piVar3 != 0) {
          uVar5 = CONCAT44(*piVar3,(int)piVar3 + -0x39);
          _Format = "%s=\"%s\"\n";
          goto LAB_100658de;
        }
      }
      else if (iVar1 == 3) {
        _fprintf(_File,"%s=%f\n",(int)piVar3 + -0x39,(double)(float)piVar3[-1]);
      }
    }
    piVar4 = piVar4 + 1;
    piVar3 = (int *)((int)piVar3 + 0x3d);
    iVar2 = iVar2 + -1;
    if (iVar2 == 0) {
      crt::fclose(_File);
      return 1;
    }
  } while( true );
}

/* ---- 10065910 CConfig::SetIntValue  size=89  callers=12  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CConfig::SetIntValue(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = FindEntry(param_1);
  if ((iVar1 < 0) && (iVar1 = AddEntry(param_1), iVar1 < 0)) {
    return 0;
  }
  iVar1 = iVar1 * 0x3d + in_ECX;
  if (param_3 == 0) {
    if (*(int *)(iVar1 + 0x29) != 0) {
      return 0;
    }
  }
  else {
    *(undefined4 *)(iVar1 + 0x29) = 1;
  }
  *(undefined4 *)(iVar1 + 0x31) = param_2;
  *(undefined4 *)(iVar1 + 0x2d) = 1;
  Save();
  return 1;
}

/* ---- 10065970 CConfig::SetStringValue  size=155  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CConfig::SetStringValue(undefined4 param_1,char *param_2,int param_3)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  int in_ECX;
  
  iVar2 = FindEntry(param_1);
  if ((iVar2 < 0) && (iVar2 = AddEntry(param_1), iVar2 < 0)) {
    return 0;
  }
  iVar2 = iVar2 * 0x3d + in_ECX;
  if (param_3 == 0) {
    if (*(int *)(iVar2 + 0x29) != 0) {
      return 0;
    }
  }
  else {
    *(undefined4 *)(iVar2 + 0x29) = 1;
  }
  *(undefined4 *)(iVar2 + 0x2d) = 2;
  if (*(void **)(iVar2 + 0x39) != (void *)0x0) {
    crt::free(*(void **)(iVar2 + 0x39));
  }
  pcVar3 = param_2;
  do {
    cVar1 = *pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '\0');
  pcVar3 = SampCalloc(1,(size_t)(pcVar3 + (1 - (int)(param_2 + 1))));
  *(char **)(iVar2 + 0x39) = pcVar3;
  do {
    cVar1 = *param_2;
    param_2 = param_2 + 1;
    *pcVar3 = cVar1;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '\0');
  Save();
  return 1;
}

/* ---- 10065a10 CConfig::SetFloatValue  size=95  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CConfig::SetFloatValue(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = FindEntry(param_1);
  if ((iVar1 < 0) && (iVar1 = AddEntry(param_1), iVar1 < 0)) {
    return 0;
  }
  iVar1 = iVar1 * 0x3d + in_ECX;
  if (param_3 == 0) {
    if (*(int *)(iVar1 + 0x29) != 0) {
      return 0;
    }
  }
  else {
    *(undefined4 *)(iVar1 + 0x29) = 1;
  }
  *(undefined4 *)(iVar1 + 0x35) = param_2;
  *(undefined4 *)(iVar1 + 0x2d) = 3;
  Save();
  return 1;
}

/* ---- 10065a70 CConfig::ParseValue  size=140  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CConfig::ParseValue(undefined4 param_1,char *param_2)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  long lVar4;
  double dVar5;
  undefined4 uVar6;
  
  iVar2 = DetectValueType(param_2);
  if (iVar2 == 1) {
    uVar6 = 0;
    lVar4 = _atol(param_2);
    SetIntValue(param_1,lVar4,uVar6);
  }
  else {
    if (iVar2 == 2) {
      pcVar3 = param_2;
      do {
        cVar1 = *pcVar3;
        pcVar3 = pcVar3 + 1;
      } while (cVar1 != '\0');
      _strncpy(param_2,param_2 + 1,(size_t)(pcVar3 + (-1 - (int)(param_2 + 1))));
      param_2[(int)(pcVar3 + (-2 - (int)(param_2 + 1)))] = '\0';
      SetStringValue(param_1,param_2,0);
      return;
    }
    if (iVar2 == 3) {
      uVar6 = 0;
      dVar5 = _atof(param_2);
      SetFloatValue(param_1,(float)dVar5,uVar6);
      return;
    }
  }
  return;
}

/* ---- 10065b00 CConfig::Load  size=351  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CConfig::Load(void)

{
  byte bVar1;
  char cVar2;
  FILE *_File;
  int iVar3;
  int in_ECX;
  int iVar4;
  char *pcVar5;
  int iVar6;
  char acStack_30d [261];
  undefined1 local_208 [260];
  char local_104 [260];
  
  _File = (FILE *)crt::fopen(in_ECX + 0x8200,&DAT_100e9b48);
  if (_File == (FILE *)0x0) {
    return 0;
  }
  bVar1 = (byte)_File->_flag;
  do {
    if ((bVar1 & 0x10) != 0) {
      crt::fclose(_File);
      return 1;
    }
    _fgets(local_104,0x100,_File);
    iVar6 = 0;
    iVar4 = 0;
    for (pcVar5 = local_104; (*pcVar5 == ' ' || (*pcVar5 == '\t')); pcVar5 = pcVar5 + 1) {
    }
    cVar2 = *pcVar5;
    if ((((cVar2 != '\0') && (cVar2 != ';')) && (cVar2 != '\n')) && (cVar2 != '[')) {
      do {
        if (((cVar2 == ' ') || (cVar2 == '=')) ||
           ((cVar2 == '\n' || ((cVar2 == '\t' || (cVar2 == ';')))))) break;
        iVar3 = _toupper((int)cVar2);
        local_208[iVar6] = (char)iVar3;
        cVar2 = pcVar5[1];
        iVar6 = iVar6 + 1;
        pcVar5 = pcVar5 + 1;
      } while (cVar2 != '\0');
      if (iVar6 != 0) {
        local_208[iVar6] = 0;
        for (; (*pcVar5 == ' ' || (*pcVar5 == '\t')); pcVar5 = pcVar5 + 1) {
        }
        if (*pcVar5 == '=') {
          do {
            do {
              cVar2 = pcVar5[1];
              pcVar5 = pcVar5 + 1;
            } while (cVar2 == ' ');
          } while (cVar2 == '\t');
          if (cVar2 != '\0') {
            do {
              if (cVar2 == '\n') break;
              acStack_30d[iVar4 + 1] = cVar2;
              cVar2 = pcVar5[1];
              iVar4 = iVar4 + 1;
              pcVar5 = pcVar5 + 1;
            } while (cVar2 != '\0');
            if (iVar4 != 0) {
              acStack_30d[iVar4 + 1] = '\0';
              for (pcVar5 = acStack_30d + iVar4;
                  ((cVar2 = *pcVar5, cVar2 == ' ' || (cVar2 == '\t')) || (cVar2 == '\r'));
                  pcVar5 = pcVar5 + -1) {
                *pcVar5 = '\0';
              }
              ParseValue(local_208,acStack_30d + 1);
            }
          }
        }
      }
    }
    bVar1 = (byte)_File->_flag;
  } while( true );
}

/* ---- 10065c70 CConfig::CConfig  size=122  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CConfig::CConfig(char *param_1)

{
  char cVar1;
  undefined4 *in_ECX;
  int iVar2;
  char *pcVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  
  puVar4 = in_ECX + 0x1e80;
  iVar5 = 0x200;
  puVar6 = in_ECX;
  do {
    puVar7 = puVar6;
    for (iVar2 = 0xf; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar7 = 0;
      puVar7 = puVar7 + 1;
    }
    *(undefined1 *)puVar7 = 0;
    *puVar4 = 0;
    puVar4 = puVar4 + 1;
    puVar6 = (undefined4 *)((int)puVar6 + 0x3d);
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  *(undefined4 *)((int)in_ECX + 0x8305) = 0;
  if (param_1 != (char *)0x0) {
    pcVar3 = param_1;
    do {
      cVar1 = *pcVar3;
      pcVar3 = pcVar3 + 1;
    } while (cVar1 != '\0');
    if (pcVar3 != param_1 + 1) {
      iVar5 = 0x8200 - (int)param_1;
      do {
        cVar1 = *param_1;
        param_1[(int)((int)in_ECX + iVar5)] = cVar1;
        param_1 = param_1 + 1;
      } while (cVar1 != '\0');
      Load();
    }
  }
  return;
}

