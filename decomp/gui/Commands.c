/*
 * Module: gui/Commands (own)
 * Range: 0x10067D60-0x10068C00
 * Notes: command handlers, RegisterCommands 0x100689A0
 * Functions: 26
 */

/* ---- 10067d60 Cmd::default  size=35  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void Cmd::default(void)

{
  if (g_pNetGame != 0) {
    CLocalPlayer::SendCommand
              (*(CLocalPlayer **)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) + 0x2f3a));
  }
  return;
}

/* ---- 10067d90 Cmd::testdw  size=222  callers=0  [reversed] ----
 * strings: 'Pooper333'; 'Pooper'; 'Pooper'; 'Pooper'; 'Pooper'; 'Pooper'; 'Pooper'; 'Pooper'
 */
/* samp-re: reversed */

void Cmd::testdw(void)

{
  if (g_pDeathWindow != 0) {
    cmd::DeathWindowAdd("Pooper","Pooper333",0xffffffff,0xffffffff,1);
    cmd::DeathWindowAdd("Pooper","Pooper",0xffffffff,0xffffffff,5);
    cmd::DeathWindowAdd("Pooper","Pooper",0xffffffff,0xffffffff,0xf);
    cmd::DeathWindowAdd("Pooper","Pooper",0xffffffff,0xffffffff,0xe);
    cmd::DeathWindowAdd("Pooper","Pooper",0xffffffff,0xffffffff,2);
    cmd::DeathWindowAdd(0,"PooperPooperPooper0001",0xffffffff,0xffffffff,5);
    cmd::DeathWindowAdd(0,"Pooper",0xffffffff,0xffffffff,0xff);
    cmd::DeathWindowAdd("Pooper","PooperPooperPooper0001",0xffffffff,0xffffffff,0);
  }
  return;
}

/* ---- 10067e70 Cmd::ctd  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void Cmd::ctd(void)

{
  g_10118988 = g_10118988 == '\0';
  return;
}

/* ---- 10067e80 Cmd::pagesize  size=117  callers=0  [reversed] ----
 * strings: 'pagesize'; 'pagesize [10-20] (lines)'
 */
/* samp-re: reversed */

void Cmd::pagesize(char *param_1)

{
  char cVar1;
  char *pcVar2;
  long lVar3;
  
  pcVar2 = param_1;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  if (((pcVar2 == param_1 + 1) || (lVar3 = _atol(param_1), lVar3 < 10)) || (0x14 < lVar3)) {
    if (g_pChat != 0) {
      CChat::AddInfoMessage(g_pChat,"pagesize [10-20] (lines)");
    }
    return;
  }
  if (g_pChat != 0) {
    CChat::SetPageSize(lVar3);
  }
  if (g_pConfig == 0) {
    return;
  }
  CConfig::SetIntValue("pagesize",lVar3,0);
  return;
}

/* ---- 10067f00 Cmd::fontsize  size=161  callers=0  [reversed] ----
 * strings: 'fontsize'; 'Valid fontsize: -3 to 5'
 */
/* samp-re: reversed */

void Cmd::fontsize(char *param_1)

{
  char cVar1;
  char *pcVar2;
  long lVar3;
  
  pcVar2 = param_1;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  if (pcVar2 != param_1 + 1) {
    lVar3 = _atol(param_1);
    if ((-4 < lVar3) && (lVar3 < 6)) {
      if (g_pConfig != 0) {
        CConfig::SetIntValue("fontsize",lVar3,0);
      }
      if (g_pFonts != 0) {
        CFonts::Reset();
      }
      if (g_pChat != 0) {
        CChat::OnResetDevice();
        CChat::UpdateScrollBar();
      }
      if (g_pDeathWindow != 0) {
        CDeathWindow::ResetFonts();
      }
      game::RecalcDialogs();
      return;
    }
  }
  if (g_pChat != 0) {
    CChat::AddInfoMessage(g_pChat,"Valid fontsize: -3 to 5");
  }
  return;
}

