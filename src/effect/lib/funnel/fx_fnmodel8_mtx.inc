/*
 * Builds the eight model matrices of a funnel (the funnel twin of fx_model8_mtx): model i is turned by fixed
 * angle steps per model, scaled by its progress / 16384 and placed at its origin (reset to the funnel's source
 * point, w + 0x20, while the progress is 0 or less); the matrix is built as the controller builds its own and
 * copied to the work area (+0x2DC). The two alphas of model i ramp up over the first quarter of the progress and
 * down over the last quarter.
 */
static void fx_fnmodel8_mtx(FxWaveCtl* ctl, FxFnModel8Work* w, FxFnModel8Scratch* s)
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

    for (i = 0; i < 8; i++) {
        progress = w->prog[i];
        if (progress <= 0) {
            progress = 0;
            w->org[i] = w->src;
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
        if (progress < 0x1000) {
            s->alpha[i][0] = (w->amax0 * progress) / 4096;
        } else if (progress < 0x3000) {
            s->alpha[i][0] = w->amax0;
        } else {
            s->alpha[i][0] = (w->amax0 * remaining) / 4096;
        }
        if (progress < 0x1000) {
            s->alpha[i][1] = (w->amax1 * progress) / 4096;
        } else if (progress < 0x3000) {
            s->alpha[i][1] = w->amax1;
        } else {
            s->alpha[i][1] = (w->amax1 * remaining) / 4096;
        }
        rot_x += 0x2358;
        rot_y += 0x5358;
    }
}
