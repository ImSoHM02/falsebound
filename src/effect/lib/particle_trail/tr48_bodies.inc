/* The step, place and draw bodies of the 48-particle trail (include/effect/lib/fxparticle_trail.h); every name is #defined to the
 * module's own symbol before the include. */
static void fx_tr48_step(FxTr48Work* w, int cmd, FxTr48Fx* fx)
{
    FxTr48Scratch scratch;
    int i;
    int done;
    int j;
    int result;

    gfx_get_ot();
    fx->end = w->b0;
    result = 0;
    fx_tr48_trail_place(w, fx, &scratch);
    fx_tr48_rings_place(w, fx, &scratch);
    fx_tr48_sparks_place(w, fx, &scratch);
    fx_tr48_trail_draw(w, fx, &scratch);
    fx_tr48_rings_draw(w, fx, &scratch);
    fx_tr48_sparks_draw(w, fx, &scratch);
    done = 0;
    for (i = 0; i < FX_TR48_N; i++) {
        if (0xFFFF <= fx->progress && fx->prog[i] < 0) {
            fx->prog[i] = 0x4000;
        } else {
            fx->prog[i] = fx->prog[i] + fx->speed;
        }
        if (fx->prog[i] >= 0x4000) {
            if (fx->state[i] == 0) {
                fx->state[i] = 1;
            }
            if (fx->ring_state[i] == 0) {
                fx->ring_state[i] = 1;
            }
            if (fx->spark_state[i] == 0) {
                fx->spark_state[i] = 1;
            }
            if (fx->progress < 0xFFFF) {
                fx->prog[i] = fx->prog[i] - 0x4000;
                fx->target[i] = fx->joint[FX_MOD(i, fx->joint_count)];
            } else {
                fx->state[i] = 0xA;
                done++;
                fx->prog[i] = 0x4000;
            }
        }
        if (fx->state[i] == 1 || fx->state[i] == 0xA) {
            fx->state[i]++;
            fx->origin[i] = scratch.trail[i][0];
        }
    }
    if (done >= FX_TR48_N) {
        result = 1;
    }
    done = 0;
    for (i = 0; i < FX_TR48_N; i++) {
        if (fx->ring_state[i] == 1) {
            w->running = 1;
            for (j = 0; j < 8; j++) {
                if (0xFFFF <= fx->progress && fx->ring_prog[i][j] < 0) {
                    fx->ring_prog[i][j] = 0x4000;
                } else {
                    fx->ring_prog[i][j] += fx->ring_accel * fx->time + fx->ring_speed;
                }
                if (fx->ring_prog[i][j] >= 0x4000) {
                    fx->ring_prog[i][j] = 0x4000;
                    if (j + 1 == 8) {
                        if (fx->state[i] != 0xB) {
                            int k;

                            fx->ring_state[i] = 0;
                            for (k = 0; k < 8; k++) {
                                fx->ring_prog[i][k] = 0;
                            }
                        } else {
                            fx->ring_state[i] = 2;
                        }
                    }
                }
            }
        }
        if (fx->ring_state[i] == 2) {
            done++;
        }
    }
    if (done >= FX_TR48_N) {
        result++;
        w->running = 0;
    }
    done = 0;
    for (i = 0; i < FX_TR48_N; i++) {
        if (fx->spark_state[i] == 1) {
            for (j = 0; j < 16; j++) {
                if (0xFFFF <= fx->progress && fx->spark_prog[i][j] < 0) {
                    fx->spark_prog[i][j] = 0x4000;
                } else {
                    fx->spark_prog[i][j] += fx->spark_accel * fx->time + fx->spark_speed;
                }
                if (fx->spark_prog[i][j] >= 0x4000) {
                    fx->spark_prog[i][j] = 0x4000;
                    if (j + 1 == 16) {
                        if (fx->state[i] != 0xB) {
                            int k;

                            fx->spark_state[i] = 0;
                            for (k = 0; k < 16; k++) {
                                fx->spark_prog[i][k] = 0;
                            }
                        } else {
                            fx->spark_state[i] = 2;
                        }
                    }
                }
            }
        }
        if (fx->spark_state[i] == 2) {
            done++;
        }
    }
    if (done >= FX_TR48_N) {
        result++;
    }
    fx->time = fx->time + 1;
    if (result == 3) {
        fx->progress = 0x10000;
        w->running = 0;
    }
}

