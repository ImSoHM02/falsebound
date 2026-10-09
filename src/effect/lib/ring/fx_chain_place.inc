/*
 * Places the points of the chain effect: point j of chain i lies on the line from the chain's start point to the
 * end point at the fraction prog / 0x4000 (progress clamped to 0..0x4000). The two ribbon widths of a point are
 * the base width times the point's taper; once the point has reached the end (progress above 0x4000) the width
 * grows by `grow` per 0x4000 of the excess, and on odd frames it is multiplied by 1.1. The colour is the point's
 * table colour, faded to black over the last quarter of the excess (from 0x3000 on).
 */
static void fx_chain_place(void* unused, FxChainWork* w, FxChainScratch* s)
{
    Vec d;
    f32 k;
    s32 n;
    s32 i;
    s32 k2;
    s32 p;
    s32 u;
    s32 j;
    s32 t;
    s32 m;

    n = w->count;
    k = 16384.0f;
    for (i = 0; i < n; i++) {
        PSVECSubtract(&w->to, &w->from[i], &d);
        for (j = 0; j < 16; j++) {
            t = w->prog[i][j];
            p = t;
            u = t - 0x4000;
            if (t > 0x4000) {
                p = 0x4000;
            } else if (t <= 0) {
                p = 0;
            }
            if (u > 0x4000) {
                u = 0x4000;
            } else if (u <= 0) {
                u = 0;
            }
            s->pts[i][j].x = w->from[i].x + (d.x * (f32)p) / k;
            s->pts[i][j].y = w->from[i].y + (d.y * (f32)p) / k;
            s->pts[i][j].z = w->from[i].z + (d.z * (f32)p) / k;
            for (k2 = 0; k2 < 2; k2++) {
                if (p < 0x4000) {
                    s->size[i][j][k2] = w->width[k2] * w->taper[j];
                } else {
                    s->size[i][j][k2] = w->width[k2] * w->taper[j] * (1.0f + (w->grow * (f32)u) / 16384.0f);
                }
                if (w->step % 2 != 0) {
                    s->size[i][j][k2] = 1.1f * s->size[i][j][k2];
                }
            }
            m = 0x4000 - u;
            if (u < 0x3000) {
                s->col[i][j][0] = w->col[j][0];
                s->col[i][j][1] = w->col[j][1];
                s->col[i][j][2] = w->col[j][2];
            } else {
                s->col[i][j][0] = w->col[j][0] * m / 4096;
                s->col[i][j][1] = w->col[j][1] * m / 4096;
                s->col[i][j][2] = w->col[j][2] * m / 4096;
            }
        }
    }
}
