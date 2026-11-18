/*
 * Moves and draws a pool of cross-shaped strips (FxStrip, 0x38 bytes). Each
 * strip is a list of `nseg` segments whose offsets come from a byte table
 * (6 bytes per segment: three differences of byte pairs, scaled to the
 * segment's length and width). Every segment is drawn as two perpendicular
 * quads. Strips with variant 0 use the whole texture, the others one cell of
 * a 4 x 4 atlas (the table below). The strip fades out over its last 16
 * frames unless flag 0x40 is set; flag 0x01 keeps the screen-copy flag off.
 */
#include "effect/lib/atlas_tbl.inc"
static s32 fx_strips_step(FxStrip* strip, GfxOT* ot, s32 count)
{
    FxQuad1C q;
    Mtx view;
    Mtx model_view;
    Vec corner[4];
    f32 depth[4];
    s32 i;
    s32 m;
    s32 tick;
    u8 idx;
    f32 tab_a, tab_b, tab_c;
    f32 len_y, ofs_x, ofs_z;
    s32 span;

    cam_copy_view_mtx(view);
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
        q.hdr.count_m1 = 3;
        q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
        q.hdr.next = NULL;
        prim_set_tex(&q.hdr, strip->tex, 0, 0, 0, 0, 0);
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
        prim_set_blend_mode(&q.hdr, 1);
        prim_set_mtx(&q.hdr, 1);
        if (!(strip->flags & 1)) {
            q.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        }
        q.color = strip->color;
        if (strip->life < 16 && !(strip->flags & 0x40)) {
            q.color.a = (strip->color.a >> 4) * strip->life;
        }
        span = strip->life_max - strip->life + 1;
        for (m = 0; m < strip->nseg; m++) {
            len_y = span * strip->scale_a;
            tab_a = strip->table[idx] - strip->table[idx + 1];
            tab_b = strip->table[idx + 2] - strip->table[idx + 3];
            tab_c = strip->table[idx + 4] - strip->table[idx + 5];
            idx += 6;
            len_y = len_y * tab_a / 255.0f;
            ofs_x = strip->scale_b * tab_b / 255.0f;
            ofs_z = strip->scale_b * tab_c / 255.0f;
            corner[0].x = -strip->half + ofs_x;
            corner[0].y = len_y;
            corner[0].z = ofs_z;
            corner[1].x = strip->half + ofs_x;
            corner[1].y = len_y;
            corner[1].z = ofs_z;
            corner[2].x = strip->half + ofs_x;
            corner[2].y = -len_y;
            corner[2].z = ofs_z;
            corner[3].x = -strip->half + ofs_x;
            corner[3].y = -len_y;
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
            corner[2].y = -len_y;
            corner[2].x = ofs_x;
            corner[3].z = -strip->half + ofs_z;
            corner[3].y = -len_y;
            corner[3].x = ofs_x;
            if (math_prim_to_view(corner, model_view, &q.hdr, depth) != 0) {
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
    }
    return 1;
}
