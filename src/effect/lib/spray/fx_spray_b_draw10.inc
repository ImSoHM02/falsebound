/*
 * Draws the hundred sprites of part B of the spray effects (placed by fx_spray_b_place10) while their group's
 * progress is inside (0, 0x4000): a square of the stored glow size turned by an angle that runs with the frame, the
 * group number and the sprite number, in the first colour with the group's first alpha; every third sprite whose
 * second alpha is not zero also gets a larger square (1.5 times the size) in the second colour, scaled by that
 * alpha, drawn with the second blend mode. A sprite nearer than 20 units is not drawn.
 * Not exact (docs/hard-functions.md, "spray family"): the three angle seeds as one array put the group seed in the
 * target's register, the seed steps in the for headers fixed the loop-end order (98.53%); the first seed must still be
 * coloured first and the group pointer last.
 */
static void fx_spray_b_draw10(FxWaveHost230* host, FxSprayB* w, FxSprayScratchB* s)
{
    FxQuad1C q;
    FxQuad1C q2;
    GfxPrim dead;
    FxProjSlot tmpx;
    Vec in;
    Vec c;
    f32 depth[2];
    GfxOT* ot;
    s32 i;
    s32 seed[3];
    s32 j;
    s32 ang;
    s32 tc;
    f32 sz;
    f32 sn;
    f32 cs;
    f32 near_z;
    f32 gs;
    u8 a2;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    seed[0] = 0x2DA5A;
    tc = w->frame * w->spin_b;
    dead.flags = 0;
    dead.count_m1 = 0;
    dead.tag = 0x28;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = 0x806;
    q.hdr.count_m1 = 3;
    q.hdr.tag = 0x70;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    q2.hdr.flags = 0x806;
    q2.hdr.count_m1 = 3;
    q2.hdr.tag = 0x70;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = 0x9D9D9D9DBull;
    q2.hdr.next = NULL;
    prim_set_mtx(&q2.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[0], 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_tex_keep_mode(&q2.hdr, w->tex[0], 0);
    q2.v[0].uv.u = 0.0f;
    q2.v[0].uv.v = 0.0f;
    q2.v[1].uv.u = 1.0f;
    q2.v[1].uv.v = 0.0f;
    q2.v[2].uv.u = 1.0f;
    q2.v[2].uv.v = 1.0f;
    q2.v[3].uv.u = 0.0f;
    q2.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q2.hdr, 2);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&q2.hdr, 0x40000);
    seed[1] = 0x247D8;
    for (i = 0; i < 10; i++, seed[1] += 0x5368, seed[0] += 0x6856) {
        if (w->prog10[i] > 0 && w->prog10[i] < 0x4000) {
            near_z = 20.0f;
            seed[2] = seed[0] + seed[1];
            for (j = 0; j < 10; j++, seed[2] += 0x6856) {
                ang = tc + seed[2];

                in = s->pts[i][j];
                math_world_to_view(&in, host->view, &tmpx.pos, &depth[0]);
                c = tmpx.pos;
                gs = s->size[i][j];
                sz = gs;
                sn = sz * math_sin(ang - 0x2000);
                cs = sz * math_sin(ang + 0x2000);
                q.v[0].pos = c;
                q.v[1].pos = c;
                q.v[2].pos = c;
                q.v[3].pos = c;
                q.v[0].pos.x += sn;
                q.v[0].pos.y += cs;
                q.v[1].pos.x -= cs;
                q.v[1].pos.y += sn;
                q.v[2].pos.x -= sn;
                q.v[2].pos.y -= cs;
                q.v[3].pos.x += cs;
                q.v[3].pos.y -= sn;
                cr = w->col10[0];
                cg = w->col10[1];
                cb = w->col10[2];
                ca = s->alpha1[i];
                q.color.r = cr;
                q.color.g = cg;
                q.color.b = cb;
                q.color.a = ca;
                if (near_z < depth[0]) {
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
                }
                if (s->alpha2[i] != 0 && j % 3 == 0) {
                    c = tmpx.pos;
                    sn = 1.5f * gs * math_sin(ang - 0x2000);
                    cs = 1.5f * gs * math_sin(ang + 0x2000);
                    q2.v[0].pos = c;
                    q2.v[1].pos = c;
                    q2.v[2].pos = c;
                    q2.v[3].pos = c;
                    q2.v[0].pos.x += sn;
                    q2.v[0].pos.y += cs;
                    q2.v[1].pos.x -= cs;
                    q2.v[1].pos.y += sn;
                    q2.v[2].pos.x -= sn;
                    q2.v[2].pos.y -= cs;
                    q2.v[3].pos.x += cs;
                    q2.v[3].pos.y -= sn;
                    a2 = s->alpha2[i];
                    cr = (w->col10b[0] * a2) / w->amax10b;
                    cg = (w->col10b[1] * a2) / w->amax10b;
                    cb = (w->col10b[2] * a2) / w->amax10b;
                    q2.color.a = a2;
                    q2.color.r = cr;
                    q2.color.g = cg;
                    q2.color.b = cb;
                    if (20.0f < depth[0]) {
                        gfx_submit(&q2.hdr, ot, (u32)(4.0f * depth[0]));
                    }
                }
            }
        }
    }
}
