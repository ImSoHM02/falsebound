/*
 * One frame of the grid effect of the b012 family: on the first frame all 64
 * motes start at the two host points; then the motes, the 24 rows and the grid
 * points are placed and drawn, and every progress counter advances by its
 * rate. A counter that passes the end (0x4000) starts over while the effect
 * runs (mode below 0xFFFF; the grid counters while fewer than two phases are
 * done) and otherwise stops there and counts as done. The effect is over when
 * the three phases (motes, rows, grid) are done: mode 0x10000, `running` 0.
 * The rows and the grid start once the first mote is past 0x3000.
 */
static void fx_grid_step(FxGridTop* top, s32 unused, FxGridWork* w)
{
    FxGridScratch sc;
    s32 phase;
    s32 motes_done;
    s32 flag;
    s32 grid_done;
    s32 rows_done;
    s32 i;
    s32 j;
    u32 u;

    fn_800A1998();
    phase = 0;
    flag = 0;
    if (w->frame == 0) {
        for (u = 0; u < 64; u++) {
            w->start[u] = top->src;
            w->end[u] = top->p2;
        }
    }
    fx_motes64_place((FxMotes64Host*)top, (FxMotes64Work*)w, (FxMotes64Scratch*)&sc);
    fx_grid24_place(top, w, &sc);
    fx_sprites64_draw((FxWaveHost230*)top, (FxSprites64Work*)w, (FxSprites64Scratch*)&sc);
    fx_grid24_draw((FxOrbView*)top, w, &sc);
    motes_done = 0;
    for (i = 0; i < 64; i++) {
        if (0xFFFF <= w->mode && w->mote_prog[i] < 0) {
            w->mote_prog[i] = 0x4000;
        } else {
            w->mote_prog[i] = w->mote_prog[i] + w->mote_rate;
        }
        if (w->mote_prog[i] >= 0x4000) {
            if (w->mode < 0xFFFF) {
                w->mote_prog[i] -= 0x4000;
            } else {
                motes_done++;
                w->mote_prog[i] = 0x4000;
            }
            w->start[i] = top->src;
            w->end[i] = top->p2;
        }
    }
    if (w->mote_prog[0] > 0x3000 && w->stage == 0) {
        w->stage = 1;
    }
    if (motes_done >= 64) {
        phase = 1;
        flag = 1;
    }
    if (w->stage >= 1) {
        rows_done = 0;
        for (i = 0; i < 24; i++) {
            w->row_prog[i] = w->row_prog[i] + w->row_rate;
            if (w->row_prog[i] > 0x4000) {
                if (w->mode < 0xFFFF) {
                    w->row_prog[i] -= 0x4000;
                } else {
                    w->row_prog[i] = 0x4000;
                    rows_done++;
                }
            }
        }
        if (rows_done >= 24) {
            phase++;
        }
        grid_done = 0;
        for (i = 0; i < 24; i++) {
            for (j = 0; j < 16; j++) {
                w->prog_b[i][j] = w->prog_b[i][j] + w->grid_rate;
                if (w->prog_b[i][j] > 0x4000) {
                    if (phase < 2) {
                        w->prog_b[i][j] -= 0x4000;
                    } else {
                        w->prog_b[i][j] = 0x4000;
                        grid_done++;
                    }
                    w->prog_a[i][j] = w->row_prog[i];
                }
            }
        }
        if (grid_done >= 0x180) {
            phase++;
        }
    }
    w->frame++;
    if (w->stage >= 1 && flag == 0) {
        top->running = 1;
    }
    if (w->frame >= 0xC8) {
        w->mode = 0xFFFF;
    }
    if (phase == 3) {
        w->mode = 0x10000;
        top->running = 0;
    }
}
