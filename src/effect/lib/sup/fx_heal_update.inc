/*
 * One frame of the healing aura (z273, fn_46_E90): places the disc, the wall, the sparkles and the streaks once, then
 * for every target of the second mask moves the effect onto that target's point on the ground, scales it by the
 * target's model size (the larger of width and depth, / 20), builds the effect's matrix and draws the four parts. Then
 * the counters: the disc grows in stage 0, the wall rises from stage 1 until 0xFFFF, the sparkles and streaks run from
 * stage 1 (from 0xFFFF they stop at the top), and from stage 0xFFFF the alpha level falls. At 0 the stage becomes
 * 0x10000.
 */
static void fx_heal_update(void* arg, s32 cmd, FxHealWork* w)
{
    FxSupCtl* ctl;
    FxHealScratch sc;
    f32 mon_size[3];
    Vec rot;
    Mtx srt_mtx;
    Mtx view_mtx;
    Mtx local_mtx;
    Mtx rot_mtx;
    s32 i;
    s32 j;

    ctl = arg;
    fx_heal_disc_place(arg, w, &sc);
    fx_heal_wall_place(arg, w, &sc);
    fx_heal_motes_place(arg, w, &sc);
    fx_heal_streaks_place(arg, w, &sc);
    for (i = 0; i < ctl->nb; i++) {
        w->pos = w->bpos[i];
        w->pos.y = 0.0f;
        monster_get_size(model_get_index(ctl->b[i]), mon_size);
        if (mon_size[0] < mon_size[2]) {
            w->size = mon_size[2] / 20.0f;
        } else {
            w->size = mon_size[0] / 20.0f;
        }
        ctl->pos = w->pos;
        ctl->rx = 0;
        ctl->ry = 0;
        ctl->rz = 0;
        ctl->scale.x = w->size;
        ctl->scale.y = w->size;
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
        fx_heal_disc_draw(arg, w, &sc);
        fx_heal_wall_draw(arg, w, &sc);
        fx_heal_motes_draw(arg, w, &sc);
        fx_heal_streaks_draw(arg, w, &sc);
    }
    if (w->stage >= 0 && w->stage < 1) {
        w->grow += w->grow_rate;
        if (w->grow >= 0x4000) {
            w->grow = 0x4000;
        }
    }
    if (w->stage >= 1 && w->stage < FX_STAGE_END) {
        w->wall += w->wall_rate;
        if (w->wall >= 0x4000) {
            w->wall = 0x4000;
        }
    }
    if (w->stage >= 1) {
        for (j = 0; j < 48; j++) {
            w->mprog[j] += w->mrate;
            if (w->mprog[j] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->mprog[j] -= 0x4000;
                } else {
                    w->mprog[j] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 1) {
        for (j = 0; j < 32; j++) {
            w->sprog[j] += w->srate;
            if (w->sprog[j] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->sprog[j] -= 0x4000;
                } else {
                    w->sprog[j] = 0x4000;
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
