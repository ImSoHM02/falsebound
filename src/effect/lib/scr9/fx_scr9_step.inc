#include <effect/lib/fxscr9.h>
#include <effect/lib/fxmb2.h>

/*
 * One frame of b009's screen-ribbon effect (b009, b079): follows the source until the effect closes, aims the
 * controller's transform along the line to the target, places and draws the parts (128 trail motes, the shell, the
 * eight model shells and the ribbon, with the depth slot cleared to -1 and reset to 0 afterwards), lights the scene
 * (the light fades in or out with `light_mode`) and advances the progress of everything: the fades of the shell and
 * the ribbon, the eight shell models and the 128 trail motes (a mote that passes 0x4000 starts over at the target
 * until the effect closes). At stage 0xFFFF the effect closes; it is over when both groups have run out.
 */
struct FxMotes128dWork;
struct FxMotes128dScratch;
struct FxSparks128Work_fxsparks128drawr2;
struct FxSparks128Scratch_fxsparks128drawr2;
static void fx_motes128d_place(void* unused, struct FxMotes128dWork* w, struct FxMotes128dScratch* s);
static void fx_sparks128_draw_r2(FxWaveHost230* host, struct FxSparks128Work_fxsparks128drawr2* w, struct FxSparks128Scratch_fxsparks128drawr2* s);
static void fx_mb_place_r1(void* unused, FxMbWork_r1* w, void* s);
static void fx_mb_draw_r1(FxWaveCtl* ctl, FxMbWork_r1* w, void* unused);
struct FxWaveCtl_fxmodel8mtxr1;
struct FxModel8Work_fxmodel8mtxr1;
struct FxModel8Scratch_fxmodel8mtxr1;
struct FxModel8DrawWork_r1;
static void fx_model8_mtx_r1(struct FxWaveCtl_fxmodel8mtxr1* ctl, struct FxModel8Work_fxmodel8mtxr1* w, struct FxModel8Scratch_fxmodel8mtxr1* s);
static void fx_model8_draw_r1(void* unused, struct FxModel8DrawWork_r1* w, struct FxModel8Scratch_fxmodel8mtxr1* s);
static void fx_scr9_place(void* unused, FxScr9Work* w, FxScr9Scratch* s);
static void fx_scr9_draw(void* unused, FxScr9Work* w, FxScr9Scratch* s);

