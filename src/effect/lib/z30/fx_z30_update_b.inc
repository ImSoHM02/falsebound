/*
 * One frame of the second effect of the z030 family (the 48-orb swarm and the two 64-orb rings, drawn once for each of
 * two sections): remembers the controller's target point, picks the section's start point from the controller's
 * phase, builds the scratch and draws everything, lights the scene, then advances the progress of every orb (an orb
 * that passes its end starts again at its birth point while the effect runs, else it stays at the end; the swarm ends
 * the effect when its time is up).
 */
typedef struct FxZ30UpdBScratch {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ Vec org[2];
    /* 0x01C */ u8 pad1C[0x28 - 0x1C];
    /* 0x028 */ Vec pos0;
#ifdef TARGET_PC
    /* 0x034 */ u8 pad34[0x1138 - 0x34]; /* PC: the callees' views reach 0x1118; the console frame has that room as padding */
#else
    /* 0x034 */ u8 pad34[0x110C - 0x34];
#endif
} FxZ30UpdBScratch;

static void fx_z30_update_b(FxOrb64Ctl* ctl, s32 cmd, FxZ30UpdBWork* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99000001f, 3.5f, 2 };
    FxZ30UpdBScratch sb;
    FxZ30UpdBScratch* sp = &sb;
    HSD_LightPointDesc desc;
    GXColor col;
    GfxOT* ot;
    f32 zero = 0.0f;
    s32 m;
    s32 i;

    ot = gfx_get_ot();
    w->dst = ctl->p20;
    w->dst.y = zero;
    for (m = 0; m < 2; m++) {
        w->sec = m;
        if (ctl->nb >= 3) {
            if (m == 0) {
                w->cur = w->bpos[1];
            } else {
                w->cur = w->bpos[2];
            }
        } else if (ctl->nb == 2) {
            if (m == 0) {
                w->cur = w->bpos[0];
            } else {
                w->cur = w->bpos[1];
            }
        } else {
            w->cur = w->bpos[0];
            if (m == 0) {
                w->cur.x += 32.0f;
            } else {
                w->cur.x -= 32.0f;
            }
        }
        w->cur.y = zero;
        fx_orbs48_place(ctl, (struct FxOrbs48Work*)w, (struct FxOrbs48Scratch*)sp);
        sp->org[m] = sp->pos0;
        fx_orbs64_place_c(ctl, (struct FxOrbs64WorkC*)w, (struct FxOrbs64ScratchC*)sp);
        fx_orbs64_place_d(ctl, (struct FxOrbs64WorkD*)w, (struct FxOrbs64ScratchD*)sp);
        fx_swarm40_draw_r4((FxWaveHost230*)ctl, (struct FxSwarm40DrawWork_fxswarm40drawr4*)w,
                           (struct FxFn40Scratch_fxswarm40drawr4*)sp);
        fx_swarm40_draw_r3((FxWaveHost230*)ctl, (struct FxSwarm40DrawWork_fxswarm40drawr3*)w,
                           (struct FxFn40Scratch_fxswarm40drawr3*)sp);
        fx_swarm128f_draw_r3((FxWaveHost230*)ctl, (struct FxSwarm128fWork_fxswarm128fdrawr3*)w,
                             (struct FxSwarm128fScratch_fxswarm128fdrawr3*)sp);
    }
    gfx_queue_tex_capture(3, ot, 0);
    if (w->stage < 0x10000) {
        desc = desc_tpl;
        w->light_pos = w->dst;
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
        col.r = (w->light_rgb[0] * w->light_lv) / 16384;
        col.g = (w->light_rgb[1] * w->light_lv) / 16384;
        col.b = (w->light_rgb[2] * w->light_lv) / 16384;
        col.a = 0xFF;
        light_set_point(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    ctl->running = 1;
    if (w->stage < 0xFFFF && w->light_mode == 0) {
        w->light_mode = 1;
    }
    if (0xFFFF <= w->stage && w->light_mode == 1) {
        w->light_mode = 2;
    }
    for (i = 0; i < 48; i++) {
        w->prog1[i] = w->prog1[i] + w->rate1;
        if (w->prog1[i] >= 0x4000) {
            if (w->stage < 0xFFFE) {
                w->prog1[i] = w->prog1[i] - 0x4000;
                w->org1[i] = w->dst;
            } else {
                w->stage = 0xFFFF;
                ctl->running = 0;
                w->prog1[i] = 0x4000;
            }
        }
    }
    for (i = 0; i < 64; i++) {
        w->prog2[i] = w->prog2[i] + w->rate2;
        if (w->prog2[i] >= 0x4000) {
            if (w->stage < 0xFFFF) {
                w->prog2[i] = w->prog2[i] - 0x4000;
                w->org2[0][i] = sp->org[0];
                w->org2[1][i] = sp->org[1];
            } else {
                w->prog2[i] = 0x4000;
            }
        }
    }
    for (i = 0; i < 64; i++) {
        w->prog3[i] = w->prog3[i] + w->rate3;
        if (w->prog3[i] >= 0x4000) {
            if (w->stage < 0xFFFF) {
                w->prog3[i] = w->prog3[i] - 0x4000;
                w->org3[0][i] = sp->org[0];
                w->org3[1][i] = sp->org[1];
            } else {
                w->prog3[i] = 0x4000;
            }
        }
    }
    w->frame++;
}
