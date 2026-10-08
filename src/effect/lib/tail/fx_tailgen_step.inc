/*
 * Tail generators (FxTailGen, 0x68 bytes): every frame the position of an
 * attachment point of a battle model is appended to a ring of history indices
 * (the records live in a shared FxHist table, see fx_splines_step), the ring
 * is run through a cubic spline (fx_spline3) and a new FxTail2 is started on
 * every sampled point of the curve, a copy of the generator's prototype
 * placed there and turned toward the next point. The generator ends with its
 * life, which also drives the life of its history records.
 */
static s32 fx_tailgen_step(FxTailGen* g, s32 count)
{
    FxHist* hist;
    FxTail2* tails;
    FxSpline sp;
    Vec p;
    s32 i;
    s32 j;
    s32 k;
    s32 tick;
    s16 slot;
    s16 idx;
    f32 dx;
    f32 dz;
    f32 len;
    FxTail2* t;
    Vec* o;

    hist = g->hist;
    tails = g->tails;
    for (i = 0; i < count; i++) {
        if (i != 0) {
            g++;
        }
        if (g->life == 0) {
            tick = 0;
        } else if (g->delay != 0) {
            g->delay--;
            tick = 0;
        } else {
            g->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        fn_800ACE40(g->handle, g->attach, &p);
        for (k = g->n; k > 0; k--) {
            if (g->ring[k - 1] >= 0) {
                hist[g->ring[k - 1]].life = g->life;
            }
            g->ring[k] = g->ring[k - 1];
        }
        idx = g->ring[g->n];
        if (idx >= 0) {
            hist[idx].life = 0;
            g->ring[g->n] = -1;
        }
        if (g->life == 0) {
            continue;
        }
        slot = fx_find_free_hist(hist, g->hist_count);
        if (slot >= 0) {
            FxHist* h;
            u8 lf;

            g->ring[0] = slot;
            lf = g->life;
            h = &hist[g->ring[0]];
            h->life2 = lf;
            h->life = lf;
            h->zero = 0;
            h->pos = p;
        } else {
            g->ring[0] = -1;
        }
        sp.m = g->m;
        sp.n = 0;
        for (k = 0; k < g->n; k++) {
            if (g->ring[k] >= 0) {
                sp.x[sp.n] = hist[g->ring[k]].pos.x;
                sp.y[sp.n] = hist[g->ring[k]].pos.y;
                sp.z[sp.n] = hist[g->ring[k]].pos.z;
                sp.n++;
            }
        }
        if (fx_spline3(&sp) == 0) {
            continue;
        }
        o = sp.out;
        for (j = 0; j < g->m; j++) {
            slot = fx_find_free_tail2(tails, g->tail_count);
            if (slot >= 0) {
                t = &tails[slot];
                *t = g->proto;
                t->pos = o[0];
                dx = o[1].x - o[0].x;
                dz = o[1].z - o[0].z;
                len = fx_sqrtf(dx * dx + dz * dz);
                t->rot.x = fx_atan2(len, o[1].y - o[0].y);
                t->rot.y = fx_atan2(dx, dz);
                t->rot.z = 0.0f;
                t->seed = (rand() >> 4) & 0xFF;
            }
            o++;
        }
    }
    return 1;
}
