/*
 * Draws the 32 wavy bolts of the spire effects (placed by fx_spire_bolts_place) as chains of ten strip quads each:
 * the eleven points are moved to view space through the effect's second matrix, every strip is a screen-aligned
 * quad of width wd between two neighbours (fx_strip_quad), the texture runs along the bolt (32/128 per strip), and a
 * strip shares its first edge with the previous one's last edge. The bolt's colour is the first bolt colour with
 * its alpha.
 */
static void fx_spire_bolts_draw(void* unused, FxSpire* w, FxSpireScratch* s)
{
    FxQuad1C quad;
    Vec out[4];
    Vec ends[2];
    Vec prev[4];
    FxPrim1 dead;
    f32 depth[2];
    GfxOT* ot;
    f32 v0;
    f32 v1;
    s16 v_px;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    s32 i;
    s32 j;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad.hdr.count_m1 = 3;
    quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    prim_set_tex_keep_mode(&quad.hdr, w->tex[2], 0);
    quad.v[0].uv.u = 0.0f;
    quad.v[0].uv.v = 0.0f;
    quad.v[1].uv.u = 1.0f;
    quad.v[1].uv.v = 0.0f;
    quad.v[2].uv.u = 1.0f;
    quad.v[2].uv.v = 1.0f;
    quad.v[3].uv.u = 0.0f;
    quad.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&quad.hdr, 1);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    for (i = 0; i < 32; i++) {
        cr = w->col32[0];
        cg = w->col32[1];
        cb = w->col32[2];
        ca = s->boltalpha[i];
        quad.color.r = cr;
        quad.color.g = cg;
        quad.color.b = cb;
        quad.color.a = ca;
        for (j = 0; j < 10; j++) {
            quad.v[0].uv.u = 0.0f;
            v_px = j * 0x20;
            v0 = (f32)v_px / 128.0f;
            v1 = (f32)(v_px + 0x20) / 128.0f;
            quad.v[0].uv.v = v0;
            quad.v[1].uv.u = 1.0f;
            quad.v[1].uv.v = v0;
            quad.v[2].uv.u = 1.0f;
            quad.v[2].uv.v = v1;
            quad.v[3].uv.u = 0.0f;
            quad.v[3].uv.v = v1;
            math_world_to_view(&s->bolt[i][j], w->mtx2, &dead.pos, &depth[0]);
            ends[0] = dead.pos;
            math_world_to_view(&s->bolt[i][j + 1], w->mtx2, &dead.pos, &depth[1]);
            ends[1] = dead.pos;
            fx_strip_quad(out, ends[0], ends[1], depth, w->wd, w->wd);
            if (j == 0) {
                quad.v[0].pos = out[0];
                quad.v[1].pos = out[1];
                quad.v[2].pos = out[2];
                quad.v[3].pos = out[3];
            } else {
                quad.v[0].pos = prev[3];
                quad.v[1].pos = prev[2];
                quad.v[2].pos = out[2];
                quad.v[3].pos = out[3];
            }
            prev[0] = out[0];
            prev[1] = out[1];
            prev[2] = out[2];
            prev[3] = out[3];
            gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
}
