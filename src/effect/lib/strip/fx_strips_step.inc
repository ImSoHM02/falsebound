/*
 * Moves and draws a pool of cross-shaped strips (FxStrip, 0x38 bytes). Each
 * strip is a list of `nseg` segments whose offsets come from a byte table
 * (6 bytes per segment: three differences of byte pairs, scaled to the
 * segment's length and width); every segment is drawn as two perpendicular
 * quads. Strips with variant 0 use the whole texture, the others one cell of
 * a 4 x 4 atlas (the table below). The strip fades out over its last 16
 * frames unless flag 0x40 is set; flag 0x01 keeps the screen-copy flag off.
 */
static s32 fx_strips_step(FxStrip* strip, GfxOT* ot, s32 count)
{
    FxQuad1C q;
    Mtx mv;
    Mtx view;
    Vec c[4];
    f32 depth;
    s32 i;
    s32 m;
    s32 tick;
    u8 idx;
    u8* p;
    f32 x, y, z;
    f32 u0, u1, v0, v1;
    f32 span;

    fn_80093340(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            strip++;
        }
        if (strip->life == 0) {
            tick = 0;
        } else if (strip->delay != 0) {
            strip->delay--;
            tick = 0;
        } else {
            strip->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        idx = strip->seed;
        fn_800A28F4(mv, &strip->rot);
        fn_800A2894(mv, &strip->pos);
        PSMTXConcat(view, mv, mv);
        q.hdr.flags = 0x806;
        q.hdr.count_m1 = 3;
        q.hdr.tag = 0x70;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = 0x9D9D9D9DBull;
        q.hdr.next = NULL;
        fn_8009F7DC(&q.hdr, strip->tex, 0, 0, 0, 0, 0);
        if (strip->variant != 0) {
        GfxUV t[4] = { { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f } };
        f32 atlas[15][4] = {
            { 0.0f, 0.0f, 0.0f, 0.0f },
            { 0.0f, 0.125f, 0.0f, 0.25f },
            { 0.125f, 0.25f, 0.0f, 0.25f },
            { 0.25f, 0.375f, 0.0f, 0.25f },
            { 0.375f, 0.5f, 0.0f, 0.25f },
            { 0.0f, 0.125f, 0.25f, 0.5f },
            { 0.125f, 0.25f, 0.25f, 0.5f },
            { 0.25f, 0.375f, 0.25f, 0.5f },
            { 0.375f, 0.5f, 0.25f, 0.5f },
            { 0.5f, 0.75f, 0.0f, 0.5f },
            { 0.75f, 1.0f, 0.0f, 0.5f },
            { 0.0f, 0.25f, 0.5f, 1.0f },
            { 0.25f, 0.5f, 0.5f, 1.0f },
            { 0.5f, 0.75f, 0.5f, 1.0f },
            { 0.75f, 1.0f, 0.5f, 1.0f },
        };
            u0 = atlas[strip->variant][0];
            u1 = atlas[strip->variant][1];
            v0 = atlas[strip->variant][2];
            v1 = atlas[strip->variant][3];
            t[0].u = u0;
            t[0].v = v0;
            t[1].u = u1;
            t[1].v = v0;
            t[2].u = u1;
            t[2].v = v1;
            t[3].u = u0;
            t[3].v = v1;
            q.v[0].uv = t[0];
            q.v[1].uv = t[1];
            q.v[2].uv = t[2];
            q.v[3].uv = t[3];
        } else {
            q.v[0].uv.u = 0.0f;
            q.v[0].uv.v = 0.0f;
            q.v[1].uv.u = 1.0f;
            q.v[1].uv.v = 0.0f;
            q.v[2].uv.u = 1.0f;
            q.v[2].uv.v = 1.0f;
            q.v[3].uv.u = 0.0f;
            q.v[3].uv.v = 1.0f;
        }
        fn_8009FA6C(&q.hdr, 1);
        fn_8009FAD4(&q.hdr, 1);
        if (!(strip->flags & 1)) {
            q.hdr.flags |= 0x40000;
        }
        q.color = strip->color;
        if (strip->life < 16 && !(strip->flags & 0x40)) {
            q.color.a = (strip->color.a >> 4) * strip->life;
        }
        span = strip->life_max - strip->life + 1;
        for (m = 0; m < strip->nseg; m++) {
            p = strip->table + idx;
            idx += 6;
            x = span * strip->scale_a * (f32)(p[0] - p[1]) / 255.0f;
            y = strip->scale_b * (f32)(p[2] - p[3]) / 255.0f;
            z = strip->scale_b * (f32)(p[4] - p[5]) / 255.0f;
            c[0].x = -strip->half + y;
            c[0].y = x;
            c[0].z = z;
            c[1].x = strip->half + y;
            c[1].y = x;
            c[1].z = z;
            c[2].x = strip->half + y;
            c[2].y = -x;
            c[2].z = z;
            c[3].x = -strip->half + y;
            c[3].y = -x;
            c[3].z = z;
            if (fn_800A2598(c, mv, &q.hdr, &depth) != 0) {
                fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * depth));
            }
            c[0].x = y;
            c[0].y = x;
            c[0].z = -strip->half + z;
            c[1].x = y;
            c[1].y = x;
            c[1].z = strip->half + z;
            c[2].x = y;
            c[2].y = -x;
            c[2].z = strip->half + z;
            c[3].x = y;
            c[3].y = -x;
            c[3].z = -strip->half + z;
            if (fn_800A2598(c, mv, &q.hdr, &depth) != 0) {
                fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
    return 1;
}
