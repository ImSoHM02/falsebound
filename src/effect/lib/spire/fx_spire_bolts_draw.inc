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
    GfxPrim dead;
    f32 zr[2];
    FxProjSlot tmpx;
    Vec p0;
    Vec p1;
    Vec out[4];
    Vec prev[4];
    GfxOT* ot;
    s32 i;
    s32 j;
    s32 t;
    f32 v0;
    f32 v1;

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
        q.color.r = w->col32[0];
        q.color.g = w->col32[1];
        q.color.b = w->col32[2];
        q.color.a = s->boltalpha[i];
        t = 0;
        for (j = 0; j < 10; j++) {
            q.v[0].uv.u = 0.0f;
            q.v[1].uv.u = 1.0f;
            q.v[2].uv.u = 1.0f;
            q.v[3].uv.u = 0.0f;
            v0 = (f32)t * 0.0078125f;
            v1 = (f32)(t + 0x20) * 0.0078125f;
            q.v[0].uv.v = v0;
            q.v[1].uv.v = v0;
            q.v[2].uv.v = v1;
            q.v[3].uv.v = v1;
            math_world_to_view(&s->bolt[i][j], w->mtx2, &tmpx.pos, &zr[0]);
            p0 = tmpx.pos;
            math_world_to_view(&s->bolt[i][j + 1], w->mtx2, &tmpx.pos, &zr[1]);
            p1 = tmpx.pos;
            fx_strip_quad(out, p0, p1, zr, w->wd, w->wd);
            if (j == 0) {
                q.v[0].pos = out[0];
                q.v[1].pos = out[1];
            } else {
                q.v[0].pos = prev[3];
                q.v[1].pos = prev[2];
            }
            q.v[2].pos = out[2];
            q.v[3].pos = out[3];
            prev[0] = out[0];
            prev[1] = out[1];
            prev[2] = out[2];
            prev[3] = out[3];
            gfx_submit(&q.hdr, ot, (u32)(4.0f * zr[0]));
            t += 0x20;
        }
    }
}
