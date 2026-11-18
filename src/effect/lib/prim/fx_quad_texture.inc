/*
 * Sets up the texture state of a four-vertex quad prim and writes its texture
 * coordinates. `mode` selects where the texture comes from: bit 0 / bit 1 set
 * or clear the "copy the EFB first" prim flag, bit 2 grabs the screen into
 * texture slot 3 first (with colour/alpha updates and depth off), bit 3 uses
 * texture slot 3, otherwise `tex` is bound with `texmode` (prim_set_tex_keep_mode). A
 * `blend` other than -1 is the blend mode id (prim_set_blend_mode).
 */
static void fx_quad_texture(FxQuad* q, GameTexBuf* tex, int mode, u32 texmode, int blend,
                            f32 u0, f32 v0, f32 u1, f32 v1, f32 u2, f32 v2, f32 u3, f32 v3)
{
    if (mode & 1) {
        q->hdr.flags |= GFX_PRIM_Z_ALWAYS | GFX_PRIM_EFB_COPY;
        prim_set_slot_tex_keep_mode(&q->hdr, 3, 0);
    } else if (mode & 2) {
        q->hdr.flags &= ~GFX_PRIM_EFB_COPY;
        prim_set_slot_tex_keep_mode(&q->hdr, 3, 0);
    } else if (mode & 4) {
        efb_tex_capture(fx_tex_slot_get(3), 0, 1);
        gfx_cmd_color_update(1);
        gfx_cmd_alpha_update(1);
        gfx_set_z_mode(3);
        gfx_fill_backdrop();
        gfx_set_z_mode(-1);
        gfx_cmd_alpha_update(-1);
        gfx_cmd_color_update(-1);
        prim_set_tex_keep_mode(&q->hdr, fx_tex_slot_get(3), texmode);
    } else if (mode & 8) {
        tex = fx_tex_slot_get(3);
        prim_set_tex_keep_mode(&q->hdr, tex, texmode);
    } else {
        prim_set_tex_keep_mode(&q->hdr, tex, texmode);
    }
    q->v[0].uv.u = u0;
    q->v[0].uv.v = v0;
    q->v[1].uv.u = u1;
    q->v[1].uv.v = v1;
    q->v[2].uv.u = u2;
    q->v[2].uv.v = v2;
    q->v[3].uv.u = u3;
    q->v[3].uv.v = v3;
    if (blend != -1) {
        prim_set_blend_mode(&q->hdr, blend);
    }
}
