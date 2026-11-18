#include <effect/lib/fxscreen_ribbon.h>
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
struct FxSparks128DrawR2Work;
struct FxSparks128DrawR2Scratch;
static void fx_motes128d_place(void* unused, struct FxMotes128dWork* w, struct FxMotes128dScratch* s);
static void fx_sparks128_draw_r2(FxWaveHost230* host, struct FxSparks128DrawR2Work* w, struct FxSparks128DrawR2Scratch* s);
static void fx_mb_place_r1(void* unused, FxMbR1Work* w, void* s);
static void fx_mb_draw_r1(FxWaveCtl* ctl, FxMbR1Work* w, void* unused);
struct FxModel8MtxR8Ctl;
struct FxModel8MtxR8Work;
struct FxModel8MtxR8Scratch;
struct FxModel8DrawR4Work;
static void fx_model8_mtx_r8(struct FxModel8MtxR8Ctl* ctl, struct FxModel8MtxR8Work* w, struct FxModel8MtxR8Scratch* s);
static void fx_model8_draw_r4(void* unused, struct FxModel8DrawR4Work* w, struct FxModel8MtxR8Scratch* s);
static void fx_scr9_place(void* unused, FxScr9Work* w, FxScr9Scratch* s);
static void fx_scr9_draw(void* unused, FxScr9Work* w, FxScr9Scratch* s);

static void fx_scr9_step(FxWaveCtl* ctl, s32 unused, FxScr9Work* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99000001f, 3.5f, 2 };
    FxScr9Scratch sc;
    HSD_LightPointDesc desc;
    Vec to;
    Vec from;
    Vec path;
    Vec rot;
    Mtx srt_mtx;
    Mtx view_mtx;
    Mtx base_mtx;
    Mtx rot_mtx;
    GXColor col;
    f32 flat_len;
    GfxOT* ot;
    s32 done;
    s32 cnt;
    s32 i;
    s32 finished;

    ot = gfx_get_ot();
    done = 0;
    w->src = ctl->src;
    w->b = ctl->dst;
    if (w->stage < FX_STAGE_END) {
        w->a = ctl->src;
    }
    PSVECSubtract(&w->b, &w->a, &w->dir);
    sc.len = PSVECMag(&w->dir);
    from = w->a;
    to = w->b;
    PSVECSubtract(&to, &from, &path);
    flat_len = fx_sqrtf(path.x * path.x + path.z * path.z);
    ctl->rx = (s32)(32768.0f * fx_atan2(flat_len, path.y) / 3.1415927f);
    ctl->ry = (s32)(32768.0f * fx_atan2(path.x, path.z) / 3.1415927f);
    ctl->rz = 0;
    ctl->pos = w->a;
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    if (ctl->flags & 1) {
        PSMTXCopy(ctl->base, base_mtx);
        if (ctl->flags & 2) {
            math_mtx_scale_apply(base_mtx, &ctl->scale);
        }
        math_mtx_translate_apply(base_mtx, &ctl->pos);
        PSMTXConcat(ctl->view, base_mtx, ctl->full);
        if (ctl->flags & 4) {
            MTXRotRad(rot_mtx, 'z', 3.1415927f * (f32)ctl->rz / 32768.0f);
            PSMTXConcat(ctl->full, rot_mtx, ctl->full);
        }
    } else {
        PSMTXCopy(ctl->view, view_mtx);
        rot.x = 3.1415927f * (f32)ctl->rx / 32768.0f;
        rot.y = 3.1415927f * (f32)ctl->ry / 32768.0f;
        rot.z = 3.1415927f * (f32)ctl->rz / 32768.0f;
        math_build_srt(srt_mtx, &ctl->scale, &rot, &ctl->pos);
        PSMTXConcat(view_mtx, srt_mtx, ctl->full);
    }
    ctl->flags = 0;
    gfx_queue_tex_capture(3, ot, -1);
    fx_motes128d_place(ctl, (struct FxMotes128dWork*)w, (struct FxMotes128dScratch*)&sc);
    fx_mb_place_r1(ctl, (FxMbR1Work*)w, &sc);
    fx_model8_mtx_r8((struct FxModel8MtxR8Ctl*)ctl, (struct FxModel8MtxR8Work*)w, (struct FxModel8MtxR8Scratch*)&sc);
    fx_scr9_place(ctl, w, &sc);
    fx_sparks128_draw_r2((FxWaveHost230*)ctl, (struct FxSparks128DrawR2Work*)w, (struct FxSparks128DrawR2Scratch*)&sc);
    fx_mb_draw_r1(ctl, (FxMbR1Work*)w, &sc);
    fx_model8_draw_r4(ctl, (struct FxModel8DrawR4Work*)w, (struct FxModel8MtxR8Scratch*)&sc);
    fx_scr9_draw(ctl, w, &sc);
    gfx_queue_tex_capture(3, ot, 0);
    if (w->stage < FX_STAGE_DONE) {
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
        light_set_point(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    if (w->stage == 0) {
        if (w->fade_c < 0x4000) {
            w->fade_c += w->rate_c;
            if (w->fade_c >= 0x4000) {
                w->fade_c = 0x4000;
            }
        }
    } else if (w->stage == FX_STAGE_END) {
        if (w->fade_c > 0) {
            w->fade_c -= w->rate_c;
            if (w->fade_c <= 0) {
                w->fade_c = 0;
            }
        }
    }
    if (w->stage >= 1) {
        if (w->stage < FX_STAGE_END) {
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
    finished = 0;
    if (w->stage >= 1) {
        for (i = 0; i < 8; i++) {
            w->prog8[i] += w->rate8;
            if (w->prog8[i] >= 0x4000) {
                if (w->stage < 3) {
                    w->prog8[i] -= 0x4000;
                    w->org8[i] = ctl->src;
                } else {
                    finished++;
                    w->prog8[i] = 0x4000;
                }
            }
        }
        if (finished == 8) {
            done = 1;
        }
    }
    if (w->stage >= 1) {
        if (w->stage < FX_STAGE_END) {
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
            if (FX_STAGE_END <= w->stage && w->prog128[i] < 0) {
                w->prog128[i] = 0x4000;
            } else {
                w->prog128[i] += w->rate_b * w->frame + w->rate_a;
            }
            if (w->prog128[i] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->prog128[i] -= 0x4000;
                    w->start128[i] = w->b;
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
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
}
