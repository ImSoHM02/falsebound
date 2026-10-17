/*
 * Places z069's water surface: a grid of 17 x 17 points 768 units wide round the effect origin (row i along z,
 * point j along x), in two layers, each moved by its own wave: the surface by (2 sin, 5 + 3 sin, 2 sin) and the
 * screen-copy layer by (3 sin, 5 + 3 sin(-t), 3 sin) of seeds made from a running seed (frame * 1024, plus wseed_x
 * per point and wseed_z per row) and a fixed one per point ((i + j) * 0x3563 % 17240). The alpha of each point is
 * lv[0] + lv[1] * sin(t) (surface) or lv[2] + lv[3] * sin(-t) (screen-copy layer), clamped to 0..255; lv holds the
 * water's alphas faded in by fx_vz069_update.
 */
static void fx_vz069_water_place(void* unused, FxVz069Work* w, FxVz069Scratch* s)
{
    Vec off;
    Vec p;
    s32 i;
    s32 j;
    s32 seed;
    s32 k;
    s32 t;
    s32 nt;
    s32 v;

    seed = w->frame << 10;
    for (i = 0; i <= 16; i++) {
        for (j = 0; j <= 16; j++) {
            p.y = 0.0f;
            p.z = -384.0f + (768.0f * (f32)i) / 16.0f;
            k = ((j + i) * 0x3563) % 17240;
            p.x = -384.0f + (768.0f * (f32)j) / 16.0f;
            s->grid[j][i] = p;
            s->grid2[j][i] = p;
            t = seed + k;
            off.x = 2.0f * fn_800A99F4((seed + 0x10000 + k) - 0x4ADD);
            off.y = 5.0f + 3.0f * fn_800A99F4(t);
            off.z = 2.0f * fn_800A99F4((seed + 0x9533) - k);
            PSVECAdd(&off, &s->grid[j][i], &s->grid[j][i]);
            nt = -t;
            off.x = 3.0f * fn_800A99F4((0x7523 - seed) + k);
            off.y = 5.0f + 3.0f * fn_800A99F4(nt);
            off.z = 3.0f * fn_800A99F4((0xD533 - seed) - k);
            PSVECAdd(&off, &s->grid2[j][i], &s->grid2[j][i]);
            v = (f32)s->lv[0] + (f32)s->lv[1] * fn_800A99F4(t);
            if (v > 0xFF) {
                v = 0xFF;
            } else if (v < 0) {
                v = 0;
            }
            s->galpha[j][i] = v;
            v = (f32)s->lv[2] + (f32)s->lv[3] * fn_800A99F4(nt);
            if (v > 0xFF) {
                v = 0xFF;
            } else if (v < 0) {
                v = 0;
            }
            s->galpha2[j][i] = v;
            seed += w->wseed_x;
        }
        seed += w->wseed_z;
    }
}
