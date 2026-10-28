/*
 * Effect module b104. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x11D0 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x1838 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x1DAC */
#include "effect/lib/ring/fx_twists_step.inc" /* @text 0x2410 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x2AF0 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x331C */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x3894 */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x3EB0 */
#include "effect/lib/common/light_step_c.inc"
#include "effect/lib/strip/fx_strips_step.inc" /* @text 0x46AC */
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
/* @text 0x30 _unresolved (size 0x11A0) */

/*
 * The state of effect b104 (a burst, seven arches of twisted bands between the two targets built
 * at frame 0x46 and drawn up band by band, three waves of flashes with tails and strips at the
 * second target, a beam, discs and a light), in the slot's work area. It is an image of nothing on
 * disc: the module lays it out itself (0x3EB0 bytes, cleared when the effect starts).
 */
typedef struct B104Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex0;
    /* 0x0014 */ GameTexBuf* tex1;
    /* 0x0018 */ GameTexBuf* tex2;
    /* 0x001C */ FxDebris debris[50];
    /* 0x0A44 */ FxBeam beams[2];
    /* 0x0ACC */ FxTail tails[8];
    /* 0x0C8C */ FxDisc discs[9];
    /* 0x0ECC */ FxTwist twists[42];
    /* 0x1A9C */ Vec path[7][32];
    /* 0x251C */ FxStrip strips[25];
    /* 0x2A94 */ FxBurst burst;
    /* 0x3D8C */ FxLight light;
    /* 0x3DB0 */ u8 noise[256];
} B104Work;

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

/*
 * The arch of twist anchors from a to b: n + 1 points (the first at a) on a half sine of height amp across the line,
 * turned about it by a0 + k * da degrees, written to pp (b041's helper).
 */
typedef struct B104Arch {
    s32 n;
    f32 amp;
    f32 a0;
    f32 da;
    Vec a;
    Vec b;
    Vec* pp;
} B104Arch;

/* The point count of each of the seven arches (the last entry unused). */
typedef struct B104Counts {
    u8 n[8];
} B104Counts;

static inline void fx_b104_arch(B104Arch* hx)
{
    Vec d;
    Vec lp;
    Vec* pp;
    Mtx m;
    f32 mag;
    f32 ang;
    f32 dy;
    f32 stepdeg;
    s32 k;

    pp = hx->pp;
    *pp = hx->a;
    pp++;
    d.x = hx->b.x - hx->a.x;
    d.y = hx->b.y - hx->a.y;
    d.z = hx->b.z - hx->a.z;
    mag = PSVECMag(&d);
    dy = mag / (f32)hx->n;
    stepdeg = 180.0f / (f32)hx->n;
    fx_aim_mtx(m, &d);
    for (k = 1; k < hx->n + 1; k++) {
        /* mag now holds the point's distance from the line (variable reuse; its split web gives the target's FPRs) */
        mag = hx->amp * (f32)sin(3.14159274f * (stepdeg * (f32)k) / 180.0f);
        ang = 3.14159274f * (hx->a0 + (f32)k * hx->da) / 180.0f;
        lp.x = mag * (f32)cos(ang);
        lp.z = mag * (f32)sin(ang);
        lp.y = dy * (f32)k;
        PSMTXMultVec(m, &lp, pp);
        pp->x += hx->a.x;
        pp->y += hx->a.y;
        pp->z += hx->a.z;
        pp++;
    }
}

/* The 256 random bytes of the beams' and tails' noise table (an inline helper, as in b041 and b131). */
static inline void fx_noise_fill(u8* np)
{
    s32 i;

    for (i = 0; i < 256; i++) {
        *np = (rand() >> 4) & 0xFF;
        np++;
    }
}

/* The rotation that turns the Y axis onto the direction d, as angles (fx_aim_mtx without the matrix). */
static inline void fx_aim_rot(Vec* rv, Vec* d)
{
    f32 len;

    len = fx_sqrtf(d->x * d->x + d->z * d->z);
    rv->x = fx_atan2(len, d->y);
    rv->y = fx_atan2(d->x, d->z);
    rv->z = 0.0f;
}

