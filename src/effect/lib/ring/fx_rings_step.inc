/*
 * Moves and draws a pool of flat rings (FxRing, 0x58 bytes each). Each ring
 * grows (inner/outer radius by their rates), moves and turns (pos/rot by their
 * rates), then is drawn as 4 * segs textured quads, each a ring segment on
 * the XZ plane between the inner and outer radius; the texture runs once
 * round the ring in steps of du. It fades out over its last 8 frames unless
 * flag 0x40 is set; flag 0x01 turns the prim's screen-copy flag (0x40000) on.
 */
extern f64 sin(f64);
extern f64 cos(f64);

static s32 fx_rings_step(FxRing* ring, GfxOT* ot, s32 count)
{
    FxQuadT q;
    Mtx mv;
    Mtx view;
    Mtx rot;
    Vec corner[4];
    f32 depth;
    s32 j;
    s32 i;
    s32 n;
    s32 tick;
    f32 ix;
    f32 ox;
    f32 iy;
    f32 rate;
    f32 oy;
    f32 ang;
    f32 pix;
    f32 piy;
    f32 pox;
    f32 poy;
    f32 u1;
    f32 u0;

    fn_80093340(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            ring++;
        }
        if (ring->life == 0) {
            tick = 0;
        } else if (ring->delay != 0) {
            ring->delay--;
            tick = 0;
        } else {
            ring->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        n = 9;
        ring->inner = ring->inner + ring->d_inner;
        ring->outer = ring->outer + ring->d_outer;
        ring->pos.x = ring->pos.x + ring->dpos.x;
        ring->pos.y = ring->pos.y + ring->dpos.y;
        ring->pos.z = ring->pos.z + ring->dpos.z;
        ring->rot.x = ring->rot.x + ring->drot.x;
        ring->rot.y = ring->rot.y + ring->drot.y;
        ring->rot.z = ring->rot.z + ring->drot.z;
        if (ring->segs <= 9) {
            n = ring->segs;
        }
        rate = 90.0f / n;
        fn_800A28F4(rot, &ring->rot);
        fn_800A2894(rot, &ring->pos);
        PSMTXConcat(view, rot, mv);
        q.q.hdr.flags = 0x886;
        q.q.hdr.count_m1 = 3;
        q.q.hdr.tag = 0x78;
        q.q.hdr.tex_layers = 0;
        q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
        q.q.hdr.next = NULL;
        fn_8009FA6C(&q.q.hdr, 1);
        fn_8009FAD4(&q.q.hdr, 1);
        if (ring->flags & 1) {
            q.q.hdr.flags |= 0x40000;
        }
        q.q.v[0].color = ring->color_a;
        q.q.v[1].color = ring->color_a;
        q.q.v[2].color = ring->color_b;
        q.q.v[3].color = ring->color_b;
        if (ring->life < 8 && !(ring->flags & 0x40)) {
            q.q.v[1].color.a = q.q.v[0].color.a = (ring->color_a.a >> 3) * ring->life;
            q.q.v[3].color.a = q.q.v[2].color.a = (ring->color_b.a >> 3) * ring->life;
        }
        fn_8009F7DC(&q.q.hdr, ring->tex, 0, 1, 0, 1, 1);
        pix = ring->inner * (f32)cos(0.0);
        piy = ring->outer * (f32)cos(0.0);
        pox = ring->inner * (f32)sin(0.0);
        poy = ring->outer * (f32)sin(0.0);
        for (j = 1; j < n * 4 + 1; j++) {
            GfxUV uv0 = { 0.0f, 0.0f };
            GfxUV uv1 = { 0.0f, 0.0f };
            GfxUV uv2 = { 0.0f, 1.0f };
            GfxUV uv3 = { 0.0f, 1.0f };

            ix = pix;
            iy = piy;
            ox = pox;
            oy = poy;
            ang = 3.1415927f * (rate * j) / 180.0f;
            u0 = (j - 1) * ring->du;
            u1 = u0 + ring->du;
            uv0.u = u0;
            uv3.u = u0;
            uv1.u = u1;
            uv2.u = u1;
            q.q.v[0].uv = uv0;
            q.q.v[1].uv = uv1;
            q.q.v[2].uv = uv2;
            q.q.v[3].uv = uv3;
            pix = ring->inner * (f32)cos(ang);
            piy = ring->outer * (f32)cos(ang);
            pox = ring->inner * (f32)sin(ang);
            poy = ring->outer * (f32)sin(ang);
            corner[0].x = ix;
            corner[0].y = 0.0f;
            corner[0].z = ox;
            corner[1].x = pix;
            corner[1].y = 0.0f;
            corner[1].z = pox;
            corner[2].x = piy;
            corner[2].y = 0.0f;
            corner[2].z = poy;
            corner[3].x = iy;
            corner[3].y = 0.0f;
            corner[3].z = oy;
            if (fn_800A2598(corner, mv, &q.q.hdr, &depth) != 0) {
                fn_800A0BE4(&q.q.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
    return 1;
}
