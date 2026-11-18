/*
 * Moves and draws a pool of elliptic loops (FxLoop, 0x50 bytes each). A loop
 * grows (both radii by their rates), moves and turns (pos/rot by their rates),
 * then is drawn as 4 * nseg (clamped to 9) flat quads between an outer ellipse
 * (radii rx, ry) and an inner one, on the XZ plane of its own frame, with the
 * colour fading from color_a (inner) to color_b (outer). Both fade out over the
 * last 8 frames unless flag 0x40 is set; flag 0x01 turns the prim's screen-copy
 * flag (0x40000) on.
 */
static s32 fx_loops_step(FxLoop* lp, GfxOT* ot, s32 count)
{
    FxQuadCP quad;
    Mtx model_view;
    Mtx view;
    Mtx cam;
#ifdef TARGET_PC
    Vec c[4];
#else
    Vec c[3]; /* one short in the original: c[3] lands on cam, which is dead by then (PC: a real fourth corner) */
#endif
    f32 depth[4];
    s32 n;
    s32 i;
    s32 segs;
    s32 j;
    s32 tick;
    f32 ox;
    f32 oy;
    f32 pox;
    f32 pix;
    f32 poy;
    f32 piy;
    f32 rate;
    f32 ix;
    f32 iy;
    f32 angle;
    f32 trig;

    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            lp++;
        }
        if (lp->life == 0) {
            tick = 0;
        } else if (lp->delay != 0) {
            lp->delay--;
            tick = 0;
        } else {
            lp->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        lp->rx = lp->rx + lp->drx;
        lp->ry = lp->ry + lp->dry;
        lp->pos.x = lp->pos.x + lp->dpos.x;
        lp->pos.y = lp->pos.y + lp->dpos.y;
        lp->pos.z = lp->pos.z + lp->dpos.z;
        lp->rot.x = lp->rot.x + lp->drot.x;
        lp->rot.y = lp->rot.y + lp->drot.y;
        lp->rot.z = lp->rot.z + lp->drot.z;
        n = lp->nseg;
        n = n > 9 ? 9 : n;
        rate = 90.0f / n;
        math_mtx_euler(cam, &lp->rot);
        math_mtx_translate_apply(cam, &lp->pos);
        PSMTXConcat(view, cam, model_view);
        quad.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
        quad.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
        quad.hdr.count_m1 = 3;
        quad.hdr.tex_layers = 0;
        quad.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
        quad.hdr.next = NULL;
        prim_set_blend_mode(&quad.hdr, 1);
        prim_set_mtx(&quad.hdr, 1);
        if (lp->flags & 1) {
            quad.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        }
        quad.v[1].color = lp->color_b;
        quad.v[0].color = lp->color_b;
        quad.v[3].color = lp->color_a;
        quad.v[2].color = lp->color_a;
        if (lp->life < 8 && !(lp->flags & 0x40)) {
            quad.v[0].color.a = quad.v[1].color.a = (lp->color_b.a >> 3) * lp->life;
            quad.v[2].color.a = quad.v[3].color.a = (lp->color_a.a >> 3) * lp->life;
        }
        ox = lp->rx * (f32)cos(0.0);
        oy = lp->ry * (f32)cos(0.0);
        ix = lp->rx * (f32)sin(0.0);
        iy = lp->ry * (f32)sin(0.0);
        segs = n * 4 + 1;
        for (j = 1; j < segs; j++) {
            pox = ox;
            pix = ix;
            poy = oy;
            piy = iy;
            angle = 3.1415927f * (rate * j) / 180.0f;
            trig = cos(angle);
            ox = lp->rx * trig;
            trig = cos(angle);
            oy = lp->ry * trig;
            trig = sin(angle);
            ix = lp->rx * trig;
            trig = sin(angle);
            iy = lp->ry * trig;
            c[0].x = pox;
            c[0].z = pix;
            c[0].y = 0.0f;
            c[1].x = ox;
            c[1].z = ix;
            c[1].y = 0.0f;
            c[2].x = oy;
            c[2].z = iy;
            c[2].y = 0.0f;
            c[3].x = poy;
            c[3].z = piy;
            c[3].y = 0.0f;
            if (math_prim_to_view(c, model_view, &quad.hdr, depth) != 0) {
                gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
    }
    return 1;
}