s32 _unresolved(void* arg, s32 cmd)
{
    static const B104Counts counts_tpl = { { 0x1A, 0x16, 0x14, 0x1F, 0x10, 0x1C, 0x12, 0x00 } };
    B104Work* w;
    B104Counts counts;
    GfxOT* ot;
    B104Arch hx;
    Vec tv;
    Vec p;
    Vec d;   /* twist direction to the next arch point */
    Vec deg; /* strip rotation in degrees (fields promoted to registers) */
    GXColor col;
    s32 ret;
    s32 i;
    s32 j;
    s32 k;
    s32 idx;
    s32 tick;
    s32 slot;
    u8* np;

    w = arg;
    ot = gfx_get_ot();
    counts = counts_tpl;
    ret = 0;
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(arg, 0, sizeof(B104Work));
        w->target = effect_get_arg_c();
        w->source = effect_get_arg_b();
        battle_model_center(w->target, &tv);
        if (tv.z >= 0.0f) {
            w->scale = -1.0f;
        } else {
            w->scale = 1.0f;
        }
        fx_noise_fill(w->noise);
        w->tex0 = (GameTexBuf*)asset_get_image(4, 0, 0x2B);
        w->tex1 = (GameTexBuf*)asset_get_image(4, 0, 0x26);
        w->tex2 = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
        w->burst.mode = dbg_var_get(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0x14;
        w->burst.kind[0] = 2;
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x24:
        battle_model_center(w->target, &p);
        slot = fx_find_free_beam(w->beams, 2);
        if (slot >= 0) {
            w->beams[slot].life_max = 0x22;
            w->beams[slot].life = 0x22;
            w->beams[slot].delay = 0;
            w->beams[slot].flags = 0;
            w->beams[slot].c0 = (GXColor){ 0x00, 0x00, 0x60, 0x10 };
            w->beams[slot].c1 = (GXColor){ 0x80, 0x80, 0x80, 0x80 };
            w->beams[slot].nseg = 0x8C;
            w->beams[slot].seed = (rand() >> 4) & 0xFF;
            w->beams[slot].table = w->noise;
            w->beams[slot].scale = 1.79999995f;
            w->beams[slot].half = 0.800000012f;
            w->beams[slot].pos = p;
            w->beams[slot].drot.y = 0.0349065848f;
        }
        break;
    case 0x28:
        battle_model_center(w->target, &p);
        slot = fx_find_free_disc(w->discs, 9);
        if (slot >= 0) {
            w->discs[slot].life_max = 0x1C;
            w->discs[slot].life = 0x1C;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0xC0;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = (GXColor){ 0x40, 0x00, 0x60, 0x40 };
            w->discs[slot].c2 = (GXColor){ 0xB0, 0xB0, 0xB0, 0xB0 };
            w->discs[slot].radius = 43.5f;
            w->discs[slot].width = 2.0f;
            w->discs[slot].dradius = -1.5f;
            w->discs[slot].pos = p;
        }
        w->light.life_max = 0x1C;
        w->light.life = 0x1C;
        w->light.delay = 0;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 4.0f;
        w->light.color = (GXColor){ 0x80, 0xC0, 0xFF, 0xFF };
        battle_model_front_point(w->target, &w->light.pos);
        break;
    case 0x46:
        for (j = 0; j < 7; j++) {
            hx.n = counts.n[j] - 1;
            hx.amp = 35.0f;
            hx.a0 = 150.0f + 40.0f * (f32)j;
            hx.da = 0.0f;
            hx.pp = w->path[j];
            battle_model_center(w->target, &hx.a);
            battle_model_center(w->source, &hx.b);
            fx_b104_arch(&hx);
        }
        slot = fx_find_free_tail(w->tails, 8);
        if (slot >= 0) {
            w->tails[slot].life_max = 0x12;
            w->tails[slot].life = 0x12;
            w->tails[slot].delay = 0;
            w->tails[slot].flags = 2;
            w->tails[slot].tex = w->tex2;
            w->tails[slot].variant = 4;
            w->tails[slot].nseg = 0x96;
            w->tails[slot].seed = (rand() >> 4) & 0xFF;
            w->tails[slot].table = w->noise;
            w->tails[slot].scale = 2.5f;
            w->tails[slot].length = 1.5f;
            w->tails[slot].dlength = 0.0f;
            w->tails[slot].fade = 3;
            w->tails[slot].color_a = (GXColor){ 0x40, 0x40, 0xB0, 0x80 };
            w->tails[slot].color_b = (GXColor){ 0x30, 0x30, 0xB0, 0x10 };
            battle_model_center(w->target, &w->tails[slot].pos);
        }
        break;
    case 0x56:
        w->light.life_max = 0x24;
        w->light.life = 0x24;
        w->light.delay = 2;
        w->light.flags = 1;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 4.0f;
        w->light.color = (GXColor){ 0x80, 0xC0, 0xFF, 0xFF };
        battle_model_front_point(w->source, &w->light.pos);
        break;
    case 0x8C:
        return 5;
    }
    if (w->frame >= 0x46 && w->frame < 0x66) {
        k = w->frame - 0x46;
        for (i = 0; i < 7; i++) {
            if (k < counts.n[i]) {
                slot = fx_find_free_twist(w->twists, 0x2A);
                if (slot >= 0) {
                    w->twists[slot].pad2 = 6;
                    w->twists[slot].life = 6;
                    w->twists[slot].delay = 0;
                    w->twists[slot].flags = 7;
                    w->twists[slot].color_b = (GXColor){ 0x80, 0x80, 0x80, 0xC0 };
                    w->twists[slot].color_a = (GXColor){ 0x00, 0x00, 0xC0, 0x40 };
                    w->twists[slot].blend = 1;
                    w->twists[slot].n = 9;
                    w->twists[slot].tex = 0x2B;
                    w->twists[slot].twist = 0.0f;
                    w->twists[slot].rx = 10.0f;
                    w->twists[slot].ry = 4.0f;
                    w->twists[slot].dry = 0.0f;
                    w->twists[slot].drx = 0.0f;
                    if (i & 1) {
                        w->twists[slot].phase = -45.0f * (f32)k;
                        w->twists[slot].dphase = 0.0f;
                    } else {
                        w->twists[slot].phase = 45.0f * (f32)k;
                        w->twists[slot].dphase = 0.0f;
                    }
                    w->twists[slot].len = 2.0f;
                    w->twists[slot].pos = w->path[i][k];
                    d.x = w->path[i][k + 1].x - w->path[i][k].x;
                    d.y = w->path[i][k + 1].y - w->path[i][k].y;
                    d.z = w->path[i][k + 1].z - w->path[i][k].z;
                    fx_aim_rot(&w->twists[slot].rot, &d);
                }
            }
        }
    }
    for (i = 0; i < 7; i++) {
        if (w->frame == counts.n[i] + 0x44) {
            ret = 1;
            battle_model_center(w->source, &p);
            p.x += (f32)((rand() >> 4) % 2000 - 1000) / 100.0f;
            p.y += (f32)((rand() >> 4) % 1800 - 900) / 100.0f;
            p.z += (f32)((rand() >> 4) % 900 - 450) / 100.0f;
            slot = fx_find_free_disc(w->discs, 9);
            if (slot >= 0) {
                w->discs[slot].life_max = 0x1B;
                w->discs[slot].life = 0x1B;
                w->discs[slot].delay = 0;
                w->discs[slot].flags = 0x80;
                w->discs[slot].nseg = 9;
                w->discs[slot].c1 = (GXColor){ 0x20, 0x00, 0x80, 0x40 };
                w->discs[slot].c2 = (GXColor){ 0xC0, 0xC0, 0xC0, 0xC0 };
                w->discs[slot].radius = 5.0f;
                w->discs[slot].width = 0.0f;
                w->discs[slot].dradius = 0.300000012f;
                w->discs[slot].pos = p;
            }
            slot = fx_find_free_tail(w->tails, 8);
            if (slot >= 0) {
                w->tails[slot].life_max = 0x1C;
                w->tails[slot].life = 0x1C;
                w->tails[slot].delay = 0;
                w->tails[slot].flags = 2;
                w->tails[slot].tex = w->tex1;
                w->tails[slot].variant = 0;
                w->tails[slot].nseg = 0x23;
                w->tails[slot].seed = (rand() >> 4) & 0xFF;
                w->tails[slot].table = w->noise;
                w->tails[slot].scale = 1.70000005f;
                w->tails[slot].length = 0.800000012f;
                w->tails[slot].dlength = 0.0f;
                w->tails[slot].fade = 9;
                w->tails[slot].color_a = (GXColor){ 0x80, 0x50, 0x20, 0xC0 };
                w->tails[slot].color_b = (GXColor){ 0x80, 0x40, 0x20, 0x40 };
                w->tails[slot].pos = p;
            }
            for (idx = 0; idx < 3; idx++) {
                deg.x = (f32)((rand() >> 4) % 90);
                deg.y = (f32)((rand() >> 4) % 90);
                deg.z = (f32)((rand() >> 4) % 90);
                slot = fx_find_free_strip(w->strips, 0x19);
                if (slot >= 0) {
                    w->strips[slot].life_max = 0x1A;
                    w->strips[slot].life = 0x1A;
                    w->strips[slot].delay = 0;
                    w->strips[slot].flags = 0;
                    w->strips[slot].tex = w->tex2;
                    w->strips[slot].variant = 0xC;
                    w->strips[slot].nseg = 0x19;
                    w->strips[slot].seed = (rand() >> 4) & 0xFF;
                    w->strips[slot].table = w->noise;
                    w->strips[slot].color = (GXColor){ 0x40, 0x40, 0x80, 0x80 };
                    w->strips[slot].scale_b = 1.5f;
                    w->strips[slot].half = 0.300000012f;
                    w->strips[slot].scale_a = 3.20000005f;
                    w->strips[slot].pos = p;
                    switch (idx) {
                    case 0:
                        w->strips[slot].rot.x = 3.14159274f * deg.x / 180.0f;
                        w->strips[slot].rot.y = 3.14159274f * deg.y / 180.0f;
                        w->strips[slot].rot.z = 3.14159274f * deg.z / 180.0f;
                        break;
                    case 1:
                        w->strips[slot].rot.x = 3.14159274f * deg.x / 180.0f;
                        w->strips[slot].rot.y = 3.14159274f * deg.y / 180.0f;
                        w->strips[slot].rot.z = 3.14159274f * (90.0f + deg.z) / 180.0f;
                        break;
                    case 2:
                        w->strips[slot].rot.x = 3.14159274f * (90.0f + deg.x) / 180.0f;
                        w->strips[slot].rot.y = 3.14159274f * deg.y / 180.0f;
                        w->strips[slot].rot.z = 3.14159274f * deg.z / 180.0f;
                        break;
                    }
                }
            }
        }
    }
    fx_light_step_c(&w->light, &col);
    fx_burst_step(&w->burst, ot, w->frame);
    fx_twists_step(w->twists, ot, 0x2A);
    fx_debris_step(w->debris, ot, 50);
    fx_discs_step(w->discs, ot, 9);
    fx_beams_step(w->beams, ot, 2);
    fx_tails_step(w->tails, ot, 8);
    fx_strips_step(w->strips, ot, 0x19);
    return ret != 0 ? 3 : 0;
}
