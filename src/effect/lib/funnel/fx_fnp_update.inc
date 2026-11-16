/*
 * One frame of the path funnel effect (z064, z154, z068): the funnel of fx_fn_update whose far end moves along a path
 * of up to six points (`seg` is the leg, `seg_prog` the progress on it, 0x4000 = the next point; `moving` starts the
 * walk). The near end follows the source point until the effect closes (stage 0xFFFF). The transform, the placing and
 * drawing of the parts, the light and the stage machine are those of fx_fn_update at other offsets.
 */
typedef struct FxFnPWork {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec path[6];
    /* 0x05C */ Vec b;
    /* 0x068 */ s32 cnt;
    /* 0x06C */ s32 cnt2;
    /* 0x070 */ s32 t;
    /* 0x074 */ s32 moving;
    /* 0x078 */ s32 seg;
    /* 0x07C */ s32 rate;
    /* 0x080 */ Vec a;
    /* 0x08C */ u8 pad8c[0xA4 - 0x8C];
    /* 0x0A4 */ Mtx view;
    /* 0x0D4 */ s32 frame;
    /* 0x0D8 */ s32 stage;
    /* 0x0DC */ u8 padDC[0xE4 - 0xDC];
    /* 0x0E4 */ f32 outer_scale;
    /* 0x0E8 */ s32 sweep_end;
    /* 0x0EC */ s32 sweep_end_rate;
    /* 0x0F0 */ s32 sweep_start;
    /* 0x0F4 */ s32 sweep_start_rate;
    /* 0x0F8 */ s32 ring_grow0;
    /* 0x0FC */ s32 ring_grow1;
    /* 0x100 */ s32 ring_grow_rate;
    /* 0x104 */ u8 pad104[0x11C - 0x104];
    /* 0x11C */ s32 ring_fade;
    /* 0x120 */ s32 ring_fade_rate;
    /* 0x124 */ u8 pad124[0x168 - 0x124];
    /* 0x168 */ s32 helix_grow0;
    /* 0x16C */ s32 helix_grow1;
    /* 0x170 */ s32 helix_grow_rate;
    /* 0x174 */ s32 helix_fade0;
    /* 0x178 */ s32 helix_fade1;
    /* 0x17C */ s32 helix_fade_rate;
    /* 0x180 */ u8 pad180[0x1F4 - 0x180];
    /* 0x1F4 */ s32 lattice_prog0;
    /* 0x1F8 */ u8 pad1f8[0x208 - 0x1F8];
    /* 0x208 */ s32 lattice_rate;
    /* 0x20C */ s32 light_lv;
    /* 0x210 */ s32 light_slot;
    /* 0x214 */ s32 light_flags;
    /* 0x218 */ u8 light_r;
    /* 0x219 */ u8 light_g;
    /* 0x21A */ u8 light_b;
    /* 0x21B */ u8 pad21b;
    /* 0x21C */ Vec light_pos;
} FxFnPWork;

typedef struct FxFnPScratch {
    /* 0x000 */ Vec dir;
    /* 0x00C */ f32 unit;
    /* 0x010 */ u8 pad10[0x14B0]; /* 0x14C0 in all: the original frame's size, and what the callee views need (FxLattice5Scratch and FxBands5Scratch write up to 0x14BD) */
} FxFnPScratch;

