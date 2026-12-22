/*
 * Module: audio/AudioStream (own)
 * Range: 0x10065D10-0x10066670
 * Notes: BASS, "StreamTitle='", "Audio stream: %s"
 * Functions: 8
 */

/* ---- 10065d10 CAudioStream::Initialize  size=210  callers=1  [reversed] ----
 * strings: 'SA-MP/0.3'; 'audioproxyoff'; 'audioproxyoff'; 'audioproxyoff'
 */
/* samp-re: reversed */

undefined4 CAudioStream::Initialize(void)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined1 *in_ECX;
  
  DAT_1012e68c = 0;
  bass::Free();
  iVar2 = bass::Init(0xffffffff,0xac44,0,0,0);
  if (iVar2 != 0) {
    bass::SetConfigPtr(0x10,s_SA_MP_0_3_101027b0);
    CGame::Unk_100A1B50();
    uVar3 = FUN_100c7c84();
    bass::SetConfig(5,uVar3);
    bass::SetConfig(0x15,1);
    bass::SetConfig(0xb,10000);
    cVar1 = CConfig::IsValueSet("audioproxyoff");
    if (cVar1 == '\0') {
      CConfig::SetIntValue("audioproxyoff",0,0);
    }
    iVar2 = CConfig::GetIntValue("audioproxyoff");
    if (iVar2 != 0) {
      bass::SetConfigPtr(0x11,0);
    }
    bass::SetEAXParameters(0xffffffff,0,0xbf800000,0xbf800000);
    *in_ECX = 1;
    return 1;
  }
  return 0;
}

/* ---- 10065df0 CAudioStream::Stop  size=93  callers=4  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CAudioStream::Stop(char param_1)

{
  char *in_ECX;
  
  if ((*in_ECX != '\0') && (DAT_1012e690 != '\0')) {
    DAT_101027ba = 1;
    if (param_1 != '\0') {
      while (DAT_1012e690 != '\0') {
        Sleep(2);
      }
    }
    bass::StreamFree(DAT_1012e68c);
    DAT_1012e68c = 0;
    return 1;
  }
  return 0;
}

/* ---- 10065e50 audio::UpdateMeta  size=291  callers=2  [reversed] ----
 * strings: "StreamTitle='"; 'artist='; 'title='
 */
/* samp-re: reversed */

void audio::UpdateMeta(void)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  int iVar4;
  undefined4 *puVar5;
  char *pcVar6;
  
  puVar5 = &DAT_1012e480;
  for (iVar4 = 0x40; iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar5 = 0;
    puVar5 = puVar5 + 1;
  }
  *(undefined1 *)puVar5 = 0;
  pcVar2 = (char *)bass::GetTags(DAT_1012e68c,5);
  if (pcVar2 == (char *)0x0) {
    pcVar2 = (char *)bass::GetTags(DAT_1012e68c,2);
    if (pcVar2 != (char *)0x0) {
      pcVar3 = (char *)0x0;
      pcVar6 = (char *)0x0;
      if (*pcVar2 != '\0') {
        do {
          iVar4 = __strnicmp(pcVar2,"artist=",7);
          if (iVar4 == 0) {
            pcVar3 = pcVar2 + 7;
          }
          iVar4 = __strnicmp(pcVar2,"title=",6);
          if (iVar4 == 0) {
            pcVar6 = pcVar2 + 6;
          }
          do {
            cVar1 = *pcVar2;
            pcVar2 = pcVar2 + 1;
          } while (cVar1 != '\0');
        } while (*pcVar2 != '\0');
        if (pcVar3 != (char *)0x0) {
          __snprintf((char *)&DAT_1012e480,0x100,"%s - %s",pcVar3,pcVar6);
          return;
        }
        if (pcVar6 != (char *)0x0) {
          __snprintf((char *)&DAT_1012e480,0x100,"%s",pcVar6);
        }
      }
    }
  }
  else {
    pcVar2 = _strstr(pcVar2,"StreamTitle=\'");
    if (pcVar2 != (char *)0x0) {
      pcVar2 = __strdup(pcVar2 + 0xd);
      pcVar3 = _strchr(pcVar2,0x3b);
      pcVar3[-1] = '\0';
      __snprintf((char *)&DAT_1012e480,0x100,"%s",pcVar2);
      crt::free(pcVar2);
      return;
    }
  }
  return;
}

