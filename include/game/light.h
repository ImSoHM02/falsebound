/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Game-side light and shadow layer (src/game/light.c): eight light slots on
 * top of HSD_LObj, an optional shadow map per slot, and the render-to-texture
 * pre-pass that draws the shadow casters (light_shadow_prepass, called from frame_begin).
 */
#ifndef GAME_LIGHT_H
#define GAME_LIGHT_H

#include <dolphin/gx/GXStruct.h>
#include <dolphin/mtx.h>
#include <dolphin/types.h>
#include <sysdolphin/baselib/lobj.h>
#include <sysdolphin/baselib/shadow.h>
#include <sysdolphin/baselib/wobj.h>

/* Number of light slots (the table at 0x801BC6C0 has 8 entries of 0x68 bytes). */
#define LIGHT_SLOT_COUNT 8

/*
 * Slot type, stored in GameLight.type. The type decides which HSD light class
 * the slot is rebuilt as (light_remove .. light_set_spot_attn, one creator per type, in
 * descending type order in the unit) and which fields light_restore copies.
 */
typedef enum GameLightType {
    GAMELIGHT_NONE = 0,
    GAMELIGHT_AMBIENT = 1,    /* color only */
    GAMELIGHT_INFINITE = 2,   /* color + position (direction) */
    GAMELIGHT_POINT = 3,      /* + HSD_LightPointDesc (distance attenuation) */
    GAMELIGHT_POINT_ATTN = 4, /* + HSD_LightAttn (full attenuation) */
    GAMELIGHT_SPOT = 5,       /* + interest and HSD_LightSpotDesc */
    GAMELIGHT_SPOT_ATTN = 6   /* + interest and HSD_LightAttn */
} GameLightType;

/*
 * One light slot, 0x68 bytes. The first 0x5C bytes are the descriptor that
 * HSD_LObjLoadDesc reads: desc.position / desc.interest point at the embedded
 * WObj descriptors and desc.u points at u (HSD_LightPointDesc,
 * HSD_LightSpotDesc or HSD_LightAttn, depending on the type). light_restore also
 * takes a GameLight as its source description, using flags, color, position,
 * interest, u and type.
 */
typedef union GameLightParams {
    HSD_LightPointDesc point; /* type 3 */
    HSD_LightSpotDesc spot;   /* type 5 */
    HSD_LightAttn attn;       /* types 4 and 6 */
} GameLightParams;            /* size 0x18 */

typedef struct GameLight {
    /* 0x00 */ HSD_LightDesc desc;
    /* 0x1C */ HSD_WObjDesc position;
    /* 0x30 */ HSD_WObjDesc interest;
    /* 0x44 */ GameLightParams u;
    /* 0x5C */ u8 type; /* GameLightType */
    /* 0x60 */ HSD_Shadow* shadow;
    /* 0x64 */ HSD_LObj* lobj;
} GameLight; /* size 0x68 */

int light_shadow_drawn(void);              /* 1 when the last light_shadow_prepass pass rendered at least one shadow map */
int light_shadow_prepass(void);              /* render-to-texture pre-pass: shadow maps of all active lights */
void light_set_shadow_blur(f32 strength);     /* shadow blur strength, clamped to [0, 10] */
void light_set_shadow_blur_passes(int passes);       /* shadow blur passes, clamped to [0, 10] */
void light_set_shadow_cull_dist(f32 distance);     /* camera distance limit for shadow casters (0 = unlimited) */
int light_lobj_remove_current(HSD_LObj* lobj);    /* drop lobj from the current light set, rebuild the setup */
int light_end(int slot);          /* same for a slot (an invalid slot clears the whole set) */
int light_lobj_add_current(HSD_LObj* lobj);    /* add lobj to the current light set */
int light_begin(int slot);          /* same for a slot (an invalid slot adds every light) */
int light_set_attn(int slot, f32* attn);                  /* slot types 4 and 6: HSD_LObjSetAttn from 6 floats */
int light_set_spot_desc(int slot, HSD_LightSpotDesc* spot);    /* slot type 5 */
int light_set_point_desc(int slot, HSD_LightPointDesc* point);  /* slot type 3 */
int light_set_interest(int slot, Vec3* interest);             /* slot types 5 and 6 */
int light_set_position(int slot, Vec3* position);             /* slot types 2 and up */
int light_set_color(int slot, GXColor* color);             /* any used slot */
int light_set_flags(int slot, int flags);                  /* diffuse/specular/alpha flags */
int light_restore(int slot, GameLight* src);             /* set a slot from a description, rebuilding it when the type changes */
GameLight* light_get(int slot);                      /* the slot when it is in use, else NULL */
HSD_Shadow* light_shadow_create(int active, int frustum, u8* rgb, u16 width, u16 height); /* allocate a shadow map */
HSD_Shadow* light_shadow_create_default(int active, int frustum, u8* rgb);                        /* same, 512 x 512 */
int light_set_spot_attn(int slot, int flags, GXColor* color, Vec3* position, Vec3* interest, HSD_LightAttn* attn); /* type 6 */
int light_set_spot(int slot, int flags, GXColor* color, Vec3* position, Vec3* interest, HSD_LightSpotDesc* spot); /* type 5 */
int light_set_point_attn(int slot, int flags, GXColor* color, Vec3* position, HSD_LightAttn* attn);                 /* type 4 */
int light_set_point(int slot, int flags, GXColor* color, Vec3* position, HSD_LightPointDesc* point);           /* type 3 */
int light_set_infinite(int slot, int flags, GXColor* color, Vec3* position);                                      /* type 2 */
int light_set_ambient(int slot, int flags, GXColor* color);                                                      /* type 1 */
int light_remove(int slot);                                                                                 /* type 0: remove */
int light_init(void);                                                                                     /* init the slots */

#endif /* GAME_LIGHT_H */
