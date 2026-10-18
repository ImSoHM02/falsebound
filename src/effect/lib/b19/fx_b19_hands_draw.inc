/*
 * Draws the clock of the b019 family (b019, z010): each of the plate and the hands whose alpha is not 0 is a textured
 * rectangle round its centre (moved to view space), turned by its angle: it reaches `len` from the centre one way and
 * `width` to each side. The plate (only when `plate` is set) shows the digit count % 10 from the digit texture
 * (texel window dig_u + n * dig_w, dig_v, dig_w x dig_h); the hands use the whole hand texture. The second hand is
 * left out when `sec_hand` is 0.
 */
static void fx_b19_hands_draw(FxWaveHost230* host, FxB19Work* w, FxB19Scratch* s)
{
    FxQuad1C q;
    FxQuad1C qd;
    FxPrim1 dead;
    f32 depth;
    GfxOT* ot;
    s16 du;
    s16 dw;
    s16 dv;
    s16 dh;
    s16 u0;
    f32 ua;
    f32 ub;
    f32 va;
    f32 vb;
    s32 n;
    s32 i;
    s32 ang;
    s32 ang2;
    f32 len;
    f32 wid;
    f32 sa;
    f32 ca;
    f32 sb;
    f32 cb;
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 x2;
    f32 y2;
    f32 x3;
    f32 y3;

    ot = fn_800A1998();
    du = w->dig_u;
    dw = w->dig_w;
    dv = w->dig_v;
    dh = w->dig_h;
    dead.hdr.flags = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    n = 4;
    u0 = du + dw * (w->count % 10);
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    qd.hdr.flags = 0x806;
    qd.hdr.tag = 0x70;
    qd.hdr.count_m1 = 3;
    qd.hdr.tex_layers = 0;
    qd.hdr.vtx_prog = 0x9D9D9D9DBull;
    qd.hdr.next = NULL;
    prim_set_mtx(&qd.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[0], 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 0);
    vb = (f32)(dv + dh) / w->tex_h;
    ua = (f32)u0 / w->tex_w;
    ub = (f32)(u0 + dw) / w->tex_w;
    va = (f32)dv / w->tex_h;
    prim_set_tex_keep_mode(&qd.hdr, w->tex[5], 0);
    qd.v[0].uv.u = ua;
    qd.v[0].uv.v = va;
    qd.v[1].uv.u = ub;
    qd.v[1].uv.v = va;
    qd.v[2].uv.u = ub;
    qd.v[2].uv.v = vb;
    qd.v[3].uv.u = ua;
    qd.v[3].uv.v = vb;
    prim_set_blend_mode(&qd.hdr, 0);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&qd.hdr, 0x40000);
    if (w->sec_hand == 0) {
        n = 3;
    }
    for (i = 0; i < n; i++) {
        if (s->halpha[i] == 0) {
            continue;
        }
        if (i == 0) {
            if (w->plate != 0) {
                Vec c;

                ang = w->hand[i];
                qd.color.r = w->col[0];
                qd.color.g = w->col[1];
                qd.color.b = w->col[2];
                qd.color.a = s->halpha[i];
                math_world_to_view(&s->hpos[i], host->view, &dead.pos, &depth);
                ang2 = ang + 0x8000;
                c = dead.pos;
                len = w->len[i];
                wid = w->width[i];
                sa = len * fn_800A99F4(ang);
                ca = len * fn_800A99F4(ang + 0x4000);
                sb = len * fn_800A99F4(ang2);
                cb = len * fn_800A99F4(ang2 + 0x4000);
                x0 = sa + wid * fn_800A99F4(ang - 0x4000);
                y0 = ca + wid * fn_800A99F4(ang);
                x1 = sa + wid * fn_800A99F4(ang + 0x4000);
                y1 = ca + wid * fn_800A99F4(ang + 0x8000);
                x2 = sb + wid * fn_800A99F4(ang2 - 0x4000);
                y2 = cb + wid * fn_800A99F4(ang2);
                x3 = sb + wid * fn_800A99F4(ang2 + 0x4000);
                y3 = cb + wid * fn_800A99F4(ang2 + 0x8000);
                qd.v[0].pos = c;
                qd.v[1].pos = c;
                qd.v[2].pos = c;
                qd.v[3].pos = c;
                qd.v[0].pos.x += x0;
                qd.v[0].pos.y += y0;
                qd.v[1].pos.x += x1;
                qd.v[1].pos.y += y1;
                qd.v[2].pos.x += x2;
                qd.v[2].pos.y += y2;
                qd.v[3].pos.x += x3;
                qd.v[3].pos.y += y3;
                gfx_submit(&qd.hdr, ot, 0);
            }
        } else {
            Vec c;

            ang = w->hand[i];
            q.color.r = w->col[0];
            q.color.g = w->col[1];
            q.color.b = w->col[2];
            q.color.a = s->halpha[i];
            math_world_to_view(&s->hpos[i], host->view, &dead.pos, &depth);
            ang2 = ang + 0x8000;
            c = dead.pos;
            len = w->len[i];
            wid = w->width[i];
            sa = len * fn_800A99F4(ang);
            ca = len * fn_800A99F4(ang + 0x4000);
            sb = len * fn_800A99F4(ang2);
            cb = len * fn_800A99F4(ang2 + 0x4000);
            x0 = sa + wid * fn_800A99F4(ang - 0x4000);
            y0 = ca + wid * fn_800A99F4(ang);
            x1 = sa + wid * fn_800A99F4(ang + 0x4000);
            y1 = ca + wid * fn_800A99F4(ang + 0x8000);
            x2 = sb + wid * fn_800A99F4(ang2 - 0x4000);
            y2 = cb + wid * fn_800A99F4(ang2);
            x3 = sb + wid * fn_800A99F4(ang2 + 0x4000);
            y3 = cb + wid * fn_800A99F4(ang2 + 0x8000);
            q.v[0].pos = c;
            q.v[1].pos = c;
            q.v[2].pos = c;
            q.v[3].pos = c;
            q.v[0].pos.x += x0;
            q.v[0].pos.y += y0;
            q.v[1].pos.x += x1;
            q.v[1].pos.y += y1;
            q.v[2].pos.x += x2;
            q.v[2].pos.y += y2;
            q.v[3].pos.x += x3;
            q.v[3].pos.y += y3;
            gfx_submit(&q.hdr, ot, 0);
        }
    }
}
