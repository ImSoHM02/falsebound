/*
 * Tail generators (FxTailGen, 0x68 bytes): every frame the position of an
 * attachment point of a battle model is appended to a ring of history indices
 * (the records live in a shared FxHist table, see fx_splines_step), the ring
 * is run through a cubic spline (fx_spline3) and a new FxTail2 is started on
 * every sampled point of the curve, a copy of the generator's prototype
 * placed there and turned toward the next point. The generator ends with its
 * life, which also drives the life of its history records.
 */
/* The tail pool's free-slot search, indexed (fx_find_free_tail2 walks a pointer). */
static inline s16 fx_find_free_tail2_ix(FxTail2* p, s32 n)
{
    s16 i;

    for (i = 0; i < n; i++) {
        if (p[i].life == 0) {
            return i;
        }
    }
    return -1;
}

static s32 fx_tailgen_step(FxTailGen* g, s32 count)
{
    FxSpline sp;
    Vec p;
    s32 i;
    FxHist* hist;
    FxTail2* tails;
    FxTail2* tail;
    s32 j;
    s32 k;
    s32 tick;
    s16 slot;
    s16 idx;
    f32 dx;
    f32 dz;
    f32 len;
    f32 dy;
    FxHist* entry;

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
        battle_model_attach_pos(g->handle, g->attach, &p);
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
            g->ring[0] = slot;
            entry = &hist[g->ring[0]];
            entry->life = entry->life2 = g->life;
            entry->zero = 0;
            entry->pos = p;
        } else {
            g->ring[0] = -1;
        }
        sp.m = g->m;
        sp.n = 0;
        for (k = 0; k < g->n; k++) {
            if (g->ring[k] >= 0) {
                entry = &hist[g->ring[k]];
                sp.x[sp.n] = entry->pos.x;
                sp.y[sp.n] = entry->pos.y;
                sp.z[sp.n] = entry->pos.z;
                sp.n++;
            }
        }
        if (fx_spline3(&sp) == 0) {
            continue;
        }
        for (j = 0; j < g->m; j++) {
            slot = fx_find_free_tail2_ix(tails, g->tail_count);
            if (slot >= 0) {
                tail = &tails[slot];
                *tail = g->proto;
                tail->pos = sp.out[j];
                dx = sp.out[j + 1].x - sp.out[j].x;
                dy = sp.out[j + 1].y - sp.out[j].y;
                dz = sp.out[j + 1].z - sp.out[j].z;
                len = fx_sqrtf(dx * dx + dz * dz);
                tail->rot.x = fx_atan2(len, dy);
                tail->rot.y = fx_atan2(dx, dz);
                tail->rot.z = 0.0f;
                tail->seed = (rand() >> 4) & 0xFF;
            }
        }
    }
    return 1;
}