static void fx_tr48_trail_place(FxTr48Work* w, FxTr48Fx* fx, FxTr48Scratch* s)
{
    int p;
    int i;
    s32 elev_seed = 0x5863;
    s32 turn_seed = 0x2356;
    int pt_prog;
    int k;
    Vec pt;
    Vec span;

    for (i = 0; i < FX_TR48_N; i++) {
        p = fx->prog[i];

        if (p >= 0x4000) {
            p = 0x4000;
        } else if (p <= 0) {
            p = 0;
            fx->target[i] = fx->joint[FX_MOD(i, fx->joint_count)];
        }
        pt_prog = p;
        for (k = 0; k < 2; k++) {
            f32 pt_y;
            f32 pt_xz;

            if (pt_prog > 0x4000) {
                pt_prog = 0x4000;
            } else if (pt_prog <= 0) {
                pt_prog = 0;
            }
            pt_y = fx->radius * math_sin(elev_seed + 0x4000);
            pt_xz = fx->radius * math_sin(elev_seed);
            pt.x = pt_xz * math_sin(turn_seed);
            pt.y = pt_y;
            pt.z = pt_xz * math_sin(turn_seed + 0x4000);
            PSVECAdd(&fx->end, &pt, &pt);
            PSVECSubtract(&pt, &fx->target[i], &span);
            s->trail[i][k].x = span.x * pt_prog / 16384.0f;
            s->trail[i][k].y = span.y * pt_prog / 16384.0f;
            s->trail[i][k].z = span.z * pt_prog / 16384.0f;
            PSVECAdd(&fx->target[i], &s->trail[i][k], &s->trail[i][k]);
            pt_prog -= fx->step;
        }
        if (p < 0x3000) {
            s->trail_alpha[i] = fx->color[3];
        } else {
            s->trail_alpha[i] = fx->color[3] * (0x4000 - p) / 4096;
        }
        s->trail_alpha[i] = fx->color[3];
        elev_seed += 0x2358;
        turn_seed += 0x5358;
    }
}

static void fx_tr48_trail_draw(FxTr48Work* w, FxTr48Fx* fx, FxTr48Scratch* s)
{
    FxTr48Line q;
    f32 depth;
    int i;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    GfxOT* ot = gfx_get_ot();

    q.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_LINE_STRIP;
    q.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X2;
    q.hdr.count_m1 = 1;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X2;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 0);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < FX_TR48_N; i++) {
        if (fx->prog[i] > 0 && fx->prog[i] < 0x4000) {
            cr = fx->color[0];
            cg = fx->color[1];
            cb = fx->color[2];
            ca = s->trail_alpha[i];
            q.c0.r = cr;
            q.c0.g = cg;
            q.c0.b = cb;
            q.c0.a = 0;
            q.c1.r = cr;
            q.c1.g = cg;
            q.c1.b = cb;
            q.c1.a = ca;
            math_prim_to_view(s->trail[i], w->view, &q.hdr, &depth);
            gfx_submit(&q.hdr, ot, 4.0f * depth);
        }
    }
}

static void fx_tr48_rings_place(FxTr48Work* w, FxTr48Fx* fx, FxTr48Scratch* s)
{
    int i;
    int j;
    s32 elev_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 size_seed = 0x5423;

    for (i = 0; i < FX_TR48_N; i++) {
        for (j = 0; j < 8; j++) {
            int p = fx->ring_prog[i][j];
            f32 radius;
            f32 pt_y;
            f32 pt_xz;

            if (p > 0x4000) {
                p = 0x4000;
            } else if (p <= 0) {
                p = 0;
            }
            radius = fx->ring_r0 * math_sin(p);
            pt_y = radius * math_sin(elev_seed + 0x4000);
            pt_xz = radius * math_sin(elev_seed);
            s->ring_scale[i][j] = math_sin(p) * (fx->ring_r2 + fx->ring_r1 * math_sin(size_seed));
            s->ring_pos[i][j].x = pt_xz * math_sin(turn_seed);
            s->ring_pos[i][j].y = pt_y;
            s->ring_pos[i][j].z = pt_xz * math_sin(turn_seed + 0x4000);
            PSVECAdd(&fx->origin[i], &s->ring_pos[i][j], &s->ring_pos[i][j]);
            if (p < 0x2000) {
                s->ring_alpha[i][j] = fx->ring_color[3];
            } else {
                s->ring_alpha[i][j] = fx->ring_color[3] * (0x4000 - p) / 0x2000;
            }
            size_seed += 0x5853;
            elev_seed += 0x2358;
            turn_seed += 0x5358;
        }
    }
}