/* ---- 10067fb0 Cmd::nametagstatus  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void Cmd::nametagstatus(void)

{
  if (g_pNetGame != (CNetGame *)0x0) {
    CNetGame::SwitchNametagStatus(g_pNetGame);
    return;
  }
  return;
}

/* ---- 10067fc0 Cmd::timestamp  size=93  callers=0  [reversed] ----
 * strings: 'timestamp'; 'timestamp'
 */
/* samp-re: reversed */

void Cmd::timestamp(void)

{
  int iVar1;
  
  iVar1 = g_pChat;
  if (g_pChat != 0) {
    if (*(char *)(g_pChat + 0xc) == '\0') {
      *(undefined1 *)(g_pChat + 0xc) = 1;
      *(undefined4 *)(iVar1 + 0x63da) = 1;
      if (g_pConfig != 0) {
        CConfig::SetIntValue("timestamp",1,0);
      }
    }
    else {
      *(undefined1 *)(g_pChat + 0xc) = 0;
      *(undefined4 *)(iVar1 + 0x63da) = 1;
      if (g_pConfig != 0) {
        CConfig::SetIntValue("timestamp",0,0);
        return;
      }
    }
  }
  return;
}

/* ---- 10068020 Cmd::audiomsg  size=101  callers=0  [reversed] ----
 * strings: 'audiomsgoff'; 'audiomsgoff'; 'Audio messages: On'; 'audiomsgoff'; 'Audio messages: Off'
 */
/* samp-re: reversed */

void Cmd::audiomsg(void)

{
  int iVar1;
  
  iVar1 = CConfig::GetIntValue("audiomsgoff");
  if (iVar1 == 1) {
    CConfig::SetIntValue("audiomsgoff",0,0);
    if (g_pChat != 0) {
      CChat::AddDebugMessage(g_pChat,"Audio messages: On");
      return;
    }
  }
  else {
    CConfig::SetIntValue("audiomsgoff",1,0);
    if (g_pChat != 0) {
      CChat::AddDebugMessage(g_pChat,"Audio messages: Off");
    }
  }
  return;
}

/* ---- 10068090 Cmd::logurls  size=101  callers=0  [reversed] ----
 * strings: 'logurls'; 'logurls'; 'URL messages: Off'; 'logurls'; 'URL messages: On'
 */
/* samp-re: reversed */

void Cmd::logurls(void)

{
  int iVar1;
  
  iVar1 = CConfig::GetIntValue("logurls");
  if (iVar1 == 1) {
    CConfig::SetIntValue("logurls",0,0);
    if (g_pChat != 0) {
      CChat::AddDebugMessage(g_pChat,"URL messages: Off");
      return;
    }
  }
  else {
    CConfig::SetIntValue("logurls",1,0);
    if (g_pChat != 0) {
      CChat::AddDebugMessage(g_pChat,"URL messages: On");
    }
  }
  return;
}

/* ---- 10068100 Cmd::hudscalefix  size=57  callers=0  [reversed] ----
 * strings: 'nohudscalefix'; 'nohudscalefix'
 */
/* samp-re: reversed */

void Cmd::hudscalefix(void)

{
  if (g_10117478 != '\0') {
    g_10117478 = 0;
    CConfig::SetIntValue("nohudscalefix",1,0);
    return;
  }
  g_10117478 = 1;
  CConfig::SetIntValue("nohudscalefix",0,0);
  return;
}

/* ---- 10068140 Cmd::mem  size=27  callers=0  [reversed] ----
 * strings: 'Memory: %u'
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void Cmd::mem(void)

{
  CChat::AddInfoMessage(g_pChat,"Memory: %u",_DAT_008a5a80);
  return;
}

/* ---- 10068160 Cmd::fpslimit  size=131  callers=0  [reversed] ----
 * strings: 'fpslimit'; '-> Frame Limiter: %u'; '-> Frame Limiter: valid amounts are 20-90'
 */
/* samp-re: reversed */

void Cmd::fpslimit(char *param_1)

