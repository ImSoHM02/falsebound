/*
 * One frame of the funnel effect (b000 and six siblings), first part: follows the source point until the effect
 * closes, builds the transform of the effect from the two end points as in the wave effect (and keeps the
 * resulting view matrix in the work area, +0x14), places and draws the five parts (rings, line, mesh, helices,
 * lattice), lights the scene and advances the state: stage 4 and up grows the sweep, 0xFFFF closes the effect
 * (fading the parts out), 0x10000 is done.
 */
typedef struct FxFnUpdWork {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Mtx view;
    /* 0x044 */ u8 pad44[0x50 - 0x44];
    /* 0x050 */ s32 frame;
    /* 0x054 */ s32 stage;
    /* 0x058 */ u8 pad58[0x60 - 0x58];
    /* 0x060 */ Vec a;
    /* 0x06C */ Vec b;
    /* 0x078 */ f32 outer_scale;
    /* 0x07C */ s32 sweep_end;
    /* 0x080 */ s32 sweep_end_rate;
    /* 0x084 */ s32 sweep_start;
    /* 0x088 */ s32 sweep_start_rate;
    /* 0x08C */ s32 ring_grow0;
    /* 0x090 */ s32 ring_grow1;
    /* 0x094 */ s32 ring_grow_rate;
    /* 0x098 */ u8 pad98[0xB0 - 0x98];
    /* 0x0B0 */ s32 ring_fade;
    /* 0x0B4 */ s32 ring_fade_rate;
    /* 0x0B8 */ u8 padb8[0xFC - 0xB8];
    /* 0x0FC */ s32 helix_grow0;
    /* 0x100 */ s32 helix_grow1;
    /* 0x104 */ s32 helix_grow_rate;
    /* 0x108 */ s32 helix_fade0;
    /* 0x10C */ s32 helix_fade1;
    /* 0x110 */ s32 helix_fade_rate;
    /* 0x114 */ u8 pad114[0x188 - 0x114];
    /* 0x188 */ s32 lattice_prog0;
    /* 0x18C */ u8 pad18c[0x19C - 0x18C];
    /* 0x19C */ s32 lattice_rate;
    /* 0x1A0 */ s32 light_lv;
    /* 0x1A4 */ s32 light_slot;
    /* 0x1A8 */ s32 light_flags;
    /* 0x1AC */ u8 light_r;
    /* 0x1AD */ u8 light_g;
    /* 0x1AE */ u8 light_b;
    /* 0x1AF */ u8 pad1af;
    /* 0x1B0 */ Vec light_pos;
} FxFnUpdWork;

typedef struct FxFnUpdScratch {
    /* 0x000 */ Vec dir;
    /* 0x00C */ f32 unit;
#ifdef TARGET_PC
    /* 0x010 */ u8 pad10[0x14D4]; /* PC: the callees' views (FxFnLatticeScratch is 0x14C0 bytes) reach that far; the console frame has the room as padding */
#else
    /* 0x010 */ u8 pad10[0x14B4]; /* the original frame: the scratch at +0x10C of a 0x1600-byte frame, the conversion temps at 0x15D0 */
#endif
} FxFnUpdScratch;

static void fx_fn_update(FxWaveCtl* ctl, s32 unused, FxFnUpdWork* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99000001f, 3.5f, 2 };
    FxFnUpdScratch sc;
    FxFnUpdScratch* sp = &sc;
    HSD_LightPointDesc desc;
    Vec dst_pt;
    Vec src_pt;
    Vec aim;
    Vec rot;
    Mtx srt_mtx;
    Mtx view_mtx;
    Mtx local_mtx;
    Mtx rot_mtx;
    GXColor col;
    f32 len;
    f32 limit;

    if (w->stage < FX_STAGE_END) {
        w->a = ctl->src;
        w->b = ctl->dst;
    }
    PSVECSubtract(&w->b, &w->a, &sp->dir);
    sp->unit = PSVECMag(&sp->dir);
    ctl->pos = w->a;
    src_pt = w->a;
    dst_pt = w->b;
    PSVECSubtract(&dst_pt, &src_pt, &aim);
    len = fx_sqrtf(aim.x * aim.x + aim.z * aim.z);
    ctl->rx = (s32)(32768.0f * fx_atan2(len, aim.y) / 3.1415927f);
    ctl->ry = (s32)(32768.0f * fx_atan2(aim.x, aim.z) / 3.1415927f);
    ctl->rz = 0;
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    if (ctl->flags & 1) {
        PSMTXCopy(ctl->base, local_mtx);
        if (ctl->flags & 2) {
            math_mtx_scale_apply(local_mtx, &ctl->scale);
        }
        math_mtx_translate_apply(local_mtx, &ctl->pos);
        PSMTXConcat(ctl->view, local_mtx, ctl->full);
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
    PSMTXCopy(ctl->full, w->view);
    fx_funnel_rings2(ctl, (FxFnRingsWork*)w, (FxFnRingsScratch*)sp);
    fx_funnel_line(ctl, (FxFnLineWork*)w, (FxFnLineScratch*)sp);
    fx_funnel_mesh(ctl, (FxFnWork*)w, (FxFnScratch*)sp);
    fx_funnel_helix2(ctl, (FxFnHelixWork*)w, (FxFnHelixScratch*)sp);
    fx_funnel_lattice(ctl, (FxFnLatticeWork*)w, (FxFnLatticeScratch*)sp);
    fx_rings2_draw(ctl, (FxRings2DrawWork*)w, (FxFnRingsScratch*)sp);
    fx_fnline_draw((FxWaveHost230*)ctl, (FxFnLineDrawWork*)w, (FxFnLineScratch*)sp);
    fx_fnband_draw(ctl, (FxFnBandDrawWork*)w, (FxFnScratch*)sp);
    fx_fnhelix_draw((FxWaveHost230*)ctl, (FxFnHelixDrawWork*)w, (FxFnHelixScratch*)sp);
    fx_lattice5_draw((FxWaveHost230*)ctl, (FxLat5DrawWork*)w, (FxFnLatticeScratch*)sp);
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
        if (0x4000 <= w->sweep_end) {
            w->sweep_end = 0x4000;
            if (w->stage < 5) {
                w->stage = 5;
            }
        }
    }
    if (FX_STAGE_CLOSE <= w->stage) {
        w->sweep_start += w->sweep_start_rate;
        if (0x4000 <= w->sweep_start) {
            w->sweep_start = 0x4000;
        }
    }
    if (w->stage >= 0) {
        w->ring_grow0 += w->ring_grow_rate;
        if (0x4000 <= w->ring_grow0) {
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
        ctl->running = 1;
    }
    w->frame++;
}
