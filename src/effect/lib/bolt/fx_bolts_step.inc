#include "effect/lib/bolt/fx_bolt_path.inc"

/*
 * Moves and draws a pool of lightning bolts (FxBolt, 0x34 bytes): a jagged line from `start` to a point
 * between `start` and `end` (flag 0x02: by the age, else the fixed fraction `t`), `npts` points with a random
 * offset each (amplitude `amp` times the segment length, 0 = random), optionally smoothed by a spline. It is
 * drawn as a ribbon between the billboard crosses (half width `width`) of consecutive points; flag 0x04
 * fades the two ends. Without flag 0x02 a bolt is drawn only in the frames where a random byte reaches
 * `chance`.
 */
static s32 fx_bolts_step(FxBolt* b, GfxOT* ot, s32 count)
{
    FxSpline sp;
    FxQuadPos q[2];
    Vec pts[10];
    FxQuadCP qa;
    Mtx model_view;
    Mtx view;
    Mtx m;
    Vec corner[4];
    FxBoltPath path;
    Vec mid;
    Vec prev;
    Vec dead;
    f32 depth[4];
    s32 i;
    s32 j;
    s32 k;
    s32 nout;
    s32 tick;
    f32 reach_t;
    f32 amp;
    Vec span;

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
        if (b->flags & 2) {
            reach_t = (f32)(b->life_max - b->life) / (f32)b->life_max;
        } else {
            if ((s32)(u8)((u32)rand() >> 4) < (s32)b->chance) {
                continue;
            }
            reach_t = b->t;
        }
        path.a = b->start;
        path.b = b->end;
        path.n = b->npts;
        span.x = reach_t * (path.b.x - path.a.x);
        span.y = reach_t * (path.b.y - path.a.y);
        span.z = reach_t * (path.b.z - path.a.z);
        path.b.x = path.a.x + span.x;
        path.b.y = path.a.y + span.y;
        path.b.z = path.a.z + span.z;
        amp = b->amp;
        if (amp) {
            path.amp = amp;
        } else {
            path.amp = 0.9f + (f32)((((rand() >> 4)) % 100) - 50) / 100.0f;
        }
        path.pp = pts;
        fx_bolt_path(&path);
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
        fx_prim_hdr(&qa.hdr, GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS, GFX_PRIM_SIZE_COLOR_POS_X4, GFX_VTX_PROG_COLOR_POS_X4);
        fx_prim_hdr(&q[0].hdr, GFX_PRIM_QUADS, GFX_PRIM_SIZE_ONE_COLOR_POS_X4, GFX_VTX_PROG_ONE_COLOR_POS_X4);
        fx_prim_hdr(&q[1].hdr, GFX_PRIM_QUADS, GFX_PRIM_SIZE_ONE_COLOR_POS_X4, GFX_VTX_PROG_ONE_COLOR_POS_X4);
        prim_set_mtx(&qa.hdr, 1);
        prim_set_mtx(&q[0].hdr, 1);
        prim_set_mtx(&q[1].hdr, 1);
        if (b->flags | 1) {
            qa.hdr.flags |= GFX_PRIM_Z_ALWAYS;
            q[0].hdr.flags |= GFX_PRIM_Z_ALWAYS;
            q[1].hdr.flags |= GFX_PRIM_Z_ALWAYS;
        }
        prim_set_blend_mode(&qa.hdr, 1);
        sp.out[nout - 1].x = sp.x[sp.n - 1];
        sp.out[nout - 1].y = sp.y[sp.n - 1];
        sp.out[nout - 1].z = sp.z[sp.n - 1];
        corner[0].x = -b->width;
        corner[2].x = b->width;
        corner[1].x = corner[3].x = 0.0f;
        corner[0].y = corner[2].y = 0.0f;
        corner[1].y = -b->width;
        corner[3].y = b->width;
        corner[0].z = corner[1].z = corner[2].z = corner[3].z = 0.0f;
        cam_get_billboard_mtx(m);
        math_mtx_translate_apply(m, &sp.out[0]);
        PSMTXConcat(view, m, model_view);
        math_prim_to_view(corner, model_view, &q[1].hdr, depth);
        mid.x = q[1].pos[0].x + 0.5f * (q[1].pos[2].x - q[1].pos[0].x);
        mid.y = q[1].pos[1].y + 0.5f * (q[1].pos[3].y - q[1].pos[1].y);
        mid.z = q[1].pos[0].z;
        for (k = 1; k < nout; k++) {
            q[0] = q[1];
            prev = mid;
            cam_get_billboard_mtx(m);
            math_mtx_translate_apply(m, &sp.out[k]);
            PSMTXConcat(view, m, model_view);
            math_prim_to_view(corner, model_view, &q[1].hdr, depth);
            mid.x = q[1].pos[0].x + 0.5f * (q[1].pos[2].x - q[1].pos[0].x);
            mid.y = q[1].pos[1].y + 0.5f * (q[1].pos[3].y - q[1].pos[1].y);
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
                if ((b->flags & 4) && k == nout - 1) {
                    qa.v[1].color.a = 0;
                }
                if ((b->flags & 4) && k == 1) {
                    qa.v[0].color.a = 0;
                }
                gfx_submit(&qa.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
    }
    return 1;
}
