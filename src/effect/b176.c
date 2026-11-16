/* Effect module b176: see effect/effect.h and docs/effect-lib.md. Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0xA9C */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x1104 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x1678 */
#include "effect/lib/spline/fx_splines_step.inc" /* not called: stripped; its uv table stays in the pool */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x1CDC */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x2508 */
#include "effect/lib/tail/fx_tails_step.inc" /* not called: the linker strips it; its uv tables stay in the pool */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x2A80 */
#include "effect/lib/strip/fx_strips_step.inc" /* not called: stripped; its uv table stays in the pool */
#include "effect/lib/common/light_step_c.inc"
#include "effect/lib/tail/fx_tails2_step.inc" /* @text 0x309C */
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xA6C) */

/*
 * The state of effect b176 (a burst, five discs, four beams, tails that fly from the second
 * target toward the first in four waves, and debris, with a light), in the slot's work area.
 * It is an image of nothing on disc: the module lays it out itself (0x34EC bytes, cleared
 * when the effect starts).
 */
typedef struct B176Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex0;
    /* 0x0014 */ GameTexBuf* tex1;
    /* 0x0018 */ GameTexBuf* tex2;
    /* 0x001C */ GameTexBuf* tex3;
    /* 0x0020 */ FxDebris debris[120];
    /* 0x1880 */ FxDisc discs[5];
    /* 0x19C0 */ FxBeam beams[4];
    /* 0x1AD0 */ FxTail2 tails[24];
    /* 0x20D0 */ FxBurst burst;
    /* 0x33C8 */ FxLight light;
    /* 0x33EC */ u8 noise[256];
} B176Work;

