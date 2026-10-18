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
    FxQuadCP q;
    Mtx mm;
    Mtx view;
    Mtx rm;
    Vec rot;
    Vec p;
    Vec d;
    Vec v[8];
    Vec pa1;
    Vec pa2;
    Vec pa5;
    Vec fa0;
    Vec fa3;
    Vec fa4;
    Vec pb1;
    Vec pb2;
    Vec pb5;
    Vec fb0;
    Vec fb3;
    Vec fb4;
    f32 depth;
    f32 rate;
    f32 ang;
    f32 x;
    f32 z;
    f32 ox;
    f32 oz;
    f32 l;
    f32 len;
    f32 w;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 n4;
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
        n = 9;
        t->radius = t->radius + t->dradius;
        t->pos.x = t->pos.x + t->dpos.x;
        t->pos.y = t->pos.y + t->dpos.y;
        t->pos.z = t->pos.z + t->dpos.z;
        t->rot.x = t->rot.x + t->drot.x;
        t->rot.y = t->rot.y + t->drot.y;
        t->rot.z = t->rot.z + t->drot.z;
        if (t->nseg <= 9) {
            n = t->nseg;
        }
        rate = 90.0f / n;
        math_mtx_euler(mm, &t->rot);
        math_mtx_translate_apply(mm, &t->pos);
        PSMTXConcat(view, mm, mm);
        q.hdr.flags = 0x86;
        q.hdr.count_m1 = 3;
        q.hdr.tag = 0x58;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = 0x9B9B9B9Bull;
        q.hdr.next = NULL;
        prim_set_blend_mode(&q.hdr, 1);
        prim_set_mtx(&q.hdr, 1);
        if (t->flags & 1) {
            q.hdr.flags |= 0x40000;
        }
        q.v[1].color = t->color_b;
        q.v[0].color = t->color_b;
        q.v[3].color = t->color_a;
        q.v[2].color = t->color_a;
        if (t->life < 0x10 && !(t->flags & 0x40)) {
            q.v[1].color.a = q.v[0].color.a = (t->color_b.a >> 4) * t->life;
            q.v[3].color.a = q.v[2].color.a = (t->color_a.a >> 4) * t->life;
        }
        x = t->radius * (f32)cos(0.0);
        n4 = n * 4;
        z = t->radius * (f32)sin(0.0);
        for (j = 0; j < n4 + 1; j++) {
            ox = x;
            oz = z;
            ang = 3.1415927f * (rate * (f32)(j + 1)) / 180.0f;
            x = t->radius * (f32)cos(ang);
            d.x = x - ox;
            z = t->radius * (f32)sin(ang);
            d.y = 0.0f;
            d.z = z - oz;
            p.x = ox;
            p.y = 0.0f;
            p.z = oz;
            l = d.x * d.x + d.z * d.z;
            len = fx_sqrtf(l);
            rot.x = fx_atan2(len, d.y);
            rot.y = fx_atan2(d.x, d.z);
            rot.z = 0.0f;
            math_mtx_euler(rm, &rot);
            math_mtx_translate_apply(rm, &p);

            w = -t->half;
            v[0].x = w;
            v[0].y = 0.0f;
            v[0].z = 0.0f;
            v[1].x = w;
            v[1].y = PSVECMag(&d);
            v[1].z = 0.0f;
            v[2].x = 0.0f;
            v[2].y = PSVECMag(&d);
            v[2].z = 0.0f;
            v[3].x = 0.0f;
            v[3].y = 0.0f;
            v[3].z = 0.0f;
            w = t->half;
            v[4].x = w;
            v[4].y = 0.0f;
            v[4].z = 0.0f;
            v[5].x = w;
            v[5].y = PSVECMag(&d);
            v[5].z = 0.0f;
            v[6] = v[2];
            v[7] = v[3];
            for (k = 0; k < 8; k++) {
                PSMTXMultVec(rm, &v[k], &v[k]);
            }
            if (j != 0) {
                v[0] = pa1;
                v[3] = pa2;
                v[4] = pa5;
                v[7] = pa2;
            }
            if (j == n4) {
                v[1] = fa0;
                v[2] = fa3;
                v[5] = fa4;
                v[6] = fa3;
            }
            pa1 = v[1];
            pa2 = v[2];
            pa5 = v[5];
            if (j == 0) {
                fa0 = v[0];
                fa3 = v[3];
                fa4 = v[4];
            }
            if (math_prim_to_view(&v[0], mm, &q.hdr, &depth) != 0) {
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
            }
            if (math_prim_to_view(&v[4], mm, &q.hdr, &depth) != 0) {
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
            }

            w = -t->half;
            v[0].x = 0.0f;
            v[0].y = 0.0f;
            v[0].z = w;
            v[1].x = 0.0f;
            v[1].y = PSVECMag(&d);
            v[1].z = w;
            v[2].x = 0.0f;
            v[2].y = PSVECMag(&d);
            v[2].z = 0.0f;
            v[3].x = 0.0f;
            v[3].y = 0.0f;
            v[3].z = 0.0f;
            w = t->half;
            v[4].x = 0.0f;
            v[4].y = 0.0f;
            v[4].z = w;
            v[5].x = 0.0f;
            v[5].y = PSVECMag(&d);
            v[5].z = w;
            v[6] = v[2];
            v[7] = v[3];
            for (k = 0; k < 8; k++) {
                PSMTXMultVec(rm, &v[k], &v[k]);
            }
            if (j != 0) {
                v[0] = pb1;
                v[3] = pb2;
                v[4] = pb5;
                v[7] = pb2;
            }
            if (j == n4) {
                v[1] = fb0;
                v[2] = fb3;
                v[5] = fb4;
                v[6] = fb3;
            }
            pb1 = v[1];
            pb2 = v[2];
            pb5 = v[5];
            if (j == 0) {
                fb0 = v[0];
                fb3 = v[3];
                fb4 = v[4];
            }
            if (math_prim_to_view(&v[0], mm, &q.hdr, &depth) != 0) {
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
            }
            if (math_prim_to_view(&v[4], mm, &q.hdr, &depth) != 0) {
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
    return 1;
}