{
  char cVar1;
  char *pcVar2;
  uint uVar3;
  
  pcVar2 = param_1;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  if (pcVar2 != param_1 + 1) {
    uVar3 = _atol(param_1);
    if ((0x13 < uVar3) && (uVar3 < 0x5b)) {
      CGame::Unk_100A04A0(uVar3);
      if (g_pConfig != 0) {
        CConfig::SetIntValue("fpslimit",uVar3,0);
      }
      CChat::AddDebugMessage(g_pChat,"-> Frame Limiter: %u",uVar3);
      return;
    }
    CChat::AddDebugMessage(g_pChat,"-> Frame Limiter: valid amounts are 20-90",uVar3);
  }
  return;
}

/* ---- 100681f0 Cmd::headmove  size=119  callers=0  [reversed] ----
 * strings: 'disableheadmove'; '-> Head movements disabled'; 'disableheadmove'; '-> Head movements enabled'
 */
/* samp-re: reversed */

void Cmd::headmove(void)

{
  if (g_pGame != 0) {
    if (*(int *)(g_pGame + 0x59) != 0) {
      *(undefined4 *)(g_pGame + 0x59) = 0;
      if (g_pConfig != 0) {
        CConfig::SetIntValue("disableheadmove",1,0);
      }
      CChat::AddDebugMessage(g_pChat,"-> Head movements disabled");
      return;
    }
    *(undefined4 *)(g_pGame + 0x59) = 1;
    if (g_pConfig != 0) {
      CConfig::SetIntValue("disableheadmove",0,0);
    }
    CChat::AddDebugMessage(g_pChat,"-> Head movements enabled");
  }
  return;
}

/* ---- 10068280 Cmd::cmpstat  size=1  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void Cmd::cmpstat(void)

{
  return;
}

/* ---- 10068290 Cmd::save  size=370  callers=0  [reversed] ----
 * strings: '%s\\savedpositions.txt'; "I can't open the savepositions.txt file for append."; 'AddStaticVehicle(%u,%.4f,%.4f,%.4f,%.4f,%u,%u); // %s\n'; '-> InCar position saved'; 'AddPlayerClass(%u,%.4f,%.4f,%.4f,%.4f,0,0,0,0,0,0); // %s\n'; '-> OnFoot position saved'
 */
/* samp-re: reversed */

void Cmd::save(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  FILE *_File;
  int iVar3;
  float local_114;
  char local_110 [268];
  
  iVar1 = CGame::FindPlayerPed();
  uVar2 = game::UserFilesDir();
  PrintStats(local_110,"%s\\savedpositions.txt",uVar2);
  _File = (FILE *)crt::fopen(local_110,&DAT_100e60e4);
  if (_File == (FILE *)0x0) {
    CChat::AddInfoMessage();
    return;
  }
  iVar3 = CPlayerPed::Unk_100AB5E0();
  if (iVar3 != 0) {
    iVar3 = CPlayerPed::GetGtaVehicle();
    uVar2 = game::GetVehicleRef(iVar3);
    game::ScriptCommand(&DAT_100e9d40,uVar2,&local_114);
    iVar1 = *(int *)(iVar3 + 0x14);
    _fprintf(_File,"AddStaticVehicle(%u,%.4f,%.4f,%.4f,%.4f,%u,%u); // %s\n",
             (uint)*(ushort *)(iVar3 + 0x22),(double)*(float *)(iVar1 + 0x30),
             (double)*(float *)(iVar1 + 0x34),(double)*(float *)(iVar1 + 0x38),(double)local_114,
             (uint)*(byte *)(iVar3 + 0x434),(uint)*(byte *)(iVar3 + 0x435),param_1);
    crt::fclose(_File);
    CChat::AddDebugMessage(g_pChat,"-> InCar position saved");
    return;
  }
  iVar3 = *(int *)(iVar1 + 0x2a4);
  game::ScriptCommand(&DAT_100e9d68,*(undefined4 *)(iVar1 + 0x44),&local_114);
  iVar1 = *(int *)(iVar3 + 0x14);
  CEntity::GetModelIndex
            ((double)*(float *)(iVar1 + 0x30),(double)*(float *)(iVar1 + 0x34),
             (double)*(float *)(iVar1 + 0x38),(double)local_114,param_1);
  _fprintf(_File,"AddPlayerClass(%u,%.4f,%.4f,%.4f,%.4f,0,0,0,0,0,0); // %s\n");
  crt::fclose(_File);
  CChat::AddDebugMessage(g_pChat,"-> OnFoot position saved");
  return;
}

