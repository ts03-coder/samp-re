// Functions of the game layer, called by name through their original addresses.
// The call goes to the address and not straight to our function, so that hooks of other plugins
// sitting there keep working.
#pragma once
#include "GtaTypes.h"

class CObject;

namespace game::orig {
// ---- Per-player camera, aim and weapon skills; animation names; removed buildings ----
inline void SaveCameraZoomAspect() { samp::Cdecl<void>(0x1009C0B0); }
inline void RestoreCameraZoomAspect() { samp::Cdecl<void>(0x1009C0D0); }
inline void SetPlayerCameraZoomAspect(uint32_t player, float zoom, float aspect) {
    samp::Stdcall<void>(0x1009C0F0, player, zoom, aspect);
}
inline double GetAspectRatioMinusOne() { return samp::Cdecl<double>(0x1009C110); }
inline double GetCameraZoomNormalized() { return samp::Cdecl<double>(0x1009C120); }
inline void ApplyPlayerZoomAspect(uint32_t player) { samp::Stdcall<void>(0x1009C140, player); }
inline void SetPlayerCameraMode(uint32_t mode, uint32_t player) { samp::Stdcall<void>(0x1009C180, mode, player); }
inline uint8_t GetPlayerCameraMode(uint32_t player) { return samp::Stdcall<uint8_t>(0x1009C1A0, player); }
inline uint8_t GetLocalCameraMode() { return samp::Cdecl<uint8_t>(0x1009C1B0); }
inline void InitPlayerContexts() { samp::Cdecl<void>(0x1009C1C0); }
inline void SaveLocalCameraAim() { samp::Cdecl<void>(0x1009C230); }
inline void RestoreLocalCameraAim() { samp::Cdecl<void>(0x1009C250); }
inline float* GetLocalCameraAim() { return samp::Cdecl<float*>(0x1009C270); }
inline void SetCameraAim(int player, const void* aim) { samp::Stdcall<void>(0x1009C280, player, aim); }
inline void ApplyPlayerCameraAim(int player) { samp::Stdcall<void>(0x1009C2B0, player); }
inline float* GetPlayerCameraFront(uint32_t player) { return samp::Stdcall<float*>(0x1009C2E0, player); }
inline void SetPlayerWeaponSkill(int player, int skill, uint16_t level) { samp::Stdcall<void>(0x1009C300, player, skill, level); }
inline void SetLocalWeaponSkill(int skill, uint16_t level) { samp::Stdcall<void>(0x1009C330, skill, level); }
inline void SaveLocalWeaponSkills() { samp::Cdecl<void>(0x1009C420); }
inline void RestoreLocalWeaponSkills() { samp::Cdecl<void>(0x1009C4B0); }
inline void MaxLocalWeaponSkills() { samp::Cdecl<void>(0x1009C580); }
inline void ApplyPlayerWeaponSkills(int player) { samp::Stdcall<void>(0x1009C610, player); }
inline int16_t GetAnimIndex(const char* lib, const char* name) { return samp::Cdecl<int16_t>(0x1009C6E0, lib, name); }
inline const char* GetAnimName(int16_t id) { return samp::Cdecl<const char*>(0x1009C7C0, id); }
inline void InitAnimTable() { samp::Cdecl<void>(0x1009C7F0); }
inline int16_t FindAnimByValue(int v) { return samp::Cdecl<int16_t>(0x1009C8C0, v); }
inline void RemoveBuilding(int model, float x, float y, float z, float radius) { samp::Cdecl<void>(0x1009CCC0, model, x, y, z, radius); }

// ---- Debug mode ----
inline void CheckPoolIntegrity() { samp::Cdecl<void>(0x1009D1A0); }
inline void SetFlag1014FAF4() { samp::Cdecl<void>(0x1009D640); }
inline void SetDebugMode(int a, int b, int mode) { samp::Cdecl<void>(0x1009D990, a, b, mode); }
inline void ProcessDebugMode() { samp::Cdecl<void>(0x1009DD80); }
inline void LoadDebugScript(const char* path) { samp::Cdecl<void>(0x1009E2A0, path); }

// ---- Main loop ----
inline void CycleUnkCounter() { samp::Cdecl<void>(0x1009F900); }
inline void ProcessPedGuarded() { samp::Cdecl<void>(0x100A2090); }

// ---- Patches, folders, render states and other small things ----
inline uint16_t FindPlayerIdByGtaEntity(void* gta) { return samp::Cdecl<uint16_t>(0x100A33B0, gta); }
inline int IsTeammateShootingMyVehicle(uint32_t vehicle, uint32_t shooter, uint32_t unused) {
    return samp::Cdecl<int>(0x100A4B30, vehicle, shooter, unused);
}

// ---- Player colors, pads and model info ----
inline void InstallGtaCallPatches() { samp::Cdecl<void>(0x100A68D0); }
inline void InstallVehicleFriendlyFirePatch() { samp::Cdecl<void>(0x100A6A80); }
inline void SetPlayerColor(uint32_t id, uint32_t color) { samp::Stdcall<void>(0x100A6AD0, id, color); }
inline uint32_t GetPlayerColor(uint32_t id) { return samp::Stdcall<uint32_t>(0x100A6AF0, id); }
inline void ResetPlayerColors() { samp::Cdecl<void>(0x100A6B40); }
inline void SetPad(int slot, const void* src) { samp::Cdecl<void>(0x100A6C00, slot, src); }
inline CPadGta* GetPadState() { return samp::Cdecl<CPadGta*>(0x100A6C70); }
inline CPadGta* PadOf(int slot) { return samp::Cdecl<CPadGta*>(0x100A6C90, slot); }
inline void ClearPad(int slot) { samp::Cdecl<void>(0x100A6CA0, slot); }
inline CModelInfoGta* GetModelInfo(int model) { return samp::Stdcall<CModelInfoGta*>(0x100A71B0, model); }

// ---- Patches, folders, render states and other small things ----
inline BOOL UnprotectMemory(uintptr_t addr, size_t size) { return samp::Cdecl<BOOL>(0x100A9C30, addr, size); }
inline void EnableManualEngineAndLights() { samp::Cdecl<void>(0x100AA350); }

// ---- Script thread and textdraw textures ----
inline void InitScriptThread() { samp::Cdecl<void>(0x100B1CC0); }
inline void InitTextDrawFonts() { samp::Cdecl<void>(0x100B2260); }
inline int AllocTextDrawSlot() { return samp::Cdecl<int>(0x100B2290); }
inline void FreeTextDrawSlot(int i) { samp::Cdecl<void>(0x100B22C0, i); }
inline int TextureLoadTxd(const char* name, const char* file, int samp) { return samp::Cdecl<int>(0x100B2300, name, file, samp); }
inline RwTexture* TextureRead(const char* txd, const char* name) { return samp::Cdecl<RwTexture*>(0x100B23D0, txd, name); }
inline void DrawSprite(void* sprite, void* rect, void* color) { samp::Cdecl<void>(0x100B2410, sprite, rect, color); }

// ---- Texture dictionaries, the world and GTA pools ----
inline int TxdFindSlot(const char* name) { return samp::Cdecl<int>(0x100B2FF0, name); }
inline int TxdAddSlot(const char* name) { return samp::Cdecl<int>(0x100B3010, name); }
inline int TxdLoad(int slot, const char* path) { return samp::Cdecl<int>(0x100B3030, slot, path); }
inline int TxdAddRef(int slot) { return samp::Cdecl<int>(0x100B3060, slot); }
inline int TxdPushCurrent() { return samp::Cdecl<int>(0x100B3080); }
inline int TxdPopCurrent() { return samp::Cdecl<int>(0x100B3090); }
inline int TxdSetCurrent(int slot) { return samp::Cdecl<int>(0x100B30A0, slot); }
inline void* SpriteTextureRead(const char* name) { return samp::Cdecl<void*>(0x100B30B0, name); }
inline int TextureDestroy(void* tex) { return samp::Cdecl<int>(0x100B30D0, tex); }
inline int TxdRemove(int slot) { return samp::Cdecl<int>(0x100B3120, slot); }
inline int TxdRemoveSlot(int slot) { return samp::Cdecl<int>(0x100B3140, slot); }
inline int TxdGetNumRefs(int slot) { return samp::Cdecl<int>(0x100B3160, slot); }
inline bool ProcessLineOfSight(VECTOR* from, VECTOR* to, void* colPoint, void** entity, int buildings, int vehicles, int peds,
                               int objects, int dummies, int seeThrough, int camera, int shootThrough) {
    return samp::Cdecl<bool>(0x100B3280, from, to, colPoint, entity, buildings, vehicles, peds, objects, dummies,
        seeThrough, camera, shootThrough);
}
inline int WorldAdd(void* e) { return samp::Stdcall<int>(0x100B3290, e); }
inline int WorldRemove(void* e) { return samp::Stdcall<int>(0x100B32B0, e); }
inline CPedGta* GetPedFromRef(int handle) { return samp::Stdcall<CPedGta*>(0x100B32E0, handle); }
inline int GetPedRef(void* ped) { return samp::Stdcall<int>(0x100B3310, ped); }
inline CVehicleGta* GetVehicleFromRef(int handle) { return samp::Stdcall<CVehicleGta*>(0x100B3340, handle); }
inline int GetVehicleRef(void* gtaVehicle) { return samp::Stdcall<int>(0x100B3370, gtaVehicle); }
inline CPhysicalGta* GetObjectFromHandle(int handle) { return samp::Stdcall<CPhysicalGta*>(0x100B33A0, handle); }
inline CPedGta* FindPlayerPedGta() { return samp::Cdecl<CPedGta*>(0x100B33D0); }
inline CEntityGta* PoolObjects_B74498() { return samp::Cdecl<CEntityGta*>(0x100B33E0); }
inline CEntityGta* PoolObjects_B744A0() { return samp::Cdecl<CEntityGta*>(0x100B3400); }
inline CObjectGta* PoolObjects_B7449C() { return samp::Cdecl<CObjectGta*>(0x100B3420); }
inline bool IsObjectModelUsed(int model) { return samp::Cdecl<bool>(0x100B34A0, model); }
inline int IsModelInfoPresent(int model) { return samp::Stdcall<int>(0x100B3520, model); }
inline int IsPedModel(int model) { return samp::Stdcall<int>(0x100B3540, model); }
inline int FreeIdeSlots() { return samp::Cdecl<int>(0x100B3570); }

// ---- Models, tasks and ped slots ----
inline int GetWeaponModel(int weapon) { return samp::Stdcall<int>(0x100B3590, weapon); }
inline void* GetSubTask(void* task) { return samp::Cdecl<void*>(0x100B37C0, task); }
inline int GetTaskType(void* task) { return samp::Cdecl<int>(0x100B3810, task); }
inline int GetModelAnimGroup(int model) { return samp::Cdecl<int>(0x100B3870, model); }
inline int Unk_100B38F0(int model) { return samp::Cdecl<int>(0x100B38F0, model); }
inline int IsEntityOnScreen(void* e) { return samp::Stdcall<int>(0x100B3930, e); }
inline void* CameraTestSphere(void* a) { return samp::Cdecl<void*>(0x100B3960, a); }
inline int IsSphereVisible(const void* center, float radius) { return samp::Stdcall<int>(0x100B39B0, center, radius); }
inline void DeleteVehicleDriver(CVehicleGta* e) { samp::Stdcall<void>(0x100B3A20, e); }
inline void SetPedSlot(uint32_t slot, void* ped) { samp::Stdcall<void>(0x100B3A90, slot, ped); }
inline uint8_t FindPedSlot(void* ped) { return samp::Stdcall<uint8_t>(0x100B3AD0, ped); }
inline void* GetPedSlotData(uint32_t slot) { return samp::Stdcall<void*>(0x100B3B40, slot); }
inline int GetAnimHash(int group, int anim) { return samp::Stdcall<int>(0x100B3BA0, group, anim); }
inline int GetUppercaseKey(void* a) { return samp::Stdcall<int>(0x100B3BF0, a); }
inline void SetSlotValue_B908(int slot, int value) { samp::Stdcall<void>(0x100B3C30, slot, value); }
inline int ModelHasDrawDist(void* mi) { return samp::Stdcall<int>(0x100B3C50, mi); }
inline int Unk_100B3C90(const void* p) { return samp::Stdcall<int>(0x100B3C90, p); }
inline void SetModelDrawDist(CModelInfoGta* mi, float d) { samp::Stdcall<void>(0x100B3CC0, mi, d); }
inline float GetModelDrawDist(CModelInfoGta* mi) { return samp::Stdcall<float>(0x100B3CD0, mi); }
inline int IsValidModel(int model) { return samp::Stdcall<int>(0x100B3CE0, model); }
inline void* GetModelRwObject(int model) { return samp::Stdcall<void*>(0x100B3D10, model); }
inline void SetModelClump(int model, void* clump) { samp::Stdcall<void>(0x100B3D40, model, clump); }
inline void SetModelColModel(int model, void* colModel) { samp::Stdcall<void>(0x100B3DA0, model, colModel); }
inline void SetModelTxd(int model, int txd) { samp::Stdcall<void>(0x100B3DD0, model, txd); }
inline int GetModelTxd(int model) { return samp::Stdcall<int>(0x100B3DF0, model); }
inline CColModelGta* GetModelColInfo(int model) { return samp::Stdcall<CColModelGta*>(0x100B3E40, model); }
inline uint16_t GetModelRefCount(int model) { return samp::Stdcall<uint16_t>(0x100B3E70, model); }
inline void SetModelRefCount(int model, int v) { samp::Stdcall<void>(0x100B3EA0, model, v); }
inline int IsTrainModel(CVehicleGta* vehicle) { return samp::Stdcall<int>(0x100B3F80, vehicle); }
inline int IsTowedByOccupiedVehicle(CVehicleGta* vehicle) { return samp::Stdcall<int>(0x100B3FD0, vehicle); }

// ---- Matrices, quaternions and angles ----
inline double FloatDifference(float a, float b) { return samp::Cdecl<double>(0x100B4020, a, b); }
inline float NormalizeAngle(float a) { return samp::Cdecl<float>(0x100B4050, a); }
inline float Distance3D(float x1, float y1, float z1, float x2, float y2, float z2) {
    return samp::Stdcall<float>(0x100B40E0, x1, y1, z1, x2, y2, z2);
}
inline bool IsValidNormal(const VECTOR* v) { return samp::Cdecl<bool>(0x100B41E0, v); }
inline bool IsValidSpeed(const VECTOR* v) { return samp::Cdecl<bool>(0x100B4250, v); }
inline bool IsValidPosition(const VECTOR* v) { return samp::Cdecl<bool>(0x100B42C0, v); }
inline void ProjectPoint(VECTOR* out, const void* matrix, const VECTOR* in) { samp::Cdecl<void>(0x100B4480, out, matrix, in); }
inline void QuaternionToMatrixRaw(float w, float x, float y, float z, float* m00, float* m01, float* m02, float* m10, float* m11,
                                  float* m12, float* m20, float* m21, float* m22) {
    samp::Cdecl<void>(0x100B4680, w, x, y, z, m00, m01, m02, m10, m11, m12, m20, m21, m22);
}
inline void MatrixToQuaternion2(MATRIX4X4* m, QUATERNION* q) { samp::Cdecl<void>(0x100B4980, m, q); }
inline void MatrixToQuaternion(MATRIX4X4* m, QUATERNION* q) { samp::Cdecl<void>(0x100B4A20, m, q); }
inline void QuaternionToMatrix2(const QUATERNION* q, MATRIX4X4* m) { samp::Cdecl<void>(0x100B4BE0, q, m); }
inline void Slerp(QUATERNION* out, const QUATERNION* a, const QUATERNION* b, float t) { samp::Cdecl<void>(0x100B4BF0, out, a, b, t); }
inline void NormalizeQuaternion(QUATERNION* q) { samp::Cdecl<void>(0x100B4C70, q); }
inline void TransformPoint(void* out, void* in, void* matrix) { samp::Cdecl<void>(0x100B4E60, out, in, matrix); }
inline void InvertMatrix(MATRIX4X4* out, MATRIX4X4* in) { samp::Cdecl<void>(0x100B4EB0, out, in); }
inline void RotateMatrixAxis(MATRIX4X4* m, int axis, float angle) { samp::Cdecl<void>(0x100B4F00, m, axis, angle); }
inline void RotateFrame(void* frame, int axis, float angle, int combine) { samp::Cdecl<void>(0x100B4F50, frame, axis, angle, combine); }

// ---- Files, color codes, RenderWare objects and weapons ----
inline void MatrixComponentToAngle(void* matrix, int axis, float* out) { samp::Cdecl<void>(0x100B4FA0, matrix, axis, out); }
inline void QuaternionToAxisAngle(void* quat, VECTOR* axis, float* angle) { samp::Cdecl<void>(0x100B5010, quat, axis, angle); }
inline void OrthoNormalizeMatrix(void* out, void* in) { samp::Cdecl<void>(0x100B5080, out, in); }
inline void MatrixScale(void* matrix, void* scale) { samp::Cdecl<void>(0x100B50B0, matrix, scale); }
inline float DegToHeading(float deg) { return samp::Cdecl<float>(0x100B50E0, deg); }
inline int FileExists(const char* path) { return samp::Cdecl<int>(0x100B5530, path); }
inline int ParseColorCodeW(const wchar_t* s) { return samp::Cdecl<int>(0x100B5700, s); }
inline void StripColorCodes(char* s) { samp::Cdecl<void>(0x100B5830, s); }
inline void InsertControlKeys(char* text, int maxLen) { samp::Cdecl<void>(0x100B5870, text, maxLen); }
inline int GetVehicleType(void* veh) { return samp::Cdecl<int>(0x100B5950, veh); }
inline RwObject* CreateModelInstance(int model) { return samp::Cdecl<RwObject*>(0x100B59C0, model); }
inline void DestroyRwObject(RwObject* object) { samp::Cdecl<void>(0x100B5A20, object); }
inline void RenderRwObject(void* object) { samp::Stdcall<void>(0x100B5AA0, object); }
inline float GetModelColRadius(int model) { return samp::Cdecl<float>(0x100B5AD0, model); }
inline int GetModelBoundCenter(int model, VECTOR* out) { return samp::Cdecl<int>(0x100B5B80, model, out); }
inline uint8_t GetModelFlags(int model) { return samp::Stdcall<uint8_t>(0x100B5C10, model); }
inline void WeaponFire(void* weapon, void* firingEntity, void* target, void* origin, int a4, int a5, int a6, int a7, int a8) {
    samp::Stdcall<void>(0x100B5C50, weapon, firingEntity, target, origin, a4, a5, a6, a7, a8);
}
inline void WeaponFireSniper(void* weapon, void* firingEntity) { samp::Stdcall<void>(0x100B5C80, weapon, firingEntity); }
inline bool ProcessLineOfSight1(void* a, void* b, void* c) { return samp::Stdcall<bool>(0x100B5CA0, a, b, c); }
inline bool ProcessLineOfSight2(void* a, void* b, void* c) { return samp::Stdcall<bool>(0x100B5CC0, a, b, c); }
inline bool IsLineOfSightClear(VECTOR* from, VECTOR* to, void* ignore, VECTOR* point, float radius, int flag) {
    return samp::Stdcall<bool>(0x100B5D40, from, to, ignore, point, radius, flag);
}
inline void* NewColModel() { return samp::Cdecl<void*>(0x100B5FC0); }
inline int LoadColModel(void* buf, uint32_t limit, void* colModel) { return samp::Cdecl<int>(0x100B5FF0, buf, limit, colModel); }

// ---- Vehicles and the camera ----
inline void CalcCameraUp(const VECTOR* f, VECTOR* up) { samp::Stdcall<void>(0x100B6070, f, up); }
inline int IsNearPlayer(void* entity) { return samp::Stdcall<int>(0x100B60C0, entity); }
inline void QuaternionToMatrix(const QUATERNION* q, MATRIX4X4* m) { samp::Cdecl<void>(0x100B61F0, q, m); }

// ---- Patches, folders, render states and other small things ----
inline const char* UserFilesDir() { return samp::Cdecl<const char*>(0x100C4350); }
inline void InitUserFilesDir() { samp::Cdecl<void>(0x100C44F0); }
inline void SetFogEnabled(int on) { samp::Cdecl<void>(0x100C45B0, on); }
inline void RwRenderStateSet(int state, int value) { samp::Cdecl<void>(0x100C46A0, state, value); }
inline void QuitGame() { samp::Cdecl<void>(0x100C4700); }
inline void ParseArgToken(const char* s, char* out) { samp::Cdecl<void>(0x100C4740, s, out); }
inline void ParseQuotedArg(const char* s, char* out) { samp::Cdecl<void>(0x100C4790, s, out); }
}

