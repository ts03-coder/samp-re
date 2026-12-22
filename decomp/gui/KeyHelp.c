/*
 * Module: gui/KeyHelp (own)
 * Range: 0x1006B3B0-0x1006C550
 * Notes: "SA-MP Keys:"
 * Functions: 17
 */

/* ---- 1006b3b0 CKeyHelp::Construct  size=11  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CKeyHelp::Construct(undefined4 param_1)

{
  undefined4 *in_ECX;
  
  *in_ECX = param_1;
  return;
}

/* ---- 1006b3c0 CKeyHelp::Show  size=45  callers=1  [reversed] ----
 * strings: '{BB9999}F1\t{BBBBBB}Display this help dialog\n{BB9999}Tab\t{BBBBBB}Display the ; 'SA-MP Keys:'
 */
/* samp-re: reversed */

void CKeyHelp::Show(void)

{
  if (*(int *)(g_pDialog + 0x28) == 0) {
    CDialog::Show(1,0,"SA-MP Keys:",
                  "{BB9999}F1\t{BBBBBB}Display this help dialog\n{BB9999}Tab\t{BBBBBB}Display the scoreboard\n{BB9999}F4\t{BBBBBB}Allows you to change class next time you respawn\n{BB9999}F5\t{BBBBBB}Show bandwidth statistics\n{BB9999}F7\t{BBBBBB}Toggle the chat box\n{BB9999}F8\t{BBBBBB}Take a screenshot\n{BB9999}F9\t{BBBBBB}Toggle the deathwindow\n{BB9999}T/F6\t{BBBBBB}Allows you to enter a chat message\n{BB9999}G\t{BBBBBB}Enter vehicle as passenger\n"
                  ,&DAT_100ea5bc,&DAT_100e59c9,0);
  }
  return;
}

/* ---- 1006b440 CLabelRenderer::Construct  size=25  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CLabelRenderer::Construct(undefined4 param_1)

{
  undefined4 *in_ECX;
  
  *in_ECX = param_1;
  dx::CreateSprite(param_1,in_ECX + 1);
  return;
}

/* ---- 1006b460 FUN_1006b460  size=28  callers=0  [todo] ----
 */
void FUN_1006b460(void)

{
  int in_ECX;
  
  if (*(void **)(in_ECX + 4) != (void *)0x0) {
    crt::Delete(*(void **)(in_ECX + 4));
    *(undefined4 *)(in_ECX + 4) = 0;
  }
  return;
}

/* ---- 1006b480 CLabelRenderer::OnLostDevice  size=14  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CLabelRenderer::OnLostDevice(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 4);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 0x30))(piVar1);
  }
  return;
}

/* ---- 1006b490 CLabelRenderer::OnResetDevice  size=14  callers=1  [reversed] ----
 */
/* samp-re: reversed */

void CLabelRenderer::OnResetDevice(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 4);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 0x34))(piVar1);
  }
  return;
}

/* ---- 1006b4a0 CLabelRenderer::IsPosVisible  size=96  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CLabelRenderer::IsPosVisible(float param_1,float param_2,float param_3)

{
  int iVar1;
  
  iVar1 = game::GetLocalCameraAim();
  if (iVar1 != 0) {
    iVar1 = game::ScriptCommand(&DAT_100ea5c0,(double)param_1,(double)param_2,(double)param_3,
                                (double)*(float *)(iVar1 + 0xc),(double)*(float *)(iVar1 + 0x10),
                                (double)*(float *)(iVar1 + 0x14),1,0,0,1,0);
    if (iVar1 != 0) {
      return 1;
    }
  }
  return 0;
}

/* ---- 1006b500 CLabelRenderer::Begin  size=16  callers=8  [reversed] ----
 */
/* samp-re: reversed */

void CLabelRenderer::Begin(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 4);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 0x20))(piVar1,0x10);
  }
  return;
}

/* ---- 1006b510 CLabelRenderer::End  size=14  callers=8  [reversed] ----
 */
/* samp-re: reversed */

void CLabelRenderer::End(void)

{
  int *piVar1;
  int in_ECX;
  
  piVar1 = *(int **)(in_ECX + 4);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 0x2c))(piVar1);
  }
  return;
}

/* ---- 1006b520 CLabelRenderer::Draw  size=351  callers=8  [reversed] ----
 */
/* samp-re: reversed */

void CLabelRenderer::Draw(undefined4 *param_1)

