/*
 * One frame of the 32-orb double ring of the z064 family (fx_orbs64_update at other offsets): remembers the source
 * and target points, builds the scratch of both rings and of the trail (the origin in the scratch is the target
 * point), draws everything (the sprites with the two draws and the trail), then advances the progress of every orb:
 * an orb that reaches 0x4000 starts again at the current origin while the effect runs, else it stays at the end.
 */
typedef struct FxOrbs64UpdWork {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec c14;
    /* 0x020 */ Vec c20;
    /* 0x02C */ Vec c2c;
    /* 0x038 */ u8 pad38[0x48 - 0x38];
    /* 0x048 */ s32 frame;
    /* 0x04C */ s32 stage;
    /* 0x050 */ Vec c50;
    /* 0x05C */ u8 pad5C[0x6C - 0x5C];
    /* 0x06C */ Vec org1[32];
    /* 0x1EC */ s32 prog1[32];
    /* 0x26C */ u8 pad26C[0x270 - 0x26C];
    /* 0x270 */ s32 rate1;
    /* 0x274 */ u8 pad274[0x2C4 - 0x274];
    /* 0x2C4 */ Vec org2[32];
    /* 0x444 */ s32 prog2[32];
    /* 0x4C4 */ u8 pad4C4[0x508 - 0x4C4];
    /* 0x508 */ s32 rate2;
} FxOrbs64UpdWork;

typedef struct FxOrbs64UpdScratch {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ Vec org;
    /* 0x010 */ Vec org2;
    /* 0x01C */ u8 pad1c[0x660 - 0x1C];
} FxOrbs64UpdScratch;

static void fx_orbs64_update_p1(FxOrb64Ctl* ctl, s32 cmd, FxOrbs64UpdWork* w)
{
    FxOrbs64UpdScratch scratch;
    FxOrbs64UpdScratch* scratch_p = &scratch;
    GfxOT* ot;
    s32 i;

    ot = gfx_get_ot();
    w->c50 = ctl->src;
    w->c14 = ctl->src;
    w->c2c = ctl->p20;
    if (w->stage < 2) {
        scratch.org = w->c14;
        scratch.org2 = w->c20;
    } else {
        scratch.org = w->c2c;
        scratch.org2 = w->c2c;
    }
    scratch.org = w->c2c;
    gfx_queue_tex_capture(3, ot, -1);
    fx_orbs64_place_a_r1(ctl, (struct FxOrbs64WorkR1*)w, (struct FxOrbs64ScratchR1*)scratch_p);
    fx_orbs64_place_b_r1(ctl, (struct FxOrbs64WorkR2*)w, (struct FxOrbs64ScratchR2*)scratch_p);
    fx_trail_place_p1(ctl, (struct FxTrailPlaceWork*)w, (struct FxTrailPlaceScratch*)scratch_p);
    fx_swarm40_draw_r2((FxWaveHost230*)ctl, (struct FxSwarm40DrawR2Work*)w, (struct FxSwarm40DrawR2Scratch*)scratch_p);
    fx_swarm128f_draw_t1((FxWaveHost230*)ctl, (struct FxSwarm128fDrawT1Work*)w, (struct FxSwarm128fDrawT1Scratch*)scratch_p);
    fx_trail_draw_p1((FxWaveHost230*)ctl, (struct FxTrailDrawWork*)w, (struct FxTrailDrawScratch*)scratch_p);
    gfx_queue_tex_capture(3, ot, 0);
    for (i = 0; i < 32; i++) {
        w->prog1[i] += w->rate1;
        if (w->prog1[i] >= 0x4000) {
            if (w->stage < FX_STAGE_END) {
                w->prog1[i] -= 0x4000;
                w->org1[i] = scratch.org;
            } else {
                w->prog1[i] = 0x4000;
            }
        }
    }
    for (i = 0; i < 32; i++) {
        w->prog2[i] += w->rate2;
        if (w->prog2[i] >= 0x4000) {
            if (w->stage < FX_STAGE_END) {
                w->prog2[i] -= 0x4000;
                w->org2[i] = scratch.org;
            } else {
                w->prog2[i] = 0x4000;
            }
        }
    }
    w->frame++;
}
