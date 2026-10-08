/*
 * One frame of the swirl effect (b037 and five siblings): follows the source point (until the effect closes,
 * then the swirl is pulled to the target), builds the transform of the effect from the two end points as in
 * the wave effect, places and draws the four parts (the rings only while the closing has not finished),
 * lights the scene and advances the state: stage 4 spins the cylinder and ring B, 5 the C rings (counting
 * the finished ones), 0xFFFF closes the effect, 0x10000 is done. With `autop` negative the stage follows the
 * frame counter (stage 4 at frame 0x50, closing at 0xC8).
 */
static void fx_swirl_update(FxWaveCtl* ctl, s32 unused, FxSwirlWork* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99000001f, 3.5f, 2 };
    FxSwirlScratch sc;
    Vec a;
    Vec b;
    Vec d;
    Vec rot;
    Mtx m1;
    Mtx m2;
    Mtx m3;
    Mtx m4;
    HSD_LightPointDesc desc;
    GXColor col;
    GfxOT* ot;
    s32 fin = 0;
    s32 hide = 0;
    s32 i;
    s32 cnt;
    s32 t;
    f32 len;

    ot = fn_800A1998();
    if (w->stage < 0xFFFF) {
        w->center = ctl->src;
    }
    sc.src = w->center;
    sc.dst = ctl->dst;
    PSVECSubtract(&sc.dst, &sc.src, &sc.dir);
    sc.k28 = PSVECMag(&sc.dir);
    a = sc.src;
    b = sc.dst;
    PSVECSubtract(&b, &a, &d);
    len = fx_sqrtf(d.x * d.x + d.z * d.z);
    ctl->rx = (s32)(32768.0f * fx_atan2(len, d.y) / 3.1415927f);
    ctl->ry = (s32)(32768.0f * fx_atan2(d.x, d.z) / 3.1415927f);
    ctl->rz = 0;
    ctl->pos = w->center;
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
    if (w->stage >= 0xFFFF) {
        t = w->fade;
        if (t >= 0x4000) {
            t = 0x4000;
            hide = 1;
        } else if (t < 0) {
            t = 0;
        }
        PSVECSubtract(&sc.dst, &w->center, &d);
        sc.src.x = w->center.x + d.x * (f32)t / 16384.0f;
        sc.src.y = w->center.y + d.y * (f32)t / 16384.0f;
        sc.src.z = w->center.z + (d.z * (f32)t / 16384.0f);
        PSVECSubtract(&sc.src, &w->center, &d);
        sc.k24 = PSVECMag(&d);
        PSVECSubtract(&sc.dst, &sc.src, &d);
        sc.k28 = PSVECMag(&d);
    } else {
        sc.k24 = 0.0f;
    }
    w->zmax = 0.0f;
    fx_swirl_cyl_place(ctl, w, &sc);
    fx_swirl_b_place(ctl, w, &sc);
    fx_swirl_a_place(ctl, w, &sc);
    fx_swirl_c_place(ctl, w, &sc);
    if (hide == 0) {
        fx_swirl_cyl_draw((FxWaveHost*)ctl, w, &sc);
        fx_swirl_b_draw((FxWaveHost*)ctl, w, &sc);
        fx_swirl_a_draw((FxWaveHost*)ctl, w, &sc);
    }
    fx_swirl_c_draw((FxWaveHost*)ctl, w, &sc);
    fn_800A0848(3, ot, (u32)(4.0f * (w->zmax - w->zoff)));
    if (w->stage < 0x10000) {
        desc = desc_tpl;
        w->light_pos = w->center;
        if (w->stage < 1) {
            if (w->light_lv < 0x1000) {
                w->light_lv += 0x400;
                if (w->light_lv > 0x1000) {
                    w->light_lv = 0x1000;
                }
            }
        } else if (w->light_lv > 0) {
            w->light_lv -= 0x200;
            if (w->light_lv < 0) {
                w->light_lv = 0;
            }
        }
        col.r = (w->lr * w->light_lv) / 16384;
        col.g = (w->lg * w->light_lv) / 16384;
        col.a = 0xFF;
        col.b = (w->lb * w->light_lv) / 16384;
        fn_800A46E4(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        fn_800A3740(w->light_slot);
    }
    if (w->stage >= 4) {
        w->phase += w->rate_cyl;
        if (w->phase > 0x4000) {
            w->phase = 0x4000;
            if (w->stage <= 4) {
                w->stage = 5;
            }
        }
        for (i = 0; i < 32; i++) {
            w->progB[i] += w->rate_b;
            if (w->progB[i] > 0x4000) {
                w->progB[i] -= 0x4000;
            }
        }
    }
    if (w->stage >= 5) {
        for (i = 0; i < 16; i++) {
            w->progC[i] += w->rate_c;
            if (w->progC[i] > 0x4000) {
                if (w->fade >= 0x4000) {
                    w->progC[i] = 0x4000;
                    w->doneC[i] = 1;
                } else {
                    w->progC[i] -= 0x4000;
                }
            }
        }
        cnt = 0;
        for (i = 0; i < 16; i++) {
            if (w->doneC[i] == 1) {
                cnt++;
            }
        }
        if (cnt == 16) {
            fin = 1;
        }
    }
    for (i = 0; i < 48; i++) {
        w->progA[i] += w->rate_a;
        if (w->progA[i] > 0x4000) {
            w->progA[i] -= 0x4000;
        }
    }
    if (w->stage >= 0x10000) {
        w->fade += 0x500;
        if (w->fade > 0x4000) {
            w->fade = 0x4000;
        }
    }
    if (w->stage >= 5 && w->stage <= 0xFFFF) {
        ctl->running = 1;
    }
    if (w->autop < 0) {
        if (w->k20 >= 0x50 && w->stage < 4) {
            w->stage = 4;
        }
        if (w->k20 >= 0xC8 && w->stage < 0xFFFF) {
            w->fade += 0x100;
            w->stage = 0xFFFF;
        }
        if (w->stage == 0xFFFF) {
            w->fade += 0x10;
        }
    }
    if (fin != 0) {
        w->fade = 0x4000;
        w->stage = 0x10000;
        ctl->running = 0;
    }
    w->k20++;
}
