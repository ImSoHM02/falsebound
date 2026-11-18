/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Game-side fog layer (src/game/fog.c, 0x800A4CB0-0x800A4F74): one fog
 * description that the game keeps next to the HSD_Fog object built from it,
 * and the wrappers that apply it (HSD_FogSet / HSD_FogLoadDesc).
 */
#ifndef GAME_FOG_H
#define GAME_FOG_H

#include <dolphin/types.h>
#include <dolphin/gx/GXStruct.h>
#include <sysdolphin/baselib/fog.h>

/*
 * The fog the game is currently using, one instance at 0x801BCA00 (.bss). The
 * first member is the descriptor HSD_FogLoadDesc reads, the second the optional
 * screen-space range adjustment it points at. fog_init clears the first 0x64
 * bytes at boot. The unit's .bss range is 0x80 bytes and the next unit's .bss
 * (card_data) starts at 0x801BCA80. So the tail is explicit padding that keeps
 * that address (an `align:32` hint on card_data's .bss in splits.txt would give
 * the same layout). Every field is written by fog_set and read by fog_apply.
 */
typedef struct GameFogState {
    /* 0x00 */ HSD_FogDesc desc;      /* type (GXFogType, mapped from the stage's 0..5), adj pointer or NULL, start,
                                         end, colour */
    /* 0x14 */ HSD_FogAdjDesc adj;    /* flags are never set (cleared by fog_init), so HSD_FogSet ignores the
                                         adjustment; center/width/projection are filled only when a caller passes a
                                         center or width >= 0, which none does */
    /* 0x5C */ u8 stage_type;         /* the type as passed in (0..5), before the GXFogType mapping */
    /* 0x5D */ u8 pad[3];
    /* 0x60 */ HSD_Fog* fog;          /* the HSD fog object built from desc, NULL when fog is off */
    /* 0x64 */ u8 unused[0x1C];       /* nothing touches it; pads the object to the unit's 0x80-byte .bss range */
} GameFogState;                       /* size 0x80 */

extern GameFogState game_fog;

/* 0x800A4CB0: turns fog off (HSD_FogSet(NULL)); returns 1. */
int fog_disable(void);

/*
 * 0x800A4CD8: applies the current fog to the current camera. When the fog has
 * a screen-space adjustment its matrix is refreshed from the current GX
 * projection first (cam_get_projection_mtx44). Returns 0 when there is no fog object, else 1.
 */
int fog_apply(void);

/*
 * 0x800A4D38: replaces the current fog. type is the stage's fog type 0..5
 * (0 = off; 1..5 map to GX_FOG_LIN, EXP, EXP2, REVEXP, REVEXP2). Anything else
 * returns 0, as does a NULL colour. The previous HSD fog object is released
 * first. When center or width is non-negative, both are stored and the current
 * GX projection is captured as the adjustment's matrix. start/end are the fog
 * range in view-space units. HSD_FogSet passes them to GXSetFog together with
 * the current camera's near and far plane. Returns 1.
 */
int fog_set(int type, GXColor* color, int center, int width, f32 start, f32 end);

/* 0x800A4ED8: drops one reference to the fog object and destroys it when it was the last. */
void fog_release(HSD_Fog* fog);

/* 0x800A4F18: fog_set without a screen-space adjustment (centre and width -1). */
int fog_set_simple(int type, GXColor* color, f32 start, f32 end);

/* 0x800A4F40: boot-time reset of game_fog (clears the first 0x64 bytes); returns 1. */
int fog_init(void);

#endif /* GAME_FOG_H */