static void fx_tr48_rings_draw(FxTr48Work* w, FxTr48Fx* fx, FxTr48Scratch* s)
{
    GfxOT* ot = gfx_get_ot();
    FxTr48Quad q;
    FxPrim1 pt;
    Vec pt_view;
    f32 depth;
    int i;
    int j;
    int spin = fx->ring_spin * fx->time;

    pt.hdr.flags = GFX_PRIM_POINTS;
    pt.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    pt.hdr.count_m1 = 0;
    pt.hdr.tex_layers = 0;
    pt.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    pt.hdr.next = NULL;
    prim_set_mtx(&pt.hdr, 1);
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, fx->tex[0], 0);
    q.uv0.u = 0.0f;
    q.uv0.v = 0.0f;
    q.uv1.u = 1.0f;
    q.uv1.v = 0.0f;
    q.uv2.u = 1.0f;
    q.uv2.v = 1.0f;
    q.uv3.u = 0.0f;
    q.uv3.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < FX_TR48_N; i++) {
        for (j = 0; j < 8; j++) {
            if (fx->ring_prog[i][j] > 0 && fx->ring_prog[i][j] < 0x4000) {
                int ang;
                f32 size;
                f32 off_b;
                f32 off_a;
                u8 cr;
                u8 cg;
                u8 cb;
                u8 ca;

                ang = j * 0x1850 + (j % 3) * 0x850 + spin;
                cr = fx->ring_color[0];
                cg = fx->ring_color[1];
                cb = fx->ring_color[2];
                ca = s->ring_alpha[i][j];
                q.color.r = cr;
                q.color.g = cg;
                q.color.b = cb;
                q.color.a = ca;
                math_world_to_view(&s->ring_pos[i][j], w->view, &pt.pos, &depth);
                pt_view = pt.pos;
                size = s->ring_scale[i][j];
                off_a = size * math_sin(ang - 0x2000);
                off_b = size * math_sin(ang + 0x2000);
                q.p0 = pt_view;
                q.p1 = pt_view;
                q.p2 = pt_view;
                q.p3 = pt_view;
                q.p0.x += off_a;
                q.p0.y += off_b;
                q.p1.x -= off_b;
                q.p1.y += off_a;
                q.p2.x -= off_a;
                q.p2.y -= off_b;
                q.p3.x += off_b;
                q.p3.y -= off_a;
                gfx_submit(&q.hdr, ot, 4.0f * depth);
            }
        }
    }
}

static void fx_tr48_sparks_place(FxTr48Work* w, FxTr48Fx* fx, FxTr48Scratch* s)
{
    int i;
    int j;
    int k;
    int p;
    int pt_prog;
    s32 elev_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 size_seed = 0x5423;

    for (i = 0; i < FX_TR48_N; i++) {
        for (j = 0; j < 16; j++) {
            p = fx->spark_prog[i][j];
            if (p > 0x4000) {
                p = 0x4000;
            } else if (p <= 0) {
                p = 0;
            }
            pt_prog = p;
            for (k = 0; k < 2; k++) {
                f32 radius;
                f32 pt_y;
                f32 pt_xz;

                radius = fx->spark_r0 * math_sin(pt_prog);
                pt_y = radius * math_sin(elev_seed + 0x4000);
                pt_xz = radius * math_sin(elev_seed);
                s->spark_scale[i][j] = math_sin(pt_prog) * (fx->spark_r2 + fx->spark_r1 * math_sin(size_seed));
                s->spark_pos[i][j][k].x = pt_xz * math_sin(turn_seed);
                s->spark_pos[i][j][k].y = pt_y;
                s->spark_pos[i][j][k].z = pt_xz * math_sin(turn_seed + 0x4000);
                PSVECAdd(&fx->origin[i], &s->spark_pos[i][j][k], &s->spark_pos[i][j][k]);
                if (p < 0x2000) {
                    s->spark_alpha[i][j] = fx->spark_color[3];
                } else {
                    s->spark_alpha[i][j] = fx->spark_color[3] * (0x4000 - p) / 0x2000;
                }
                pt_prog -= fx->spark_step;
            }
            size_seed += 0x5853;
            elev_seed += 0x2358;
            turn_seed += 0x5358;
        }
    }
}

