/* One frame of z267 (after fx_scr9_step, with one spark pass per target). */
#include <effect/lib/fxz267.h>

/*
 * One frame of z267's effect: follows the source until the effect closes, aims the controller's transform along the
 * line to the mean target point, keeps the depth of the nearer end as the ribbon's sort key, places and draws the
 * parts (the two ring groups, the helix, the sparks, the shell, the ribbon and the twelve model shells), draws the
 * spark swarm once at each target point through the controller matrix placed there, lights the scene (the light fades
 * in from stage 2 and out from stage 0xFFFF) and advances the progress of everything. The effect is over when the
 * model shells and the sparks have run out.
 */
struct FxHelix64bDrawWork_fxhelix64bdrawn1;
struct FxHelix64bScratch_fxhelix64bdrawn1;
struct FxBand2DrawWork_fxband2drawr2;
struct FxBand2Scratch_fxband2drawr2;
struct FxMbWork_r1_fxmbplacer2;
struct FxScr9Work_fxscr9placer2;
struct FxScr9Scratch_fxscr9placer2;
struct FxWaveCtl_fxmodel8mtxr8_fxmodel8mtxr9;
struct FxModel8Work_fxmodel8mtxr8_fxmodel8mtxr9;
struct FxModel8Scratch_fxmodel8mtxr8_fxmodel8mtxr9;
static void fx_rings2x2_place_z267(void* unused, FxZ267Work* w, FxZ267Scratch* s);
static void fx_helix32_place_z267(void* unused, FxZ267Work* w, FxZ267Scratch* s);
static void fx_motes64_place_z267(void* unused, FxZ267Work* w, FxZ267Scratch* s);
static void fx_mb_place_r2(void* unused, struct FxMbWork_r1_fxmbplacer2* w, void* s);
static void fx_scr9_place_r2(void* unused, struct FxScr9Work_fxscr9placer2* w, struct FxScr9Scratch_fxscr9placer2* s);
static void fx_model8_mtx_r9(struct FxWaveCtl_fxmodel8mtxr8_fxmodel8mtxr9* ctl, struct FxModel8Work_fxmodel8mtxr8_fxmodel8mtxr9* w, struct FxModel8Scratch_fxmodel8mtxr8_fxmodel8mtxr9* s);
static void fx_band2_draw_r2(FxWaveHost230* host, struct FxBand2DrawWork_fxband2drawr2* w, struct FxBand2Scratch_fxband2drawr2* s);
static void fx_helix64b_draw_n1(FxWaveHost230* host, struct FxHelix64bDrawWork_fxhelix64bdrawn1* w, struct FxHelix64bScratch_fxhelix64bdrawn1* s);
static void fx_sparks64_draw_z267(void* unused, FxZ267Work* w, FxZ267Scratch* s);
static void fx_mb_draw_z267(FxWaveCtl* ctl, FxZ267Work* w, void* unused);
static void fx_scr9_draw_z267(void* unused, FxZ267Work* w, FxZ267Scratch* s);
static void fx_model12_draw_z267(void* unused, FxZ267Work* w, FxZ267Scratch* s);

