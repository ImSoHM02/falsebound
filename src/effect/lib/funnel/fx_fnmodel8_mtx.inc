/*
 * Builds the eight model matrices of a funnel (the funnel twin of fx_model8_mtx): model i is turned by fixed
 * angle steps per model, scaled by its progress / 16384 and placed at its origin (reset to the funnel's source
 * point, w + 0x20, while the progress is 0 or less); the matrix is built as the controller builds its own and
 * copied to the work area (+0x2DC). The two alphas of model i ramp up over the first quarter of the progress and
 * down over the last quarter.
 */
typedef struct FxFnModel8Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ Vec src;
    /* 0x02C */ u8 pad2c[0x2DC - 0x2C];
    /* 0x2DC */ Mtx mtx[8];
    /* 0x45C */ Vec org[8];
    /* 0x4BC */ u8 pad4bc[0x96C - 0x4BC];
    /* 0x96C */ s32 prog[8];
    /* 0x98C */ u8 pad98c[0x996 - 0x98C];
    /* 0x996 */ u8 c996;
    /* 0x997 */ u8 c997;
} FxFnModel8Work;

typedef struct FxFnModel8Scratch {
    /* 0x0000 */ u8 pad0[0x2CC8];
    /* 0x2CC8 */ u8 alpha[8][2];
} FxFnModel8Scratch;

static void fx_fnmodel8_mtx(FxWaveCtl* ctl, FxFnModel8Work* w, FxFnModel8Scratch* s)
{
    Mtx m1;
    Mtx m2;
    Mtx m3;
    Mtx m4;
    Vec rot;
    s32 i;
    s32 p;
    s32 a1 = 0x5863;
    s32 a2 = 0x2356;
    s32 q;
    f32 f;

    for (i = 0; i < 8; i++) {
        p = w->prog[i];
        if (p <= 0) {
            p = 0;
            w->org[i] = w->src;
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
                fn_800A2A30(m1, &ctl->scale);
            }
            fn_800A2894(m1, &ctl->pos);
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
            fn_800A27F8(m4, &ctl->scale, &rot, &ctl->pos);
            PSMTXConcat(m3, m4, ctl->full);
        }
        ctl->flags = 0;
        PSMTXCopy(ctl->full, w->mtx[i]);
        q = 0x4000 - p;
        if (p < 0x1000) {
            s->alpha[i][0] = (w->c996 * p) / 4096;
        } else if (p < 0x3000) {
            s->alpha[i][0] = w->c996;
        } else {
            s->alpha[i][0] = (w->c996 * q) / 4096;
        }
        if (p < 0x1000) {
            s->alpha[i][1] = (w->c997 * p) / 4096;
        } else if (p < 0x3000) {
            s->alpha[i][1] = w->c997;
        } else {
            s->alpha[i][1] = (w->c997 * q) / 4096;
        }
        a1 += 0x2358;
        a2 += 0x5358;
    }
}
