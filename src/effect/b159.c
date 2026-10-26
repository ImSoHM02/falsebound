/*
 * Effect module b159. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxb159.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0x13F4 */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x2604 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x2C6C */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x31E0 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x3844 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x3F30 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x475C */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x4CD4 */
#include "effect/lib/strip/fx_strips_step_b159.inc" /* @text 0x52F0 */
#include "effect/lib/strip/fx_b159_bridges_step.inc" /* @text 0x58F8 */
#include "effect/lib/ring/fx_loops_step.inc" /* @text 0x5E5C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */

#include "effect/lib/common/shake_step.inc"


static inline void fx_b159_dir(Vec* r, f32 d, f32 dx, f32 dz)
{
    r->x = fx_atan2(fx_sqrtf(d), 0.0f);
    r->y = fx_atan2(dx, dz);
    r->z = 0.0f;
}

/* @text 0x30 _unresolved (size 0x13C4) */
/*
 * The effect function of b159: the start clears the work area, takes both targets, picks the side, fills the noise
 * table, loads six textures, sets two attachment points of the first target, sets the burst up and saves the camera.
 * At frame 0x1C a spline starts at the first target; at frame 0x26 (the hit: the result is 1 on that frame) a line of
 * 20 points is laid from the second target towards the first, with a loop at its start, three rings, 19 bridges and
 * loops along it, 20 strips, six beams, two discs, a camera shake and a light. From frame 0x2B to 0x3D ten debris rise
 * from every other point of the line each frame. Frame 0x5F ends the effect.
 */
