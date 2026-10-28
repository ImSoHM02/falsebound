/*
 * Effect module b050. Protocol and naming: effect/effect.h; the shared bodies are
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

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xE48 */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x2058 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x26C0 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x2C34 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x3298 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x3984 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x41B0 */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x4728 */
#include "effect/lib/debris/fx_spinquads_step.inc" /* @text 0x4D44 */
#include "effect/lib/debris/fx_halos_step.inc" /* @text 0x52F4 */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_empty.inc" /* @text 0x4 */
/* @text 0x8 _unresolved (size 0xE40) */

/*
 * The state of effect b050 (a burst, then at frame 0x18 a ribbon on the first target, from frame 0x1B
 * halos at the second target and eight rings of growing squares laid out along the line between the two
 * targets until frame 0x3C, a disc following that line, debris, discs and a beam at frame 0x1B, and a
 * light), in the slot's work area. It is an image of nothing on disc: the module lays it out itself
 * (0x3290 bytes, cleared when the effect starts).
 */
typedef struct B050Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex[7];
    /* 0x002C */ u8 pad002c[4];
    /* 0x0030 */ FxSpinQuad quads[64];
    /* 0x0930 */ Vec jitter[64];
    /* 0x0C30 */ FxHist hist[20];
    /* 0x0D70 */ FxRibbon2 ribbon[1];
    /* 0x0DB8 */ u8 pad0db8[0xE00 - 0xDB8];
    /* 0x0E00 */ FxDisc discs[3];
    /* 0x0EC0 */ u8 pad0ec0[0x1020 - 0xEC0];
    /* 0x1020 */ FxDebris debris[20];
    /* 0x1430 */ FxHalo halos[80];
    /* 0x1E30 */ FxBeam beam;
    /* 0x1E74 */ FxBurst burst;
    /* 0x316C */ FxLight light;
    /* 0x3190 */ u8 noise[256];
} B050Work;

