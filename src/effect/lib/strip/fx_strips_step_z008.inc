/*
 * Copy of fx_strips_step_b159 for z008 (the same code; its literals sit elsewhere in z008's pool). Variant of
 * fx_strips_step for b159 (FxStripB, 0x34 bytes, the texture fixed to id 0x2D): the strips stand on the ground (the
 * segments run from 0 up to |len_y| instead of from -len_y to len_y), their length grows by scale_a per frame up to
 * half the life and shrinks again after it, flag 0x02 halves the texture's v range and flag 0x01 sets the screen-copy
 * flag (fx_strips_step: clears it).
 */
#include "effect/lib/atlas_tbl.inc"
static s32 fx_strips_step_z008(FxStripB* strip, GfxOT* ot, s32 count)
{
    FxQuad1C q;
    Mtx view;
    Mtx model_view;
    Vec corner[4];
    f32 depth[4];
    s32 i;
    s32 age;
    s32 m;
    s32 tick;
    f32 len_y, ofs_x, ofs_z;
    s32 grow;
    u8 idx;
    GameTexBuf* tex;

    cam_copy_view_mtx(view);
    tex = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            strip++;
        }
        if (strip->life == 0) {
            tick = 0;
        } else if (strip->delay != 0) {
            strip->delay--;
            tick = 0;
        } else {
            strip->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        idx = strip->seed;
        math_mtx_euler(model_view, &strip->rot);
        math_mtx_translate_apply(model_view, &strip->pos);
        PSMTXConcat(view, model_view, model_view);
        q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
        q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
        q.hdr.count_m1 = 3;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
        q.hdr.next = NULL;
        prim_set_tex(&q.hdr, tex, 0, 0, 0, 0, 0);
        if (strip->variant != 0) {
            fx_cell_uv1c(&q, strip->variant);
        } else {
            GfxUV uv0 = { 0.0f, 0.0f };
            GfxUV uv1 = { 1.0f, 0.0f };
            GfxUV uv2 = { 1.0f, 1.0f };
            GfxUV uv3 = { 0.0f, 1.0f };

            q.v[0].uv = uv0;
            q.v[1].uv = uv1;
            q.v[2].uv = uv2;
            q.v[3].uv = uv3;
        }
        if (strip->flags & 2) {
            q.v[2].uv.v = q.v[0].uv.v + 0.5f * (q.v[2].uv.v - q.v[0].uv.v);
            q.v[3].uv.v = q.v[0].uv.v + 0.5f * (q.v[3].uv.v - q.v[0].uv.v);
        }
        prim_set_blend_mode(&q.hdr, 1);
        prim_set_mtx(&q.hdr, 1);
        if (strip->flags & 1) {
            q.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        }
        q.color = strip->color;
        if (strip->life < 16 && !(strip->flags & 0x40)) {
            q.color.a = (strip->color.a >> 4) * strip->life;
        }
        grow = (strip->life_max >> 1) & 0x7F;
        age = strip->life_max - strip->life;
        for (m = 0; m < strip->nseg; m++) {
            if (grow < age) {
                len_y = strip->scale_a * (f32)(strip->life_max - age) * (f32)(strip->table[idx] - strip->table[idx + 1]) / 255.0f;
            } else {
                len_y = (f32)(age + 1) * strip->scale_a * (f32)(strip->table[idx] - strip->table[idx + 1]) / 255.0f;
            }
            ofs_x = strip->scale_b * (f32)(strip->table[idx + 2] - strip->table[idx + 3]) / 255.0f;
            ofs_z = strip->scale_b * (f32)(strip->table[idx + 4] - strip->table[idx + 5]) / 255.0f;
            idx += 6;
            if (len_y < 0.0f) {
                len_y *= -1.0f;
            }
            corner[0].x = -strip->half + ofs_x;
            corner[0].y = len_y;
            corner[0].z = ofs_z;
            corner[1].x = strip->half + ofs_x;
            corner[1].y = len_y;
            corner[1].z = ofs_z;
            corner[2].x = strip->half + ofs_x;
            corner[2].y = 0.0f;
            corner[2].z = ofs_z;
            corner[3].x = -strip->half + ofs_x;
            corner[3].y = 0.0f;
            corner[3].z = ofs_z;
            if (math_prim_to_view(corner, model_view, &q.hdr, depth) != 0) {
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
            }
            corner[0].z = -strip->half + ofs_z;
            corner[0].y = len_y;
            corner[0].x = ofs_x;
            corner[1].z = strip->half + ofs_z;
            corner[1].y = len_y;
            corner[1].x = ofs_x;
            corner[2].z = strip->half + ofs_z;
            corner[2].y = 0.0f;
            corner[2].x = ofs_x;
            corner[3].z = -strip->half + ofs_z;
            corner[3].y = 0.0f;
            corner[3].x = ofs_x;
            if (math_prim_to_view(corner, model_view, &q.hdr, depth) != 0) {
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
    }
    return 1;
}
