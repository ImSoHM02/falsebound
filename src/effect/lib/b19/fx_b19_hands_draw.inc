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
    s16 dh;
    s32 n;
    u8 red;
    u8 grn;
    u8 blu;
    s32 i;
    s16 dv;
    s32 ang2;
    f32 hx2;
    f32 len;
    f32 ca;
    f32 sb;
    f32 hca;
    f32 hy0;
    f32 sa;
    f32 y2;
    f32 wid;
    f32 hsa;
    f32 hsb;
    f32 hy2;
    f32 hx0;
    f32 hy3;
    f32 x2;
    f32 hcb;
    f32 vb;
    f32 y1;
    f32 y3;
    f32 x1;
    f32 y0;
    f32 ub;
    f32 hwid;
    f32 hx1;
    f32 va;
    f32 x0;
    f32 hlen;
    f32 hy1;
    f32 ua;
    f32 cb;
    s32 hang;
    s32 ang;
    s16 u0;

    ot = gfx_get_ot();
    du = w->dig_u;
    dw = w->dig_w;
    u0 = du + dw * (w->count % 10);
    dv = w->dig_v;
    dh = w->dig_h;
    dead.hdr.flags = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    n = 4;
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
                red = w->col[0];
                grn = w->col[1];
                blu = w->col[2];
                qd.color.r = red;
                qd.color.g = grn;
                qd.color.b = blu;
                qd.color.a = s->halpha[i];
                math_world_to_view(&s->hpos[i], host->view, &dead.pos, &depth);
                ang2 = ang + 0x8000;
                c = dead.pos;
                len = w->len[i];
                wid = w->width[i];
                sa = len * math_sin(ang);
                ca = len * math_sin(ang + 0x4000);
                sb = len * math_sin(ang2);
                cb = len * math_sin(ang2 + 0x4000);
                x0 = sa + wid * math_sin(ang - 0x4000);
                y0 = ca + wid * math_sin(ang);
                x1 = sa + wid * math_sin(ang + 0x4000);
                y1 = ca + wid * math_sin(ang + 0x8000);
                x2 = sb + wid * math_sin(ang2 - 0x4000);
                y2 = cb + wid * math_sin(ang2);
                sb = sb + wid * math_sin(ang2 + 0x4000);
                y3 = cb + wid * math_sin(ang2 + 0x8000);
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
                qd.v[3].pos.x += sb;
                qd.v[3].pos.y += y3;
                gfx_submit(&qd.hdr, ot, 0);
            }
        } else {
            Vec c;

            hang = w->hand[i];
            red = w->col[0];
            grn = w->col[1];
            blu = w->col[2];
            q.color.r = red;
            q.color.g = grn;
            q.color.b = blu;
            q.color.a = s->halpha[i];
            math_world_to_view(&s->hpos[i], host->view, &dead.pos, &depth);
            ang2 = hang + 0x8000;
            c = dead.pos;
            hlen = w->len[i];
            hwid = w->width[i];
            hsa = hlen * math_sin(hang);
            hca = hlen * math_sin(hang + 0x4000);
            hsb = hlen * math_sin(ang2);
            hcb = hlen * math_sin(ang2 + 0x4000);
            hx0 = hsa + hwid * math_sin(hang - 0x4000);
            hy0 = hca + hwid * math_sin(hang);
            hx1 = hsa + hwid * math_sin(hang + 0x4000);
            hy1 = hca + hwid * math_sin(hang + 0x8000);
            hx2 = hsb + hwid * math_sin(ang2 - 0x4000);
            hy2 = hcb + hwid * math_sin(ang2);
            hsb = hsb + hwid * math_sin(ang2 + 0x4000);
            hy3 = hcb + hwid * math_sin(ang2 + 0x8000);
            q.v[0].pos = c;
            q.v[1].pos = c;
            q.v[2].pos = c;
            q.v[3].pos = c;
            q.v[0].pos.x += hx0;
            q.v[0].pos.y += hy0;
            q.v[1].pos.x += hx1;
            q.v[1].pos.y += hy1;
            q.v[2].pos.x += hx2;
            q.v[2].pos.y += hy2;
            q.v[3].pos.x += hsb;
            q.v[3].pos.y += hy3;
            gfx_submit(&q.hdr, ot, 0);
        }
    }
}
