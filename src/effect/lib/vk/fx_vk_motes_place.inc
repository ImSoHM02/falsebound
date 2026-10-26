/*
 * Places z094's 64 two-layer motes: fx_kuri_motes_place for FxVkWork (z axis of the second point at c2 - 0x358 where
 * Kuriboh has c2 + 0x8358). From fx_motes128b_place without the origin (the
 * draws use the current target's matrix), plus a second point per mote at 1.2 times the first's radius on angles
 * 0x4358 further (layer 2); layer 1's alpha fades from 0x2200 as in fx_motes128b_place, layer 2's is full up to
 * 0x3000 and fades over the last quarter.
 */
static void fx_vk_motes_place(FxSlfCtl* unused, FxVkWork* w, FxVkScratch* s)
{
    f32 k2 = 1.2f;
    f32 h2;
    s32 i;
    s32 q;
    s32 r;
    s32 c3 = 0x5863;
    s32 c2 = 0x2356;
    s32 c1 = 0x5423;
    f32 f;
    f32 g;
    f32 h;
    f32 k;

    for (i = 0; i < 64; i++) {
        q = w->prog3[i];
        if (q > 0x4000) {
            q = 0x4000;
        } else if (q <= 0) {
            q = 0;
        }
        f = w->r3 * fn_800A99F4(q);
        g = f * fn_800A99F4(c3 + 0x4000);
        h = f * fn_800A99F4(c3);
        k = w->k2210 * fn_800A99F4(c1);
        k = w->k220c + k;
        f = fn_800A99F4(q);
        f = f * k;
        s->mote_size[i] = w->size3 + f;
        h2 = k2 * h;
        s->mote[i].x = h * fn_800A99F4(c2);
        s->mote[i].y = g;
        s->mote[i].z = h * fn_800A99F4(c2 + 0x4000);
        s->mote2[i].x = h2 * fn_800A99F4(c2 + 0x4358);
        s->mote2[i].y = k2 * g;
        s->mote2[i].z = h2 * fn_800A99F4(c2 - 0x358);
        if (q < 0x2200) {
            s->mote_a1[i] = w->col3[3];
        } else {
            r = 0x3200 - q;
            if (r < 0) {
                r = 0;
            }
            s->mote_a1[i] = (w->col3[3] * r) / 3584;
        }
        if (q < 0x3000) {
            s->mote_a2[i] = w->col3[7];
        } else {
            s->mote_a2[i] = (w->col3[7] * (0x4000 - q)) / 4096;
        }
        c1 += 0x5853;
        c3 += 0x2358;
        c2 += 0x5358;
    }
}
