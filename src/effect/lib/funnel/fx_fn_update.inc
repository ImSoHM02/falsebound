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
    /* 0x078 */ f32 f78;
    /* 0x07C */ s32 t7c;
    /* 0x080 */ s32 r80;
    /* 0x084 */ s32 t84;
    /* 0x088 */ s32 r88;
    /* 0x08C */ s32 t8c;
    /* 0x090 */ s32 t90;
    /* 0x094 */ s32 r94;
    /* 0x098 */ u8 pad98[0xB0 - 0x98];
    /* 0x0B0 */ s32 tb0;
    /* 0x0B4 */ s32 rb4;
    /* 0x0B8 */ u8 padb8[0xFC - 0xB8];
    /* 0x0FC */ s32 tfc;
    /* 0x100 */ s32 t100;
    /* 0x104 */ s32 r104;
    /* 0x108 */ s32 t108;
    /* 0x10C */ s32 t10c;
    /* 0x110 */ s32 r110;
    /* 0x114 */ u8 pad114[0x188 - 0x114];
    /* 0x188 */ s32 t188;
    /* 0x18C */ u8 pad18c[0x19C - 0x18C];
    /* 0x19C */ s32 r19c;
    /* 0x1A0 */ s32 light_lv;
    /* 0x1A4 */ s32 light_slot;
    /* 0x1A8 */ s32 light_flags;
    /* 0x1AC */ u8 lr;
    /* 0x1AD */ u8 lg;
    /* 0x1AE */ u8 lb;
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

    if (w->stage < 0xFFFF) {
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
    if (w->stage < 0x10000) {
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
        } else if (w->stage < 0xFFFF) {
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
        col.r = (w->lr * w->light_lv) / 16384;
        col.g = (w->lg * w->light_lv) / 16384;
        col.b = (w->lb * w->light_lv) / 16384;
        col.a = 0xFF;
        light_set_point(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    if (w->stage >= 4) {
        w->t7c += w->r80;
        if (0x4000 <= w->t7c) {
            w->t7c = 0x4000;
            if (w->stage < 5) {
                w->stage = 5;
            }
        }
    }
    if (0xFFFE <= w->stage) {
        w->t84 += w->r88;
        if (0x4000 <= w->t84) {
            w->t84 = 0x4000;
        }
    }
    if (w->stage >= 0) {
        w->t8c += w->r94;
        if (0x4000 <= w->t8c) {
            w->t8c = 0x4000;
        }
    }
    if (w->stage >= 4) {
        if (w->stage < 5) {
            w->t90 = 0x4000;
        } else {
            w->t90 = (s32)(16384.0f * w->f78);
        }
    }
    if (0xFFFF <= w->stage) {
        w->t8c -= w->r94;
        if (w->t8c < 0) {
            w->t8c = 0;
        }
        w->t90 = (s32)((f32)w->t90 + (f32)w->r94 * w->f78);
        limit = 32768.0f * w->f78;
        if (limit <= (f32)w->t90) {
            w->t90 = (s32)limit;
        }
        w->tb0 -= w->rb4;
        if (w->tb0 < 0) {
            w->tb0 = 0;
        }
    }
    if (w->stage >= 1) {
        w->tfc += w->r104;
        if (w->tfc > 0x4000) {
            w->tfc = 0x4000;
        }
    }
    if (0xFFFD <= w->stage) {
        w->t108 -= w->r110;
        if (w->t108 < 0) {
            w->t108 = 0;
        }
    }
    if (w->stage >= 5) {
        w->t100 += w->r104;
        if (w->t100 > 0x4000) {
            w->t100 = 0x4000;
        }
    }
    if (0xFFFF <= w->stage) {
        w->t100 += w->r110;
        if (0x8000 <= w->t100) {
            w->t100 = 0x8000;
        }
        w->t10c -= w->r110;
        if (w->t10c < 0) {
            w->t10c = 0;
        }
    }
    if (w->stage >= 1) {
        w->t188 += w->r19c;
        if (w->t188 > 0x4000) {
            w->t188 = 0x4000;
        }
    }
    if (w->stage >= 5 && w->stage <= 0xFFFF) {
        ctl->running = 1;
    }
    w->frame++;
}
