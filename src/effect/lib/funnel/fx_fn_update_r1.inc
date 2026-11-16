/*
 * One frame of the funnel effect's first part in b002: as fx_fn_update, but the effect follows a path: the
 * source point is a list of points (n at +0x64, the points at +0x68; the work area has 0x2C more bytes there and
 * everything behind sits that much higher), and the whole aim, matrix and draw sequence of the first part runs
 * once per point of the list (the end point is the target). The light and the progress counters advance once.
 */
struct FxFunnelRings2R1Work;
struct FxFunnelLineR1Work;
struct FxFunnelMeshR1Work;
struct FxFunnelLatticeR1Work;
struct FxFnlineDrawN4Work;
struct FxFnbandDrawN3Work;
struct FxFnhelixDrawN3N4N5Work;
struct FxFnhelixDrawN4N5Scratch;
struct FxLattice5DrawR1Work;
struct FxShells2Work;
struct FxShells2Scratch;
struct FxFnRingsDrawWork_r1;
static void fx_shells2_place(void* unused, struct FxShells2Work* w, struct FxShells2Scratch* s);
static void fx_fnfl_rings_draw_r1(void* unused, struct FxFnRingsDrawWork_r1* w, FxFnRingsScratch* s);
static void fx_funnel_rings2_r1(void* unused, struct FxFunnelRings2R1Work* w, FxFnRingsScratch* s);
static void fx_funnel_line_r1(void* unused, struct FxFunnelLineR1Work* w, FxFnLineScratch* s);
static void fx_funnel_mesh_r1(void* unused, struct FxFunnelMeshR1Work* w, FxFnScratch* s);
static void fx_funnel_lattice_r1(void* unused, struct FxFunnelLatticeR1Work* w, FxFnLatticeScratch* s);
static void fx_fnline_draw_n4(FxWaveHost230* host, struct FxFnlineDrawN4Work* w, FxFnLineScratch* s);
static void fx_fnband_draw_n3(void* unused, struct FxFnbandDrawN3Work* w, FxFnScratch* s);
static void fx_fnhelix_draw_n5(FxWaveHost230* host, struct FxFnhelixDrawN3N4N5Work* w, struct FxFnhelixDrawN4N5Scratch* s);
static void fx_lattice5_draw_r1(FxWaveHost230* host, struct FxLattice5DrawR1Work* w, FxFnLatticeScratch* s);
typedef struct FxFnUpdbWork {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Mtx view;
    /* 0x044 */ u8 pad44[0x7C - 0x70];
    /* 0x050 */ s32 frame;
    /* 0x054 */ s32 stage;
    /* 0x058 */ u8 pad58[0x8C - 0x84];
    /* 0x060 */ s32 j;
    /* 0x064 */ s32 n;
    /* 0x068 */ Vec pts[3];
    /* 0x08C */ Vec a;
    /* 0x098 */ Vec b;
    /* 0x0A4 */ f32 outer_scale;
    /* 0x0A8 */ s32 sweep_end;
    /* 0x0AC */ s32 sweep_end_rate;
    /* 0x0B0 */ s32 sweep_start;
    /* 0x0B4 */ s32 sweep_start_rate;
    /* 0x0B8 */ s32 ring_grow0;
    /* 0x0BC */ s32 ring_grow1;
    /* 0x0C0 */ s32 ring_grow_rate;
    /* 0x0C4 */ u8 pad98[0xDC - 0xC4];
    /* 0x0DC */ s32 ring_fade;
    /* 0x0E0 */ s32 ring_fade_rate;
    /* 0x0E4 */ u8 padb8[0x128 - 0xE4];
    /* 0x128 */ s32 helix_grow0;
    /* 0x12C */ s32 helix_grow1;
    /* 0x130 */ s32 helix_grow_rate;
    /* 0x134 */ s32 helix_fade0;
    /* 0x138 */ s32 helix_fade1;
    /* 0x13C */ s32 helix_fade_rate;
    /* 0x140 */ u8 pad114[0x1B4 - 0x140];
    /* 0x1B4 */ s32 lattice_prog0;
    /* 0x1B8 */ u8 pad18c[0x1C8 - 0x1B8];
    /* 0x1C8 */ s32 lattice_rate;
    /* 0x1CC */ s32 light_lv;
    /* 0x1D0 */ s32 light_slot;
    /* 0x1D4 */ s32 light_flags;
    /* 0x1D8 */ u8 light_r;
    /* 0x1D9 */ u8 light_g;
    /* 0x1DA */ u8 light_b;
    /* 0x1DB */ u8 pad1af;
    /* 0x1DC */ Vec light_pos;
} FxFnUpdbWork;

typedef struct FxFnUpdbScratch {
    /* 0x000 */ Vec dir;
    /* 0x00C */ f32 unit;
#ifdef TARGET_PC
    /* 0x010 */ u8 pad10[0x14D4]; /* PC: the callees' views (FxFnLatticeScratch is 0x14C0 bytes) reach that far; the console frame has the room as padding */
#else
    /* 0x010 */ u8 pad10[0x14B4];
#endif
} FxFnUpdbScratch;

static void fx_fn_update_r1(FxWaveCtl* ctl, s32 unused, FxFnUpdbWork* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99000001f, 3.5f, 2 };
    FxFnUpdbScratch sc;
    FxFnUpdbScratch* sp = &sc;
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

    for (w->j = 0; w->j < w->n; w->j++) {
        if (w->stage < FX_STAGE_DONE) {
            w->a = w->pts[w->j];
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
        fx_funnel_rings2_r1(ctl, (struct FxFunnelRings2R1Work*)w, (FxFnRingsScratch*)sp);
        fx_funnel_line_r1(ctl, (struct FxFunnelLineR1Work*)w, (FxFnLineScratch*)sp);
        fx_funnel_mesh_r1(ctl, (struct FxFunnelMeshR1Work*)w, (FxFnScratch*)sp);
        fx_shells2_place(ctl, (struct FxShells2Work*)w, (struct FxShells2Scratch*)sp);
        fx_funnel_lattice_r1(ctl, (struct FxFunnelLatticeR1Work*)w, (FxFnLatticeScratch*)sp);
        fx_fnfl_rings_draw_r1(ctl, (struct FxFnRingsDrawWork_r1*)w, (FxFnRingsScratch*)sp);
        fx_fnline_draw_n4((FxWaveHost230*)ctl, (struct FxFnlineDrawN4Work*)w, (FxFnLineScratch*)sp);
        fx_fnband_draw_n3(ctl, (struct FxFnbandDrawN3Work*)w, (FxFnScratch*)sp);
        fx_fnhelix_draw_n5((FxWaveHost230*)ctl, (struct FxFnhelixDrawN3N4N5Work*)w, (struct FxFnhelixDrawN4N5Scratch*)sp);
        fx_lattice5_draw_r1((FxWaveHost230*)ctl, (struct FxLattice5DrawR1Work*)w, (FxFnLatticeScratch*)sp);
    }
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
