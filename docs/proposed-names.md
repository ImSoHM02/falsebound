# Proposed symbol names

Names that workers proposed for matched units, not yet applied to `config/GYFEA4/symbols.txt`. Renaming a symbol means changing `symbols.txt` and every use in `src/` and `include/` in one commit. Do it in a batch at a quiet point (few workers in flight), because an in-flight worker that still uses the old `fn_`/`lbl_` name would see relocation-name mismatches in objdiff.

Names are proposals inferred from the code; they can be refined later.

## sys_init.c

| Symbol | Proposed |
|---|---|
| `fn_8008F5A8` | `game_shutdown` (waits for retrace, blanks video, stops streams; called before `OSResetSystem`) |
| `fn_8008F74C` | `game_set_clear_color` |
| `fn_8008F760` | `game_cmdbuf_set_cursor` |
| `fn_8008F79C` | `game_cmdbuf_get_cursor` |
| `fn_8008F7AC` | `game_cmdbuf_init` |
| `lbl_801B746C` | `game_cmdbuf` |

## pad.c

| Symbol | Proposed |
|---|---|
| `fn_80092A08` | `game_pad_get_analog` |
| `fn_80092A98` / `AB4` / `AD0` / `AEC` | `game_pad_analog_r` / `_l` / `_b` / `_a` |
| `fn_80092B08` | `game_pad_get_stick` |
| `fn_80092BA8` / `BC4` / `BE0` / `BFC` | `game_pad_substick_y` / `_substick_x` / `_stick_y` / `_stick_x` |
| `fn_80092C18` | `game_pad_query_ports` |
| `fn_80092C84` | `game_pad_query` |
| `fn_80092D30` / `D4C` / `D68` / `D84` | `game_pad_released` / `_repeat` / `_trigger` / `_held` |
| `fn_80092D9C` | `game_pad_set_stick_mode` |
| `fn_80092DC8` | `game_pad_adjust_sticks` |
| `fn_80092FC0` | `game_pad_update` |
| `fn_80092FE8` | `game_pad_set_repeat` |
| `fn_80093008` | `game_pad_set_repeat_raw` |
| `fn_8009301C` | `game_pad_init` |
| `lbl_801B99E8` | `game_pad` |

## main.c and the functions it calls

| Symbol | Proposed |
|---|---|
| `fn_8009E018` | `Sys_GetDiscStatus` |
| `fn_8009E094` | `Sys_WaitRetraces` |
| `fn_8009E150` / `fn_8009E130` / `fn_8009E100` | `Frame_Begin` / `Frame_End` / `Frame_Present` |
| `fn_8009D924` / `fn_8009D948` | `Sys_SetFrameRetraces` / `Sys_IncFrameCount` |
| `fn_8009D7F4` / `fn_8009D814` | `Sys_IsPaused` / `Sys_SetPaused` |
| `fn_8009D834` / `fn_8009D854` | `Sys_GetDiscErrorFlag` / `Sys_SetDiscErrorFlag` |
| `fn_8009D874` / `fn_8009D8B4` / `fn_8009D8D4` / `fn_8009D8F4` | `Sys_GetStepFlag` / `Sys_GetLockstep` / `Sys_SetLockstep` / `Sys_GetFlag80` |
| `fn_8009E25C` | `Sys_IsSaveBusy` |
| `fn_8009E1A8` / `fn_8009E1E8` | `Sys_GetDebugRectOpt` / `Sys_GetDebugOverlayLevel` |
| `fn_8009D99C` / `fn_8009D9A0` / `fn_8009D9A4` | `Debug_Nop1` / `Debug_Nop2` / `Debug_Nop3` |
| `fn_8009D9A8` | `Sys_DrawDebugOverlay` (guess) |
| `fn_8009C268` / `fn_8009C598` / `fn_8009C72C` / `fn_8009C6E0` | `Scene_Update` / `Scene_DrawHUD` / `Scene_Draw3D` / `Scene_Draw3DHudCam` (last one uncertain) |
| `fn_8009DB5C` / `fn_8009DD88` | `Pause_Draw` / `DiscError_Draw` |
| `fn_800923C0` | `File_PumpLoader` |
| `fn_80094E50` | `Fade_Draw` |
| `fn_800A3740` / `fn_800A36B0` | `Light_Begin` / `Light_End` |
| `fn_800CA3C4` / `fn_800CA43C` | `Sound_Resume` / `Sound_Pause` |
| `fn_800D380C` | `Save_IsBusy` |
| `fn_800A1E80` / `fn_800A1A44` | `Gfx2D_BeginPass` / `Gfx2D_EndPass` |
| `fn_8009F69C` / `fn_8009FAD4` / `fn_800A0C3C` | `Quad_BindSnapshot` / `Quad_SetBlend` / `Quad_Draw` |
| `fn_8009F6CC` / `fn_8009F6DC` | `Snapshot_Get` / `Snapshot_Capture` |
| `fn_8009FB84` / `fn_8009FCE8` | `Gfx_DrawDebugRect` / `Gfx_DrawOverlay` |

Pad and camera functions that `main` calls are listed under their own units.

## fog.c

