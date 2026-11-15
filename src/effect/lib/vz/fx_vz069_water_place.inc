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
    Vec pt;
    Vec off;
    s32 wave_b;
    s32 j;
    s32 level;
    s32 i;
    s32 seed;
    s32 k;

    seed = w->frame << 10;
    for (i = 0; i <= 16; i++) {
        for (j = 0; j <= 16; j++) {
            k = ((j + i) * 0x3563) % 17240;
            pt.x = -384.0f + (768.0f * (f32)j) / 16.0f;
            pt.y = 0.0f;
            pt.z = -384.0f + (768.0f * (f32)i) / 16.0f;
            s->grid[j][i] = pt;
            s->grid2[j][i] = pt;
            off.x = 2.0f * math_sin((seed + 0x10000 + k) - 0x4ADD);
            off.y = 5.0f + 3.0f * math_sin(seed + k);
            off.z = 2.0f * math_sin((seed + 0x9533) - k);
            PSVECAdd(&off, &s->grid[j][i], &s->grid[j][i]);
            off.x = 3.0f * math_sin((0x7523 - seed) + k);
            off.y = 5.0f + 3.0f * math_sin(wave_b = -(seed + k));
            off.z = 3.0f * math_sin((0xD533 - seed) - k);
            PSVECAdd(&off, &s->grid2[j][i], &s->grid2[j][i]);
            level = (f32)s->lv[0] + (f32)s->lv[1] * math_sin(seed + k);
            if (level > 0xFF) {
                level = 0xFF;
            } else if (level < 0) {
                level = 0;
            }
            s->galpha[j][i] = level;
            level = (f32)s->lv[2] + (f32)s->lv[3] * math_sin(wave_b);
            if (level > 0xFF) {
                level = 0xFF;
            } else if (level < 0) {
                level = 0;
            }
            s->galpha2[j][i] = level;
            seed += w->wseed_x;
        }
        seed += w->wseed_z;
    }
}