static void fx_fnp_update(FxOrb64Ctl* ctl, s32 unused, FxFnPWork* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99000001f, 3.5f, 2 };
    FxFnPScratch sc;
    Mtx srt_mtx;
    Mtx view_mtx;
    Mtx local_mtx;
    Mtx rot_mtx;
    Vec seg_dir;
    HSD_LightPointDesc desc;
    Vec dst_pt;
    Vec src_pt;
    Vec aim;
    Vec rot;
    GXColor col;
    f32 len;
    f32 limit;
    s32 seg;
    s32 seg_prog;
    FxWaveCtl* wc;
    FxFnPScratch* sp;

    sp = &sc;
    wc = (FxWaveCtl*)ctl;
    seg = w->seg;
    seg_prog = w->t;
    if (w->stage < FX_STAGE_END) {
        w->a = ctl->src;
    }
    if (seg_prog < 0) {
        seg_prog = 0;
    } else if (seg_prog > 0x4000) {
        seg_prog = 0x4000;
    }
    if (ctl->nb <= 1) {
        w->b = w->path[0];
        w->cnt = 1;
    } else {
        PSVECSubtract(&w->path[seg + 1], &w->path[seg], &seg_dir);
        w->b.x = (seg_dir.x * (f32)seg_prog) / 16384.0f;
        w->b.y = (seg_dir.y * (f32)seg_prog) / 16384.0f;
        w->b.z = (seg_dir.z * (f32)seg_prog) / 16384.0f;
        PSVECAdd(&w->path[seg], &w->b, &w->b);
        if (w->moving != 0) {
            w->t += w->rate;
        }
        if (w->t >= 0x4000) {
            if (w->seg < ctl->nb - 2) {
                w->t -= 0x4000;
                w->seg++;
            } else {
                w->t = 0x4000;
            }
        }
        if (w->moving == 0) {
            w->cnt = 1;
        } else {
            w->cnt2 += w->rate;
            if (w->cnt2 >= 0x4000) {
                if (w->cnt < ctl->nb) {
                    w->cnt2 -= 0x4000;
                    w->cnt++;
                } else {
                    w->cnt2 = 0x4000;
                }
            }
        }
    }
    PSVECSubtract(&w->b, &w->a, &sp->dir);
    sp->unit = PSVECMag(&sp->dir);
    wc->pos = w->a;
    src_pt = w->a;
    dst_pt = w->b;
    PSVECSubtract(&dst_pt, &src_pt, &aim);
    len = fx_sqrtf(aim.x * aim.x + aim.z * aim.z);
    wc->rx = (s32)(32768.0f * fx_atan2(len, aim.y) / 3.1415927f);
    wc->ry = (s32)(32768.0f * fx_atan2(aim.x, aim.z) / 3.1415927f);
    wc->rz = 0;
    wc->scale.x = 1.0f;
    wc->scale.y = 1.0f;
    wc->scale.z = 1.0f;
    if (wc->flags & 1) {
        PSMTXCopy(wc->base, local_mtx);
        if (wc->flags & 2) {
            math_mtx_scale_apply(local_mtx, &wc->scale);
        }
        math_mtx_translate_apply(local_mtx, &wc->pos);
        PSMTXConcat(wc->view, local_mtx, wc->full);
        if (wc->flags & 4) {
            MTXRotRad(rot_mtx, 'z', 3.1415927f * (f32)wc->rz / 32768.0f);
            PSMTXConcat(wc->full, rot_mtx, wc->full);
        }
    } else {
        PSMTXCopy(wc->view, view_mtx);
        rot.x = 3.1415927f * (f32)wc->rx / 32768.0f;
        rot.y = 3.1415927f * (f32)wc->ry / 32768.0f;
        rot.z = 3.1415927f * (f32)wc->rz / 32768.0f;
        math_build_srt(srt_mtx, &wc->scale, &rot, &wc->pos);
        PSMTXConcat(view_mtx, srt_mtx, wc->full);
    }
    wc->flags = 0;
    PSMTXCopy(wc->full, w->view);
    fx_rings2_place(ctl, (struct FxRings2Work*)w, (struct FxRings2Scratch*)sp);
    fx_line9_place(ctl, (struct FxLine9Work*)w, (struct FxLine9Scratch*)sp);
    fx_grid9_place(ctl, (struct FxGrid9Work*)w, (struct FxGrid9Scratch*)sp);
    fx_shells2_place_r2(ctl, (struct FxShells2PlaceR2Work*)w, (struct FxShells2PlaceR2Scratch*)sp);
    fx_lattice5_place(ctl, (struct FxLattice5Work*)w, (struct FxLattice5Scratch*)sp);
    fx_rings2_draw_r1(ctl, (struct FxRings2DrawWorkR1*)w, (struct FxRings2ScratchR1*)sp);
    fx_fnline_draw_n2((FxWaveHost230*)ctl, (struct FxFnlineDrawN2Work*)w, (struct FxFnLineScratch*)sp);
    fx_fnband_draw_n2(ctl, (struct FxFnbandDrawN2Work*)w, (struct FxFnScratch*)sp);
    fx_fnhelix_draw_r1((FxWaveHost230*)ctl, (struct FxFnhelixDrawR1Work*)w, (struct FxFnHelixScratch*)sp);
    fx_bands5_draw((FxWaveHost230*)ctl, (struct FxBands5Work*)w, (struct FxBands5Scratch*)sp);
    if (w->stage < FX_STAGE_DONE) {
        desc = desc_tpl;
        w->light_pos = ctl->src;
        if (w->stage < 1) {
            if (w->light_lv < 0x1000) {
                w->light_lv += 0x400;
                if (w->light_lv > 0x1000) {
                    w->light_lv = 0x1000;
                }
            }
        } else if (w->stage < 4) {
            if (w->light_lv < 0x1800) {
                w->light_lv += 0x800;
                if (w->light_lv > 0x1800) {
                    w->light_lv = 0x1800;
                }
            }
        } else if (w->stage < FX_STAGE_END) {
            if (w->stage < 5) {
                w->light_lv = 0x2000;
            } else {
                w->light_lv = 0x4000;
            }
        } else if (w->light_lv > 0) {
            w->light_lv -= 0x200;
            if (w->light_lv < 0) {
                w->light_lv = 0;
            }
        }
        col.r = (w->light_r * w->light_lv) / 16384;
        col.g = (w->light_g * w->light_lv) / 16384;
        col.b = (w->light_b * w->light_lv) / 16384;
        col.a = 0xFF;
        light_set_point(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    if (w->stage >= 4) {
        w->sweep_end += w->sweep_end_rate;
        if (w->sweep_end >= 0x4000) {
            w->sweep_end = 0x4000;
            if (w->stage < 5) {
                w->stage = 5;
            }
        }
    }
    if (FX_STAGE_CLOSE <= w->stage) {
        w->sweep_start += w->sweep_start_rate;
        if (w->sweep_start >= 0x4000) {
            w->sweep_start = 0x4000;
        }
    }
    if (w->stage >= 0) {
        w->ring_grow0 += w->ring_grow_rate;
        if (w->ring_grow0 >= 0x4000) {
            w->ring_grow0 = 0x4000;
        }
    }
    if (w->stage >= 4) {
        if (w->stage < 5) {
            w->ring_grow1 = 0x4000;
        } else {
            w->ring_grow1 = (s32)(16384.0f * w->outer_scale);
        }
    }
    if (FX_STAGE_END <= w->stage) {
        w->ring_grow0 -= w->ring_grow_rate;
        if (w->ring_grow0 < 0) {
            w->ring_grow0 = 0;
        }
        w->ring_grow1 = (s32)((f32)w->ring_grow1 + (f32)w->ring_grow_rate * w->outer_scale);
        limit = 32768.0f * w->outer_scale;
        if (limit <= (f32)w->ring_grow1) {
            w->ring_grow1 = (s32)limit;
        }
        w->ring_fade -= w->ring_fade_rate;
        if (w->ring_fade < 0) {
            w->ring_fade = 0;
        }
    }
    if (w->stage >= 1) {
        w->helix_grow0 += w->helix_grow_rate;
        if (w->helix_grow0 > 0x4000) {
            w->helix_grow0 = 0x4000;
        }
    }
    if (FX_STAGE_CLOSE_EARLY <= w->stage) {
        w->helix_fade0 -= w->helix_fade_rate;
        if (w->helix_fade0 < 0) {
            w->helix_fade0 = 0;
        }
    }
    if (w->stage >= 5) {
        w->helix_grow1 += w->helix_grow_rate;
        if (w->helix_grow1 > 0x4000) {
            w->helix_grow1 = 0x4000;
        }
    }
    if (FX_STAGE_END <= w->stage) {
        w->helix_grow1 += w->helix_fade_rate;
        if (0x8000 <= w->helix_grow1) {
            w->helix_grow1 = 0x8000;
        }
        w->helix_fade1 -= w->helix_fade_rate;
        if (w->helix_fade1 < 0) {
            w->helix_fade1 = 0;
        }
    }
    if (w->stage >= 1) {
        w->lattice_prog0 += w->lattice_rate;
        if (w->lattice_prog0 > 0x4000) {
            w->lattice_prog0 = 0x4000;
        }
    }
    if (w->stage >= 5 && w->stage <= FX_STAGE_END) {
        wc->running = 1;
    }
    w->frame++;
}