| Symbol | Proposed |
|---|---|
| `fn_800A4CB0` | `Fog_Disable` |
| `fn_800A4CD8` | `Fog_Apply` |
| `fn_800A4D38` | `Fog_Set` |
| `fn_800A4ED8` | `Fog_Release` |
| `fn_800A4F18` | `Fog_SetSimple` |
| `fn_800A4F40` | `Fog_Init` (returns `int`; `sys_init.c` declares it `void` locally) |
| `lbl_801BCA00` | `game_fog` (source already uses this name) |
| `fn_80090918` | memset-like `(void*, u8, u32)` in `asset_path.c` |

## camera.c

Source already uses the `g_*` data names, so renaming them raises camera.c's objdiff data figure to 100%.

| Symbol | Proposed |
|---|---|
| `lbl_8018AE98` / `lbl_8018AE9C` | `g_cur_model_cam` / `g_cur_cam_slot` |
| `lbl_801B9AF0` / `lbl_801B9AF4` / `lbl_801B9BF4` / `lbl_801BA8B4` | `g_cam_stack_depth` / `g_cam_effects` / `g_cam_stack` / `g_cam_slots` |
| `fn_80093064` | `Cam_HudDepth` |
| `fn_800930D8` / `fn_8009312C` | `Cam_GetBillboardMtx` / `Cam_GetEyeAngles` (REL-only; update `config.yml` `force_active` on rename) |
| `fn_80093180` | `Cam_GetProjectionMtx44` |
| `fn_80093290` / `fn_800932B4` / `fn_800932E8` | `Cam_GetInvViewMtxPtr` / `Cam_CopyInvViewMtx` / `CObj_CopyInvViewMtx` |
| `fn_8009331C` / `fn_80093340` / `fn_80093374` | `Cam_GetViewMtxPtr` / `Cam_CopyViewMtx` / `Cam_CopySlotViewMtx` |
| `fn_800933BC` / `fn_80093470` | `Cam_GetAspect` / `Cam_GetFocalLength` (REL-only; update `force_active` on rename) |
| `fn_80093548` | `Cam_GetEyeDistance` |
| `fn_800935A8` / `fn_800935F8` / `fn_8009360C` / `fn_8009386C` | `Cam_StopModelCam` / `Cam_IsModelCamPlaying` / `Cam_UpdateModelCam` / `Cam_StartModelCam` |
| `fn_80093800` | `HSD_CObjSetViewingMtx` (inline from the game's cobj.h) |
| `fn_800938FC` / `fn_800939B8` / `fn_80093BE4` / `fn_80093C50` / `fn_80093DD4` | `CamFx_Cancel` / `CamFx_Update` / `CamFx_FindFree` / `CamFx_Start` / `CamFx_ClearAll` |
| `fn_80093E40` / `fn_80093F48` | `Cam_Pop` / `Cam_Push` |
| `fn_80094100` / `fn_800941A0` / `fn_8009421C` / `fn_80094298` | `Cam_SetEyeInterest` / `Cam_SetInterestRel` / `Cam_SetInterest` / `Cam_GetInterest` |
| `fn_800942F0` / `fn_8009436C` / `fn_800943E8` | `Cam_SetEyeRel` / `Cam_SetEye` / `Cam_GetEye` |
| `fn_80094440` / `fn_80094460` | `Cam_EndCurrent` / `Cam_Select` |
| `fn_800944B4` / `fn_80094544` | `Cam_GetCObj` / `Cam_GetSlot` |
| `fn_80094584` / `fn_800947E4` / `fn_800949A8` | `Cam_InitHudSlot` / `Cam_Init3dSlot` / `Cam_Init` |
| `fn_80094718` / `fn_80094758` / `fn_800947A8` | `HSD_ObjUnref` / `HSD_ObjDestroy` / `HSD_ObjRefDec` (real functions, called from model.c and fog.c) |

## dvd_file.c

| Symbol | Proposed |
|---|---|
| `lbl_801B7500` | `game_dvd` (`DvdLoader`; source already uses this name) |
| `fn_80091BF4` / `fn_80091CA4` | `dvd_file_exists` / `dvd_memmove` |
| `fn_80091DAC` / `fn_80091ED4` | `dvd_group_find` / `dvd_group_find_id` |
| `fn_80091EF8` / `fn_80091F50` | `dvd_read_callback` / `dvd_request_finish` |
| `fn_80092058` / `fn_8009209C` | `dvd_request_pick` / `dvd_request_start` |
| `fn_80092264` / `fn_8009230C` / `fn_8009233C` | `dvd_loader_step` / `dvd_loader_thread` / `dvd_loader_wake` |
| `fn_800923C0` / `fn_80092404` | `dvd_loader_tick` (main's `File_PumpLoader`) / `dvd_loader_pause` |
| `fn_80092488` / `fn_80092530` / `fn_80092554` | `dvd_request_find` / `dvd_request_find_id` / `dvd_any_pending` |
| `fn_800925A8` / `fn_8009262C` | `dvd_request_free` / `dvd_request_alloc` |
| `fn_800926BC` | `dvd_path_normalize` |
| `fn_80092740` / `fn_80092884` | `dvd_request_queue` / `dvd_request_queue_simple` |
| `fn_800928C8` / `fn_800928E8` / `fn_80092944` | `dvd_drive_status` / `dvd_loader_shutdown` / `dvd_loader_init` (returns `int`; `sys_init.c` declares it `void` locally) |
