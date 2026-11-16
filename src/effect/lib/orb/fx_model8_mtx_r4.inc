/* Same code as fx_model8_mtx, with other field offsets and constants. */
/*
 * Builds the eight model matrices of a model-chain effect (the b032 family): model i is turned by fixed
 * angle steps per model, scaled by its progress / 16384 and placed at its origin (reset to the effect's end
 * point while the progress is 0 or less); the matrix is built as the controller builds its own and copied to
 * the work area. The two alphas of model i ramp up over the first quarter of the progress and down over
 * the last quarter.
 */
typedef struct FxModel8MtxR4Ctl {
    /* 0x000 */ u8 pad0[0x74];
    /* 0x074 */ Vec p2;
    /* 0x080 */ u8 pad80[0x18C];
    /* 0x20C */ Vec pos;
    /* 0x218 */ Vec scale;
    /* 0x224 */ s32 rx;
    /* 0x228 */ s32 ry;
    /* 0x22C */ s32 rz;
    /* 0x230 */ Mtx view;
    /* 0x260 */ Mtx base;
    /* 0x290 */ Mtx full;
    /* 0x2C0 */ u8 pad2C0[0x4];
    /* 0x2C4 */ u32 flags;
} FxModel8MtxR4Ctl;

typedef struct FxModel8MtxR4Work {
    /* 0x000 */ u8 pad0[0x2BF4];
    /* 0x2BF4 */ Mtx mtx[8];
    /* 0x2D74 */ Vec org[8];
    /* 0x2DD4 */ u8 pad2DD4[0x4B0];
    /* 0x3284 */ s32 prog[8];
    /* 0x32A4 */ u8 pad32A4[0xA];
    /* 0x32AE */ u8 amax_a;
    /* 0x32AF */ u8 amax_b;
} FxModel8MtxR4Work;

typedef struct FxModel8MtxR4Scratch {
    /* 0x000 */ u8 pad0[0x2A74];
    /* 0x2A74 */ u8 alpha[8][2];
} FxModel8MtxR4Scratch;

static void fx_model8_mtx_r4(FxModel8MtxR4Ctl* ctl, FxModel8MtxR4Work* w, FxModel8MtxR4Scratch* s)
{
    Mtx srt;
    Mtx view_mtx;
    Mtx billboard;
    Mtx roll;
    Vec rot;
    s32 progress;
    s32 i;
    s32 spin_x = 0x5863;
    s32 spin_y = 0x2356;
    s32 remain;
    f32 grow;

    for (i = 0; i < 8; i++) {
        progress = w->prog[i];
        if (progress <= 0) {
            progress = 0;
            w->org[i] = ctl->p2;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        ctl->rx = spin_x;
        ctl->ry = spin_y;
        ctl->rz = 0;
        grow = (f32)progress / 16384.0f;
        ctl->pos = w->org[i];
        ctl->scale.x = grow;
        ctl->scale.y = grow;
        ctl->scale.z = grow;
        if (ctl->flags & 1) {
            PSMTXCopy(ctl->base, billboard);
            if (ctl->flags & 2) {
                math_mtx_scale_apply(billboard, &ctl->scale);
            }
            math_mtx_translate_apply(billboard, &ctl->pos);
            PSMTXConcat(ctl->view, billboard, ctl->full);
            if (ctl->flags & 4) {
                MTXRotRad(roll, 'z', 3.1415927f * (f32)ctl->rz / 32768.0f);
                PSMTXConcat(ctl->full, roll, ctl->full);
            }
        } else {
            PSMTXCopy(ctl->view, view_mtx);
            rot.x = 3.1415927f * (f32)ctl->rx / 32768.0f;
            rot.y = 3.1415927f * (f32)ctl->ry / 32768.0f;
            rot.z = 3.1415927f * (f32)ctl->rz / 32768.0f;
            math_build_srt(srt, &ctl->scale, &rot, &ctl->pos);
            PSMTXConcat(view_mtx, srt, ctl->full);
        }
        ctl->flags = 0;
        PSMTXCopy(ctl->full, w->mtx[i]);
        remain = 0x4000 - progress;
        if (progress < 0x1000) {
            s->alpha[i][0] = (w->amax_a * progress) / 4096;
        } else if (progress < 0x3000) {
            s->alpha[i][0] = w->amax_a;
        } else {
            s->alpha[i][0] = (w->amax_a * remain) / 4096;
        }
        if (progress < 0x1000) {
            s->alpha[i][1] = (w->amax_b * progress) / 4096;
        } else if (progress < 0x3000) {
            s->alpha[i][1] = w->amax_b;
        } else {
            s->alpha[i][1] = (w->amax_b * remain) / 4096;
        }
        spin_x += 0x2358;
        spin_y += 0x5358;
    }
}
