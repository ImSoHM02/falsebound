/*
 * Moves and draws a pool of discs (FxDisc, 0x40 bytes): a flat ring of
 * radius `radius` and width `width` that grows by dradius per frame, drawn
 * as 4 * nseg segments (nseg clamped to 9) of two quads (an outer and an
 * inner band) plus a triangle fan to the centre, always facing the camera.
 * The alpha ramps in over the first 8 frames and out over the last 8 (32
 * with flag 0x01). Flag 0x40 keeps it constant, 0x08 flickers it (random
 * half alpha), 0x80 sorts the quads to the front (priority 1), 0x10 pulls
 * the triangle fan forward by 10 priority steps.
 */
static s32 fx_discs_step(FxDisc* disc, GfxOT* ot, s32 count)
{
    FxTri qa;
    FxQuadCP qb;
    Mtx model_view;
    Mtx view;
    Mtx cam;
    Vec corner[5];
    Vec wpos;
    f32 depth[4];
    s32 n;
    s32 segs;
    s32 i;
    s32 j;
    s32 tick;
    s32 age;
    u32 prio;
    f32 out_x, out_y, mid_x, mid_y, in_x, in_y;
    f32 prev_out_x, prev_out_y, prev_mid_x, prev_mid_y, prev_in_x, prev_in_y;
    f32 ang;
    f32 rate;

    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            disc++;
        }
        if (disc->life == 0) {
            tick = 0;
        } else if (disc->delay != 0) {
            disc->delay--;
            tick = 0;
        } else {
            disc->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        n = 9;
        disc->pos.x = disc->pos.x + disc->vel.x;
        disc->pos.y = disc->pos.y + disc->vel.y;
        disc->pos.z = disc->pos.z + disc->vel.z;
        disc->radius = disc->radius + disc->dradius;
        wpos.x = disc->pos.x + disc->off.x;
        wpos.y = disc->pos.y + disc->off.y;
        wpos.z = disc->pos.z + disc->off.z;
        if (disc->nseg <= 9) {
            n = disc->nseg;
        }
        rate = 90.0f / n;
        cam_get_billboard_mtx(cam);
        math_mtx_translate_apply(cam, &wpos);
        PSMTXConcat(view, cam, model_view);
        qa.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_TRIANGLES;
        qa.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X3;
        qa.hdr.count_m1 = 2;
        qa.hdr.tex_layers = 0;
        qa.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X3;
        qa.hdr.next = NULL;
        prim_set_blend_mode(&qa.hdr, 1);
        prim_set_mtx(&qa.hdr, 1);
        qa.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        qa.v[0].color = disc->c2;
        if (disc->flags & 4) {
            qa.v[2].color = disc->c1;
            qa.v[1].color = disc->c1;
            qa.v[2].color.a = 0;
            qa.v[1].color.a = 0;
        } else {
            GXColor black = { 0, 0, 0, 0 };

            qa.v[2].color = black;
            qa.v[1].color = black;
        }
        age = disc->life_max - disc->life;
        if (!(disc->flags & 0x40)) {
            if (disc->life < 8) {
                qa.v[0].color.a = (disc->c2.a >> 3) * disc->life;
            } else if (age < 0x20 && (disc->flags & 1)) {
                qa.v[0].color.a = (disc->c2.a >> 5) * age;
            } else if (age < 8) {
                qa.v[0].color.a = (disc->c2.a >> 3) * age;
            }
        }
        if ((disc->flags & 2) && (disc->life & 1)) {
            qa.v[0].color.a = qa.v[0].color.a >> 1;
        }
        qb.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
        qb.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
        qb.hdr.count_m1 = 3;
        qb.hdr.tex_layers = 0;
        qb.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
        qb.hdr.next = NULL;
        prim_set_blend_mode(&qb.hdr, 1);
        prim_set_mtx(&qb.hdr, 1);
        qb.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        {
            GXColor black = { 0, 0, 0, 0 };

            qb.v[1].color = black;
            qb.v[0].color = black;
        }
        qb.v[3].color = disc->c1;
        qb.v[2].color = disc->c1;
        if (!(disc->flags & 0x40)) {
            if (disc->life < 8) {
                qb.v[2].color.a = qb.v[3].color.a = (disc->c1.a >> 3) * disc->life;
            } else {
                age = disc->life_max - disc->life;
                if (age < 8) {
                    qb.v[2].color.a = qb.v[3].color.a = (disc->c1.a >> 3) * age;
                }
            }
        }
        if ((disc->flags & 8) && ((rand() >> 4) & 0xFF) > 0xD0) {
            qa.v[0].color.a = qa.v[0].color.a >> 1;
            qb.v[2].color.a = qb.v[2].color.a >> 1;
            qb.v[3].color.a = qb.v[3].color.a >> 1;
        }
        out_x = disc->radius * (f32)cos(0.0);
        out_y = disc->radius * (f32)sin(0.0);
        mid_x = (disc->radius - disc->width / 2.0f) * (f32)cos(0.0);
        mid_y = (disc->radius - disc->width / 2.0f) * (f32)sin(0.0);
        in_x = (disc->radius - disc->width) * (f32)cos(0.0);
        in_y = (disc->radius - disc->width) * (f32)sin(0.0);
        corner[3].z = 0.0f;
        corner[2].z = 0.0f;
        corner[1].z = 0.0f;
        corner[0].z = 0.0f;
        segs = n * 4 + 1;
        for (j = 1; j < segs; j++) {
            prev_out_x = out_x;
            prev_out_y = out_y;
            ang = 3.1415927f * (rate * j) / 180.0f;
            out_x = disc->radius * (f32)cos(ang);
            out_y = disc->radius * (f32)sin(ang);
            prev_mid_x = mid_x;
            prev_mid_y = mid_y;
            mid_x = (disc->radius - disc->width / 2.0f) * (f32)cos(ang);
            mid_y = (disc->radius - disc->width / 2.0f) * (f32)sin(ang);
            prev_in_x = in_x;
            prev_in_y = in_y;
            in_x = (disc->radius - disc->width) * (f32)cos(ang);
            in_y = (disc->radius - disc->width) * (f32)sin(ang);
            corner[0].x = prev_out_x;
            corner[0].y = prev_out_y;
            corner[1].x = out_x;
            corner[1].y = out_y;
            corner[2].x = mid_x;
            corner[2].y = mid_y;
            corner[3].x = prev_mid_x;
            corner[3].y = prev_mid_y;
            if (math_prim_to_view(corner, model_view, &qb.hdr, depth) != 0) {
                if (disc->flags & 0x80) {
                    gfx_submit(&qb.hdr, ot, 1);
                } else {
                    gfx_submit(&qb.hdr, ot, (u32)(4.0f * depth[0]));
                }
            }
            corner[0].x = prev_in_x;
            corner[0].y = prev_in_y;
            corner[1].x = in_x;
            corner[1].y = in_y;
            if (math_prim_to_view(corner, model_view, &qb.hdr, depth) != 0) {
                if (disc->flags & 0x80) {
                    gfx_submit(&qb.hdr, ot, 1);
                } else {
                    gfx_submit(&qb.hdr, ot, (u32)(4.0f * depth[0]));
                }
            }
            corner[0].y = 0.0f;
            corner[0].x = 0.0f;
            corner[1].x = prev_in_x;
            corner[1].y = prev_in_y;
            corner[2].x = in_x;
            corner[2].y = in_y;
            if (math_prim_to_view(corner, model_view, &qa.hdr, depth) != 0) {
                prio = (u32)(4.0f * depth[0]);
                if (disc->flags & 0x80) {
                    prio = 1;
                }
                if (disc->flags & 0x10) {
                    prio -= 10;
                }
                gfx_submit(&qa.hdr, ot, prio);
            }
        }
    }
    return 1;
}
