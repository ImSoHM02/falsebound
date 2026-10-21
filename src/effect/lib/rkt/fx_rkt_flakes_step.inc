/*
 * Moves and draws a pool of tumbling flakes (FxRktFlake, 0x34 bytes): each flake falls (vel.y grows by `accel` per
 * frame), drifts by `vel`, turns by `spin` degrees per frame about each axis and is drawn as one flat quad whose size
 * shrinks with the remaining life: shape 0 a triangle (3-4-5 proportions, one corner doubled), 1 a sliver, 2 a
 * square, 3 a rectangle of 2 : 1 (other shapes keep the last frame's corners). The colour is black at half alpha
 * (0, 0, 0, 0x80, the template word in the original's pool); the faces that turn towards the viewer are dark grey (0x20).
 */
static s32 fx_rkt_flakes_step(FxRktFlake* f, GfxOT* ot, s32 count)
{
    Mtx mvp;
    Mtx view;
    Mtx m;
    FxQuadC q;
    Vec c[4];
    f32 depth[4];
    s32 i;
    s32 tick;
    f32 s;

    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            f++;
        }
        if (f->life == 0) {
            tick = 0;
        } else if (f->delay != 0) {
            f->delay--;
            tick = 0;
        } else {
            f->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        f->vel.y = f->vel.y + f->accel;
        f->pos.x = f->pos.x + f->vel.x;
        f->pos.y = f->pos.y + f->vel.y;
        f->pos.z = f->pos.z + f->vel.z;
        f->rot.x = f->rot.x + 3.1415927f * (f32)f->spin[0] / 180.0f;
        f->rot.y = f->rot.y + 3.1415927f * (f32)f->spin[1] / 180.0f;
        f->rot.z = f->rot.z + 3.1415927f * (f32)f->spin[2] / 180.0f;
        s = (f32)f->life * (f->size / (f32)f->life_max);
        math_mtx_euler(m, &f->rot);
        math_mtx_translate_apply(m, &f->pos);
        PSMTXConcat(view, m, mvp);
        q.hdr.flags = 6;
        q.hdr.tag = 0x48;
        q.hdr.count_m1 = 3;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = 0x9999Bull;
        q.hdr.next = NULL;
        prim_set_blend_mode(&q.hdr, 0);
        prim_set_mtx(&q.hdr, 1);
        q.hdr.flags |= 0x40000;
        c[3].z = 0.0f;
        c[2].z = 0.0f;
        c[1].z = 0.0f;
        c[0].z = 0.0f;
        switch (f->shape) {
        case 0:
            s = s / 5.0f;
            c[0].x = 0.0f;
            c[1].x = 0.0f;
            c[0].y = 5.0f * s;
            c[1].y = 5.0f * s;
            c[2].x = 4.0f * s;
            c[2].y = -3.0f * s;
            c[3].x = -4.0f * s;
            c[3].y = -3.0f * s;
            break;
        case 1:
            s = s / 2.0f;
            c[0].x = 0.0f;
            c[1].x = 0.0f;
            c[2].y = s;
            c[3].y = s;
            c[0].y = -s;
            c[1].y = -s;
            c[2].x = -s;
            c[3].x = -s;
            break;
        case 2:
            s = s / 2.0f;
            c[3].y = s;
            c[2].y = s;
            c[1].y = -s;
            c[0].y = -s;
            c[3].x = -s;
            c[0].x = -s;
            c[2].x = s;
            c[1].x = s;
            break;
        case 3:
            c[2].x = s;
            c[3].x = -s;
            c[0].x = -s;
            c[1].x = s;
            c[1].y = -s / 2.0f;
            c[0].y = -s / 2.0f;
            c[3].y = s / 2.0f;
            c[2].y = s / 2.0f;
            break;
        }
        if (math_prim_to_view(c, mvp, &q.hdr, depth) != 0) {
            GXColor black = { 0, 0, 0, 0x80 };

            q.color = black;
            if ((q.pos[0].x - q.pos[3].x) * (q.pos[2].y - q.pos[3].y) - (q.pos[2].x - q.pos[3].x) * (q.pos[0].y - q.pos[3].y) > 0.0f) {
                q.color.r = 0x20;
                q.color.g = 0x20;
                q.color.b = 0x20;
            }
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
    return 1;
}
