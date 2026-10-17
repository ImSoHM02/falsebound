/*
 * Effect module b131. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/ring/fx_twists_step.inc" /* @text 0xD08 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x13E8 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x1C14 */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x218C */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x27A8 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xCD8) */

/*
 * The state of effect b131 (sixteen twisted bands strung along an arch between the two targets,
 * built in two steps at frames 0x18 and 0x28 and then a beam, a disc, tails and debris at the
 * second target, with a light), in the slot's work area. It is an image of nothing on disc: the
 * module lays it out itself (0x1D50 bytes, cleared when the effect starts).
 */
typedef struct B131Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex0;
    /* 0x0014 */ GameTexBuf* tex1;
    /* 0x0018 */ GameTexBuf* tex2;
    /* 0x001C */ FxDebris debris[100];
    /* 0x146C */ FxDisc discs[3];
    /* 0x152C */ FxBeam beam;
    /* 0x1570 */ FxTail tails[4];
    /* 0x1650 */ FxTwist twists[16];
    /* 0x1AD0 */ u8 pad1ad0[0x1B60 - 0x1AD0];
    /* 0x1B60 */ Vec path[16];
    /* 0x1C20 */ Vec saved;
    /* 0x1C2C */ FxLight light;
    /* 0x1C50 */ u8 noise[256];
} B131Work;

/* The rotation that turns the Y axis onto the direction d (about X by its elevation, about Y by its heading). */
static inline void fx_aim_mtx(Mtx m, Vec* d)
{
    Vec rv;
    f32 len;

    len = fx_sqrtf(d->x * d->x + d->z * d->z);
    rv.x = fx_atan2(len, d->y);
    rv.y = fx_atan2(d->x, d->z);
    rv.z = 0.0f;
    math_mtx_euler(m, &rv);
}

