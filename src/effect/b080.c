/* Effect module b080: see effect/effect.h and docs/effect-lib.md. Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
/* The writable colour tables of _unresolved live in .rodata with the literal pool (docs/effect-lib.md, "Writable colour statics"). */
#ifdef __MWERKS__
#pragma section data_type ".rodata" ".rodata"
#endif

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/common/light_step.inc"
#include "effect/lib/prim/fx_blur_step.inc" /* @text 0xB78 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x126C */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x1A98 */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x2010 */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x262C */
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xB48) */

/*
 * The state of effect b080 (a zoom blur and a stream of sparks along the line between two
 * attachment points of the first target for the first 0x78 frames, then at frame 0x59 a beam,
 * discs, tails and a cloud of debris at the second target, with a light), in the slot's work
 * area. It is an image of nothing on disc: the module lays it out itself (0x27F4 bytes, cleared
 * when the effect starts). b081 is the same shape with other timings and constants.
 */
typedef struct B080Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex0;
    /* 0x0014 */ GameTexBuf* tex1;
    /* 0x0018 */ GameTexBuf* tex2;
    /* 0x001C */ FxDebris debris[180];
    /* 0x24AC */ FxDisc discs[3];
    /* 0x256C */ FxBeam beam;
    /* 0x25B0 */ FxTail tails[4];
    /* 0x2690 */ FxBlur blur[2];
    /* 0x26B8 */ Vec pa;
    /* 0x26C4 */ Vec pb;
    /* 0x26D0 */ FxLight light;
    /* 0x26F4 */ u8 noise[256];
} B080Work;