static void fx_scr9_step(FxWaveCtl* ctl, s32 unused, FxScr9Work* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99000001f, 3.5f, 2 };
    FxScr9Scratch sc;
    HSD_LightPointDesc desc;
    Vec pb;
    Vec pa;
    Vec d;
    Vec rot;
    Mtx m4;
    Mtx m3;
    Mtx m1;
    Mtx m2;
    GXColor col;
    f32 len;
    GfxOT* ot;
    s32 done;
    s32 fin;
    s32 cnt;
    s32 i;

    ot = fn_800A1998();
    done = 0;
    w->src = ctl->src;
    w->b = ctl->dst;
    if (w->stage < 0xFFFF) {
        w->a = ctl->src;
    }
    PSVECSubtract(&w->b, &w->a, &w->dir);
    sc.len = PSVECMag(&w->dir);
    pa = w->a;
    pb = w->b;
    PSVECSubtract(&pb, &pa, &d);
    len = fx_sqrtf(d.x * d.x + d.z * d.z);
    ctl->rx = (s32)(32768.0f * fx_atan2(len, d.y) / 3.1415927f);
    ctl->ry = (s32)(32768.0f * fx_atan2(d.x, d.z) / 3.1415927f);
    ctl->rz = 0;
    ctl->pos = w->a;
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    if (ctl->flags & 1) {
        PSMTXCopy(ctl->base, m1);
        if (ctl->flags & 2) {
            fn_800A2A30(m1, &ctl->scale);
        }
        fn_800A2894(m1, &ctl->pos);
        PSMTXConcat(ctl->view, m1, ctl->full);
        if (ctl->flags & 4) {
            MTXRotRad(m2, 'z', 3.1415927f * (f32)ctl->rz / 32768.0f);
            PSMTXConcat(ctl->full, m2, ctl->full);
        }
    } else {
        PSMTXCopy(ctl->view, m3);
        rot.x = 3.1415927f * (f32)ctl->rx / 32768.0f;
        rot.y = 3.1415927f * (f32)ctl->ry / 32768.0f;
        rot.z = 3.1415927f * (f32)ctl->rz / 32768.0f;
        fn_800A27F8(m4, &ctl->scale, &rot, &ctl->pos);
        PSMTXConcat(m3, m4, ctl->full);
    }
    ctl->flags = 0;
    fn_800A0848(3, ot, -1);
    fx_motes128d_place(ctl, (struct FxMotes128dWork*)w, (struct FxMotes128dScratch*)&sc);
    fx_mb_place_r1(ctl, (FxMbWork_r1*)w, &sc);
    fx_model8_mtx_r1((struct FxWaveCtl_fxmodel8mtxr1*)ctl, (struct FxModel8Work_fxmodel8mtxr1*)w, (struct FxModel8Scratch_fxmodel8mtxr1*)&sc);
    fx_scr9_place(ctl, w, &sc);
    fx_sparks128_draw_r2((FxWaveHost230*)ctl, (struct FxSparks128Work_fxsparks128drawr2*)w, (struct FxSparks128Scratch_fxsparks128drawr2*)&sc);
    fx_mb_draw_r1(ctl, (FxMbWork_r1*)w, &sc);
    fx_model8_draw_r1(ctl, (struct FxModel8DrawWork_r1*)w, (struct FxModel8Scratch_fxmodel8mtxr1*)&sc);
    fx_scr9_draw(ctl, w, &sc);
    fn_800A0848(3, ot, 0);
    if (w->stage < 0x10000) {
        desc = desc_tpl;
        w->light_pos = w->b;
        if (w->light_mode == 1) {
            if (w->light_lv <= 0x4000) {
                w->light_lv += 0x1000;
                if (w->light_lv >= 0x4000) {
                    w->light_lv = 0x4000;
                }
            }
        } else if (w->light_mode == 2) {
            if (w->light_lv >= 0) {
                w->light_lv -= 0x300;
                if (w->light_lv <= 0) {
                    w->light_lv = 0;
                    w->light_mode = 0;
                }
            }
        }
        col.r = (w->lr * w->light_lv) / 16384;
        col.g = (w->lg * w->light_lv) / 16384;
        col.b = (w->lb * w->light_lv) / 16384;
        col.a = 0xFF;
        fn_800A46E4(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        fn_800A3740(w->light_slot);
    }
    if (w->stage == 0) {
        if (w->fade_c < 0x4000) {
            w->fade_c += w->rate_c;
            if (w->fade_c >= 0x4000) {
                w->fade_c = 0x4000;
            }
        }
    } else if (w->stage == 0xFFFF) {
        if (w->fade_c > 0) {
            w->fade_c -= w->rate_c;
            if (w->fade_c <= 0) {
                w->fade_c = 0;
            }
        }
    }
    if (w->stage >= 1) {
        if (w->stage < 0xFFFF) {
            w->grow += w->rate_g;
            if (w->grow >= 0x4000) {
                w->grow = 0x4000;
            }
        } else {
            w->grow -= w->rate_g;
            if (w->grow <= 0) {
                w->grow = 0;
            }
        }
    }
    fin = 0;
    if (w->stage >= 1) {
        for (i = 0; i < 4; i++) {
            w->prog8[i * 2] += w->rate8;
            if (w->prog8[i * 2] >= 0x4000) {
                if (w->stage < 3) {
                    w->prog8[i * 2] -= 0x4000;
                    w->org8[i * 2] = ctl->src;
                } else {
                    fin++;
                    w->prog8[i * 2] = 0x4000;
                }
            }
            w->prog8[i * 2 + 1] += w->rate8;
            if (w->prog8[i * 2 + 1] >= 0x4000) {
                if (w->stage < 3) {
                    w->prog8[i * 2 + 1] -= 0x4000;
                    w->org8[i * 2 + 1] = ctl->src;
                } else {
                    fin++;
                    w->prog8[i * 2 + 1] = 0x4000;
                }
            }
        }
        if (fin == 8) {
            done = 1;
        }
    }
    if (w->stage >= 1) {
        if (w->stage < 0xFFFF) {
            w->fade += w->rate_f;
            if (w->fade >= 0x4000) {
                w->fade = 0x4000;
            }
        } else {
            w->fade -= w->rate_f;
            if (w->fade < 0) {
                w->fade = 0;
            }
        }
    }
    cnt = 0;
    if (w->stage >= 2) {
        if (done == 0) {
            ctl->running = 1;
        }
        for (i = 0; i < 128; i++) {
            if (w->stage >= 0xFFFF && w->prog128[i] < 0) {
                w->prog128[i] = 0x4000;
            } else {
                w->prog128[i] = w->rate_a + (w->rate_b * w->frame + w->prog128[i]);
            }
            if (w->prog128[i] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->prog128[i] -= 0x4000;
                    w->pos128[i] = w->b;
                    w->lap128[i] += 1;
                } else {
                    cnt++;
                    w->prog128[i] = 0x4000;
                }
            }
        }
        if (cnt == 128) {
            done++;
        }
    }
    w->frame++;
    if (done == 2) {
        w->stage = 0x10000;
        ctl->running = 0;
    }
}
