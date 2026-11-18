/*
 * fx_swarm40_draw of the Ra effects (z164, z182; sparks at +0xB18, scratch with a second origin): spin_step 0x50 per
 * tick, colour A 80 60 30 and a fixed colour 08 10 10 for the second square (not scaled by the alpha).
 */
static void fx_swarm40_draw_ra(FxWaveHost230* host, FxSwarm40DrawWork_ra* w, FxFn40Scratch_ra* s)
{
    FxQuad1C q1;
    FxQuad1C q2;
    FxPrim1 dead; /* the projected points go into its vertex */
    GfxOT* ot;
    Vec center;
    Vec center2;
    f32 depth;
    f32 dy;
    f32 glow_size;
    f32 dx;
    s32 i;
    s32 spin_ang;
    s32 spin_step;

    ot = gfx_get_ot();
    spin_step = w->frame * 0x50;
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q1.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q1.hdr.count_m1 = 3;
    q1.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q1.hdr.tex_layers = 0;
    q1.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q1.hdr.next = NULL;
    prim_set_mtx(&q1.hdr, 1);
    q2.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q2.hdr.count_m1 = 3;
    q2.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q2.hdr.next = NULL;
    prim_set_mtx(&q2.hdr, 1);
    prim_set_tex_keep_mode(&q1.hdr, w->tex, 0);
    q1.v[0].uv.u = 0.0f;
    q1.v[0].uv.v = 0.0f;
    q1.v[1].uv.u = 1.0f;
    q1.v[1].uv.v = 0.0f;
    q1.v[2].uv.u = 1.0f;
    q1.v[2].uv.v = 1.0f;
    q1.v[3].uv.u = 0.0f;
    q1.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q1.hdr, 1);
    prim_set_tex_keep_mode(&q2.hdr, w->tex, 0);
    q2.v[0].uv.u = 0.0f;
    q2.v[0].uv.v = 0.0f;
    q2.v[1].uv.u = 1.0f;
    q2.v[1].uv.v = 0.0f;
    q2.v[2].uv.u = 1.0f;
    q2.v[2].uv.v = 1.0f;
    q2.v[3].uv.u = 0.0f;
    q2.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q2.hdr, 2);
    prim_set_flag_bits(&q1.hdr, 0x40000);
    prim_set_flag_bits(&q2.hdr, 0x40000);
    for (i = 0; i < 40; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            spin_ang = (i * 0x1850 + (i % 3) * 0x850) + spin_step;
            q1.color.r = 0x80;
            q1.color.g = 0x60;
            q1.color.b = 0x30;
            q1.color.a = s->alpha[i];
            math_world_to_view(&s->pos2[i], host->view, &dead.pos, &depth);
            center = dead.pos;
            glow_size = s->scale[i];
            dx = glow_size * math_sin(spin_ang - 0x2000);
            dy = glow_size * math_sin(spin_ang + 0x2000);
            q1.v[0].pos = center;
            q1.v[1].pos = center;
            q1.v[2].pos = center;
            q1.v[3].pos = center;
            q1.v[0].pos.x += dx;
            q1.v[0].pos.y += dy;
            q1.v[1].pos.x -= dy;
            q1.v[1].pos.y += dx;
            q1.v[2].pos.x -= dx;
            q1.v[2].pos.y -= dy;
            q1.v[3].pos.x += dy;
            q1.v[3].pos.y -= dx;
            gfx_submit(&q1.hdr, ot, (u32)(4.0f * (depth - s->scale[i])));
            if (i % 2 != 0) {
                q2.color.r = 8;
                q2.color.g = 0x10;
                q2.color.b = 0x10;
                q2.color.a = s->alpha[i];
                math_world_to_view(&s->pos3[i], host->view, &dead.pos, &depth);
                center2 = dead.pos;
                glow_size = s->scale[i];
                dx = glow_size * math_sin(spin_ang - 0x2000);
                dy = glow_size * math_sin(spin_ang + 0x2000);
                q2.v[0].pos = center2;
                q2.v[1].pos = center2;
                q2.v[2].pos = center2;
                q2.v[3].pos = center2;
                q2.v[0].pos.x += dx;
                q2.v[0].pos.y += dy;
                q2.v[1].pos.x -= dy;
                q2.v[1].pos.y += dx;
                q2.v[2].pos.x -= dx;
                q2.v[2].pos.y -= dy;
                q2.v[3].pos.x += dy;
                q2.v[3].pos.y -= dx;
                gfx_submit(&q2.hdr, ot, (u32)(4.0f * (depth - s->scale[i])));
            }
        }
    }
}
