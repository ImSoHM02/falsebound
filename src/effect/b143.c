/* Effect module b143: see effect/effect.h and docs/effect-lib.md. Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
/* The writable colour tables of _unresolved live in .rodata with the literal pool (docs/effect-lib.md, "Writable colour statics"). */
#ifdef __MWERKS__
#pragma section data_type ".rodata" ".rodata"
#endif

#include "effect/lib/pool_head_a.inc"
#include "effect/lib/common/light_step.inc"

#include "effect/lib/prim/fx_blur_step.inc" /* @text 0xD44 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x1438 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x1C64 */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x21DC */
#include "effect/lib/debris/fx_cones_step.inc" /* @text 0x27F8 */
#include "effect/lib/ring/fx_loops_step.inc" /* @text 0x2E38 */
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xD14) */

/*
 * The state of effect b143 (a burst of debris, ground discs, beams, swelling ellipses and loops round the two
 * target models, with a zoom blur and a light), in the slot's work area. It is an image of nothing on disc:
 * the module lays it out itself (0x33BC bytes, cleared when the effect starts).
 */
typedef struct B143Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 side;
    /* 0x0010 */ GameTexBuf* tex[6];
    /* 0x0028 */ FxDebris debris[80];
    /* 0x1068 */ FxCone cones[32];
    /* 0x16E8 */ FxDisc discs[34];
    /* 0x1F68 */ FxBeam beams[34];
    /* 0x2870 */ FxBlur blur[2];
    /* 0x2898 */ FxLoop loops[32];
    /* 0x3298 */ FxLight light;
    /* 0x32BC */ u8 noise[256];
} B143Work;