{
  int iVar1;
  int iVar2;
  int *in_ECX;
  char in_stack_00000014;
  undefined4 *puVar3;
  undefined1 auStack_60 [8];
  undefined1 local_58 [16];
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  if (*in_ECX != 0) {
    if ((in_stack_00000014 != '\0') &&
       (iVar1 = IsPosVisible(*param_1,param_1[1],param_1[2]), iVar1 == 0)) {
      return;
    }
    (**(code **)(*(int *)*in_ECX + 0xc0))((int *)*in_ECX,local_58);
    puVar3 = &uStack_48;
    uStack_10 = 0;
    uStack_14 = 0;
    uStack_18 = 0;
    uStack_1c = 0;
    uStack_24 = 0;
    uStack_28 = 0;
    uStack_2c = 0;
    uStack_30 = 0;
    uStack_38 = 0;
    uStack_3c = 0;
    uStack_40 = 0;
    uStack_44 = 0;
    uStack_c = 0x3f800000;
    uStack_20 = 0x3f800000;
    uStack_34 = 0x3f800000;
    uStack_48 = 0x3f800000;
    Vec3Project(&stack0xffffff94,param_1,auStack_60,&DAT_10140b00,&DAT_10140ac0);
    if ((float)puVar3 <= 1.0) {
      iVar1 = FUN_100c7c84();
      iVar2 = FUN_100c7c84();
      CFonts::RenderSmallText
                (in_ECX[1],uStack_18,iVar1,iVar2,iVar1 + 1,iVar2 + 1,0x101,uStack_14,uStack_10);
    }
  }
  return;
}

/* ---- 1006b6d0 CSnapshot::Init  size=333  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4 CSnapshot::Init(void)

{
  int iVar1;
  int *in_ECX;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  iVar1 = rw::Unk_100B1270(2);
  in_ECX[2] = iVar1;
  if (iVar1 != 0) {
    local_10 = 0x3f800000;
    local_c = 0x3f800000;
    local_8 = 0x3f800000;
    local_4 = 0x3f800000;
    rw::Unk_100B12E0(iVar1,&local_10);
    iVar1 = rw::RasterCreate(0x100,0x100,0,0x505);
    in_ECX[4] = iVar1;
    iVar1 = rw::RasterCreate(0x100,0x100,0,1);
    in_ECX[5] = iVar1;
    iVar1 = rw::Unk_100B0FA0();
    *in_ECX = iVar1;
    iVar1 = rw::Unk_100B0F00();
    in_ECX[1] = iVar1;
    local_1c = 0;
    local_18 = 0;
    local_14 = 0x42480000;
    rw::Unk_100B1460(iVar1,&local_1c,1);
    rw::Unk_100B1490(in_ECX[1],0,0x42b40000);
    if ((((*in_ECX != 0) && (in_ECX[1] != 0)) && (in_ECX[4] != 0)) && (in_ECX[5] != 0)) {
      rw::Unk_100B1120(*in_ECX,in_ECX[4],in_ECX[5]);
      rw::Unk_100B10F0(*in_ECX,in_ECX[1]);
      rw::Unk_100B11F0(*in_ECX,0x43960000,0x3c23d70a);
      local_24 = 0x3f000000;
      local_20 = 0x3f000000;
      rw::Unk_100B1240(*in_ECX,&local_24);
      rw::Unk_100B1430(*in_ECX,1);
      rw::Unk_100B1020(*in_ECX);
      iVar1 = rw::TextureCreate(in_ECX[4]);
      in_ECX[3] = iVar1;
      return 1;
    }
  }
  return 0;
}

/* ---- 1006b820 FUN_1006b820  size=423  callers=0  [todo] ----
 */
void FUN_1006b820(void)

