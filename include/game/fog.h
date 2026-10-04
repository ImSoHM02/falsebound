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
 * The fog the game is currently using, one instance at 0x801BCA00 (.bss; the
 * unit's .bss range is 0x80 bytes: fn_800A4F40 clears only the first 0x64 and no
 * code reads past 0x64, and the next unit's .bss (card_data) starts at 0x801BCA80,
 * so the tail is explicit padding to keep that address; an `align:32` hint on
 * card_data's .bss in splits.txt would be the other way to get the same layout). The first member is the descriptor HSD_FogLoadDesc reads, the
 * second the optional screen-space adjustment it points at. Confidence: high
 * (every field is written by fn_800A4D38 and read by fn_800A4CD8).
 */
typedef struct GameFogState {
    /* 0x00 */ HSD_FogDesc desc;      /* type (GXFogType, mapped from the stage's 0..5), adj pointer or NULL, start, end, colour */
    /* 0x14 */ HSD_FogAdjDesc adj;    /* flags stay 0 (see fn_800A4F40); center/width and the projection are filled when given */
    /* 0x5C */ u8 stage_type;         /* the type as passed in (0..5), before the GXFogType mapping */
    /* 0x5D */ u8 pad[3];
    /* 0x60 */ HSD_Fog* fog;          /* the HSD fog object built from desc, NULL when fog is off */
    /* 0x64 */ u8 unused[0x1C];       /* nothing touches it; pads the object to the unit's 0x80-byte .bss range, see below */
} GameFogState;                       /* size 0x80 */

extern GameFogState game_fog;

/* 0x800A4CB0: turns fog off (HSD_FogSet(NULL)); returns 1. */
int fn_800A4CB0(void);

/*
 * 0x800A4CD8: applies the current fog to the current camera. When the fog has
 * a screen-space adjustment its matrix is refreshed from the current GX
 * projection first (fn_80093180). Returns 0 when there is no fog object, else 1.
 */
int fn_800A4CD8(void);

/*
 * 0x800A4D38: replaces the current fog. type is the stage's fog type 0..5
 * (0 = off; 1..5 map to GX fog types 2, 4, 5, 6, 7); anything else returns 0,
 * as does a NULL colour. The previous HSD fog object is released first. A
 * non-negative center or width (both are used) adds a screen-space adjustment
 * taken from the current projection. Returns 1.
 */
int fn_800A4D38(int type, GXColor* color, int center, int width, f32 start, f32 end);

/* 0x800A4ED8: drops one reference to the fog object and destroys it when it was the last. */
void fn_800A4ED8(HSD_Fog* fog);

/* 0x800A4F18: fn_800A4D38 without a screen-space adjustment (centre and width -1). */
int fn_800A4F18(int type, GXColor* color, f32 start, f32 end);

/* 0x800A4F40: boot-time reset of game_fog (clears the first 0x64 bytes); returns 1. */
int fn_800A4F40(void);

#endif /* GAME_FOG_H */
