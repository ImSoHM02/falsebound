/* Same code as fx_model8_mtx, with other field offsets and constants. */
/*
 * Builds the eight model matrices of a model-chain effect (the b032 family): model i is turned by fixed
 * angle steps per model, scaled by its progress / 16384 and placed at its origin (reset to the effect's end
 * point while the progress is 0 or less); the matrix is built as the controller builds its own and copied to
 * the work area. The two alphas of model i ramp up over the first quarter of the progress and down over
 * the last quarter.
 */
typedef struct FxModel8MtxR6Work {
    /* 0x000 */ u8 pad0[0x2548];
    /* 0x2548 */ Mtx mtx[8];
    /* 0x26C8 */ Vec org[8];
    /* 0x2728 */ u8 pad2728[0x4B0];
    /* 0x2BD8 */ s32 prog[8];
    /* 0x2BF8 */ u8 pad2BF8[0xA];
    /* 0x2C02 */ u8 amax_a;
    /* 0x2C03 */ u8 amax_b;
} FxModel8MtxR6Work;

typedef struct FxModel8MtxR6Scratch {
    /* 0x000 */ u8 pad0[0x2E04];
    /* 0x2E04 */ u8 alpha[8][2];
} FxModel8MtxR6Scratch;

static void fx_model8_mtx_r6(FxWaveCtl* ctl, FxModel8MtxR6Work* w, FxModel8MtxR6Scratch* s)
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
