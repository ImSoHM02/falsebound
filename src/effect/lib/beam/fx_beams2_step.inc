/*
 * Variant of fx_beams_step with its own colour fade and priority rules (same FxBeam entries): flag 0x04 selects
 * texture mode 0 instead of 2 and, in the fade-out, makes the alpha of the base colours (and of the tip) shrink
 * by itself. Without it all four channels of the base colour shrink and the tip keeps its colour. Flag 0x80
 * draws the triangles at priority 0 instead of by depth.
 */
static s32 fx_beams2_step(FxBeam* beam, GfxOT* ot, s32 count)
{
    FxTri q;
    Mtx seg_mtx;
    Mtx view;
    Mtx turn;
    Mtx model_view;
    Vec corner[3];
    f32 depth[3];
    Vec dir;
    Vec rot;
    s32 i;
    s32 tick;
    s32 len;
    u8 idx;
    s32 m;
    f32 ofs_x, ofs_z, ofs_y;
    f32 mag;
    f32 seg_scale;

    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            beam++;
        }
        if (beam->life == 0) {
            tick = 0;
        } else if (beam->delay != 0) {
            beam->delay--;
            tick = 0;
        } else {
            beam->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        idx = beam->seed;
        if (beam->life < beam->grow_end) {
            len = beam->life_max - beam->grow_end;
        } else {
            len = beam->life_max - beam->life;
        }
        beam->rot.x = beam->rot.x + beam->drot.x;
        beam->rot.y = beam->rot.y + beam->drot.y;
        beam->rot.z = beam->rot.z + beam->drot.z;
        q.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_TRIANGLES;
        q.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X3;
        q.hdr.count_m1 = 2;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X3;
        q.hdr.next = NULL;
        if (beam->flags & 4) {
            prim_set_blend_mode(&q.hdr, 0);
        } else {
            prim_set_blend_mode(&q.hdr, 2);
        }
        prim_set_mtx(&q.hdr, 1);
        if (beam->flags & 2) {
            q.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        }
        q.v[0].color = beam->c0;
        q.v[1].color = beam->c0;
        q.v[2].color = beam->c1;
        if (beam->life < 16 && !(beam->flags & 0x40)) {
            if (beam->flags & 4) {
                q.v[0].color.a = q.v[1].color.a = (beam->c0.a >> 4) * beam->life;
                q.v[2].color.a = (beam->c1.a >> 4) * beam->life;
            } else {
                q.v[0].color.r = q.v[1].color.r = (beam->c0.r >> 4) * beam->life;
                q.v[0].color.g = q.v[1].color.g = (beam->c0.g >> 4) * beam->life;
                q.v[0].color.b = q.v[1].color.b = (beam->c0.b >> 4) * beam->life;
                q.v[0].color.a = q.v[1].color.a = (beam->c0.a >> 4) * beam->life;
            }
        }
        math_mtx_euler(model_view, &beam->rot);
        math_mtx_translate_apply(model_view, &beam->pos);
        PSMTXConcat(view, model_view, model_view);
        for (m = 0; m < beam->nseg; m++) {
            seg_scale = beam->scale;
            ofs_x = seg_scale * (f32)(beam->table[idx] - beam->table[idx + 1]) / 255.0f;
            ofs_z = seg_scale * (f32)(beam->table[idx + 2] - beam->table[idx + 3]) / 255.0f;
            idx += 4;
            if (beam->flags & 1) {
                ofs_y = seg_scale * (f32)beam->table[idx++] / 255.0f;
            } else {
                ofs_y = seg_scale * (f32)(beam->table[idx] - beam->table[idx + 1]) / 255.0f;
                idx += 2;
            }
            if (beam->zscale != 0.0f) {
                ofs_y = ofs_y * beam->zscale;
            }
            dir.x = ofs_x * (f32)len;
            dir.y = ofs_y * (f32)len;
            dir.z = ofs_z * (f32)len;
            mag = fx_sqrtf(dir.x * dir.x + dir.z * dir.z);
            rot.x = fx_atan2(mag, dir.y);
            rot.y = fx_atan2(dir.x, dir.z);
            rot.z = 0.0f;
            math_mtx_euler(turn, &rot);
            PSMTXConcat(model_view, turn, seg_mtx);
            corner[2].x = 0.0f;
            corner[1].x = 0.0f;
            corner[0].x = 0.0f;
            corner[0].z = beam->half;
            corner[2].z = 0.0f;
            corner[1].z = -beam->half;
            mag = PSVECMag(&dir);
            corner[1].y = mag;
            corner[0].y = mag;
            corner[2].y = 0.0f;
            if (math_prim_to_view(corner, seg_mtx, &q.hdr, depth) != 0) {
                if (beam->flags & 0x80) {
                    gfx_submit(&q.hdr, ot, 0);
                } else {
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
                }
            }
            corner[2].z = 0.0f;
            corner[1].z = 0.0f;
            corner[0].z = 0.0f;
            corner[0].x = beam->half;
            corner[2].x = 0.0f;
            corner[1].x = -beam->half;
            mag = PSVECMag(&dir);
            corner[1].y = mag;
            corner[0].y = mag;
            corner[2].y = 0.0f;
            if (math_prim_to_view(corner, seg_mtx, &q.hdr, depth) != 0) {
                if (beam->flags & 0x80) {
                    gfx_submit(&q.hdr, ot, 0);
                } else {
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
                }
            }
        }
    }
    return 1;
}
