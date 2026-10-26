/*
 * Effect module b138. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
/*
 * Initialised statics go to .rodata, as writable objects: the colour tables of _unresolved are not const (a const
 * static's load would be moved above the field stores before it; the retail spawn blocks keep it behind them), yet
 * they sit in .rodata with the literal pool (docs/effect-lib.md, "Writable colour statics"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section data_type ".rodata" ".rodata"
#endif

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/disc/fx_discs_step.inc" /* @text 0xD88 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x15B4 */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x1B2C */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x2148 */
#include "effect/lib/beam/fx_prisms_step.inc" /* @text 0x2944 */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xD58) */

/*
 * The state of effect b138 (a light prism that stretches between the two points of the first target, then at
 * frame 0x18 swings towards the second target, with sparks thrown from its end, a light, and at frame 0x22 a beam,
 * a disc, tails and debris at the second target), in the slot's work area. It is an image of nothing on disc:
 * the module lays it out itself (0x2244 bytes, cleared when the effect starts).
 */
typedef struct B138Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex[3];
    /* 0x001C */ FxDebris debris[150];
    /* 0x1E94 */ FxDisc discs[3];
    /* 0x1F54 */ FxBeam beam;
    /* 0x1F98 */ FxTail tails[4];
    /* 0x2078 */ FxPrism prisms[3];
    /* 0x20FC */ Vec pa;     /* start of the prism */
    /* 0x2108 */ Vec pb;     /* end of the prism */
    /* 0x2114 */ Vec dp;     /* step of both ends after the swing */
    /* 0x2120 */ FxLight light;
    /* 0x2144 */ u8 noise[256];
} B138Work;