static void fx_z267_step(FxZ267Ctl* ctl, s32 unused, FxZ267Work* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99000001f, 3.5f, 2 };
    FxZ267Scratch sc;
    FxPrim1 dead; /* the projected ends go into its vertex */
    Mtx m4;
    Mtx m3;
    Mtx m1;
    Mtx m2;
    Mtx m4b;
    Mtx m3b;
    Mtx m1b;
    Mtx m2b;
    HSD_LightPointDesc desc;
    Vec pb;
    Vec pa;
    Vec d;
    Vec rot;
    Vec rot2;
    f32 z[2]; /* depths of the two ends */
    GXColor col;
    f32 len;
    GfxOT* ot;
    s32 cnt;
    s32 i;
    s32 done;
    s32 fin;

    ot = gfx_get_ot();
    done = 0;
    w->src = ctl->src;
    w->b = ctl->p20;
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
            math_mtx_scale_apply(m1, &ctl->scale);
        }
        math_mtx_translate_apply(m1, &ctl->pos);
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
        math_build_srt(m4, &ctl->scale, &rot, &ctl->pos);
        PSMTXConcat(m3, m4, ctl->full);
    }
    ctl->flags = 0;
    dead.hdr.flags = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    math_world_to_view(&w->a, ctl->view, &dead.pos, &z[0]);
    math_world_to_view(&w->b, ctl->view, &dead.pos, &z[1]);
    if (z[0] < z[1]) {
        w->ribbon_k = z[0];
    } else {
        w->ribbon_k = 0.0f;
    }
    gfx_queue_tex_capture(3, ot, -1);
    fx_rings2x2_place_z267(ctl, w, &sc);
    fx_helix32_place_z267(ctl, w, &sc);
    fx_motes64_place_z267(ctl, w, &sc);
    fx_mb_place_r2(ctl, (struct FxMbWork_r1_fxmbplacer2*)w, &sc);
    fx_scr9_place_r2(ctl, (struct FxScr9Work_fxscr9placer2*)w, (struct FxScr9Scratch_fxscr9placer2*)&sc);
    fx_model8_mtx_r9((struct FxWaveCtl_fxmodel8mtxr8_fxmodel8mtxr9*)ctl, (struct FxModel8Work_fxmodel8mtxr8_fxmodel8mtxr9*)w,
                     (struct FxModel8Scratch_fxmodel8mtxr8_fxmodel8mtxr9*)&sc);
    fx_band2_draw_r2((FxWaveHost230*)ctl, (struct FxBand2DrawWork_fxband2drawr2*)w, (struct FxBand2Scratch_fxband2drawr2*)&sc);
    fx_helix64b_draw_n1((FxWaveHost230*)ctl, (struct FxHelix64bDrawWork_fxhelix64bdrawn1*)w, (struct FxHelix64bScratch_fxhelix64bdrawn1*)&sc);
    for (i = 0; i < ctl->nb; i++) {
        w->cur = i;
        ctl->pos = w->bpos[i];
        ctl->rx = 0;
        ctl->ry = 0;
        ctl->rz = 0;
        ctl->scale.x = 1.0f;
        ctl->scale.y = 1.0f;
        ctl->scale.z = 1.0f;
        if (ctl->flags & 1) {
            PSMTXCopy(ctl->base, m1b);
            if (ctl->flags & 2) {
                math_mtx_scale_apply(m1b, &ctl->scale);
            }
            math_mtx_translate_apply(m1b, &ctl->pos);
            PSMTXConcat(ctl->view, m1b, ctl->full);
            if (ctl->flags & 4) {
                MTXRotRad(m2b, 'z', 3.1415927f * (f32)ctl->rz / 32768.0f);
                PSMTXConcat(ctl->full, m2b, ctl->full);
            }
        } else {
            PSMTXCopy(ctl->view, m3b);
            rot2.x = 3.1415927f * (f32)ctl->rx / 32768.0f;
            rot2.y = 3.1415927f * (f32)ctl->ry / 32768.0f;
            rot2.z = 3.1415927f * (f32)ctl->rz / 32768.0f;
            math_build_srt(m4b, &ctl->scale, &rot2, &ctl->pos);
            PSMTXConcat(m3b, m4b, ctl->full);
        }
        ctl->flags = 0;
        PSMTXCopy(ctl->full, w->tmtx[i]);
        fx_sparks64_draw_z267(ctl, w, &sc);
    }
    fx_mb_draw_z267((FxWaveCtl*)ctl, w, &sc);
    fx_scr9_draw_z267(ctl, w, &sc);
    fx_model12_draw_z267(ctl, w, &sc);
    gfx_queue_tex_capture(3, ot, (u32)(4.0f * w->ribbon_k));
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
        light_set_point(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    if (w->stage >= 2 && w->light_mode == 0) {
        w->light_mode = 1;
    }
    if (0xFFFF <= w->stage && w->light_mode == 1) {
        w->light_mode = 2;
    }
    if (w->stage >= 1) {
        if (w->stage < 0xFFFE) {
            w->kb[0] += w->rate_k;
            if (w->kb[0] >= 0x4000) {
                w->kb[0] = 0x4000;
            }
        } else {
            w->kb[0] -= w->nB4;
            if (w->kb[0] < 0) {
                w->kb[0] = 0;
            }
        }
    }
    if (w->stage >= 2) {
        if (w->stage < 0xFFFE) {
            w->hx_prog += w->hx_rate;
            if (w->hx_prog > 0x4000) {
                w->hx_prog = 0x4000;
                w->hx_full = 1;
            }
        } else {
            w->hx_prog = 0x4000;
            w->hx_fade += w->hx_rate / 4;
            if (w->hx_fade >= 0x4000) {
                w->hx_fade = 0x4000;
            }
        }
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
    if (w->stage >= 2) {
        for (i = 0; i < 12; i++) {
            w->prog12[i] += w->rate12;
            if (w->prog12[i] >= 0x4000) {
                if (w->stage < 0xFFFE) {
                    w->prog12[i] -= 0x4000;
                    w->org12[i] = ctl->src;
                } else {
                    fin++;
                    w->prog12[i] = 0x4000;
                }
            }
        }
        if (fin == 12) {
            done = 1;
        }
    }
    if (w->stage >= 2) {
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
    if (w->stage >= 3) {
        if (done == 0) {
            ctl->running = 1;
        }
        for (i = 0; i < 64; i++) {
            if (0xFFFF <= w->stage && w->prog64[i] < 0) {
                w->prog64[i] = 0x4000;
            } else {
                w->prog64[i] += w->rate_b * w->frame + w->rate_a;
            }
            if (w->prog64[i] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->prog64[i] -= 0x4000;
                    w->pos64[i] = w->b;
                    w->lap64[i] += 1;
                } else {
                    cnt++;
                    w->prog64[i] = 0x4000;
                }
            }
        }
        if (cnt == 64) {
            done++;
        }
    }
    w->frame++;
    if (done == 2) {
        w->stage = 0x10000;
        ctl->running = 0;
    }
}
