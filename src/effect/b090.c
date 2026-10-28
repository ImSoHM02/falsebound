/*
 * Effect module b090. Protocol and naming: effect/effect.h; the shared bodies are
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

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xB18 */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x1D28 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x2390 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x2904 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x2F68 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x3654 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x3E80 */
#include "effect/lib/strip/fx_strips_step.inc" /* @text 0x43F8 */
#include "effect/lib/debris/fx_motes_step.inc" /* @text 0x4914 */
#include "effect/lib/tail/fx_tails2_step.inc" /* @text 0x50E4 */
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
/* @text 0x30 _unresolved (size 0xAE8) */

/*
 * The state of effect b090 (a burst, two ribbons, discs, two beams, two strips and sixteen tails
 * that fly out of two points beside the second target, turned toward the first, with a light),
 * in the slot's work area. It is an image of nothing on disc: the module lays it out itself
 * (0x32B4 bytes, cleared when the effect starts).
 */
typedef struct B090Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex0;
    /* 0x0014 */ GameTexBuf* tex1;
    /* 0x0018 */ GameTexBuf* tex2;
    /* 0x001C */ GameTexBuf* tex3;
    /* 0x0020 */ FxHist hist[40];
    /* 0x02A0 */ FxRibbon2 ribbon[2];
    /* 0x0330 */ FxDisc discs[3];
    /* 0x03F0 */ u8 pad3f0[0x550 - 0x3F0];
    /* 0x0550 */ FxBeam beams[2];
    /* 0x05D8 */ FxStrip strips[2];
    /* 0x0648 */ FxMote motes[100];
    /* 0x1A98 */ FxTail2 tails[16];
    /* 0x1E98 */ FxBurst burst;
    /* 0x3190 */ FxLight light;
    /* 0x31B4 */ u8 noise[256];
} B090Work;