{
  int iVar1;
  void *pvVar2;
  int *piVar3;
  int *in_ECX;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 auStackY_b0 [3];
  undefined4 auStack_4c [16];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e419b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  iVar1 = CGame::Unk_100A0220();
  if ((iVar1 != 0) && (*in_ECX != 0)) {
    rw::Unk_100B13B0();
    rw::Unk_100B1060();
    rw::Unk_100B1090();
    rw::Unk_100B1330();
    game::RwRenderStateSet();
    game::RwRenderStateSet();
    game::RwRenderStateSet();
    auStackY_b0[2] = 0x1006b8c9;
    pvVar2 = crt::New(0x119c);
    local_4 = 0;
    if (pvVar2 == (void *)0x0) {
      piVar3 = (int *)0x0;
    }
    else {
      piVar3 = (int *)CObject::CObject();
    }
    local_4 = 0xffffffff;
    (**(code **)(*piVar3 + 4))();
    CEntity::Teleport();
    CEntity::GetMatrix();
    game::RotateMatrixAxis();
    game::RotateMatrixAxis();
    puVar4 = auStack_4c;
    puVar5 = auStackY_b0;
    for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar5 = *puVar4;
      puVar4 = puVar4 + 1;
      puVar5 = puVar5 + 1;
    }
    CEntity::Unk_1009F5F0();
    CEntity::SetModelIndex();
    CEntity::DestroyRwObject();
    (**(code **)*piVar3)();
    rw::Unk_100B10C0();
    rw::Unk_100B1370();
  }
  ExceptionList = local_c;
  return;
}

/* ---- 1006b9d0 CSnapshot::CreatePedSnapshot  size=634  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int CSnapshot::CreatePedSnapshot(undefined4 param_1,undefined4 param_2,float *param_3)

{
  short sVar1;
  int iVar2;
  int iVar3;
  void *pvVar4;
  undefined4 *in_ECX;
  int *piVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 auStack_a8 [10];
  undefined4 local_4c [15];
  void *pvStack_10;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e41bb;
  local_c = ExceptionList;
  piVar5 = (int *)0x0;
  ExceptionList = &local_c;
  iVar2 = rw::RasterCreate();
  iVar3 = rw::TextureCreate();
  auStack_a8[9] = 0x1006ba21;
  pvVar4 = crt::New(0x32d);
  local_4 = 0;
  if (pvVar4 != (void *)0x0) {
    auStack_a8[9] = 0x1006ba41;
    piVar5 = (int *)CPlayerPed::ConstructRemote();
  }
  local_4 = 0xffffffff;
  if (((iVar2 != 0) && (iVar3 != 0)) && (piVar5 != (int *)0x0)) {
    CEntity::Teleport();
    CPlayerPed::SetModelIndex();
    CEntity::SetVisible();
    CEntity::SetUsesCollision();
    puVar6 = local_4c;
    for (iVar3 = 0x10; iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar6 = 0;
      puVar6 = puVar6 + 1;
    }
    CEntity::GetMatrix();
    if (*param_3 != 0.0) {
      game::RotateMatrixAxis();
    }
    if (param_3[1] != 0.0) {
      game::RotateMatrixAxis();
    }
    if (param_3[2] != 0.0) {
      game::RotateMatrixAxis();
    }
    puVar6 = local_4c;
    puVar7 = auStack_a8;
    for (iVar3 = 0x10; iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar7 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar7 = puVar7 + 1;
    }
    CEntity::Unk_1009F5F0();
    rw::Unk_100B1120();
    rw::Unk_100B13B0();
    auStack_a8[9] = *in_ECX;
    auStack_a8[8] = 0x1006bb84;
    rw::Unk_100B1060();
    auStack_a8[8] = *in_ECX;
    auStack_a8[7] = 0x1006bb8d;
    rw::Unk_100B1090();
    auStack_a8[7] = in_ECX[2];
    auStack_a8[6] = 0x1006bb96;
    rw::Unk_100B1330();
    auStack_a8[6] = 1;
    auStack_a8[5] = 6;
    auStack_a8[4] = 0x1006bb9f;
    game::RwRenderStateSet();
    auStack_a8[4] = 1;
    auStack_a8[3] = 8;
    auStack_a8[2] = 0x1006bba8;
    game::RwRenderStateSet();
    auStack_a8[2] = 2;
    auStack_a8[1] = 7;
    auStack_a8[0] = 0x1006bbb1;
    game::RwRenderStateSet();
    auStack_a8[0] = 0;
    game::RwRenderStateSet(0xe);
    (**(code **)(*piVar5 + 4))();
    CPlayerPed::Unk_100ADCA0();
    CEntity::DestroyRwObject();
    rw::Unk_100B10C0();
    rw::Unk_100B1370();
    (**(code **)(*piVar5 + 8))();
    (**(code **)*piVar5)();
    sVar1 = game::GetModelRefCount();
    if (sVar1 == 0) {
      CGame::ReleaseModel();
    }
    ExceptionList = pvStack_10;
    return iVar2;
  }
  ExceptionList = local_c;
  return 0;
}

/* ---- 1006bc50 CSnapshot::CreateVehicleSnapshot  size=686  callers=1  [reversed] ----
 */
