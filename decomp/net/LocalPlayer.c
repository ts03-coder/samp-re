/*
 * Module: net/LocalPlayer (own)
 * Range: 0x10003000-0x10007AE0
 * Notes: Send*Sync 0x10004B60..0x100071A1, CAMERA_TARGET_TYPE_*
 * Functions: 53
 */

/* ---- 100030c0 CLocalPlayer::ApplySpecialAction  size=490  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CLocalPlayer::ApplySpecialAction(undefined1 param_1)

{
  int iVar1;
  
  switch(param_1) {
  case 0:
    iVar1 = CPlayerPed::IsDancing();
    if (iVar1 != 0) {
      CPlayerPed::StopDancing();
    }
    iVar1 = CPlayerPed::IsUsingCellphone();
    if (iVar1 != 0) {
      CPlayerPed::Unk_100AD7E0(0);
    }
    iVar1 = CPlayerPed::IsPissing();
    if (iVar1 != 0) {
      CPlayerPed::StopPissing();
    }
    iVar1 = CPlayerPed::GetStuffType();
    if (iVar1 != 0) {
      CPlayerPed::Unk_100AD370();
    }
    iVar1 = CPlayerPed::IsUsingJetpack();
    if (iVar1 != 0) {
      CPlayerPed::StopJetpack();
    }
    iVar1 = CPlayerPed::IsCuffed();
    if (iVar1 != 0) {
      CPlayerPed::Unk_100AC670(0);
    }
    iVar1 = CPlayerPed::IsCarrying();
    if (iVar1 != 0) {
      CPlayerPed::SetCarrying(0);
      return;
    }
    break;
  case 2:
    iVar1 = CPlayerPed::IsUsingJetpack();
    if (iVar1 == 0) {
      CPlayerPed::StartJetpack();
      return;
    }
    break;
  case 5:
    CPlayerPed::StartDancing(0);
    return;
  case 6:
    CPlayerPed::StartDancing(1);
    return;
  case 7:
    CPlayerPed::StartDancing(2);
    return;
  case 8:
    CPlayerPed::StartDancing(3);
    return;
  case 10:
    CPlayerPed::HandsUp();
    return;
  case 0xb:
    iVar1 = CPlayerPed::Unk_100AB5E0();
    if (iVar1 == 0) {
      CPlayerPed::Unk_100AD7E0(1);
      return;
    }
    break;
  case 0xd:
    iVar1 = CPlayerPed::IsUsingCellphone();
    if (iVar1 != 0) {
      CPlayerPed::Unk_100AD7E0(0);
      return;
    }
    break;
  case 0x14:
    iVar1 = CPlayerPed::Unk_100AB5E0();
    if (iVar1 == 0) {
      CPlayerPed::GiveStuff(1);
      return;
    }
    break;
  case 0x15:
    iVar1 = CPlayerPed::Unk_100AB5E0();
    if (iVar1 == 0) {
      CPlayerPed::GiveStuff(4);
      return;
    }
    break;
  case 0x16:
    iVar1 = CPlayerPed::Unk_100AB5E0();
    if (iVar1 == 0) {
      CPlayerPed::GiveStuff(2);
      return;
    }
    break;
  case 0x17:
    iVar1 = CPlayerPed::Unk_100AB5E0();
    if (iVar1 == 0) {
      CPlayerPed::GiveStuff(3);
      return;
    }
    break;
  case 0x18:
    iVar1 = CPlayerPed::IsCuffed();
    if (iVar1 == 0) {
      CPlayerPed::Unk_100AC670(1);
      return;
    }
    break;
  case 0x19:
    iVar1 = CPlayerPed::IsCarrying();
    if (iVar1 == 0) {
      CPlayerPed::SetCarrying(1);
    }
    break;
  case 0x44:
    iVar1 = CPlayerPed::Unk_100AB5E0();
    if (iVar1 == 0) {
      CPlayerPed::StartPissing();
      return;
    }
  }
  return;
}

/* ---- 10003340 CLocalPlayer::GetSpecialAction  size=261  callers=1  [reversed] ----
 */
/* samp-re: reversed */

uint8_t __thiscall CLocalPlayer::GetSpecialAction(CLocalPlayer *this)

{
  int iVar1;
  
  iVar1 = CPlayerPed::IsUsingJetpack();
  if (iVar1 != 0) {
    return '\x02';
  }
  iVar1 = CPlayerPed::IsDancing();
  if (iVar1 != 0) {
    switch(*(undefined4 *)((int)this->pPed + 0x2d6)) {
    case 0:
      return '\x05';
    case 1:
      return '\x06';
    case 2:
      return '\a';
    case 3:
      return '\b';
    }
  }
  iVar1 = CPlayerPed::HasHandsUp();
  if (iVar1 != 0) {
    return '\n';
  }
  iVar1 = CPlayerPed::IsUsingCellphone();
  if (iVar1 != 0) {
    return '\v';
  }
  iVar1 = CPlayerPed::IsPissing();
  if (iVar1 != 0) {
    return 'D';
  }
  iVar1 = CPlayerPed::IsDucking();
  if (iVar1 != 0) {
    return '\x01';
  }
  iVar1 = CPlayerPed::IsEnteringVehicle();
  if (iVar1 != 0) {
    return '\x03';
  }
  iVar1 = CPlayerPed::IsExitingVehicle();
  if (iVar1 != 0) {
    return '\x04';
  }
  iVar1 = CPlayerPed::GetStuffType();
  if (iVar1 != 0) {
    iVar1 = CPlayerPed::GetStuffType();
    if (iVar1 == 1) {
      return '\x14';
    }
    iVar1 = CPlayerPed::GetStuffType();
    if (iVar1 == 2) {
      return '\x16';
    }
    iVar1 = CPlayerPed::GetStuffType();
    if (iVar1 == 3) {
      return '\x17';
    }
    iVar1 = CPlayerPed::GetStuffType();
    if (iVar1 == 4) {
      return '\x15';
    }
  }
  iVar1 = CPlayerPed::IsCuffed();
  if (iVar1 == 0) {
    iVar1 = CPlayerPed::IsCarrying();
    return -(iVar1 != 0) & 0x19;
  }
  return '\x18';
}

/* ---- 10003460 CLocalPlayer::UpdateSurfing  size=370  callers=2  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void CLocalPlayer::UpdateSurfing(void)

{
  int iVar1;
  int in_ECX;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 auStack_54 [10];
  undefined4 uStack_2c;
  int iStack_28;
  undefined *puStack_24;
  undefined *local_20;
  short *local_1c;
  short *local_18;
  short local_8 [2];
  short local_4 [2];
  
  if (*(int *)(in_ECX + 0x2da) != 0) {
    local_18 = (short *)&g_10118918;
    local_1c = (short *)0x10003480;
    CEntity::GetMatrix();
    local_18 = (short *)&g_10118878;
    local_1c = (short *)0x1000348c;
    CEntity::GetMatrix();
    local_18 = (short *)&g_101188B8;
    local_1c = (short *)0x1000349c;
    CEntity::GetMoveSpeedVector();
    local_18 = (short *)&g_10118964;
    local_1c = (short *)0x100034ac;
    CEntity::GetTurnSpeedVector();
    local_18 = local_4;
    local_1c = local_8;
    local_20 = (undefined *)0x100034bd;
    CPlayerPed::GetKeys();
    local_18 = (short *)0x100034c2;
    game::GetPadState();
    if (((*(int *)(in_ECX + 0x2de) != 0) && (local_8[0] == 0)) && (local_4[0] == 0)) {
      local_18 = (short *)0x100034ef;
      iVar1 = CPlayerPed::Unk_100AC380();
      if (iVar1 == 0) {
        local_18 = (short *)(in_ECX + 0x2e6);
        local_1c = (short *)&g_10118918;
        local_20 = &DAT_101188a8;
        puStack_24 = (undefined *)0x1000350d;
        game::ProjectPoint();
        puVar2 = &g_10118878;
        puVar3 = auStack_54;
        for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
          *puVar3 = *puVar2;
          puVar2 = puVar2 + 1;
          puVar3 = puVar3 + 1;
        }
        CEntity::Unk_1009F5F0();
        local_18 = (short *)&g_10118908;
        local_1c = (short *)0x10003531;
        CEntity::GetMoveSpeedVector();
        local_20 = (undefined *)g_101188B8;
        _g_10118908 = g_101188B8;
        local_1c = (short *)DAT_101188bc;
        _DAT_1011890c = DAT_101188bc;
        local_18 = (short *)DAT_10118910;
        puStack_24 = (undefined *)0x10003560;
        CEntity::SetMoveSpeedVector();
        local_18 = (short *)&g_10118868;
        local_1c = (short *)0x1000356c;
        CEntity::GetTurnSpeedVector();
        DAT_10118870 = DAT_1011896c;
        local_20 = (undefined *)g_10118868;
        local_1c = (short *)DAT_1011886c;
        local_18 = (short *)DAT_1011896c;
        puStack_24 = (undefined *)0x1000359c;
        CEntity::SetTurnSpeedVector();
        return;
      }
    }
    local_18 = (short *)&g_10118918;
    local_1c = (short *)&g_101188C8;
    local_20 = (undefined *)0x100035b2;
    game::InvertMatrix();
    local_20 = &DAT_101188a8;
    puStack_24 = &g_101188C8;
    iStack_28 = in_ECX + 0x2e6;
    uStack_2c = 0x100035c8;
    game::ProjectPoint();
  }
  return;
}

/* ---- 100035e0 CLocalPlayer::SetUnk2DA  size=23  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CLocalPlayer::SetUnk2DA(CLocalPlayer *this,int a,int b)

{
  this->nUnk2DA = a;
  this->nUnk2DE = b;
  return;
}

/* ---- 10003600 CLocalPlayer::ProcessSurfing  size=795  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void CLocalPlayer::ProcessSurfing(void)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  DWORD DVar4;
  int in_ECX;
  undefined4 uVar5;
  float10 fVar6;
  int local_4;
  
  iVar2 = CPlayerPed::GetContactEntity();
  iVar3 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  uVar1 = 0xffff;
  uVar5 = 0xffff;
  local_4 = 0;
  if (iVar2 != 0) {
    uVar1 = CVehiclePool::FindIDFromGtaPtr(iVar2);
    if ((uVar1 == 0) || (uVar1 == 0xffff)) {
      uVar5 = CObjectPool::FindIDFromGtaPtr(iVar2);
      if (((short)uVar5 != 0) && ((short)uVar5 != -1)) {
        iVar3 = CObjectPool::GetAt(uVar5);
        if (iVar3 != 0) {
          iVar3 = CObject::Unk_100A7C30();
          if (iVar3 != 0) {
            local_4 = 2;
          }
        }
      }
    }
    else if (uVar1 < 2000) {
      if ((*(int *)(iVar3 + 0x3074 + (uint)uVar1 * 4) != 0) &&
         (*(int *)(iVar3 + 0x1134 + (uint)uVar1 * 4) != 0)) {
        iVar3 = CVehicle::Unk_100B6850();
        if (iVar3 == 0) {
          iVar3 = CEntity::GetModelIndex();
          if (iVar3 != 0x239) {
            iVar3 = CEntity::GetModelIndex();
            if (iVar3 != 0x23a) goto LAB_10003700;
          }
        }
        fVar6 = (float10)CEntity::GetDistanceFromCamera();
        if (fVar6 < (float10)30.0) {
          local_4 = 1;
        }
      }
    }
  }
LAB_10003700:
  iVar3 = CPlayerPed::Unk_100AC400();
  if (iVar3 != 0) {
LAB_100038ff:
    *(undefined4 *)(in_ECX + 0x2f6) = 0;
    *(undefined4 *)(in_ECX + 0x2da) = 0;
    *(undefined4 *)(in_ECX + 0x2de) = 0;
    return;
  }
  iVar3 = CPlayerPed::IsExitingVehicle();
  if (iVar3 != 0) goto LAB_100038ff;
  iVar3 = CPlayerPed::IsEnteringVehicle();
  if (iVar3 != 0) goto LAB_100038ff;
  if (local_4 == 0) {
    if (*(int *)(in_ECX + 0x2e2) == 0) {
      *(undefined4 *)(in_ECX + 0x2f6) = 0;
      *(undefined4 *)(in_ECX + 0x2da) = 0;
      *(undefined4 *)(in_ECX + 0x2de) = 0;
      return;
    }
    if (*(int *)(in_ECX + 0x2e2) == 1) {
      DVar4 = GetTickCount();
      if (1999 < DVar4 - *(int *)(in_ECX + 0x2d6)) {
        *(undefined4 *)(in_ECX + 0x2e2) = 0;
        *(undefined4 *)(in_ECX + 0x2e6) = 0;
        *(undefined4 *)(in_ECX + 0x2ea) = 0;
        *(undefined4 *)(in_ECX + 0x2ee) = 0;
        *(undefined2 *)(in_ECX + 0x2d4) = 0xffff;
        *(undefined4 *)(in_ECX + 0x2da) = 0;
        *(undefined4 *)(in_ECX + 0x2de) = 0;
        *(undefined4 *)(in_ECX + 0x2f6) = 0;
      }
    }
    if (*(int *)(in_ECX + 0x2e2) == 1) {
      DVar4 = GetTickCount();
      if (DVar4 - *(int *)(in_ECX + 0x2d6) < 2000) {
        uVar1 = *(ushort *)(in_ECX + 0x2d4);
        if (uVar1 < 2000) {
          iVar3 = CVehiclePool::GetAt((uint)uVar1);
        }
        else {
          iVar3 = CObjectPool::GetAt(uVar1 - 2000);
        }
        if (iVar3 != 0) {
          *(int *)(in_ECX + 0x2da) = iVar3;
          *(undefined4 *)(in_ECX + 0x2de) = 1;
        }
        *(undefined4 *)(in_ECX + 0x2f6) = 1;
        return;
      }
    }
    *(undefined4 *)(in_ECX + 0x2f6) = 0xffffffff;
    return;
  }
  if (local_4 == 1) {
    *(ushort *)(in_ECX + 0x2d4) = uVar1;
    DVar4 = GetTickCount();
    *(DWORD *)(in_ECX + 0x2d6) = DVar4;
    uVar5 = CVehiclePool::GetAt(*(undefined2 *)(in_ECX + 0x2d4));
    if (*(int *)(in_ECX + 0x2e2) == 0) {
      *(undefined4 *)(in_ECX + 0x2da) = uVar5;
      *(undefined4 *)(in_ECX + 0x2de) = 0;
      UpdateSurfing();
    }
    *(undefined4 *)(in_ECX + 0x2da) = uVar5;
  }
  else {
    if (local_4 != 2) goto LAB_100038db;
    *(short *)(in_ECX + 0x2d4) = (short)uVar5 + 2000;
    DVar4 = GetTickCount();
    *(DWORD *)(in_ECX + 0x2d6) = DVar4;
    iVar3 = CObjectPool::GetAt(*(short *)(in_ECX + 0x2d4) + -2000);
    if (iVar3 == 0) goto LAB_100038db;
    if (*(int *)(in_ECX + 0x2e2) == 0) {
      *(int *)(in_ECX + 0x2da) = iVar3;
      *(undefined4 *)(in_ECX + 0x2de) = 0;
      UpdateSurfing();
    }
    *(int *)(in_ECX + 0x2da) = iVar3;
  }
  *(undefined4 *)(in_ECX + 0x2e2) = 1;
  *(undefined4 *)(in_ECX + 0x2de) = 1;
LAB_100038db:
  *(undefined4 *)(in_ECX + 0x2f6) = 2;
  return;
}

/* ---- 10003920 CLocalPlayer::ShouldSendSync  size=72  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int __thiscall CLocalPlayer::ShouldSendSync(CLocalPlayer *this,void *last,void *cur,int size)

{
  DWORD DVar1;
  bool bVar2;
  
  DVar1 = GetTickCount();
  if (DVar1 - this->lastSendTick < 0x1f5) {
    bVar2 = true;
    do {
      if (size == 0) break;
      size = size + -1;
      bVar2 = *(char *)last == *(char *)cur;
      last = (char *)((int)last + 1);
      cur = (char *)((int)cur + 1);
    } while (bVar2);
    if (bVar2) {
      return 0;
    }
  }
  DVar1 = GetTickCount();
  this->lastSendTick = DVar1;
  return 1;
}

/* ---- 10003970 CLocalPlayer::GetIncarSendRate  size=55  callers=3  [reversed] ----
 */
