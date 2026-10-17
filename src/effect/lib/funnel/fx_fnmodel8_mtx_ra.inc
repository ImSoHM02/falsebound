/*
 * fx_fnmodel8_mtx of the Ra effects (z164, z182): the shells start at the target (w + 0x2C), the matrices go to
 * +0x288, and the two alphas use the fixed colour flags 0 and 1 (alpha 0 and 0x80; the original tests a variable
 * holding the flag instead of folding it).
 */
static void fx_fnmodel8_mtx_ra(FxWaveCtl* ctl, FxFnModel8Work_ra* w, FxFnModel8Scratch_ra* s)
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
    s32 on;
    s32 c;

    for (i = 0; i < 8; i++) {
        p = w->prog[i];
        if (p <= 0) {
            p = 0;
            w->org[i] = w->dst;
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
        on = 0;
        if (p < 0x1000) {
            c = 0;
            if (on != 0) {
                c = 0x80;
            }
            s->alpha[i][0] = (c * p) / 4096;
        } else if (p < 0x3000) {
            if (on == 0) {
                s->alpha[i][0] = 0;
            } else {
                s->alpha[i][0] = 0x80;
            }
        } else {
            c = 0;
            if (on != 0) {
                c = 0x80;
            }
            s->alpha[i][0] = (c * q) / 4096;
        }
        on = 1;
        if (p < 0x1000) {
            c = 0;
            if (on != 0) {
                c = 0x80;
            }
            s->alpha[i][1] = (c * p) / 4096;
        } else if (p < 0x3000) {
            if (on == 0) {
                s->alpha[i][1] = 0;
            } else {
                s->alpha[i][1] = 0x80;
            }
        } else {
            c = 0;
            if (on != 0) {
                c = 0x80;
            }
            s->alpha[i][1] = (c * q) / 4096;
        }
        a1 += 0x2358;
        a2 += 0x5358;
    }
}