/* samp-re: reversed */

undefined4
CSnapshot::CreateVehicleSnapshot
          (float param_1,undefined4 param_2,float *param_3,float param_4,int param_5,int param_6)

{
  float *pfVar1;
  int iVar2;
  int iVar3;
  void *pvVar4;
  undefined4 *in_ECX;
  undefined4 unaff_EBX;
  int *piVar5;
  undefined4 *puVar6;
  int *piVar7;
  float10 fVar8;
  int aiStack_a4 [10];
  undefined1 *puStack_7c;
  int iStack_78;
  undefined4 uStack_74;
  undefined4 *puStack_70;
  float fStack_6c;
  undefined4 local_4c [15];
  void *pvStack_10;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e41db;
  local_c = ExceptionList;
  piVar5 = (int *)0x0;
  fStack_6c = 0.0;
  puStack_70 = (undefined4 *)0x100;
  uStack_74 = 0x100;
  iStack_78 = 0x1006bc85;
  ExceptionList = &local_c;
  iVar2 = rw::RasterCreate();
  puStack_7c = (undefined1 *)0x1006bc91;
  iStack_78 = iVar2;
  iVar3 = rw::TextureCreate();
  if (param_1 == 7.9874e-43) {
    param_1 = 7.53899e-43;
  }
  else if (param_1 == 7.97339e-43) {
    param_1 = 7.52497e-43;
  }
  fStack_6c = 2.6572254e-29;
  pvVar4 = crt::New(0xb8);
  local_4 = 0;
  if (pvVar4 != (void *)0x0) {
    fStack_6c = 0.0;
    puStack_70 = (undefined4 *)0x0;
    uStack_74 = 0x42480000;
    iStack_78 = 0;
    puStack_7c = (undefined1 *)0x0;
    aiStack_a4[8] = 0x1006bce3;
    aiStack_a4[9] = (int)param_1;
    piVar5 = (int *)CVehicle::Construct();
  }
  local_4 = 0xffffffff;
  if (((iVar2 != 0) && (iVar3 != 0)) && (piVar5 != (int *)0x0)) {
    fStack_6c = 2.6572495e-29;
    CEntity::SetVisible();
    fStack_6c = 2.6572522e-29;
    CEntity::SetUsesCollision();
    fStack_6c = 2.657254e-29;
    fVar8 = (float10)game::GetModelColRadius();
    fVar8 = ((float10)-1.0 - (fVar8 + fVar8)) * (float10)param_4;
    iVar3 = CVehicle::GetVehicleSubtype();
    if (iVar3 == 4) {
      fStack_6c = 2.657265e-29;
      fVar8 = (float10)game::GetModelColRadius();
      fVar8 = (float10)-5.5 - fVar8 * (float10)2.5;
    }
    param_1 = (float)fVar8;
    fStack_6c = param_1;
    puStack_70 = (undefined4 *)0x0;
    uStack_74 = 0x1006bd6c;
    CEntity::Teleport();
    if ((param_5 != -1) && (param_6 != -1)) {
      fStack_6c = (float)param_5;
      puStack_70 = (undefined4 *)0x1006bd87;
      CVehicle::SetColor();
    }
    puVar6 = local_4c;
    for (iVar3 = 0x10; iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar6 = 0;
      puVar6 = puVar6 + 1;
    }
    fStack_6c = 2.6572922e-29;
    CEntity::GetMatrix();
    pfVar1 = param_3;
    if (*param_3 != 0.0) {
      puStack_70 = local_4c;
      fStack_6c = 0.0;
      uStack_74 = 0x1006bdc4;
      game::RotateMatrixAxis();
    }
    if (pfVar1[1] != 0.0) {
      puStack_70 = local_4c;
      fStack_6c = 1.4013e-45;
      uStack_74 = 0x1006bde9;
      game::RotateMatrixAxis();
    }
    if (pfVar1[2] != 0.0) {
      puStack_70 = local_4c;
      fStack_6c = 2.8026e-45;
      uStack_74 = 0x1006be0e;
      game::RotateMatrixAxis();
    }
    puVar6 = local_4c;
    piVar7 = aiStack_a4;
    for (iVar3 = 0x10; iVar3 != 0; iVar3 = iVar3 + -1) {
      *piVar7 = *puVar6;
      puVar6 = puVar6 + 1;
      piVar7 = piVar7 + 1;
    }
    CEntity::Unk_1009F5F0();
    puStack_70 = (undefined4 *)*in_ECX;
    uStack_74 = 0x1006be3a;
    fStack_6c = (float)iVar2;
    rw::Unk_100B1120();
    uStack_74 = *in_ECX;
    iStack_78 = 0x1006be43;
    rw::Unk_100B13B0();
    aiStack_a4[9] = *in_ECX;
    iStack_78 = 3;
    puStack_7c = (undefined1 *)&param_2;
    aiStack_a4[8] = 0x1006be56;
    rw::Unk_100B1060();
    aiStack_a4[8] = *in_ECX;
    aiStack_a4[7] = 0x1006be5f;
    rw::Unk_100B1090();
    aiStack_a4[7] = in_ECX[2];
    aiStack_a4[6] = 0x1006be68;
    rw::Unk_100B1330();
    aiStack_a4[6] = 1;
    aiStack_a4[5] = 6;
    aiStack_a4[4] = 0x1006be71;
    game::RwRenderStateSet();
    aiStack_a4[4] = 1;
    aiStack_a4[3] = 8;
    aiStack_a4[2] = 0x1006be7a;
    game::RwRenderStateSet();
    aiStack_a4[2] = 2;
    aiStack_a4[1] = 7;
    aiStack_a4[0] = 0x1006be83;
    game::RwRenderStateSet();
    aiStack_a4[0] = 0;
    game::RwRenderStateSet(0xe);
    (**(code **)(*piVar5 + 4))();
    DAT_1026e928 = 1;
    CEntity::DestroyRwObject();
    DAT_1026e928 = 0;
    fStack_6c = 2.657377e-29;
    rw::Unk_100B10C0();
    fStack_6c = (float)in_ECX[2];
    puStack_70 = (undefined4 *)0x1006bec3;
    rw::Unk_100B1370();
    fStack_6c = 2.657383e-29;
    (**(code **)*piVar5)();
    ExceptionList = pvStack_10;
    return unaff_EBX;
  }
  ExceptionList = local_c;
  return 0;
}