/* samp-re: reversed */

uint32_t __thiscall CLocalPlayer::GetIncarSendRate(CLocalPlayer *this)

{
  uint uVar1;
  
  if (this->pPed == (void *)0x0) {
    return 1000;
  }
  if (*(int *)(g_pNetGame + 0x239) != 0) {
    return 0xf;
  }
  uVar1 = CGame::Unk_1009F9E0();
  return (uVar1 & 0xff) + g_nIncarSendRate;
}

/* ---- 100039b0 CLocalPlayer::GetOnfootSendRate  size=55  callers=4  [reversed] ----
 */
/* samp-re: reversed */

uint32_t __thiscall CLocalPlayer::GetOnfootSendRate(CLocalPlayer *this)

{
  uint uVar1;
  
  if (this->pPed == (void *)0x0) {
    return 1000;
  }
  if (*(int *)(g_pNetGame + 0x239) != 0) {
    return 0xf;
  }
  uVar1 = CGame::Unk_1009F9E0();
  return (uVar1 & 0xff) + g_nOnfootSendRate;
}

/* ---- 100039f0 CLocalPlayer::GetSendRate  size=38  callers=0  [reversed] ----
 */
/* samp-re: reversed */

uint32_t __thiscall CLocalPlayer::GetSendRate(CLocalPlayer *this)

{
  int iVar1;
  uint32_t uVar2;
  
  if (this->pPed == (void *)0x0) {
    return 1000;
  }
  iVar1 = CPlayerPed::Unk_100AB5E0();
  if (iVar1 != 0) {
    uVar2 = GetIncarSendRate(this);
    return uVar2;
  }
  uVar2 = GetOnfootSendRate(this);
  return uVar2;
}

/* ---- 10003a20 CLocalPlayer::RequestSpawn  size=117  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CLocalPlayer::RequestSpawn(CLocalPlayer *this)

{
  undefined1 local_120 [252];
  void *pvStack_24;
  undefined4 uStack_1c;
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e072b;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  BitStream::BitStream();
  local_4 = 0;
  (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e580c,local_120,1,8,0,0);
  uStack_1c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = pvStack_24;
  return;
}

/* ---- 10003aa0 CLocalPlayer::SetSpawnInfo  size=38  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CLocalPlayer::SetSpawnInfo(CLocalPlayer *this,PLAYER_SPAWN_INFO *info)

{
  int iVar1;
  PLAYER_SPAWN_INFO *pPVar2;
  
  pPVar2 = &this->spawnInfo;
  for (iVar1 = 0xb; iVar1 != 0; iVar1 = iVar1 + -1) {
    *(undefined4 *)pPVar2 = *(undefined4 *)info;
    info = (PLAYER_SPAWN_INFO *)((int)&info->iSkin + 3);
    pPVar2 = (PLAYER_SPAWN_INFO *)((int)&pPVar2->iSkin + 3);
  }
  *(undefined2 *)pPVar2 = *(undefined2 *)info;
  this->bHasSpawnInfo = 1;
  return;
}

/* ---- 10003ad0 CLocalPlayer::Spawn  size=625  callers=3  [reversed] ----
 */
/* samp-re: reversed */

int __thiscall CLocalPlayer::Spawn(CLocalPlayer *this)

{
  VECTOR *pVVar1;
  int iVar2;
  DWORD DVar3;
  undefined1 local_120 [252];
  void *pvStack_24;
  undefined4 uStack_1c;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e074b;
  local_c = ExceptionList;
  if (this->bHasSpawnInfo == 0) {
    return 0;
  }
  ExceptionList = &local_c;
  if (this->bClassSelectionActive == 1) {
    ExceptionList = &local_c;
    this->bClassSelectionActive = 0;
    if (g_pClassSelectionDialog != 0) {
      *(undefined1 *)(g_pClassSelectionDialog + 0x13) = 0;
    }
    CGame::Unk_1009FFE0(0,0);
  }
  CCamera::Unk_1009D120();
  CCamera::Unk_1009D030();
  CGame::Unk_100A1680(1);
  CPlayerPed::Unk_100ABF00(1);
  if (g_bSkipSpawnReset == 0) {
    CPlayerPed::Unk_100AB340();
  }
  else {
    g_bSkipSpawnReset = 0;
  }
  pVVar1 = &(this->spawnInfo).vecPos;
  CGame::Unk_100A0510((this->spawnInfo).vecPos.X,(this->spawnInfo).vecPos.Y);
  iVar2 = CPlayerPed::IsCuffed();
  if (iVar2 != 0) {
    CPlayerPed::Unk_100AC670(0);
  }
  CPlayerPed::SetInitialState(pVVar1,(this->spawnInfo).fRotation);
  CPlayerPed::SetModelIndex((this->spawnInfo).iSkin);
  CPlayerPed::Unk_100AB780();
  CPlayerPed::Unk_100ACFF0();
  ApplySpecialAction(0);
  iVar2 = (this->spawnInfo).iSpawnWeapons[2];
  this->nSurfingMode = 0;
  (this->vecSurfOffset).X = 0.0;
  (this->vecSurfOffset).Y = 0.0;
  (this->vecSurfOffset).Z = 0.0;
  this->surfVehicleId = 0xffff;
  this->nUnk2DA = 0;
  this->nUnk2DE = 0;
  if (iVar2 != -1) {
    CPlayerPed::GiveWeapon(iVar2,(this->spawnInfo).iSpawnWeaponsAmmo[2]);
  }
  iVar2 = (this->spawnInfo).iSpawnWeapons[1];
  if (iVar2 != -1) {
    CPlayerPed::GiveWeapon(iVar2,(this->spawnInfo).iSpawnWeaponsAmmo[1]);
  }
  iVar2 = (this->spawnInfo).iSpawnWeapons[0];
  if (iVar2 != -1) {
    CPlayerPed::GiveWeapon(iVar2,(this->spawnInfo).iSpawnWeaponsAmmo[0]);
  }
  CGame::Unk_100A0500();
  game::UnprotectMemory(&DAT_0050ac20,3);
  DAT_0050ac20 = 0xc2;
  DAT_0050ac21 = 8;
  DAT_0050ac22 = 0;
  CEntity::Teleport(pVVar1->X,(this->spawnInfo).vecPos.Y,(this->spawnInfo).vecPos.Z + 0.5);
  CPlayerPed::SetRotation((this->spawnInfo).fRotation);
  this->bIsWasted = 0;
  this->bIsActive = 1;
  this->bWaitingForSpawnReply = 0;
  BitStream::BitStream();
  local_4 = 0;
  (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e5810,local_120,1,9,0,0);
  DVar3 = GetTickCount();
  this->nZoneNamesTick = DVar3 + 1000;
  uStack_1c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = pvStack_24;
  return 1;
}

/* ---- 10003d50 CLocalPlayer::SetColor  size=36  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CLocalPlayer::SetColor(undefined4 param_1)

{
  game::SetPlayerColor(*(undefined2 *)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) + 0x2f1c),param_1)
  ;
  return;
}

/* ---- 10003da0 CLocalPlayer::GetColorAsARGB  size=36  callers=3  [reversed] ----
 */
/* samp-re: reversed */

uint CLocalPlayer::GetColorAsARGB(void)

{
  uint uVar1;
  
  uVar1 = game::GetPlayerColor(*(undefined2 *)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) + 0x2f1c))
  ;
  return uVar1 >> 8 | 0xff000000;
}

/* ---- 10003dd0 CLocalPlayer::CheckWorldBounds  size=92  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CLocalPlayer::CheckWorldBounds(void)

{
  char cVar1;
  int iVar2;
  
  cVar1 = CGame::Unk_100A07B0();
  if (cVar1 == '\0') {
    iVar2 = *(int *)(g_pNetGame + 0x3d5);
    iVar2 = CEntity::EnforceWorldBoundries
                      (*(undefined4 *)(iVar2 + 5),*(undefined4 *)(iVar2 + 9),
                       *(undefined4 *)(iVar2 + 0xd),*(undefined4 *)(iVar2 + 0x11));
    if (iVar2 != 0) {
      CPlayerPed::SetArmedWeapon(0,0);
      CGame::DisplayGameText("Stay within the ~r~world boundries",1000,5);
    }
  }
  return;
}

/* ---- 10003e30 CLocalPlayer::CheckWorldBoundsInCar  size=152  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CLocalPlayer::CheckWorldBoundsInCar(void)

{
  char cVar1;
  ushort uVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar4 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  uVar3 = CPlayerPed::GetGtaVehicle();
  uVar2 = CVehiclePool::FindIDFromGtaPtr(uVar3);
  cVar1 = CGame::Unk_100A07B0();
  if ((((cVar1 == '\0') && (uVar2 != 0xffff)) && (uVar2 < 2000)) &&
     ((*(int *)(iVar4 + 0x3074 + (uint)uVar2 * 4) != 0 &&
      (*(int *)(iVar4 + 0x1134 + (uint)uVar2 * 4) != 0)))) {
    iVar4 = *(int *)(g_pNetGame + 0x3d5);
    iVar4 = CEntity::EnforceWorldBoundries
                      (*(undefined4 *)(iVar4 + 5),*(undefined4 *)(iVar4 + 9),
                       *(undefined4 *)(iVar4 + 0xd),*(undefined4 *)(iVar4 + 0x11));
    if (iVar4 != 0) {
      CGame::DisplayGameText("Stay within the ~r~world boundries",1000,5);
    }
  }
  return;
}

/* ---- 10003ed0 CLocalPlayer::SendRequestSpawn  size=30  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CLocalPlayer::SendRequestSpawn(CLocalPlayer *this)

{
  if (this->bClassSelectionActive != 0) {
    RequestSpawn(this);
    this->bWaitingForSpawnReply = 1;
  }
  return;
}

/* ---- 10003ef0 CLocalPlayer::ReturnToClassSelection  size=71  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CLocalPlayer::ReturnToClassSelection(CLocalPlayer *this)

{
  DWORD DVar1;
  
  this->bClassAccepted = 0;
  if (this->pPed != (void *)0x0) {
    CPlayerPed::Unk_100AB340();
    CPlayerPed::SetHealth(0x42c80000);
    CPlayerPed::Unk_100ABF00(0);
  }
  DVar1 = GetTickCount();
  this->classSelectionStart = DVar1;
  DVar1 = GetTickCount();
  this->lastClassArrowTick = DVar1;
  return;
}

/* ---- 10003f40 CLocalPlayer::HandleClassSelectionOutcome  size=50  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CLocalPlayer::HandleClassSelectionOutcome(CLocalPlayer *this,int accepted)

{
  if (accepted != 0) {
    if (this->pPed != (void *)0x0) {
      CPlayerPed::Unk_100AB780();
      CPlayerPed::SetModelIndex((this->spawnInfo).iSkin);
    }
    this->bClassAccepted = 1;
  }
  return;
}

/* ---- 10004010 CLocalPlayer::SetSpectating  size=98  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CLocalPlayer::SetSpectating(CLocalPlayer *this,int spectating)

{
  if (this->bIsSpectating == 0) {
LAB_10004038:
    if (this->bClassSelectionRequested == 0) goto LAB_10004050;
  }
  else if (this->bClassSelectionRequested == 0) {
    if (spectating == 0) {
      Spawn(this);
      goto LAB_10004050;
    }
    goto LAB_10004038;
  }
  if (spectating == 0) {
    this->bIsActive = 0;
    this->bHasSpawnInfo = 0;
  }
LAB_10004050:
  this->bIsSpectating = spectating;
  this->byteSpectateType = '\0';
  this->bSpectateProcessed = 0;
  this->nSpectateID = 0xffffffff;
  return;
}

/* ---- 10004080 CLocalPlayer::SpectateVehicle  size=71  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CLocalPlayer::SpectateVehicle(ushort param_1)

{
  int iVar1;
  int in_ECX;
  
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  if ((iVar1 != 0) && (param_1 < 2000)) {
    if (*(int *)(iVar1 + 0x3074 + (uint)param_1 * 4) != 0) {
      *(undefined1 *)(in_ECX + 0x30f) = 2;
      *(uint *)(in_ECX + 0x310) = (uint)param_1;
      *(undefined4 *)(in_ECX + 0x314) = 0;
    }
  }
  return;
}

/* ---- 100040d0 CLocalPlayer::SpectatePlayer  size=117  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CLocalPlayer::SpectatePlayer(ushort param_1)

{
  int *piVar1;
  int iVar2;
  int in_ECX;
  uint uVar3;
  
  iVar2 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
  if (((iVar2 != 0) && (param_1 < 0x3ec)) &&
     (uVar3 = (uint)param_1, *(int *)(iVar2 + 0xfb4 + uVar3 * 4) != 0)) {
    piVar1 = *(int **)(iVar2 + 4 + uVar3 * 4);
    if (piVar1 == (int *)0x0) {
      iVar2 = 0;
    }
    else {
      iVar2 = *piVar1;
    }
    if (*(char *)(iVar2 + 0x10a) != '\0') {
      if (piVar1 == (int *)0x0) {
        iVar2 = 0;
      }
      else {
        iVar2 = *piVar1;
      }
      if (*(char *)(iVar2 + 0x10a) != ' ') {
        *(undefined1 *)(in_ECX + 0x30f) = 1;
        *(uint *)(in_ECX + 0x310) = uVar3;
        *(undefined4 *)(in_ECX + 0x314) = 0;
      }
    }
  }
  return;
}

/* ---- 10004150 CLocalPlayer::HaveKeysChanged  size=55  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int __thiscall
CLocalPlayer::HaveKeysChanged(CLocalPlayer *this,uint16_t keys,uint16_t ud,uint16_t lr)

{
  if (((keys == (this->onfootData).wKeys) && (ud == (this->onfootData).udAnalog)) &&
     (lr == (this->onfootData).lrAnalog)) {
    return 0;
  }
  return 1;
}

/* ---- 10004290 CLocalPlayer::GetCameraTargets  size=698  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CLocalPlayer::GetCameraTargets(short *param_1)

{
  short sVar1;
  float *pfVar2;
  int local_50;
  float local_4c;
  float local_48;
  float local_44;
  float local_40;
  float local_3c;
  float local_38;
  float local_34;
  float fStack_30;
  float fStack_2c;
  
  pfVar2 = (float *)game::GetLocalCameraAim();
  local_50 = 0;
  local_40 = *pfVar2 + pfVar2[3];
  local_3c = pfVar2[1] + pfVar2[4];
  local_38 = pfVar2[2] + pfVar2[5];
  *param_1 = -1;
  param_1[1] = -1;
  param_1[2] = -1;
  param_1[3] = -1;
  local_4c = *pfVar2 * 70.0 + pfVar2[3];
  local_48 = pfVar2[1] * 70.0 + pfVar2[4];
  local_44 = pfVar2[2] * 70.0 + pfVar2[5];
  game::Unk_100B3280(&local_40,&local_4c,&local_34,&local_50,1,0,0,0,0,0,0,0);
  if (local_50 != 0) {
    local_4c = local_34;
    local_48 = fStack_30;
    local_44 = fStack_2c;
  }
  sVar1 = CObjectPool::FindAlongRay(0x42200000,&local_40,&local_4c);
  if (sVar1 != -1) {
    *param_1 = sVar1;
  }
  local_4c = *pfVar2 * 70.0 + pfVar2[3];
  local_48 = pfVar2[1] * 70.0 + pfVar2[4];
  local_44 = pfVar2[2] * 70.0 + pfVar2[5];
  game::Unk_100B3280(&local_40,&local_4c,&local_34,&local_50,1,0,0,1,0,0,0,0);
  if (local_50 != 0) {
    local_4c = local_34;
    local_48 = fStack_30;
    local_44 = fStack_2c;
  }
  sVar1 = CVehiclePool::FindAlongRay(0x42200000,&local_40,&local_4c,0x3f800000);
  if (sVar1 != -1) {
    param_1[1] = sVar1;
  }
  local_4c = *pfVar2 * 70.0 + pfVar2[3];
  local_48 = pfVar2[1] * 70.0 + pfVar2[4];
  local_44 = pfVar2[2] * 70.0 + pfVar2[5];
  game::Unk_100B3280(&local_40,&local_4c,&local_34,&local_50,1,1,0,1,0,0,0,0);
  if (local_50 != 0) {
    local_4c = local_34;
    local_48 = fStack_30;
    local_44 = fStack_2c;
  }
  sVar1 = CPlayerPool::FindAlongRay(0x41a00000,&local_40,&local_4c,0x3f400000);
  if (sVar1 != -1) {
    param_1[2] = sVar1;
  }
  sVar1 = CActorPool::FindAlongRay(0x41a00000,&local_40,&local_4c,0x3f400000);
  if (sVar1 != -1) {
    param_1[3] = sVar1;
  }
  return 1;
}

/* ---- 10004550 CLocalPlayer::ProcessCameraTarget  size=331  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CLocalPlayer::ProcessCameraTarget(void)

{
  DWORD DVar1;
  int in_ECX;
  undefined4 local_128;
  undefined4 local_124;
  undefined1 local_120 [276];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e076b;
  local_c = ExceptionList;
  if (*(char *)(g_pNetGame + 0x233) == '\0') {
    *(undefined2 *)(in_ECX + 0x11f) = 0xffff;
    *(undefined2 *)(in_ECX + 0x121) = 0xffff;
    *(undefined2 *)(in_ECX + 0x123) = 0xffff;
    *(undefined2 *)(in_ECX + 0x125) = 0xffff;
    return;
  }
  ExceptionList = &local_c;
  DVar1 = GetTickCount();
  if (100 < DVar1 - *(int *)(in_ECX + 0x127)) {
    GetCameraTargets(&local_128);
    if (((((short)local_128 != *(short *)(in_ECX + 0x11f)) ||
         (local_128._2_2_ != *(short *)(in_ECX + 0x121))) ||
        ((short)local_124 != *(short *)(in_ECX + 0x123))) ||
       (local_124._2_2_ != *(short *)(in_ECX + 0x125))) {
      BitStream::BitStream();
      local_4 = 0;
      BitStream::Write(&local_128,8);
      (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e5840,local_120,1,9,0,0);
      *(undefined4 *)(in_ECX + 0x11f) = local_128;
      *(undefined4 *)(in_ECX + 0x123) = local_124;
      local_4 = 0xffffffff;
      BitStream::~BitStream();
    }
    DVar1 = GetTickCount();
    *(DWORD *)(in_ECX + 0x127) = DVar1;
  }
  ExceptionList = local_c;
  return;
}

/* ---- 100046a0 CLocalPlayer::DrawCameraTargetLabels  size=787  callers=1  [reversed] ----
 * strings: 'CAMERA_TARGET_TYPE_OBJECT: ID(%u)'; 'CAMERA_TARGET_TYPE_VEHICLE: ID(%u)'; 'CAMERA_TARGET_TYPE_PLAYER: ID(%u)'; 'CAMERA_TARGET_TYPE_ACTOR: ID(%u)'
 */
