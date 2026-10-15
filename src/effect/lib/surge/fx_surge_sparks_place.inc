/*
 * Places the 128 sparks of the surge effects: spark i at progress q (clamped to 0..0x4000; at 0 it waits at the
 * source) circles its start point on a radius that swells with sin(q) (rad1, or rad2 for the second kind, which also
 * rises by rise2 * q / 16384), on three running angles; its glow size is size0 + sin(q) * (size + wob * sin(angle)) and
 * its alpha fades over the second half of the flight.
 */
static void fx_surge_sparks_place(FxWaveCtl* ctl, FxSurgeWork* w, FxSurgeScratch* s)
{
    s32 i;
    s32 q;
    s32 a1;
    s32 a2;
    s32 a3;
    f32 r;
    f32 y;
    f32 h;
    f32 sz;

    a1 = 0x5863;
    a2 = 0x2356;
    a3 = 0x5423;
    for (i = 0; i < 128; i++) {
        q = w->prog[i];
        if (q > 0x4000) {
            q = 0x4000;
        } else if (q <= 0) {
            q = 0;
            w->start[i] = w->src;
        }
        if (w->kind[i] != 0) {
            r = w->rad2 * fn_800A99F4(q);
            y = r * fn_800A99F4(a1 + 0x4000);
            h = r * fn_800A99F4(a1);
            sz = w->size2 + w->wob2 * fn_800A99F4(a3);
            s->size[i] = w->size0 + fn_800A99F4(q) * sz;
            s->pts[i].x = h * fn_800A99F4(a2);
            s->pts[i].y = y + (w->rise2 * (f32)q) / 16384.0f;
            s->pts[i].z = h * fn_800A99F4(a2 + 0x4000);
            if (q < 0x2000) {
                s->alpha[i] = w->amax2;
            } else {
                s->alpha[i] = (w->amax2 * (0x4000 - q)) / 8192;
            }
        } else {
            r = w->rad1 * fn_800A99F4(q);
            y = r * fn_800A99F4(a1 + 0x4000);
            h = r * fn_800A99F4(a1);
            sz = w->size1 + w->wob1 * fn_800A99F4(a3);
            s->size[i] = w->size0 + fn_800A99F4(q) * sz;
            s->pts[i].x = h * fn_800A99F4(a2);
            s->pts[i].y = y;
            s->pts[i].z = h * fn_800A99F4(a2 + 0x4000);
            if (q < 0x2000) {
                s->alpha[i] = w->amax1;
            } else {
                s->alpha[i] = (w->amax1 * (0x4000 - q)) / 8192;
            }
        }
        PSVECAdd(&w->start[i], &s->pts[i], &s->pts[i]);
        a1 += 0x2358;
        a2 += 0x5358;
        a3 += 0x5853;
    }
}
