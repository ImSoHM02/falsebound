/*
 * Moves and draws a pool of ribbon loops (FxTube, 0x50 bytes each). A loop grows (radius by dradius), moves and turns
 * (pos/rot by their rates), then is drawn as a ribbon of width 2 * half that follows a circle of radius `radius` on
 * the XZ plane of its own frame: for each of 4 * nseg (clamped to 9) chords of the circle the cross section is two
 * flat quads (one in the plane that holds the chord and the circle's normal, one at right angles to it, half on each
 * side), each chord's quads joined to the previous chord's and the last to the first. Both halves fade out over the
 * last 16 frames unless flag 0x40 is set; flag 0x01 turns the prim's screen-copy flag (0x40000) on.
 */
static s32 fx_tubes_step(FxTube* t, GfxOT* ot, s32 count)
{
    FxQuadCP quad;
    Mtx seg_mtx;
    Mtx view;
    Mtx model_view;
    Vec seg_start;
    Vec seg_dir;
    Vec v[8];
    Vec pa[8];
    Vec pb[8];
    Vec fa[8];
    Vec fb[8];
    f32 depth[4];
    Vec seg_rot;
    f32 rate;
    f32 angle;
    f32 x;
    f32 z;
    f32 prev_x;
    f32 prev_z;
    f32 len;
    f32 edge;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 tick;

    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            t++;
        }
        if (t->life == 0) {
            tick = 0;
        } else if (t->delay != 0) {
            t->delay--;
            tick = 0;
        } else {
            t->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        t->radius = t->radius + t->dradius;
        t->pos.x = t->pos.x + t->dpos.x;
        t->pos.y = t->pos.y + t->dpos.y;
        t->pos.z = t->pos.z + t->dpos.z;
        t->rot.x = t->rot.x + t->drot.x;
        t->rot.y = t->rot.y + t->drot.y;
        t->rot.z = t->rot.z + t->drot.z;
        n = t->nseg;
        n = n > 9 ? 9 : n;
        rate = 90.0f / n;
        math_mtx_euler(model_view, &t->rot);
        math_mtx_translate_apply(model_view, &t->pos);
        PSMTXConcat(view, model_view, model_view);
        quad.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
        quad.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
        quad.hdr.count_m1 = 3;
        quad.hdr.tex_layers = 0;
        quad.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
        quad.hdr.next = NULL;
        prim_set_blend_mode(&quad.hdr, 1);
        prim_set_mtx(&quad.hdr, 1);
        if (t->flags & 1) {
            quad.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        }
        quad.v[1].color = t->color_b;
        quad.v[0].color = t->color_b;
        quad.v[3].color = t->color_a;
        quad.v[2].color = t->color_a;
        if (t->life < 0x10 && !(t->flags & 0x40)) {
            quad.v[0].color.a = quad.v[1].color.a = (t->color_b.a >> 4) * t->life;
            quad.v[2].color.a = quad.v[3].color.a = (t->color_a.a >> 4) * t->life;
        }
        x = t->radius * (f32)cos(0.0);
        z = t->radius * (f32)sin(0.0);
        for (j = 0; j < n * 4 + 1; j++) {
            prev_x = x;
            prev_z = z;
            angle = 3.1415927f * (rate * (f32)(j + 1)) / 180.0f;
            x = t->radius * (f32)cos(angle);
            z = t->radius * (f32)sin(angle);
            seg_dir.x = x - prev_x;
            seg_dir.y = 0.0f;
            seg_dir.z = z - prev_z;
            seg_start.x = prev_x;
            seg_start.y = 0.0f;
            seg_start.z = prev_z;
            len = fx_sqrtf(seg_dir.x * seg_dir.x + seg_dir.z * seg_dir.z);
            seg_rot.x = fx_atan2(len, seg_dir.y);
            seg_rot.y = fx_atan2(seg_dir.x, seg_dir.z);
            seg_rot.z = 0.0f;
            math_mtx_euler(seg_mtx, &seg_rot);
            math_mtx_translate_apply(seg_mtx, &seg_start);

            edge = -t->half;
            v[0].x = edge;
            v[0].y = 0.0f;
            v[0].z = 0.0f;
            v[1].x = edge;
            v[1].y = PSVECMag(&seg_dir);
            v[1].z = 0.0f;
            v[2].x = 0.0f;
            v[2].y = PSVECMag(&seg_dir);
            v[2].z = 0.0f;
            v[3].x = v[3].y = v[3].z = 0.0f;
            edge = t->half;
            v[4].x = edge;
            v[4].y = 0.0f;
            v[4].z = 0.0f;
            v[5].x = edge;
            v[5].y = PSVECMag(&seg_dir);
            v[5].z = 0.0f;
            v[6] = v[2];
            v[7] = v[3];
            for (k = 0; k < 8; k++) {
                PSMTXMultVec(seg_mtx, &v[k], &v[k]);
            }
            if (j != 0) {
                v[0] = pa[1];
                v[3] = pa[2];
                v[4] = pa[5];
                v[7] = pa[2];
            }
            if (j == n * 4) {
                v[1] = fa[0];
                v[2] = fa[3];
                v[5] = fa[4];
                v[6] = fa[3];
            }
            pa[1] = v[1];
            pa[2] = v[2];
            pa[5] = v[5];
            if (j == 0) {
                fa[0] = v[0];
                fa[3] = v[3];
                fa[4] = v[4];
            }
            if (math_prim_to_view(&v[0], model_view, &quad.hdr, depth) != 0) {
                gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth[0]));
            }
            if (math_prim_to_view(&v[4], model_view, &quad.hdr, depth) != 0) {
                gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth[0]));
            }

            edge = -t->half;
            v[0].z = edge;
            v[0].y = 0.0f;
            v[0].x = 0.0f;
            v[1].z = edge;
            v[1].y = PSVECMag(&seg_dir);
            v[1].x = 0.0f;
            v[2].z = 0.0f;
            v[2].y = PSVECMag(&seg_dir);
            v[2].x = 0.0f;
            v[3].z = 0.0f;
            v[3].y = 0.0f;
            v[3].x = 0.0f;
            edge = t->half;
            v[4].z = edge;
            v[4].y = 0.0f;
            v[4].x = 0.0f;
            v[5].z = edge;
            v[5].y = PSVECMag(&seg_dir);
            v[5].x = 0.0f;
            v[6] = v[2];
            v[7] = v[3];
            for (k = 0; k < 8; k++) {
                PSMTXMultVec(seg_mtx, &v[k], &v[k]);
            }
            if (j != 0) {
                v[0] = pb[1];
                v[3] = pb[2];
                v[4] = pb[5];
                v[7] = pb[2];
            }
            if (j == n * 4) {
                v[1] = fb[0];
                v[2] = fb[3];
                v[5] = fb[4];
                v[6] = fb[3];
            }
            pb[1] = v[1];
            pb[2] = v[2];
            pb[5] = v[5];
            if (j == 0) {
                fb[0] = v[0];
                fb[3] = v[3];
                fb[4] = v[4];
            }
            if (math_prim_to_view(&v[0], model_view, &quad.hdr, depth) != 0) {
                gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth[0]));
            }
            if (math_prim_to_view(&v[4], model_view, &quad.hdr, depth) != 0) {
                gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
    }
    return 1;
}
