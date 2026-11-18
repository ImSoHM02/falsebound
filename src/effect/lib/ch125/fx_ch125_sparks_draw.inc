/*
 * Draws the 100 sparks of b125's second part (fn_127_613C; fx_swarm40_draw_r1 with 100 sparks): tex[2] squares in
 * the colour scol with the spark's alpha, and on odd sparks a second square at the second point, 1.5 times larger, in
 * a fixed orange (0xFF, 0x40, 0x20) with tex[1] (blend 1) while the stage is below 500, else tex[2] (blend 2).
 */
static void fx_ch125_sparks_draw(FxWaveCtl* host, FxCh125Work* w, FxCh125Scratch* s)
{
    FxQuad1C spark_q;
    FxQuad1C glow_q;
    FxPrim1 dead; /* the projected points go into its vertex */
    GfxOT* ot;
    Vec spark_view;
    Vec glow_view;
    f32 depth;
    f32 dy;
    f32 size;
    f32 dx;
    s32 i;
    s32 spin_angle;
    s32 spin;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    spin = w->draw_spin * w->frame;
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    spark_q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    spark_q.hdr.count_m1 = 3;
    spark_q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    spark_q.hdr.tex_layers = 0;
    spark_q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    spark_q.hdr.next = NULL;
    prim_set_mtx(&spark_q.hdr, 1);
    glow_q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    glow_q.hdr.count_m1 = 3;
    glow_q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    glow_q.hdr.tex_layers = 0;
    glow_q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    glow_q.hdr.next = NULL;
    prim_set_mtx(&glow_q.hdr, 1);
    prim_set_tex_keep_mode(&spark_q.hdr, w->tex[2], 0);
    spark_q.v[0].uv.u = 0.0f;
    spark_q.v[0].uv.v = 0.0f;
    spark_q.v[1].uv.u = 1.0f;
    spark_q.v[1].uv.v = 0.0f;
    spark_q.v[2].uv.u = 1.0f;
    spark_q.v[2].uv.v = 1.0f;
    spark_q.v[3].uv.u = 0.0f;
    spark_q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&spark_q.hdr, 1);
    if (w->stage < 0x1F4) {
        prim_set_tex_keep_mode(&glow_q.hdr, w->tex[1], 0);
        glow_q.v[0].uv.u = 0.0f;
        glow_q.v[0].uv.v = 0.0f;
        glow_q.v[1].uv.u = 1.0f;
        glow_q.v[1].uv.v = 0.0f;
        glow_q.v[2].uv.u = 1.0f;
        glow_q.v[2].uv.v = 1.0f;
        glow_q.v[3].uv.u = 0.0f;
        glow_q.v[3].uv.v = 1.0f;
        prim_set_blend_mode(&glow_q.hdr, 1);
    } else {
        prim_set_tex_keep_mode(&glow_q.hdr, w->tex[2], 0);
        glow_q.v[0].uv.u = 0.0f;
        glow_q.v[0].uv.v = 0.0f;
        glow_q.v[1].uv.u = 1.0f;
        glow_q.v[1].uv.v = 0.0f;
        glow_q.v[2].uv.u = 1.0f;
        glow_q.v[2].uv.v = 1.0f;
        glow_q.v[3].uv.u = 0.0f;
        glow_q.v[3].uv.v = 1.0f;
        prim_set_blend_mode(&glow_q.hdr, 2);
    }
    prim_set_flag_bits(&spark_q.hdr, 0x40000);
    prim_set_flag_bits(&glow_q.hdr, 0x40000);
    for (i = 0; i < 100; i++) {
        if (w->sprog[i] > 0 && w->sprog[i] < 0x4000) {
            spin_angle = (i * 0x1850 + (i % 3) * 0x850) + spin;
            cr = w->scol[0];
            cg = w->scol[1];
            cb = w->scol[2];
            ca = s->salpha[i];
            spark_q.color.r = cr;
            spark_q.color.g = cg;
            spark_q.color.b = cb;
            spark_q.color.a = ca;
            math_world_to_view(&s->spos[i], host->view, &dead.pos, &depth);
            spark_view = dead.pos;
            size = s->sscale[i];
            dx = size * math_sin(spin_angle - 0x2000);
            dy = size * math_sin(spin_angle + 0x2000);
            spark_q.v[0].pos = spark_view;
            spark_q.v[1].pos = spark_view;
            spark_q.v[2].pos = spark_view;
            spark_q.v[3].pos = spark_view;
            spark_q.v[0].pos.x += dx;
            spark_q.v[0].pos.y += dy;
            spark_q.v[1].pos.x -= dy;
            spark_q.v[1].pos.y += dx;
            spark_q.v[2].pos.x -= dx;
            spark_q.v[2].pos.y -= dy;
            spark_q.v[3].pos.x += dy;
            spark_q.v[3].pos.y -= dx;
            gfx_submit(&spark_q.hdr, ot, (u32)(4.0f * (depth - s->sscale[i])));
            if (i % 2 != 0) {
                cr = 0xFF;
                cg = 0x40;
                cb = 0x20;
                glow_q.color.r = cr;
                glow_q.color.g = cg;
                glow_q.color.b = cb;
                glow_q.color.a = ca;
                math_world_to_view(&s->spos2[i], host->view, &dead.pos, &depth);
                glow_view = dead.pos;
                size = 1.5f * s->sscale[i];
                dx = size * math_sin(spin_angle - 0x2000);
                dy = size * math_sin(spin_angle + 0x2000);
                glow_q.v[0].pos = glow_view;
                glow_q.v[1].pos = glow_view;
                glow_q.v[2].pos = glow_view;
                glow_q.v[3].pos = glow_view;
                glow_q.v[0].pos.x += dx;
                glow_q.v[0].pos.y += dy;
                glow_q.v[1].pos.x -= dy;
                glow_q.v[1].pos.y += dx;
                glow_q.v[2].pos.x -= dx;
                glow_q.v[2].pos.y -= dy;
                glow_q.v[3].pos.x += dy;
                glow_q.v[3].pos.y -= dx;
                gfx_submit(&glow_q.hdr, ot, (u32)(4.0f * (depth - s->sscale[i])));
            }
        }
    }
}