static void fx_tr48_sparks_draw(FxTr48Work* w, FxTr48Fx* fx, FxTr48Scratch* s)
{
    GfxOT* ot = gfx_get_ot();
    FxPrim1 pt;
    FxTr48Quad q;
    FxTr48Line line;
    Vec pt_view;
    f32 depth;
    f32 v_bot;
    f32 u_right;
    f32 v_top;
    f32 u_left;
    int i;
    int j;
    int spin = fx->spark_spin * fx->time;

    pt.hdr.flags = GFX_PRIM_POINTS;
    pt.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    pt.hdr.count_m1 = 0;
    pt.hdr.tex_layers = 0;
    pt.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    pt.hdr.next = NULL;
    prim_set_mtx(&pt.hdr, 1);
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    line.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_LINE_STRIP;
    line.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X2;
    line.hdr.count_m1 = 1;
    line.hdr.tex_layers = 0;
    line.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X2;
    line.hdr.next = NULL;
    prim_set_mtx(&line.hdr, 1);
    v_bot = (f32)(fx->tex_v0 + fx->tex_v1 - 1) / fx->tex_h;
    u_left = (f32)(fx->tex_u0 + 1) / fx->tex_w;
    u_right = (f32)(fx->tex_u0 + fx->tex_u1 - 1) / fx->tex_w;
    v_top = (f32)(fx->tex_v0 + 1) / fx->tex_h;
    prim_set_tex_keep_mode(&q.hdr, fx->tex[1], 0);
    q.uv0.u = u_left;
    q.uv0.v = v_top;
    q.uv1.u = u_right;
    q.uv1.v = v_top;
    q.uv2.u = u_right;
    q.uv2.v = v_bot;
    q.uv3.u = u_left;
    q.uv3.v = v_bot;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_blend_mode(&line.hdr, 0);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_blend_mode(&line.hdr, 0);
    for (i = 0; i < FX_TR48_N; i++) {
        for (j = 0; j < 16; j++) {
            if (fx->spark_prog[i][j] > 0 && fx->spark_prog[i][j] < 0x4000) {
                int ang;
                f32 off_b;
                f32 off_a;
                u8 cr;
                u8 cg;
                u8 cb;
                u8 ca;

                ang = j * 0x1850 + (j % 3) * 0x850 + spin;
                cr = fx->spark_color[0];
                cg = fx->spark_color[1];
                cb = fx->spark_color[2];
                ca = s->spark_alpha[i][j];
                q.color.r = cr;
                q.color.g = cg;
                q.color.b = cb;
                q.color.a = ca;
                math_world_to_view(&s->spark_pos[i][j][0], w->view, &pt.pos, &depth);
                pt_view = pt.pos;
                /* u_left is reused for the spark size */
                u_left = s->spark_scale[i][j];
                off_a = u_left * math_sin(ang - 0x2000);
                off_b = u_left * math_sin(ang + 0x2000);
                q.p0 = pt_view;
                q.p1 = pt_view;
                q.p2 = pt_view;
                q.p3 = pt_view;
                q.p0.x += off_a;
                q.p0.y += off_b;
                q.p1.x -= off_b;
                q.p1.y += off_a;
                q.p2.x -= off_a;
                q.p2.y -= off_b;
                q.p3.x += off_b;
                q.p3.y -= off_a;
                gfx_submit(&q.hdr, ot, 4.0f * depth);
                cr = fx->spark_color[0];
                cg = fx->spark_color[1];
                cb = fx->spark_color[2];
                ca = s->spark_alpha[i][j];
                line.c0.r = cr;
                line.c0.g = cg;
                line.c0.b = cb;
                line.c0.a = ca;
                line.c1.r = cr;
                line.c1.g = cg;
                line.c1.b = cb;
                line.c1.a = 0;
                math_prim_to_view(s->spark_pos[i][j], w->view, &line.hdr, &depth);
                gfx_submit(&line.hdr, ot, 4.0f * depth);
            }
        }
    }
}
