/*
 * Draws the 64 glow sprites of fx_grid150_motes_place while their progress is inside (0, 0x4000): the point is moved to
 * view space and the quad is a square of the stored glow size turned by an angle that depends on the mote number and
 * the mote's running seed (0x6580 per mote, 0x6983 per number modulo 5). A second quad with the second texture and
 * colour is drawn at the same place when the effect's `w64` is set.
 */
static void fx_grid150_sprites_draw(FxWaveHost230* host, FxGB150Work* w, FxGB150Scratch* s)
{
    FxQuad1C q;
    f32 sn;
    FxQuad1C q2;
    FxPrim1 dead; /* the projected points go into its vertex */
    s32 i;
    Vec c;
    f32 zr;
    f32 sz;
    f32 cs;
    s32 t;
    GfxOT* ot;
    s32 seed;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    f32 sn2;
    f32 cs2;

    ot = fn_800A1998();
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
    q2.hdr.flags = 0x806;
    q2.hdr.count_m1 = 3;
    q2.hdr.tag = 0x70;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = 0x9D9D9D9DBull;
    q2.hdr.next = NULL;
    prim_set_mtx(&q2.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex0, 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_tex_keep_mode(&q2.hdr, w->tex2, 0);
    q2.v[0].uv.u = 0.0f;
    q2.v[0].uv.v = 0.0f;
    q2.v[1].uv.u = 1.0f;
    q2.v[1].uv.v = 0.0f;
    q2.v[2].uv.u = 1.0f;
    q2.v[2].uv.v = 1.0f;
    q2.v[3].uv.u = 0.0f;
    q2.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q2.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&q2.hdr, 0x40000);
    for (i = 0; i < 64; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            seed = i * 0x6580;
            t = seed + (i % 5) * 0x6983;
            cg = w->c771;
            cb = w->c772;
            ca = s->alpha1[i];
            cr = w->c770;
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&s->pts[i], host->view, &dead.pos, &zr);
            c = dead.pos;
            sz = s->size[i];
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
            gfx_submit(&q.hdr, ot, (u32)(4.0f * zr));
            if (w->w64 != 0) {
                cg = w->c775;
                cb = w->c776;
                ca = s->alpha2[i];
                cr = w->c774;
                q2.color.r = cr;
                q2.color.g = cg;
                q2.color.b = cb;
                q2.color.a = ca;
                c = dead.pos;
                sz = s->size[i];
                sn2 = sz * fn_800A99F4(t - 0x2000);
                cs2 = sz * fn_800A99F4(t + 0x2000);
                q2.v[0].pos = c;
                q2.v[1].pos = c;
                q2.v[2].pos = c;
                q2.v[3].pos = c;
                q2.v[0].pos.x += sn2;
                q2.v[0].pos.y += cs2;
                q2.v[1].pos.x -= cs2;
                q2.v[1].pos.y += sn2;
                q2.v[2].pos.x -= sn2;
                q2.v[2].pos.y -= cs2;
                q2.v[3].pos.x += cs2;
                q2.v[3].pos.y -= sn2;
                gfx_submit(&q2.hdr, ot, (u32)(4.0f * zr));
            }
        }
    }
}