s32 _unresolved(B138Work* w, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static GXColor c_pr_a = { 0x20, 0x20, 0x80, 0x40 };
    static GXColor c_pr_b = { 0x50, 0x50, 0x80, 0x80 };
    static GXColor c_beam0 = { 0x00, 0x00, 0xC0, 0x00 };
    static GXColor c_beam1 = { 0x80, 0x80, 0x80, 0xC0 };
    static GXColor c_disc0a = { 0x00, 0x00, 0x00, 0x00 };
    static GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_tail_a = { 0xC0, 0x70, 0x40, 0xA0 };
    static GXColor c_tail_b = { 0xC0, 0x70, 0x40, 0x60 };
    static GXColor c_debris = { 0x40, 0x60, 0xC0, 0x80 };
    static GXColor c_spark = { 0x40, 0x60, 0xC0, 0x80 };
    static GXColor c_light = { 0x6F, 0x80, 0xFF, 0xFF };
    GfxOT* ot;
    Mtx m;
    Vec vp;
    Vec tp;
    Vec tv;
    Vec v;
    Vec dv;
    Vec rv;
    f32 depth;
    GXColor col;
    f32 len;
    s32 i;
    s32 j;
    s32 k;
    s32 tick;
    s32 slot;
    u8* np;

    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B138Work));
        w->target = effect_get_arg_c();
        w->source = effect_get_arg_b();
        battle_model_center(w->target, &tv);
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
        battle_model_set_attach_joint(w->target, 0, 0x31);
        battle_model_set_attach_joint(w->target, 1, 0x33);
        battle_model_set_attach_joint(w->target, 2, 0x2F);
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 1:
        w->prisms[0].pad2 = 0x28;
        w->prisms[0].life = 0x28;
        w->prisms[0].delay = 0;
        w->prisms[0].flags = 2;
        w->prisms[0].c2 = c_pr_a;
        w->prisms[0].c1 = c_pr_b;
        w->prisms[0].half = 0.0f;
        break;
    case 0x18:
        battle_model_center(w->source, &v);
        dv.x = v.x - w->pb.x;
        dv.y = v.y - w->pb.y;
        dv.z = v.z - w->pb.z;
        w->dp.x = dv.x / 12.0f;
        w->dp.y = dv.y / 12.0f;
        w->dp.z = dv.z / 12.0f;
        len = fx_sqrtf(dv.x * dv.x + dv.z * dv.z);
        rv.x = fx_atan2(len, dv.y);
        rv.y = fx_atan2(dv.x, dv.z);
        rv.z = 0.0f;
        math_mtx_euler(m, &rv);
        dv.x = w->pa.x - w->pb.x;
        dv.y = w->pa.y - w->pb.y;
        dv.z = w->pa.z - w->pb.z;
        tv.y = PSVECMag(&dv);
        tv.z = 0.0f;
        tv.x = 0.0f;
        PSMTXMultVec(m, &tv, &tv);
        w->pa.x = tv.x + w->pb.x;
        w->pa.y = tv.y + w->pb.y;
        w->pa.z = tv.z + w->pb.z;
        break;
    case 0x22:
        battle_model_center(w->source, &v);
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
        w->beam.pos = v;
        w->beam.drot.y = 0.0349065848f;
        w->discs[0].life_max = 0x1A;
        w->discs[0].life = 0x1A;
        w->discs[0].delay = 0;
        w->discs[0].flags = 0x80;
        w->discs[0].nseg = 9;
        w->discs[0].c1 = c_disc0a;
        w->discs[0].c2 = c_disc0b;
        w->discs[0].radius = 2.0f;
        w->discs[0].width = 2.0f;
        w->discs[0].dradius = 1.20000005f;
        w->discs[0].pos = v;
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
                w->tails[slot].scale = 1.60000002f;
                w->tails[slot].length = 1.0f;
                w->tails[slot].dlength = 0.0f;
                w->tails[slot].fade = 0xC;
                w->tails[slot].color_a = c_tail_a;
                w->tails[slot].color_b = c_tail_b;
                w->tails[slot].pos = v;
            }
        }
        for (k = 0; k < 100; k++) {
            slot = fx_find_free_debris(w->debris, 150);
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
        break;
    case 0x5C:
        return 5;
    }
    if (w->frame >= 1 && w->frame < 0xF) {
        w->prisms[0].half += 0.200000003f;
    }
    cam_copy_view_mtx(m);
    battle_model_center(w->target, &tp);
    math_world_to_view(&tp, m, &vp, &depth);
    w->prisms[0].prio = (u32)(4.0f * depth) - 1;
    if (w->frame < 0x18) {
        battle_model_attach_pos(w->target, 0, &w->pa);
        battle_model_attach_pos(w->target, 1, &w->pb);
        dv.x = (w->pa.x - w->pb.x) / 6.0f;
        dv.y = (w->pa.y - w->pb.y) / 6.0f;
        dv.z = (w->pa.z - w->pb.z) / 6.0f;
        w->pa.x = w->pa.x + dv.x;
        w->pa.y = w->pa.y + dv.y;
        w->pa.z = w->pa.z + dv.z;
        w->pb.x = w->pb.x - dv.x;
        w->pb.y = w->pb.y - dv.y;
        w->pb.z = w->pb.z - dv.z;
    } else {
        w->pa.x = w->pa.x + w->dp.x;
        w->pa.y = w->pa.y + w->dp.y;
        w->pa.z = w->pa.z + w->dp.z;
        w->pb.x = w->pb.x + w->dp.x;
        w->pb.y = w->pb.y + w->dp.y;
        w->pb.z = w->pb.z + w->dp.z;
    }
    w->prisms[0].start = w->pa;
    w->prisms[0].end = w->pb;
    if (w->prisms[0].life != 0) {
        dv.x = (w->pa.x - w->pb.x) / 15.0f;
        dv.y = (w->pa.y - w->pb.y) / 15.0f;
        dv.z = (w->pa.z - w->pb.z) / 15.0f;
        for (j = 0; j < 4; j++) {
            slot = fx_find_free_debris(w->debris, 150);
            if (slot >= 0) {
                s32 r;

                w->debris[slot].life_max = 0x10;
                w->debris[slot].life = 0x10;
                w->debris[slot].delay = 0;
                w->debris[slot].flags = 0x40;
                w->debris[slot].tex = w->tex[1];
                w->debris[slot].variant = 0;
                w->debris[slot].blend = 1;
                w->debris[slot].color = c_spark;
                w->debris[slot].size = 1.29999995f;
                w->debris[slot].dsize = -0.0500000007f;
                w->debris[slot].accel = 0.0f;
                r = (rand() >> 4) & 0xF;
                w->debris[slot].pos.x = w->pb.x + dv.x * (f32)r;
                w->debris[slot].pos.y = w->pb.y + dv.y * (f32)r;
                w->debris[slot].pos.z = w->pb.z + dv.z * (f32)r;
                w->debris[slot].vel.x = (f32)((rand() >> 4) % 50 - 0x19) / 100.0f;
                w->debris[slot].vel.y = (f32)((rand() >> 4) % 50 - 0x19) / 100.0f;
                w->debris[slot].vel.z = (f32)((rand() >> 4) % 50 - 0x19) / 100.0f;
            }
        }
        w->light.life_max = 8;
        w->light.life = 8;
        w->light.delay = 0;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = w->pa;
    }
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
            light_remove(3);
            light_end(3);
        } else {
            if (w->light.flags & 2) {
                battle_model_attach_pos(w->light.handle, w->light.attach, &w->light.pos);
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
                light_set_point(3, 4, &col, &w->light.pos, &desc2);
            }
            light_begin(3);
        }
    }
    fx_debris_step(w->debris, ot, 150);
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(&w->beam, ot, 1);
    fx_tails_step(w->tails, ot, 4);
    fx_prisms_step(w->prisms, ot, 3);
    return w->frame == 0x22;
}