namespace gamehooks::orig {
inline void SetString113950(const char* s) { samp::Cdecl<void>(0x100A3A60, s); }
inline void BulletHitHook(const VECTOR* from, uint32_t a2, const VECTOR* to, CEntityGta** hit) {
    samp::Stdcall<void>(0x100A4D00, from, a2, to, hit);
}
// ---- Hook installers ----
inline void InstallGameHooks() { samp::Cdecl<void>(0x100A5BC0); }
inline void InstallStreamingIndexHook() { samp::Cdecl<void>(0x100A68B0); }
inline void ClearHookState() { samp::Cdecl<void>(0x100A6B60); }

// ---- GTA memory patches ----
inline int DetectGameVersion() { return samp::Cdecl<int>(0x100A9E80); }
inline void ApplyGamePatches() { samp::Cdecl<void>(0x100AA620); }
}

namespace rw::orig {
inline int ClumpGetNumAtomics(void* clump) { return samp::Cdecl<int>(0x100B0B80, clump); }
inline void* AtomicGetRenderCallback(void* atomic) { return samp::Cdecl<void*>(0x100B0BA0, atomic); }
inline void FrameForAllObjects(RwFrame* frame, uintptr_t callback, void* data) { samp::Cdecl<void>(0x100B0C30, frame, callback, data); }
inline void* RasterToD3DTexture(RwRaster* raster) { return samp::Stdcall<void*>(0x100B0CA0, raster); }
inline RwRaster* RasterCreate(int width, int height, int depth, int flags) {
    return samp::Cdecl<RwRaster*>(0x100B0E40, width, height, depth, flags);
}
inline RwTexture* TextureCreate(RwRaster* raster) { return samp::Cdecl<RwTexture*>(0x100B0E90, raster); }
inline RwFrame* FrameCreate() { return samp::Cdecl<RwFrame*>(0x100B0F00); }
inline void FrameDestroy(RwFrame* frame) { samp::Cdecl<void>(0x100B0F40, frame); }
inline void AtomicDestroy(void* atomic) { samp::Cdecl<void>(0x100B0F70, atomic); }
inline RwCamera* CameraCreate() { return samp::Cdecl<RwCamera*>(0x100B0FA0); }
inline void WorldAddCamera(RwCamera* camera) { samp::Cdecl<void>(0x100B1020, camera); }
inline void CameraClear(RwCamera* camera, uint32_t* color, int mode) { samp::Cdecl<void>(0x100B1060, camera, color, mode); }
inline void CameraBeginUpdate(RwCamera* camera) { samp::Cdecl<void>(0x100B1090, camera); }
inline void CameraEndUpdate(RwCamera* camera) { samp::Cdecl<void>(0x100B10C0, camera); }
inline void CameraSetFrame(RwCamera* camera, RwFrame* frame) { samp::Cdecl<void>(0x100B10F0, camera, frame); }
inline void CameraSetRasters(RwCamera* camera, RwRaster* frameBuffer, RwRaster* zBuffer) {
    samp::Cdecl<void>(0x100B1120, camera, frameBuffer, zBuffer);
}
inline int ClumpRender(void* clump) { return samp::Cdecl<int>(0x100B1140, clump); }
inline void CameraSetClipPlanes(RwCamera* camera, float farPlane, float nearPlane) {
    samp::Cdecl<void>(0x100B11F0, camera, farPlane, nearPlane);
}
inline void CameraSetViewWindow(RwCamera* camera, const float* window) { samp::Cdecl<void>(0x100B1240, camera, window); }
inline void* LightCreate(int type) { return samp::Cdecl<void*>(0x100B1270, type); }
inline void LightSetColor(void* light, const float* color) { samp::Cdecl<void>(0x100B12E0, light, color); }
inline void WorldAddLight(void* light) { samp::Cdecl<void>(0x100B1330, light); }
inline void WorldRemoveLight(void* light) { samp::Cdecl<void>(0x100B1370, light); }
inline void SetRenderWareCamera(RwCamera* camera) { samp::Cdecl<void>(0x100B13B0, camera); }
inline void ClumpDestroy(void* clump) { samp::Cdecl<void>(0x100B13F0, clump); }
inline void CameraSetProjection(RwCamera* camera, int projection) { samp::Cdecl<void>(0x100B1430, camera, projection); }
inline void FrameTranslate(RwFrame* frame, const void* offset, int combine) { samp::Cdecl<void>(0x100B1460, frame, offset, combine); }
inline void FrameRotate(RwFrame* frame, int axis, float angle) { samp::Cdecl<void>(0x100B1490, frame, axis, angle); }
inline void* ClumpUpdateAnimations(void* clump, int step, int onScreen) { return samp::Cdecl<void*>(0x100B1510, clump, step, onScreen); }
inline void StreamRead(void* stream, void* buf, int len) { samp::Cdecl<void>(0x100B15B0, stream, buf, len); }
inline void* LoadClumpFromMemory(const void* mem) { return samp::Cdecl<void*>(0x100B1680, mem); }
inline int LoadAtomicFromMemory(const void* mem, int model) { return samp::Cdecl<int>(0x100B1730, mem, model); }
inline void RegisterCollisionPlugin(int pluginId) { samp::Cdecl<void>(0x100B1910, pluginId); }
inline void RegisterCollisionPluginStream(int pluginId, uintptr_t readCallback) { samp::Cdecl<void>(0x100B1970, pluginId, readCallback); }
}
