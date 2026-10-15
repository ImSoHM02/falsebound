/*
 * One frame of b150's grid effect (FxGB150Work): aims at the line between the first target's attachment points 1 and
 * 2 (the yaw is what the motes use), starts every mote at the controller's two points on the first frame, places and
 * draws the 64 motes and the 24 x 16 grid, advances every progress counter by its rate and sends a restarting mote
 * from its start point along the aimed direction for the length of its own flight. A counter that passes the end
 * (0x4000) starts over while the effect runs (mode below 0xFFFF; the grid counters while fewer than two phases are done)
 * and otherwise stops there and counts as done. The effect is over when the three phases (motes, rows, grid) are:
 * mode 0x10000, `running` 0. The rows and the grid run from mode 1 on (the controller sets it).
 */
struct FxGridWork_fxgrid24placer3;
struct FxGridScratch_fxgrid24placer3;
struct FxGridWork_fxgrid24drawr2;
struct FxGridScratch_fxgrid24drawr2;
static void fx_grid150_motes_place(FxGridTop* host, FxGB150Work* w, FxGB150Scratch* s);
static void fx_grid150_sprites_draw(FxWaveHost230* host, FxGB150Work* w, FxGB150Scratch* s);
static void fx_grid24_place_r3(FxGridTop* top, struct FxGridWork_fxgrid24placer3* w, struct FxGridScratch_fxgrid24placer3* s);
static void fx_grid24_draw_r2(struct FxOrbView* view3d, struct FxGridWork_fxgrid24drawr2* w, struct FxGridScratch_fxgrid24drawr2* s);

static void fx_grid150_step(FxGridTop* top, s32 unused, FxGB150Work* w)
{
    FxGB150Scratch sc;
    Vec d2;
    Vec b;
    Vec a;
    Vec dd;
    f32 len;
    f32 flight;
    s32 phase;
    s32 done;
    s32 flag;
    s32 rows_done;
    s32 i;
    s32 j;
    s32 u;

    fn_800A1998();
    flag = phase = 0;
    PSVECSubtract(&w->bpos[1], &w->bpos[0], &sc.d);
    sc.flight = PSVECMag(&sc.d);
    a = w->bpos[0];
    b = w->bpos[1];
    PSVECSubtract(&b, &a, &dd);
    len = fx_sqrtf(dd.x * dd.x + dd.z * dd.z);
    sc.rot[0] = (s32)(32768.0f * fx_atan2(len, dd.y) / 3.1415927f);
    sc.rot[1] = (s32)(32768.0f * fx_atan2(dd.x, dd.z) / 3.1415927f);
    sc.rot[2] = 0;
    if (w->frame == 0) {
        for (u = 0; u < 64; u++) {
            w->a[u] = top->src;
            w->b[u] = top->p2;
        }
    }
    fx_grid150_motes_place(top, w, &sc);
    fx_grid24_place_r3(top, (struct FxGridWork_fxgrid24placer3*)w, (struct FxGridScratch_fxgrid24placer3*)&sc);
    fx_grid150_sprites_draw((FxWaveHost230*)top, w, &sc);
    fx_grid24_draw_r2((struct FxOrbView*)top, (struct FxGridWork_fxgrid24drawr2*)w, (struct FxGridScratch_fxgrid24drawr2*)&sc);
    done = 0;
    for (i = 0; i < 64; i++) {
        if (0xFFFF <= w->mode && w->prog[i] < 0) {
            w->prog[i] = 0x4000;
        } else {
            w->prog[i] = w->prog[i] + w->mote_rate;
        }
        if (w->prog[i] >= 0x4000) {
            if (w->mode < 0xFFFF) {
                w->prog[i] -= 0x4000;
            } else {
                done++;
                w->prog[i] = 0x4000;
            }
            w->a[i] = top->src;
            w->b[i] = top->p2;
            PSVECSubtract(&w->b[i], &w->a[i], &d2);
            flight = PSVECMag(&d2);
            w->b[i].x = w->a[i].x + flight * fn_800A99F4(sc.rot[1]);
            w->b[i].z = w->a[i].z + flight * fn_800A99F4(sc.rot[1] + 0x4000);
        }
    }
    if (done >= 0x40) {
        phase = 1;
        flag = 1;
    }
    if (w->mode >= 1) {
        rows_done = 0;
        for (j = 0; j < 24; j++) {
            w->start[j] = w->start[j] + w->row_rate;
            if (w->start[j] >= 0x4000) {
                if (w->mode < 0xFFFF) {
                    w->start[j] -= 0x4000;
                } else {
                    w->start[j] = 0x4000;
                    rows_done++;
                }
            }
        }
        if (rows_done >= 24) {
            phase++;
        }
        done = 0;
        for (i = 0; i < 24; i++) {
            for (j = 0; j < 16; j++) {
                w->cell[i][j] = w->cell[i][j] + w->grid_rate;
                if (w->cell[i][j] >= 0x4000) {
                    if (phase < 2) {
                        w->cell[i][j] -= 0x4000;
                    } else {
                        w->cell[i][j] = 0x4000;
                        done++;
                    }
                    w->lap[i][j] = w->start[i];
                }
            }
        }
        if (done >= 0x180) {
            phase++;
        }
    }
    w->frame++;
    if (w->mode >= 1 && flag == 0) {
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
