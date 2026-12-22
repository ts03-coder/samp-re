/*
 * Module: core/Screenshot (own)
 * Range: 0x10074C30-0x10075750
 * Notes: "Screenshot Taken", debug output of entities
 * Functions: 3
 */

/* ---- 10074c30 tags::DrawPlayerTags  size=639  callers=1  [reversed] ----
 * strings: '%s (%d)'
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void tags::DrawPlayerTags(void)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  uint uVar7;
  float10 fVar8;
  float10 fVar9;
  undefined *puVar10;
  uint uVar11;
  
  if ((g_pNetGame != 0) && (*(char *)(*(int *)(g_pNetGame + 0x3d5) + 0x38) != '\0')) {
    CPlayerTags::BeginLabel();
    piVar1 = *(int **)(*(int *)(g_pNetGame + 0x3de) + 8);
    puVar10 = &DAT_10140a48;
    CGame::FindPlayerPed(&DAT_10140a48);
    CEntity::GetMatrix(puVar10);
    iVar2 = *piVar1;
    uVar7 = 0;
    if (-1 < iVar2) {
      do {
        if ((((((ushort)uVar7 < 0x3ec) && (piVar1[(uVar7 & 0xffff) + 0x3ed] == 1)) &&
             ((int *)piVar1[(uVar7 & 0xffff) + 1] != (int *)0x0)) &&
            ((piVar3 = *(int **)piVar1[(uVar7 & 0xffff) + 1], piVar3 != (int *)0x0 && (*piVar3 != 0)
             ))) && ((*(char *)((int)piVar3 + 0x10a) != '\0' &&
                     ((piVar3[4] != 0 &&
                      (fVar8 = (float10)CEntity::GetDistanceFromLocalPlayerPed(),
                      fVar9 = (float10)*(float *)(*(int *)(g_pNetGame + 0x3d5) + 0x27),
                      fVar8 < fVar9 != (fVar8 == fVar9))))))) {
          if ((*(char *)((int)piVar3 + 0x10a) == '\x13') &&
             ((piVar3[1] != 0 && (iVar4 = CVehicle::Unk_100B7570(), iVar4 != 0)))) {
            CEntity::GetMatrix(&DAT_10140848);
            DAT_10140a8c = DAT_10140878;
            DAT_10140a90 = DAT_1014087c;
            DAT_10140a94 = DAT_10140880;
          }
          else {
            iVar4 = CEntity::Unk_1009ECC0();
            if (iVar4 == 0) goto LAB_10074e8f;
            DAT_10140a8c = 0.0;
            DAT_10140a90 = 0.0;
            DAT_10140a94 = 0.0;
            CPlayerPed::GetBonePosition(8,&DAT_10140a8c);
          }
          _DAT_10140ab4 = DAT_10140a8c;
          _DAT_10140ab8 = DAT_10140a90;
          _DAT_10140abc = DAT_10140a94;
          iVar4 = game::GetLocalCameraAim();
          iVar6 = 0;
          if (*(char *)(*(int *)(g_pNetGame + 0x3d5) + 0x2f) != '\0') {
            iVar6 = game::ScriptCommand(&DAT_100ea724,(double)_DAT_10140ab4,(double)_DAT_10140ab8,
                                        (double)_DAT_10140abc,(double)*(float *)(iVar4 + 0xc),
                                        (double)*(float *)(iVar4 + 0x10),
                                        (double)*(float *)(iVar4 + 0x14),1,0,0,1,0);
          }
          if ((*(char *)(*(int *)(g_pNetGame + 0x3d5) + 0x2f) == '\0') || (iVar6 != 0)) {
            uVar11 = uVar7;
            uVar5 = CPlayerPool::GetPlayerName(uVar7);
            PrintStats(&DAT_101409c8,"%s (%d)",uVar5,uVar11);
            if (piVar3[0x43] == 0) {
              uVar5 = CRemotePlayer::GetUnk1D1();
              fVar9 = (float10)CEntity::GetDistanceFromLocalPlayerPed
                                         (*(undefined1 *)(g_pNetGame + 0x234),uVar5);
              CRemotePlayer::GetColorAsARGB((float)fVar9);
              CPlayerTags::DrawLabel();
            }
          }
        }
LAB_10074e8f:
        uVar7 = uVar7 + 1;
      } while ((int)uVar7 <= iVar2);
    }
    CPlayerTags::EndLabel();
  }
  return;
}

/* ---- 10074eb0 tags::TakeScreenshot  size=355  callers=1  [reversed] ----
 * strings: 'Screenshot Taken - sa-mp-%03i.png'; 'Unable to save screenshot.'
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void tags::TakeScreenshot(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined1 *unaff_EBP;
  int iStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  undefined1 local_44 [12];
  uint uStack_38;
  void *pvStack_34;
  undefined1 local_28 [4];
  undefined1 local_24;
  undefined4 local_14;
  undefined4 local_10;
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_100e4318;
  pvStack_c = ExceptionList;
  DAT_1012dd3c = 0;
  local_10 = 0xf;
  local_14 = 0;
  local_24 = 0;
  puStack_58 = local_28;
  local_4 = 0;
  puStack_5c = (undefined1 *)0x10074ef2;
  ExceptionList = &pvStack_c;
  uVar1 = wnd::GetScreenshotPath();
  iVar3 = *g_pD3DDevice;
  puStack_58 = (undefined1 *)0x0;
  puStack_5c = local_44;
  iStack_60 = 3;
  GetSystemMetrics(1);
  iVar2 = GetSystemMetrics(0);
  (**(code **)(iVar3 + 0x90))(g_pD3DDevice,iVar2);
  iVar3 = (**(code **)(*g_pD3DDevice + 0x84))(g_pD3DDevice,0,iStack_60);
  if (iVar3 < 0) {
    CChat::AddInfoMessage(g_pChat,"Unable to save screenshot.");
  }
  else {
    iVar3 = 0;
    ClientToScreen(_DAT_00c97c1c,(LPPOINT)&stack0xffffff98);
    GetClientRect(_DAT_00c97c1c,(LPRECT)&iStack_60);
    iStack_60 = iStack_60 + iVar3;
    puStack_58 = (undefined1 *)((int)puStack_58 + iVar3);
    puVar4 = unaff_EBP;
    if (uStack_38 < 0x10) {
      puVar4 = &stack0xffffffb4;
    }
    SaveSurfaceToFile(puVar4,3,iVar2,0,&iStack_60);
    CChat::AddDebugMessage(g_pChat,"Screenshot Taken - sa-mp-%03i.png",uVar1);
  }
  if (0xf < uStack_38) {
    crt::Delete(unaff_EBP);
  }
  ExceptionList = pvStack_34;
  return;
}

/* ---- 10075020 tags::Present  size=1412  callers=0  [reversed] ----
 * strings: '[id: %d, type: %d subtype: %d Health: %.1f preloaded: %u]\nDistance: %.2fm\nPas
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

undefined4 tags::Present(void)

{
  undefined1 uVar1;
  SHORT SVar2;
  ushort uVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  short *psVar7;
  int *piVar8;
  float *pfVar9;
  float10 fVar10;
  undefined4 local_290;
  undefined4 local_28c;
  float local_248;
  float local_244;
  float local_240;
  undefined1 local_238 [280];
  char local_120 [248];
  void *pvStack_28;
  void *pvStack_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_100e433b;
  pvStack_14 = ExceptionList;
  ExceptionList = &pvStack_14;
  if (DAT_1012dd3c != 0) {
    ExceptionList = &pvStack_14;
    TakeScreenshot();
  }
  UpdateMenuMouse();
  iVar4 = CGame::Unk_100A0210();
  if (iVar4 != 0) {
    iVar4 = CGame::Unk_100A0210();
    if ((((iVar4 != 0) && (g_pNetGame != 0)) && (_DAT_00ba6774 != 0)) &&
       ((uVar3 = GetAsyncKeyState(2), (uVar3 & 1) != 0 && (DAT_00ba8298 == '\0')))) {
      psVar7 = (short *)&DAT_00ba873d;
      iVar4 = 0xaf;
      do {
        if (*psVar7 == 0x1203) {
          local_28c = *(undefined4 *)((int)psVar7 + -0x1d);
          local_290 = *(undefined4 *)((int)psVar7 + -0x19);
        }
        psVar7 = psVar7 + 0x14;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
      BitStream::BitStream();
      local_c = 0;
      BitStream::WriteBits();
      BitStream::WriteBits();
      (*DAT_10102bdc)(local_28c,local_290);
      BitStream::WriteBits();
      (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e9b44,local_238,1,8,0,0);
      local_c = 0xffffffff;
      BitStream::~BitStream();
    }
    goto LAB_10075556;
  }
  if (g_pNetGame != 0) {
    iVar4 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
    DrawHealthBars();
    DrawPlayerTags();
    if (g_pAudioStream != 0) {
      CAudioStream::DrawInfo();
    }
    if (g_1026E900 != '\0') {
      if (g_1026E8A4 != 0) {
        CLabelRenderer::Begin();
      }
      pfVar9 = (float *)(iVar4 + 0x11ad8);
      piVar8 = (int *)(iVar4 + 0x3074);
      iVar4 = 0;
      uVar3 = 0;
      do {
        if (((*piVar8 == 1) && (piVar8[-2000] != 0)) &&
           (fVar10 = (float10)CEntity::GetDistanceFromCamera(),
           fVar10 < (float10)20.0 != (fVar10 == (float10)20.0))) {
          CEntity::GetMatrix();
          uVar1 = CVehicle::GetField488
                            ((double)local_248,(double)local_244,(double)local_240,
                             (double)pfVar9[-1],(double)*pfVar9,(double)pfVar9[1]);
          fVar10 = (float10)CEntity::GetDistanceFromCamera(uVar1);
          iVar5 = CEntity::GetModelIndex((double)fVar10);
          fVar10 = (float10)CVehicle::GetHealth(*(undefined1 *)(iVar5 + -0x122 + g_pGame));
          uVar6 = CVehicle::GetVehicleSubtype((double)fVar10);
          uVar6 = CEntity::GetModelIndex(uVar6);
          PrintStats(local_120,
                     "[id: %d, type: %d subtype: %d Health: %.1f preloaded: %u]\nDistance: %.2fm\nPassengerSeats: %u\ncPos: %.3f,%.3f,%.3f\nsPos: %.3f,%.3f,%.3f"
                     ,iVar4,uVar6);
          CLabelRenderer::Draw();
        }
        uVar3 = uVar3 + 1;
        piVar8 = piVar8 + 1;
        iVar4 = iVar4 + 1;
        pfVar9 = pfVar9 + 3;
      } while (uVar3 < 2000);
      if (g_1026E8A4 != 0) {
        CLabelRenderer::End();
      }
    }
    if (g_pNetGame != 0) {
      if (*g_pScoreboard != 0) {
        CGame::Unk_100A1680();
        CScoreboard::Draw();
        goto LAB_10075556;
      }
      SVar2 = GetAsyncKeyState(0x74);
      if ((SVar2 != 0) && (*(int *)(g_pNetGame + 0x3cd) == 5)) {
        CGame::Unk_100A1680();
        if (g_pNetStats != 0) {
          CNetStats::Draw();
        }
        goto LAB_10075556;
      }
      if (g_pNetGame != 0) {
        SVar2 = GetAsyncKeyState(0x79);
        if (SVar2 != 0) {
          CGame::Unk_100A1680();
          if (g_pSrvNetStats != 0) {
            FUN_10070b70();
          }
          goto LAB_10075556;
        }
        if (((g_pNetGame != 0) && (SVar2 = GetAsyncKeyState(0x70), SVar2 != 0)) &&
           (DAT_1026e8bc != 0)) {
          CKeyHelp::Show();
        }
      }
    }
  }
  CGame::Unk_100A1680();
  if ((g_pGame != 0) && (iVar4 = CGame::FindPlayerPed(), iVar4 != 0)) {
    CGame::FindPlayerPed();
    iVar4 = CPlayerPed::GetDrunkLevel();
    if (5000 < iVar4) {
      CGame::Unk_100A1680();
    }
  }
  if (g_pChatBubble != 0) {
    CChatBubble::Draw();
  }
  if ((g_pNetGame != 0) && (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0x1c) != 0)) {
    CLabelPool::Draw();
  }
  if (g_pChat != 0) {
    CChat::Draw();
  }
  if (g_pInput != 0) {
    CInput::Unk_10068F80();
  }
  if (g_pDeathWindow != 0) {
    CDeathWindow::Draw();
  }
  if (g_pNetGame != 0) {
    if (g_pDialog != 0) {
      CDialog::Draw();
    }
    if (g_pNetGame != 0) {
      if (DAT_1026e89c != 0) {
        CObjectEditPanel::Draw();
      }
      if ((g_pNetGame != 0) && (g_pDownloadWindow != 0)) {
        CDownloadWindow::Draw();
      }
    }
  }
  if (DAT_1026e96c != 0) {
    CDXUTDialog::OnRender();
  }
  if (g_pClassSelectionDialog != 0) {
    CDXUTDialog::OnRender();
  }
  if (g_pObjEditA != 0) {
    CObjectEdit::Render();
  }
  if (g_pObjectSelection != 0) {
    CObjectSelection::Render();
  }
  if (g_pTextDrawSelection != 0) {
    CTextDrawSelection::Render();
  }
LAB_10075556:
  if (g_bDebugCommands != 0) {
    game::ProcessDebugMode();
  }
  game::CheckPoolIntegrity();
  uVar6 = (**(code **)(*g_pD3DDevice + 0x44))();
  game::CheckPoolIntegrity();
  ExceptionList = pvStack_28;
  return uVar6;
}

