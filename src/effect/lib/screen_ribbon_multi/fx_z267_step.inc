/* One frame of z267 (after fx_scr9_step, with one spark pass per target). */
#include <effect/lib/fxscreen_ribbon_multi.h>

/*
 * One frame of z267's effect: follows the source until the effect closes, aims the controller's transform along the
 * line to the mean target point, keeps the depth of the nearer end as the ribbon's sort key, places and draws the
 * parts (the two ring groups, the helix, the sparks, the shell, the ribbon and the twelve model shells), draws the
 * spark swarm once at each target point through the controller matrix placed there, lights the scene (the light fades
 * in from stage 2 and out from stage 0xFFFF) and advances the progress of everything. The effect is over when the
 * model shells and the sparks have run out.
 */
struct FxHelix64bDrawN1Work;
struct FxHelix64bDrawN1Scratch;
struct FxBand2DrawR2Work;
struct FxBand2DrawR2Scratch;
struct FxMbWork_r1_fxmbplacer2;
struct FxScr9PlaceR2Work;
struct FxScr9PlaceR2Scratch;
struct FxModel8MtxR8R9Ctl;
struct FxModel8MtxR8R9Work;
struct FxModel8MtxR8R9Scratch;
static void fx_rings2x2_place_z267(void* unused, FxZ267Work* w, FxZ267Scratch* s);
static void fx_helix32_place_z267(void* unused, FxZ267Work* w, FxZ267Scratch* s);
static void fx_motes64_place_z267(void* unused, FxZ267Work* w, FxZ267Scratch* s);
static void fx_mb_place_r2(void* unused, struct FxMbWork_r1_fxmbplacer2* w, void* s);
static void fx_scr9_place_r2(void* unused, struct FxScr9PlaceR2Work* w, struct FxScr9PlaceR2Scratch* s);
static void fx_model8_mtx_r9(struct FxModel8MtxR8R9Ctl* ctl, struct FxModel8MtxR8R9Work* w, struct FxModel8MtxR8R9Scratch* s);
static void fx_band2_draw_r2(FxWaveHost230* host, struct FxBand2DrawR2Work* w, struct FxBand2DrawR2Scratch* s);
static void fx_helix64b_draw_n1(FxWaveHost230* host, struct FxHelix64bDrawN1Work* w, struct FxHelix64bDrawN1Scratch* s);
static void fx_sparks64_draw_z267(void* unused, FxZ267Work* w, FxZ267Scratch* s);
static void fx_mb_draw_z267(FxWaveCtl* ctl, FxZ267Work* w, void* unused);
static void fx_scr9_draw_z267(void* unused, FxZ267Work* w, FxZ267Scratch* s);
static void fx_model12_draw_z267(void* unused, FxZ267Work* w, FxZ267Scratch* s);

static void fx_z267_step(FxZ267Ctl* ctl, s32 unused, FxZ267Work* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99000001f, 3.5f, 2 };
    FxZ267Scratch sc;
    FxPrim1 dead; /* the projected ends go into its vertex */
    Mtx srt_mtx;
    Mtx view_mtx;
    Mtx base_mtx;
    Mtx rot_mtx;
    Mtx srt_mtx2;
    Mtx view_mtx2;
    Mtx base_mtx2;
    Mtx rot_mtx2;
    HSD_LightPointDesc desc;
    Vec to;
    Vec from;
    Vec path;
    Vec rot;
    Vec rot2;
    f32 z[2]; /* depths of the two ends */
    GXColor col;
    f32 flat_len;
    GfxOT* ot;
    s32 cnt;
    s32 i;
    s32 done;
    s32 finished;

    ot = gfx_get_ot();
    done = 0;
    w->src = ctl->src;
    w->b = ctl->p20;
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
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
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
    fx_scr9_place_r2(ctl, (struct FxScr9PlaceR2Work*)w, (struct FxScr9PlaceR2Scratch*)&sc);
    fx_model8_mtx_r9((struct FxModel8MtxR8R9Ctl*)ctl, (struct FxModel8MtxR8R9Work*)w,
                     (struct FxModel8MtxR8R9Scratch*)&sc);
    fx_band2_draw_r2((FxWaveHost230*)ctl, (struct FxBand2DrawR2Work*)w, (struct FxBand2DrawR2Scratch*)&sc);
    fx_helix64b_draw_n1((FxWaveHost230*)ctl, (struct FxHelix64bDrawN1Work*)w, (struct FxHelix64bDrawN1Scratch*)&sc);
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
            PSMTXCopy(ctl->base, base_mtx2);
            if (ctl->flags & 2) {
                math_mtx_scale_apply(base_mtx2, &ctl->scale);
            }
            math_mtx_translate_apply(base_mtx2, &ctl->pos);
            PSMTXConcat(ctl->view, base_mtx2, ctl->full);
            if (ctl->flags & 4) {
                MTXRotRad(rot_mtx2, 'z', 3.1415927f * (f32)ctl->rz / 32768.0f);
                PSMTXConcat(ctl->full, rot_mtx2, ctl->full);
            }
        } else {
            PSMTXCopy(ctl->view, view_mtx2);
            rot2.x = 3.1415927f * (f32)ctl->rx / 32768.0f;
            rot2.y = 3.1415927f * (f32)ctl->ry / 32768.0f;
            rot2.z = 3.1415927f * (f32)ctl->rz / 32768.0f;
            math_build_srt(srt_mtx2, &ctl->scale, &rot2, &ctl->pos);
            PSMTXConcat(view_mtx2, srt_mtx2, ctl->full);
        }
        ctl->flags = 0;
        PSMTXCopy(ctl->full, w->tmtx[i]);
        fx_sparks64_draw_z267(ctl, w, &sc);
    }
    fx_mb_draw_z267((FxWaveCtl*)ctl, w, &sc);
    fx_scr9_draw_z267(ctl, w, &sc);
    fx_model12_draw_z267(ctl, w, &sc);
    gfx_queue_tex_capture(3, ot, (u32)(4.0f * w->ribbon_k));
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
    if (w->stage >= 2 && w->light_mode == 0) {
        w->light_mode = 1;
    }
    if (FX_STAGE_END <= w->stage && w->light_mode == 1) {
        w->light_mode = 2;
    }
    if (w->stage >= 1) {
        if (w->stage < FX_STAGE_CLOSE) {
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
        if (w->stage < FX_STAGE_CLOSE) {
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
    if (w->stage >= 2) {
        for (i = 0; i < 12; i++) {
            w->prog12[i] += w->rate12;
            if (w->prog12[i] >= 0x4000) {
                if (w->stage < FX_STAGE_CLOSE) {
                    w->prog12[i] -= 0x4000;
                    w->org12[i] = ctl->src;
                } else {
                    finished++;
                    w->prog12[i] = 0x4000;
                }
            }
        }
        if (finished == 12) {
            done = 1;
        }
    }
    if (w->stage >= 2) {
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
    if (w->stage >= 3) {
        if (done == 0) {
            ctl->running = 1;
        }
        for (i = 0; i < 64; i++) {
            if (FX_STAGE_END <= w->stage && w->prog64[i] < 0) {
                w->prog64[i] = 0x4000;
            } else {
                w->prog64[i] += w->rate_b * w->frame + w->rate_a;
            }
            if (w->prog64[i] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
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
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
}
