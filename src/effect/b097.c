/*
 * Effect module b097. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xCD8 */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x1EE8 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x2550 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x2AC4 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x3128 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x3814 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x4040 */
#include "effect/lib/beam/fx_prisms_step.inc" /* @text 0x45B8 */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x4AFC */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x5118 */
#include "effect/lib/ring/fx_loops_step.inc" /* @text 0x5914 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xCA8) */

/*
 * The state of effect b097 (a ribbon between the two targets with two light prisms, then at frame 0x60
 * discs, a beam, loops, tails and debris at the second target, with a burst, a camera shake and a light),
 * in the slot's work area. It is an image of nothing on disc: the module lays it out itself (0x2E58
 * bytes, cleared when the effect starts).
 */
typedef struct B097Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex[4];
    /* 0x0020 */ FxDebris debris[100];
    /* 0x1470 */ FxHist hist[20];
    /* 0x15B0 */ FxRibbon2 ribbon[2];
    /* 0x1640 */ FxDisc discs[3];
    /* 0x1700 */ FxBeam beams[2];
    /* 0x1788 */ FxLoop loops[4];
    /* 0x18C8 */ FxTail tails[4];
    /* 0x19A8 */ Vec pa;
    /* 0x19B4 */ Vec pb;
    /* 0x19C0 */ FxPrism prisms[2];
    /* 0x1A18 */ FxCamShake shake;
    /* 0x1A3C */ FxBurst burst;
    /* 0x2D34 */ FxLight light;
    /* 0x2D58 */ u8 noise[256];
} B097Work;