/* The work area comes in as a byte pointer that is reused as the noise cursor (as in b059). */
s32 _unresolved(u8* np, s32 cmd)
{
    static GXColor c_blur = { 0x60, 0x60, 0xA0, 0x28 };
    static GXColor c_beam1a = { 0x80, 0x80, 0x00, 0x00 };
    static GXColor c_beam1b = { 0x80, 0x80, 0x80, 0x20 };
    static GXColor c_disc1a = { 0x00, 0x00, 0xC0, 0x40 };
    static GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_cone = { 0x80, 0x80, 0x80, 0x40 };
    static GXColor c_loopa = { 0x00, 0x40, 0x80, 0x00 };
    static GXColor c_loopb = { 0x00, 0x40, 0x80, 0x38 };
    static GXColor c_light = { 0x40, 0x60, 0xFF, 0xFF };
    static GXColor c_debris = { 0x60, 0x60, 0x80, 0x80 };
    static GXColor c_beam2a = { 0x00, 0x00, 0x80, 0x00 };
    static GXColor c_beam2b = { 0x80, 0x80, 0x80, 0x30 };
    static GXColor c_disc2a = { 0x00, 0x00, 0x80, 0x00 };
    static GXColor c_disc2b = { 0x90, 0x90, 0x90, 0x50 };
    Vec tgt_centre;
    Vec pos_tmp;
    FxLoop* loop;
    FxCone* cone;
    s32 i;
    s32 j;
    s32 slot;
    s32 frame_no;
    B143Work* w;
    GfxOT* ot;

    w = (B143Work*)np;
    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return EFFECT_RESULT_DONE;
    }
    if (cmd >= 0) {
        memset(np, 0, sizeof(B143Work));
        w->target = effect_get_arg_c();
        w->source = effect_get_arg_b();
        battle_model_center(w->target, &tgt_centre);
        if (tgt_centre.z >= 0.0f) {
            w->side = -1.0f;
        } else {
            w->side = 1.0f;
        }
        np = w->noise;
        for (i = 0; i < 256; i++) {
            *np = (rand() >> 4) & 0xFF;
            np++;
        }
        w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2B);
        w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x26);
        w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
        w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x3B);
        w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
        w->tex[5] = (GameTexBuf*)asset_get_image(4, 0, 0x34);
        battle_model_set_attach_joint(w->target, 0, 0x3D);
        battle_model_set_attach_joint(w->target, 1, 0x46);
        return 0;
    }
    w->frame++;
    frame_no = w->frame;
    switch (frame_no) {
    case 1:
        w->blur[0].life_max = 0x65;
        w->blur[0].life = 0x65;
        w->blur[0].delay = 0;
        w->blur[0].count = 0;
        w->blur[0].blend = 1;
        w->blur[0].handle = w->target;
        w->blur[0].step = 0.01f;
        w->blur[0].color = c_blur;
        break;
    case 0x17:
    case 0x29:
        if (frame_no == 0x17) {
            battle_model_attach_pos(w->target, 0, &pos_tmp);
        } else {
            battle_model_attach_pos(w->target, 1, &pos_tmp);
        }
        slot = fx_find_free_beam(w->beams, 0x22);
        if (slot >= 0) {
            w->beams[slot].life_max = 0x10;
            w->beams[slot].life = 0x10;
            w->beams[slot].delay = 0;
            w->beams[slot].flags = 2;
            w->beams[slot].c0 = c_beam1a;
            w->beams[slot].c1 = c_beam1b;
            w->beams[slot].nseg = 0x64;
            w->beams[slot].seed = (rand() >> 4) & 0xFF;
            w->beams[slot].table = w->noise;
            w->beams[slot].scale = 8.0f;
            w->beams[slot].half = 1.0f;
            w->beams[slot].pos = pos_tmp;
            w->beams[slot].drot.y = 0.017453292f;
        }
        slot = fx_find_free_disc(w->discs, 0x22);
        if (slot >= 0) {
            w->discs[slot].life_max = 0x12;
            w->discs[slot].life = 0x12;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0x84;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc1a;
            w->discs[slot].c2 = c_disc1b;
            w->discs[slot].radius = 2.0f;
            w->discs[slot].width = 1.5f;
            w->discs[slot].dradius = 1.0f;
            w->discs[slot].pos = pos_tmp;
        }
        break;
    case 0x2A:
        battle_model_front_point(w->source, &pos_tmp);
        pos_tmp.y = 0.5f;
        for (i = 0; i < 0x20; i++) {
            cone = &w->cones[i];
            cone->life_max = 0x48;
            cone->life = 0x48;
            cone->delay = i;
            if (i & 1) {
                cone->flags = 2;
            } else {
                cone->flags = 1;
            }
            cone->color = c_cone;
            cone->dur = 0x20;
            cone->amp = 0.2f;
            cone->freq = 20.0f;
            cone->r = 3.5f;
            cone->dr = 0.06f + (f32)((rand() >> 4) % 20 - 10) / 100.0f;
            cone->pos = pos_tmp;
            cone->pos.x = cone->pos.x + (f32)((rand() >> 4) % 14 * 200 - 1400) / 100.0f;
            cone->pos.y = -3.5f;
            cone->pos.z = cone->pos.z + (7.0f * w->side + (f32)((rand() >> 4) % 14 * 200 - 1400) / 100.0f);
            cone->vel.y = 1.9f + (f32)((rand() >> 4) % 210 - 105) / 100.0f;
            loop = &w->loops[i];
            loop->life_max = 0x18;
            loop->life = 0x18;
            loop->delay = i;
            loop->flags = 0;
            loop->color_a = c_loopa;
            loop->color_b = c_loopb;
            loop->nseg = 9;
            loop->rx = 1.4f;
            loop->ry = 1.0f;
            loop->drx = 0.6f;
            loop->dry = 0.5f;
            loop->pos = cone->pos;
            loop->pos.y = 0.1f;
        }
        break;
    case 0x6E:
        battle_model_front_point(w->source, &pos_tmp);
        pos_tmp.y = 20.0f;
        w->light.life_max = 0x2A;
        w->light.life = 0x2A;
        w->light.delay = 0;
        w->light.flags = 1;
        w->light.ref_br = 0.99f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = pos_tmp;
        break;
    case 0xA0:
        return EFFECT_RESULT_DONE;
    }
    if (w->frame >= 1 && w->frame < 0xC && (w->frame & 1)) {
        w->blur[0].count++;
    }
    if (w->frame >= 0x5B && w->frame < 0x66 && (w->frame & 1)) {
        w->blur[0].count--;
    }
    for (j = 0; j < 0x20; j++) {
        cone = &w->cones[j];
        if (cone->life == 8) {
            for (i = 0; i < 2; i++) {
                slot = fx_find_free_debris(w->debris, 0x50);
                if (slot >= 0) {
                    w->debris[slot].life = w->debris[slot].life_max = 0x16;
                    w->debris[slot].delay = 0;
                    w->debris[slot].flags = rand() & 0x30;
                    w->debris[slot].tex = w->tex[4];
                    w->debris[slot].variant = 0;
                    w->debris[slot].blend = 1;
                    w->debris[slot].color = c_debris;
                    w->debris[slot].size = 3.5f;
                    w->debris[slot].dsize = 0.7f;
                    w->debris[slot].accel = 0.0f;
                    w->debris[slot].pos = cone->pos;
                    w->debris[i].vel.x = (f32)((rand() >> 4) % 80 - 40) / 100.0f;
                    w->debris[i].vel.y = (f32)((rand() >> 4) % 80 - 40) / 100.0f;
                    w->debris[i].vel.z = (f32)((rand() >> 4) % 80 - 40) / 100.0f;
                }
            }
            slot = fx_find_free_beam(w->beams, 0x22);
            if (slot >= 0) {
                    w->beams[slot].life_max = 0x10;
                w->beams[slot].life = 0x10;
                w->beams[slot].delay = 0;
                w->beams[slot].flags = 2;
                w->beams[slot].c0 = c_beam2a;
                w->beams[slot].c1 = c_beam2b;
                w->beams[slot].nseg = 0x14;
                w->beams[slot].seed = (rand() >> 4) & 0xFF;
                w->beams[slot].table = w->noise;
                w->beams[slot].scale = 3.0f + (f32)((rand() >> 4) % 150 - 75) / 100.0f;
                w->beams[slot].half = 1.5f;
                w->beams[slot].pos = cone->pos;
            }
            slot = fx_find_free_disc(w->discs, 0x22);
            if (slot >= 0) {
                    w->discs[slot].life_max = 0x12;
                w->discs[slot].life = 0x12;
                w->discs[slot].delay = 0;
                w->discs[slot].flags = 0x84;
                w->discs[slot].nseg = 9;
                w->discs[slot].c1 = c_disc2a;
                w->discs[slot].c2 = c_disc2b;
                w->discs[slot].radius = 1.0f;
                w->discs[slot].width = 0.0f;
                w->discs[slot].dradius = 1.0f;
                w->discs[slot].pos = cone->pos;
            }
        }
    }
    fx_light_step(&w->light);
    fx_debris_step(w->debris, ot, 0x50);
    fx_cones_step(w->cones, ot, 0x20);
    fx_blur_step(w->blur, ot, 2);
    fx_discs_step(w->discs, ot, 0x22);
    fx_beams_step(w->beams, ot, 0x22);
    fx_loops_step(w->loops, ot, 0x20);
    if (w->frame >= 0x6E && w->frame < 0x90) {
        return EFFECT_RESULT_HIT_HOLD;
    }
    return 0;
}

