/*
 * Draws the trails: each of the 128 trails is a ribbon through its 5 points
 * (FxTrailScratch), drawn as 4 textured quads, one per segment, facing the
 * camera's eye. A segment is drawn when its end point is live. The texture
 * v runs down the whole trail (0.25 per segment), the colour fades from
 * colour A to colour B with the per-point alpha. The near edge of a segment
 * reuses the far edge of the one before it when that one was drawn, so the
 * ribbon has no gaps. The sort depth is the larger of the two end points'.
 */
static void fx_trails_draw(FxTrailHost* host, FxTrailWork* w, FxTrailScratch* sc)
{
    GfxOT* ot;
    struct {
        GfxPrim hdr;
        FxVtx v[4];
        u8 pad[8];
    } q;
    FxVec4 corners;
    FxVec4 prev_corners;
    FxPrim1 dead;
    Vec ends[2];
    Vec end_a;
    Vec end_b;
    Vec seg;
    Vec side_b;
    Vec side_a;
    Vec dir_b;
    Vec dir_a;
    Vec eye_b;
    Vec eye_a;
    Vec eye;
    f32 depth[2];
    s32 e;
    s32 k;
    f32 u_a;
    f32 u_b;
    f32 width;
    u8 r0, g0, b0, a0, r1, g1, b1, a1;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_tex_keep_mode(&q.hdr, w->tex, 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (e = 0; e < 128; e++) {
        for (k = 0; k < 4; k++) {
            if (sc->live[e][k + 1] == 0) {
                continue;
            }
            u_a = 0.25f * (f32)k;
            u_b = u_a;
            u_b += 0.25f;
            q.v[0].uv.u = 0.0f;
            q.v[0].uv.v = u_a;
            q.v[1].uv.u = 1.0f;
            q.v[1].uv.v = u_a;
            q.v[2].uv.u = 1.0f;
            q.v[2].uv.v = u_b;
            q.v[3].uv.u = 0.0f;
            q.v[3].uv.v = u_b;
            r0 = w->col_a[0];
            g0 = w->col_a[1];
            b0 = w->col_a[2];
            a0 = sc->alpha[e][k];
            r1 = w->col_b[0];
            g1 = w->col_b[1];
            b1 = w->col_b[2];
            a1 = sc->alpha[e][k + 1];
            q.v[0].color.r = r0;
            q.v[0].color.g = g0;
            q.v[0].color.b = b0;
            q.v[0].color.a = a0;
            q.v[1].color.r = r0;
            q.v[1].color.g = g0;
            q.v[1].color.b = b0;
            q.v[1].color.a = a0;
            q.v[2].color.r = r1;
            q.v[2].color.g = g1;
            q.v[2].color.b = b1;
            q.v[2].color.a = a1;
            q.v[3].color.r = r1;
            q.v[3].color.g = g1;
            q.v[3].color.b = b1;
            q.v[3].color.a = a1;
            math_world_to_view(&sc->pos[e][k], host->view, &dead.pos, &depth[0]);
            ends[0] = sc->pos[e][k];
            math_world_to_view(&sc->pos[e][k + 1], host->view, &dead.pos, &depth[1]);
            ends[1] = sc->pos[e][k + 1];
            width = w->width;
            prev_corners = corners;
            end_b = ends[1];
            end_a = ends[0];
            cam_get_eye(-1, &eye);
            PSVECSubtract(&end_a, &eye, &eye_a);
            PSVECSubtract(&end_b, &eye, &eye_b);
            PSVECSubtract(&end_a, &end_b, &seg);
            PSVECCrossProduct(&eye_a, &seg, &dir_a);
            PSVECNormalize(&dir_a, &dir_a);
            PSVECCrossProduct(&eye_b, &seg, &dir_b);
            PSVECNormalize(&dir_b, &dir_b);
            PSVECScale(&dir_a, &side_a, width);
            PSVECScale(&dir_b, &side_b, width);
            PSVECAdd(&end_a, &side_a, &corners.v[0]);
            PSVECSubtract(&end_a, &side_a, &corners.v[1]);
            PSVECSubtract(&end_b, &side_b, &corners.v[2]);
            PSVECAdd(&end_b, &side_b, &corners.v[3]);
            if (depth[1] > depth[0]) {
                depth[0] = depth[1];
            }
            if (k == 0) {
                q.v[0].pos = corners.v[0];
                q.v[1].pos = corners.v[1];
                q.v[2].pos = corners.v[2];
                q.v[3].pos = corners.v[3];
            } else if (sc->live[e][k - 1] == 0) {
                q.v[0].pos = corners.v[0];
                q.v[1].pos = corners.v[1];
                q.v[2].pos = corners.v[2];
                q.v[3].pos = corners.v[3];
            } else {
                q.v[0].pos = prev_corners.v[3];
                q.v[1].pos = prev_corners.v[2];
                q.v[2].pos = corners.v[2];
                q.v[3].pos = corners.v[3];
            }
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
}
