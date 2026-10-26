/*
 * Draws the 32 wavy bolts of the spire effects (placed by fx_spire_bolts_place) as chains of ten strip quads each:
 * the eleven points are moved to view space through the effect's second matrix, every strip is a screen-aligned
 * quad of width wd between two neighbours (fx_strip_quad), the texture runs along the bolt (32/128 per strip), and a
 * strip shares its first edge with the previous one's last edge. The bolt's colour is the first bolt colour with
 * its alpha.
 */
static void fx_spire_bolts_draw(void* unused, FxSpire* w, FxSpireScratch* s)
{
    FxQuad1C q;
    Vec out[4];
    Vec pe[2];
    Vec prev[4];
    FxPrim1 dead;
    f32 zr[2];
    GfxOT* ot;
    f32 v0;
    f32 v1;
    s16 t;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    s32 i;
    s32 j;

    ot = gfx_get_ot();
    dead.hdr.flags = 0;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = 0x28;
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
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < 32; i++) {
        r = w->col32[0];
        g = w->col32[1];
        b = w->col32[2];
        a = s->boltalpha[i];
        q.color.r = r;
        q.color.g = g;
        q.color.b = b;
        q.color.a = a;
        for (j = 0; j < 10; j++) {
            q.v[0].uv.u = 0.0f;
            t = j * 0x20;
            v0 = (f32)t / 128.0f;
            v1 = (f32)(t + 0x20) / 128.0f;
            q.v[0].uv.v = v0;
            q.v[1].uv.u = 1.0f;
            q.v[1].uv.v = v0;
            q.v[2].uv.u = 1.0f;
            q.v[2].uv.v = v1;
            q.v[3].uv.u = 0.0f;
            q.v[3].uv.v = v1;
            math_world_to_view(&s->bolt[i][j], w->mtx2, &dead.pos, &zr[0]);
            pe[0] = dead.pos;
            math_world_to_view(&s->bolt[i][j + 1], w->mtx2, &dead.pos, &zr[1]);
            pe[1] = dead.pos;
            fx_strip_quad(out, pe[0], pe[1], zr, w->wd, w->wd);
            if (j == 0) {
                q.v[0].pos = out[0];
                q.v[1].pos = out[1];
                q.v[2].pos = out[2];
                q.v[3].pos = out[3];
            } else {
                q.v[0].pos = prev[3];
                q.v[1].pos = prev[2];
                q.v[2].pos = out[2];
                q.v[3].pos = out[3];
            }
            prev[0] = out[0];
            prev[1] = out[1];
            prev[2] = out[2];
            prev[3] = out[3];
            gfx_submit(&q.hdr, ot, (u32)(4.0f * zr[0]));
        }
    }
}
