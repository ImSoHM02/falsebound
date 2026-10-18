/*
 * Moves and draws a pool of discs (FxDisc, 0x40 bytes): a flat ring of
 * radius `radius` and width `width` that grows by dradius per frame, drawn
 * as 4 * nseg segments (nseg clamped to 9) of two quads (an outer and an
 * inner band) plus a triangle fan to the centre, always facing the camera.
 * The alpha ramps in over the first 8 frames and out over the last 8 (32
 * with flag 0x01); flag 0x40 keeps it constant, 0x08 flickers it (random
 * half alpha), 0x80 sorts the quads to the front (priority 1), 0x10 pulls
 * the triangle fan forward by 10 priority steps.
 */
static s32 fx_discs_step(FxDisc* disc, GfxOT* ot, s32 count)
{
    FxTri qa;
    FxQuadCP qb;
    Mtx mm;
    Mtx view;
    Mtx cam;
    Vec c[5];
    Vec wpos;
    f32 depth[4];
    s32 n;
    s32 segs;
    s32 i;
    s32 j;
    s32 tick;
    s32 age;
    u32 prio;
    f32 p0x, p0y, p1x, p1y, p2x, p2y;
    f32 q0x, q0y, q1x, q1y, q2x, q2y;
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
        PSMTXConcat(view, cam, mm);
        qa.hdr.flags = 0x83;
        qa.hdr.tag = 0x48;
        qa.hdr.count_m1 = 2;
        qa.hdr.tex_layers = 0;
        qa.hdr.vtx_prog = 0x9B9B9B;
        qa.hdr.next = NULL;
        prim_set_blend_mode(&qa.hdr, 1);
        prim_set_mtx(&qa.hdr, 1);
        qa.hdr.flags |= 0x40000;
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
        qb.hdr.flags = 0x86;
        qb.hdr.tag = 0x58;
        qb.hdr.count_m1 = 3;
        qb.hdr.tex_layers = 0;
        qb.hdr.vtx_prog = 0x9B9B9B9Bull;
        qb.hdr.next = NULL;
        prim_set_blend_mode(&qb.hdr, 1);
        prim_set_mtx(&qb.hdr, 1);
        qb.hdr.flags |= 0x40000;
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
        p0x = disc->radius * (f32)cos(0.0);
        p0y = disc->radius * (f32)sin(0.0);
        p1x = (disc->radius - disc->width / 2.0f) * (f32)cos(0.0);
        p1y = (disc->radius - disc->width / 2.0f) * (f32)sin(0.0);
        p2x = (disc->radius - disc->width) * (f32)cos(0.0);
        p2y = (disc->radius - disc->width) * (f32)sin(0.0);
        c[3].z = 0.0f;
        c[2].z = 0.0f;
        c[1].z = 0.0f;
        c[0].z = 0.0f;
        segs = n * 4 + 1;
        for (j = 1; j < segs; j++) {
            q0x = p0x;
            q0y = p0y;
            ang = 3.1415927f * (rate * j) / 180.0f;
            p0x = disc->radius * (f32)cos(ang);
            p0y = disc->radius * (f32)sin(ang);
            q1x = p1x;
            q1y = p1y;
            p1x = (disc->radius - disc->width / 2.0f) * (f32)cos(ang);
            p1y = (disc->radius - disc->width / 2.0f) * (f32)sin(ang);
            q2x = p2x;
            q2y = p2y;
            p2x = (disc->radius - disc->width) * (f32)cos(ang);
            p2y = (disc->radius - disc->width) * (f32)sin(ang);
            c[0].x = q0x;
            c[0].y = q0y;
            c[1].x = p0x;
            c[1].y = p0y;
            c[2].x = p1x;
            c[2].y = p1y;
            c[3].x = q1x;
            c[3].y = q1y;
            if (math_prim_to_view(c, mm, &qb.hdr, depth) != 0) {
                if (disc->flags & 0x80) {
                    gfx_submit(&qb.hdr, ot, 1);
                } else {
                    gfx_submit(&qb.hdr, ot, (u32)(4.0f * depth[0]));
                }
            }
            c[0].x = q2x;
            c[0].y = q2y;
            c[1].x = p2x;
            c[1].y = p2y;
            if (math_prim_to_view(c, mm, &qb.hdr, depth) != 0) {
                if (disc->flags & 0x80) {
                    gfx_submit(&qb.hdr, ot, 1);
                } else {
                    gfx_submit(&qb.hdr, ot, (u32)(4.0f * depth[0]));
                }
            }
            c[0].y = 0.0f;
            c[0].x = 0.0f;
            c[1].x = q2x;
            c[1].y = q2y;
            c[2].x = p2x;
            c[2].y = p2y;
            if (math_prim_to_view(c, mm, &qa.hdr, depth) != 0) {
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
