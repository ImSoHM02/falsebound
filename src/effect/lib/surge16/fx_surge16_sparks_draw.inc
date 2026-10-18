/*
 * Draws z151's 128 sparks (fn_33_1CD8; fx_sparks128_draw_r1 at this work area's offsets): spark i while its progress
 * is inside (0, 0x4000), a glow square (texture 1, blend mode 1) in colour 1 turned by 0x1850 per spark plus 0x850 per
 * spark modulo 3 plus spin * frame, sorted by its depth minus its size.
 */
static void fx_surge16_sparks_draw(FxWaveHost230* host, FxSurge16Work* w, FxSurge16Scratch* s)
{
    GfxOT* ot;
    FxQuad1C q;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec c;
    f32 zr;
    s32 i;
    s32 base;
    s32 t;
    f32 sn;
    f32 cs;
    f32 sz;

    ot = fn_800A1998();
    base = w->spin * w->frame;
    dead.hdr.flags = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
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
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < 128; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            t = (i * 0x1850 + (i % 3) * 0x850) + base;
            cr = w->col1[0];
            cg = w->col1[1];
            cb = w->col1[2];
            ca = s->alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&s->pts[i], host->view, &dead.pos, &zr);
            sz = s->size[i];
            c = dead.pos;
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
            gfx_submit(&q.hdr, ot, (u32)(4.0f * (zr - s->size[i])));
        }
    }
}
