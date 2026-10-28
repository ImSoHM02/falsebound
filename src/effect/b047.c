/*
 * Effect module b047. Protocol and naming: effect/effect.h; the shared bodies are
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

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xF3C */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x214C */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x27B4 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x2D28 */
#include "effect/lib/common/light_step.inc"
#include "effect/lib/common/shake_step.inc"
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x338C */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x3A78 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x42A4 */
#include "effect/lib/debris/fx_halos_step.inc" /* @text 0x481C */
#include "effect/lib/ring/fx_coils_step.inc" /* @text 0x4E10 */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x53C0 */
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
/* @text 0x8 _unresolved (size 0xF34) */

/*
 * The state of effect b047 (a burst and a ribbon, then at frame 0x1F forty coils, discs, a beam
 * and two kinds of debris at the second target, with halos spawned every frame from 0x1F to 0x36,
 * a camera shake and a light), in the slot's work area. It is an image of nothing on disc: the
 * module lays it out itself (0x3A8C bytes, cleared when the effect starts).
 */
typedef struct B047Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex[8];
    /* 0x0030 */ FxHist hist[20];
    /* 0x0170 */ FxRibbon2 ribbon[2];
    /* 0x0200 */ FxDisc discs[3];
    /* 0x02C0 */ FxDebris debris[90];
    /* 0x1508 */ u8 pad1508[0x1668 - 0x1508];
    /* 0x1668 */ FxBeam beam;
    /* 0x16AC */ FxCoil coils[40];
    /* 0x200C */ FxHalo halos[50];
    /* 0x264C */ FxCamShake shake;
    /* 0x2670 */ FxBurst burst;
    /* 0x3968 */ FxLight light;
    /* 0x398C */ u8 noise[256];
} B047Work;