s32 _unresolved(void* arg, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static GXColor c_disc2a = { 0x80, 0x40, 0x00, 0x00 };
    static GXColor c_disc2b = { 0xC0, 0xC0, 0xC0, 0x30 };
    static GXColor c_light = { 0xFF, 0x80, 0x60, 0xFF };
    static GXColor c_rb_a = { 0x80, 0x80, 0x80, 0x70 };
    static GXColor c_rb_b = { 0x80, 0x80, 0x80, 0x30 };
    static GXColor c_debris = { 0xC0, 0x60, 0x10, 0xC0 };
    static GXColor c_disc0a = { 0xC0, 0x60, 0x00, 0x00 };
    static GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_disc1a = { 0x00, 0x00, 0x00, 0x00 };
    static GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xFF };
    static GXColor c_beam0 = { 0x80, 0x80, 0x00, 0x00 };
    static GXColor c_beam1 = { 0x80, 0x80, 0x80, 0x20 };
    static GXColor c_quad = { 0xC0, 0x40, 0x10, 0x60 };
    B050Work* w;
    GfxOT* ot;
    Vec p1;
    Vec p0;
    Vec tv;
    Vec v;
    Vec dv;
    GXColor col;
    s32 i;
    s32 j;
    s32 k;
    s32 tick;
    s32 slot;
    s32 idx;
    u8* np;

    w = arg;
    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(arg, 0, sizeof(B050Work));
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
        w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x3B);
        w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x3A);
        w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x26);
        w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 7);
        w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0);
        w->tex[5] = (GameTexBuf*)asset_get_image(4, 0, 0x3A);
        w->tex[6] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
        battle_model_set_attach_joint(w->target, 0, 0x42);
        battle_model_set_attach_joint(w->target, 1, 0x44);
        w->burst.mode = dbg_var_get(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0xF;
        w->burst.trigger[1] = 0x21;
        w->burst.kind[0] = 1;
        w->burst.kind[1] = 0;
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 2:
        w->discs[2].life_max = 0x4E;
        w->discs[2].life = 0x4E;
        w->discs[2].delay = 0;
        w->discs[2].flags = 0x84;
        w->discs[2].nseg = 9;
        w->discs[2].c1 = c_disc2a;
        w->discs[2].c2 = c_disc2b;
        w->discs[2].radius = 9.0f;
        w->discs[2].width = 0.0f;
        w->discs[2].dradius = 0.0f;
        w->light.life_max = 0x4E;
        w->light.life = 0x4E;
        w->light.delay = 0;
        w->light.flags = 2;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.attach = 1;
        w->light.handle = w->target;
        break;
    case 0x18:
        w->ribbon[0].life_max = 0x30;
        w->ribbon[0].life = 0x30;
        w->ribbon[0].delay = 0;
        w->ribbon[0].flags = 0;
        w->ribbon[0].tex = w->tex[0];
        w->ribbon[0].hist = w->hist;
        w->ribbon[0].hist_count = 0x14;
        w->ribbon[0].n = 8;
        w->ribbon[0].attach[0] = 1;
        w->ribbon[0].attach[1] = 0;
        w->ribbon[0].handle = w->target;
        w->ribbon[0].width = 1.0f;
        w->ribbon[0].color_a = c_rb_a;
        w->ribbon[0].color_b = c_rb_b;
        for (j = 0; j < w->ribbon[0].n + 1; j++) {
            w->ribbon[0].ring[1][j] = -1;
            w->ribbon[0].ring[0][j] = -1;
        }
        break;
    case 0x1B:
        battle_model_front_point(w->source, &v);
        v.y = 17.0f;
        for (k = 0; k < 20; k++) {
            slot = fx_find_free_debris(w->debris, 20);
            if (slot >= 0) {
                u8 dly;

                dly = (rand() >> 4) & 0xF;
                w->debris[slot].life = w->debris[slot].life_max = 0x20;
                w->debris[slot].delay = dly;
                w->debris[slot].flags = rand() & 0x30;
                w->debris[slot].tex = w->tex[6];
                w->debris[slot].variant = 0;
                w->debris[slot].blend = 1;
                w->debris[slot].color = c_debris;
                w->debris[slot].size = 2.0f;
                w->debris[slot].dsize = 0.400000006f;
                w->debris[slot].accel = -0.00999999978f;
                w->debris[slot].pos = v;
                w->debris[slot].vel.x = (f32)((rand() >> 4) % 110 - 0x37) / 100.0f;
                w->debris[slot].vel.y = 0.200000003f + (f32)((rand() >> 4) % 150 - 0x4B) / 100.0f;
                w->debris[slot].vel.z = (f32)((rand() >> 4) % 110 - 0x37) / 100.0f;
            }
        }
        w->discs[0].life_max = 0x2C;
        w->discs[0].life = 0x2C;
        w->discs[0].delay = 0;
        w->discs[0].flags = 0x84;
        w->discs[0].nseg = 9;
        w->discs[0].c1 = c_disc0a;
        w->discs[0].c2 = c_disc0b;
        w->discs[0].radius = 4.0f;
        w->discs[0].width = 0.0f;
        w->discs[0].dradius = 0.400000006f;
        w->discs[0].pos = v;
        w->discs[1].life_max = 6;
        w->discs[1].life = 6;
        w->discs[1].delay = 0;
        w->discs[1].flags = 0x80;
        w->discs[1].nseg = 9;
        w->discs[1].c1 = c_disc1a;
        w->discs[1].c2 = c_disc1b;
        w->discs[1].radius = 60.0f;
        w->discs[1].width = 0.0f;
        w->discs[1].dradius = 0.0f;
        w->discs[1].pos = v;
        w->beam.life_max = 0x28;
        w->beam.life = 0x28;
        w->beam.delay = 0;
        w->beam.flags = 2;
        w->beam.c0 = c_beam0;
        w->beam.c1 = c_beam1;
        w->beam.nseg = 0x78;
        w->beam.seed = (rand() >> 4) & 0xFF;
        w->beam.table = w->noise;
        w->beam.scale = 2.5f;
        w->beam.half = 1.0f;
        w->beam.pos = v;
        w->beam.drot.y = 0.0174532924f;
        break;
    case 0x50:
        return 5;
    }
    if (w->frame >= 0x1B && w->frame < 0x37) {
        battle_model_front_point(w->source, &v);
        v.y = 17.0f;
        for (j = 0; j < 3; j++) {
            slot = fx_find_free_halo(w->halos, 80);
            if (slot >= 0) {
                w->halos[slot].life_max = 0x18;
                w->halos[slot].life = 0x18;
                w->halos[slot].delay = 0;
                if (j == 2) {
                    w->halos[slot].flags = 1;
                } else {
                    w->halos[slot].flags = 0;
                }
                w->halos[slot].r = 4.5f;
                w->halos[slot].dr = 1.0f;
                w->halos[slot].ang = 0.0f;
                w->halos[slot].dang = (f32)((rand() >> 4) % 300 - 0x96) / 100.0f;
                w->halos[slot].pos = v;
                w->halos[slot].pos.x = w->halos[slot].pos.x + (f32)((rand() >> 4) % 12 * 200 - 0x4B0) / 100.0f;
                w->halos[slot].pos.y = w->halos[slot].pos.y + (f32)((rand() >> 4) % 12 * 200 - 0x4B0) / 100.0f;
                w->halos[slot].pos.z = w->halos[slot].pos.z + (f32)((rand() >> 4) % 12 * 200 - 0x4B0) / 100.0f;
            }
        }
    }
    if (w->frame < 0x3C) {
        battle_model_attach_pos(w->target, 0, &p0);
        battle_model_attach_pos(w->target, 1, &p1);
        dv.x = (p1.x - p0.x) / 9.0f;
        dv.y = (p1.y - p0.y) / 9.0f;
        dv.z = (p1.z - p0.z) / 9.0f;
        for (i = 0; i < 8; i++) {
            slot = fx_find_free_spinquad(&w->quads[i * 8], 8);
            if (slot >= 0) {
                u8 dly;

                idx = slot + i * 8;
                dly = (rand() >> 4) & 3;
                w->quads[idx].life = w->quads[idx].life_max = 0x10;
                w->quads[idx].delay = dly;
                w->quads[idx].flags = rand() & 0x30;
                w->quads[idx].tex = w->tex[5];
                w->quads[idx].color = c_quad;
                w->quads[idx].r = 1.5f + 0.300000012f * (f32)i;
                w->quads[idx].dr = 0.0149999997f + (f32)((rand() >> 4) % 50 - 0x19) / 100.0f;
                w->jitter[idx].x = (f32)((rand() >> 4) % 50 - 0x19) / 100.0f;
                w->jitter[idx].y = (f32)((rand() >> 4) % 50 - 0x19) / 100.0f;
                w->jitter[idx].z = (f32)((rand() >> 4) % 50 - 0x19) / 100.0f;
                w->quads[idx].dang = (f32)((rand() >> 4) % 300 - 0x96) / 100.0f;
            }
        }
        for (i = 0; i < 64; i++) {
            k = i / 8 + 1;
            w->quads[i].pos.x = w->jitter[i].x + (p0.x + dv.x * (f32)k);
            w->quads[i].pos.y = w->jitter[i].y + (p0.y + dv.y * (f32)k);
            w->quads[i].pos.z = w->jitter[i].z + (p0.z + dv.z * (f32)k);
        }
        w->discs[2].pos.x = p0.x + 5.0f * dv.x;
        w->discs[2].pos.y = p0.y + 5.0f * dv.y;
        w->discs[2].pos.z = p0.z + 5.0f * dv.z;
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
    fx_splines_step(w->ribbon, ot, 1);
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(&w->beam, ot, 1);
    fx_spinquads_step(w->quads, ot, 64);
    fx_debris_step(w->debris, ot, 20);
    fx_halos_step(w->halos, ot, 80);
    return w->frame == 0x1B;
}