/* ---- 10068410 Cmd::rs  size=382  callers=1  [reversed] ----
 * strings: 'rawvehicles.txt'; '%u,%.4f,%.4f,%.4f,%.4f,%u,%u ; %s\n'; '-> InCar pos saved'; '%s\\rawpositions.txt'; "I can't open the rawvehicles.txt file for append."; '%.4f,%.4f,%.4f,%.4f ; %s\n'; '-> OnFoot pos saved'
 */
/* samp-re: reversed */

void Cmd::rs(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  FILE *pFVar3;
  undefined4 uVar4;
  float local_114;
  char local_110 [268];
  
  iVar1 = CGame::FindPlayerPed();
  iVar2 = CPlayerPed::Unk_100AB5E0();
  if (iVar2 == 0) {
    iVar2 = *(int *)(iVar1 + 0x2a4);
    game::ScriptCommand(&DAT_100e9d68,*(undefined4 *)(iVar1 + 0x44),&local_114);
    game::UserFilesDir();
    PrintStats(local_110,"%s\\rawpositions.txt");
    pFVar3 = (FILE *)crt::fopen();
    if (pFVar3 != (FILE *)0x0) {
      iVar1 = *(int *)(iVar2 + 0x14);
      _fprintf(pFVar3,"%.4f,%.4f,%.4f,%.4f ; %s\n",(double)*(float *)(iVar1 + 0x30),
               (double)*(float *)(iVar1 + 0x34),(double)*(float *)(iVar1 + 0x38),(double)local_114,
               param_1);
      crt::fclose(pFVar3);
      CChat::AddInfoMessage(g_pChat,"-> OnFoot pos saved");
      return;
    }
  }
  else {
    pFVar3 = (FILE *)crt::fopen();
    if (pFVar3 != (FILE *)0x0) {
      iVar2 = CPlayerPed::GetGtaVehicle();
      uVar4 = game::GetVehicleRef(iVar2);
      game::ScriptCommand(&DAT_100e9d40,uVar4,&local_114);
      iVar1 = *(int *)(iVar2 + 0x14);
      _fprintf(pFVar3,"%u,%.4f,%.4f,%.4f,%.4f,%u,%u ; %s\n",(uint)*(ushort *)(iVar2 + 0x22),
               (double)*(float *)(iVar1 + 0x30),(double)*(float *)(iVar1 + 0x34),
               (double)*(float *)(iVar1 + 0x38),(double)local_114,(uint)*(byte *)(iVar2 + 0x434),
               (uint)*(byte *)(iVar2 + 0x435),param_1);
      crt::fclose(pFVar3);
      CChat::AddInfoMessage(g_pChat,"-> InCar pos saved");
      return;
    }
  }
  CChat::AddInfoMessage();
  return;
}

/* ---- 10068590 Cmd::player_skin  size=109  callers=0  [reversed] ----
 * strings: 'Usage: player_skin (skin number).'
 */
/* samp-re: reversed */

void Cmd::player_skin(char *param_1)

