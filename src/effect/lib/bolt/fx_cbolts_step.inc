/*
 * Moves and draws a pool of attached lightning bolts (FxCBolt, 0x20 bytes): a jagged line from attachment point
 * `attach_a` to a point `t` of the way to `attach_b` of the battle model `handle`, `npts` points with a random
 * offset each (amplitude 0.4..1.4 times the segment length), optionally smoothed by a spline. It is drawn as a
 * ribbon between the projected square sections (half width `width`) of consecutive points; flag 0x02 fades the
 * two ends. A bolt is drawn only in the frames where a random byte reaches `chance`. Same drawing as
 * fx_bolts_step.
 */
static s32 fx_cbolts_step(FxCBolt* b, GfxOT* ot, s32 count)
{
    FxSpline sp;
    FxQuadPos qc;
    FxQuadPos qb;
    Vec pts[10];
    FxQuadCP qa;
    Mtx mm;
    Mtx view;
    Mtx m;
    Vec c[4];
    Vec* pp;
    Vec p1;
    Vec p0;
    f32 amp;
    s32 npts;
    Vec mid;
    Vec prev;
    Vec dead;
    f32 depth;
    Vec step;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 half;
    s32 nout;
    s32 tick;
    f32 t;

    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            b++;
        }
        if (b->life == 0) {
            tick = 0;
        } else if (b->delay != 0) {
            b->delay--;
            tick = 0;
        } else {
            b->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        if ((s32)(u8)((u32)rand() >> 4) < (s32)b->chance) {
            continue;
        }
        battle_model_attach_pos(b->handle, b->attach_a, &p0);
        battle_model_attach_pos(b->handle, b->attach_b, &p1);
        t = b->t;
        p1.x = p0.x + t * (p1.x - p0.x);
        p1.y = p0.y + t * (p1.y - p0.y);
        p1.z = p0.z + t * (p1.z - p0.z);
        npts = b->npts;
        amp = 0.9f + (f32)((((rand() >> 4)) % 100) - 50) / 100.0f;
        pp = pts;
        step.x = (p1.x - p0.x) / (f32)(npts - 1);
        step.y = (p1.y - p0.y) / (f32)(npts - 1);
        step.z = (p1.z - p0.z) / (f32)(npts - 1);
        n = (s32)(200.0f * (amp * PSVECMag(&step)));
        half = n >> 1;
        pp[0] = p0;
        pp++;
        for (k = 1; k < npts - 1; k++) {
            pp->x = p0.x + step.x * (f32)k + (f32)(FX_MOD((rand() >> 4), n) - half) / 100.0f;
            pp->y = p0.y + step.y * (f32)k + (f32)(FX_MOD((rand() >> 4), n) - half) / 100.0f;
            pp->z = p0.z + step.z * (f32)k + (f32)(FX_MOD((rand() >> 4), n) - half) / 100.0f;
            pp++;
        }
        *pp = p1;
        nout = 0;
        if (b->mode == 0) {
            for (k = 0; k < b->npts; k++) {
                nout++;
                sp.out[k] = pts[k];
            }
        } else {
            sp.m = b->mode;
            sp.n = 0;
            for (k = 0; k < b->npts; k++) {
                sp.x[sp.n] = pts[sp.n].x;
                sp.y[sp.n] = pts[sp.n].y;
                sp.z[sp.n] = pts[sp.n].z;
                sp.n++;
            }
            if (fx_spline3(&sp) != 0) {
                nout = (sp.n - 1) * sp.m;
            }
        }
        if (nout >= 2) {
            qa.hdr.flags = 0x86;
            qa.hdr.tag = 0x58;
            qa.hdr.count_m1 = 3;
            qa.hdr.tex_layers = 0;
            qa.hdr.vtx_prog = 0x9B9B9B9Bull;
            qa.hdr.next = NULL;
            qb.hdr.flags = 6;
            qb.hdr.tag = 0x48;
            qb.hdr.count_m1 = 3;
            qb.hdr.tex_layers = 0;
            qb.hdr.vtx_prog = 0x9999Bull;
            qb.hdr.next = NULL;
            qc.hdr.flags = 6;
            qc.hdr.tag = 0x48;
            qc.hdr.count_m1 = 3;
            qc.hdr.tex_layers = 0;
            qc.hdr.vtx_prog = 0x9999Bull;
            qc.hdr.next = NULL;
            prim_set_mtx(&qa.hdr, 1);
            prim_set_mtx(&qb.hdr, 1);
            prim_set_mtx(&qc.hdr, 1);
            if (b->flags | 1) {
                qa.hdr.flags |= 0x40000;
                qb.hdr.flags |= 0x40000;
                qc.hdr.flags |= 0x40000;
            }
            prim_set_blend_mode(&qa.hdr, 1);
            sp.out[nout - 1].x = sp.x[sp.n - 1];
            sp.out[nout - 1].y = sp.y[sp.n - 1];
            sp.out[nout - 1].z = sp.z[sp.n - 1];
            c[0].x = -b->width;
            c[0].y = -b->width;
            c[0].z = 0.0f;
            c[1].x = b->width;
            c[1].y = -b->width;
            c[1].z = 0.0f;
            c[2].x = b->width;
            c[2].y = b->width;
            c[2].z = 0.0f;
            c[3].x = -b->width;
            c[3].y = b->width;
            c[3].z = 0.0f;
            cam_get_billboard_mtx(m);
            math_mtx_translate_apply(m, &sp.out[0]);
            PSMTXConcat(view, m, mm);
            math_prim_to_view(c, mm, &qc.hdr, &depth);
            mid.x = qc.pos[0].x + 0.5f * (qc.pos[1].x - qc.pos[0].x);
            mid.y = qc.pos[2].y + 0.5f * (qc.pos[1].y - qc.pos[2].y);
            mid.z = qc.pos[0].z;
            for (k = 1; k < nout; k++) {
                qb = qc;
                prev = mid;
                cam_get_billboard_mtx(m);
                math_mtx_translate_apply(m, &sp.out[k]);
                PSMTXConcat(view, m, mm);
                math_prim_to_view(c, mm, &qc.hdr, &depth);
                mid.x = qc.pos[0].x + 0.5f * (qc.pos[1].x - qc.pos[0].x);
                mid.y = qc.pos[2].y + 0.5f * (qc.pos[1].y - qc.pos[2].y);
                mid.z = qc.pos[0].z;
                qa.v[0].pos = prev;
                qa.v[1].pos = mid;
                for (j = 0; j < 4; j++) {
                    switch (j) {
                    case 0:
                        qa.v[2].pos = qc.pos[0];
                        qa.v[3].pos = qb.pos[0];
                        break;
                    case 1:
                        qa.v[2].pos = qc.pos[1];
                        qa.v[3].pos = qb.pos[1];
                        break;
                    case 2:
                        qa.v[2].pos = qc.pos[2];
                        qa.v[3].pos = qb.pos[2];
                        break;
                    case 3:
                        qa.v[2].pos = qc.pos[3];
                        qa.v[3].pos = qb.pos[3];
                        break;
                    }
                    qa.v[0].color = qa.v[1].color = b->color_b;
                    qa.v[2].color = qa.v[3].color = b->color_a;
                    if ((b->flags & 2) && k == nout - 1) {
                        qa.v[1].color.a = 0;
                    }
                    if ((b->flags & 2) && k == 1) {
                        qa.v[0].color.a = 0;
                    }
                    gfx_submit(&qa.hdr, ot, (u32)(4.0f * depth));
                }
            }
        }
    }
    return 1;
}