s32 _unresolved(B097Work* w, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static const GXColor c_rb_a = { 0x50, 0x50, 0xC0, 0x80 };
    static const GXColor c_rb_b = { 0x50, 0x50, 0x80, 0x10 };
    static const GXColor c_pr_a = { 0x20, 0x20, 0x80, 0x40 };
    static const GXColor c_pr_b = { 0x50, 0x50, 0x80, 0x80 };
    static const GXColor c_beam0 = { 0x00, 0x00, 0xC0, 0x00 };
    static const GXColor c_beam1 = { 0x80, 0x80, 0x80, 0xC0 };
    static const GXColor c_disc0a = { 0x00, 0x00, 0x00, 0x00 };
    static const GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_disc1a = { 0x40, 0x00, 0x80, 0x00 };
    static const GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_loop_b = { 0x80, 0x80, 0x90, 0x80 };
    static const GXColor c_loop_a = { 0x00, 0x00, 0x90, 0x00 };
    static const GXColor c_debris = { 0x30, 0x30, 0xC0, 0x90 };
    static const GXColor c_tail_a = { 0xA0, 0x10, 0x40, 0x80 };
    static const GXColor c_tail_b = { 0xA0, 0x10, 0x40, 0x60 };
    static const GXColor c_light = { 0x6F, 0x80, 0xFF, 0xFF };
    GfxOT* ot;
    Vec tv;
    Vec v;
    Vec a;
    Vec b;
    Vec sv;
    GXColor col;
    f32 d;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 i;
    s32 j;
    s32 k;
    s32 tick;
    s32 slot;
    u8* np;

    ot = fn_800A1998();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B097Work));
        w->target = effect_get_arg_c();
        w->source = effect_get_arg_b();
        fn_800AD120(w->target, &tv);
        if (tv.z >= 0.0f) {
            w->scale = -1.0f;
        } else {
            w->scale = 1.0f;
        }
        np = w->noise;
        for (i = 0; i < 256; i++) {
            *np = (rand() >> 4) & 0xFF;
            np++;
        }
        w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2B);
        w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x26);
        w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
        fn_800ACEB0(w->target, 0, 0x49);
        fn_800ACEB0(w->target, 1, 0x4A);
        w->burst.mode = dbg_var_get(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0x5E;
        w->burst.kind[0] = 2;
        cam_get_eye(-1, &w->shake.eye);
        cam_get_interest(-1, &w->shake.interest);
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 1:
        w->ribbon[0].life_max = 0x9F;
        w->ribbon[0].life = 0x9F;
        w->ribbon[0].delay = 0;
        w->ribbon[0].flags = 0;
        w->ribbon[0].tex = w->tex[0];
        w->ribbon[0].hist = w->hist;
        w->ribbon[0].hist_count = 0x14;
        w->ribbon[0].n = 5;
        w->ribbon[0].attach[0] = 1;
        w->ribbon[0].attach[1] = 0;
        w->ribbon[0].handle = w->target;
        w->ribbon[0].color_a = c_rb_a;
        w->ribbon[0].color_b = c_rb_b;
        for (i = 0; i < w->ribbon[0].n + 1; i++) {
            w->ribbon[0].ring[1][i] = -1;
            w->ribbon[0].ring[0][i] = -1;
        }
        w->ribbon[0].width = 0.600000024f;
        w->prisms[0].pad2 = 0xA9;
        w->prisms[0].life = 0xA9;
        w->prisms[0].delay = 0;
        w->prisms[0].flags = 0;
        w->prisms[0].c2 = c_pr_a;
        w->prisms[0].c1 = c_pr_b;
        break;
    case 0x60:
        fn_800AD180(w->source, &v);
        v.y = 15.0f;
        w->beams[0].life_max = 0x1A;
        w->beams[0].life = 0x1A;
        w->beams[0].delay = 0;
        w->beams[0].flags = 2;
        w->beams[0].c0 = c_beam0;
        w->beams[0].c1 = c_beam1;
        w->beams[0].nseg = 0x3C;
        w->beams[0].seed = (rand() >> 4) & 0xFF;
        w->beams[0].table = w->noise;
        w->beams[0].scale = 2.79999995f;
        w->beams[0].half = 1.0f;
        w->beams[0].pos = v;
        w->beams[0].drot.y = 0.0349065848f;
        slot = fx_find_free_disc(w->discs, 3);
        if (slot >= 0) {
            w->discs[slot].life_max = 9;
            w->discs[slot].life = 9;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0x80;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc0a;
            w->discs[slot].c2 = c_disc0b;
            w->discs[slot].radius = 50.0f;
            w->discs[slot].width = 0.0f;
            w->discs[slot].dradius = 0.0f;
            w->discs[slot].pos = v;
        }
        slot = fx_find_free_disc(w->discs, 3);
        if (slot >= 0) {
            w->discs[slot].life_max = 0x1C;
            w->discs[slot].life = 0x1C;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc1a;
            w->discs[slot].c2 = c_disc1b;
            w->discs[slot].radius = 2.0f;
            w->discs[slot].width = 2.0f;
            w->discs[slot].dradius = 1.20000005f;
            w->discs[slot].pos = v;
        }
        for (j = 0; j < 3; j++) {
            slot = fx_find_free_loop(w->loops, 4);
            if (slot >= 0) {
                w->loops[slot].life_max = 0x18;
                w->loops[slot].life = 0x18;
                w->loops[slot].delay = j * 4;
                w->loops[slot].flags = 1;
                w->loops[slot].color_b = c_loop_b;
                w->loops[slot].color_a = c_loop_a;
                w->loops[slot].nseg = 9;
                w->loops[slot].rx = 0.0f;
                w->loops[slot].ry = 0.0f;
                w->loops[slot].drx = 1.60000002f;
                w->loops[slot].dry = 1.20000005f;
                w->loops[slot].pos = v;
                switch (j) {
                case 0:
                    w->loops[slot].rot.x = 0.785398185f;
                    w->loops[slot].rot.y = 0.785398185f;
                    w->loops[slot].rot.z = 0.0f;
                    break;
                case 1:
                    w->loops[slot].rot.x = 0.785398185f;
                    w->loops[slot].rot.y = -0.785398185f;
                    w->loops[slot].rot.z = 0.0f;
                    break;
                case 2:
                    w->loops[slot].rot.x = -0.523598790f;
                    w->loops[slot].rot.z = 0.0f;
                    w->loops[slot].rot.y = 0.0f;
                    break;
                }
            }
        }
        for (k = 0; k < 100; k++) {
            slot = fx_find_free_debris(w->debris, 100);
            if (slot >= 0) {
                u8 ddly;

                ddly = (rand() >> 4) & 0xF;
                w->debris[slot].life_max = 0x24;
                w->debris[slot].life = 0x24;
                w->debris[slot].delay = ddly;
                w->debris[slot].flags = 0x41;
                w->debris[slot].tex = w->tex[1];
                w->debris[slot].variant = 0;
                w->debris[slot].blend = 1;
                w->debris[slot].color = c_debris;
                w->debris[slot].size = 1.5f;
                w->debris[slot].dsize = -0.0299999993f;
                w->debris[slot].accel = -0.0299999993f;
                w->debris[slot].pos = v;
                w->debris[slot].vel.x = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
                w->debris[slot].vel.y = 0.300000012f + (f32)((rand() >> 4) % 220 - 0x6E) / 100.0f;
                w->debris[slot].vel.z = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
            }
        }
        for (j = 0; j < 4; j++) {
            slot = fx_find_free_tail(w->tails, 4);
            if (slot >= 0) {
                w->tails[slot].life_max = 0x1C;
                w->tails[slot].life = 0x1C;
                w->tails[slot].delay = j;
                w->tails[slot].flags = 2;
                w->tails[slot].tex = w->tex[1];
                w->tails[slot].variant = 0;
                w->tails[slot].nseg = 0x1E;
                w->tails[slot].seed = (rand() >> 4) & 0xFF;
                w->tails[slot].table = w->noise;
                w->tails[slot].scale = 1.5f;
                w->tails[slot].length = 1.0f;
                w->tails[slot].dlength = 0.0f;
                w->tails[slot].fade = 0xE;
                w->tails[slot].color_a = c_tail_a;
                w->tails[slot].color_b = c_tail_b;
                w->tails[slot].pos = v;
            }
        }
        w->shake.life_max = 0xA;
        w->shake.life = 0xA;
        w->shake.delay = 0;
        w->shake.amp = 14.0f;
        w->shake.factor = 0.600000024f;
        break;
    case 0xA0:
        return 5;
    }
    if (w->frame >= 1 && w->frame < 0x18) {
        w->ribbon[0].width = w->ribbon[0].width + 0.0500000007f;
    }
    if (w->frame >= 0x96 && w->frame < 0x9F) {
        w->ribbon[0].width = w->ribbon[0].width - 0.100000001f;
    }
    fn_800ACE40(w->target, 0, &a);
    fn_800ACE40(w->target, 1, &b);
    dx = b.x - a.x;
    dy = b.y - a.y;
    dz = b.z - a.z;
    w->pb.x = a.x + dx * w->ribbon[0].width;
    w->pb.y = a.y + dy * w->ribbon[0].width;
    w->pb.z = a.z + dz * w->ribbon[0].width;
    w->pa.x = a.x + 0.600000024f * dx;
    w->pa.y = a.y + 0.600000024f * dy;
    w->pa.z = a.z + 0.600000024f * dz;
    w->prisms[0].half = 1.5f;
    if (w->frame < 0x9F) {
        w->light.life_max = 8;
        w->light.life = 8;
        w->light.delay = 0;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = b;
    }
    w->prisms[0].start = w->pa;
    w->prisms[0].end = w->pb;
    if (w->light.life == 0) {
        tick = 0;
    } else if (w->light.delay != 0) {
        w->light.delay--;
        tick = 0;
    } else {
        w->light.life--;
        tick = 1;
    }
    if (tick != 0) {
        if (((w->light.flags & 1) && (w->light.life & 1)) || w->light.life == 1) {
            fn_800A4B94(3);
            light_end(3);
        } else {
            if (w->light.flags & 2) {
                fn_800ACE40(w->light.handle, w->light.attach, &w->light.pos);
            }
            if (w->light.life < 8) {
                col.r = (w->light.color.r >> 3) * w->light.life;
                col.g = (w->light.color.g >> 3) * w->light.life;
                col.b = (w->light.color.b >> 3) * w->light.life;
            } else {
                col = w->light.color;
            }
            {
                HSD_LightPointDesc desc = desc_tpl;
                HSD_LightPointDesc desc2;

                desc.ref_br = w->light.ref_br;
                desc.ref_dist = w->light.ref_dist;
                desc2 = desc;
                fn_800A46E4(3, 4, &col, &w->light.pos, &desc2);
            }
            light_begin(3);
        }
    }
    fx_burst_step(&w->burst, ot, w->frame);
    if (w->shake.life == 0) {
        tick = 0;
    } else if (w->shake.delay != 0) {
        w->shake.delay--;
        tick = 0;
    } else {
        w->shake.life--;
        tick = 1;
    }
    if (tick != 0) {
        if (w->shake.life == 0) {
            cam_set_eye(-1, &w->shake.eye);
            cam_set_interest(-1, &w->shake.interest);
        } else {
            if (((w->shake.life_max - w->shake.life) & 1) != 0) {
                if (w->shake.factor != 0.0f) {
                    w->shake.amp = w->shake.amp * w->shake.factor;
                }
                d = -w->shake.amp;
            } else {
                d = w->shake.amp;
            }
            sv = w->shake.eye;
            sv.y += d;
            cam_set_eye(-1, &sv);
            sv = w->shake.interest;
            sv.y += d;
            cam_set_interest(-1, &sv);
        }
    }
    fx_debris_step(w->debris, ot, 100);
    fx_splines_step(w->ribbon, ot, 1);
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(w->beams, ot, 2);
    fx_loops_step(w->loops, ot, 4);
    fx_tails_step(w->tails, ot, 4);
    fx_prisms_step(w->prisms, ot, 2);
    return w->frame == 0x60;
}

