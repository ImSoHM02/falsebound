/*
 * Effect module b177. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxb177.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x232C */
#include "effect/lib/debris/fx_kites_step.inc" /* @text 0x2B58 */
#include "effect/lib/b177/fx_b177_tiles_step.inc" /* @text 0x315C */
#include "effect/lib/b177/fx_b177_zoom_step.inc" /* @text 0x3650 */
/* Uncalled library body (stripped from .text): with it here .rodata is identical (its zero uv templates and the
 * 633, 320, 640, 480, -320, -240 run; fx_b177_squares_step shares the last two). */
#include "effect/lib/prim/fx_screenglow_step.inc"
#include "effect/lib/b177/fx_b177_shells_step.inc" /* @text 0x39D8 */
#include "effect/lib/debris/fx_tumble_step.inc" /* @text 0x4204 */
#include "effect/lib/b177/fx_b177_squares_step.inc" /* @text 0x47BC */
#include "effect/lib/prim/fx_flash_step.inc" /* @text 0x4C6C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3_cam.inc" /* @text 0x4 */
/* @text 0x34 _unresolved (size 0x22F8) */

/*
 * The state of effect b177, in the slot's work area. It is an image of nothing on disc: the module lays it out
 * itself (0x3810 bytes, cleared when the effect starts). The source model's attachment points 0..9 are set to the
 * joints the effect follows (model_set_attach_joint); its bounds centre (model_get_center) is the centre of the discs and shells.
 */
typedef struct B177Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 slot;              /* second target mask (effect_get_arg_b), used as the model slot */
    /* 0x0008 */ GameTexBuf* tex[4];    /* textures 0x2F, 0x26, 0x2D, 0x36 of kind 4 (only tex[0] is used, by the shells) */
    /* 0x0018 */ FxDisc discs[3];
    /* 0x00D8 */ FxKite kites[8];
    /* 0x0258 */ FxB177Tile tiles[30];
    /* 0x0870 */ FxB177Shell shells[36];
    /* 0x1200 */ FxB177Zoom zoom;
    /* 0x1214 */ FxFlash flash;
    /* 0x1224 */ FxTumble tumbles[200];
    /* 0x3164 */ FxB177Square squares[30];
    /* 0x3704 */ Vec center;            /* bounds centre at frame 0x34, at the height of attachment point 0 */
    /* 0x3710 */ u8 noise[256];
} B177Work; /* size 0x3810 */

