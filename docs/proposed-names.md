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

## gxstate.c (batch 1)

| Symbol | Proposed |
|---|---|
| `fn_8009F10C` / `fn_8009F234` | `GameTev_GetStage` / `GameBlend_Get` |
| `fn_8009F260` / `fn_8009F330` / `fn_8009F350` / `fn_8009F404` | `EfbTex_Capture` / `TexBuf_Free` / `TexBuf_Alloc` / `TexBuf_AllocScreen` |
| `fn_8009F4EC` / `fn_8009F518` / `fn_8009F570` / `fn_8009F5F4` | `TexSlot_Get` / `TexSlot_Capture` / `TexSlots_FreeScratch` / `TexSlots_InitScratch` |
| `fn_8009F6CC` / `fn_8009F728` | `TexSlotMain_Get` (main's `Snapshot_Get`) / `TexSlotMain_Init` |
| `fn_8009F774` / `fn_8009F7DC` / `fn_8009F914` | `Prim_SetLayers` / `Prim_SetTex` / `Prim_SetTexKeepMode` |
| `fn_8009F9EC` / `fn_8009FA6C` / `fn_8009FAD4` / `fn_8009FB34` | `Prim_SetBlend` / `Prim_SetBlendMode` / `Prim_SetMtx` / `Prim_SetFlagBits` |
| `fn_8009FB84` / `fn_8009FCE8` / `fn_8009FE20` | `Gfx_DrawScreenCopy` / `Gfx_DrawMainTexFullscreen` / `Gfx_FillBackdrop` |
| `fn_8009FEF0` / `fn_8009FF10` | `Gfx_SetZMode` / `GxCache_ZMode` |
| `fn_8009FF78` / `fn_800A0020` / `fn_800A0074` / `fn_800A011C` | `GxCache_DstAlpha` / `GxCache_Dither` / `GxCache_PointSize` / `GxCache_LineWidth` |
| `fn_800A0320` / `fn_800A04A0` / `fn_800A0600` / `fn_800A06A8` | `GxCache_AlphaUpdate` / `GxCache_ColorUpdate` / `GxCache_TevSwapMode` / `GxCache_TevSwapTable` |
| `fn_800A124C` / `fn_800A130C` / `fn_800A1388` / `fn_800A14A4` | `GxCache_BlendMode` / `GxCache_AlphaCompare` / `GxCache_TevOrder` / `GxCache_TevStage` |
| `fn_800A15B8` / `fn_800A166C` / `fn_800A16CC` / `fn_800A1774` | `GxCache_TexCount` / `GxCache_CurrentMtx` / `GxCache_ChanMatColor` / `GxCache_VtxColor` |
| `fn_800A01D4` / `0374` / `04F4` / `077C` | `GxCmd_*_Record` (deferred call records, prim type 9) |
| `fn_800A0298` / `0428` / `05A8` / `0848` | `Gfx_Queue*` |
| `fn_800A0A5C` / `fn_800A0BE4` / `fn_800A0B60` | `Gfx_SubmitAt` / `Gfx_Submit` / `Mem_CopyHalfwords` |
| `fn_800A0C3C` | `Gfx_DrawPrim` (main's `Quad_Draw`) |
| `fn_800A181C` / `fn_800A1940` / `fn_800A19A4` | `Gfx_ReplayNode` / `Gfx_ReplayOT` / `GfxOT_Init` |
| `fn_800A1A9C` / `fn_800A1E80` | `Gfx_Set2DState` / `Gfx_BeginFrame` |
| `lbl_801BC07C` / `lbl_801BC08C` / `lbl_801BBD74` | `g_efb_tex_slots` / `g_gfx_ot` / `g_gfx_state` |
| `lbl_801BBD38`..`lbl_801BBD70` | `g_gxcache_*` |
| `lbl_800EC928` / `lbl_800EC934` / `lbl_800EC950` / `lbl_800EC96C` / `lbl_800EC98C` | `s_blend_modes` / `s_tev_stage_inputs` / `s_gx_prim_types` / `s_gx_pos_mtx_ids` / `s_gx_tex_mtx_ids` |

## model.c (batch 1)

The header already aliases `g_model_slots` and `g_model_aux` to the `lbl_` names with `#define`s; drop those when renaming.

| Symbol | Proposed |
|---|---|
| `lbl_801BBBC8` / `lbl_801BA9C8` | `g_model_slots` / `g_model_afterimages` |
| `lbl_801BA9A8` / `lbl_801BA9AC` | `g_model_build_flag` / `g_model_draw_pending` |
| `lbl_8018C13C` | `g_model_default_color` (`.data`, 0x80808080) |
| `fn_80094F68` / `fn_80094FF8` / `fn_80095060` | `Model_StopCamAnim` / `Model_GetCObj` / `Model_StartCamAnim` |
| `fn_8009514C` / `fn_80095398` | `Model_ForEachPObj` / `Model_SetCullFlags` |
| `fn_80095478` / `fn_80095584` | `Model_GetPObjMask` / `Model_SetPObjMask` |
| `fn_8009562C` / `fn_80095694` | `Model_GetJointPos` / `Model_GetJoint` |
| `fn_8009590C` / `fn_80095A0C` / `fn_80095988` / `fn_800959CC` | `Model_SetColorB` / `Model_SetColorA` / `Model_SetAlpha` / `Model_GetAlpha` |
| `fn_80095A88` / `fn_80095B0C` / `fn_80095B90` / `fn_80095C74` | `Model_SetScale` / `Model_SetUnkC0` / `Model_SetRot` / `Model_SetPos` |
| `fn_80095C14` / `fn_80095D6C` / `fn_80095CF8` | `Model_GetRot` / `Model_GetPos` / `Model_GetCenter` |
| `fn_80095DCC` / `fn_80095ED0` | `Model_GetRadius` / `Model_GetRadiusBounds` |
| `fn_80096068` / `fn_800961AC` / `fn_80096254` | `Model_GetBounds` / `Model_GetBoundsRecorded` / `Model_GetXform` |
| `fn_800962FC` / `fn_8009643C` / `fn_800964E8` / `fn_80096578` | `Model_SetFrame` / `Model_GetFrame` / `Model_GetAnimLength` / `Model_SetSpeed` |
| `fn_80096630` / `fn_80096674` | `Model_SetDir` / `Model_GetDir` |
| `fn_800966B8` / `fn_80096804` / `fn_8009699C` | `Model_PlayAnim` / `Model_SwapAnim` / `Model_CrossFade` |
| `fn_80096B38` / `fn_80096BD8` / `fn_80096C5C` | `Model_SetDefaultSet` / `Model_GetSet` / `ModelAnim_Init` |
| `fn_8009700C` / `fn_80097080` / `fn_800970D0` / `fn_80097118` | `Model_IsVisible` / `Model_IsLoading` / `Model_IsLoaded` / `Model_IsInView` |
| `fn_80097338` / `fn_80097550` | `Model_DrawAfterimages` / `Model_SpawnAfterimage` |
| `fn_80097C08` / `fn_80097C80` | `Model_ResolveSet` / `JObj_BlendTree` |
| `fn_80098058` / `fn_80098124` / `fn_80098158` / `fn_80098298` | `BlendAngle` / `Lerp2` / `Anim_SetFrames` / `Anim_SetRate` |
| `fn_80098308` / `fn_80098520` / `fn_80098618` / `fn_800986C0` | `Model_AttachAnim` / `Model_AttachCamAnim` / `Model_SelectAnim` / `Model_TickAnim` |

## unit_80094AD8.c (screen fade)

Proposed unit name: `game/fade.c` (its own module: own state, own init as the last function, separate from `Cam_Init` in `game_init`). Renaming the unit means changing `splits.txt`, `configure.py` and the source/header file names together.

| Symbol | Proposed |
|---|---|
| `lbl_801BA990` / `lbl_800EC430` | `g_fade` (`FadeSlot[2]`) / `fade_screen_rect` |
| `fn_80094AD8` / `fn_80094B3C` | `Fade_IsActive` / `Fade_FramesLeft` |
| `fn_80094B88` / `fn_80094BD4` | `Fade_SetPaused` / `Fade_SetAutoIdle` (both return `int`) |
| `fn_80094C24` / `fn_80094D1C` / `fn_80094E50` | `Fade_DrawRect` / `Fade_UpdateSlot` / `Fade_Draw` |
| `fn_80094E8C` / `fn_80094EB4` / `fn_80094F40` | `Fade_Clear` / `Fade_Start` (returns `int`; `sys_init.c` declares it `void`) / `Fade_Init` |

## math.c and unit_800A2BA8.c

`unit_800A2BA8.c` is the particle-system init (`particle_init`); the evidence favours keeping it as its own unit.

| Symbol | Proposed |
|---|---|
| `fn_800A1FB8` / `fn_800A2080` / `fn_800A20F4` | `math_plane_intersect_line` / `math_plane_distance` / `math_plane_from_points` |
| `fn_800A222C` / `fn_800A2310` | `math_segment_intersect_2d` / `math_centroid` |
| `fn_800A24CC` / `fn_800A2514` / `fn_800A2570` | `math_view_depth` / `math_cam_to_world` / `math_image_plane_to_world` |
| `fn_800A2598` / `fn_800A2768` | `math_prim_to_view` / `math_world_to_view` |
| `fn_800A27F8` / `fn_800A2894` / `fn_800A28C8` / `fn_800A28F4` | `math_build_srt` / `math_mtx_translate_apply` (REL-only, in `force_active`) / `math_mtx_translate` / `math_mtx_euler` |
| `fn_800A2A30` / `fn_800A2A64` | `math_mtx_scale_apply` (REL-only, in `force_active`) / `math_mtx_scale` |
| `fn_800A2A90` / `fn_800A2ACC` / `fn_800A2B58` | `math_mtx_look_dir` / `math_dir_to_euler` / `math_atan2` |
| `fn_800A2BA8` / `lbl_801BC098` | `particle_init` / `particle_work` (`u8[0x620]`) |

## asset_path.c (TPL texture registry)

| Symbol | Proposed |
|---|---|
| `fn_8008F8D4` / `fn_8008FB24` / `fn_8008FC38` | `Asset_BindTexture` / `Asset_AllocTexMap` / `Asset_ResetTexMaps` |
| `fn_8008FC84` / `fn_8008FD14` / `fn_8008FDBC` | `Asset_GetImage` / `Asset_Release` / `Tpl_Unpack` |
| `fn_8008FE98` / `fn_8008FF08` / `fn_8009005C` | `Asset_OnLoaded` / `Asset_LoadFile` / `Asset_Load` |
| `fn_80090654` / `fn_80090724` | `Asset_OnPictureArchiveLoaded` / `Asset_LoadPictureArchive` |
| `fn_80090790` / `fn_8009087C` / `fn_80090918` | `Asset_Free` / `Asset_NewEntry` / `Game_Memset` |
| `fn_80090970` / `fn_800909F0` / `fn_80090AA8` / `fn_80090B94` | `Asset_FindLoaded` / `Asset_Find` / `Asset_Register` / `Asset_Init` |
| `lbl_801B7478` / `lbl_8018AD90` | `asset_state` / `asset_load_mode` |
| `lbl_8018AD98` / `lbl_8018ADBC` | `asset_path_formats` / `asset_archive_names` |
| `lbl_8018ADE0` / `lbl_8018AE00` / `lbl_8018AE28` | `asset_system_offsets` / `asset_event_offsets` / `asset_effect_offsets` |
| `lbl_800EBFE0` | `float_magic_2p52` (8 bytes; `symbols.txt` wrongly sizes it 0x118, the rest is nine path strings from `0x800EBFE8`) |

## sound_if.c

| Symbol | Proposed |
|---|---|
| `fn_800CA3C4` / `fn_800CA43C` | `Snd_Resume` / `Snd_Pause` |
| `fn_800CA4B4` / `fn_800CA4F4` | `Snd_GetVolA` / `Snd_SetVolA` (0x9nbb family, probably the SE slider) |
| `fn_800CA574` / `fn_800CA5B4` | `Snd_GetVolB` / `Snd_SetVolB` (0x8nbb family) |
| `fn_800CA634` / `fn_800CA674` | `Snd_GetStereo` / `Snd_SetStereo` |
| `fn_800CA6C4` / `fn_800CA714` / `fn_800CA764` | `Snd_Fade` / `Snd_Play` / `Snd_IsDone` |
| `fn_800CA7BC` / `fn_800CA814` | `Snd_PlayInGroup` / `Snd_GroupLoaded` |
| `fn_800CA88C` / `fn_800CA944` | `Snd_GetCues` / `Snd_LoadCues` |
| `fn_800CAAFC` / `fn_800CAB1C` / `fn_800CABE8` | `Snd_LoadBank` / `Snd_SetGroupBank` / `Snd_IsActive` |
| `fn_800CAC0C` / `fn_800CAC84` / `fn_800CAD98` / `fn_800CAE14` | `Snd_Shutdown` / `Snd_Poll` / `Snd_Init` / `Snd_ResetState` |
| `lbl_801C1060` / `lbl_8018CBA0` | `snd_if` / `snd_cue_stems` |

## unit_8002D674.c (mission hub scene)

Proposed unit name: `game/hub.c`. Replace dtk's two `.bss` symbols (`0x80195DC8` size 0x1B4 and the 0x104 one) with the five objects listed in `docs/game-structs.md` 4.15.

| Symbol | Proposed |
|---|---|
| `fn_8002D674` / `fn_8002D8F8` / `fn_8002E050` | `Hub_DrawIntroText` / `Hub_DrawOptions` / `Hub_InitOptions` |
| `fn_8002E1C4` / `fn_8002E738` / `fn_8002F0EC` | `Hub_UpdateMenu` / `Hub_ScriptStep` / `Hub_OnScriptLoaded` |
| `fn_8002F1CC` / `fn_8002F1D8` / `fn_8002F200` | `Hub_GetScript` / `Hub_Exit` / `Hub_Update` |
| `fn_8002F4F4` / `fn_8002FDA8` / `fn_8002FDAC` | `Hub_DrawHud` / `Hub_Draw3D` (empty) / `Hub_Enter` |
| `0x80195DC8` / `0x80195F7C` / `0x80195FB8` / `0x80196068` / `0x8019606C` | `g_hub` / `g_hub_script` / `hub_panel` / `hub_panel_cur` / `hub_icon_state` |
| `0x80182330` | `g_hub_icons` |

Prototype notes: `fn_800ACB0C(style, x, y, w, h, alpha)` and `fn_800ABB84(id, x, y, sx, sy, alpha)` take alpha last (`save.c` declares alpha second; same code only because it passes a constant: unify). `fn_8002CC58`/`fn_8002CBC8` are `(u8* p, u8 limit, u8 step)`.

## unit_8009C110.c (scene and frame core)

`lbl_801BBC70` is `g_sys` (`GameSysState`; `game.h` already `#define`s it). dtk's `lbl_801BBC68` is two 4-byte statics (`dbg_x`, `dbg_y`); `.data` `lbl_8018C140`/`144` are `dbg_vx`/`dbg_vy`. These names refine the `main.c` section above.

| Symbol | Proposed |
|---|---|
| `fn_8009C110` / `fn_8009C148` / `fn_8009C208` | `sys_scene_get` / `scene_exit` / `scene_exit_sound` |
| `fn_8009C268` / `fn_8009C598` / `fn_8009C6E0` / `fn_8009C72C` | `scene_update` / `scene_draw_hud` / `scene_draw_3d_hudcam` / `scene_draw_3d` |
| `fn_8009CB8C` / `fn_8009CFD0` / `fn_8009D048` | `map_stage_setup` / `scene_unload_assets` / `scene_register_assets` |
| `fn_8009D180` / `fn_8009D3B0` / `fn_8009D51C` | `scene_enter` / `scene_reset_common` / `scene_switch` |
| `fn_8009D660` / `fn_8009D6D4` / `fn_8009D764` | `scene_request_pop` / `scene_request_push` / `scene_request_replace` |
| `fn_8009D7F4`..`fn_8009D8F4` | `sys_paused_get/set`, `sys_disc_error_get/set`, `sys_step_get/set`, `sys_lockstep_get/set`, `sys_flag80_get` |
| `fn_8009D914` / `fn_8009D924` / `fn_8009D948` / `fn_8009D960` | `sys_frame_retraces_get` / `_set` / `sys_frame_count_inc` / `_get` |
| `fn_8009D970` / `fn_8009E094` | `vi_retrace_callback` / `vi_wait_frame` |
| `fn_8009E100` / `fn_8009E130` / `fn_8009E150` | `frame_end_xfb` / `frame_end_hsd` / `frame_begin` |
| `fn_8009D9A8` / `fn_8009DB5C` / `fn_8009DD88` / `fn_8009E018` | `fade_screen_text` / `pause_overlay_draw` / `disc_error_draw` / `disc_status_map` |
| `fn_8009E1A8` / `fn_8009E1C4` / `fn_8009E1E8` / `fn_8009E1F8` / `fn_8009E22C` | `dbg_rect_enabled` / `dbg_overlay_set` / `dbg_overlay_get` / `dbg_var_set` / `dbg_var_get` |
| `fn_8009E25C` / `fn_8009E26C` / `fn_8009E2AC` / `fn_8009E440` | `sys_save_busy` / `card_screen_draw` / `card_screen_step` / `card_screen_start` |
| `fn_8009E4CC` / `fn_8009EC5C` / `fn_8009ED44` / `fn_8009EEB4` | `scene_neg_update` / `dbg_format_value` / `dbg_menu_draw` / `sys_init` |

## model.c (batch 2)

Refines the batch 1 table above where they overlap.

| Symbol | Proposed |
|---|---|
| `fn_800979D0` | `model_blob_shadow` |
| `fn_80098C0C` / `fn_80098C28` / `fn_80098D90` / `fn_80098F84` / `fn_8009903C` | `model_pass_end` / `model_pass_clear_quad` / `model_pass_composite` / `model_pass_capture` / `model_pass_begin` |
| `fn_80099090` / `fn_80099190` | `model_bounds_joint_cb` / `model_set_shadow_flag` |
| `fn_8009927C` / `fn_800996B8` / `fn_800997A4` / `fn_80099958` / `fn_80099D64` | `model_draw` / `model_draw_queued_cb` / `model_draw_queue` / `model_draw_request` / `model_draw_request_default` |
| `fn_80099DB4` / `fn_8009A25C` / `fn_8009A29C` / `fn_8009A2DC` / `fn_8009A39C` | `model_update` / `model_get_index` / `model_get_id` / `model_release_resources` / `model_find_joint` |
| `fn_8009A4C4` / `fn_8009A59C` / `fn_8009A758` | `model_shapeanim_length` / `model_matanim_length` / `model_anim_length` |
| `fn_8009A7E8` / `fn_8009A924` | `model_joint_pe_defaults` / `model_retev_tree` |
| `fn_8009AA04` / `fn_8009AD58` / `fn_8009ADB4` / `fn_8009AE0C` | `model_mobj1_make_texp` / `model_mobj1_init` / `model_mobj0_load` / `model_mobj0_init` |
| `fn_8009AE68` / `fn_8009AF34` / `fn_8009AF68` / `fn_8009B20C` / `fn_8009B2C8` | `model_build_joints` / `model_load_camera` / `model_parse_archive` / `model_load_done` / `model_request_load` |
| `fn_8009B414` / `fn_8009B610` / `fn_8009B7FC` / `fn_8009BC54` | `model_load` / `model_scene_load_done` / `model_load_scene` / `model_empty` |
| `fn_8009BD44` / `fn_8009BE24` / `fn_8009BFD0` | `model_reset_state` / `model_create` / `model_init_all` |
| `lbl_8018AEA0` / `lbl_8018AEF4` / `lbl_8018AF48` / `lbl_8018AF4C` | `g_mobj0_info` / `g_mobj1_info` / `g_model_category_starts` (one array `{0,0x14,0x28,0}`) / `g_pe_default_table` |
| `lbl_8018B69C` / `lbl_8018C0C4` / `lbl_8018C13C` | `g_arena_scene_offsets` / `g_stage_scene_offsets` / `g_model_gray` |
| `lbl_801BA9A8` / `lbl_801BA9AC` / `lbl_801BA9B0` | `g_model_building` / `g_model_pass_active` / `g_model_bounds_box` |

## effect_module.c (effect REL loader)

| Symbol | Proposed |
|---|---|
| `lbl_801BF220` | `g_effect_modules` (`EffectModuleState`, 0x1C8) |
| `fn_800A8684` / `fn_800A8694` / `fn_800A86A4` / `fn_800A86B4` | `effect_get_arg_c` / `effect_set_arg_c` / `effect_get_arg_b` / `effect_set_arg_b` (the getters are REL-only, in `force_active`) |
| `fn_800A86C4` / `fn_800A8750` / `fn_800A879C` | `effect_set_delay` / `effect_slot_age` / `effect_slot_result` |
| `fn_800A87E4` / `fn_800A88F0` / `fn_800A8974` | `effect_slots_status` / `effect_slot_status` / `effect_slot_set_pause` |
| `fn_800A89F4` / `fn_800A8A7C` | `effect_free_slots` / `effect_slot_free` |
| `fn_800A8BA8` / `fn_800A8D74` / `fn_800A8D9C` | `effect_start` / `effect_start_simple` / `effect_update` |
| `fn_800A8F48` / `fn_800A90AC` / `fn_800A93E0` / `fn_800A9498` | `effect_module_read_done` / `effect_module_load` / `effect_module_mark_idle` / `effect_module_revive` |
| `fn_800A9504` / `fn_800A95EC` / `fn_800A9700` | `effect_module_find` / `effect_module_unload` / `effect_module_search` |
| `fn_800A9830` / `fn_800A98C4` | `effect_module_set_dir` / `effect_module_init` |