/* ---- 1006bf00 FUN_1006bf00  size=826  callers=0  [todo] ----
 */
int FUN_1006bf00(int param_1,undefined4 param_2,float *param_3,float param_4)

{
  float *pfVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  void *pvVar5;
  undefined4 *in_ECX;
  undefined4 *puVar6;
  undefined4 *puVar7;
  int iVar8;
  int *piVar9;
  float10 fVar10;
  int aiStack_c0 [10];
  undefined1 *local_98;
  int local_94;
  undefined4 uStack_90;
  undefined4 *local_8c;
  float fStack_88;
  float local_58;
  undefined4 local_4c [15];
  void *pvStack_10;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_100e41fb;
  local_c = ExceptionList;
  puVar6 = (undefined4 *)0x0;
  fStack_88 = 0.0;
  local_8c = (undefined4 *)0x100;
  uStack_90 = 0x100;
  local_94 = 0x1006bf4d;
  ExceptionList = &local_c;
  iVar3 = rw::RasterCreate();
  local_98 = (undefined1 *)0x1006bf59;
  local_94 = iVar3;
  iVar4 = rw::TextureCreate();
  if ((iVar3 == 0) || (iVar4 == 0)) {
    ExceptionList = local_c;
    return 0;
  }
  if ((((param_1 == 0x55d) || (param_1 == 0xc2e)) || (param_1 == 0xde0)) || (param_1 == 0xde1)) {
    param_1 = 0x48c7;
  }
  fStack_88 = 2.6574526e-29;
  pvVar5 = crt::New(0x119c);
  local_4 = 0;
  if (pvVar5 != (void *)0x0) {
    fStack_88 = 0.0;
    local_8c = (undefined4 *)0x0;
    uStack_90 = 0;
    aiStack_c0[9] = 0;
    aiStack_c0[8] = 0x42480000;
    local_98 = (undefined1 *)0x0;
    aiStack_c0[7] = 0;
    aiStack_c0[6] = 0;
    local_94 = 0;
    aiStack_c0[4] = 0x1006bff0;
    aiStack_c0[5] = param_1;
    puVar6 = (undefined4 *)CObject::CObject();
  }
  local_4 = 0xffffffff;
  if ((puVar6 == (undefined4 *)0x0) || (puVar6[0x10] == 0)) {
    ExceptionList = local_c;
    return iVar4;
  }
  fStack_88 = 2.657481e-29;
  fVar10 = (float10)game::GetModelColRadius();
  puVar7 = local_4c;
  for (iVar4 = 0x10; iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar7 = 0;
    puVar7 = puVar7 + 1;
  }
  param_4 = (float)(((float10)-0.1 - fVar10 * (float10)2.25) * (float10)param_4);
  fStack_88 = 2.657497e-29;
  CEntity::GetMatrix();
  pfVar1 = param_3;
  if (param_1 != 0x48c7) {
    if (*param_3 != 0.0) {
      local_8c = local_4c;
      fStack_88 = 0.0;
      uStack_90 = 0x1006c07f;
      game::RotateMatrixAxis();
    }
    if (pfVar1[1] != 0.0) {
      local_8c = local_4c;
      fStack_88 = 1.4013e-45;
      uStack_90 = 0x1006c0a4;
      game::RotateMatrixAxis();
    }
    if (pfVar1[2] == 0.0) goto LAB_1006c0cc;
  }
  local_8c = local_4c;
  fStack_88 = 2.8026e-45;
  uStack_90 = 0x1006c0c9;
  game::RotateMatrixAxis();
LAB_1006c0cc:
  puVar7 = local_4c;
  piVar9 = aiStack_c0;
  for (iVar4 = 0x10; iVar4 != 0; iVar4 = iVar4 + -1) {
    *piVar9 = *puVar7;
    puVar7 = puVar7 + 1;
    piVar9 = piVar9 + 1;
  }
  CEntity::Unk_1009F5F0();
  fStack_88 = 2.657547e-29;
  CEntity::Unk_1009E7E0();
  fStack_88 = param_4;
  local_8c = (undefined4 *)-local_58;
  uStack_90 = 0x1006c11c;
  CEntity::Teleport();
  iVar8 = 0;
  iVar4 = CEntity::GetRwObject();
  if (iVar4 == 0) {
    fStack_88 = 2.657569e-29;
    iVar8 = CEntity::SetModelIndex();
  }
  local_8c = (undefined4 *)*in_ECX;
  uStack_90 = 0x1006c14c;
  fStack_88 = (float)iVar3;
  rw::Unk_100B1120();
  uStack_90 = *in_ECX;
  local_94 = 0x1006c155;
  rw::Unk_100B13B0();
  aiStack_c0[9] = *in_ECX;
  local_94 = 3;
  local_98 = (undefined1 *)&param_2;
  aiStack_c0[8] = 0x1006c168;
  rw::Unk_100B1060();
  aiStack_c0[8] = *in_ECX;
  aiStack_c0[7] = 0x1006c171;
  rw::Unk_100B1090();
  aiStack_c0[7] = in_ECX[2];
  aiStack_c0[6] = 0x1006c17a;
  rw::Unk_100B1330();
  aiStack_c0[6] = 1;
  aiStack_c0[5] = 6;
  aiStack_c0[4] = 0x1006c183;
  game::RwRenderStateSet();
  aiStack_c0[4] = 1;
  aiStack_c0[3] = 8;
  aiStack_c0[2] = 0x1006c18c;
  game::RwRenderStateSet();
  aiStack_c0[2] = 2;
  aiStack_c0[1] = 7;
  aiStack_c0[0] = 0x1006c195;
  game::RwRenderStateSet();
  aiStack_c0[0] = 0;
  game::RwRenderStateSet(0xe);
  iVar4 = CEntity::GetRwObject();
  if (iVar4 != 0) {
    CEntity::DestroyRwObject();
  }
  fStack_88 = 2.657608e-29;
  game::GetModelInfo();
  fStack_88 = 2.6576106e-29;
  rw::Unk_100B10C0();
  fStack_88 = (float)in_ECX[2];
  local_8c = (undefined4 *)0x1006c1cb;
  rw::Unk_100B1370();
  fStack_88 = 2.6576166e-29;
  (**(code **)*puVar6)();
  if (iVar8 != 0) {
    fStack_88 = (float)param_1;
    local_8c = (undefined4 *)0x1006c1e0;
    sVar2 = game::GetModelRefCount();
    if (sVar2 == 0) {
      fStack_88 = 0.0;
      local_8c = (undefined4 *)param_1;
      uStack_90 = 0x1006c1f3;
      CGame::ReleaseModel();
    }
  }
  ExceptionList = pvStack_10;
  return iVar3;
}