s32 _unresolved(B176Work* w, s32 cmd)
{
    GfxOT* ot;
    Vec centres[2];
    Vec tgt_centre;
    Vec src_front;
    GXColor col;
    f32 dx;
    f32 dz;
    f32 len;
    s32 i;
    s32 k;
    s32 tick;
    s32 fired;
    s32 slot;
    u8 ddly;
    s32 lifetime;
    u8* noise_p;

    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return EFFECT_RESULT_DONE;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B176Work));
        w->target = effect_get_arg_c();
        w->source = effect_get_arg_b();
        battle_model_center(w->target, &tgt_centre);
        if (tgt_centre.z >= 0.0f) {
            w->scale = -1.0f;
        } else {
            w->scale = 1.0f;
        }
        noise_p = w->noise;
        for (i = 0; i < 256; i++) {
            *noise_p = (rand() >> 4) & 0xFF;
            noise_p++;
        }
        w->tex0 = (GameTexBuf*)asset_get_image(4, 0, 0x2B);
        w->tex1 = (GameTexBuf*)asset_get_image(4, 0, 0x26);
        w->tex2 = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
        w->tex3 = (GameTexBuf*)asset_get_image(4, 0, 0x36);
        battle_model_set_attach_joint(w->target, 0, 0x2E);
        battle_model_set_attach_joint(w->target, 1, 0x31);
        battle_model_set_attach_joint(w->target, 2, 0x41);
        battle_model_set_attach_joint(w->target, 3, 0x44);
        w->burst.mode = dbg_var_get(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0x53;
        w->burst.kind[0] = 2;
        return 0;
    }
    w->frame++;
    fired = 0;
    switch (w->frame) {
    case 0x52:
    case 0x5A:
    case 0x61:
    case 0x68:
        fired = 1;
        battle_model_front_point(w->source, &src_front);
        src_front.y = 13.0f;
        for (k = 0; k < 5; k++) {
            slot = fx_find_free_tail2(w->tails, 24);
            if (slot >= 0) {
                w->tails[slot].life_max = 0x16;
                w->tails[slot].life = 0x16;
                w->tails[slot].delay = k * 2;
                w->tails[slot].flags = 3;
                w->tails[slot].tex = w->tex1;
                w->tails[slot].variant = 0;
                w->tails[slot].nseg = 0x23;
                w->tails[slot].seed = (rand() >> 4) & 0xFF;
                w->tails[slot].table = w->noise;
                w->tails[slot].scale = 0.800000012f;
                w->tails[slot].zscale = 3.5f;
                w->tails[slot].length = 1.0f;
                w->tails[slot].dlength = 0.0f;
                w->tails[slot].fade = 8;
                w->tails[slot].color_a = (GXColor){ 0xC0, 0x08, 0x18, 0x80 };
                w->tails[slot].color_b = (GXColor){ 0xC0, 0x08, 0x18, 0x40 };
                w->tails[slot].pos = src_front;
                battle_model_center(w->target, &centres[0]);
                battle_model_center(w->source, &centres[1]);
                dx = centres[0].x - centres[1].x;
                dz = centres[0].z - centres[1].z;
                len = fx_sqrtf(dx * dx + dz * dz);
                w->tails[slot].rot.x = fx_atan2(len, 0.0f);
                w->tails[slot].rot.y = fx_atan2(dx, dz);
                w->tails[slot].rot.z = 0.0f;
                switch (w->frame) {
                case 0x52:
                    w->tails[slot].rot.x -= 0.785398185f;
                    w->tails[slot].rot.y += 0.872664630f;
                    break;
                case 0x5A:
                    w->tails[slot].rot.x -= 0.610865295f;
                    w->tails[slot].rot.y -= 0.872664630f;
                    break;
                case 0x61:
                    w->tails[slot].rot.y += 0.872664630f;
                    break;
                case 0x68:
                    w->tails[slot].rot.y -= 0.872664630f;
                    break;
                }
            }
        }
        slot = fx_find_free_disc(w->discs, 5);
        if (slot >= 0) {
            w->discs[slot].life_max = 6;
            w->discs[slot].life = 6;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0x80;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = (GXColor){ 0x00, 0x00, 0x00, 0x00 };
            w->discs[slot].c2 = (GXColor){ 0xF0, 0xF0, 0xF0, 0xF0 };
            w->discs[slot].radius = 45.0f;
            w->discs[slot].width = 0.0f;
            w->discs[slot].dradius = 0.0f;
            w->discs[slot].pos = src_front;
        }
        if (w->frame == 0x52) {
            slot = fx_find_free_disc(w->discs, 5);
            if (slot >= 0) {
                w->discs[slot].life_max = 0x2A;
                w->discs[slot].life = 0x2A;
                w->discs[slot].delay = 0;
                w->discs[slot].flags = 4;
                w->discs[slot].nseg = 9;
                w->discs[slot].c1 = (GXColor){ 0x80, 0x60, 0x00, 0x00 };
                w->discs[slot].c2 = (GXColor){ 0x80, 0x80, 0x80, 0x80 };
                w->discs[slot].radius = 16.0f;
                w->discs[slot].width = 2.0f;
                w->discs[slot].dradius = 0.0f;
                w->discs[slot].pos = src_front;
            }
        }
        for (k = 0; k < 30; k++) {
            slot = fx_find_free_debris(w->debris, 120);
            if (slot >= 0) {
                ddly = (rand() >> 4) & 7;
                lifetime = ((rand() >> 4) & 7) + 0x1C;
                w->debris[slot].life_max = lifetime;
                w->debris[slot].life = lifetime;
                w->debris[slot].delay = ddly;
                w->debris[slot].flags = 1;
                w->debris[slot].tex = w->tex1;
                w->debris[slot].variant = 0;
                w->debris[slot].blend = 1;
                w->debris[slot].color = (GXColor){ 0xC0, 0x08, 0x18, 0x80 };
                w->debris[slot].size = 1.60000002f;
                w->debris[slot].dsize = -0.0299999993f;
                w->debris[slot].accel = -0.0599999987f;
                w->debris[slot].pos = src_front;
                w->debris[slot].vel.x = (f32)((rand() >> 4) % 210 - 0x69) / 100.0f;
                w->debris[slot].vel.y = 0.899999976f + (f32)((rand() >> 4) % 220 - 0x6E) / 100.0f;
                w->debris[slot].vel.z = (f32)((rand() >> 4) % 210 - 0x69) / 100.0f;
            }
        }
        slot = fx_find_free_beam(w->beams, 4);
        if (slot >= 0) {
            w->beams[slot].life_max = 0x14;
            w->beams[slot].life = 0x14;
            w->beams[slot].delay = 0;
            w->beams[slot].flags = 2;
            w->beams[slot].c0 = (GXColor){ 0x80, 0x60, 0x00, 0x00 };
            w->beams[slot].c1 = (GXColor){ 0x80, 0x80, 0x80, 0x80 };
            w->beams[slot].nseg = 0x28;
            w->beams[slot].seed = (rand() >> 4) & 0xFF;
            w->beams[slot].table = w->noise;
            w->beams[slot].scale = 3.29999995f;
            w->beams[slot].half = 0.899999976f;
            w->beams[slot].zscale = 1.29999995f;
            w->beams[slot].pos = src_front;
            w->beams[slot].drot.y = 0.0349065848f;
        }
        w->light.life_max = 8;
        w->light.life = 8;
        w->light.delay = 3;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 4.0f;
        w->light.color = (GXColor){ 0xFF, 0xC0, 0x80, 0xFF };
        w->light.pos = src_front;
        break;
    case 0x98:
        return EFFECT_RESULT_DONE;
    }
    fx_light_step_c(&w->light, &col);
    fx_burst_step(&w->burst, ot, w->frame);
    fx_discs_step(w->discs, ot, 5);
    fx_beams_step(w->beams, ot, 4);
    fx_tails2_step(w->tails, ot, 24);
    fx_debris_step(w->debris, ot, 120);
    return fired != 0;
}
