/*
 * Sets up the texture state of a four-vertex quad prim and writes its texture
 * coordinates. `mode` selects where the texture comes from: bit 0 / bit 1 set
 * or clear the "copy the EFB first" prim flag, bit 2 grabs the screen into
 * texture slot 3 first (with colour/alpha updates and depth off), bit 3 uses
 * texture slot 3, otherwise `tex` is bound with `texmode` (fn_8009F914). A
 * `blend` other than -1 is the blend mode id (fn_8009FA6C).
 */
static void fx_quad_texture(FxQuad* q, GameTexBuf* tex, int mode, u32 texmode, int blend,
                            f32 u0, f32 v0, f32 u1, f32 v1, f32 u2, f32 v2, f32 u3, f32 v3)
{
    if (mode & 1) {
        q->hdr.flags |= 0x40000 | 0x4000;
        fn_8009F4A0(&q->hdr, 3, 0);
    } else if (mode & 2) {
        q->hdr.flags &= ~0x4000;
        fn_8009F4A0(&q->hdr, 3, 0);
    } else if (mode & 4) {
        fn_8009F260(fn_8009786C(3), 0, 1);
        fn_800A0480(1);
        fn_800A0300(1);
        fn_8009FEF0(3);
        fn_8009FE20();
        fn_8009FEF0(-1);
        fn_800A0300(-1);
        fn_800A0480(-1);
        fn_8009F914(&q->hdr, fn_8009786C(3), texmode);
    } else if (mode & 8) {
        tex = fn_8009786C(3);
        fn_8009F914(&q->hdr, tex, texmode);
    } else {
        fn_8009F914(&q->hdr, tex, texmode);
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
        fn_8009FA6C(&q->hdr, blend);
    }
}
