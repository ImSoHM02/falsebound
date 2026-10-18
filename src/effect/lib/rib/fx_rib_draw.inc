/*
 * Draws the 32 rings of the b073 family's ribbon effect (fx_rib_place put the centres, radii and alphas on the
 * scratch area): for each live ring (0 < prog < 0x8000) two rings of 33 points round its centre are built (radius
 * s->uv[m].u for both, the inner one's partner scaled by 0.7, the outer one's by 1.3), then 32 textured quads span the two rings (the scaled
 * ones give the screen-copy lookup), and 11 flat quads (every third segment of the second ring) close it.
 * Every other frame the ring points are turned by 0x400.
 */
static void fx_rib_draw(FxWaveCtl* ctl, FxRibTop* w, FxRibScratch* s)
{
    Vec ra[2][33];
    Vec rb[2][33];
    FxQuadT q;
    FxQuadCP q2;
    Vec pts[4];
    Vec p[4];
    f32 depth[2];
    GfxOT* ot;
    f32 zero;
    s32 ang0;
    s32 ang;
    s32 m;
    s32 j;
    s32 k;
    s32 i;

    ot = fn_800A1998();
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    q2.hdr.flags = 0x82;
    q2.hdr.count_m1 = 3;
    q2.hdr.tag = 0x58;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = 0x9B9B9B9Bull;
    q2.hdr.next = NULL;
    prim_set_mtx(&q2.hdr, 1);
    fx_quad_texture(&q.q, w->tex[0], 2, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    prim_set_blend_mode(&q2.hdr, 1);
    prim_set_flag_bits(&q2.hdr, 0x40000);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    ang0 = (w->tick % 2 != 0) ? 0x400 : 0;
    for (m = 0; m < 32; m++) {
        if (w->prog[m] > 0 && w->prog[m] < 0x8000) {
            zero = 0.0f;
            for (k = 0; k < 2; k++) {
                /* both rings use the first radius (uv.u); the second (uv.v) is never read */
                for (j = 0; j <= 32; j++) {
                    ang = ang0 + (j << 16) / 32;
                    ra[k][j].x = s->uv[m].u * fn_800A99F4(ang);
                    ra[k][j].y = zero;
                    ra[k][j].z = s->uv[m].u * fn_800A99F4(ang + 0x4000);
                    if (k == 0) {
                        rb[k][j].x = 0.7f * ra[k][j].x;
                        rb[k][j].y = 0.0f;
                        rb[k][j].z = 0.7f * ra[k][j].z;
                    } else {
                        rb[k][j].x = 1.3f * ra[k][j].x;
                        rb[k][j].y = 0.0f;
                        rb[k][j].z = 1.3f * ra[k][j].z;
                    }
                    PSVECAdd(&s->pts[m], &ra[k][j], &ra[k][j]);
                    PSVECAdd(&s->pts[m], &rb[k][j], &rb[k][j]);
                }
            }
            q.q.v[0].color.r = w->col[0];
            q.q.v[0].color.g = w->col[1];
            q.q.v[0].color.b = w->col[2];
            q.q.v[0].color.a = s->ca[m];
            q.q.v[1].color.r = w->col[0];
            q.q.v[1].color.g = w->col[1];
            q.q.v[1].color.b = w->col[2];
            q.q.v[1].color.a = s->ca[m];
            q.q.v[2].color.r = w->col[4];
            q.q.v[2].color.g = w->col[5];
            q.q.v[2].color.b = w->col[6];
            q.q.v[2].color.a = s->cb[m];
            q.q.v[3].color.r = w->col[4];
            q.q.v[3].color.g = w->col[5];
            q.q.v[3].color.b = w->col[6];
            q.q.v[3].color.a = s->cb[m];
            for (j = 0; j < 32; j++) {
                pts[0] = rb[0][j];
                pts[1] = rb[0][j + 1];
                pts[2] = rb[1][j + 1];
                pts[3] = rb[1][j];
                math_prim_to_view(pts, ctl->full, &q.q.hdr, depth);
                p[0] = q.q.v[0].pos;
                p[1] = q.q.v[1].pos;
                p[2] = q.q.v[2].pos;
                p[3] = q.q.v[3].pos;
                fx_quad_screen_uv(&q.q, p, 1.0f);
                pts[0] = ra[0][j];
                pts[1] = ra[0][j + 1];
                pts[2] = ra[1][j + 1];
                pts[3] = ra[1][j];
                math_prim_to_view(pts, ctl->full, &q.q.hdr, depth);
                gfx_submit(&q.q.hdr, ot, 0);
            }
            q2.v[0].color.r = w->col[8];
            q2.v[0].color.g = w->col[9];
            q2.v[0].color.b = w->col[10];
            q2.v[0].color.a = s->cc[m];
            q2.v[1].color.r = w->col[8];
            q2.v[1].color.g = w->col[9];
            q2.v[1].color.b = w->col[10];
            q2.v[1].color.a = s->cc[m];
            q2.v[2].color.r = w->col[8];
            q2.v[2].color.g = w->col[9];
            q2.v[2].color.b = w->col[10];
            q2.v[2].color.a = s->cc[m];
            q2.v[3].color.r = w->col[8];
            q2.v[3].color.g = w->col[9];
            q2.v[3].color.b = w->col[10];
            q2.v[3].color.a = s->cc[m];
            for (i = 0; i < 32; i += 3) {
                pts[0] = ra[1][i % 32];
                pts[1] = ra[1][(i + 1) % 32];
                pts[2] = ra[1][(i + 2) % 32];
                pts[3] = ra[1][(i + 3) % 32];
                math_prim_to_view(pts, ctl->full, &q2.hdr, depth);
                gfx_submit(&q2.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
    }
}