s32 _unresolved(void* arg, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static const GXColor c_rb_a = { 0x50, 0x50, 0x80, 0x60 };
    static const GXColor c_rb_b = { 0x40, 0x10, 0x80, 0x40 };
    static const GXColor c_lp_b = { 0xC0, 0x50, 0x00, 0x00 };
    static const GXColor c_lp_a = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_rg2_a = { 0x60, 0x60, 0x60, 0x40 };
    static const GXColor c_rg2_b = { 0x20, 0x20, 0x20, 0x00 };
    static const GXColor c_rg_a = { 0x80, 0x80, 0x80, 0x50 };
    static const GXColor c_rg_b = { 0x30, 0x30, 0x30, 0x00 };
    static const GXColor c_br_a = { 0xC0, 0x80, 0x80, 0x50 };
    static const GXColor c_br_b = { 0x80, 0x40, 0x10, 0x00 };
    static const GXColor c_lp2_b = { 0xC0, 0x60, 0x30, 0x00 };
    static const GXColor c_lp2_a = { 0xC0, 0x60, 0x30, 0x48 };
    static const GXColor c_st = { 0x80, 0x60, 0x30, 0x20 };
    static const GXColor c_bm_0 = { 0x40, 0x00, 0x80, 0x00 };
    static const GXColor c_bm_1 = { 0x80, 0x80, 0x80, 0x80 };
    static const GXColor c_dc_1 = { 0x40, 0x00, 0x80, 0x40 };
    static const GXColor c_dc_2 = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_dc2_1 = { 0x00, 0x00, 0x00, 0x00 };
    static const GXColor c_dc2_2 = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_light = { 0xFF, 0xC0, 0x70, 0xFF };
    static const GXColor c_db = { 0x80, 0x80, 0x80, 0x80 };
    B159Work* w;
    GfxOT* ot;
    Mtx m;
    Vec tv;
    Vec a;
    Vec b;
    Vec v;
    Vec rv;
    Vec rot;
    GXColor col;
    Vec sv;
    f32 dx;
    f32 dz;
    f32 d;
    s32 i;
    s32 k;
    s32 t;
    s32 slot;
    s32 tick;
    u8* np;

    w = arg;
    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(arg, 0, sizeof(B159Work));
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
        w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 5);
        w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x34);
        w->tex[5] = (GameTexBuf*)asset_get_image(4, 0, 8);
        battle_model_set_attach_joint(w->target, 0, 0x1E);
        battle_model_set_attach_joint(w->target, 1, 0x1F);
        w->burst.mode = dbg_var_get(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0x15;
        w->burst.trigger[1] = 0x24;
        w->burst.kind[0] = 1;
        w->burst.kind[1] = 0;
        cam_get_eye(-1, &w->shake.eye);
        cam_get_interest(-1, &w->shake.interest);
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x1C:
        w->rb[0].life_max = 0x1E;
        w->rb[0].life = 0x1E;
        w->rb[0].delay = 0;
        w->rb[0].flags = 1;
        w->rb[0].tex = w->tex[0];
        w->rb[0].hist = w->hist;
        w->rb[0].hist_count = 0x14;
        w->rb[0].n = 8;
        w->rb[0].mode = 0;
        w->rb[0].attach[0] = 1;
        w->rb[0].attach[1] = 0;
        w->rb[0].handle = w->target;
        w->rb[0].width = 1.0f;
        w->rb[0].color_a = c_rb_a;
        w->rb[0].color_b = c_rb_b;
        for (t = 0; t < w->rb[0].n + 1; t++) {
            w->rb[0].ring[1][t] = -1;
            w->rb[0].ring[0][t] = -1;
        }
        break;
    case 0x26:
        fn_800AD180(w->source, &a);
        battle_model_center(w->source, &b);
        dx = b.x - a.x;
        a.y = 0.1f;
        dz = b.z - a.z;
        d = dx * dx + dz * dz;
        fx_b159_dir(&rv, d, dx, dz);
        math_mtx_euler(m, &rv);
        v.y = 7.0f;
        v.x = v.z = 0.0f;
        PSMTXMultVec(m, &v, &v);
        for (i = 0; i < 20; i++) {
            w->pts[i] = a;
            w->pts[i].y = 0.05f;
            w->pts[i].x = w->pts[i].x + (v.x * (f32)i + (f32)((rand() >> 4) % 6 * 200 - 0x258) / 100.0f);
            w->pts[i].z = w->pts[i].z + v.z * (f32)i;
        }
        slot = fx_find_free_loop(w->loops, 23);
        if (slot >= 0) {
            w->loops[slot].life_max = 0x20;
            w->loops[slot].life = 0x20;
            w->loops[slot].delay = 0;
            w->loops[slot].flags = 0;
            w->loops[slot].nseg = 9;
            w->loops[slot].color_b = c_lp_b;
            w->loops[slot].color_a = c_lp_a;
            w->loops[slot].rx = 8.0f;
            w->loops[slot].ry = 0.0f;
            w->loops[slot].drx = 0.6f;
            w->loops[slot].dry = 0.0f;
            w->loops[slot].pos = w->pts[0];
        }
        for (i = 0; i < 3; i++) {
            slot = fx_find_free_ring(w->rings, 4);
            if (slot >= 0) {
                w->rings[slot].life = w->rings[slot].pad2 = 0x18;
                w->rings[slot].delay = i * 3;
                w->rings[slot].flags = 0;
                if (w->burst.mode == 2) {
                    w->rings[slot].tex = w->tex[4];
                    w->rings[slot].segs = 9;
                    w->rings[slot].color_a = c_rg2_a;
                    w->rings[slot].color_b = c_rg2_b;
                    w->rings[slot].inner = 4.0f;
                    w->rings[slot].outer = 0.0f;
                    w->rings[slot].d_inner = 2.0f;
                    w->rings[slot].d_outer = 1.5f;
                    w->rings[slot].du = 0.5f;
                } else {
                    w->rings[slot].tex = w->tex[5];
                    w->rings[slot].segs = 9;
                    w->rings[slot].color_a = c_rg_a;
                    w->rings[slot].color_b = c_rg_b;
                    w->rings[slot].inner = 3.0f;
                    w->rings[slot].outer = 0.0f;
                    w->rings[slot].d_inner = 2.0f;
                    w->rings[slot].d_outer = 1.5f;
                    w->rings[slot].du = 2.0f;
                }
                w->rings[slot].pos = a;
                w->rings[slot].pos.y = 0.5f;
                w->rings[slot].rot.y = 0.13f * (f32)i;
            }
        }
        for (i = 0; i < 19; i++) {
            slot = fx_find_free_b159_bridge(w->bridges, 20);
            if (slot >= 0) {
                t = i >> 1;
                k = i + 0x20 - t;
                w->bridges[slot].life = w->bridges[slot].life_max = k;
                w->bridges[slot].delay = t;
                w->bridges[slot].k4 = 1.0f;
                w->bridges[slot].flags = 1;
                w->bridges[slot].size = 5.0f;
                w->bridges[slot].a = w->pts[i];
                w->bridges[slot].b = w->pts[i + 1];
                w->bridges[slot].color_a = c_br_a;
                w->bridges[slot].color_b = c_br_b;
            }
            slot = fx_find_free_loop(w->loops, 23);
            if (slot >= 0) {
                k = i + 0x20;
                w->loops[slot].life = w->loops[slot].life_max = k;
                w->loops[slot].delay = 0;
                w->loops[slot].flags = 0;
                w->loops[slot].nseg = 4;
                w->loops[slot].color_b = c_lp2_b;
                w->loops[slot].color_a = c_lp2_a;
                w->loops[slot].rx = 9.0f;
                w->loops[slot].ry = 0.0f;
                w->loops[slot].pos = w->pts[i + 1];
            }
        }
        for (i = 0; i < 20; i++) {
            slot = fx_find_free_stripb(w->strips, 20);
            if (slot >= 0) {
                w->strips[slot].life_max = 0x20;
                w->strips[slot].life = 0x20;
                w->strips[slot].delay = i;
                w->strips[slot].flags = 0;
                w->strips[slot].variant = 0xA;
                w->strips[slot].nseg = 0x19;
                w->strips[slot].seed = (rand() >> 4) & 0xFF;
                w->strips[slot].table = w->noise;
                w->strips[slot].color = c_st;
                w->strips[slot].scale_b = 4.5f;
                w->strips[slot].half = 1.5f;
                w->strips[slot].scale_a = 12.0f;
                w->strips[slot].pos = w->pts[i];
                w->strips[slot].rot.x = 0.575958669f;
                v.x = fx_atan2(fx_sqrtf(d), 0.0f);
                v.y = fx_atan2(dx, dz);
                v.z = 0.0f;
                w->strips[slot].rot.y = v.y;
            }
        }
        for (i = 0; i < 6; i++) {
            slot = fx_find_free_beam(w->beams, 8);
            if (slot >= 0) {
                w->beams[slot].life = w->beams[slot].life_max = 0x13;
                w->beams[slot].delay = i * 2;
                w->beams[slot].flags = 1;
                w->beams[slot].c0 = c_bm_0;
                w->beams[slot].c1 = c_bm_1;
                w->beams[slot].nseg = 0x23;
                w->beams[slot].seed = (rand() >> 4) & 0xFF;
                w->beams[slot].table = w->noise;
                w->beams[slot].scale = 6.0f;
                w->beams[slot].half = 1.5f;
                w->beams[slot].zscale = 0.5f;
                w->beams[slot].drot.y = (3.1415927f * (1.0f + (f32)((rand() >> 4) % 100 - 0x32) / 100.0f)) / 180.0f;
                w->beams[slot].pos = a;
            }
        }
        w->discs[0].life_max = 0x1A;
        w->discs[0].life = 0x1A;
        w->discs[0].delay = 0;
        w->discs[0].flags = 0x84;
        w->discs[0].nseg = 9;
        w->discs[0].c1 = c_dc_1;
        w->discs[0].c2 = c_dc_2;
        w->discs[0].radius = 2.0f;
        w->discs[0].width = 2.0f;
        w->discs[0].dradius = 0.8f;
        w->discs[0].pos = a;
        slot = fx_find_free_disc(w->discs, 3);
        if (slot >= 0) {
            w->discs[slot].life_max = 8;
            w->discs[slot].life = 8;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0x80;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_dc2_1;
            w->discs[slot].c2 = c_dc2_2;
            w->discs[slot].radius = 50.0f;
            w->discs[slot].width = 0.0f;
            w->discs[slot].dradius = 0.0f;
            w->discs[slot].pos = a;
        }
        w->shake.life_max = 0xC;
        w->shake.life = 0xC;
        w->shake.delay = 0;
        w->shake.amp = 14.0f;
        w->shake.factor = 0.7f;
        w->light.life_max = 0x20;
        w->light.life = 0x20;
        w->light.delay = 0;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = a;
        w->light.pos.y = 15.0f;
        break;
    case 0x5F:
        return 5;
    }
    if (w->frame > 0x2A && w->frame < 0x3E) {
        fn_800AD180(w->source, &a);
        battle_model_center(w->source, &b);
        dx = b.x - a.x;
        dz = b.z - a.z;
        a.y = 0.1f;
        fx_b159_dir(&rot, dx * dx + dz * dz, dx, dz);
        math_mtx_euler(m, &rot);
        v.y = 1.0f;
        v.x = v.z = 0.0f;
        PSMTXMultVec(m, &v, &v);
        for (i = 0; i < 20; i += 2) {
            slot = fx_find_free_debris(w->debris, 100);
            if (slot >= 0) {
                k = ((rand() >> 4) & 0xF) + 0x18;
                w->debris[slot].life_max = k;
                w->debris[slot].life = k;
                w->debris[slot].delay = 0;
                w->debris[slot].flags = 0x41;
                w->debris[slot].tex = w->tex[3];
                w->debris[slot].variant = 0;
                w->debris[slot].blend = 1;
                w->debris[slot].color = c_db;
                w->debris[slot].size = 2.0f;
                w->debris[slot].dsize = -0.03f;
                w->debris[slot].accel = 0.0f;
                w->debris[slot].pos = w->pts[i];
                w->debris[slot].pos.x = w->debris[slot].pos.x + (f32)((rand() >> 4) % 2 * 200 - 200) / 100.0f;
                w->debris[slot].pos.z = w->debris[slot].pos.z + (f32)((rand() >> 4) % 2 * 200 - 200) / 100.0f;
                w->debris[slot].vel = v;
                w->debris[slot].vel.x = w->debris[slot].vel.x + (f32)((rand() >> 4) % 90 - 0x2D) / 100.0f;
                w->debris[slot].vel.z = w->debris[slot].vel.z + (f32)((rand() >> 4) % 90 - 0x2D) / 100.0f;
                w->debris[slot].vel.y = 1.0f + (f32)((rand() >> 4) % 120 - 0x3C) / 100.0f;
            }
        }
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
    fx_cam_shake_step(&w->shake);
    fx_burst_step(&w->burst, ot, w->frame);
    fx_debris_step(w->debris, ot, 100);
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(w->beams, ot, 8);
    fx_strips_step_b159(w->strips, ot, 20);
    fx_b159_bridges_step(w->bridges, ot, 20);
    fx_loops_step(w->loops, ot, 20);
    fx_splines_step(w->rb, ot, 1);
    fx_rings_step(w->rings, ot, 4);
    return w->frame == 0x26;
}
