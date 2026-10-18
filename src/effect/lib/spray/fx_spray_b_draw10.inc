/*
 * Draws the hundred sprites of part B of the spray effects (placed by fx_spray_b_place10) while their group's
 * progress is inside (0, 0x4000): a square of the stored glow size turned by an angle that runs with the frame, the
 * group number and the sprite number, in the first colour with the group's first alpha; every third sprite whose
 * second alpha is not zero also gets a larger square (1.5 times the size) in the second colour, scaled by that
 * alpha, drawn with the second blend mode. A sprite nearer than 20 units is not drawn.
 */
static void fx_spray_b_draw10(FxWaveHost230* host, FxSprayB* w, FxSprayScratchB* s)
{
    FxQuad1C q;
    FxQuad1C q2;
    GfxPrim dead;
    FxProjSlot tmpx;
    Vec in;
    Vec c;
    f32 zr;
    GfxOT* ot;
    s32 i;
    s32 j;
    s32 t;
    s32 ta;
    s32 tb;
    s32 tc;
    f32 sz;
    f32 sn;
    f32 cs;
    f32 near_z;
    f32 gs;
    u8 a2;

    tc = w->frame * w->spin_b;
    ot = fn_800A1998();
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
    ta = 0x2DA5A;
    tb = 0x247D8;
    for (i = 0; i < 10; i++) {
        if (w->prog10[i] > 0 && w->prog10[i] < 0x4000) {
            near_z = 20.0f;
            t = ta + tb;
            for (j = 0; j < 10; j++) {
                s32 ang = tc + t;

                in = s->pts[i][j];
                math_world_to_view(&in, host->view, &tmpx.pos, &zr);
                c = tmpx.pos;
                gs = s->size[i][j];
                sz = gs;
                sn = sz * fn_800A99F4(ang - 0x2000);
                cs = sz * fn_800A99F4(ang + 0x2000);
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
                q.color.r = w->col10[0];
                q.color.g = w->col10[1];
                q.color.b = w->col10[2];
                q.color.a = s->alpha1[i];
                if (near_z < zr) {
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * zr));
                }
                if (s->alpha2[i] != 0 && j % 3 == 0) {
                    c = tmpx.pos;
                    a2 = s->alpha2[i];
                    sz = 1.5f * gs;
                    sn = sz * fn_800A99F4(ang - 0x2000);
                    cs = sz * fn_800A99F4(ang + 0x2000);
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
                    q2.color.a = a2;
                    q2.color.r = (w->col10b[0] * a2) / w->amax10b;
                    q2.color.g = (w->col10b[1] * a2) / w->amax10b;
                    q2.color.b = (w->col10b[2] * a2) / w->amax10b;
                    if (20.0f < zr) {
                        gfx_submit(&q2.hdr, ot, (u32)(4.0f * zr));
                    }
                }
                t += 0x6856;
            }
        }
        ta += 0x6856;
        tb += 0x5368;
    }
}
