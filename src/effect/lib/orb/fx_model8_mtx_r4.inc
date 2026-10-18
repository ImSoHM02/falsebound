/* Retargeted from fx_model8_mtx (same code at other offsets and constants). */
/*
 * Builds the eight model matrices of a model-chain effect (the b032 family): model i is turned by fixed
 * angle steps per model, scaled by its progress / 16384 and placed at its origin (reset to the effect's end
 * point while the progress is 0 or less); the matrix is built as the controller builds its own and copied to
 * the work area. The two alphas of model i ramp up over the first quarter of the progress and down over
 * the last quarter.
 */
typedef struct FxWaveCtl_fxmodel8mtxr4 {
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
} FxWaveCtl_fxmodel8mtxr4;

typedef struct FxModel8Work_fxmodel8mtxr4 {
    /* 0x000 */ u8 pad0[0x2BF4];
    /* 0x2BF4 */ Mtx mtx[8];
    /* 0x2D74 */ Vec org[8];
    /* 0x2DD4 */ u8 pad2DD4[0x4B0];
    /* 0x3284 */ s32 prog[8];
    /* 0x32A4 */ u8 pad32A4[0xA];
    /* 0x32AE */ u8 c2b1e;
    /* 0x32AF */ u8 c2b1f;
} FxModel8Work_fxmodel8mtxr4;

typedef struct FxModel8Scratch_fxmodel8mtxr4 {
    /* 0x000 */ u8 pad0[0x2A74];
    /* 0x2A74 */ u8 alpha[8][2];
} FxModel8Scratch_fxmodel8mtxr4;

static void fx_model8_mtx_r4(FxWaveCtl_fxmodel8mtxr4* ctl, FxModel8Work_fxmodel8mtxr4* w, FxModel8Scratch_fxmodel8mtxr4* s)
{
    Mtx m4;
    Mtx m3;
    Mtx m1;
    Mtx m2;
    Vec rot;
    s32 p;
    s32 i;
    s32 a1 = 0x5863;
    s32 a2 = 0x2356;
    s32 q;
    f32 f;

    for (i = 0; i < 8; i++) {
        p = w->prog[i];
        if (p <= 0) {
            p = 0;
            w->org[i] = ctl->p2;
        } else if (p > 0x4000) {
            p = 0x4000;
        }
        ctl->rx = a1;
        ctl->ry = a2;
        ctl->rz = 0;
        f = (f32)p / 16384.0f;
        ctl->pos = w->org[i];
        ctl->scale.x = f;
        ctl->scale.y = f;
        ctl->scale.z = f;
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
        PSMTXCopy(ctl->full, w->mtx[i]);
        q = 0x4000 - p;
        if (p < 0x1000) {
            s->alpha[i][0] = (w->c2b1e * p) / 4096;
        } else if (p < 0x3000) {
            s->alpha[i][0] = w->c2b1e;
        } else {
            s->alpha[i][0] = (w->c2b1e * q) / 4096;
        }
        if (p < 0x1000) {
            s->alpha[i][1] = (w->c2b1f * p) / 4096;
        } else if (p < 0x3000) {
            s->alpha[i][1] = w->c2b1f;
        } else {
            s->alpha[i][1] = (w->c2b1f * q) / 4096;
        }
        a1 += 0x2358;
        a2 += 0x5358;
    }
}
