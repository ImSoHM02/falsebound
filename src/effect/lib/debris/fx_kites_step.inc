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
    FxQuadPos quad;
    FxTri tri;
    Mtx model_view;
    Mtx view;
    Mtx bill_mtx;
    Vec corners[4];
    f32 depth[4];
    f32 half_b;
    f32 half_a;
    f32 angle;
    f32 shrink;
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
            shrink = k->size_a / (f32)(k->life_max - k->flat);
            half_a = shrink * (f32)k->life;
        } else {
            half_a = k->size_a;
        }
        if ((k->flags & 1) && !(age < k->flat)) {
            shrink = k->size_b / (f32)(k->life_max - k->flat);
            half_b = shrink * (f32)k->life;
        } else {
            half_b = k->size_b;
        }
        angle = k->ang;
        corners[0].x = 2.0f * half_a * (f32)cos(3.14159274f * angle / 180.0f);
        corners[0].y = 2.0f * half_a * (f32)sin(3.14159274f * angle / 180.0f);
        corners[1].x = 2.0f * half_b * (f32)cos(3.14159274f * (90.0f + angle) / 180.0f);
        corners[1].y = 2.0f * half_b * (f32)sin(3.14159274f * (90.0f + angle) / 180.0f);
        corners[2].x = 2.0f * half_a * (f32)cos(3.14159274f * (180.0f + angle) / 180.0f);
        corners[2].y = 2.0f * half_a * (f32)sin(3.14159274f * (180.0f + angle) / 180.0f);
        corners[3].x = 2.0f * half_b * (f32)cos(3.14159274f * (270.0f + angle) / 180.0f);
        corners[3].y = 2.0f * half_b * (f32)sin(3.14159274f * (270.0f + angle) / 180.0f);
        corners[3].z = 0.0f;
        corners[2].z = 0.0f;
        corners[1].z = 0.0f;
        corners[0].z = 0.0f;
        cam_get_billboard_mtx(bill_mtx);
        math_mtx_translate_apply(bill_mtx, &k->pos);
        PSMTXConcat(view, bill_mtx, model_view);
        quad.hdr.flags = GFX_PRIM_QUADS;
        quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_POS_X4;
        quad.hdr.count_m1 = 3;
        quad.hdr.tex_layers = 0;
        quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_POS_X4;
        quad.hdr.next = NULL;
        prim_set_mtx(&quad.hdr, 1);
        quad.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        if (math_prim_to_view(corners, model_view, &quad.hdr, depth) != 0) {
            tri.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_TRIANGLES;
            tri.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X3;
            tri.hdr.count_m1 = 2;
            tri.hdr.tex_layers = 0;
            tri.hdr.vtx_prog = 0x9B9B9Bull;
            tri.hdr.next = NULL;
            prim_set_blend_mode(&tri.hdr, 1);
            prim_set_mtx(&tri.hdr, 1);
            tri.hdr.flags |= GFX_PRIM_Z_ALWAYS;
            tri.v[0].color = k->color_a;
            tri.v[1].color = tri.v[2].color = k->color_b;
            if (!(k->flags & 0x40)) {
                if (k->life < 0x10) {
                    tri.v[0].color.a = (k->color_a.a >> 4) * k->life;
                    tri.v[1].color.a = tri.v[2].color.a = (k->color_b.a >> 4) * k->life;
                }
            }
            tri.v[0].pos.x = quad.pos[0].x + 0.5f * (quad.pos[2].x - quad.pos[0].x);
            tri.v[0].pos.y = quad.pos[0].y + 0.5f * (quad.pos[2].y - quad.pos[0].y);
            tri.v[0].pos.z = quad.pos[0].z;
            for (j = 0; j < 4; j++) {
                switch (j) {
                case 0:
                    tri.v[1].pos = quad.pos[0];
                    tri.v[2].pos = quad.pos[1];
                    break;
                case 1:
                    tri.v[1].pos = quad.pos[1];
                    tri.v[2].pos = quad.pos[2];
                    break;
                case 2:
                    tri.v[1].pos = quad.pos[2];
                    tri.v[2].pos = quad.pos[3];
                    break;
                case 3:
                    tri.v[1].pos = quad.pos[3];
                    tri.v[2].pos = quad.pos[0];
                    break;
                }
                if (k->flags & 0x80) {
                    gfx_submit(&tri.hdr, ot, 1);
                } else {
                    gfx_submit(&tri.hdr, ot, (u32)(4.0f * depth[0]));
                }
            }
        }
    }
    return 1;
}
