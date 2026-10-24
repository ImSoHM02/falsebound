/*
 * The jagged path of a bolt: n points from a to b, the inner ones offset at random by up to amp times the segment
 * length (in hundredths), written to pp. An inline helper on a block passed by pointer in the original: n, amp and
 * pp are read back from the block (the stores through pp may alias it).
 */
typedef struct FxBoltPath {
    s32 n;
    f32 amp;
    Vec a;
    Vec b;
    Vec* pp;
} FxBoltPath;

static inline void fx_bolt_path(FxBoltPath* hx)
{
    Vec step;
    s32 n;
    s32 half;
    Vec* pp;
    s32 k;
    Vec* a;

    step.x = (hx->b.x - hx->a.x) / (f32)(hx->n - 1);
    step.y = (hx->b.y - hx->a.y) / (f32)(hx->n - 1);
    step.z = (hx->b.z - hx->a.z) / (f32)(hx->n - 1);
    n = (s32)(200.0f * (hx->amp * PSVECMag(&step)));
    half = n >> 1;
    a = &hx->a;
    pp = hx->pp;
    *pp = hx->a;
    pp++;
    for (k = 1; k < hx->n - 1; k++) {
        pp->x = a->x + step.x * (f32)k + (f32)(FX_MOD((rand() >> 4), n) - half) / 100.0f;
        pp->y = a->y + step.y * (f32)k + (f32)(FX_MOD((rand() >> 4), n) - half) / 100.0f;
        pp->z = a->z + step.z * (f32)k + (f32)(FX_MOD((rand() >> 4), n) - half) / 100.0f;
        pp++;
    }
    *pp = hx->b;
}

/*
 * Moves and draws a pool of lightning bolts (FxBolt, 0x34 bytes): a jagged line from `start` to a point
 * between `start` and `end` (flag 0x02: by the age, else the fixed fraction `t`), `npts` points with a random
 * offset each (amplitude `amp` times the segment length, 0 = random), optionally smoothed by a spline. It is
 * drawn as a ribbon between the billboard crosses (half width `width`) of consecutive points; flag 0x04
 * fades the two ends. Without flag 0x02 a bolt is drawn only in the frames where a random byte reaches
 * `chance`.
 */
static inline void fx_prim_hdr(GfxPrim* p, u32 flags, u32 tag, u64 prog)
{
    p->flags = flags;
    p->tag = tag;
    p->count_m1 = 3;
    p->tex_layers = 0;
    p->vtx_prog = prog;
    p->next = NULL;
}

static s32 fx_bolts_step(FxBolt* b, GfxOT* ot, s32 count)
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
    f32 t;
    f32 amp;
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
        if (b->flags & 2) {
            t = (f32)(b->life_max - b->life) / (f32)b->life_max;
        } else {
            if ((s32)(u8)((u32)rand() >> 4) < (s32)b->chance) {
                continue;
            }
            t = b->t;
        }
        hx.a = b->start;
        hx.b = b->end;
        hx.n = b->npts;
        d.x = t * (hx.b.x - hx.a.x);
        d.y = t * (hx.b.y - hx.a.y);
        d.z = t * (hx.b.z - hx.a.z);
        hx.b.x = hx.a.x + d.x;
        hx.b.y = hx.a.y + d.y;
        hx.b.z = hx.a.z + d.z;
        amp = b->amp;
        if (amp) {
            hx.amp = amp;
        } else {
            hx.amp = 0.9f + (f32)((((rand() >> 4)) % 100) - 50) / 100.0f;
        }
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
        c[0].x = -b->width;
        c[2].x = b->width;
        c[1].x = c[3].x = 0.0f;
        c[0].y = c[2].y = 0.0f;
        c[1].y = -b->width;
        c[3].y = b->width;
        c[0].z = c[1].z = c[2].z = c[3].z = 0.0f;
        cam_get_billboard_mtx(m);
        math_mtx_translate_apply(m, &sp.out[0]);
        PSMTXConcat(view, m, mm);
        math_prim_to_view(c, mm, &q[1].hdr, depth);
        mid.x = q[1].pos[0].x + 0.5f * (q[1].pos[2].x - q[1].pos[0].x);
        mid.y = q[1].pos[1].y + 0.5f * (q[1].pos[3].y - q[1].pos[1].y);
        mid.z = q[1].pos[0].z;
        for (k = 1; k < nout; k++) {
            q[0] = q[1];
            prev = mid;
            cam_get_billboard_mtx(m);
            math_mtx_translate_apply(m, &sp.out[k]);
            PSMTXConcat(view, m, mm);
            math_prim_to_view(c, mm, &q[1].hdr, depth);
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
