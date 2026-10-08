/*
 * Effect module b018. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/wave/fx_wave_init.inc" /* @text 0x458 */
/* @text 0xBD4 fn_68_BD4 (size 0x1F8) */

/*
 * The start state of the angle ring of effect b018 (an image of nothing on disc, laid out by the module):
 * 128 angles spread round the ring, 128 zeroed phases, the ring's constants and two colours.
 */
typedef struct B018Ring {
    /* 0x000 */ GameTexBuf* tex;
    /* 0x004 */ u8 pad4[0xC];
    /* 0x010 */ s32 f10;
    /* 0x014 */ s32 f14;
    /* 0x018 */ s32 f18;
    /* 0x01C */ s32 ang[128];
    /* 0x21C */ s16 phase[128];
    /* 0x31C */ s32 f31c;
    /* 0x320 */ s32 f320;
    /* 0x324 */ f32 f324;
    /* 0x328 */ f32 f328;
    /* 0x32C */ f32 f32c;
    /* 0x330 */ s32 f330;
    /* 0x334 */ f32 f334;
    /* 0x338 */ s16 h338;
    /* 0x33A */ s16 h33a;
    /* 0x33C */ s16 h33c;
    /* 0x33E */ s16 h33e;
    /* 0x340 */ s16 h340;
    /* 0x342 */ s16 h342;
    /* 0x344 */ u8 col0[4];
    /* 0x348 */ u8 col1[4];
} B018Ring;

static s32 fn_68_BD4(void* unused0, s32 unused1, B018Ring* w)
{
    s32 i;

    w->tex = (GameTexBuf*)fn_8008FC84(4, 0, 0x26);
    w->f10 = 0;
    w->f18 = 1;
    w->f14 = 0;
    for (i = 0; i < 128; i++) {
        w->ang[i] = (i * -0x5800) / 128;
        w->phase[i] = 0;
    }
    w->f31c = 0x300;
    w->f320 = 0x3C;
    w->f324 = 24.0f;
    w->f328 = 0.4f;
    w->f32c = 0.1f;
    w->f330 = 0x600;
    w->f334 = 0.0f;
    w->f334 = 0.0f;
    w->h338 = 0x20;
    w->h33a = 0x20;
    w->h33c = 0;
    w->h33e = 0;
    w->h340 = 0x20;
    w->h342 = 0x20;
    w->col0[0] = 0x40;
    w->col0[1] = 0x40;
    w->col0[2] = 0x80;
    w->col0[3] = 0xFF;
    w->col1[0] = 0x40;
    w->col1[1] = 0x40;
    w->col1[2] = 0x80;
    w->col1[3] = 0xFF;
    return w->tex ? 0 : 5;
}

#include "effect/lib/line/fx_line_quads.inc" /* @text 0xDCC */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x11D0 */
#include "effect/lib/wave/fx_wave_update.inc" /* @text 0x1430 */
#include "effect/lib/wave/fx_wave_rings16_pts.inc" /* @text 0x2030 */
#include "effect/lib/wave/fx_wave_rings16_draw.inc" /* @text 0x233C */
#include "effect/lib/wave/fx_wave_rings16.inc" /* @text 0x2790 */
#include "effect/lib/wave/fx_wave_discs_draw.inc" /* @text 0x29BC */
#include "effect/lib/wave/fx_wave_fields.inc" /* @text 0x2DE4 */
#include "effect/lib/wave/fx_wave_fields_draw.inc" /* @text 0x30AC */
#include "effect/lib/wave/fx_wave_helices.inc" /* @text 0x33E0 */
#include "effect/lib/wave/fx_wave_helices_draw.inc" /* @text 0x36B8 */
#include "effect/lib/wave/fx_wave_table.inc" /* @text 0x3A14 */
#include "effect/lib/wave/fx_wave_table_draw.inc" /* @text 0x3B28 */
#include "effect/lib/wave/fx_wave_ring.inc" /* @text 0x3F0C */
#include "effect/lib/wave/fx_wave_ring_draw.inc" /* @text 0x40E8 */
#include "effect/lib/wave/fx_wave_shape.inc" /* @text 0x43FC */
#include "effect/lib/wave/fx_wave_shape_draw.inc" /* @text 0x45C0 */
#include "effect/lib/trail/fx_trails_step.inc" /* @text 0x48CC */
#include "effect/lib/trail/fx_trails_place.inc" /* @text 0x4A64 */
#include "effect/lib/trail/fx_trails_draw.inc" /* @text 0x4C20 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x428) */
