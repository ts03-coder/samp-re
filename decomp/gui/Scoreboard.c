/*
 * Module: gui/Scoreboard (own)
 * Range: 0x1006E2C0-0x1006ED30
 * Notes: "Players: %d"
 * Functions: 6
 */

/* ---- 1006e2c0 CScoreboard::CScoreboard  size=125  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CScoreboard::CScoreboard(undefined4 param_1)

{
  undefined4 *in_ECX;
  
  in_ECX[0xc] = param_1;
  in_ECX[0xd] = 0;
  in_ECX[0xe] = 0;
  in_ECX[0xf] = 0;
  in_ECX[0x10] = 0;
  in_ECX[1] = 0;
  if ((g_pGame == 0) || (_DAT_00c17044 < 0x321)) {
    in_ECX[5] = 0x44200000;
    in_ECX[6] = 0x43f00000;
  }
  else {
    in_ECX[5] = 0x44480000;
    in_ECX[6] = 0x44160000;
  }
  in_ECX[7] = 0x42700000;
  in_ECX[8] = 0;
  in_ECX[9] = 0x3dae147b;
  in_ECX[10] = 0x3e880000;
  in_ECX[0xb] = 0x3ee00000;
  Recalc();
  *in_ECX = 0;
  return;
}

/* ---- 1006e340 CScoreboard::Create  size=342  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CScoreboard::Create(int param_1)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  void *pvVar4;
  int iVar5;
  int iVar6;
  int in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e423b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  *(int *)(in_ECX + 0x34) = param_1;
  if (param_1 != 0) {
    uVar2 = FUN_100c7c84();
    uVar3 = FUN_100c7c84();
    *(undefined4 *)(param_1 + 0x11e) = uVar3;
    *(undefined4 *)(param_1 + 0x122) = uVar2;
    pvVar4 = crt::New(0x158);
    local_4 = 0;
    if (pvVar4 == (void *)0x0) {
      uVar2 = 0;
    }
    else {
      uVar2 = CDXUTListBox::CDXUTListBox(*(undefined4 *)(in_ECX + 0x34));
    }
    local_4 = 0xffffffff;
    *(undefined4 *)(in_ECX + 0x38) = uVar2;
    CDXUTDialog::AddControl(uVar2);
    iVar5 = FUN_100c7c84();
    piVar1 = *(int **)(in_ECX + 0x38);
    piVar1[2] = 0;
    piVar1[3] = iVar5;
    (**(code **)(*piVar1 + 0x4c))();
    iVar5 = FUN_100c7c84();
    piVar1 = *(int **)(in_ECX + 0x38);
    iVar6 = FUN_100c7c84();
    piVar1[4] = iVar6;
    piVar1[5] = iVar5;
    (**(code **)(*piVar1 + 0x4c))();
    (**(code **)(**(int **)(in_ECX + 0x38) + 4))();
    DXUTBlendColor::Init(0xc8ffffff,0xc8808080,0);
    *(undefined4 *)(*(int *)(in_ECX + 0x38) + 0x4d) = 3;
    uVar2 = FUN_100c7c84();
    *(undefined4 *)(*(int *)(in_ECX + 0x38) + 0x51) = uVar2;
    uVar2 = FUN_100c7c84();
    *(undefined4 *)(*(int *)(in_ECX + 0x38) + 0x59) = uVar2;
    uVar2 = FUN_100c7c84();
    *(undefined4 *)(*(int *)(in_ECX + 0x38) + 0x55) = uVar2;
    (**(code **)(**(int **)(in_ECX + 0x38) + 0x38))(0);
    (**(code **)(**(int **)(in_ECX + 0x38) + 0x40))(0);
    Recalc();
  }
  ExceptionList = local_c;
  return;
}

/* ---- 1006e4a0 CScoreboard::ClickPlayer  size=287  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CScoreboard::ClickPlayer(void)

{
  undefined4 uVar1;
  char *_Str;
  long lVar2;
  int *in_ECX;
  undefined1 local_128 [4];
  long local_124;
  undefined1 local_120 [276];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e425b;
  local_c = ExceptionList;
  if ((*in_ECX != 0) && (in_ECX[0xd] != 0)) {
    ExceptionList = &local_c;
    uVar1 = CDXUTListBox::GetSelectedIndex(0xffffffff);
    _Str = (char *)CDXUTListBox::GetItem(uVar1);
    if (_Str != (char *)0x0) {
      lVar2 = _atol(_Str);
      BitStream::BitStream();
      local_4 = 0;
      local_124 = lVar2;
      BitStream::WriteBits(&local_124,0x10,1);
      local_128[0] = 0;
      BitStream::WriteBits(local_128,8,1);
      (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100ea650,local_120,1,9,0,0);
      local_4 = 0xffffffff;
      BitStream::~BitStream();
    }
    if ((*in_ECX != 0) && (in_ECX[0xd] != 0)) {
      *(undefined1 *)(in_ECX[0xd] + 0x13) = 0;
      (**(code **)(*(int *)in_ECX[0xe] + 0x38))(0);
      (**(code **)(*(int *)in_ECX[0xe] + 0x40))(0);
      CGame::Unk_1009FFE0(0,0);
      *in_ECX = 0;
    }
  }
  ExceptionList = local_c;
  return;
}

/* ---- 1006e5c0 CScoreboard::UpdateList  size=918  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void CScoreboard::UpdateList(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  size_t _Count;
  undefined4 *_Memory;
  undefined4 uVar8;
  int iVar9;
  char *pcVar10;
  byte *pbVar11;
  int *in_ECX;
  char *pcVar12;
  char *pcVar13;
  int iVar14;
  undefined4 *puVar15;
  byte *pbVar16;
  undefined4 *puVar17;
  undefined4 *puVar18;
  uint uVar19;
  undefined4 *puVar20;
  bool bVar21;
  int local_154;
  int local_150;
  undefined4 local_134 [12];
  char local_104 [260];
  
  if ((((g_pNetGame != 0) && (*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) != 0)) && (*in_ECX != 0))
     && (in_ECX[0xd] != 0)) {
    iVar6 = CDXUTListBox::GetSelectedIndex(0xffffffff);
    iVar4 = in_ECX[0xe];
    uVar5 = *(undefined4 *)(iVar4 + 0xeb);
    CDXUTListBox::RemoveAllItems();
    iVar14 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
    iVar7 = CPlayerPool::GetCount(0);
    uVar3 = *(ushort *)(iVar14 + 0x2f1c);
    _Count = iVar7 + 1;
    _Memory = SampCalloc(_Count,0x2d);
    if (*(uint *)(iVar14 + 0x2f36) < 0x10) {
      pcVar13 = (char *)(iVar14 + 0x2f22);
    }
    else {
      pcVar13 = *(char **)(iVar14 + 0x2f22);
    }
    pcVar12 = (char *)(_Memory + 1);
    do {
      cVar1 = *pcVar13;
      pcVar13 = pcVar13 + 1;
      *pcVar12 = cVar1;
      pcVar12 = pcVar12 + 1;
    } while (cVar1 != '\0');
    uVar8 = CLocalPlayer::GetColorAsARGB();
    *_Memory = uVar8;
    *(undefined4 *)((int)_Memory + 0x25) = *(undefined4 *)(iVar14 + 0x2f18);
    *(undefined4 *)((int)_Memory + 0x29) = *(undefined4 *)(iVar14 + 0x2f14);
    *(uint *)((int)_Memory + 0x21) = (uint)*(ushort *)(iVar14 + 0x2f1c);
    uVar19 = 0;
    pcVar13 = (char *)((int)_Memory + 0x31);
    do {
      if ((((ushort)uVar19 < 0x3ec) && (*(int *)(iVar14 + 0xfb4 + (uVar19 & 0xffff) * 4) == 1)) &&
         ((uVar19 != uVar3 && (iVar9 = CPlayerPool::IsNPC(uVar19), iVar9 == 0)))) {
        uVar8 = CPlayerPool::GetPing(uVar19);
        *(undefined4 *)(pcVar13 + 0x25) = uVar8;
        pcVar10 = (char *)CPlayerPool::GetPlayerName(uVar19);
        pcVar12 = pcVar13;
        do {
          cVar1 = *pcVar10;
          pcVar10 = pcVar10 + 1;
          *pcVar12 = cVar1;
          pcVar12 = pcVar12 + 1;
        } while (cVar1 != '\0');
        uVar8 = CPlayerPool::GetScore(uVar19);
        *(undefined4 *)(pcVar13 + 0x21) = uVar8;
        CPlayerPool::GetAt(uVar19);
        uVar8 = CRemotePlayer::GetColorAsARGB();
        *(undefined4 *)(pcVar13 + -4) = uVar8;
        *(uint *)(pcVar13 + 0x1d) = uVar19;
        pcVar13 = pcVar13 + 0x2d;
      }
      uVar19 = uVar19 + 1;
    } while ((int)uVar19 < 0x3ec);
    if (in_ECX[0x10] == 1) {
      local_154 = iVar7;
      if (0 < iVar7) {
        do {
          iVar14 = iVar7;
          puVar18 = _Memory;
          if (0 < iVar7) {
            do {
              puVar15 = (undefined4 *)((int)puVar18 + 0x2d);
              pbVar11 = (byte *)((int)puVar18 + 0x31);
              pbVar16 = (byte *)(puVar18 + 1);
              do {
                bVar2 = *pbVar11;
                bVar21 = bVar2 < *pbVar16;
                if (bVar2 != *pbVar16) {
LAB_1006e78a:
                  iVar9 = (1 - (uint)bVar21) - (uint)(bVar21 != 0);
                  goto LAB_1006e78f;
                }
                if (bVar2 == 0) break;
                bVar2 = pbVar11[1];
                bVar21 = bVar2 < pbVar16[1];
                if (bVar2 != pbVar16[1]) goto LAB_1006e78a;
                pbVar11 = pbVar11 + 2;
                pbVar16 = pbVar16 + 2;
              } while (bVar2 != 0);
              iVar9 = 0;
LAB_1006e78f:
              if (iVar9 < 0) {
                puVar17 = puVar18;
                puVar20 = local_134;
                for (iVar9 = 0xb; iVar9 != 0; iVar9 = iVar9 + -1) {
                  *puVar20 = *puVar17;
                  puVar17 = puVar17 + 1;
                  puVar20 = puVar20 + 1;
                }
                *(undefined1 *)puVar20 = *(undefined1 *)puVar17;
                puVar17 = puVar15;
                for (iVar9 = 0xb; iVar9 != 0; iVar9 = iVar9 + -1) {
                  *puVar18 = *puVar17;
                  puVar17 = puVar17 + 1;
                  puVar18 = puVar18 + 1;
                }
                *(undefined1 *)puVar18 = *(undefined1 *)puVar17;
                puVar18 = local_134;
                puVar17 = puVar15;
                for (iVar9 = 0xb; iVar9 != 0; iVar9 = iVar9 + -1) {
                  *puVar17 = *puVar18;
                  puVar18 = puVar18 + 1;
                  puVar17 = puVar17 + 1;
                }
                *(undefined1 *)puVar17 = *(undefined1 *)puVar18;
              }
              iVar14 = iVar14 + -1;
              puVar18 = puVar15;
            } while (iVar14 != 0);
          }
          iVar7 = iVar7 + -1;
          local_154 = local_154 + -1;
        } while (local_154 != 0);
      }
    }
    else if ((in_ECX[0x10] == 2) && (local_150 = iVar7, 0 < iVar7)) {
      do {
        iVar14 = iVar7;
        puVar18 = _Memory;
        if (0 < iVar7) {
          do {
            puVar15 = (undefined4 *)((int)puVar18 + 0x2d);
            if (*(int *)((int)puVar18 + 0x25) < *(int *)((int)puVar18 + 0x52)) {
              puVar17 = puVar18;
              puVar20 = local_134;
              for (iVar9 = 0xb; iVar9 != 0; iVar9 = iVar9 + -1) {
                *puVar20 = *puVar17;
                puVar17 = puVar17 + 1;
                puVar20 = puVar20 + 1;
              }
              *(undefined1 *)puVar20 = *(undefined1 *)puVar17;
              puVar17 = puVar15;
              for (iVar9 = 0xb; iVar9 != 0; iVar9 = iVar9 + -1) {
                *puVar18 = *puVar17;
                puVar17 = puVar17 + 1;
                puVar18 = puVar18 + 1;
              }
              *(undefined1 *)puVar18 = *(undefined1 *)puVar17;
              puVar18 = local_134;
              puVar17 = puVar15;
              for (iVar9 = 0xb; iVar9 != 0; iVar9 = iVar9 + -1) {
                *puVar17 = *puVar18;
                puVar18 = puVar18 + 1;
                puVar17 = puVar17 + 1;
              }
              *(undefined1 *)puVar17 = *(undefined1 *)puVar18;
            }
            iVar14 = iVar14 + -1;
            puVar18 = puVar15;
          } while (iVar14 != 0);
        }
        iVar7 = iVar7 + -1;
        local_150 = local_150 + -1;
      } while (local_150 != 0);
    }
    iVar14 = 0;
    if (0 < (int)_Count) {
      pcVar13 = (char *)(_Memory + 1);
      do {
        PrintStats(local_104,"%u",*(undefined4 *)(pcVar13 + 0x1d));
        CDXUTListBox::AddItem
                  (local_104,*(undefined4 *)(pcVar13 + 0x1d),*(undefined4 *)(pcVar13 + -4));
        iVar7 = CDXUTListBox::GetItem(iVar14);
        if ((iVar7 != 0) && (*pcVar13 != '\0')) {
          CDXUTListBox::SetItemColumn(iVar14,0,pcVar13);
          PrintStats(local_104,"%d",*(undefined4 *)(pcVar13 + 0x21));
          CDXUTListBox::SetItemColumn(iVar14,1,local_104);
          PrintStats(local_104,"%u",*(undefined4 *)(pcVar13 + 0x25));
          CDXUTListBox::SetItemColumn(iVar14,2,local_104);
        }
        iVar14 = iVar14 + 1;
        pcVar13 = pcVar13 + 0x2d;
      } while (iVar14 < (int)_Count);
    }
    if (iVar6 < 0) {
      iVar6 = -1;
    }
    CDXUTListBox::SelectItem(iVar6);
    crt::free(_Memory);
    *(undefined4 *)(iVar4 + 0xeb) = uVar5;
    CDXUTScrollBar::Cap();
    CDXUTScrollBar::UpdateThumbRect();
  }
  return;
}

/* ---- 1006e960 CScoreboard::Draw  size=790  callers=1  [reversed] ----
 * strings: 'Players: %d'; 'score'
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CScoreboard::Draw(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  int *in_ECX;
  undefined1 local_58 [16];
  undefined4 local_48;
  undefined4 local_44;
  char local_40 [64];
  
  if (*in_ECX != 0) {
    if (g_pNetGame != (CNetGame *)0x0) {
      iVar1 = CPlayerPool::GetCount(0);
      if (iVar1 + 1 != in_ECX[1]) {
        in_ECX[1] = iVar1 + 1;
        UpdateList();
      }
      CNetGame::RequestScoresAndPings(g_pNetGame);
    }
    iVar9 = _DAT_00c17048;
    iVar8 = _DAT_00c17044;
    iVar1 = in_ECX[0xd];
    if (iVar1 != 0) {
      if ((0 < _DAT_00c17044) && (0 < _DAT_00c17048)) {
        iVar2 = FUN_100c7c84();
        iVar3 = FUN_100c7c84();
        *(int *)(iVar1 + 0x116) = iVar8 / 2 - iVar3 / 2;
        *(int *)(iVar1 + 0x11a) = iVar9 / 2 - iVar2 / 2;
      }
      CDXUTDialog::OnRender(0x41200000);
    }
    iVar1 = 0;
    if ((g_pNetGame != (CNetGame *)0x0) && (g_pNetGame->pPools->pPlayer != (CPlayerPoolLayout *)0x0)
       ) {
      iVar1 = CPlayerPool::GetCount(0);
      iVar1 = iVar1 + 1;
    }
    PrintStats(local_40,"Players: %d",iVar1);
    uVar4 = FUN_100c7c84();
    uVar5 = FUN_100c7c84();
    local_48 = FUN_100c7c84();
    uVar6 = FUN_100c7c84();
    CFonts::RenderSmallText(0,g_pNetGame->szHostname,uVar4,uVar5,local_48,uVar6,0x120,0xffbebebe,1);
    CFonts::MeasureSmallText(local_58,"Players: 10000",0);
    uVar4 = FUN_100c7c84();
    uVar7 = FUN_100c7c84();
    CFonts::RenderSmallText(0,local_40,uVar4,uVar5,uVar7,uVar6,0x120,0xffbebebe,1);
    iVar1 = FUN_100c7c84();
    iVar8 = FUN_100c7c84();
    FUN_100c7c84();
    uVar4 = FUN_100c7c84();
    local_44 = FUN_100c7c84();
    CFonts::RenderSmallText(0,&DAT_100ea670,iVar1,uVar4,iVar8,local_44,0x120,0xff95b0d0,1);
    iVar9 = FUN_100c7c84();
    CFonts::RenderSmallText
              (0,&DAT_100ea668,iVar1 + iVar9,uVar4,iVar8 + iVar9,local_44,0x120,0xff95b0d0,1);
    iVar2 = FUN_100c7c84();
    iVar3 = iVar1 + iVar9 + iVar2;
    iVar2 = iVar8 + iVar9 + iVar2;
    CFonts::RenderSmallText(0,"score",iVar3,uVar4,iVar2,local_44,0x120,0xff95b0d0,1);
    iVar1 = FUN_100c7c84();
    CFonts::RenderSmallText
              (0,&DAT_100ea658,iVar3 + iVar1,uVar4,iVar2 + iVar1,local_44,0x120,0xff95b0d0,1);
  }
  return;
}

/* ---- 1006ec80 CScoreboard::Enable  size=77  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CScoreboard::Enable(void)

{
  int *in_ECX;
  
  if ((*in_ECX == 0) && (in_ECX[0xd] != 0)) {
    *(undefined1 *)(in_ECX[0xd] + 0x13) = 1;
    (**(code **)(*(int *)in_ECX[0xe] + 0x38))(1);
    (**(code **)(*(int *)in_ECX[0xe] + 0x4c))();
    (**(code **)(*(int *)in_ECX[0xe] + 0x40))(1);
    UpdateList();
    CGame::Unk_1009FFE0(3,0);
    *in_ECX = 1;
  }
  return;
}