{
  char cVar1;
  char *pcVar2;
  long lVar3;
  int iVar4;
  
  if (g_bDebugCommands != 0) {
    pcVar2 = param_1;
    do {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    if (pcVar2 == param_1 + 1) {
      CChat::AddInfoMessage(g_pChat,"Usage: player_skin (skin number).");
      return;
    }
    lVar3 = _atol(param_1);
    iVar4 = CGame::Unk_100A0220();
    if ((iVar4 != 0) && (iVar4 = CGame::FindPlayerPed(), iVar4 != 0)) {
      CPlayerPed::SetModelIndex(lVar3);
    }
  }
  return;
}

/* ---- 10068600 Cmd::vehicle  size=308  callers=0  [reversed] ----
 * strings: 'Usage: /v (vehicle id).'; "I couldn't find the player actor."; 'game not loaded.'
 */
/* samp-re: reversed */

void Cmd::vehicle(char *param_1)

{
  char cVar1;
  char *pcVar2;
  long lVar3;
  int iVar4;
  int *piVar5;
  char local_4c [12];
  undefined1 local_40 [48];
  float local_10;
  float local_c;
  float local_8;
  
  if (g_bDebugCommands != 0) {
    pcVar2 = param_1;
    do {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    if (pcVar2 == param_1 + 1) {
      CChat::AddInfoMessage(g_pChat,"Usage: /v (vehicle id).");
      return;
    }
    lVar3 = _atol(param_1);
    iVar4 = CGame::Unk_100A0220();
    if (iVar4 != 0) {
      CGame::RequestModel(lVar3,2);
      CGame::LoadRequestedModels();
      iVar4 = CGame::FindPlayerPed();
      if (iVar4 != 0) {
        CEntity::GetMatrix(local_40);
        local_4c[1] = '\0';
        local_4c[2] = '\0';
        local_4c[3] = '\0';
        local_4c[4] = '\0';
        local_4c[0] = '\0';
        local_4c[5] = '\0';
        local_4c[6] = '\0';
        local_4c[7] = '\0';
        local_4c[8] = '\0';
        PrintStats(local_4c,"TYPE_%d",lVar3);
        piVar5 = (int *)CGame::NewVehicle(lVar3,local_10 - 5.0,local_c - 5.0,local_8 + 1.0,0,0);
        (**(code **)(*piVar5 + 4))();
        return;
      }
      CChat::AddInfoMessage(g_pChat,"I couldn\'t find the player actor.");
      return;
    }
    CChat::AddInfoMessage(g_pChat,"game not loaded.");
  }
  return;
}

/* ---- 10068740 Cmd::vsel  size=24  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void Cmd::vsel(void)

{
  if (g_bDebugCommands != 0) {
    game::SetDebugMode(0,0,10);
  }
  return;
}

/* ---- 10068760 Cmd::set_weather  size=74  callers=0  [reversed] ----
 * strings: 'Usage: set_weather (weather number)'
 */
/* samp-re: reversed */

void Cmd::set_weather(char *param_1)

{
  char cVar1;
  char *pcVar2;
  long lVar3;
  
  pcVar2 = param_1;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  if (pcVar2 == param_1 + 1) {
    CChat::AddInfoMessage(g_pChat,"Usage: set_weather (weather number)");
    return;
  }
  lVar3 = _atol(param_1);
  CGame::Unk_100A0430(lVar3);
  return;
}

/* ---- 100687b0 Cmd::set_time  size=162  callers=0  [reversed] ----
 * strings: 'Usage: set_time (hour) (minute)'; 'Invalid Time. Use /set_time (hour 0-23) (minute 0-59)'
 */
/* samp-re: reversed */

void Cmd::set_time(char *param_1)

{
  char cVar1;
  char *pcVar2;
  int local_8;
  int local_4;
  
  pcVar2 = param_1;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  local_4 = (int)pcVar2 - (int)(param_1 + 1);
  if (local_4 == 0) {
    CChat::AddInfoMessage(g_pChat,"Usage: set_time (hour) (minute)");
    return;
  }
  local_8 = 0;
  local_4 = 0;
  _sscanf(param_1,"%d%d",&local_8,&local_4);
  if ((((-1 < local_8) && (local_8 < 0x18)) && (-1 < local_4)) && (local_4 < 0x3c)) {
    CGame::SetWorldTime(local_8,local_4);
    return;
  }
  CChat::AddInfoMessage(g_pChat,"Invalid Time. Use /set_time (hour 0-23) (minute 0-59)");
  return;
}

/* ---- 10068860 Cmd::interior  size=41  callers=0  [reversed] ----
 * strings: 'Current Interior: %u'
 */
/* samp-re: reversed */

void Cmd::interior(void)

{
  undefined4 local_4;
  
  game::ScriptCommand(&DAT_100e9d54,&local_4);
  CChat::AddInfoMessage(g_pChat,"Current Interior: %u",local_4);
  return;
}

/* ---- 10068890 Cmd::togobjlight  size=19  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void Cmd::togobjlight(void)

{
  g_101166A8 = (uint)(g_101166A8 == 0);
  return;
}

/* ---- 100688b0 Cmd::dl  size=16  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void Cmd::dl(void)

{
  g_1026E900 = g_1026E900 == '\0';
  return;
}

/* ---- 100688c0 Cmd::rcon  size=217  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void Cmd::rcon(char *param_1)

{
  char cVar1;
  char *pcVar2;
  undefined1 local_128 [4];
  int local_124;
  undefined1 local_120 [276];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e411b;
  local_c = ExceptionList;
  if ((param_1 != (char *)0x0) && (g_pNetGame != 0)) {
    ExceptionList = &local_c;
    BitStream::BitStream();
    local_4 = 0;
    local_128[0] = 0xc9;
    BitStream::WriteBits(local_128,8,1);
    pcVar2 = param_1;
    do {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    local_124 = (int)pcVar2 - (int)(param_1 + 1);
    BitStream::WriteBits(&local_124,0x20,1);
    BitStream::Write(param_1,(int)pcVar2 - (int)(param_1 + 1));
    (**(code **)(**(int **)(g_pNetGame + 0x2c) + 0x18))(local_120,1,8,0);
    local_4 = 0xffffffff;
    BitStream::~BitStream();
  }
  ExceptionList = local_c;
  return;
}

/* ---- 100689a0 RegisterCommands  size=593  callers=1  [reversed] ----
 * strings: 'fpslimit'; 'pagesize'; 'fontsize'; 'nametagstatus'; 'timestamp'; 'headmove'; 'hudscalefix'; 'testdw'
 */
/* samp-re: reversed */

void RegisterCommands(void)

{
  CInput::SetDefaultCommand(Cmd::default);
  CInput::AddCommand(&DAT_100e6678,Cmd::quit);
  CInput::AddCommand(&DAT_100e62f4,Cmd::quit);
  CInput::AddCommand(&DAT_100ea27c,Cmd::save);
  CInput::AddCommand(&DAT_100ea278,Cmd::rs);
  CInput::AddCommand(&DAT_100ea270,Cmd::rcon);
  CInput::AddCommand(&DAT_100ea26c,Cmd::mem);
  CInput::AddCommand("fpslimit",Cmd::fpslimit);
  CInput::AddCommand("pagesize",Cmd::pagesize);
  CInput::AddCommand("fontsize",Cmd::fontsize);
  CInput::AddCommand("nametagstatus",Cmd::nametagstatus);
  CInput::AddCommand("timestamp",Cmd::timestamp);
  CInput::AddCommand("headmove",Cmd::headmove);
  CInput::AddCommand("hudscalefix",Cmd::hudscalefix);
  CInput::AddCommand("testdw",Cmd::testdw);
  if (g_bDebugCommands != 0) {
    CInput::AddCommand(&DAT_100ea234,Cmd::vsel);
    CInput::AddCommand(&DAT_100e58e8,Cmd::vehicle);
    CInput::AddCommand("vehicle",Cmd::vehicle);
    CInput::AddCommand("player_skin",Cmd::player_skin);
    CInput::AddCommand("set_weather",Cmd::set_weather);
    CInput::AddCommand("set_time",Cmd::set_time);
  }
  CInput::AddCommand("interior",Cmd::interior);
  CInput::AddCommand("togobjlight",Cmd::togobjlight);
  CInput::AddCommand("cmpstat",Cmd::cmpstat);
  CInput::AddCommand(&DAT_100ea1e4,Cmd::dl);
  CInput::AddCommand(&DAT_100ea1e0,Cmd::ctd);
  CInput::AddCommand("audiomsg",Cmd::audiomsg);
  CInput::AddCommand("logurls",Cmd::logurls);
  return;
}

