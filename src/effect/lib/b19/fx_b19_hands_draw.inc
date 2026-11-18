/*
 * Draws the clock of the b019 family (b019, z010): each of the plate and the hands whose alpha is not 0 is a textured
 * rectangle round its centre (moved to view space), turned by its angle: it reaches `len` from the centre one way and
 * `width` to each side. The plate (only when `plate` is set) shows the digit count % 10 from the digit texture
 * (texel window dig_u + n * dig_w, dig_v, dig_w x dig_h). The hands use the whole hand texture. The second hand is
 * left out when `sec_hand` is 0.
 */
static void fx_b19_hands_draw(FxWaveHost230* host, FxB19Work* w, FxB19Scratch* s)
{
    FxQuad1C quad;
    FxQuad1C plate_quad;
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
    s32 back_ang;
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
    s32 hand_ang;
    s32 plate_ang;
    s16 u0;

    ot = gfx_get_ot();
    du = w->dig_u;
    dw = w->dig_w;
    u0 = du + dw * (w->count % 10);
    dv = w->dig_v;
    dh = w->dig_h;
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    n = 4;
    prim_set_mtx(&dead.hdr, 1);
    quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad.hdr.count_m1 = 3;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    plate_quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    plate_quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    plate_quad.hdr.count_m1 = 3;
    plate_quad.hdr.tex_layers = 0;
    plate_quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    plate_quad.hdr.next = NULL;
    prim_set_mtx(&plate_quad.hdr, 1);
    prim_set_tex_keep_mode(&quad.hdr, w->tex[0], 0);
    quad.v[0].uv.u = 0.0f;
    quad.v[0].uv.v = 0.0f;
    quad.v[1].uv.u = 1.0f;
    quad.v[1].uv.v = 0.0f;
    quad.v[2].uv.u = 1.0f;
    quad.v[2].uv.v = 1.0f;
    quad.v[3].uv.u = 0.0f;
    quad.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&quad.hdr, 0);
    vb = (f32)(dv + dh) / w->tex_h;
    ua = (f32)u0 / w->tex_w;
    ub = (f32)(u0 + dw) / w->tex_w;
    va = (f32)dv / w->tex_h;
    prim_set_tex_keep_mode(&plate_quad.hdr, w->tex[5], 0);
    plate_quad.v[0].uv.u = ua;
    plate_quad.v[0].uv.v = va;
    plate_quad.v[1].uv.u = ub;
    plate_quad.v[1].uv.v = va;
    plate_quad.v[2].uv.u = ub;
    plate_quad.v[2].uv.v = vb;
    plate_quad.v[3].uv.u = ua;
    plate_quad.v[3].uv.v = vb;
    prim_set_blend_mode(&plate_quad.hdr, 0);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    prim_set_flag_bits(&plate_quad.hdr, 0x40000);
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

                plate_ang = w->hand[i];
                red = w->col[0];
                grn = w->col[1];
                blu = w->col[2];
                plate_quad.color.r = red;
                plate_quad.color.g = grn;
                plate_quad.color.b = blu;
                plate_quad.color.a = s->halpha[i];
                math_world_to_view(&s->hpos[i], host->view, &dead.pos, &depth);
                back_ang = plate_ang + 0x8000;
                c = dead.pos;
                len = w->len[i];
                wid = w->width[i];
                sa = len * math_sin(plate_ang);
                ca = len * math_sin(plate_ang + 0x4000);
                sb = len * math_sin(back_ang);
                cb = len * math_sin(back_ang + 0x4000);
                x0 = sa + wid * math_sin(plate_ang - 0x4000);
                y0 = ca + wid * math_sin(plate_ang);
                x1 = sa + wid * math_sin(plate_ang + 0x4000);
                y1 = ca + wid * math_sin(plate_ang + 0x8000);
                x2 = sb + wid * math_sin(back_ang - 0x4000);
                y2 = cb + wid * math_sin(back_ang);
                sb = sb + wid * math_sin(back_ang + 0x4000);
                y3 = cb + wid * math_sin(back_ang + 0x8000);
                plate_quad.v[0].pos = c;
                plate_quad.v[1].pos = c;
                plate_quad.v[2].pos = c;
                plate_quad.v[3].pos = c;
                plate_quad.v[0].pos.x += x0;
                plate_quad.v[0].pos.y += y0;
                plate_quad.v[1].pos.x += x1;
                plate_quad.v[1].pos.y += y1;
                plate_quad.v[2].pos.x += x2;
                plate_quad.v[2].pos.y += y2;
                plate_quad.v[3].pos.x += sb;
                plate_quad.v[3].pos.y += y3;
                gfx_submit(&plate_quad.hdr, ot, 0);
            }
        } else {
            Vec c;

            hand_ang = w->hand[i];
            red = w->col[0];
            grn = w->col[1];
            blu = w->col[2];
            quad.color.r = red;
            quad.color.g = grn;
            quad.color.b = blu;
            quad.color.a = s->halpha[i];
            math_world_to_view(&s->hpos[i], host->view, &dead.pos, &depth);
            back_ang = hand_ang + 0x8000;
            c = dead.pos;
            hlen = w->len[i];
            hwid = w->width[i];
            hsa = hlen * math_sin(hand_ang);
            hca = hlen * math_sin(hand_ang + 0x4000);
            hsb = hlen * math_sin(back_ang);
            hcb = hlen * math_sin(back_ang + 0x4000);
            hx0 = hsa + hwid * math_sin(hand_ang - 0x4000);
            hy0 = hca + hwid * math_sin(hand_ang);
            hx1 = hsa + hwid * math_sin(hand_ang + 0x4000);
            hy1 = hca + hwid * math_sin(hand_ang + 0x8000);
            hx2 = hsb + hwid * math_sin(back_ang - 0x4000);
            hy2 = hcb + hwid * math_sin(back_ang);
            hsb = hsb + hwid * math_sin(back_ang + 0x4000);
            hy3 = hcb + hwid * math_sin(back_ang + 0x8000);
            quad.v[0].pos = c;
            quad.v[1].pos = c;
            quad.v[2].pos = c;
            quad.v[3].pos = c;
            quad.v[0].pos.x += hx0;
            quad.v[0].pos.y += hy0;
            quad.v[1].pos.x += hx1;
            quad.v[1].pos.y += hy1;
            quad.v[2].pos.x += hx2;
            quad.v[2].pos.y += hy2;
            quad.v[3].pos.x += hsb;
            quad.v[3].pos.y += hy3;
            gfx_submit(&quad.hdr, ot, 0);
        }
    }
}
