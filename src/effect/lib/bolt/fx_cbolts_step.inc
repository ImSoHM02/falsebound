#include "effect/lib/bolt/fx_bolt_path.inc"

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
    FxQuadPos q[2];
    Vec pts[10];
    FxQuadCP qa;
    Mtx mm;
    Mtx view;
    Mtx m;
    Vec c[4];
    FxBoltPath hx;
    Vec mid;
    Vec prev;
    Vec dead;
    f32 depth[4];
    s32 i;
    s32 j;
    s32 k;
    s32 nout;
    s32 tick;
    Vec d;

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
        battle_model_attach_pos(b->handle, b->attach_a, &hx.a);
        battle_model_attach_pos(b->handle, b->attach_b, &hx.b);
        d.x = b->t * (hx.b.x - hx.a.x);
        d.y = b->t * (hx.b.y - hx.a.y);
        d.z = b->t * (hx.b.z - hx.a.z);
        hx.b.x = hx.a.x + d.x;
        hx.b.y = hx.a.y + d.y;
        hx.b.z = hx.a.z + d.z;
        hx.n = b->npts;
        hx.amp = 0.9f + (f32)((((rand() >> 4)) % 100) - 50) / 100.0f;
        hx.pp = pts;
        fx_bolt_path(&hx);
        nout = 0;
        if (b->mode == 0) {
            for (k = 0; k < b->npts; k++) {
                sp.out[k] = pts[k];
                nout++;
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
        if (nout < 2) {
            continue;
        }
        fx_prim_hdr(&qa.hdr, 0x86, 0x58, 0x9B9B9B9Bull);
        fx_prim_hdr(&q[0].hdr, 6, 0x48, 0x9999Bull);
        fx_prim_hdr(&q[1].hdr, 6, 0x48, 0x9999Bull);
        prim_set_mtx(&qa.hdr, 1);
        prim_set_mtx(&q[0].hdr, 1);
        prim_set_mtx(&q[1].hdr, 1);
        if (b->flags | 1) {
            qa.hdr.flags |= 0x40000;
            q[0].hdr.flags |= 0x40000;
            q[1].hdr.flags |= 0x40000;
        }
        prim_set_blend_mode(&qa.hdr, 1);
        sp.out[nout - 1].x = sp.x[sp.n - 1];
        sp.out[nout - 1].y = sp.y[sp.n - 1];
        sp.out[nout - 1].z = sp.z[sp.n - 1];
        c[0].x = c[3].x = -b->width;
        c[1].x = c[2].x = b->width;
        c[0].y = c[1].y = -b->width;
        c[2].y = c[3].y = b->width;
        c[0].z = c[1].z = c[2].z = c[3].z = 0.0f;
        cam_get_billboard_mtx(m);
        math_mtx_translate_apply(m, &sp.out[0]);
        PSMTXConcat(view, m, mm);
        math_prim_to_view(c, mm, &q[1].hdr, depth);
        mid.x = q[1].pos[0].x + 0.5f * (q[1].pos[1].x - q[1].pos[0].x);
        mid.y = q[1].pos[2].y + 0.5f * (q[1].pos[1].y - q[1].pos[2].y);
        mid.z = q[1].pos[0].z;
        for (k = 1; k < nout; k++) {
            q[0] = q[1];
            prev = mid;
            cam_get_billboard_mtx(m);
            math_mtx_translate_apply(m, &sp.out[k]);
            PSMTXConcat(view, m, mm);
            math_prim_to_view(c, mm, &q[1].hdr, depth);
            mid.x = q[1].pos[0].x + 0.5f * (q[1].pos[1].x - q[1].pos[0].x);
            mid.y = q[1].pos[2].y + 0.5f * (q[1].pos[1].y - q[1].pos[2].y);
            mid.z = q[1].pos[0].z;
            qa.v[0].pos = prev;
            qa.v[1].pos = mid;
            for (j = 0; j < 4; j++) {
                switch (j) {
                case 0:
                    qa.v[2].pos = q[1].pos[0];
                    qa.v[3].pos = q[0].pos[0];
                    break;
                case 1:
                    qa.v[2].pos = q[1].pos[1];
                    qa.v[3].pos = q[0].pos[1];
                    break;
                case 2:
                    qa.v[2].pos = q[1].pos[2];
                    qa.v[3].pos = q[0].pos[2];
                    break;
                case 3:
                    qa.v[2].pos = q[1].pos[3];
                    qa.v[3].pos = q[0].pos[3];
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
                gfx_submit(&qa.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
    }
    return 1;
}
