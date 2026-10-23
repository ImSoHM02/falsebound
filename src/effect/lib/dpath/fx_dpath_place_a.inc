/*
 * Places the 256 motes of ring A of the double path (z111): like fx_motes64_place, but the flight is from the controller's
 * start point to the first stream's end (restarted at both while the progress is 0 or less); the radius profile follows
 * `mode` (0: 1 - cos, 1: sin, otherwise linear for the size term) and the size term carries a wobble of kU * sin(angle).
 * The four angles are products of the mote index, as in fx_motes64_place.
 */
static void fx_dpath_place_a(FxOrb64Ctl* host, FxDPathWork* w, FxDPathScratch* s)
{
    s32 q;
    s32 i;
    s32 a3;
    f32 rb;
    f32 rad;
    f32 g;
    f32 ku;
    Vec d;
    Vec off;

    ku = w->kU;
    a3 = 0x5423;
    for (i = 0; i < 256; i++) {
        q = w->prog[i];
        if (w->mode == 0) {
            g = w->kT + ku * fn_800A99F4(a3);
            rb = fn_800A99F4(q + 0x4000);
            rb = (1.0f - rb) * g;
            rad = fn_800A99F4(i * 0x3358) * (w->kR * (1.0f - fn_800A99F4(q + 0x4000)));
        } else if (w->mode == 1) {
            g = w->kT + ku * fn_800A99F4(a3);
            rb = fn_800A99F4(q);
            rb = rb * g;
            rad = fn_800A99F4(i * 0x3358) * (w->kR * fn_800A99F4(q));
        } else {
            g = w->kT + ku * fn_800A99F4(a3);
            rb = ((f32)q * g) / 16384.0f;
            rad = fn_800A99F4(i * 0x3358) * (w->kR * fn_800A99F4(q));
        }
        off.x = rad * fn_800A99F4(i * 0x865);
        off.y = rad * fn_800A99F4(i * 0x865 + 0x4000);
        off.z = 0.0f;
        if (q <= 0) {
            w->start[i] = host->src;
            w->end[i] = w->cur_a;
        }
        PSVECAdd(&w->end[i], &off, &off);
        PSVECSubtract(&off, &w->start[i], &d);
        s->pts[i].x = (d.x * (f32)q) / 16384.0f;
        s->pts[i].y = (d.y * (f32)q) / 16384.0f;
        s->pts[i].z = (d.z * (f32)q) / 16384.0f;
        s->size[i] = w->kS + rb;
        PSVECAdd(&w->start[i], &s->pts[i], &s->pts[i]);
        s->alpha[i] = w->col[3];
        a3 += 0x5853;
    }
}