s32 _unresolved(void* arg, s32 cmd)
{
    static const GXColor c_kite_a = { 0xA0, 0xA0, 0xC0, 0xC0 };
    static const GXColor c_kite_b = { 0x00, 0x00, 0xC0, 0x20 };
    static const GXColor c_disc0_a = { 0x00, 0x00, 0x40, 0x80 };
    static const GXColor c_disc0_b = { 0x80, 0x80, 0x80, 0x50 };
    static const GXColor c_shell_a = { 0x80, 0x80, 0x80, 0x40 };
    static const GXColor c_shell_b = { 0x80, 0x80, 0x80, 0xC0 };
    static const GXColor c_disc1_a = { 0x00, 0x00, 0x40, 0x20 };
    static const GXColor c_disc1_b = { 0x80, 0x80, 0x80, 0x80 };
    static const GXColor c_tile0 = { 0x80, 0x80, 0x80, 0x30 };
    static const GXColor c_zoom0 = { 0x00, 0x00, 0x00, 0x10 };
    static const GXColor c_kite2_a = { 0xC0, 0x20, 0x20, 0x60 };
    static const GXColor c_kite2_b = { 0xC0, 0x00, 0x00, 0x00 };
    static const GXColor c_flash0 = { 0x80, 0x80, 0x80, 0x58 };
    static const GXColor c_square0 = { 0x70, 0x70, 0x70, 0x40 };
    static const GXColor c_square1 = { 0x70, 0x70, 0x70, 0x50 };
    static const GXColor c_square2 = { 0x70, 0x70, 0x70, 0x50 };
    static const GXColor c_tile1 = { 0x80, 0x80, 0x80, 0x40 };
    static const GXColor c_flash1 = { 0x80, 0x80, 0x80, 0x80 };
    static const GXColor c_zoom1 = { 0x80, 0x80, 0x80, 0x0C };
    static const GXColor c_tumble0 = { 0x80, 0x80, 0xFF, 0x80 };
    static const GXColor c_tumble1 = { 0x00, 0x00, 0x20, 0x30 };
    static const GXColor c_tumble2 = { 0x30, 0x30, 0x60, 0x70 };
    static const GXColor c_tumble3 = { 0x30, 0x30, 0x60, 0x70 };
    static const GXColor c_tumble4 = { 0x30, 0x30, 0x60, 0x70 };
    B177Work* w = arg;
    GfxOT* ot;
    Vec pts[4];
    Vec v;
    Vec pos;
    FxKite* k;
    FxB177Tile* t;
    FxB177Shell* sh;
    FxTumble* d;
    FxB177Square* sq;
    f32 lxz;
    s32 n;
    s32 a;
    s32 b;
    u8 life;
    u8 delay;
    u8* np;
#ifdef TARGET_PC
    s32 i = 0; /* frames 0x104..0x149 read it uninitialised on the console (the caller's r28): see the tumble delay below */
#else
    s32 i;
#endif

    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B177Work));
        w->slot = effect_get_arg_b();
        np = w->noise;
        for (i = 0; i < 256; i++) {
            *np = rand() >> 4;
            np++;
        }
        w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2F);
        w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x26);
        w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
        w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x36);
        model_set_attach_joint(w->slot, 0, 0x6A);
        model_set_attach_joint(w->slot, 1, 0x53);
        model_set_attach_joint(w->slot, 2, 0x54);
        model_set_attach_joint(w->slot, 3, 0x27);
        model_set_attach_joint(w->slot, 4, 0x32);
        model_set_attach_joint(w->slot, 5, 0x35);
        model_set_attach_joint(w->slot, 6, 0xC);
        model_set_attach_joint(w->slot, 7, 0xE);
        model_set_attach_joint(w->slot, 8, 0x52);
        model_set_attach_joint(w->slot, 9, 0x55);
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 2:
        model_get_center(w->slot, &pos);
        for (i = 0; i < 8; i++) {
            n = fx_find_free_kite(w->kites, 8);
            if (n >= 0) {
                k = &w->kites[n];
                k->life = k->life_max = 0x12;
                k->delay = 0;
                k->flags = 0x81;
                k->flat = 0xC;
                k->color_a = c_kite_a;
                k->color_b = c_kite_b;
                k->ang = -30.0f + 22.5f * i;
                switch (i) {
                case 0:
                    k->size_a = 240.0f;
                    k->size_b = 50.0f;
                    k->dsize_a = 140.0f;
                    break;
                case 1:
                case 3:
                case 5:
                case 7:
                    k->size_a = 60.0f;
                    k->size_b = 20.0f;
                    k->dsize_a = 30.0f;
                    break;
                case 2:
                case 6:
                    k->size_a = 80.0f;
                    k->size_b = 20.0f;
                    k->dsize_a = 50.0f;
                    break;
                case 4:
                    k->size_a = 120.0f;
                    k->size_b = 40.0f;
                    k->dsize_a = 80.0f;
                    break;
                }
                k->dang = -5.0f;
                k->pos = pos;
            }
        }
        w->discs[0].life = w->discs[0].life_max = 0x12;
        w->discs[0].delay = 0;
        w->discs[0].flags = 0x84;
        w->discs[0].nseg = 9;
        w->discs[0].c1 = c_disc0_a;
        w->discs[0].c2 = c_disc0_b;
        w->discs[0].radius = 1000.0f;
        w->discs[0].width = 0.0f;
        w->discs[0].dradius = 0.0f;
        w->discs[0].pos = pos;
        break;
    case 0xE:
        for (i = 0; i < 36; i++) {
            sh = &w->shells[i];
            sh->life = sh->life_max = 0x2E;
            sh->delay = 0;
            sh->flags = 0xF;
            sh->tex = w->tex[0];
            sh->color_a = c_shell_a;
            sh->color_b = c_shell_b;
            sh->nseg = 9;
            sh->nband = 0xC;
            sh->radius = 300.0f;
            sh->half = 90.0f;
            sh->v = 2.0f + (f32)((rand() >> 4) % 201 - 100) / 100.0f;
            sh->v_span = 2.0f;
            sh->dv = -0.1f;
            sh->spin = 15.0f * i;
            v.z = 0.0f;
            v.x = 0.0f;
            v.y = -1.0f;
            lxz = fx_sqrtf(v.x * v.x + v.z * v.z);
            sh->rot.x = fx_atan2(lxz, v.y);
            sh->rot.y = fx_atan2(v.x, v.z);
            sh->rot.z = 0.0f;
        }
        w->discs[1].life = w->discs[1].life_max = 0x2E;
        w->discs[1].delay = 0;
        w->discs[1].flags = 0x85;
        w->discs[1].nseg = 9;
        w->discs[1].c1 = c_disc1_a;
        w->discs[1].c2 = c_disc1_b;
        w->discs[1].radius = 500.0f;
        w->discs[1].width = 0.0f;
        w->discs[1].dradius = 0.0f;
        break;
    case 0x34:
        model_get_center(w->slot, &w->center);
        model_get_attach_pos(w->slot, 0, &pos);
        w->center.y = pos.y;
        for (i = 0, a = -90; i < 20; i++, a += 9) {
            n = fx_find_free_b177_tile(w->tiles, 30);
            if (n >= 0) {
                life = ((rand() >> 4) & 0xF) + 0x96;
                t = &w->tiles[n];
                t->life = t->life_max = life;
                t->delay = 0;
                t->flags = 0;
                t->move = 0x20;
                t->color = c_tile0;
                t->size = 75.0f;
                t->dsize = 0.6f;
                t->pos = w->center;
                t->ang = 17.0f * i;
                t->dang = 0.0f;
                t->pos.x += 137.5f * (f32)sin(3.1415927f * a / 180.0f);
                t->pos.z += 550.0f + 2.0f * i;
                t->pos.y -= 30.0f;
                t->vel.y = 4.0f + (f32)((rand() >> 4) % 2 * 200 - 200) / 100.0f;
            }
        }
        break;
    case 0x36:
        w->zoom.life = w->zoom.life_max = 0x9E;
        w->zoom.delay = 0;
        w->zoom.flags = 0x83;
        w->zoom.count = 1;
        w->zoom.blend = 0;
        w->zoom.target = w->slot;
        w->zoom.step = 0.0f;
        w->zoom.color = c_zoom0;
        break;
    case 0x68:
        for (i = 0; i < 2; i++) {
            if (i >= 0) {
                k = &w->kites[i];
                k->life = k->life_max = 0xF0;
                k->delay = 0;
                k->flags = 0xC1;
                k->flat = 0xBF;
                k->color_a = c_kite2_a;
                k->color_b = c_kite2_b;
                k->size_a = 2.0f;
                k->size_b = 0.5f;
                k->dsize_a = 0.0f;
                if (i != 0) {
                    k->ang = -29.0f;
                } else {
                    k->ang = 29.0f;
                }
                k->dang = 0.0f;
                model_get_attach_pos(w->slot, i + 1, &k->pos);
            }
        }
        break;
    case 0xD4:
        w->flash.life = w->flash.life_max = 0x96;
        w->flash.delay = 0;
        w->flash.flags = 1;
        w->flash.blend = 0;
        w->flash.grow = 0.0f;
        w->flash.color = c_flash0;
        break;
    case 0xD6:
        for (i = 0, a = 0; i < 6; i++, a += 2) {
            n = fx_find_free_b177_square(w->squares, 30);
            if (n >= 0) {
                sq = &w->squares[n];
                sq->life = sq->life_max = 0x18;
                sq->delay = a;
                sq->color = c_square0;
                sq->flags = 0;
                sq->pos.x = (240.0f - 10.0f * i) + (f32)((rand() >> 4) % 10 * 200 - 1000) / 100.0f;
                sq->pos.y = 240.0f + 30.0f * i;
                sq->ang = (f32)((rand() >> 4) % 180 * 200 - 18000) / 100.0f;
                sq->dang = (f32)((rand() >> 4) % 10 - 5) / 100.0f;
                sq->vel.x = (f32)((rand() >> 4) % 10 - 5) / 100.0f;
                sq->vel.y = 0.5f;
                sq->size = 12.0f;
                switch (i) {
                case 0:
                    sq->dsize = 1.0f;
                    break;
                case 1:
                    sq->dsize = 0.6f;
                    break;
                case 2:
                    sq->dsize = 1.0f;
                    break;
                case 3:
                    sq->dsize = 0.4f;
                    break;
                case 4:
                    sq->dsize = 0.6f;
                    break;
                case 5:
                    sq->dsize = 0.3f;
                    break;
                }
            }
        }
        break;
    case 0xD7:
        for (i = 0, a = 0; i < 6; i++, a += 3) {
            n = fx_find_free_b177_square(w->squares, 30);
            if (n >= 0) {
                sq = &w->squares[n];
                sq->life = sq->life_max = 0x1E;
                sq->delay = a;
                sq->color = c_square1;
                sq->flags = 0;
                sq->pos.x = (520.0f + 4.0f * i) + (f32)((rand() >> 4) % 10 * 200 - 1000) / 100.0f;
                sq->pos.y = 240.0f + 30.0f * i;
                sq->ang = (f32)((rand() >> 4) % 180 * 200 - 18000) / 100.0f;
                sq->dang = (f32)((rand() >> 4) % 10 - 5) / 100.0f;
                sq->vel.x = (f32)((rand() >> 4) % 10 - 5) / 100.0f;
                sq->vel.y = 0.5f;
                sq->size = 25.0f;
                switch (i) {
                case 0:
                    sq->dsize = 1.0f;
                    break;
                case 1:
                    sq->dsize = 0.6f;
                    break;
                case 2:
                    sq->dsize = 1.0f;
                    break;
                case 3:
                    sq->dsize = 0.4f;
                    break;
                case 4:
                    sq->dsize = 0.6f;
                    break;
                case 5:
                    sq->dsize = 0.3f;
                    break;
                }
            }
        }
        break;
    case 0xD8:
        for (i = 0, a = 0; i < 6; i++, a += 3) {
            n = fx_find_free_b177_square(w->squares, 30);
            if (n >= 0) {
                sq = &w->squares[n];
                sq->life = sq->life_max = 0x20;
                sq->delay = a;
                sq->color = c_square2;
                sq->flags = 0;
                sq->pos.x = (120.0f - 4.0f * i) + (f32)((rand() >> 4) % 10 * 200 - 1000) / 100.0f;
                sq->pos.y = 300.0f + 25.0f * i;
                sq->ang = (f32)((rand() >> 4) % 180 * 200 - 18000) / 100.0f;
                sq->dang = (f32)((rand() >> 4) % 10 - 5) / 100.0f;
                sq->vel.x = (f32)((rand() >> 4) % 10 - 5) / 100.0f;
                sq->vel.y = 0.5f;
                sq->size = 20.0f;
                switch (i) {
                case 0:
                    sq->dsize = 1.0f;
                    break;
                case 1:
                    sq->dsize = 0.6f;
                    break;
                case 2:
                    sq->dsize = 1.0f;
                    break;
                case 3:
                    sq->dsize = 0.4f;
                    break;
                case 4:
                    sq->dsize = 0.6f;
                    break;
                case 5:
                    sq->dsize = 0.3f;
                    break;
                }
            }
        }
        break;
    case 0x120:
        for (i = 0, a = -90; i < 9; i++, a += 20) {
            n = fx_find_free_b177_tile(w->tiles, 30);
            if (n >= 0) {
                life = ((rand() >> 4) & 0xF) + 0x96;
                t = &w->tiles[n];
                t->life = t->life_max = life;
                t->delay = 0;
                t->flags = 0;
                t->move = 0x50;
                t->color = c_tile1;
                t->size = 60.0f;
                t->dsize = 0.4f;
                t->pos = w->center;
                t->ang = 12.5f * i;
                t->dang = 0.0f;
                t->pos.x += 66.666664f * (f32)sin(3.1415927f * a / 180.0f);
                t->pos.z += 200.0f;
                t->pos.y -= 20.0f;
                t->vel.x = -1.0f + (f32)((rand() >> 4) % 100 - 50) / 100.0f;
                t->vel.y = 0.0f;
            }
        }
        break;
    case 0x123:
        w->flash.life = w->flash.life_max = 0x11;
        w->flash.delay = 0;
        w->flash.flags = 1;
        w->flash.blend = 0;
        w->flash.grow = 0.0f;
        w->flash.color = c_flash1;
        break;
    case 0x124:
        w->zoom.life = w->zoom.life_max = 0x26;
        w->zoom.delay = 0;
        w->zoom.flags = 5;
        w->zoom.count = 1;
        w->zoom.blend = 1;
        w->zoom.target = w->slot;
        w->zoom.step = 0.01f;
        w->zoom.color = c_zoom1;
        break;
    case 0x14A:
        return 5;
    }
    if (w->frame >= 0x124) {
        w->zoom.count++;
    }
    if (w->frame >= 0xB4 && w->frame < 0xD4) {
        w->zoom.color.r += 7;
        w->zoom.color.g += 7;
        w->zoom.color.b += 7;
        w->zoom.color.a += 1;
    }
    if (w->frame >= 0x64 && w->frame < 0x14A) {
        model_get_attach_pos(w->slot, 1, &w->kites[0].pos);
        model_get_attach_pos(w->slot, 2, &w->kites[1].pos);
    }
    model_get_center(w->slot, &pos);
    for (i = 0; i < 36; i++) {
        w->shells[i].pos = pos;
    }
    w->discs[1].pos = pos;
    if (w->frame >= 0x1E && w->frame < 0x34) {
        for (i = 0; i < 18; i++) {
            n = fx_find_free_tumble(w->tumbles, 200);
            if (n >= 0) {
                life = ((rand() >> 4) & 7) + 8;
                d = &w->tumbles[n];
                d->life = d->life_max = life;
                d->delay = 0;
                d->flags = 0x40;
                d->color = c_tumble0;
                d->size = 12.0f;
                d->dsize = -0.5f;
                d->pos = pos;
                d->pos.x += (f32)((rand() >> 4) % 280 * 200 - 28000) / 100.0f;
                d->pos.y += (f32)((rand() >> 4) % 280 * 200 - 28000) / 100.0f;
                d->pos.z += (f32)((rand() >> 4) % 280 * 200 - 28000) / 100.0f;
                d->vel.y = 15.0f + (f32)((rand() >> 4) % 10 * 200 - 1000) / 100.0f;
            }
        }
    }
    if (w->frame >= 0x36 && w->frame < 0x42) {
        model_get_attach_pos(w->slot, 0, &v);
        for (i = 0; i < 18; i++) {
            n = fx_find_free_tumble(w->tumbles, 200);
            if (n >= 0) {
                delay = (rand() >> 4) & 7;
                life = ((rand() >> 4) & 7) + 0x12;
                d = &w->tumbles[n];
                d->life = d->life_max = life;
                d->delay = delay;
                d->flags = 0x45;
                d->flags |= rand() & 0x30;
                d->color = c_tumble1;
                d->color.g += (rand() >> 4) & 0x1F;
                d->size = 1.5f + (f32)((rand() >> 4) % 100 - 50) / 100.0f;
                d->dsize = -(d->size / (f32)d->life_max);
                d->pos = pos;
                d->pos.x += (f32)((rand() >> 4) % 80 * 200 - 8000) / 100.0f;
                d->pos.y = v.y - 50.0f;
                d->pos.z += 560.0f + (f32)((rand() >> 4) % 30 * 200 - 3000) / 100.0f;
                d->vel.y = 10.0f + (f32)((rand() >> 4) % 2 * 200 - 200) / 100.0f;
                d->vel.x = (f32)((rand() >> 4) % 201 - 100) / 100.0f;
            }
        }
    }
    if (w->frame >= 0xD7 && w->frame < 0xE9) {
        model_get_attach_pos(w->slot, 4, &pts[0]);
        model_get_attach_pos(w->slot, 8, &pts[1]);
        pts[2].x = pts[1].x + 0.5f * (pts[0].x - pts[1].x);
        pts[2].y = pts[1].y + 0.5f * (pts[0].y - pts[1].y);
        pts[2].z = pts[1].z + 0.5f * (pts[0].z - pts[1].z);
        for (i = 0; i < 3; i++) {
            n = fx_find_free_tumble(w->tumbles, 200);
            if (n >= 0) {
                life = ((rand() >> 4) & 7) + 0x12;
                d = &w->tumbles[n];
                d->life = d->life_max = life;
                d->delay = 0;
                d->flags = 0x4D;
                d->flags |= rand() & 0x30;
                d->color = c_tumble2;
                d->color.g += (rand() >> 4) & 0x1F;
                d->size = 2.0f + (f32)((rand() >> 4) % 300 - 150) / 100.0f;
                d->dsize = -(d->size / (f32)d->life_max);
                d->pos = pts[2];
                d->pos.y += (f32)((rand() >> 4) % 1000 - 500) / 100.0f;
                d->vel.x = (f32)((rand() >> 4) % 190 - 95) / 100.0f;
                d->vel.z = 0.0f;
                d->vel.y = 0.0f;
            }
        }
    }
    if (w->frame >= 0xD8 && w->frame < 0xE8) {
        model_get_attach_pos(w->slot, 7, &pts[0]);
        model_get_attach_pos(w->slot, 8, &pts[1]);
        pts[1].y -= 30.0f;
        pts[2].x = pts[1].x + 0.5f * (pts[0].x - pts[1].x);
        pts[2].y = pts[1].y + 0.5f * (pts[0].y - pts[1].y);
        pts[2].z = pts[1].z + 0.5f * (pts[0].z - pts[1].z);
        for (i = 0; i < 3; i++) {
            n = fx_find_free_tumble(w->tumbles, 200);
            if (n >= 0) {
                life = ((rand() >> 4) & 7) + 0x12;
                d = &w->tumbles[n];
                d->life = d->life_max = life;
                d->delay = 0;
                d->flags = 0x4D;
                d->flags |= rand() & 0x30;
                d->color = c_tumble3;
                d->color.g += (rand() >> 4) & 0xF;
                d->size = 2.0f + (f32)((rand() >> 4) % 300 - 150) / 100.0f;
                d->dsize = -(d->size / (f32)d->life_max);
                d->pos = pts[2];
                d->pos.y += (f32)((rand() >> 4) % 1000 - 500) / 100.0f;
                d->vel.x = (f32)((rand() >> 4) % 250 - 125) / 100.0f;
                d->vel.z = 0.0f;
                d->vel.y = 0.0f;
            }
        }
    }
    if (w->frame >= 0x104 && w->frame < 0x14A) {
        b = w->frame & 3;
        switch (b) {
        case 0:
            model_get_attach_pos(w->slot, 3, &pts[b]);
            break;
        case 1:
            model_get_attach_pos(w->slot, 4, &pts[b]);
            break;
        case 2:
            model_get_attach_pos(w->slot, 5, &pts[b]);
            break;
        case 3:
            model_get_attach_pos(w->slot, 7, &pts[b]);
            break;
        }
        n = fx_find_free_tumble(w->tumbles, 200);
        if (n >= 0) {
            d = &w->tumbles[n];
            d->life = d->life_max = 0x50;
            /* `i` is not set on this path (only frame 0x120's loop leaves 9 in it): an original uninitialised read */
            d->delay = i * 2;
            d->flags = 0x45;
            d->flags |= rand() & 0x30;
            d->color = c_tumble4;
            d->color.g += (rand() >> 4) & 0x1F;
            d->size = 2.0f + (f32)((rand() >> 4) % 300 - 150) / 100.0f;
            d->dsize = -(d->size / (f32)d->life_max);
            d->dsize *= 0.5f;
            d->pos = pts[b];
            d->vel.x = (f32)((rand() >> 4) % 160 - 80) / 100.0f;
            d->vel.z = (f32)((rand() >> 4) % 160 - 80) / 100.0f;
            d->vel.y = 0.0f;
        }
    }
    fx_discs_step(w->discs, ot, 3);
    fx_kites_step(w->kites, ot, 8);
    fx_b177_shells_step(w->shells, ot, 36);
    fx_tumble_step(w->tumbles, ot, 200);
    fx_b177_tiles_step(w->tiles, ot, 30);
    fx_b177_squares_step(w->squares, ot, 30);
    fx_b177_zoom_step(&w->zoom, ot, 1);
    fx_flash_step(&w->flash, ot, 1);
    return 0;
}
