/*
 * Effect module b095. Protocol and naming: effect/effect.h; the shared bodies are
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
#define FX_BURST_COLOR_QUAL /* fx_burst_step's ring colours are writable here too */

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* not called: the spline library, stripped by the linker */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x8F0 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0xF58 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x14CC */
#include "effect/lib/spline/fx_splines_step.inc" /* not called: stripped; its uv table stays in the pool */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x1B30 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x235C */
#include "effect/lib/tail/fx_tails_step.inc" /* not called: the linker strips it; its uv tables stay in the pool */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x28D4 */
#include "effect/lib/strip/fx_strips_step.inc" /* not called: stripped; its uv table stays in the pool */
#include "effect/lib/common/light_step.inc"
#include "effect/lib/tail/fx_tails2_step.inc" /* @text 0x2EF0 */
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
/* @text 0x30 _unresolved (size 0x8C0) */

/*
 * The state of effect b095 (a burst, discs, two beams, sixteen tails and debris that
 * follow the two target models and light them), in the slot's work area. It is an
 * image of nothing on disc: the module lays it out itself (0x2880 bytes, cleared when
 * the effect starts).
 */
typedef struct B095Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex0;
    /* 0x0014 */ GameTexBuf* tex1;
    /* 0x0018 */ GameTexBuf* tex2;
    /* 0x001C */ GameTexBuf* tex3;
    /* 0x0020 */ FxDisc discs[2];
    /* 0x00A0 */ FxBeam beams[2];
    /* 0x0128 */ FxTail2 tails[16];
    /* 0x0528 */ FxDebris debris[75];
    /* 0x1464 */ FxBurst burst;
    /* 0x275C */ FxLight light;
    /* 0x2780 */ u8 noise[256];
} B095Work;

s32 _unresolved(B095Work* w, s32 cmd)
{
    static GXColor c_tail_a = { 0x80, 0x30, 0x30, 0x80 };
    static GXColor c_tail_b = { 0x80, 0x30, 0x30, 0x40 };
    static GXColor c_disc0a = { 0x00, 0x00, 0x00, 0x00 };
    static GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_disc1a = { 0x40, 0x00, 0x80, 0x00 };
    static GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_beam0 = { 0x00, 0x00, 0xC0, 0x00 };
    static GXColor c_beam1 = { 0x80, 0x80, 0x80, 0xC0 };
    static GXColor c_debris = { 0xC0, 0x20, 0x40, 0x80 };
    static GXColor c_light = { 0xFF, 0x80, 0x90, 0xFF };
    GfxOT* ot;
    Vec tv;
    Vec v;
    Vec pt[2];
    s32 i;
    s32 k;
    s32 tick;
    s32 slot;
    u8* np;

    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B095Work));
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
        w->burst.trigger[0] = 0xE;
        w->burst.trigger[1] = 0x1E;
        w->burst.kind[0] = 1;
        w->burst.kind[1] = 0;
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x1E:
        battle_model_front_point(w->source, &v);
        v.y = 10.0f;
        for (k = 0; k < 16; k++) {
            slot = fx_find_free_tail2(w->tails, 16);
            if (slot >= 0) {
                w->tails[slot].life_max = 0x18;
                w->tails[slot].life = 0x18;
                w->tails[slot].delay = k;
                w->tails[slot].flags = 2;
                w->tails[slot].tex = w->tex2;
                w->tails[slot].variant = 0xB;
                w->tails[slot].nseg = 0x23;
                w->tails[slot].seed = (rand() >> 4) & 0xFF;
                w->tails[slot].table = w->noise;
                w->tails[slot].scale = 1.0f;
                w->tails[slot].zscale = 2.5f;
                w->tails[slot].length = 1.60000002f;
                w->tails[slot].dlength = -0.0199999996f;
                w->tails[slot].fade = 0xA;
                w->tails[slot].color_a = c_tail_a;
                w->tails[slot].color_b = c_tail_b;
                w->tails[slot].pos = v;
                w->tails[slot].pos.y = 0.0f;
                battle_model_center(w->target, &pt[0]);
                battle_model_center(w->source, &pt[1]);
            }
        }
        slot = fx_find_free_disc(w->discs, 2);
        if (slot >= 0) {
            w->discs[slot].life_max = 7;
            w->discs[slot].life = 7;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0x80;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc0a;
            w->discs[slot].c2 = c_disc0b;
            w->discs[slot].radius = 40.0f;
            w->discs[slot].width = 0.0f;
            w->discs[slot].dradius = 0.0f;
            w->discs[slot].pos = v;
        }
        slot = fx_find_free_disc(w->discs, 2);
        if (slot >= 0) {
            w->discs[slot].life_max = 0x1A;
            w->discs[slot].life = 0x1A;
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
        slot = fx_find_free_beam(w->beams, 2);
        if (slot >= 0) {
            w->beams[slot].life_max = 0x18;
            w->beams[slot].life = 0x18;
            w->beams[slot].delay = 0;
            w->beams[slot].flags = 0;
            w->beams[slot].c0 = c_beam0;
            w->beams[slot].c1 = c_beam1;
            w->beams[slot].nseg = 0x50;
            w->beams[slot].seed = (rand() >> 4) & 0xFF;
            w->beams[slot].table = w->noise;
            w->beams[slot].scale = 3.5f;
            w->beams[slot].half = 0.699999988f;
            w->beams[slot].zscale = 0.699999988f;
            w->beams[slot].pos = v;
            w->beams[slot].drot.y = 0.0314159244f;
        }
        for (k = 0; k < 75; k++) {
            s32 dslot = fx_find_free_debris(w->debris, 75);

            if (dslot >= 0) {
                u8 dly;

                dly = (rand() >> 4) & 0x1F;
                w->debris[dslot].life_max = 0x20;
                w->debris[dslot].life = 0x20;
                w->debris[dslot].delay = dly;
                w->debris[dslot].flags = 1;
                w->debris[dslot].tex = w->tex1;
                w->debris[dslot].variant = 0;
                w->debris[dslot].blend = 1;
                w->debris[dslot].color = c_debris;
                w->debris[dslot].size = 1.79999995f;
                w->debris[dslot].dsize = -0.0199999996f;
                w->debris[dslot].accel = -0.0599999987f;
                w->debris[dslot].pos = v;
                w->debris[dslot].pos.y = 0.0f;
                w->debris[dslot].vel.x = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
                w->debris[dslot].vel.y = 1.5f + (f32)((rand() >> 4) % 220 - 0x6E) / 100.0f;
                w->debris[dslot].vel.z = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
            }
        }
        w->light.life_max = 0x18;
        w->light.life = 0x18;
        w->light.delay = 3;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 4.0f;
        w->light.color = c_light;
        w->light.pos = v;
        break;
    case 0x5A:
        return 5;
    }
    fx_light_step(&w->light);
    fx_burst_step(&w->burst, ot, w->frame);
    fx_discs_step(w->discs, ot, 2);
    fx_beams_step(w->beams, ot, 2);
    fx_tails2_step(w->tails, ot, 16);
    fx_debris_step(w->debris, ot, 75);
    return w->frame == 0x1E;
}