/* ---- 1006c240 CSnapshot::CreateObjectSnapshot  size=694  callers=1  [reversed] ----
 */
/* samp-re: reversed */

int CSnapshot::CreateObjectSnapshot(int param_1,undefined4 param_2,float *param_3,float param_4)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 *in_ECX;
  float10 fVar7;
  float fVar8;
  float local_18 [4];
  float local_8;
  float local_4;
  
  iVar3 = rw::RasterCreate(0x100,0x100,0,0x505);
  iVar4 = rw::TextureCreate(iVar3);
  if ((iVar3 == 0) || (iVar4 == 0)) {
    return 0;
  }
  if ((((param_1 == 0x55d) || (param_1 == 0xc2e)) || (param_1 == 0xde0)) || (param_1 == 0xde1)) {
    param_1 = 0x48c7;
  }
  bVar2 = false;
  iVar5 = CGame::IsModelLoaded(param_1);
  if (iVar5 == 0) {
    bVar2 = true;
    CGame::RequestModel(param_1,2);
    CGame::LoadRequestedModels();
    iVar5 = CGame::IsModelLoaded(param_1);
    while (iVar5 == 0) {
      Sleep(1);
      iVar5 = CGame::IsModelLoaded(param_1);
    }
  }
  iVar5 = game::Unk_100B59C0(param_1);
  if (iVar5 == 0) {
    return iVar4;
  }
  fVar7 = (float10)game::GetModelColRadius(param_1);
  local_18[0] = 0.0;
  local_18[1] = 0.0;
  local_18[2] = 0.0;
  param_4 = (float)(((float10)-0.1 - fVar7 * (float10)2.25) * (float10)param_4);
  game::GetModelBoundCenter(param_1,local_18);
  iVar1 = *(int *)(iVar5 + 4);
  if (iVar1 != 0) {
    local_18[3] = -local_18[0];
    local_4 = 50.0 - local_18[2];
    local_8 = param_4;
    rw::Unk_100B1460(iVar1,local_18 + 3,1);
    if (param_1 == 0x48c7) {
      fVar8 = 180.0;
    }
    else {
      if (*param_3 != 0.0) {
        rw::Unk_100B1490(iVar1,0,*param_3);
      }
      if (param_3[1] != 0.0) {
        rw::Unk_100B1490(iVar1,1,param_3[1]);
      }
      if (param_3[2] == 0.0) goto LAB_1006c426;
      fVar8 = param_3[2];
    }
    rw::Unk_100B1490(iVar1,2,fVar8);
  }