/* samp-re: reversed */

void CLocalPlayer::DrawCameraTargetLabels(void)

{
  ushort uVar1;
  int *piVar2;
  int in_ECX;
  int iVar3;
  char *pcVar4;
  undefined4 local_15c;
  undefined4 local_158;
  undefined4 local_154;
  undefined1 local_150 [48];
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  char local_110 [268];
  
  if (g_10118988 != '\0') {
    pcVar4 = local_110;
    for (iVar3 = 0x40; iVar3 != 0; iVar3 = iVar3 + -1) {
      pcVar4[0] = '\0';
      pcVar4[1] = '\0';
      pcVar4[2] = '\0';
      pcVar4[3] = '\0';
      pcVar4 = pcVar4 + 4;
    }
    *pcVar4 = '\0';
    CLabelRenderer::Begin();
    if (*(ushort *)(in_ECX + 0x11f) != 0xffff) {
      PrintStats(local_110,"CAMERA_TARGET_TYPE_OBJECT: ID(%u)",(uint)*(ushort *)(in_ECX + 0x11f));
      iVar3 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0x14);
      uVar1 = *(ushort *)(in_ECX + 0x11f);
      if (((uVar1 < 0x3e9) && (*(int *)(iVar3 + 4 + (uint)uVar1 * 4) != 0)) &&
         (*(int *)(iVar3 + 0xfa4 + (uint)uVar1 * 4) != 0)) {
        CEntity::GetMatrix(local_150);
        if (g_pObjEditA != 0) {
          CObjectEdit::DrawAxes(local_150,0x3f800000);
        }
        local_15c = local_120;
        local_158 = local_11c;
        local_154 = local_118;
        CLabelRenderer::Draw(&local_15c,local_110,0xffd47b75,1,0);
      }
    }
    if (*(ushort *)(in_ECX + 0x121) != 0xffff) {
      PrintStats(local_110,"CAMERA_TARGET_TYPE_VEHICLE: ID(%u)",(uint)*(ushort *)(in_ECX + 0x121));
      iVar3 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
      uVar1 = *(ushort *)(in_ECX + 0x121);
      if (((uVar1 < 2000) && (*(int *)(iVar3 + 0x3074 + (uint)uVar1 * 4) != 0)) &&
         (*(int *)(iVar3 + 0x1134 + (uint)uVar1 * 4) != 0)) {
        CEntity::GetMatrix(local_150);
        if (g_pObjEditA != 0) {
          CObjectEdit::DrawAxes(local_150,0x3f800000);
        }
        local_15c = local_120;
        local_158 = local_11c;
        local_154 = local_118;
        CLabelRenderer::Draw(&local_15c,local_110,0xffd47b75,1,0);
      }
    }
    if (*(ushort *)(in_ECX + 0x123) != 0xffff) {
      PrintStats(local_110,"CAMERA_TARGET_TYPE_PLAYER: ID(%u)",(uint)*(ushort *)(in_ECX + 0x123));
      if (((*(ushort *)(in_ECX + 0x123) < 0x3ed) &&
          (piVar2 = *(int **)(*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) + 4 +
                             (uint)*(ushort *)(in_ECX + 0x123) * 4), piVar2 != (int *)0x0)) &&
         ((piVar2 = (int *)*piVar2, piVar2 != (int *)0x0 && (*piVar2 != 0)))) {
        CEntity::GetMatrix(local_150);
        if (g_pObjEditA != 0) {
          CObjectEdit::DrawAxes(local_150,0x3f800000);
        }
        local_15c = local_120;
        local_158 = local_11c;
        local_154 = local_118;
        CLabelRenderer::Draw(&local_15c,local_110,0xffd47b75,1,0);
      }
    }
    if (*(ushort *)(in_ECX + 0x125) != 0xffff) {
      PrintStats(local_110,"CAMERA_TARGET_TYPE_ACTOR: ID(%u)",(uint)*(ushort *)(in_ECX + 0x125));
      uVar1 = *(ushort *)(in_ECX + 0x125);
      iVar3 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 4);
      if (((uVar1 < 1000) && (*(int *)(iVar3 + 0xfa4 + (uint)uVar1 * 4) != 0)) &&
         (*(int *)(iVar3 + 4 + (uint)uVar1 * 4) != 0)) {
        CEntity::GetMatrix(local_150);
        if (g_pObjEditA != 0) {
          CObjectEdit::DrawAxes(local_150,0x3f800000);
        }
        local_15c = local_120;
        local_158 = local_11c;
        local_154 = local_118;
        CLabelRenderer::Draw(&local_15c,local_110,0xffd47b75,1,0);
      }
    }
    CLabelRenderer::End();
  }
  return;
}

/* ---- 10004a80 CLocalPlayer::CLocalPlayer  size=219  callers=1  [reversed] ----
 */
/* samp-re: reversed */

CLocalPlayer * __thiscall CLocalPlayer::CLocalPlayer(CLocalPlayer *this)