/* ---- 10065f80 audio::MetaSync  size=8  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void audio::MetaSync(void)

{
  UpdateMeta();
  return;
}

/* ---- 10065f90 audio::StreamThread  size=602  callers=0  [reversed] ----
 * strings: 'icy-name:'
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void audio::StreamThread(void)

{
  char cVar1;
  HWND pHVar2;
  char *_Str1;
  HWND pHVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *puVar6;
  float10 fVar7;
  
  DAT_1012e690 = 1;
  if (DAT_1012e68c != 0) {
    bass::Stop(DAT_1012e68c);
    DAT_1012e68c = 0;
  }
  DAT_1012e68c = bass::StreamCreateURL(&DAT_1012e378,0,0x940000,0,0);
  bass::Play(DAT_1012e68c,0);
  puVar6 = &DAT_1012e270;
  for (iVar5 = 0x40; iVar5 != 0; iVar5 = iVar5 + -1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
  *(undefined1 *)puVar6 = 0;
  puVar6 = &DAT_1012e588;
  for (iVar5 = 0x40; iVar5 != 0; iVar5 = iVar5 + -1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
  *(undefined1 *)puVar6 = 0;
  _Str1 = (char *)bass::GetTags(DAT_1012e68c,4);
  if ((_Str1 != (char *)0x0) ||
     (_Str1 = (char *)bass::GetTags(DAT_1012e68c,3), _Str1 != (char *)0x0)) {
    cVar1 = *_Str1;
    while (cVar1 != '\0') {
      iVar5 = __strnicmp(_Str1,"icy-name:",9);
      if (iVar5 == 0) {
        __snprintf((char *)&DAT_1012e270,0x100,"%s",_Str1 + 9);
      }
      iVar5 = __strnicmp(_Str1,"icy-url:",8);
      if (iVar5 == 0) {
        __snprintf((char *)&DAT_1012e588,0x100,"%s",_Str1 + 8);
      }
      do {
        cVar1 = *_Str1;
        _Str1 = _Str1 + 1;
      } while (cVar1 != '\0');
      cVar1 = *_Str1;
    }
  }
  UpdateMeta();
  bass::SetSync(DAT_1012e68c,4,0,0,MetaSync,0);
  bass::SetSync(DAT_1012e68c,0xc,0,0,MetaSync,0);
  while (DAT_101027ba == '\0') {
    bass::GetFilePosition(DAT_1012e68c,4);
    iVar5 = CGame::Unk_100A0210();
    pHVar2 = _DAT_00c97c1c;
    if ((iVar5 == 0) && (pHVar3 = GetForegroundWindow(), pHVar3 == pHVar2)) {
      if (DAT_1012e6a0 == '\0') {
        CGame::Unk_100A1B50();
        uVar4 = FUN_100c7c84();
      }
      else {
        CGame::Unk_100A1B50();
        FUN_100c7c84();
        iVar5 = CGame::FindPlayerPed();
        if ((iVar5 == 0) ||
           (fVar7 = (float10)CEntity::GetDistanceFromPoint(DAT_1012e694,DAT_1012e698,DAT_1012e69c),
           (float10)_DAT_101027bc <= fVar7)) {
          uVar4 = 0;
        }
        else {
          uVar4 = FUN_100c7c84();
        }
      }
    }
    else {
      uVar4 = 0;
    }
    bass::SetConfig(5,uVar4);
    Sleep(0x14);
  }
  bass::Stop(DAT_1012e68c);
  DAT_1012e68c = 0;
  DAT_1012e690 = 0;
  return;
}

/* ---- 100661f0 CAudioStream::Play  size=277  callers=1  [reversed] ----
 * strings: 'audiomsgoff'; 'Audio stream: %s'
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4
CAudioStream::Play(char *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                  undefined4 param_5,undefined1 param_6)

{
  char *in_ECX;
  int iVar1;
  undefined4 *puVar2;
  float10 fVar3;
  
  if (*in_ECX != '\0') {
    Stop(1);
    if (DAT_1012e68c != 0) {
      bass::Stop(DAT_1012e68c);
      DAT_1012e68c = 0;
    }
    fVar3 = (float10)CGame::Unk_100A1B50();
    if (fVar3 < (float10)0.0 == (fVar3 == (float10)0.0)) {
      puVar2 = &DAT_1012e378;
      for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 + -1) {
        *puVar2 = 0;
        puVar2 = puVar2 + 1;
      }
      *(undefined1 *)puVar2 = 0;
      _strncpy((char *)&DAT_1012e378,param_1,0x100);
      puVar2 = &DAT_1012e480;
      for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 + -1) {
        *puVar2 = 0;
        puVar2 = puVar2 + 1;
      }
      *(undefined1 *)puVar2 = 0;
      puVar2 = &DAT_1012e270;
      for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 + -1) {
        *puVar2 = 0;
        puVar2 = puVar2 + 1;
      }
      *(undefined1 *)puVar2 = 0;
      puVar2 = &DAT_1012e588;
      for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 + -1) {
        *puVar2 = 0;
        puVar2 = puVar2 + 1;
      }
      *(undefined1 *)puVar2 = 0;
      DAT_1012e694 = param_2;
      DAT_1012e698 = param_3;
      DAT_1012e69c = param_4;
      _DAT_101027bc = param_5;
      DAT_1012e6a0 = param_6;
      iVar1 = CConfig::GetIntValue("audiomsgoff");
      if (iVar1 == 0) {
        CChat::AddDebugMessage(g_pChat,"Audio stream: %s",&DAT_1012e378);
      }
      DAT_101027ba = 0;
      __beginthread(audio::StreamThread,0,(void *)0x0);
      return 1;
    }
  }
  return 0;
}

/* ---- 10066310 CAudioStream::Process  size=42  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CAudioStream::Process(void)

{
  char *in_ECX;
  
  if ((*in_ECX != '\0') && (DAT_1012e690 != '\0')) {
    CGame::Unk_100A1B10(0xffffffff);
    CGame::Unk_100A1B30();
    return;
  }
  return;
}

/* ---- 10066340 CAudioStream::DrawInfo  size=209  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CAudioStream::DrawInfo(void)

{
  char *pcVar1;
  char *in_ECX;
  int iVar2;
  char *pcVar3;
  char local_110 [268];
  
  if ((*in_ECX != '\0') && (DAT_1012e690 != '\0')) {
    pcVar3 = local_110;
    for (iVar2 = 0x40; iVar2 != 0; iVar2 = iVar2 + -1) {
      pcVar3[0] = '\0';
      pcVar3[1] = '\0';
      pcVar3[2] = '\0';
      pcVar3[3] = '\0';
      pcVar3 = pcVar3 + 4;
    }
    *pcVar3 = '\0';
    pcVar3 = (char *)&DAT_1012e480;
    do {
      pcVar1 = pcVar3;
      pcVar3 = pcVar1 + 1;
    } while (*pcVar1 != '\0');
    if (pcVar1 != (char *)&DAT_1012e480) {
      pcVar3 = (char *)&DAT_1012e270;
      do {
        pcVar1 = pcVar3;
        pcVar3 = pcVar1 + 1;
      } while (*pcVar1 != '\0');
      if (pcVar1 != (char *)&DAT_1012e270) {
        __snprintf(local_110,0x100,"%s - %s",&DAT_1012e480,&DAT_1012e270);
        CFonts::RenderSmallText
                  (0,local_110,0xf,_DAT_00c17048 + -0x14,_DAT_00c17044,_DAT_00c17048 + 10,0x100,
                   0x99ffffff,0);
      }
    }
  }
  return;
}

