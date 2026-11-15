/*
 * fx_fnmodel8_mtx of the Ra effects (z164, z182): the shells start at the target (w + 0x2C), the matrices go to
 * +0x288, and the two alphas use the fixed colour flags 0 and 1 (alpha 0 and 0x80; the original tests a variable
 * holding the flag instead of folding it).
 */
static void fx_fnmodel8_mtx_ra(FxWaveCtl* ctl, FxFnModel8Work_ra* w, FxFnModel8Scratch_ra* s)
{
    Mtx srt_mtx;
    Mtx view_mtx;
    Mtx local_mtx;
    Mtx rot_mtx;
    Vec rot;
    s32 progress;
    s32 i;
    s32 rot_x = 0x5863;
    s32 rot_y = 0x2356;
    s32 remaining;
    f32 scale_f;
    s32 on;
    s32 alpha_c;

    for (i = 0; i < 8; i++) {
        progress = w->prog[i];
        if (progress <= 0) {
            progress = 0;
            w->org[i] = w->dst;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        ctl->rx = rot_x;
        ctl->ry = rot_y;
        ctl->rz = 0;
        scale_f = (f32)progress / 16384.0f;
        ctl->pos = w->org[i];
        ctl->scale.x = scale_f;
        ctl->scale.y = scale_f;
        ctl->scale.z = scale_f;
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
        PSMTXCopy(ctl->full, w->mtx[i]);
        remaining = 0x4000 - progress;
        on = 0;
        if (progress < 0x1000) {
            alpha_c = 0;
            if (on != 0) {
                alpha_c = 0x80;
            }
            s->alpha[i][0] = (alpha_c * progress) / 4096;
        } else if (progress < 0x3000) {
            if (on == 0) {
                s->alpha[i][0] = 0;
            } else {
                s->alpha[i][0] = 0x80;
            }
        } else {
            alpha_c = 0;
            if (on != 0) {
                alpha_c = 0x80;
            }
            s->alpha[i][0] = (alpha_c * remaining) / 4096;
        }
        on = 1;
        if (progress < 0x1000) {
            alpha_c = 0;
            if (on != 0) {
                alpha_c = 0x80;
            }
            s->alpha[i][1] = (alpha_c * progress) / 4096;
        } else if (progress < 0x3000) {
            if (on == 0) {
                s->alpha[i][1] = 0;
            } else {
                s->alpha[i][1] = 0x80;
            }
        } else {
            alpha_c = 0;
            if (on != 0) {
                alpha_c = 0x80;
            }
            s->alpha[i][1] = (alpha_c * remaining) / 4096;
        }
        rot_x += 0x2358;
        rot_y += 0x5358;
    }
}