{
  DWORD DVar1;
  void *pvVar2;
  uint8_t *puVar3;
  int *piVar4;
  int iVar5;
  
  DVar1 = GetTickCount();
  this->lastClassArrowTick = DVar1;
  DVar1 = GetTickCount();
  this->dwUnk137 = DVar1;
  DVar1 = GetTickCount();
  this->dwUnk13B = DVar1;
  this->bInRCMode = 0;
  this->nSurfingMode = 0;
  DVar1 = GetTickCount();
  this->dwUnk2D6 = DVar1;
  this->nUnk2F6 = 0;
  pvVar2 = (void *)CGame::FindPlayerPed();
  this->pPed = pvVar2;
  this->bIsActive = 0;
  this->bIsWasted = 0;
  this->wUnk10D = 0;
  this->nZoneNamesTick = 0;
  DVar1 = GetTickCount();
  this->lastUpdateTick = DVar1;
  DVar1 = GetTickCount();
  this->lastSpectatorSync = DVar1;
  DVar1 = GetTickCount();
  this->lastSendTick = DVar1;
  this->lastAimSync = this->lastUpdateTick;
  this->lastStatsUpdate = this->lastUpdateTick;
  this->bIsSpectating = 0;
  this->byteSpectateType = '\0';
  this->nSpectateID = 0xffffffff;
  this->bClassSelectionActive = 0;
  ResetAllSyncAttributes();
  puVar3 = this->lastSlotWeapon;
  piVar4 = this->lastSlotAmmo;
  iVar5 = 0xd;
  do {
    *puVar3 = '\0';
    *piVar4 = 0;
    puVar3 = puVar3 + 1;
    piVar4 = piVar4 + 1;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  this->byteUnk10C = 0xff;
  return this;
}

/* ---- 10004b60 CLocalPlayer::SendUnoccupiedData  size=469  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall
CLocalPlayer::SendUnoccupiedData(CLocalPlayer *this,uint16_t vehicleId,uint8_t seatId)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  float10 fVar4;
  undefined1 local_1c4 [4];
  int local_1c0;
  undefined4 local_1bc;
  undefined4 local_1b8;
  undefined4 local_1b4;
  undefined4 local_1b0;
  undefined4 local_1ac;
  undefined4 local_1a8;
  uint16_t local_1a4;
  uint8_t local_1a2;
  undefined4 local_1a1;
  undefined4 local_19d;
  undefined4 local_199;
  undefined4 local_195;
  undefined4 local_191;
  undefined4 local_18d;
  undefined4 local_189;
  undefined4 local_185;
  undefined4 local_181;
  undefined4 local_17d;
  undefined4 local_179;
  undefined4 local_175;
  undefined4 local_171;
  undefined4 local_16d;
  undefined4 local_169;
  float local_165;
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined1 local_120 [276];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e078b;
  local_c = ExceptionList;
  local_1c0 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  if ((vehicleId < 2000) && (uVar3 = (uint)vehicleId, *(int *)(iVar1 + 0x3074 + uVar3 * 4) != 0)) {
    iVar2 = *(int *)(iVar1 + 0x1134 + uVar3 * 4);
    ExceptionList = &local_c;
    BitStream::BitStream();
    local_4 = 0;
    CEntity::GetMatrix(&local_160);
    CEntity::GetMoveSpeedVector(&local_1b0);
    CEntity::GetTurnSpeedVector(&local_1bc);
    local_1a1 = local_160;
    local_199 = local_158;
    local_19d = local_15c;
    local_195 = local_150;
    local_18d = local_148;
    local_191 = local_14c;
    local_189 = local_130;
    local_181 = local_128;
    local_185 = local_12c;
    local_17d = local_1b0;
    local_175 = local_1a8;
    local_179 = local_1ac;
    local_171 = local_1bc;
    local_169 = local_1b4;
    local_1a4 = vehicleId;
    local_16d = local_1b8;
    local_1a2 = seatId;
    fVar4 = (float10)CVehicle::GetHealth();
    local_165 = (float)fVar4;
    local_1c4[0] = 0xd1;
    BitStream::WriteBits(local_1c4,8,1);
    BitStream::Write(&local_1a4,0x43);
    (**(code **)(**(int **)(g_pNetGame + 0x2c) + 0x18))(local_120,1,7,1);
    *(undefined2 *)(iVar1 + 0x8e34 + uVar3 * 2) = *(undefined2 *)(local_1c0 + 0x2f1c);
    *(undefined4 *)(iVar2 + 0x7f) = 1;
    local_4 = 0xffffffff;
    BitStream::~BitStream();
  }
  ExceptionList = local_c;
  return;
}

/* ---- 10004d40 CLocalPlayer::SendOnFootFullSyncData  size=763  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CLocalPlayer::SendOnFootFullSyncData(CLocalPlayer *this)

{
  int iVar1;
  undefined4 uVar2;
  char cVar3;
  byte bVar4;
  undefined2 uVar5;
  DWORD DVar6;
  int iVar7;
  ONFOOT_SYNC_DATA *pOVar8;
  undefined4 *puVar9;
  int *piVar10;
  bool bVar11;
  float10 fVar12;
  undefined1 local_1bc [4];
  undefined2 local_1b8 [2];
  undefined2 local_1b4 [2];
  undefined4 local_1b0;
  undefined2 local_1ac;
  undefined4 local_1aa;
  undefined4 local_1a6;
  undefined4 local_1a2;
  float local_19e;
  float local_19a;
  float local_196;
  float local_192;
  undefined1 local_18e;
  undefined1 local_18d;
  byte local_18c;
  uint8_t local_18b;
  undefined4 local_18a;
  undefined4 local_186;
  undefined4 local_182;
  float local_17e;
  float local_17a;
  float local_176;
  uint16_t local_172;
  uint32_t local_170;
  undefined4 local_16c;
  undefined4 local_168;
  undefined4 local_164;
  undefined1 local_160 [48];
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined1 local_120 [276];
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e07ab;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  BitStream::BitStream();
  local_4 = 0;
  uVar5 = CPlayerPed::GetKeys(local_1b8,local_1b4);
  cVar3 = CPlayerPed::GetSpecialKey();
  CEntity::GetMatrix(local_160);
  CEntity::GetMoveSpeedVector(&local_16c);
  local_1b0._0_2_ = local_1b8[0];
  local_1b0._2_2_ = local_1b4[0];
  local_18c = local_18c & 0x3f | cVar3 << 6;
  local_1aa = local_130;
  local_1a6 = local_12c;
  local_1a2 = local_128;
  local_1ac = uVar5;
  game::MatrixToQuaternion(local_160,&local_19e);
  game::NormalizeQuaternion(&local_19e);
  fVar12 = (float10)game::FloatDifference(local_19e,(this->onfootData).quat.W);
  if (fVar12 < (float10)1e-05) {
    fVar12 = (float10)game::FloatDifference(local_19a,(this->onfootData).quat.X);
    if (fVar12 < (float10)1e-05) {
      fVar12 = (float10)game::FloatDifference(local_196,(this->onfootData).quat.Y);
      if (fVar12 < (float10)1e-05) {
        fVar12 = (float10)game::FloatDifference(local_192,(this->onfootData).quat.Z);
        if (fVar12 < (float10)1e-05) {
          local_19e = (this->onfootData).quat.W;
          local_19a = (this->onfootData).quat.X;
          local_196 = (this->onfootData).quat.Y;
          local_192 = (this->onfootData).quat.Z;
        }
      }
    }
  }
  CPlayerPed::GetHealth();
  local_18e = FUN_100c7c84();
  CPlayerPed::GetArmour();
  local_18d = FUN_100c7c84();
  bVar4 = CPlayerPed::GetCurrentWeapon();
  local_18c = local_18c ^ (bVar4 ^ local_18c) & 0x3f;
  local_18b = GetSpecialAction(this);
  local_182 = local_164;
  local_18a = local_16c;
  local_186 = local_168;
  if (this->nSurfingMode == 0) {
    local_17e = 0.0;
    local_17a = 0.0;
    local_176 = 0.0;
    local_172 = 0;
  }
  else {
    local_17e = (this->vecSurfOffset).X;
    local_17a = (this->vecSurfOffset).Y;
    local_176 = (this->vecSurfOffset).Z;
    local_172 = this->surfVehicleId;
  }
  local_170 = this->dwAnimation;
  this->bUnk104 = 1;
  DVar6 = GetTickCount();
  if (DVar6 - this->lastSendTick < 0x1f5) {
    iVar7 = 0x11;
    bVar11 = true;
    pOVar8 = &this->onfootData;
    piVar10 = &local_1b0;
    do {
      if (iVar7 == 0) break;
      iVar7 = iVar7 + -1;
      iVar1._0_2_ = pOVar8->lrAnalog;
      iVar1._2_2_ = pOVar8->udAnalog;
      bVar11 = iVar1 == *piVar10;
      pOVar8 = (ONFOOT_SYNC_DATA *)&pOVar8->wKeys;
      piVar10 = piVar10 + 1;
    } while (bVar11);
    if (bVar11) goto LAB_1000500b;
  }
  DVar6 = GetTickCount();
  this->lastSendTick = DVar6;
  local_1bc[0] = 0xcf;
  BitStream::WriteBits(local_1bc,8,1);
  BitStream::Write(&local_1b0,0x44);
  (**(code **)(**(int **)(g_pNetGame + 0x2c) + 0x18))(local_120,1,7,1);
  puVar9 = &local_1b0;
  pOVar8 = &this->onfootData;
  for (iVar7 = 0x11; iVar7 != 0; iVar7 = iVar7 + -1) {
    uVar2 = *puVar9;
    pOVar8->lrAnalog = (short)uVar2;
    pOVar8->udAnalog = (short)((uint)uVar2 >> 0x10);
    puVar9 = puVar9 + 1;
    pOVar8 = (ONFOOT_SYNC_DATA *)&pOVar8->wKeys;
  }
LAB_1000500b:
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = pvStack_c;
  return;
}

/* ---- 10005040 CLocalPlayer::SendAimSyncData  size=426  callers=4  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CLocalPlayer::SendAimSyncData(CLocalPlayer *this)

{
  char cVar1;
  byte bVar2;
  undefined4 *puVar3;
  int iVar4;
  uint uVar5;
  DWORD DVar6;
  AIM_SYNC_DATA *pAVar7;
  uint8_t *puVar8;
  bool bVar9;
  float10 fVar10;
  undefined1 local_148 [4];
  uint8_t local_144;
  undefined4 local_143;
  undefined4 local_13f;
  undefined4 local_13b;
  undefined4 local_137;
  undefined4 local_133;
  undefined4 local_12f;
  float local_12b;
  byte local_127;
  undefined1 local_126;
  float local_124;
  undefined1 local_120 [276];
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e07cb;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  BitStream::BitStream();
  local_4 = 0;
  puVar3 = (undefined4 *)CPlayerPed::GetCameraAim();
  cVar1 = *(char *)((int)this->pPed + 0x2b0);
  if (cVar1 == '\0') {
    local_144 = game::GetLocalCameraMode();
  }
  else {
    local_144 = game::GetPlayerCameraMode(CONCAT31((int3)((uint)this->pPed >> 8),cVar1));
  }
  local_143 = *puVar3;
  local_13f = puVar3[1];
  local_13b = puVar3[2];
  local_137 = puVar3[3];
  local_133 = puVar3[4];
  local_12f = puVar3[5];
  fVar10 = (float10)CPlayerPed::GetAimZ();
  local_12b = (float)fVar10;
  fVar10 = (float10)game::GetCameraZoomNormalized();
  local_124 = (float)fVar10;
  game::GetAspectRatioMinusOne();
  local_126 = FUN_100c7c84();
  bVar2 = FUN_100c7c84();
  local_127 = local_127 ^ (bVar2 ^ local_127) & 0x3f;
  iVar4 = CPlayerPed::GetCurrentWeaponSlot();
  if (*(int *)(iVar4 + 4) == 2) {
    local_127 = local_127 | 0xc0;
  }
  else {
    uVar5 = *(uint *)(iVar4 + 8);
    if (1 < uVar5) {
      uVar5 = 2;
    }
    local_127 = (char)uVar5 << 6 | local_127 & 0x3f;
  }
  DVar6 = GetTickCount();
  if (DVar6 - this->lastSendTick < 0x1f5) {
    iVar4 = 0x1f;
    bVar9 = true;
    pAVar7 = &this->aimData;
    puVar8 = &local_144;
    do {
      if (iVar4 == 0) break;
      iVar4 = iVar4 + -1;
      bVar9 = pAVar7->byteCamMode == *puVar8;
      pAVar7 = (AIM_SYNC_DATA *)&pAVar7->vecAimf1;
      puVar8 = puVar8 + 1;
    } while (bVar9);
    if (bVar9) goto LAB_100051bd;
  }
  DVar6 = GetTickCount();
  this->lastSendTick = DVar6;
  local_148[0] = 0xcb;
  BitStream::WriteBits(local_148,8,1);
  BitStream::Write(&local_144,0x1f);
  (**(code **)(**(int **)(g_pNetGame + 0x2c) + 0x18))(local_120,1,7,1);
  puVar8 = &local_144;
  pAVar7 = &this->aimData;
  for (iVar4 = 7; iVar4 != 0; iVar4 = iVar4 + -1) {
    *(undefined4 *)pAVar7 = *(undefined4 *)puVar8;
    puVar8 = puVar8 + 4;
    pAVar7 = (AIM_SYNC_DATA *)((int)&(pAVar7->vecAimf1).X + 3);
  }
  *(undefined2 *)pAVar7 = *(undefined2 *)puVar8;
  *(uint8_t *)((int)&(pAVar7->vecAimf1).X + 1) = puVar8[2];
LAB_100051bd:
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = pvStack_c;
  return;
}

/* ---- 100051f0 CLocalPlayer::SendTrailerData  size=446  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CLocalPlayer::SendTrailerData(CLocalPlayer *this,uint16_t trailerId)

{
  DWORD DVar1;
  int iVar2;
  TRAILER_SYNC_DATA *pTVar3;
  uint16_t *puVar4;
  bool bVar5;
  undefined1 local_1ac [4];
  undefined4 local_1a8;
  undefined4 local_1a4;
  undefined4 local_1a0;
  undefined4 local_19c;
  uint16_t local_198;
  undefined4 local_196;
  undefined4 local_192;
  undefined4 local_18e;
  undefined4 local_18a;
  undefined4 local_186;
  undefined4 local_182;
  undefined4 local_17e;
  undefined1 local_17a [12];
  undefined1 local_16e [14];
  undefined1 local_160 [48];
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined1 local_120 [276];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e07eb;
  local_c = ExceptionList;
  iVar2 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  if (((trailerId < 2000) && (*(int *)(iVar2 + 0x3074 + (uint)trailerId * 4) != 0)) &&
     (*(int *)(iVar2 + 0x1134 + (uint)trailerId * 4) != 0)) {
    ExceptionList = &local_c;
    CEntity::GetMatrix(local_160);
    game::MatrixToQuaternion(local_160,&local_1a8);
    game::NormalizeQuaternion(&local_1a8);
    local_186 = local_1a4;
    local_18a = local_1a8;
    local_196 = local_130;
    local_182 = local_1a0;
    local_17e = local_19c;
    local_198 = trailerId;
    local_192 = local_12c;
    local_18e = local_128;
    CEntity::GetMoveSpeedVector(local_17a);
    CEntity::GetTurnSpeedVector(local_16e);
    DVar1 = GetTickCount();
    if (DVar1 - this->lastSendTick < 0x1f5) {
      iVar2 = 0x1b;
      bVar5 = true;
      pTVar3 = &this->trailerData;
      puVar4 = &local_198;
      do {
        if (iVar2 == 0) break;
        iVar2 = iVar2 + -1;
        bVar5 = pTVar3->TrailerID == *puVar4;
        pTVar3 = (TRAILER_SYNC_DATA *)&pTVar3->vecPos;
        puVar4 = puVar4 + 1;
      } while (bVar5);
      if (bVar5) {
        ExceptionList = local_c;
        return;
      }
    }
    DVar1 = GetTickCount();
    this->lastSendTick = DVar1;
    BitStream::BitStream();
    local_4 = 0;
    local_1ac[0] = 0xd2;
    BitStream::WriteBits(local_1ac,8,1);
    BitStream::Write(&local_198,0x36);
    (**(code **)(**(int **)(g_pNetGame + 0x2c) + 0x18))(local_120,1,7,1);
    puVar4 = &local_198;
    pTVar3 = &this->trailerData;
    for (iVar2 = 0xd; iVar2 != 0; iVar2 = iVar2 + -1) {
      *(undefined4 *)pTVar3 = *(undefined4 *)puVar4;
      puVar4 = puVar4 + 2;
      pTVar3 = (TRAILER_SYNC_DATA *)((int)&(pTVar3->vecPos).X + 2);
    }
    pTVar3->TrailerID = *puVar4;
    local_4 = 0xffffffff;
    BitStream::~BitStream();
  }
  ExceptionList = local_c;
  return;
}

/* ---- 100053b0 CLocalPlayer::SendPassengerFullSyncData  size=611  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CLocalPlayer::SendPassengerFullSyncData(CLocalPlayer *this)

{
  int iVar1;
  char cVar2;
  undefined1 uVar3;
  byte bVar4;
  undefined2 uVar5;
  short sVar6;
  undefined4 uVar7;
  int iVar8;
  DWORD DVar9;
  PASSENGER_SYNC_DATA *pPVar10;
  uint uVar11;
  int *piVar12;
  bool bVar13;
  undefined1 local_184 [4];
  undefined4 local_180;
  undefined4 local_17c;
  undefined4 local_178;
  float local_174;
  float local_170;
  float local_16c;
  undefined2 local_168 [2];
  undefined2 local_164 [2];
  undefined1 local_160 [48];
  float local_130;
  float local_12c;
  float local_128;
  undefined1 local_120 [276];
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e080b;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  BitStream::BitStream();
  local_4 = 0;
  uVar5 = CPlayerPed::GetKeys(local_164,local_168);
  cVar2 = CPlayerPed::GetSpecialKey();
  local_180 = 0;
  local_17c = 0;
  local_178 = 0;
  local_174 = 0.0;
  local_170 = 0.0;
  local_16c = 0.0;
  uVar7 = CPlayerPed::GetGtaVehicle();
  sVar6 = CVehiclePool::FindIDFromGtaPtr(uVar7);
  iVar8 = local_180;
  local_180 = CONCAT22(local_180._2_2_,sVar6);
  iVar1 = local_180;
  if (sVar6 == -1) goto LAB_100055e6;
  local_180._3_1_ = SUB41(iVar8,3);
  local_180._0_3_ = (undefined3)iVar1;
  local_180 = CONCAT13(local_180._3_1_ & 0x3f | cVar2 << 6,(undefined3)local_180);
  local_17c = CONCAT22(local_164[0],(undefined2)local_17c);
  local_178 = CONCAT22(uVar5,local_168[0]);
  CPlayerPed::GetHealth();
  uVar3 = FUN_100c7c84();
  local_17c = CONCAT31(local_17c._1_3_,uVar3);
  CPlayerPed::GetArmour();
  uVar3 = FUN_100c7c84();
  local_17c._0_2_ = CONCAT11(uVar3,(undefined1)local_17c);
  bVar4 = CPlayerPed::GetVehicleSeatID();
  local_180._0_3_ =
       CONCAT12(local_180._2_1_ ^ (bVar4 ^ local_180._2_1_) & 0x3f,(undefined2)local_180);
  iVar8 = CPlayerPed::IsCuffed();
  if (iVar8 == 0) {
    bVar4 = local_180._2_1_ & 0x7f;
  }
  else {
    bVar4 = local_180._2_1_ | 0x80;
  }
  local_180._0_3_ =
       CONCAT12(bVar4 ^ ((char)this->bPassengerDriveBy << 6 ^ bVar4) & 0x40,(undefined2)local_180);
  bVar4 = CPlayerPed::GetCurrentWeapon();
  local_180 = CONCAT13(local_180._3_1_ ^ (bVar4 ^ local_180._3_1_) & 0x3f,(undefined3)local_180);
  CEntity::GetMatrix(local_160);
  local_174 = local_130;
  local_170 = local_12c;
  local_16c = local_128;
  DVar9 = GetTickCount();
  if (DVar9 - this->lastSendTick < 0x1f5) {
    iVar8 = 6;
    bVar13 = true;
    pPVar10 = &this->passengerData;
    piVar12 = &local_180;
    do {
      if (iVar8 == 0) break;
      iVar8 = iVar8 + -1;
      iVar1._0_2_ = pPVar10->VehicleID;
      iVar1._2_1_ = pPVar10->byteSeatFlags;
      iVar1._3_1_ = pPVar10->byteWeapon;
      bVar13 = iVar1 == *piVar12;
      pPVar10 = (PASSENGER_SYNC_DATA *)&pPVar10->bytePlayerHealth;
      piVar12 = piVar12 + 1;
    } while (bVar13);
    if (!bVar13) goto LAB_1000553a;
  }
  else {
LAB_1000553a:
    DVar9 = GetTickCount();
    this->lastSendTick = DVar9;
    local_184[0] = 0xd3;
    BitStream::WriteBits(local_184,8,1);
    BitStream::Write(&local_180,0x18);
    (**(code **)(**(int **)(g_pNetGame + 0x2c) + 0x18))(local_120,1,7,1);
    (this->passengerData).VehicleID = (undefined2)local_180;
    (this->passengerData).byteSeatFlags = local_180._2_1_;
    (this->passengerData).byteWeapon = local_180._3_1_;
    (this->passengerData).bytePlayerHealth = (undefined1)local_17c;
    (this->passengerData).bytePlayerArmour = local_17c._1_1_;
    (this->passengerData).lrAnalog = local_17c._2_2_;
    (this->passengerData).udAnalog = (undefined2)local_178;
    (this->passengerData).wKeys = local_178._2_2_;
    (this->passengerData).vecPos.X = local_174;
    (this->passengerData).vecPos.Y = local_170;
    (this->passengerData).vecPos.Z = local_16c;
  }
  uVar11 = 1000;
  if (this->bPassengerDriveBy != 0) {
    uVar11 = 100;
  }
  DVar9 = GetTickCount();
  if (uVar11 < DVar9 - this->lastAimSync) {
    DVar9 = GetTickCount();
    this->lastAimSync = DVar9;
    SendAimSyncData(this);
  }
LAB_100055e6:
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = pvStack_c;
  return;
}

/* ---- 10005620 CLocalPlayer::SendWastedNotification  size=184  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CLocalPlayer::SendWastedNotification(CLocalPlayer *this)

{
  undefined1 local_12c [4];
  undefined4 local_128;
  undefined4 local_124;
  undefined1 local_120 [252];
  void *pvStack_24;
  undefined4 uStack_1c;
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e082b;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  BitStream::BitStream();
  local_4 = 0;
  local_12c[0] = CPlayerPed::GetDeathInfo(&local_128);
  BitStream::WriteBits(local_12c,8,1);
  local_124 = local_128;
  BitStream::WriteBits(&local_124,0x10,1);
  (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e58e0,local_120,1,9,0,0);
  uStack_1c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = pvStack_24;
  return;
}

/* ---- 100056e0 CLocalPlayer::RequestClass  size=151  callers=3  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CLocalPlayer::RequestClass(CLocalPlayer *this,int classId)

{
  int local_124;
  undefined1 local_120 [252];
  void *pvStack_24;
  undefined4 uStack_1c;
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e084b;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  BitStream::BitStream();
  local_4 = 0;
  local_124 = classId;
  BitStream::WriteBits(&local_124,0x20,1);
  (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e58e4,local_120,1,8,0,0);
  uStack_1c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = pvStack_24;
  return;
}

/* ---- 10005780 CLocalPlayer::SetInterior  size=159  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CLocalPlayer::SetInterior(undefined1 param_1)

{
  int in_ECX;
  undefined1 local_124 [4];
  undefined1 local_120 [252];
  void *pvStack_24;
  undefined4 uStack_1c;
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e086b;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  *(undefined1 *)(in_ECX + 0x1cf) = param_1;
  BitStream::BitStream();
  local_4 = 0;
  local_124[0] = param_1;
  BitStream::WriteBits(local_124,8,1);
  (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e58e8,local_120,1,8,0,0);
  uStack_1c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = pvStack_24;
  return;
}

/* ---- 10005820 CLocalPlayer::SendCommand  size=192  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CLocalPlayer::SendCommand(CLocalPlayer *this)

{
  char cVar1;
  char *pcVar2;
  char *in_stack_00000004;
  undefined1 local_124 [4];
  undefined1 local_120 [252];
  void *pvStack_24;
  undefined4 uStack_1c;
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e088b;
  pvStack_c = ExceptionList;
  pcVar2 = in_stack_00000004;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  ExceptionList = &pvStack_c;
  BitStream::BitStream();
  local_4 = 0;
  local_124[0] = (undefined1)((int)pcVar2 - (int)(in_stack_00000004 + 1));
  BitStream::WriteBits(local_124,8,1);
  BitStream::Write(in_stack_00000004,(int)pcVar2 - (int)(in_stack_00000004 + 1) & 0xff);
  (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e58ec,local_120,1,8,0,0);
  uStack_1c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = pvStack_24;
  return;
}

/* ---- 100058e0 CLocalPlayer::SendEnterVehicleNotification  size=281  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CLocalPlayer::SendEnterVehicleNotification(CLocalPlayer *this)

{
  int iVar1;
  int iVar2;
  ushort in_stack_00000004;
  int in_stack_00000008;
  undefined1 local_128 [4];
  undefined1 local_124 [4];
  undefined1 local_120 [252];
  void *pvStack_24;
  undefined4 uStack_1c;
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e08ab;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  BitStream::BitStream();
  local_4 = 0;
  BitStream::WriteBits(local_124,0x10,1);
  local_128[0] = in_stack_00000008 != 0;
  BitStream::WriteBits(local_128,8,1);
  (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e58f0,local_120,1,10,0,0);
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  if ((((in_stack_00000004 < 2000) && (*(int *)(iVar1 + 0x3074 + (uint)in_stack_00000004 * 4) != 0))
      && (iVar1 = *(int *)(iVar1 + 0x1134 + (uint)in_stack_00000004 * 4), iVar1 != 0)) &&
     (iVar2 = CVehicle::Unk_100B6BD0(), iVar2 != 0)) {
    game::ScriptCommand(&DAT_100e57d0,*(undefined4 *)(iVar1 + 0x44),3,2);
    g_dwCameraRestoreTick = GetTickCount();
  }
  uStack_1c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = pvStack_24;
  return;
}

/* ---- 10005a00 CLocalPlayer::SendExitVehicleNotification  size=263  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CLocalPlayer::SendExitVehicleNotification(CLocalPlayer *this)

{
  int iVar1;
  ushort in_stack_00000004;
  undefined1 local_124 [4];
  undefined1 local_120 [276];
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e08cb;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  BitStream::BitStream();
  iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  local_4 = 0;
  if (((in_stack_00000004 < 2000) && (*(int *)(iVar1 + 0x3074 + (uint)in_stack_00000004 * 4) != 0))
     && (*(int *)(iVar1 + 0x1134 + (uint)in_stack_00000004 * 4) != 0)) {
    iVar1 = CPlayerPed::IsAPassenger();
    if (iVar1 == 0) {
      this->nLastVehicle = in_stack_00000004;
    }
    iVar1 = CVehicle::Unk_100B6BD0();
    if (iVar1 != 0) {
      CCamera::Unk_1009D030();
    }
    iVar1 = CVehicle::Unk_100B7570();
    if (iVar1 == 0) {
      BitStream::WriteBits(local_124,0x10,1);
      (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e58f4,local_120,1,10,0,0);
    }
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = pvStack_c;
  return;
}

/* ---- 10005b10 CLocalPlayer::SendStatsUpdate  size=207  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CLocalPlayer::SendStatsUpdate(CLocalPlayer *this)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined1 local_128 [4];
  undefined4 local_124;
  undefined1 local_120 [260];
  void *pvStack_1c;
  undefined4 uStack_14;
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e08eb;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  BitStream::BitStream();
  local_4 = 0;
  uVar1 = CGame::GetLocalMoney();
  uVar2 = CPlayerPed::GetDrunkLevel();
  local_128[0] = 0xcd;
  BitStream::WriteBits(local_128,8,1);
  local_124 = uVar1;
  BitStream::WriteBits(&local_124,0x20,1);
  local_124 = uVar2;
  BitStream::WriteBits(&local_124,0x20,1);
  (**(code **)(**(int **)(g_pNetGame + 0x2c) + 0x18))(local_120,1,6,0);
  uStack_14 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = pvStack_1c;
  return;
}

/* ---- 10005be0 CLocalPlayer::UpdateVehicleDamage  size=525  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CLocalPlayer::UpdateVehicleDamage(ushort param_1)

{
  undefined1 uVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  int in_ECX;
  undefined1 local_128 [4];
  uint local_124;
  undefined1 local_120 [276];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e090b;
  local_c = ExceptionList;
  iVar4 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  if (((param_1 < 2000) && (*(int *)(iVar4 + 0x3074 + (uint)param_1 * 4) != 0)) &&
     (*(int *)(iVar4 + 0x1134 + (uint)param_1 * 4) != 0)) {
    if (param_1 == *(ushort *)(in_ECX + 0x318)) {
      ExceptionList = &local_c;
      iVar4 = CVehicle::GetPanelDamageStatus();
      if (((*(int *)(in_ECX + 0x31a) != iVar4) ||
          (iVar4 = CVehicle::GetDoorDamageStatus(), *(int *)(in_ECX + 0x31e) != iVar4)) ||
         ((cVar2 = CVehicle::GetLightDamageStatus(), *(char *)(in_ECX + 0x322) != cVar2 ||
          (cVar2 = CVehicle::GetTireDamageStatus(), *(char *)(in_ECX + 0x323) != cVar2)))) {
        uVar3 = CVehicle::GetPanelDamageStatus();
        *(undefined4 *)(in_ECX + 0x31a) = uVar3;
        uVar3 = CVehicle::GetDoorDamageStatus();
        *(undefined4 *)(in_ECX + 0x31e) = uVar3;
        uVar1 = CVehicle::GetLightDamageStatus();
        *(undefined1 *)(in_ECX + 0x322) = uVar1;
        uVar1 = CVehicle::GetTireDamageStatus();
        *(undefined1 *)(in_ECX + 0x323) = uVar1;
        BitStream::BitStream();
        local_124 = (uint)*(ushort *)(in_ECX + 0x318);
        local_4 = 0;
        BitStream::WriteBits(&local_124,0x10,1);
        local_124 = *(uint *)(in_ECX + 0x31a);
        BitStream::WriteBits(&local_124,0x20,1);
        local_124 = *(uint *)(in_ECX + 0x31e);
        BitStream::WriteBits(&local_124,0x20,1);
        local_128[0] = *(undefined1 *)(in_ECX + 0x322);
        BitStream::WriteBits(local_128,8,1);
        local_128[0] = *(undefined1 *)(in_ECX + 0x323);
        BitStream::WriteBits(local_128,8,1);
        (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e58f8,local_120,1,8,0,0);
        local_4 = 0xffffffff;
        BitStream::~BitStream();
      }
    }
    else {
      ExceptionList = &local_c;
      uVar3 = CVehicle::GetPanelDamageStatus();
      *(undefined4 *)(in_ECX + 0x31a) = uVar3;
      uVar3 = CVehicle::GetDoorDamageStatus();
      *(undefined4 *)(in_ECX + 0x31e) = uVar3;
      uVar1 = CVehicle::GetLightDamageStatus();
      *(undefined1 *)(in_ECX + 0x322) = uVar1;
      uVar1 = CVehicle::GetTireDamageStatus();
      *(undefined1 *)(in_ECX + 0x323) = uVar1;
      *(ushort *)(in_ECX + 0x318) = param_1;
    }
  }
  ExceptionList = local_c;
  return;
}

/* ---- 10005df0 CLocalPlayer::NextClass  size=135  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CLocalPlayer::NextClass(CLocalPlayer *this)

{
  undefined1 local_40 [48];
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  if (this->bClassSelectionActive != 0) {
    this->bClassAccepted = 0;
    CEntity::GetMatrix(local_40);
    if (this->iSelectedClass == *(int *)(*(int *)(g_pNetGame + 0x3d5) + 0x23) + -1) {
      this->iSelectedClass = 0;
    }
    else {
      this->iSelectedClass = this->iSelectedClass + 1;
    }
    CAudio::PlaySound(0x41c,local_10,local_c,local_8);
    RequestClass(this,this->iSelectedClass);
  }
  return;
}

/* ---- 10005e80 CLocalPlayer::PrevClass  size=122  callers=2  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CLocalPlayer::PrevClass(CLocalPlayer *this)

{
  int iVar1;
  undefined1 local_40 [48];
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  if (this->bClassSelectionActive != 0) {
    this->bClassAccepted = 0;
    CEntity::GetMatrix(local_40);
    iVar1 = this->iSelectedClass;
    if (iVar1 == 0) {
      iVar1 = *(int *)(*(int *)(g_pNetGame + 0x3d5) + 0x23);
    }
    this->iSelectedClass = iVar1 + -1;
    CAudio::PlaySound(0x41d,local_10,local_c,local_8);
    RequestClass(this,this->iSelectedClass);
  }
  return;
}

/* ---- 10005f00 CLocalPlayer::ProcessClassSelection  size=390  callers=1  [reversed] ----
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* samp-re: reversed */

void __thiscall CLocalPlayer::ProcessClassSelection(CLocalPlayer *this)

{
  int *piVar1;
  SHORT SVar2;
  int iVar3;
  DWORD DVar4;
  uint uVar5;
  tagRECT local_10;
  
  iVar3 = CGame::Unk_100A0210();
  if (iVar3 == 0) {
    CGame::Unk_100A1680(0);
    CGame::Unk_1009FFE0(2,0);
  }
  if ((g_pDialog == 0) || (*(int *)(g_pDialog + 0x28) == 0)) {
    if (this->bClassSelectionActive == 0) {
      *(undefined1 *)(g_pClassSelectionDialog + 0x13) = 1;
      GetClientRect(_DAT_00c97c1c,&local_10);
      iVar3 = g_pClassSelectionDialog;
      piVar1 = (int *)(g_pClassSelectionDialog + 0x11e);
      *(LONG *)(g_pClassSelectionDialog + 0x11a) =
           (local_10.bottom - *(int *)(g_pClassSelectionDialog + 0x122)) + -0x32;
      *(int *)(iVar3 + 0x116) = local_10.right / 2 - *piVar1 / 2;
      this->bClassSelectionActive = 1;
      RequestClass(this,this->iSelectedClass);
      return;
    }
    DVar4 = GetTickCount();
    if (1999 < DVar4 - this->classSelectionStart) {
      if (this->bWaitingForSpawnReply == 0) {
        if (this->bClassAccepted == 0) {
          return;
        }
        SVar2 = GetAsyncKeyState(0x10);
        if ((SVar2 < 0) && (*(int *)(g_pInput + 0x14e0) == 0)) {
          SendRequestSpawn(this);
          return;
        }
      }
      if (this->bClassAccepted != 0) {
        DVar4 = GetTickCount();
        uVar5 = DVar4 - this->lastClassArrowTick;
        SVar2 = GetAsyncKeyState(0x25);
        if ((SVar2 < 0) && (0xfa < uVar5)) {
          DVar4 = GetTickCount();
          this->lastClassArrowTick = DVar4;
          PrevClass(this);
          return;
        }
        SVar2 = GetAsyncKeyState(0x27);
        if ((SVar2 < 0) && (0xfa < uVar5)) {
          DVar4 = GetTickCount();
          this->lastClassArrowTick = DVar4;
          NextClass(this);
        }
      }
    }
  }
  return;
}

/* ---- 10006090 CLocalPlayer::SendWeaponsUpdate  size=653  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CLocalPlayer::SendWeaponsUpdate(CLocalPlayer *this)

{
  uint8_t uVar1;
  uint16_t uVar2;
  uint16_t uVar3;
  DWORD DVar4;
  int iVar5;
  byte bVar6;
  int *piVar7;
  uint8_t *puVar8;
  byte local_130 [7];
  char local_129;
  uint local_128;
  uint local_124;
  undefined1 local_120 [276];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e092b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  uVar1 = CPlayerPed::GetCurrentWeapon();
  local_129 = '\0';
  if (this->pPed == (void *)0x0) {
    uVar2 = 0xffff;
  }
  else {
    iVar5 = CPlayerPed::GetTargetedEntity();
    if (iVar5 == 0) {
      uVar2 = 0xffff;
    }
    else if (*(int *)(*(int *)(g_pNetGame + 0x3de) + 8) == 0) {
      uVar2 = 0xffff;
    }
    else {
      uVar2 = CPlayerPool::FindRemotePlayerIDFromGtaPtr(iVar5);
    }
  }
  if (this->pPed == (void *)0x0) {
    uVar3 = 0xffff;
  }
  else {
    iVar5 = CPlayerPed::GetTargetedEntity();
    if (iVar5 == 0) {
      uVar3 = 0xffff;
    }
    else if (*(int *)(*(int *)(g_pNetGame + 0x3de) + 4) == 0) {
      uVar3 = 0xffff;
    }
    else {
      uVar3 = CActorPool::FindIDFromGtaPtr(iVar5);
    }
  }
  if ((uVar2 == this->lastTargetPlayer) && (uVar3 == this->lastTargetActor)) {
    if (uVar1 == this->lastWeapon) {
      DVar4 = GetTickCount();
      if (DVar4 - this->lastWeaponsUpdate < 100) {
        ExceptionList = local_c;
        return;
      }
      goto LAB_10006190;
    }
  }
  else {
    this->lastTargetPlayer = uVar2;
    this->lastTargetActor = uVar3;
    local_129 = '\x01';
LAB_10006190:
    if (uVar1 == this->lastWeapon) goto LAB_1000619e;
  }
  this->lastWeapon = uVar1;
LAB_1000619e:
  BitStream::BitStream();
  local_4 = 0;
  local_130[0] = 0xcc;
  BitStream::WriteBits(local_130,8,1);
  local_128 = (uint)this->lastTargetPlayer;
  BitStream::WriteBits(&local_128,0x10,1);
  local_128 = (uint)this->lastTargetActor;
  BitStream::WriteBits(&local_128,0x10,1);
  bVar6 = 0;
  local_128 = 0;
  puVar8 = this->lastSlotWeapon;
  piVar7 = this->lastSlotAmmo;
  do {
    iVar5 = *(int *)((int)this->pPed + 0x2a4) + local_128;
    if (((uint)*puVar8 != *(uint *)(iVar5 + 0x5a0)) || (*piVar7 != *(int *)(iVar5 + 0x5ac))) {
      *puVar8 = *(byte *)(iVar5 + 0x5a0);
      *piVar7 = *(int *)(*(int *)((int)this->pPed + 0x2a4) + 0x5ac + local_128);
      local_130[0] = bVar6;
      BitStream::WriteBits(local_130,8,1);
      local_130[0] = *puVar8;
      BitStream::WriteBits(local_130,8,1);
      local_124 = (uint)(ushort)*piVar7;
      BitStream::WriteBits(&local_124,0x10,1);
      local_129 = '\x01';
    }
    local_128 = local_128 + 0x1c;
    bVar6 = bVar6 + 1;
    puVar8 = puVar8 + 1;
    piVar7 = piVar7 + 1;
  } while (bVar6 < 0xd);
  if (local_129 != '\0') {
    DVar4 = GetTickCount();
    this->lastWeaponsUpdate = DVar4;
    (**(code **)(**(int **)(g_pNetGame + 0x2c) + 0x18))(local_120,1,6,0);
  }
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10006320 CLocalPlayer::ProcessSpectating  size=839  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CLocalPlayer::ProcessSpectating(void)

{
  uint8_t uVar1;
  ushort uVar2;
  undefined2 uVar3;
  uint32_t uVar4;
  DWORD DVar5;
  int *piVar6;
  int iVar7;
  CLocalPlayer *in_ECX;
  undefined *puVar8;
  undefined4 uVar9;
  undefined1 local_184 [4];
  undefined2 local_180 [2];
  undefined2 local_17c [2];
  undefined2 local_178;
  undefined2 local_176;
  undefined2 local_174;
  undefined4 local_172;
  undefined4 local_16e;
  float local_16a;
  int local_164;
  undefined1 local_160 [48];
  undefined4 local_130;
  undefined4 local_12c;
  float local_128;
  undefined1 local_120 [276];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e094b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  BitStream::BitStream();
  local_4 = 0;
  uVar3 = CPlayerPed::GetKeys(local_180,local_17c);
  CCamera::GetMatrix(local_160);
  iVar7 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 8);
  local_164 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  if ((iVar7 == 0) || (local_164 == 0)) {
    local_4 = 0xffffffff;
    BitStream::~BitStream();
    ExceptionList = local_c;
    return;
  }
  local_172 = local_130;
  local_16e = local_12c;
  local_16a = local_128;
  local_178 = local_180[0];
  local_176 = local_17c[0];
  local_174 = uVar3;
  uVar4 = GetOnfootSendRate(in_ECX);
  DVar5 = GetTickCount();
  if (uVar4 < DVar5 - in_ECX->lastSpectatorSync) {
    DVar5 = GetTickCount();
    in_ECX->lastSpectatorSync = DVar5;
    local_184[0] = 0xd4;
    BitStream::WriteBits(local_184,8,1);
    BitStream::Write(&local_178,0x12);
    (**(code **)(**(int **)(g_pNetGame + 0x2c) + 0x18))(local_120,1,6,1);
    uVar4 = GetOnfootSendRate(in_ECX);
    DVar5 = GetTickCount();
    if (uVar4 * 2 < DVar5 - in_ECX->lastAimSync) {
      DVar5 = GetTickCount();
      in_ECX->lastAimSync = DVar5;
      SendAimSyncData(in_ECX);
    }
  }
  CGame::Unk_100A1680(0);
  CPlayerPed::SetHealth(0x42c80000);
  CEntity::Teleport(local_172,local_16e,local_16a + 20.0);
  if (in_ECX->byteSpectateType == '\x01') {
    uVar2 = (ushort)in_ECX->nSpectateID;
    if ((0x3eb < uVar2) || (*(int *)(iVar7 + 0xfb4 + (uint)uVar2 * 4) == 0)) {
      in_ECX->byteSpectateType = '\0';
      in_ECX->bSpectateProcessed = 0;
    }
    if (in_ECX->byteSpectateType == '\x01') {
      uVar2 = (ushort)in_ECX->nSpectateID;
      if ((uVar2 < 0x3ec) && (*(int *)(iVar7 + 0xfb4 + (uint)uVar2 * 4) != 0)) {
        piVar6 = (int *)CPlayerPool::GetAt(uVar2);
        if ((*piVar6 != 0) && (*(char *)((int)piVar6 + 0x10a) != '\0')) {
          iVar7 = CPlayerPool::GetAt(uVar2);
          if (*(char *)(iVar7 + 0x10a) != ' ') goto LAB_1000651d;
        }
        in_ECX->byteSpectateType = '\0';
        in_ECX->bSpectateProcessed = 0;
      }
    }
  }
LAB_1000651d:
  if (in_ECX->bSpectateProcessed != 0) goto LAB_1000660e;
  uVar1 = in_ECX->byteSpectateType;
  if (uVar1 == '\0') {
    CPlayerPed::Unk_100ABCE0(0,0,0x41200000);
    CCamera::SetPosition(0x42480000,0x42480000,0x42480000,0,0,0);
    CCamera::LookAt(0x42700000,0x42700000,0x42480000,2);
  }
  else {
    if (uVar1 == '\x01') {
      uVar3 = (undefined2)in_ECX->nSpectateID;
      iVar7 = CPlayerPool::GetSlotState(uVar3);
      if (iVar7 == 0) goto LAB_1000660e;
      piVar6 = (int *)CPlayerPool::GetAt(uVar3);
      if (*piVar6 == 0) goto LAB_1000660e;
      uVar1 = in_ECX->_pad30e;
      uVar9 = *(undefined4 *)(*piVar6 + 0x44);
      puVar8 = &DAT_100e57e4;
    }
    else {
      if (uVar1 != '\x02') goto LAB_1000660e;
      uVar3 = (undefined2)in_ECX->nSpectateID;
      iVar7 = CVehiclePool::GetSlotState(uVar3);
      if (iVar7 == 0) goto LAB_1000660e;
      iVar7 = CVehiclePool::GetAt(uVar3);
      if (iVar7 == 0) goto LAB_1000660e;
      uVar1 = in_ECX->_pad30e;
      uVar9 = *(undefined4 *)(iVar7 + 0x44);
      puVar8 = &DAT_100e57d0;
    }
    game::ScriptCommand(puVar8,uVar9,uVar1,2);
  }
  in_ECX->bSpectateProcessed = 1;
LAB_1000660e:
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = local_c;
  return;
}

/* ---- 10006670 CLocalPlayer::SendTakeDamage  size=267  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CLocalPlayer::SendTakeDamage(CLocalPlayer *this)

{
  float in_stack_00000008;
  float local_124;
  undefined1 local_120 [252];
  void *pvStack_24;
  undefined4 uStack_1c;
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e096b;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  BitStream::BitStream();
  local_4 = 0;
  BitStream::Write1();
  BitStream::WriteBits(&local_124,0x10,1);
  local_124 = in_stack_00000008 * 0.33;
  BitStream::WriteBits(&local_124,0x20,1);
  BitStream::WriteBits(&local_124,0x20,1);
  BitStream::WriteBits(&local_124,0x20,1);
  (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e58fc,local_120,1,9,0,0);
  uStack_1c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = pvStack_24;
  return;
}

/* ---- 10006780 CLocalPlayer::SendGiveDamage  size=267  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CLocalPlayer::SendGiveDamage(CLocalPlayer *this)

{
  float in_stack_00000008;
  float local_124;
  undefined1 local_120 [252];
  void *pvStack_24;
  undefined4 uStack_1c;
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e098b;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  BitStream::BitStream();
  local_4 = 0;
  BitStream::Write0();
  BitStream::WriteBits(&local_124,0x10,1);
  local_124 = in_stack_00000008 * 0.33;
  BitStream::WriteBits(&local_124,0x20,1);
  BitStream::WriteBits(&local_124,0x20,1);
  BitStream::WriteBits(&local_124,0x20,1);
  (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e58fc,local_120,1,9,0,0);
  uStack_1c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = pvStack_24;
  return;
}

/* ---- 10006890 CLocalPlayer::SendGiveActorDamage  size=247  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CLocalPlayer::SendGiveActorDamage(CLocalPlayer *this)

{
  undefined1 local_124 [4];
  undefined1 local_120 [252];
  void *pvStack_24;
  undefined4 uStack_1c;
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e09ab;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  BitStream::BitStream();
  local_4 = 0;
  BitStream::Write0();
  BitStream::WriteBits(local_124,0x10,1);
  BitStream::WriteBits(local_124,0x20,1);
  BitStream::WriteBits(local_124,0x20,1);
  BitStream::WriteBits(local_124,0x20,1);
  (**(code **)(**(int **)(g_pNetGame + 0x2c) + 100))(&DAT_100e5904,local_120,1,9,0,0);
  uStack_1c = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = pvStack_24;
  return;
}

/* ---- 10006990 CLocalPlayer::SendBulletData  size=561  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CLocalPlayer::SendBulletData(CLocalPlayer *this,BULLET_HIT_INFO *hit)

{
  int iVar1;
  uint8_t *puVar2;
  char cVar3;
  short sVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  short sVar7;
  undefined1 local_160 [4];
  float local_15c;
  float local_158;
  float local_154;
  undefined1 local_150;
  short sStack_14f;
  float fStack_14d;
  float fStack_149;
  float fStack_145;
  float fStack_141;
  float fStack_13d;
  float fStack_139;
  float fStack_135;
  float fStack_131;
  float fStack_12d;
  undefined1 uStack_129;
  CLocalPlayer *local_128;
  undefined4 local_124;
  undefined1 local_120 [276];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e09cb;
  local_c = ExceptionList;
  if (this->pPed != (void *)0x0) {
    local_150 = 0;
    sStack_14f = 0;
    fStack_14d = 0.0;
    fStack_149 = 0.0;
    fStack_145 = 0.0;
    fStack_141 = 0.0;
    fStack_13d = 0.0;
    fStack_139 = 0.0;
    fStack_135 = 0.0;
    fStack_131 = 0.0;
    uVar5 = 0;
    sVar7 = -1;
    fStack_12d = 0.0;
    uStack_129 = 0;
    ExceptionList = &local_c;
    local_128 = this;
    cVar3 = CPlayerPed::GetCurrentWeapon();
    if ((cVar3 != '\"') || (hit->pHitEntity != (uint8_t *)0x0)) {
      uVar6 = 0;
      sVar4 = -1;
      if (hit->pHitEntity != (uint8_t *)0x0) {
        iVar1 = *(int *)(g_pNetGame + 0x3de);
        local_124 = *(undefined4 *)(iVar1 + 0x14);
        uVar6 = uVar5;
        sVar4 = sVar7;
        if ((*(int *)(iVar1 + 8) != 0) && (*(int *)(iVar1 + 0xc) != 0)) {
          sVar4 = CPlayerPool::FindRemotePlayerIDFromGtaPtr(hit->pHitEntity);
          if (sVar4 == -1) {
            sVar4 = CVehiclePool::FindIDFromGtaPtr(hit->pHitEntity);
            if (sVar4 == -1) {
              sVar4 = CObjectPool::FindIDFromGtaPtr(hit->pHitEntity);
              if (sVar4 == -1) {
                puVar2 = hit->pHitEntity;
                local_15c = 0.0;
                local_158 = 0.0;
                local_154 = 0.0;
                if (*(int *)(puVar2 + 0x14) == 0) {
                  (hit->vecOffsets).X = *(float *)(puVar2 + 4) + (hit->vecOffsets).X;
                  (hit->vecOffsets).Y = *(float *)(puVar2 + 8) + (hit->vecOffsets).Y;
                  (hit->vecOffsets).Z = *(float *)(puVar2 + 0xc) + (hit->vecOffsets).Z;
                  sVar4 = sVar7;
                }
                else {
                  game::ProjectPoint(&local_15c,*(int *)(puVar2 + 0x14),&hit->vecOffsets);
                  (hit->vecOffsets).X = local_15c;
                  (hit->vecOffsets).Y = local_158;
                  (hit->vecOffsets).Z = local_154;
                  sVar4 = sVar7;
                }
              }
              else {
                uVar6 = 3;
              }
            }
            else {
              uVar6 = 2;
            }
          }
          else {
            uVar6 = 1;
          }
        }
      }
      fStack_14d = (hit->vecOrigin).X;
      fStack_149 = (hit->vecOrigin).Y;
      fStack_145 = (hit->vecOrigin).Z;
      fStack_141 = (hit->vecHitPos).X;
      fStack_135 = (hit->vecOffsets).X;
      fStack_13d = (hit->vecHitPos).Y;
      fStack_139 = (hit->vecHitPos).Z;
      fStack_131 = (hit->vecOffsets).Y;
      fStack_12d = (hit->vecOffsets).Z;
      local_150 = uVar6;
      sStack_14f = sVar4;
      uStack_129 = CPlayerPed::GetCurrentWeapon();
      BitStream::BitStream();
      local_4 = 0;
      local_160[0] = 0xce;
      BitStream::WriteBits(local_160,8,1);
      BitStream::Write(&local_150,0x28);
      (**(code **)(**(int **)(g_pNetGame + 0x2c) + 0x18))(local_120,1,7,0);
      local_4 = 0xffffffff;
      BitStream::~BitStream();
    }
  }
  ExceptionList = local_c;
  return;
}

/* ---- 10006bd0 CLocalPlayer::ProcessUnoccupiedSync  size=462  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CLocalPlayer::ProcessUnoccupiedSync(uint16_t param_1,int param_2)

{
  uint *puVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  CLocalPlayer *in_ECX;
  int *piVar5;
  uint uVar6;
  uint uVar7;
  void *pvVar8;
  float10 fVar9;
  float local_c;
  uint local_4;
  
  GetTickCount();
  iVar4 = *(int *)(param_2 + 0x4c);
  puVar1 = *(uint **)(*(int *)(g_pNetGame + 0x3de) + 8);
  if (((iVar4 != 0) && (in_ECX->pPed != (void *)0x0)) &&
     (iVar3 = CVehicle::Unk_100B6BD0(), iVar3 == 0)) {
    if (((*(int *)(iVar4 + 0x460) != 0) &&
        ((*(uint *)(*(int *)(iVar4 + 0x460) + 0x46c) & 0x100) != 0)) ||
       ((fVar9 = (float10)CEntity::GetDistanceFromCamera(), (float10)90.0 < fVar9 ||
        ((iVar3 = CEntity::Unk_1009F6D0(), iVar3 != 0 ||
         (iVar3 = CVehicle::GetTractor(), iVar3 != 0)))))) {
      *(undefined4 *)(param_2 + 0x7f) = 0;
      *(undefined4 *)(param_2 + 0x83) = 0;
    }
    else {
      piVar5 = (int *)(iVar4 + 0x464);
      iVar4 = 0;
      do {
        iVar3 = *piVar5;
        if ((iVar3 != 0) && (*(int *)(iVar3 + 0x598) == 0)) {
          if (iVar3 != *(int *)((int)in_ECX->pPed + 0x2a4)) {
            return 0;
          }
          SendUnoccupiedData(in_ECX,param_1,(char)iVar4 + '\x01');
          return 1;
        }
        iVar4 = iVar4 + 1;
        piVar5 = piVar5 + 1;
      } while (iVar4 < 8);
      local_4 = 0;
      local_c = 100000.0;
      uVar6 = *puVar1;
      if ((int)*puVar1 < (int)(uint)(ushort)puVar1[0xbc7]) {
        uVar6 = (uint)(ushort)puVar1[0xbc7];
      }
      uVar7 = 0;
      if (-1 < (int)uVar6) {
        do {
          if (uVar7 == (ushort)puVar1[0xbc7]) {
            pvVar8 = in_ECX->pPed;
LAB_10006d0a:
            if ((pvVar8 != (void *)0x0) && (iVar4 = CEntity::Unk_1009ECC0(), iVar4 != 0)) {
              fVar9 = (float10)CPlayerPed::GetDistanceToVehicle(param_2);
              if (uVar7 == 0) {
                local_c = (float)fVar9;
              }
              else if (fVar9 < (float10)local_c) {
                local_c = (float)fVar9;
                local_4 = uVar7;
              }
            }
          }
          else if ((((ushort)uVar7 < 0x3ed) && ((int *)puVar1[(uVar7 & 0xffff) + 1] != (int *)0x0))
                  && (puVar2 = *(undefined4 **)puVar1[(uVar7 & 0xffff) + 1],
                     puVar2 != (undefined4 *)0x0)) {
            pvVar8 = (void *)*puVar2;
            goto LAB_10006d0a;
          }
          uVar7 = uVar7 + 1;
        } while ((int)uVar7 <= (int)uVar6);
      }
      if ((local_4 == (ushort)puVar1[0xbc7]) && (local_c < 90.0 != (local_c == 90.0))) {
        SendUnoccupiedData(in_ECX,param_1,'\0');
        return 1;
      }
    }
  }
  return 0;
}

/* ---- 10006da0 CLocalPlayer::ProcessEnterNearestVehicle  size=148  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CLocalPlayer::ProcessEnterNearestVehicle(void)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  CLocalPlayer *in_ECX;
  float10 fVar5;
  
  iVar2 = game::GetPadState();
  iVar4 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  if ((((*(short *)(iVar2 + 0x10) != 0) && (*(short *)(iVar2 + 0x40) == 0)) &&
      (uVar3 = CVehiclePool::FindNearestToCamera(), (ushort)uVar3 < 2000)) &&
     (*(int *)(iVar4 + 0x3074 + (uVar3 & 0xffff) * 4) != 0)) {
    iVar4 = CVehiclePool::GetAt(uVar3);
    fVar5 = (float10)CEntity::GetDistanceFromCamera();
    if (fVar5 < (float10)8.0) {
      cVar1 = CPlayerPed::GetCurrentWeapon();
      if (cVar1 == '.') {
        CPlayerPed::SetArmedWeapon(0,0);
      }
      CPlayerPed::PutDirectlyInVehicle(*(undefined4 *)(iVar4 + 0x44),1);
      SendEnterVehicleNotification(in_ECX);
    }
  }
  return;
}

/* ---- 10006e40 CLocalPlayer::SendInCarFullSyncData  size=1058  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void __thiscall CLocalPlayer::SendInCarFullSyncData(CLocalPlayer *this)

{
  void *pvVar1;
  uint16_t uVar2;
  char cVar3;
  byte bVar4;
  undefined2 uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  DWORD DVar9;
  int iVar10;
  uint16_t *puVar11;
  ushort *puVar12;
  INCAR_SYNC_DATA *pIVar13;
  float10 fVar14;
  undefined1 local_1cc [4];
  undefined2 local_1c8 [2];
  undefined2 local_1c4 [2];
  int local_1c0;
  ushort local_1bc;
  undefined2 local_1ba;
  undefined2 local_1b8;
  undefined2 local_1b6;
  float local_1b4;
  float local_1b0;
  float local_1ac;
  float local_1a8;
  undefined4 local_1a4;
  undefined4 local_1a0;
  undefined4 local_19c;
  undefined4 local_198;
  undefined4 local_194;
  undefined4 local_190;
  float local_18c;
  undefined1 local_188;
  undefined1 local_187;
  byte local_186;
  undefined1 local_185;
  undefined1 local_184;
  ushort local_183;
  undefined4 uStack_181;
  float local_17c;
  float local_178;
  float local_174;
  float local_170;
  undefined4 local_16c;
  undefined4 local_168;
  undefined4 local_164;
  undefined1 local_160 [48];
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined1 local_120 [276];
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e09eb;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  BitStream::BitStream();
  local_1c0 = *(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc);
  local_4 = 0;
  uVar5 = CPlayerPed::GetKeys(local_1c4,local_1c8);
  cVar3 = CPlayerPed::GetSpecialKey();
  puVar12 = &local_1bc;
  for (iVar10 = 0xf; iVar10 != 0; iVar10 = iVar10 + -1) {
    puVar12[0] = 0;
    puVar12[1] = 0;
    puVar12 = puVar12 + 2;
  }
  pvVar1 = this->pPed;
  *puVar12 = 0;
  *(undefined1 *)(puVar12 + 1) = 0;
  uStack_181 = (float)CONCAT22(uStack_181._2_2_,(undefined2)uStack_181);
  if (pvVar1 == (void *)0x0) goto LAB_10007232;
  uVar6 = CPlayerPed::GetGtaVehicle();
  iVar10 = local_1c0;
  local_1bc = CVehiclePool::FindIDFromGtaPtr(uVar6);
  uStack_181 = (float)CONCAT22(uStack_181._2_2_,(undefined2)uStack_181);
  if (local_1bc == 0xffff) goto LAB_10007232;
  local_1ba = local_1c4[0];
  local_186 = local_186 & 0x3f | cVar3 << 6;
  local_1b8 = local_1c8[0];
  local_1b6 = uVar5;
  uStack_181 = (float)CONCAT22(uStack_181._2_2_,(undefined2)uStack_181);
  if (((1999 < local_1bc) ||
      (uStack_181 = (float)CONCAT22(uStack_181._2_2_,(undefined2)uStack_181),
      *(int *)(iVar10 + 0x3074 + (uint)local_1bc * 4) == 0)) ||
     (iVar10 = *(int *)(iVar10 + 0x1134 + (uint)local_1bc * 4),
     uStack_181 = (float)CONCAT22(uStack_181._2_2_,(undefined2)uStack_181), iVar10 == 0))
  goto LAB_10007232;
  CEntity::GetMatrix(local_160);
  CEntity::GetMoveSpeedVector(&local_16c);
  game::MatrixToQuaternion(local_160,&local_17c);
  game::NormalizeQuaternion(&local_17c);
  local_1ac = local_174;
  local_1b0 = local_178;
  local_1b4 = local_17c;
  local_1a8 = local_170;
  fVar14 = (float10)game::FloatDifference(local_17c,(this->incarData).quat.W);
  if (fVar14 < (float10)1e-05) {
    fVar14 = (float10)game::FloatDifference(local_1b0,(this->incarData).quat.X);
    if (fVar14 < (float10)1e-05) {
      fVar14 = (float10)game::FloatDifference(local_1ac,(this->incarData).quat.Y);
      if (fVar14 < (float10)1e-05) {
        fVar14 = (float10)game::FloatDifference(local_1a8,(this->incarData).quat.Z);
        if (fVar14 < (float10)1e-05) {
          local_1b4 = (this->incarData).quat.W;
          local_1b0 = (this->incarData).quat.X;
          local_1ac = (this->incarData).quat.Y;
          local_1a8 = (this->incarData).quat.Z;
        }
      }
    }
  }
  local_1a0 = local_12c;
  local_1a4 = local_130;
  local_19c = local_128;
  local_194 = local_168;
  local_198 = local_16c;
  local_190 = local_164;
  fVar14 = (float10)CVehicle::GetHealth();
  local_18c = (float)fVar14;
  CPlayerPed::GetHealth();
  local_188 = FUN_100c7c84();
  CPlayerPed::GetArmour();
  local_187 = FUN_100c7c84();
  bVar4 = CPlayerPed::GetCurrentWeapon();
  local_186 = local_186 ^ (bVar4 ^ local_186) & 0x3f;
  local_183 = 0;
  iVar7 = CVehicle::GetTrailer();
  if ((iVar7 == 0) || (*(int *)(iVar7 + 0x4c) == 0)) {
LAB_100070d9:
    CVehicle::SetTrailer(0);
  }
  else {
    iVar8 = CVehicle::GetTractor();
    if (iVar8 != iVar10) goto LAB_100070d9;
    CVehicle::SetTrailer(iVar7);
    local_183 = CVehiclePool::FindIDFromGtaPtr(*(undefined4 *)(iVar7 + 0x4c));
  }
  iVar10 = CEntity::GetModelIndex();
  if (iVar10 == 0x208) {
    uStack_181 = (float)CVehicle::GetHydraThrusterAngle();
  }
  else {
    iVar10 = CEntity::GetModelIndex();
    if (iVar10 == 0x21a) {
LAB_10007150:
      fVar14 = (float10)CVehicle::GetTrainSpeed();
    }
    else {
      iVar10 = CEntity::GetModelIndex();
      if (iVar10 == 0x219) goto LAB_10007150;
      iVar10 = CEntity::GetModelIndex();
      if (iVar10 == 0x1c1) goto LAB_10007150;
      iVar10 = CVehicle::GetVehicleSubtype();
      if (iVar10 != 2) {
        iVar10 = CVehicle::GetVehicleSubtype();
        if (iVar10 != 6) {
          uStack_181 = 0.0;
          goto LAB_1000715b;
        }
      }
      fVar14 = (float10)CVehicle::GetBikeLean();
    }
    uStack_181 = (float)fVar14;
  }
LAB_1000715b:
  iVar10 = CVehicle::IsSirenOn();
  local_185 = iVar10 != 0;
  iVar10 = CVehicle::GetLandingGearState();
  local_184 = iVar10 != 0;
  iVar10 = ShouldSendSync(this,&this->incarData,&local_1bc,0x3f);
  if (iVar10 != 0) {
    local_1cc[0] = 200;
    BitStream::WriteBits(local_1cc,8,1);
    BitStream::Write(&local_1bc,0x3f);
    (**(code **)(**(int **)(g_pNetGame + 0x2c) + 0x18))(local_120,1,7,1);
    puVar11 = &local_1bc;
    pIVar13 = &this->incarData;
    for (iVar10 = 0xf; iVar10 != 0; iVar10 = iVar10 + -1) {
      uVar2 = puVar11[1];
      pIVar13->VehicleID = puVar11[0];
      pIVar13->lrAnalog = uVar2;
      puVar11 = puVar11 + 2;
      pIVar13 = (INCAR_SYNC_DATA *)&pIVar13->udAnalog;
    }
    pIVar13->VehicleID = *puVar11;
    *(char *)&pIVar13->lrAnalog = (char)puVar11[1];
  }
  if ((local_183 != 0) && (local_183 < 2000)) {
    SendTrailerData(this,local_183);
  }
  iVar10 = CVehicle::Unk_100B6C10();
  if (iVar10 == 0) {
    DVar9 = GetTickCount();
    if (DVar9 - this->lastAimSync < 0x3e9) goto LAB_10007232;
  }
  DVar9 = GetTickCount();
  this->lastAimSync = DVar9;
  SendAimSyncData(this);
LAB_10007232:
  local_4 = 0xffffffff;
  BitStream::~BitStream();
  ExceptionList = pvStack_c;
  return;
}

/* ---- 10007270 CLocalPlayer::Process  size=2137  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int __thiscall CLocalPlayer::Process(CLocalPlayer *this)

{
  char cVar1;
  uint8_t uVar2;
  uint16_t uVar3;
  ushort keys;
  SHORT SVar4;
  int iVar5;
  undefined4 uVar6;
  uint32_t uVar7;
  DWORD DVar8;
  int iVar9;
  DWORD DVar10;
  CLocalPlayer *this_00;
  uint uVar11;
  bool bVar12;
  bool bVar13;
  float10 fVar14;
  uint16_t local_8 [2];
  uint16_t local_4 [2];
  
  if (this->bIsActive != 0) {
    if (this->pPed == (void *)0x0) goto LAB_10007758;
    CSampLogo::SetText(0);
    if (((this->bIsWasted == 0) && (cVar1 = CPlayerPed::GetPedState(), cVar1 == '6')) ||
       (iVar5 = CPlayerPed::Unk_100AB580(), iVar5 != 0)) {
      if (this->bIsSpectating == 0) {
        if (this->bClassSelectionRequested == 0) goto LAB_100072e9;
      }
      else if (this->bClassSelectionRequested == 0) {
        Spawn(this);
        goto LAB_100072e9;
      }
      this->bIsActive = 0;
      this->bHasSpawnInfo = 0;
LAB_100072e9:
      this->bIsSpectating = 0;
      this->byteSpectateType = '\0';
      this->nSpectateID = 0xffffffff;
      this->bSpectateProcessed = 0;
      iVar5 = CPlayerPed::IsDancing();
      if (iVar5 != 0) {
        CPlayerPed::StopDancing();
      }
      iVar5 = CPlayerPed::IsUsingCellphone();
      if (iVar5 != 0) {
        CPlayerPed::Unk_100AD7E0(0);
      }
      iVar5 = CPlayerPed::IsPissing();
      if (iVar5 != 0) {
        CPlayerPed::StopPissing();
      }
      iVar5 = CPlayerPed::GetStuffType();
      if (iVar5 != 0) {
        CPlayerPed::Unk_100AD370();
      }
      CPlayerPed::Unk_100AD720(0);
      CPlayerPed::Unk_100ABF00(1);
      if (this->bInRCMode != 0) {
        this->bInRCMode = 0;
        (**(code **)(*(int *)this->pPed + 4))();
      }
      iVar5 = CPlayerPed::Unk_100AB5E0();
      if ((iVar5 != 0) && (iVar5 = CPlayerPed::IsAPassenger(), iVar5 == 0)) {
        SendInCarFullSyncData(this);
        uVar6 = CPlayerPed::GetGtaVehicle();
        uVar3 = CVehiclePool::FindIDFromGtaPtr(uVar6);
        this->nLastVehicle = uVar3;
      }
      CPlayerPed::Unk_100AC860();
      SendWastedNotification(this);
      this->bIsActive = 0;
      this->bIsWasted = 1;
      CGame::Unk_100A0DF0(0);
      return 1;
    }
    keys = CPlayerPed::GetKeys(local_8,local_4);
    DrawCameraTargetLabels();
    iVar5 = CPlayerPed::IsDancing();
    if (iVar5 != 0) {
      CGame::Unk_100A1680(0);
      CPlayerPed::Unk_100AF820();
      iVar5 = game::GetPadState();
      if (*(short *)(iVar5 + 0x1e) != 0) {
        CPlayerPed::StopDancing();
      }
    }
    iVar5 = CPlayerPed::IsCuffed();
    if (iVar5 != 0) {
      CPlayerPed::Unk_100AC690();
    }
    iVar5 = CPlayerPed::IsCarrying();
    if (iVar5 != 0) {
      CPlayerPed::Unk_100AC600();
    }
    iVar5 = CPlayerPed::HasHandsUp();
    if ((iVar5 != 0) && (iVar5 = game::GetPadState(), *(short *)(iVar5 + 0x1e) != 0)) {
      CPlayerPed::Unk_100ABF00(1);
    }
    iVar5 = CPlayerPed::IsPissing();
    if (((iVar5 != 0) && (iVar5 = game::GetPadState(), *(short *)(iVar5 + 0x1e) != 0)) ||
       ((iVar5 = CPlayerPed::IsPissing(), iVar5 != 0 &&
        (iVar5 = CPlayerPed::Unk_100AB5E0(), iVar5 != 0)))) {
      CPlayerPed::StopPissing();
    }
    iVar5 = CPlayerPed::GetStuffType();
    if (iVar5 != 0) {
      iVar5 = game::GetPadState();
      if ((*(short *)(iVar5 + 0x1e) == 0) && (iVar5 = CPlayerPed::Unk_100AB5E0(), iVar5 == 0)) {
        CPlayerPed::Unk_100AD410();
      }
      else {
        CPlayerPed::Unk_100AD370();
      }
    }
    CPlayerPed::Unk_100AD560();
    iVar5 = CPlayerPed::Unk_100AB5E0();
    if ((iVar5 != 0) && (iVar5 = CPlayerPed::IsDancing(), iVar5 != 0)) {
      CPlayerPed::StopDancing();
    }
    CPlayerPed::Unk_100ADC90();
    uVar7 = CPlayerPed::GetAnimation();
    if (uVar7 == 0) {
      if ((this->dwAnimation != 0) && (this->bUnk104 != 0)) {
        this->dwAnimation = 0;
      }
    }
    else {
      this->dwAnimation = uVar7;
      this->bUnk104 = 0;
    }
    DVar8 = GetTickCount();
    if (((g_dwCameraRestoreTick != -1) && (5000 < DVar8 - g_dwCameraRestoreTick)) &&
       (iVar5 = CPlayerPed::Unk_100AB5E0(), iVar5 == 0)) {
      CCamera::Unk_1009D030();
      g_dwCameraRestoreTick = -1;
    }
    if (this->nZoneNamesTick <= (int)DVar8) {
      CGame::Unk_100A0DF0(*(undefined1 *)(*(int *)(g_pNetGame + 0x3d5) + 0x21));
    }
    CGame::Unk_100A17F0();
    if (1000 < DVar8 - this->lastStatsUpdate) {
      SendStatsUpdate(this);
      this->lastStatsUpdate = DVar8;
    }
    SendWeaponsUpdate(this);
    uVar2 = CGame::Unk_100A07B0();
    if (uVar2 != this->byteCurrentInterior) {
      SetInterior(uVar2);
    }
    ProcessCameraTarget();
    if (this->bIsSpectating == 0) {
      cVar1 = CPlayerPed::GetPedState();
      if ((cVar1 == '2') && (iVar5 = CPlayerPed::IsAPassenger(), iVar5 == 0)) {
        CPlayerPed::Unk_100AB880();
        ProcessHeadTracking();
        CheckWorldBoundsInCar();
        if (1000 < DVar8 - this->lastAimSync) {
          this->lastAimSync = DVar8;
          SendAimSyncData(this);
        }
        if (*(int *)(*(int *)(g_pNetGame + 0x3de) + 0xc) != 0) {
          uVar6 = CPlayerPed::GetGtaVehicle();
          uVar3 = CVehiclePool::FindIDFromGtaPtr(uVar6);
          this->nCurrentVehicle = uVar3;
        }
        uVar3 = this->nCurrentVehicle;
        iVar5 = CVehiclePool::GetAt(uVar3);
        UpdateVehicleDamage(uVar3);
        if (iVar5 == 0) {
LAB_100076d6:
          if (this->bInRCMode != 0) goto LAB_100076e0;
        }
        else {
          if (this->bInRCMode == 0) {
            iVar9 = CVehicle::Unk_100B7570();
            if (iVar9 != 0) {
              (**(code **)(*(int *)this->pPed + 8))();
              this->bInRCMode = 1;
            }
            goto LAB_100076d6;
          }
LAB_100076e0:
          if (iVar5 == 0) {
            CPlayerPed::SetHealth(0);
            CPlayerPed::Unk_100AF740();
          }
          if (((this->bInRCMode != 0) && (iVar5 != 0)) &&
             (fVar14 = (float10)CVehicle::GetHealth(), (float10)0.0 == fVar14)) {
            CPlayerPed::SetHealth(0);
            CPlayerPed::Unk_100AF740();
          }
        }
        uVar7 = GetIncarSendRate(this);
        if (uVar7 < DVar8 - this->lastUpdateTick) {
          DVar8 = GetTickCount();
          this->lastUpdateTick = DVar8;
          SendInCarFullSyncData(this);
        }
        this->bPassengerDriveBy = 0;
      }
      else {
        cVar1 = CPlayerPed::GetPedState();
        if ((cVar1 == '\x01') || (cVar1 = CPlayerPed::GetPedState(), cVar1 == '\f')) {
          ProcessSurfing();
          ProcessHeadTracking();
          if (this->bInRCMode != 0) {
            this->bInRCMode = 0;
            (**(code **)(*(int *)this->pPed + 4))();
          }
          ProcessEnterNearestVehicle();
          CheckWorldBounds();
          if (this->nCurrentVehicle != 0xffff) {
            this->nLastVehicle = this->nCurrentVehicle;
            this->nCurrentVehicle = 0xffff;
          }
          iVar5 = HaveKeysChanged(this,keys,local_4[0],local_8[0]);
          if ((iVar5 != 0) ||
             (uVar7 = GetOnfootSendRate(this_00), uVar7 < DVar8 - this->lastUpdateTick)) {
            DVar10 = GetTickCount();
            this->lastUpdateTick = DVar10;
            SendOnFootFullSyncData(this);
          }
          if ((keys & 0x84) == 0) {
            uVar11 = DVar8 - this->lastAimSync;
            bVar12 = uVar11 < 1000;
            bVar13 = uVar11 == 1000;
          }
          else if (g_nUnk10118970 == 2) {
            uVar11 = DVar8 - this->lastAimSync;
            bVar12 = uVar11 < g_nFiringSendRate;
            bVar13 = uVar11 == g_nFiringSendRate;
          }
          else {
            uVar11 = DVar8 - this->lastAimSync;
            bVar12 = uVar11 < 100;
            bVar13 = uVar11 == 100;
          }
          if (!bVar12 && !bVar13) {
            this->lastAimSync = DVar8;
            SendAimSyncData(this);
          }
          this->bPassengerDriveBy = 0;
        }
        else {
          cVar1 = CPlayerPed::GetPedState();
          if ((cVar1 == '2') && (iVar5 = CPlayerPed::IsAPassenger(), iVar5 != 0)) {
            ProcessHeadTracking();
            if (this->bInRCMode != 0) {
              this->bInRCMode = 0;
              (**(code **)(*(int *)this->pPed + 4))();
            }
            iVar5 = game::GetPadState();
            CPlayerPed::GetCurrentWeapon();
            if (this->bPassengerDriveBy == 0) {
              if ((*(short *)(iVar5 + 0x24) != 0) &&
                 (iVar5 = CPlayerPed::Unk_100AC700(), iVar5 != 0)) {
                this->bPassengerDriveBy = 1;
              }
            }
            else {
              cVar1 = CPlayerPed::GetCurrentWeapon();
              if (((cVar1 == '\0') || (iVar5 = CPlayerPed::Unk_100AB8D0(), iVar5 == 0)) &&
                 (this->bPassengerDriveBy != 0)) {
                CPlayerPed::Unk_100AC7F0();
                this->bPassengerDriveBy = 0;
              }
            }
            uVar7 = GetIncarSendRate(this);
            if (uVar7 < DVar8 - this->lastUpdateTick) {
              DVar8 = GetTickCount();
              this->lastUpdateTick = DVar8;
              SendPassengerFullSyncData(this);
            }
          }
        }
      }
    }
    else {
      ProcessSpectating();
      this->bPassengerDriveBy = 0;
    }
LAB_10007758:
    if (this->bIsActive != 0) goto LAB_1000777e;
  }
  if ((this->pPed != (void *)0x0) && (iVar5 = CPlayerPed::GetDrunkLevel(), 0 < iVar5)) {
    CPlayerPed::Unk_100AD720(0);
    CPlayerPed::Unk_100AD560();
  }
LAB_1000777e:
  if ((this->bIsSpectating != 0) && (this->bIsActive == 0)) {
    if (this->bClassSelectionActive == 1) {
      this->bClassSelectionActive = 0;
      if (g_pClassSelectionDialog != 0) {
        *(undefined1 *)(g_pClassSelectionDialog + 0x13) = 0;
      }
      CGame::Unk_1009FFE0(0,0);
    }
    ProcessSpectating();
    return 1;
  }
  if ((this->bClassSelectionRequested == 0) && (SVar4 = GetAsyncKeyState(0x73), SVar4 != 0)) {
    this->bClassSelectionRequested = 1;
    CChat::AddDebugMessage(g_pChat,"Returning to class selection after next death");
  }
  if (((this->bIsWasted == 0) || (cVar1 = CPlayerPed::GetPedState(), cVar1 == '7')) ||
     (cVar1 = CPlayerPed::GetPedState(), cVar1 == '6')) {
    cVar1 = CPlayerPed::GetPedState();
    if (((cVar1 != '7') && (cVar1 = CPlayerPed::GetPedState(), cVar1 != '6')) &&
       ((*(int *)(g_pNetGame + 0x3cd) == 5 && ((this->bIsActive == 0 && (this->bIsSpectating == 0)))
        ))) {
      ProcessClassSelection(this);
    }
  }
  else {
    iVar5 = CPlayerPed::Unk_100AE5A0();
    if (iVar5 != 0) {
      CPlayerPed::Unk_100B0220();
    }
    iVar5 = CPlayerPed::IsCuffed();
    if (iVar5 != 0) {
      CPlayerPed::Unk_100AC670(0);
    }
    if (((this->bClassAccepted == 0) || (this->bClassSelectionRequested != 0)) ||
       (*(int *)(g_pNetGame + 0x3cd) != 5)) {
      this->bIsWasted = 0;
      ReturnToClassSelection(this);
      this->bClassSelectionRequested = 0;
      return 1;
    }
    fVar14 = (float10)CPlayerPed::GetHealth();
    if ((float10)0.0 < fVar14) {
      Spawn(this);
      return 1;
    }
  }
  return 1;
}