s32 _unresolved(B080Work* w, s32 cmd)
{
    static GXColor c_blur = { 0x80, 0x80, 0x80, 0x20 };
    static GXColor c_light = { 0x60, 0x80, 0xFF, 0xFF };
    static GXColor c_beam0 = { 0x00, 0x00, 0xC0, 0x00 };
    static GXColor c_beam1 = { 0x80, 0x80, 0x80, 0xC0 };
    static GXColor c_disc0a = { 0x10, 0x30, 0x80, 0x30 };
    static GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_disc1a = { 0x00, 0x00, 0x00, 0x00 };
    static GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_tail_a = { 0xC0, 0x70, 0x40, 0xA0 };
    static GXColor c_tail_b = { 0xC0, 0x70, 0x40, 0x60 };
    static GXColor c_debris = { 0x40, 0x60, 0xC0, 0x80 };
    static GXColor c_spark = { 0x40, 0x60, 0xC0, 0x80 };
    GfxOT* ot;
    Vec tgt_centre;
    Vec src_front;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 i;
    s32 j;
    s32 n;
    s32 step_i;
    s32 tick;
    s32 slot;
    u8* noise_p;

    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return EFFECT_RESULT_DONE;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B080Work));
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
        battle_model_set_attach_joint(w->target, 0, 0x1E);
        battle_model_set_attach_joint(w->target, 1, 0x12);
        battle_model_set_attach_joint(w->target, 2, 0x18);
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 1:
        w->blur[0].life_max = 0xB7;
        w->blur[0].life = 0xB7;
        w->blur[0].delay = 0;
        w->blur[0].count = 0;
        w->blur[0].blend = 1;
        w->blur[0].handle = w->target;
        w->blur[0].step = 0.00999999978f;
        w->blur[0].color = c_blur;
        w->light.life_max = 0xB7;
        w->light.life = 0xB7;
        w->light.delay = 0;
        w->light.flags = 2;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = w->pa;
        w->light.attach = 0;
        w->light.handle = w->target;
        break;
    case 0x59:
        battle_model_front_point(w->source, &src_front);
        src_front.y = 18.0f;
        w->beam.life_max = 0x18;
        w->beam.life = 0x18;
        w->beam.delay = 0;
        w->beam.flags = 2;
        w->beam.c0 = c_beam0;
        w->beam.c1 = c_beam1;
        w->beam.nseg = 0x3C;
        w->beam.seed = (rand() >> 4) & 0xFF;
        w->beam.table = w->noise;
        w->beam.scale = 2.79999995f;
        w->beam.half = 1.0f;
        w->beam.pos = src_front;
        w->beam.drot.y = 0.0349065848f;
        w->discs[0].life_max = 0x1C;
        w->discs[0].life = 0x1C;
        w->discs[0].delay = 0;
        w->discs[0].flags = 0x80;
        w->discs[0].nseg = 9;
        w->discs[0].c1 = c_disc0a;
        w->discs[0].c2 = c_disc0b;
        w->discs[0].radius = 2.20000005f;
        w->discs[0].width = 2.0f;
        w->discs[0].dradius = 1.20000005f;
        w->discs[0].pos = src_front;
        slot = fx_find_free_disc(w->discs, 3);
        if (slot >= 0) {
            w->discs[slot].life_max = 8;
            w->discs[slot].life = 8;
            w->discs[slot].delay = 1;
            w->discs[slot].flags = 0x80;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc1a;
            w->discs[slot].c2 = c_disc1b;
            w->discs[slot].radius = 45.0f;
            w->discs[slot].width = 0.0f;
            w->discs[slot].dradius = 0.0f;
            w->discs[slot].pos = src_front;
        }
        for (i = 0; i < 4; i++) {
            slot = fx_find_free_tail(w->tails, 4);
            if (slot >= 0) {
                w->tails[slot].life_max = 0x1C;
                w->tails[slot].life = 0x1C;
                w->tails[slot].delay = i;
                w->tails[slot].flags = 2;
                w->tails[slot].tex = w->tex1;
                w->tails[slot].variant = 0;
                w->tails[slot].nseg = 0x1E;
                w->tails[slot].seed = (rand() >> 4) & 0xFF;
                w->tails[slot].table = w->noise;
                w->tails[slot].scale = 1.60000002f;
                w->tails[slot].length = 1.0f;
                w->tails[slot].dlength = 0.0f;
                w->tails[slot].fade = 0xC;
                w->tails[slot].color_a = c_tail_a;
                w->tails[slot].color_b = c_tail_b;
                w->tails[slot].pos = src_front;
            }
        }
        for (i = 0; i < 100; i++) {
            slot = fx_find_free_debris(w->debris, 180);
            if (slot >= 0) {
                u8 ddly;

                ddly = (rand() >> 4) & 0xF;
                w->debris[slot].life_max = 0x24;
                w->debris[slot].life = 0x24;
                w->debris[slot].delay = ddly;
                w->debris[slot].flags = 0x41;
                w->debris[slot].tex = w->tex1;
                w->debris[slot].variant = 0;
                w->debris[slot].blend = 1;
                w->debris[slot].color = c_debris;
                w->debris[slot].size = 1.5f;
                w->debris[slot].dsize = -0.0299999993f;
                w->debris[slot].accel = -0.0299999993f;
                w->debris[slot].pos = src_front;
                w->debris[slot].vel.x = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
                w->debris[slot].vel.y = 0.300000012f + (f32)((rand() >> 4) % 220 - 0x6E) / 100.0f;
                w->debris[slot].vel.z = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
            }
        }
        break;
    case 0x8C:
        return EFFECT_RESULT_DONE;
    }
    if (w->frame >= 1 && w->frame < 0x11 && (w->frame & 1)) {
        w->blur[0].count++;
    }
    if (w->frame >= 0x7C && w->frame < 0x8C && (w->frame & 1)) {
        w->blur[0].count--;
    }
    if (w->frame < 0x78) {
        battle_model_center(w->target, &w->pa);
        for (j = 0; j < 2; j++) {
            if (j != 0) {
                battle_model_attach_pos(w->target, 2, &w->pb);
            } else {
                battle_model_attach_pos(w->target, 1, &w->pb);
            }
            dx = (w->pa.x - w->pb.x) / 15.0f;
            dy = (w->pa.y - w->pb.y) / 15.0f;
            dz = (w->pa.z - w->pb.z) / 15.0f;
            if (w->frame >= 0x46 && w->frame < 0x5D) {
                n = 4;
            } else {
                n = 2;
            }
            for (i = 0; i < n; i++) {
                slot = fx_find_free_debris(w->debris, 180);
                if (slot >= 0) {
                    u8 lifetime;

                    lifetime = ((rand() >> 4) & 7) + 0xC;
                    w->debris[slot].life_max = lifetime;
                    w->debris[slot].life = lifetime;
                    w->debris[slot].delay = 0;
                    w->debris[slot].flags = 0x40;
                    w->debris[slot].tex = w->tex1;
                    w->debris[slot].variant = 0;
                    w->debris[slot].blend = 1;
                    w->debris[slot].color = c_spark;
                    w->debris[slot].size = 1.0f;
                    w->debris[slot].dsize = -0.0299999993f;
                    w->debris[slot].accel = 0.0f;
                    step_i = (rand() >> 4) & 0xF;
                    w->debris[slot].pos.x = w->pb.x + dx * (f32)step_i;
                    w->debris[slot].pos.y = w->pb.y + dy * (f32)step_i;
                    w->debris[slot].pos.z = w->pb.z + dz * (f32)step_i;
                    w->debris[slot].vel.x = (f32)((rand() >> 4) % 50 - 0x19) / 100.0f;
                    w->debris[slot].vel.y = (f32)((rand() >> 4) % 50 - 0x19) / 100.0f;
                    w->debris[slot].vel.z = (f32)((rand() >> 4) % 50 - 0x19) / 100.0f;
                }
            }
        }
    }
    fx_light_step(&w->light);
    fx_debris_step(w->debris, ot, 180);
    fx_blur_step(w->blur, ot, 2);
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(&w->beam, ot, 1);
    fx_tails_step(w->tails, ot, 4);
    return w->frame == 0x59;
}