s32 _unresolved(B090Work* w, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static GXColor c_beam0 = { 0xB0, 0x00, 0x40, 0x00 };
    static GXColor c_beam1 = { 0xC0, 0xC0, 0xC0, 0x40 };
    static GXColor c_disc0a = { 0x80, 0x10, 0x40, 0x20 };
    static GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_strip = { 0x80, 0x20, 0x60, 0x80 };
    static GXColor c_tail_a = { 0x90, 0x40, 0x40, 0x80 };
    static GXColor c_tail_b = { 0x90, 0x40, 0x40, 0x60 };
    static GXColor c_disc1a = { 0x00, 0x00, 0x00, 0x00 };
    static GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xFF };
    static GXColor c_light = { 0xFF, 0x60, 0x80, 0xFF };
    GfxOT* ot;
    Vec va;
    Vec v;
    Vec tv;
    Vec rv;
    Vec pts[2];
    Vec* p;
    Mtx m;
    GXColor col;
    f32 dx;
    f32 dz;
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
        memset(w, 0, sizeof(B090Work));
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
        w->tex1 = (GameTexBuf*)asset_get_image(4, 0, 7);
        w->tex2 = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
        w->tex3 = (GameTexBuf*)asset_get_image(4, 0, 0x19);
        battle_model_set_attach_joint(w->target, 0, 0x1C);
        battle_model_set_attach_joint(w->target, 1, 0x1F);
        battle_model_set_attach_joint(w->target, 2, 0x4B);
        battle_model_set_attach_joint(w->target, 3, 0x4E);
        w->burst.mode = dbg_var_get(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0x5B;
        w->burst.kind[0] = 2;
        w->burst.trigger[1] = 0x3C;
        w->burst.trigger[2] = 0x3E;
        w->burst.trigger[3] = 0x41;
        w->burst.kind[3] = 1;
        w->burst.kind[2] = 1;
        w->burst.kind[1] = 1;
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x53:
        for (i = 0; i < 2; i++) {
            slot = fx_find_free_ribbon2(w->ribbon, 2);
            if (slot >= 0) {
                w->ribbon[slot].life = w->ribbon[slot].life_max = 0x18;
                w->ribbon[slot].delay = 0;
                w->ribbon[slot].flags = 1;
                w->ribbon[slot].tex = w->tex0;
                w->ribbon[slot].hist = w->hist;
                w->ribbon[slot].hist_count = 0x28;
                w->ribbon[slot].n = 8;
                w->ribbon[slot].attach[0] = i * 2 + 1;
                w->ribbon[slot].attach[1] = i * 2;
                w->ribbon[slot].handle = w->target;
                w->ribbon[slot].width = 1.0f;
                w->ribbon[slot].color_a.g = 0x50;
                w->ribbon[slot].color_a.r = 0x50;
                w->ribbon[slot].color_a.b = 0x80;
                w->ribbon[slot].color_a.a = 0x60;
                w->ribbon[slot].color_b.r = 0x80;
                w->ribbon[slot].color_b.g = 0;
                w->ribbon[slot].color_b.b = 0;
                w->ribbon[slot].color_b.a = 0;
                /* the bound reads ribbon[0]'s count whatever the slot (retail code; every ribbon gets n = 8) */
                for (j = 0; j < w->ribbon[0].n + 1; j++) {
                    w->ribbon[slot].ring[1][j] = -1;
                    w->ribbon[slot].ring[0][j] = -1;
                }
            }
        }
        break;
    case 0x5E:
        battle_model_front_point(w->source, &v);
        battle_model_center(w->target, &va);
        dx = v.x - va.x;
        dz = v.z - va.z;
        len = fx_sqrtf(dx * dx + dz * dz);
        rv.x = fx_atan2(len, 0.0f);
        rv.y = fx_atan2(dx, dz);
        rv.z = 0.0f;
        math_mtx_euler(m, &rv);
        pts[1].z = 0.0f;
        pts[0].z = 0.0f;
        pts[1].y = 0.0f;
        pts[0].y = 0.0f;
        pts[0].x = 6.0f;
        pts[1].x = -6.0f;
        PSMTXMultVec(m, &pts[0], &pts[0]);
        PSMTXMultVec(m, &pts[1], &pts[1]);
        pts[0].x += v.x;
        pts[0].y += 12.0f;
        pts[0].z += v.z;
        pts[1].x += v.x;
        pts[1].y += 12.0f;
        pts[1].z += v.z;
        for (i = 0; i < 2; i++) {
            p = &pts[i];
            slot = fx_find_free_beam(w->beams, 2);
            if (slot >= 0) {
                w->beams[slot].life_max = 0x18;
                w->beams[slot].life = 0x18;
                w->beams[slot].delay = 0;
                w->beams[slot].flags = 4;
                w->beams[slot].c0 = c_beam0;
                w->beams[slot].c1 = c_beam1;
                w->beams[slot].nseg = 0x50;
                w->beams[slot].seed = (rand() >> 4) & 0xFF;
                w->beams[slot].table = w->noise;
                w->beams[slot].scale = 1.89999998f;
                w->beams[slot].half = 0.5f;
                w->beams[slot].zscale = 0.5f;
                w->beams[slot].pos = *p;
                if (i != 0) {
                    w->beams[slot].drot.y = 0.0174532924f;
                } else {
                    w->beams[slot].drot.y = -0.0174532924f;
                }
            }
            slot = fx_find_free_disc(w->discs, 3);
            if (slot >= 0) {
                w->discs[slot].life_max = 0x1A;
                w->discs[slot].life = 0x1A;
                w->discs[slot].delay = 0;
                w->discs[slot].flags = 0x80;
                w->discs[slot].nseg = 9;
                w->discs[slot].c1 = c_disc0a;
                w->discs[slot].c2 = c_disc0b;
                w->discs[slot].radius = 3.0f;
                w->discs[slot].width = 2.0f;
                w->discs[slot].dradius = 0.5f;
                w->discs[slot].pos = *p;
            }
            slot = fx_find_free_strip(w->strips, 2);
            if (slot >= 0) {
                w->strips[slot].life_max = 0x1A;
                w->strips[slot].life = 0x1A;
                w->strips[slot].delay = 0;
                w->strips[slot].flags = 0;
                w->strips[slot].tex = w->tex2;
                w->strips[slot].variant = 0xB;
                w->strips[slot].nseg = 0x2D;
                w->strips[slot].seed = (rand() >> 4) & 0xFF;
                w->strips[slot].table = w->noise;
                w->strips[slot].color = c_strip;
                w->strips[slot].scale_b = 3.0f;
                w->strips[slot].half = 0.300000012f;
                w->strips[slot].scale_a = 2.20000005f;
                w->strips[slot].pos = *p;
            }
            for (j = 0; j < 8; j++) {
                slot = fx_find_free_tail2(w->tails, 16);
                if (slot >= 0) {
                    w->tails[slot].life_max = 0x16;
                    w->tails[slot].life = 0x16;
                    w->tails[slot].delay = j;
                    w->tails[slot].flags = 2;
                    w->tails[slot].tex = w->tex2;
                    w->tails[slot].variant = 3;
                    w->tails[slot].nseg = 0x23;
                    w->tails[slot].seed = (rand() >> 4) & 0xFF;
                    w->tails[slot].table = w->noise;
                    w->tails[slot].scale = 0.899999976f;
                    w->tails[slot].zscale = 3.5f;
                    w->tails[slot].length = 1.0f;
                    w->tails[slot].dlength = 0.0f;
                    w->tails[slot].fade = 8;
                    w->tails[slot].color_a = c_tail_a;
                    w->tails[slot].color_b = c_tail_b;
                    w->tails[slot].pos = *p;
                    w->tails[slot].pos.y = w->tails[slot].pos.y + (6.0f - (f32)(j * 3));
                }
            }
        }
        battle_model_front_point(w->source, &pts[0]);
        pts[0].y = 12.0f;
        slot = fx_find_free_disc(w->discs, 3);
        if (slot >= 0) {
            w->discs[slot].life_max = 8;
            w->discs[slot].life = 8;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0x80;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc1a;
            w->discs[slot].c2 = c_disc1b;
            w->discs[slot].radius = 45.0f;
            w->discs[slot].width = 0.0f;
            w->discs[slot].dradius = 0.0f;
            w->discs[slot].pos = pts[0];
        }
        w->light.life_max = 0x1E;
        w->light.life = 0x1E;
        w->light.delay = 0;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = pts[0];
        break;
    case 0x8C:
        return 5;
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
    fx_burst_step(&w->burst, ot, w->frame);
    fx_splines_step(w->ribbon, ot, 2);
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(w->beams, ot, 2);
    fx_strips_step(w->strips, ot, 2);
    fx_motes_step(w->motes, ot, 100);
    fx_tails2_step(w->tails, ot, 16);
    return w->frame == 0x5E;
}