s32 _unresolved(void* arg, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static const GXColor c_beam0 = { 0x00, 0x00, 0xC0, 0x00 };
    static const GXColor c_beam1 = { 0x80, 0x80, 0x80, 0xC0 };
    static const GXColor c_disc_a = { 0x00, 0x00, 0x00, 0x00 };
    static const GXColor c_disc_b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_tail_a = { 0xC0, 0x30, 0x40, 0x90 };
    static const GXColor c_tail_b = { 0xC0, 0x30, 0x40, 0x60 };
    static const GXColor c_debris = { 0xC0, 0x60, 0x40, 0x80 };
    static const GXColor c_light = { 0xFF, 0x80, 0x60, 0xFF };
    static const GXColor c_tw_b = { 0xA0, 0xA0, 0xA0, 0xA0 };
    static const GXColor c_tw_a = { 0x80, 0x20, 0xC0, 0x00 };
    GfxOT* ot;
    B131Work* w;
    Vec tv;
    Vec v;
    /* The arch's parameter block (address-taken: the arch code reads n, amp, a0 and da back from the frame). */
    struct {
        s32 n;
        f32 amp;
        f32 a0;
        f32 da;
        Vec a;
        Vec b;
        Vec* pp;
    } hx;
    Vec lp;
    Vec d;
    Vec* pp;
    Mtx m;
    GXColor col;
    f32 mag;
    f32 len;
    f32 stepdeg;
    f32 dy;
    f32 r;
    f32 ang;
    f32 dx;
    f32 dz;
    s32 i;
    s32 idx;
    s32 k;
    s32 tick;
    s32 slot;
    u8* np;

    w = arg;
    ot = fn_800A1998();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B131Work));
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
        w->tex0 = (GameTexBuf*)asset_get_image(4, 0, 0x2B);
        w->tex1 = (GameTexBuf*)asset_get_image(4, 0, 0x26);
        w->tex2 = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
        fn_800ACEB0(w->target, 0, 0x23);
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x19:
        fn_800ACE40(w->target, 0, &w->saved);
        break;
    case 0x18:
    case 0x28:
        hx.n = 0xF;
        hx.amp = 30.0f;
        hx.a0 = 180.0f;
        hx.da = 0.0f;
        hx.pp = w->path;
        if (w->frame == 0x18) {
            fn_800ACE40(w->target, 0, &hx.a);
            fn_800AD120(w->source, &hx.b);
        } else {
            fn_800AD120(w->source, &hx.a);
            hx.b = w->saved;
        }
        pp = hx.pp;
        *pp = hx.a;
        pp++;
        d.x = hx.b.x - hx.a.x;
        d.y = hx.b.y - hx.a.y;
        d.z = hx.b.z - hx.a.z;
        mag = PSVECMag(&d);
        dy = mag / (f32)hx.n;
        stepdeg = 180.0f / (f32)hx.n;
        fx_aim_mtx(m, &d);
        for (k = 1; k < hx.n + 1; k++) {
            r = hx.amp * (f32)sin(3.14159274f * (stepdeg * (f32)k) / 180.0f);
            ang = 3.14159274f * (hx.a0 + (f32)k * hx.da) / 180.0f;
            lp.x = r * (f32)cos(ang);
            lp.z = r * (f32)sin(ang);
            lp.y = dy * (f32)k;
            PSMTXMultVec(m, &lp, pp);
            pp->x += hx.a.x;
            pp->y += hx.a.y;
            pp->z += hx.a.z;
            pp++;
        }
        break;
    case 0x26:
        fn_800AD120(w->source, &v);
        w->beam.life_max = 0x18;
        w->beam.life = 0x18;
        w->beam.delay = 0;
        w->beam.flags = 0;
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
        w->discs[0].c1 = c_disc_a;
        w->discs[0].c2 = c_disc_b;
        w->discs[0].radius = 2.0f;
        w->discs[0].width = 2.0f;
        w->discs[0].dradius = 1.20000005f;
        w->discs[0].pos = v;
        for (idx = 0; idx < 4; idx++) {
            slot = fx_find_free_tail(w->tails, 4);
            if (slot >= 0) {
                w->tails[slot].life_max = 0x1C;
                w->tails[slot].life = 0x1C;
                w->tails[slot].delay = idx;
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
                w->tails[slot].pos = v;
            }
        }
        for (k = 0; k < 100; k++) {
            tick = fx_find_free_debris(w->debris, 100);
            if (tick >= 0) {
                u8 ddly;

                ddly = (rand() >> 4) & 0xF;
                w->debris[tick].life_max = 0x24;
                w->debris[tick].life = 0x24;
                w->debris[tick].delay = ddly;
                w->debris[tick].flags = 0x41;
                w->debris[tick].tex = w->tex1;
                w->debris[tick].variant = 0;
                w->debris[tick].blend = 1;
                w->debris[tick].color = c_debris;
                w->debris[tick].size = 1.5f;
                w->debris[tick].dsize = -0.0299999993f;
                w->debris[tick].accel = -0.0299999993f;
                w->debris[tick].pos = v;
                w->debris[tick].vel.x = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
                w->debris[tick].vel.y = 0.300000012f + (f32)((rand() >> 4) % 220 - 0x6E) / 100.0f;
                w->debris[tick].vel.z = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
            }
        }
        w->light.life_max = 0x1E;
        w->light.life = 0x1E;
        w->light.delay = 0;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = v;
        break;
    case 0x5A:
        return 5;
    }
    if (w->frame >= 0x18 && w->frame < 0x38) {
        idx = w->frame - 0x28;
        if (w->frame < 0x28) {
            idx = w->frame - 0x18;
        }
        slot = fx_find_free_twist(w->twists, 0x10);
        if (slot >= 0) {
            w->twists[slot].pad2 = 8;
            w->twists[slot].life = 8;
            w->twists[slot].delay = 0;
            w->twists[slot].flags = 1;
            w->twists[slot].color_b = c_tw_b;
            w->twists[slot].color_a = c_tw_a;
            w->twists[slot].blend = 0;
            w->twists[slot].n = 0x12;
            w->twists[slot].tex = 0x2B;
            w->twists[slot].twist = 30.0f;
            w->twists[slot].rx = 5.0f;
            w->twists[slot].ry = 0.5f;
            w->twists[slot].drx = w->twists[slot].dry = 0.0f;
            w->twists[slot].phase = -60.0f * (f32)idx;
            w->twists[slot].dphase = -60.0f;
            w->twists[slot].len = 2.0f;
            w->twists[slot].pos = w->path[idx];
            dx = w->path[idx + 1].x - w->path[idx].x;
            dz = w->path[idx + 1].z - w->path[idx].z;
            dy = w->path[idx + 1].y - w->path[idx].y;
            len = fx_sqrtf(dx * dx + dz * dz);
            w->twists[slot].rot.x = fx_atan2(len, dy);
            w->twists[slot].rot.y = fx_atan2(dx, dz);
            w->twists[slot].rot.z = 0.0f;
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
    fx_twists_step(w->twists, ot, 16);
    fx_debris_step(w->debris, ot, 100);
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(&w->beam, ot, 1);
    fx_tails_step(w->tails, ot, 4);
    return w->frame == 0x26;
}
