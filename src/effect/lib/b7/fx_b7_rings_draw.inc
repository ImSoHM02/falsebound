/*
 * Draws the three burst rings of part A of the b007 family (fx_rings3_draw for ten beams of 24 points): a textured
 * square per point whose progress is inside (0, 0x4000), turned by an angle of the point's running number (rings 0 and
 * 1 add their own spin). The third ring skips points with alpha 0 and scales its colour by the alpha over its maximum.
 */

/*
 * Sets the four corners of a ring square around the projected point c: half-diagonal sz turned by ang. A module-local
 * inline helper in the original.
 */
static inline void fx_b7_ring_quad(FxQuad1C* q, Vec* c, f32 sz, s32 ang)
{
    f32 off_a;
    f32 off_b;

    off_a = sz * math_sin(ang - 0x2000);
    off_b = sz * math_sin(ang + 0x2000);
    q->v[0].pos = *c;
    q->v[1].pos = *c;
    q->v[2].pos = *c;
    q->v[3].pos = *c;
    q->v[0].pos.x = q->v[0].pos.x + off_a;
    q->v[0].pos.y = q->v[0].pos.y + off_b;
    q->v[1].pos.x = q->v[1].pos.x - off_b;
    q->v[1].pos.y = q->v[1].pos.y + off_a;
    q->v[2].pos.x = q->v[2].pos.x - off_a;
    q->v[2].pos.y = q->v[2].pos.y - off_b;
    q->v[3].pos.x = q->v[3].pos.x + off_b;
    q->v[3].pos.y = q->v[3].pos.y - off_a;
}

static void fx_b7_rings_draw(FxWaveCtl* ctl, FxB7AWork* w, FxB7AScratch* s)
{
    FxQuad1C q;
    FxQuad1C q2;
    FxQuad1C q3;
    FxProjSlot proj;
    GfxPrim dead;
    Vec pos_a;
    Vec pos_b;
    Vec pos_c;
    f32 depth;
    s32 e;
    s32 i;
    s32 j;
    s32 turn;
    GfxOT* ot;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    s32 amax;

    ot = gfx_get_ot();
    dead.flags = GFX_PRIM_POINTS;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    q2.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q2.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q2.hdr.count_m1 = 3;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q2.hdr.next = NULL;
    prim_set_mtx(&q2.hdr, 1);
    q3.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q3.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q3.hdr.count_m1 = 3;
    q3.hdr.tex_layers = 0;
    q3.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q3.hdr.next = NULL;
    prim_set_mtx(&q3.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[2], 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_tex_keep_mode(&q2.hdr, w->tex[3], 0);
    q2.v[0].uv.u = 0.0f;
    q2.v[0].uv.v = 0.0f;
    q2.v[1].uv.u = 1.0f;
    q2.v[1].uv.v = 0.0f;
    q2.v[2].uv.u = 1.0f;
    q2.v[2].uv.v = 1.0f;
    q2.v[3].uv.u = 0.0f;
    q2.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q2.hdr, 1);
    prim_set_tex_keep_mode(&q3.hdr, w->tex[2], 0);
    q3.v[0].uv.u = 0.0f;
    q3.v[0].uv.v = 0.0f;
    q3.v[1].uv.u = 1.0f;
    q3.v[1].uv.v = 0.0f;
    q3.v[2].uv.u = 1.0f;
    q3.v[2].uv.v = 1.0f;
    q3.v[3].uv.u = 0.0f;
    q3.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q3.hdr, 2);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&q2.hdr, 0x40000);
    prim_set_flag_bits(&q3.hdr, 0x40000);
    for (e = 0, j = 7; e < 10; e++, j++) {
        for (i = 0; i < 24; i++, j++) {
        if (w->prog2[e][i] > 0 && w->prog2[e][i] < 0x4000) {
            turn = j * 0x9580 + j % 5 * 0x1383;
            cr = w->ring[0].col[0];
            cg = w->ring[0].col[1];
            cb = w->ring[0].col[2];
            ca = s->out[0].alpha[e][i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&s->out[0].pos[e][i], ctl->view, &proj.pos, &depth);
            pos_a = proj.pos;
            fx_b7_ring_quad(&q, &pos_a, s->out[0].scale[e][i], (s32)((f32)turn + w->ring[0].spin));
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));

            cr = w->ring[1].col[0];
            cg = w->ring[1].col[1];
            cb = w->ring[1].col[2];
            ca = s->out[1].alpha[e][i];
            q2.color.r = cr;
            q2.color.g = cg;
            q2.color.b = cb;
            q2.color.a = ca;
            math_world_to_view(&s->out[1].pos[e][i], ctl->view, &proj.pos, &depth);
            pos_b = proj.pos;
            fx_b7_ring_quad(&q2, &pos_b, s->out[1].scale[e][i], (s32)((f32)turn + w->ring[1].spin));
            gfx_submit(&q2.hdr, ot, (u32)(4.0f * depth));

            ca = s->out[2].alpha[e][i];
            if (ca != 0) {
                amax = w->ring[2].col[3];
                cr = FX_DIV(w->ring[2].col[0] * ca, amax);
                cg = FX_DIV(w->ring[2].col[1] * ca, amax);
                cb = FX_DIV(w->ring[2].col[2] * ca, amax);
                q3.color.a = ca;
                q3.color.r = cr;
                q3.color.g = cg;
                q3.color.b = cb;
                math_world_to_view(&s->out[2].pos[e][i], ctl->view, &proj.pos, &depth);
                pos_c = proj.pos;
                fx_b7_ring_quad(&q3, &pos_c, s->out[2].scale[e][i], turn);
                gfx_submit(&q3.hdr, ot, (u32)(4.0f * depth));
            }
        }
        }
    }
}