LAB_1006c426:
  rw::Unk_100B1120(*in_ECX,iVar3,in_ECX[5]);
  rw::Unk_100B13B0(*in_ECX);
  rw::Unk_100B1060(*in_ECX,&param_2,3);
  rw::Unk_100B1090(*in_ECX);
  rw::Unk_100B1330(in_ECX[2]);
  game::RwRenderStateSet(6,1);
  game::RwRenderStateSet(8,1);
  game::RwRenderStateSet(7,2);
  game::RwRenderStateSet(0x1e,0);
  game::RwRenderStateSet(0x14,0);
  game::RwRenderStateSet(0xe,0);
  game::RenderRwObject(iVar5);
  uVar6 = game::GetModelInfo(param_1);
  game::Unk_100B3C90(uVar6);
  rw::Unk_100B10C0(*in_ECX);
  rw::Unk_100B1370(in_ECX[2]);
  game::DestroyRwObject(iVar5);
  if (bVar2) {
    CGame::ReleaseModel(param_1,0);
  }
  return iVar4;
}

/* ---- 1006c500 CSnapshot::DrawDebug  size=72  callers=0  [reversed] ----
 */
/* samp-re: reversed */

void CSnapshot::DrawDebug(void)

{
  int in_ECX;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  if (*(int *)(in_ECX + 0xc) != 0) {
    uStack_14 = 0xffffffff;
    uStack_10 = 0;
    uStack_4 = 0;
    uStack_8 = 0x44000000;
    uStack_c = 0x44000000;
    game::DrawSprite(*(int *)(in_ECX + 0xc),&uStack_10,&uStack_14);
  }
  return;
}

