/*
 * One frame of the support aura (z261, fn_41_FCC): places the disc, the rings and the dome once, then for every target
 * of the second mask moves the effect onto that target's point on the ground, scales it by the target's model size
 * (the larger of width and depth, / 30; three times that upwards), builds the effect's matrix (fx_beam_mtx), places
 * the sparkles and draws the four parts. Then the counters: the disc grows in stage 0 (stage 1 when full), the rings
 * run from stage 1 (the first ring's wrap sets stage 2; from stage 3 they stop at the top), the dome grows from stage 2
 * (stage 3 when full), the sparkles run from stage 1 (from 0xFFFE they stop), two counters that nothing draws run from
 * stage 2, and from stage 0xFFFF the alpha level falls. At 0 the stage becomes 0x10000 (over).
 */
static void fx_sup_update(void* arg, s32 cmd, FxSupWork* w)
{
    FxSupCtl* ctl;
    FxSupScratch sc;
    f32 mon_size[3];
    Vec rot;
    Mtx srt_mtx;
    Mtx view_mtx;
    Mtx local_mtx;
    Mtx rot_mtx;
    s32 i;
    s32 j;

    ctl = arg;
    fx_sup_disc_place(arg, w, &sc);
    fx_sup_rings_place(arg, w, &sc);
    fx_sup_dome_place(arg, w, &sc);
    for (i = 0; i < ctl->nb; i++) {
        w->cur = i;
        w->pos = w->bpos[i];
        w->pos.y = 0.0f;
        monster_get_size(model_get_index(ctl->b[i]), mon_size);
        if (mon_size[0] < mon_size[2]) {
            w->size = mon_size[2] / 30.0f;
        } else {
            w->size = mon_size[0] / 30.0f;
        }
        ctl->pos = w->pos;
        ctl->rx = 0;
        ctl->ry = 0;
        ctl->rz = 0;
        ctl->scale.x = w->size;
        ctl->scale.y = 3.0f * w->size;
        ctl->scale.z = w->size;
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
        fx_sup_motes_place(arg, w, &sc);
        fx_sup_disc_draw(arg, w, &sc);
        fx_sup_rings_draw(arg, w, &sc);
        fx_sup_dome_draw(arg, w, &sc);
        fx_sup_motes_draw(arg, w, &sc);
    }
    if (w->stage >= 0 && w->stage < 1) {
        w->grow += w->grow_rate;
        if (w->grow >= 0x4000) {
            w->grow = 0x4000;
            if (w->stage == 0) {
                w->stage = 1;
            }
        }
    }
    if (w->stage >= 1) {
        for (j = 0; j < 8; j++) {
            w->rprog[j] += w->rrate;
            if (w->rprog[j] >= 0x4000) {
                if (w->stage < 3) {
                    w->rprog[j] -= 0x4000;
                } else {
                    w->rprog[j] = 0x4000;
                }
                if (j == 0 && w->stage == 1) {
                    w->stage = 2;
                }
            }
        }
    }
    if (w->stage >= 2 && w->stage < FX_STAGE_END) {
        w->dome += w->dome_rate;
        if (w->dome >= 0x4000) {
            w->dome = 0x4000;
            if (w->stage < 3) {
                w->stage = 3;
            }
        }
    }
    if (w->stage >= 1) {
        for (j = 0; j < 60; j++) {
            w->mprog[j] += w->mrate;
            if (w->mprog[j] >= 0x4000) {
                if (w->stage < FX_STAGE_CLOSE) {
                    w->mprog[j] -= 0x4000;
                } else {
                    w->mprog[j] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 2) {
        for (j = 0; j < 2; j++) {
            w->kc[j] += w->kc_rate;
            if (w->kc[j] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->kc[j] -= 0x4000;
                } else {
                    w->kc[j] = 0x4000;
                }
            }
        }
    }
    if (FX_STAGE_END <= w->stage) {
        w->level -= w->fade;
        if (w->level < 0) {
            w->level = 0;
            w->stage = FX_STAGE_DONE;
        }
    }
    w->frame++;
}
