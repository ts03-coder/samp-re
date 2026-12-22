# Входящие RPC SA-MP 0.3.7-R3-1 (сервер → клиент)

`*` — имя подтверждено по коду хендлера (строки/синглтоны). `?` — ID зарегистрирован, имя не установлено. Остальные имена — по общеизвестной нумерации 0.3.7, совпадающей со всеми проверенными точками.

Регистраторы: `0x10012100` (core RPC, 46 шт.), `0x1001d9e0` (script RPC, 95 шт.). Вызов: `RakClientInterface::RegisterAsRemoteProcedureCall` = vtable `+0x58`.

| ID | Имя | Хендлер | Регистратор | Используемые синглтоны |
|---:|---|---|---|---|
| 11 | SetPlayerName | `0x1001d880` | `0x1001d9e0` | NetGame |
| 12 | SetPlayerPos | `0x10018c30` | `0x1001d9e0` | NetGame |
| 13 | SetPlayerPosFindZ | `0x10018d50` | `0x1001d9e0` | Game,NetGame |
| 14 | SetPlayerHealth | `0x10018e60` | `0x1001d9e0` | NetGame |
| 15 | TogglePlayerControllable | `0x10019ba0` | `0x1001d9e0` | Game |
| 16 | PlaySound | `0x10019c40` | `0x1001d9e0` | Game |
| 17 | SetPlayerWorldBounds | `0x10019d20` | `0x1001d9e0` | NetGame |
| 18 | GivePlayerMoney | `0x10019e10` | `0x1001d9e0` | Game |
| 19 | SetPlayerFacingAngle | `0x10019eb0` | `0x1001d9e0` | Game |
| 20 | ResetPlayerMoney | `0x100179c0` | `0x1001d9e0` | Game |
| 21 | ResetPlayerWeapons | `0x100179d0` | `0x1001d9e0` | NetGame |
| 22 | GivePlayerWeapon | `0x10019f50` | `0x1001d9e0` | NetGame |
| 24 | SetVehicleParamsEx | `0x10010fa0` | `0x10012100` | NetGame |
| 26 | EnterVehicle | `0x10011280` | `0x10012100` | NetGame |
| 27 | SelectObject* | `0x1000e570` | `0x10012100` | g8a8,g8ac |
| 28 | CancelEdit* | `0x1000e630` | `0x10012100` | g8a8,g8ac |
| 29 | SetPlayerTime | `0x1000f0e0` | `0x10012100` | Game,NetGame |
| 30 | ToggleClock | `0x1000f1c0` | `0x10012100` | Game,NetGame |
| 32 | WorldPlayerAdd* | `0x100107d0` | `0x10012100` | Chat,NetGame |
| 33 | SetPlayerShopName | `0x10017770` | `0x1001d9e0` | Game |
| 34 | SetPlayerSkillLevel | `0x1000f2a0` | `0x10012100` | Game,NetGame |
| 35 | SetPlayerDrunkLevel | `0x100186d0` | `0x1001d9e0` | Game |
| 36 | Create3DTextLabel | `0x1000f3d0` | `0x10012100` | NetGame |
| 37 | DisableCheckpoint | `0x1000e260` | `0x10012100` | Game |
| 38 | SetRaceCheckpoint | `0x1000ff30` | `0x10012100` | Game |
| 39 | DisableRaceCheckpoint | `0x1000e270` | `0x10012100` | Game |
| 40 | GameModeRestart | `0x1000e310` | `0x10012100` | NetGame |
| 41 | PlayAudioStream | `0x1001cc60` | `0x1001d9e0` |  |
| 42 | StopAudioStream | `0x10017a20` | `0x1001d9e0` |  |
| 43 | RemoveBuildingForPlayer | `0x1001cdd0` | `0x1001d9e0` |  |
| 44 | CreateObject | `0x1001ac50` | `0x1001d9e0` | NetGame |
| 45 | SetObjectPos | `0x1001b320` | `0x1001d9e0` | NetGame |
| 46 | SetObjectRot | `0x1001b430` | `0x1001d9e0` | NetGame |
| 47 | DestroyObject | `0x1001b530` | `0x1001d9e0` | NetGame |
| 48 | ? | `0x1001d560` | `0x1001d9e0` |  |
| 55 | DeathMessage* | `0x1001d610` | `0x1001d9e0` | NetGame,g8d0 |
| 56 | SetPlayerMapIcon | `0x1001a0a0` | `0x1001d9e0` | NetGame |
| 57 | RemoveVehicleComponent | `0x1001bed0` | `0x1001d9e0` | NetGame |
| 58 | Delete3DTextLabel | `0x1000f580` | `0x10012100` | NetGame |
| 59 | ChatBubble* | `0x1000f640` | `0x10012100` | NetGame,g8c0 |
| 60 | ? | `0x1000fbe0` | `0x10012100` | Game |
| 61 | ShowDialog* | `0x1000f7b0` | `0x10012100` | g898 |
| 63 | DestroyPickup | `0x1000ee00` | `0x10012100` | NetGame |
| 64 | ? | `0x1001a010` | `0x1001d9e0` |  |
| 65 | LinkVehicleToInterior | `0x10019840` | `0x1001d9e0` | NetGame |
| 66 | SetPlayerArmour | `0x1001a470` | `0x1001d9e0` | NetGame |
| 67 | SetPlayerArmedWeapon | `0x10018770` | `0x1001d9e0` | Game |
| 68 | SetSpawnInfo | `0x10017870` | `0x1001d9e0` | NetGame |
| 69 | SetPlayerTeam | `0x10019020` | `0x1001d9e0` | NetGame |
| 70 | PutPlayerInVehicle | `0x10018f10` | `0x1001d9e0` | Game,NetGame |
| 71 | RemovePlayerFromVehicle | `0x10017920` | `0x1001d9e0` | NetGame |
| 72 | SetPlayerColor | `0x10019110` | `0x1001d9e0` | NetGame |
| 73 | DisplayGameText | `0x10019200` | `0x1001d9e0` | Game |
| 74 | ForceClassSelection | `0x10017a00` | `0x1001d9e0` | NetGame |
| 75 | AttachObjectToPlayer | `0x1001bfb0` | `0x1001d9e0` | NetGame |
| 76 | InitMenu | `0x1001c170` | `0x1001d9e0` | NetGame |
| 77 | ShowMenu | `0x1001c430` | `0x1001d9e0` | NetGame |
| 78 | HideMenu | `0x1001c4e0` | `0x1001d9e0` | NetGame |
| 79 | CreateExplosion | `0x1001b620` | `0x1001d9e0` |  |
| 80 | ShowPlayerNameTagForPlayer | `0x1001b730` | `0x1001d9e0` | NetGame |
| 81 | AttachCameraToObject | `0x10019900` | `0x1001d9e0` | Game,NetGame |
| 82 | InterpolateCamera | `0x10019a00` | `0x1001d9e0` | Game,NetGame |
| 83 | SelectTextDraw* | `0x1001cef0` | `0x1001d9e0` | g8a8,g8ac |
| 84 | SetObjectMaterial | `0x1001afb0` | `0x1001d9e0` | NetGame |
| 85 | GangZoneStopFlash | `0x1001cbb0` | `0x1001d9e0` | NetGame |
| 86 | ApplyAnimation | `0x1001a260` | `0x1001d9e0` | NetGame |
| 87 | ClearAnimations | `0x10017eb0` | `0x1001d9e0` | NetGame |
| 88 | SetPlayerSpecialAction | `0x10017fc0` | `0x1001d9e0` | NetGame |
| 89 | SetPlayerFightingStyle | `0x10018070` | `0x1001d9e0` | NetGame |
| 90 | SetPlayerVelocity | `0x10018170` | `0x1001d9e0` | Game |
| 91 | SetVehicleVelocity | `0x10018270` | `0x1001d9e0` | Game,NetGame |
| 92 | ? | `0x10018570` | `0x1001d9e0` | Game |
| 93 | ClientMessage* | `0x1000ec50` | `0x10012100` | Chat |
| 94 | SetWorldTime | `0x1000ebb0` | `0x10012100` | NetGame |
| 95 | CreatePickup | `0x1000ed40` | `0x10012100` | NetGame |
| 96 | ScmEvent | `0x1000ef40` | `0x10012100` |  |
| 98 | ? | `0x10018490` | `0x1001d9e0` | NetGame |
| 99 | MoveObject | `0x1001b810` | `0x1001d9e0` | NetGame,g8a8 |
| 101 | Chat* | `0x10011fa0` | `0x10012100` | Chat,NetGame |
| 102 | SrvNetStats | `0x1000e280` | `0x10012100` |  |
| 103 | ClientCheck | `0x10011710` | `0x10012100` | Game |
| 104 | EnableStuntBonus | `0x10017670` | `0x1001d9e0` | Game |
| 105 | TextDrawSetString | `0x1001c810` | `0x1001d9e0` | NetGame |
| 106 | DamageVehicle | `0x10010e70` | `0x10012100` | NetGame |
| 107 | SetCheckpoint | `0x1000fe20` | `0x10012100` | Game |
| 108 | GangZoneCreate | `0x1001c920` | `0x1001d9e0` | NetGame |
| 111 | ToggleWidescreen* | `0x100183e0` | `0x1001d9e0` | Chat |
| 112 | PlayCrimeReport | `0x10018960` | `0x1001d9e0` | Game |
| 113 | SetPlayerAttachedObject | `0x10018820` | `0x1001d9e0` | NetGame |
| 116 | EditAttachedObject* | `0x10011490` | `0x10012100` | g8a8,g8ac |
| 117 | EditObject* | `0x10011550` | `0x10012100` | g8a8,g8ac |
| 120 | GangZoneDestroy | `0x1001ca40` | `0x1001d9e0` | NetGame |
| 121 | GangZoneFlash | `0x1001caf0` | `0x1001d9e0` | NetGame |
| 122 | StopObject | `0x1001b9c0` | `0x1001d9e0` | NetGame |
| 123 | SetNumberPlate | `0x1001bb40` | `0x1001d9e0` | NetGame |
| 124 | TogglePlayerSpectating | `0x1001bc60` | `0x1001d9e0` | NetGame |
| 125 | ? | `0x100179f0` | `0x1001d9e0` |  |
| 126 | PlayerSpectatePlayer | `0x1001bd10` | `0x1001d9e0` | NetGame |
| 127 | PlayerSpectateVehicle | `0x1001bdf0` | `0x1001d9e0` | NetGame |
| 128 | RequestClass | `0x1000fc80` | `0x10012100` | NetGame |
| 129 | RequestSpawn | `0x1000fd50` | `0x10012100` | NetGame |
| 130 | ConnectionRejected* | `0x10010200` | `0x10012100` | Chat,NetGame |
| 133 | SetPlayerWantedLevel | `0x1001c590` | `0x1001d9e0` | Game |
| 134 | ShowTextDraw* | `0x1001c630` | `0x1001d9e0` | Chat,NetGame |
| 135 | HideTextDraw | `0x1001c760` | `0x1001d9e0` | NetGame |
| 137 | ServerJoin | `0x1000f9a0` | `0x10012100` | NetGame |
| 138 | ServerQuit | `0x1000fb20` | `0x10012100` | NetGame |
| 139 | InitGame* | `0x10010320` | `0x10012100` | Chat,Game,NetGame |
| 144 | RemovePlayerMapIcon | `0x1001a1c0` | `0x1001d9e0` | NetGame |
| 145 | SetPlayerAmmo | `0x1001a520` | `0x1001d9e0` | NetGame |
| 146 | SetGravity | `0x1001a5e0` | `0x1001d9e0` | Game |
| 147 | SetVehicleHealth | `0x1001a680` | `0x1001d9e0` | NetGame |
| 148 | AttachTrailerToVehicle | `0x1001a760` | `0x1001d9e0` | NetGame |
| 149 | DetachTrailerFromVehicle | `0x1001a8a0` | `0x1001d9e0` | NetGame |
| 150 | ? | `0x10018620` | `0x1001d9e0` | Game |
| 151 | ? | `0x1000eea0` | `0x10012100` | NetGame |
| 152 | SetWeather | `0x1000f030` | `0x10012100` | Game,NetGame |
| 153 | SetPlayerSkin* | `0x10018aa0` | `0x1001d9e0` | Chat,NetGame |
| 154 | ExitVehicle | `0x100113a0` | `0x10012100` | NetGame |
| 155 | UpdateScoresPingsIPs* | `0x10010090` | `0x10012100` | NetGame,g894 |
| 156 | SetPlayerInterior | `0x10019310` | `0x1001d9e0` | Game |
| 157 | SetCameraPos | `0x100193b0` | `0x1001d9e0` | Game |
| 158 | SetCameraLookAt | `0x10019480` | `0x1001d9e0` | Game |
| 159 | SetVehiclePos | `0x10019580` | `0x1001d9e0` | NetGame |
| 160 | SetVehicleZAngle | `0x10019690` | `0x1001d9e0` | NetGame |
| 161 | SetVehicleParamsForPlayer | `0x10019770` | `0x1001d9e0` | NetGame |
| 162 | SetCameraBehindPlayer | `0x100179b0` | `0x1001d9e0` | Game |
| 163 | WorldPlayerRemove | `0x10010ac0` | `0x10012100` | NetGame |
| 164 | WorldVehicleAdd | `0x1000e330` | `0x10012100` | NetGame |
| 165 | WorldVehicleRemove | `0x10010b90` | `0x10012100` | Game,NetGame |
| 166 | WorldPlayerDeath | `0x10010a00` | `0x10012100` | NetGame |
| 167 | DisableVehicleCollisions | `0x10017700` | `0x1001d9e0` | NetGame |
| 169 | ? | `0x1001ba80` | `0x1001d9e0` | NetGame |
| 170 | ? | `0x1000e6e0` | `0x10012100` | NetGame |
| 171 | WorldActorAdd | `0x1000e770` | `0x10012100` | NetGame |
| 172 | WorldActorRemove | `0x10011ab0` | `0x10012100` | NetGame |
| 173 | ApplyActorAnimation | `0x1001cff0` | `0x1001d9e0` | NetGame |
| 174 | ClearActorAnimation | `0x1001d1d0` | `0x1001d9e0` | NetGame |
| 175 | SetActorFacingAngle | `0x1001d290` | `0x1001d9e0` | NetGame |
| 176 | SetActorPos | `0x1001d370` | `0x1001d9e0` | NetGame |
| 178 | SetActorHealth | `0x1001d480` | `0x1001d9e0` | NetGame |
