/*
 * Draws the bursts of the surge effects (placed by fx_surge_bursts_place) while their elements fly: each of the 16
 * ring sprites is a glow square (texture 1) in the ring colour, turned by an angle from its number (0x1850 per sprite,
 * 0x850 per number modulo 3) and rspin * frame, sorted by its depth minus its size; sprites whose number is not a
 * multiple of 3 get a second square (blend mode 2) in the second ring colour scaled by the second alpha. Of each
 * burst's 96 strips only the first 16 are drawn: a strip (a cell of texture 2) between the two points of the strip,
 * size times 1 and 0.7 at the ends, fading towards the second point.
 */
static void fx_surge_bursts_draw(FxWaveHost230* host, FxSurgeWork* w, FxSurgeScratch* s)
{
    s32 k;
    GfxOT* ot;
    FxQuad1C q;
    FxQuad1C q3;
    FxQuadT qs;
    Vec out[4];
    FxPrim1 dead;
    Vec pp[2];
    Vec c;
    Vec c2;
    f32 z[2];
    s32 i;
    s32 j;
    s32 t;
    s32 base;
    u8 a2;
    f32 sz;
    f32 sn;
    f32 cs;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = fn_800A1998();
    base = w->rspin * w->frame;
    dead.hdr.flags = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = 0x806;
    q.hdr.count_m1 = 3;
    q.hdr.tag = 0x70;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    q3.hdr.flags = 0x806;
    q3.hdr.count_m1 = 3;
    q3.hdr.tag = 0x70;
    q3.hdr.tex_layers = 0;
    q3.hdr.vtx_prog = 0x9D9D9D9DBull;
    q3.hdr.next = NULL;
    prim_set_mtx(&q3.hdr, 1);
    qs.q.hdr.flags = 0x886;
    qs.q.hdr.count_m1 = 3;
    qs.q.hdr.tag = 0x78;
    qs.q.hdr.tex_layers = 0;
    qs.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    qs.q.hdr.next = NULL;
    prim_set_mtx(&qs.q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[1], 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_tex_keep_mode(&qs.q.hdr, w->tex[2], 0);
    qs.q.v[0].uv.u = 0.1328125f;
    qs.q.v[0].uv.v = 0.015625f;
    qs.q.v[1].uv.u = 0.2421875f;
    qs.q.v[1].uv.v = 0.015625f;
    qs.q.v[2].uv.u = 0.2421875f;
    qs.q.v[2].uv.v = 0.234375f;
    qs.q.v[3].uv.u = 0.1328125f;
    qs.q.v[3].uv.v = 0.234375f;
    prim_set_blend_mode(&qs.q.hdr, 1);
    prim_set_tex_keep_mode(&q3.hdr, w->tex[1], 0);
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
    prim_set_flag_bits(&qs.q.hdr, 0x40000);
    prim_set_flag_bits(&q3.hdr, 0x40000);
    for (i = 0; i < 12; i++) {
        for (j = 0; j < 16; j++) {
            if (w->rprog[i][j] > 0 && w->rprog[i][j] < 0x4000) {
                t = (j * 0x1850 + (j % 3) * 0x850) + base;
                k = j % 3;
                cr = w->rcol[0];
                cg = w->rcol[1];
                cb = w->rcol[2];
                ca = s->ralpha[i][j];
                q.color.r = cr;
                q.color.g = cg;
                q.color.b = cb;
                q.color.a = ca;
                math_world_to_view(&s->rpts[i][j], host->view, &dead.pos, &z[0]);
                c = dead.pos;
                sz = s->rsize[i][j];
                sn = sz * fn_800A99F4(t - 0x2000);
                cs = sz * fn_800A99F4(t + 0x2000);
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
                gfx_submit(&q.hdr, ot, (u32)(4.0f * (z[0] - s->rsize[i][j])));
                if (s->ralpha2[i][j] != 0 && k != 0) {
                    a2 = s->ralpha2[i][j];
                    cr = FX_DIV(w->rcol2[0] * a2, w->ramax2);
                    cg = FX_DIV(w->rcol2[1] * a2, w->ramax2);
                    cb = FX_DIV(w->rcol2[2] * a2, w->ramax2);
                    q3.color.r = cr;
                    q3.color.g = cg;
                    q3.color.b = cb;
                    q3.color.a = a2;
                    c2 = dead.pos;
                    sz = s->rsize[i][j];
                    sn = sz * fn_800A99F4(t - 0x2000);
                    cs = sz * fn_800A99F4(t + 0x2000);
                    q3.v[0].pos = c2;
                    q3.v[1].pos = c2;
                    q3.v[2].pos = c2;
                    q3.v[3].pos = c2;
                    q3.v[0].pos.x += sn;
                    q3.v[0].pos.y += cs;
                    q3.v[1].pos.x -= cs;
                    q3.v[1].pos.y += sn;
                    q3.v[2].pos.x -= sn;
                    q3.v[2].pos.y -= cs;
                    q3.v[3].pos.x += cs;
                    q3.v[3].pos.y -= sn;
                    gfx_submit(&q3.hdr, ot, (u32)(4.0f * (z[0] - s->rsize[i][j])));
                }
            }
        }
    }
    for (i = 0; i < 12; i++) {
        for (j = 0; j < 16; j++) {
            if (w->gprog[i][j] > 0 && w->gprog[i][j] < 0x4000) {
                cr = w->gcol[0];
                cg = w->gcol[1];
                cb = w->gcol[2];
                ca = s->galpha[i][j];
                qs.q.v[0].color.r = cr;
                qs.q.v[0].color.g = cg;
                qs.q.v[0].color.b = cb;
                qs.q.v[0].color.a = ca;
                qs.q.v[1].color.r = cr;
                qs.q.v[1].color.g = cg;
                qs.q.v[1].color.b = cb;
                qs.q.v[1].color.a = ca;
                qs.q.v[2].color.r = cr;
                qs.q.v[2].color.g = cg;
                qs.q.v[2].color.b = cb;
                qs.q.v[2].color.a = 0;
                qs.q.v[3].color.r = cr;
                qs.q.v[3].color.g = cg;
                qs.q.v[3].color.b = cb;
                qs.q.v[3].color.a = 0;
                math_world_to_view(&s->gpts[i][j][0], host->view, &dead.pos, &z[0]);
                pp[0] = dead.pos;
                math_world_to_view(&s->gpts[i][j][1], host->view, &dead.pos, &z[1]);
                pp[1] = dead.pos;
                fx_strip_quad(out, pp[0], pp[1], z, s->gsize[i][j], 0.7f * s->gsize[i][j]);
                qs.q.v[0].pos = out[0];
                qs.q.v[1].pos = out[1];
                qs.q.v[2].pos = out[2];
                qs.q.v[3].pos = out[3];
                gfx_submit(&qs.q.hdr, ot, (u32)(4.0f * z[0]));
            }
        }
    }
}