s32 _unresolved(void* arg, s32 cmd)
{
    static GXColor c_rb_a = { 0x80, 0x80, 0x80, 0x50 };
    static GXColor c_rb_b = { 0x00, 0x00, 0x80, 0x20 };
    static GXColor c_coil_a = { 0xA0, 0x80, 0x80, 0x00 };
    static GXColor c_coil_b = { 0xA0, 0x80, 0x80, 0x80 };
    static GXColor c_disc0a = { 0x80, 0x00, 0x00, 0x20 };
    static GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_disc1a = { 0x00, 0x00, 0x00, 0x00 };
    static GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xFF };
    static GXColor c_beam0 = { 0x80, 0x80, 0x20, 0x00 };
    static GXColor c_beam1 = { 0x80, 0x80, 0x80, 0x28 };
    static GXColor c_debris_a = { 0xC0, 0x60, 0x10, 0xC0 };
    static GXColor c_debris_b = { 0xC0, 0x40, 0x10, 0x80 };
    static GXColor c_light = { 0xFF, 0x80, 0x40, 0xFF };
    Vec tv;
    Vec v;
    s32 i;
    s32 j;
    s32 k;
    s32 tick;
    s32 slot;
    u8* np;
    B047Work* w;
    GfxOT* ot;

    w = arg;
    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(arg, 0, sizeof(B047Work));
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
        w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x3A);
        w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x26);
        w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x32);
        w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0);
        w->tex[5] = (GameTexBuf*)asset_get_image(4, 0, 0x3A);
        w->tex[6] = (GameTexBuf*)asset_get_image(4, 0, 0x2F);
        w->tex[7] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
        battle_model_set_attach_joint(w->target, 0, 0x4A);
        battle_model_set_attach_joint(w->target, 1, 0x4B);
        cam_get_eye(-1, &w->shake.eye);
        cam_get_interest(-1, &w->shake.interest);
        w->burst.mode = dbg_var_get(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0xF;
        w->burst.trigger[1] = 0x20;
        w->burst.kind[0] = 1;
        w->burst.kind[1] = 0;
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0xF:
        w->ribbon[0].life_max = 0x1C;
        w->ribbon[0].life = 0x1C;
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
    case 0x1F:
        battle_model_front_point(w->source, &v);
        v.y = 17.0f;
        for (k = 0; k < 40; k++) {
            u8 lf;

            lf = ((rand() >> 4) & 3) + 0x22;
            w->coils[k].life_max = lf;
            w->coils[k].life = lf;
            w->coils[k].delay = 0;
            w->coils[k].flags = 1;
            w->coils[k].tex = w->tex[6];
            w->coils[k].color_a = c_coil_a;
            w->coils[k].color_b = c_coil_b;
            w->coils[k].nseg = 4;
            w->coils[k].flat = w->coils[k].life_max;
            w->coils[k].pos = v;
            w->coils[k].radius = 1.79999995f;
            w->coils[k].rise = 2.5f;
            w->coils[k].len = 2.0f;
            w->coils[k].vrate = 0.0f;
            w->coils[k].rot.x = 3.14159274f * ((f32)(((rand() >> 4) % 180) * 200 - 0x4650) / 100.0f) / 180.0f;
            w->coils[k].rot.y = 3.14159274f * ((f32)(((rand() >> 4) % 180) * 200 - 0x4650) / 100.0f) / 180.0f;
            w->coils[k].rot.z = 3.14159274f * ((f32)(((rand() >> 4) % 180) * 200 - 0x4650) / 100.0f) / 180.0f;
        }
        w->discs[0].life_max = 0x28;
        w->discs[0].life = 0x28;
        w->discs[0].delay = 0;
        w->discs[0].flags = 0x84;
        w->discs[0].nseg = 9;
        w->discs[0].c1 = c_disc0a;
        w->discs[0].c2 = c_disc0b;
        w->discs[0].radius = 1.0f;
        w->discs[0].width = 0.0f;
        w->discs[0].dradius = 0.600000024f;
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
        w->beam.life_max = 0x26;
        w->beam.life = 0x26;
        w->beam.delay = 0;
        w->beam.flags = 2;
        w->beam.c0 = c_beam0;
        w->beam.c1 = c_beam1;
        w->beam.nseg = 0x78;
        w->beam.seed = (rand() >> 4) & 0xFF;
        w->beam.table = w->noise;
        w->beam.scale = 3.5f;
        w->beam.half = 1.0f;
        w->beam.pos = v;
        w->beam.drot.y = 0.0174532924f;
        for (j = 0; j < 6; j++) {
            slot = fx_find_free_debris(w->debris, 90);
            if (slot >= 0) {
                u8 dly;

                dly = (rand() >> 4) & 3;
                w->debris[slot].life = w->debris[slot].life_max = 0x22;
                w->debris[slot].delay = dly;
                w->debris[slot].flags = rand() & 0x30;
                w->debris[slot].tex = w->tex[7];
                w->debris[slot].variant = 0;
                w->debris[slot].blend = 1;
                w->debris[slot].color = c_debris_a;
                w->debris[slot].size = 4.0f;
                w->debris[slot].dsize = 0.800000012f;
                w->debris[slot].accel = 0.0f;
                w->debris[slot].pos = v;
                w->debris[j].pos.x = w->debris[j].pos.x + (f32)((rand() >> 4) % 8 * 200 - 0x320) / 100.0f;
                w->debris[j].pos.y = w->debris[j].pos.y + (f32)((rand() >> 4) % 8 * 200 - 0x320) / 100.0f;
                w->debris[j].pos.z = w->debris[j].pos.z + (f32)((rand() >> 4) % 8 * 200 - 0x320) / 100.0f;
            }
        }
        for (tick = 0; tick < 80; tick++) {
            slot = fx_find_free_debris(w->debris, 90);
            if (slot >= 0) {
                u8 lf;

                lf = ((rand() >> 4) & 0xF) + 0x1A;
                w->debris[slot].life_max = lf;
                w->debris[slot].life = lf;
                w->debris[slot].delay = 4;
                w->debris[slot].flags = 0x41;
                w->debris[slot].tex = w->tex[2];
                w->debris[slot].variant = 0;
                w->debris[slot].blend = 1;
                w->debris[slot].color = c_debris_b;
                w->debris[slot].size = 1.60000002f;
                w->debris[slot].dsize = -0.0199999996f;
                w->debris[slot].accel = -0.0299999993f;
                w->debris[slot].pos = v;
                w->debris[slot].vel.x = (f32)((rand() >> 4) % 210 - 0x69) / 100.0f;
                w->debris[slot].vel.y = 0.800000012f + (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
                w->debris[slot].vel.z = (f32)((rand() >> 4) % 210 - 0x69) / 100.0f;
            }
        }
        w->shake.life_max = 0xA;
        w->shake.life = 0xA;
        w->shake.delay = 1;
        w->shake.amp = 14.0f;
        w->shake.factor = 0.600000024f;
        w->light.life_max = 0x26;
        w->light.life = 0x26;
        w->light.delay = 0;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = v;
        break;
    case 0x50:
        return 5;
    }
    if (w->frame >= 0x1F && w->frame < 0x36) {
        battle_model_front_point(w->source, &v);
        v.y = 17.0f;
        for (cmd = 0; cmd < 2; cmd++) {
            slot = fx_find_free_halo(w->halos, 50);
            if (slot >= 0) {
                w->halos[slot].life_max = 0x14;
                w->halos[slot].life = 0x14;
                w->halos[slot].delay = 0;
                if (cmd & 1) {
                    w->halos[slot].flags = 1;
                } else {
                    w->halos[slot].flags = 4;
                }
                w->halos[slot].r = 3.0f;
                w->halos[slot].dr = 1.0f;
                w->halos[slot].ang = 0.0f;
                w->halos[slot].dang = (f32)((rand() >> 4) % 150 - 0x4B) / 100.0f;
                w->halos[slot].pos = v;
                w->halos[slot].pos.x = w->halos[slot].pos.x + (f32)((rand() >> 4) % 8 * 200 - 0x320) / 100.0f;
                w->halos[slot].pos.y = w->halos[slot].pos.y + (f32)((rand() >> 4) % 8 * 200 - 0x320) / 100.0f;
                w->halos[slot].pos.z = w->halos[slot].pos.z + (f32)((rand() >> 4) % 8 * 200 - 0x320) / 100.0f;
            }
        }
    }
    fx_light_step(&w->light);
    fx_burst_step(&w->burst, ot, w->frame);
    fx_cam_shake_step(&w->shake);
    fx_splines_step(w->ribbon, ot, 1);
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(&w->beam, ot, 1);
    fx_debris_step(w->debris, ot, 90);
    fx_coils_step(w->coils, ot, 40);
    fx_halos_step(w->halos, ot, 50);
    return w->frame == 0x1F;
}
