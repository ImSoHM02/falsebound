/*
 * Moves and draws a pool of turning kites (FxKite, 0x30 bytes): four corners at the angles a, a + 90, a + 180
 * and a + 270 degrees on radii 2 * size_a, 2 * size_b, size_a and size_b, projected to the screen, drawn as four
 * triangles from the middle of the projected corners 0 and 2 to each of the four edges (colour_a at the middle,
 * colour_b at the edge). The angle turns every frame; size_a grows by dsize_a while the age is below `flat`;
 * with flag 0x02 (size_a) or 0x01 (size_b) the size shrinks linearly to 0 over the life after `flat`. The
 * colours fade out over the last 16 frames unless flag 0x40 is set.
 */
static s32 fx_kites_step(FxKite* k, GfxOT* ot, s32 count)
{
    FxQuadPos qc;
    FxTri qa;
    Mtx mm;
    Mtx view;
    Mtx cam;
    Vec c[4];
    f32 depth[4];
    f32 sb;
    f32 sa;
    f32 ang;
    f32 f;
    s32 i;
    s32 j;
    s32 tick;
    s32 age;

    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            k++;
        }
        if (k->life == 0) {
            tick = 0;
        } else if (k->delay != 0) {
            k->delay--;
            tick = 0;
        } else {
            k->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        age = k->life_max - k->life;
        k->ang = k->ang + k->dang;
        if (age < k->flat) {
            k->size_a = k->size_a + k->dsize_a;
        }
        if ((k->flags & 2) && !(age < k->flat)) {
            f = k->size_a / (f32)(k->life_max - k->flat);
            sa = f * (f32)k->life;
        } else {
            sa = k->size_a;
        }
        if ((k->flags & 1) && !(age < k->flat)) {
            f = k->size_b / (f32)(k->life_max - k->flat);
            sb = f * (f32)k->life;
        } else {
            sb = k->size_b;
        }
        ang = k->ang;
        c[0].x = 2.0f * sa * (f32)cos(3.14159274f * ang / 180.0f);
        c[0].y = 2.0f * sa * (f32)sin(3.14159274f * ang / 180.0f);
        c[1].x = 2.0f * sb * (f32)cos(3.14159274f * (90.0f + ang) / 180.0f);
        c[1].y = 2.0f * sb * (f32)sin(3.14159274f * (90.0f + ang) / 180.0f);
        c[2].x = 2.0f * sa * (f32)cos(3.14159274f * (180.0f + ang) / 180.0f);
        c[2].y = 2.0f * sa * (f32)sin(3.14159274f * (180.0f + ang) / 180.0f);
        c[3].x = 2.0f * sb * (f32)cos(3.14159274f * (270.0f + ang) / 180.0f);
        c[3].y = 2.0f * sb * (f32)sin(3.14159274f * (270.0f + ang) / 180.0f);
        c[3].z = 0.0f;
        c[2].z = 0.0f;
        c[1].z = 0.0f;
        c[0].z = 0.0f;
        cam_get_billboard_mtx(cam);
        math_mtx_translate_apply(cam, &k->pos);
        PSMTXConcat(view, cam, mm);
        qc.hdr.flags = 6;
        qc.hdr.tag = 0x48;
        qc.hdr.count_m1 = 3;
        qc.hdr.tex_layers = 0;
        qc.hdr.vtx_prog = 0x9999Bull;
        qc.hdr.next = NULL;
        prim_set_mtx(&qc.hdr, 1);
        qc.hdr.flags |= 0x40000;
        if (math_prim_to_view(c, mm, &qc.hdr, depth) != 0) {
            qa.hdr.flags = 0x83;
            qa.hdr.tag = 0x48;
            qa.hdr.count_m1 = 2;
            qa.hdr.tex_layers = 0;
            qa.hdr.vtx_prog = 0x9B9B9Bull;
            qa.hdr.next = NULL;
            prim_set_blend_mode(&qa.hdr, 1);
            prim_set_mtx(&qa.hdr, 1);
            qa.hdr.flags |= 0x40000;
            qa.v[0].color = k->color_a;
            qa.v[1].color = qa.v[2].color = k->color_b;
            if (!(k->flags & 0x40)) {
                if (k->life < 0x10) {
                    qa.v[0].color.a = (k->color_a.a >> 4) * k->life;
                    qa.v[1].color.a = qa.v[2].color.a = (k->color_b.a >> 4) * k->life;
                }
            }
            qa.v[0].pos.x = qc.pos[0].x + 0.5f * (qc.pos[2].x - qc.pos[0].x);
            qa.v[0].pos.y = qc.pos[0].y + 0.5f * (qc.pos[2].y - qc.pos[0].y);
            qa.v[0].pos.z = qc.pos[0].z;
            for (j = 0; j < 4; j++) {
                switch (j) {
                case 0:
                    qa.v[1].pos = qc.pos[0];
                    qa.v[2].pos = qc.pos[1];
                    break;
                case 1:
                    qa.v[1].pos = qc.pos[1];
                    qa.v[2].pos = qc.pos[2];
                    break;
                case 2:
                    qa.v[1].pos = qc.pos[2];
                    qa.v[2].pos = qc.pos[3];
                    break;
                case 3:
                    qa.v[1].pos = qc.pos[3];
                    qa.v[2].pos = qc.pos[0];
                    break;
                }
                if (k->flags & 0x80) {
                    gfx_submit(&qa.hdr, ot, 1);
                } else {
                    gfx_submit(&qa.hdr, ot, (u32)(4.0f * depth[0]));
                }
            }
        }
    }
    return 1;
}
