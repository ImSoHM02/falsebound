/*
 * One frame of b125's second part (fn_127_4494): follows the controller's dst point, sorts the whole part at the
 * source point's depth when that is nearer than dst (else at 0) between two gfx_queue_tex_capture(3, ...) brackets,
 * places and draws the sparks and, from stage 5 on, the sphere, rays, shell and model shells, then advances: the
 * sparks' boost falls. A spark that passes the end stays there in stage 1, restarts at the source in stages 0 and 2,
 * and stays from stage 3 on. From stage 5 the shell grows, its fade holds (falls from 0xFFFF), the sphere spreads (and
 * pulls back from 0xFFFF), and the model shells restart at dst until 0xFFFF. Its own end counter only reaches 1, so the
 * part never sets stage 0x10000 itself: the effect ends through the chain part.
 */
static void fx_ch125_step(FxWaveCtl* ctl, s32 unused, FxCh125Work* w)
{
    FxCh125Scratch sc;
    FxPrim1 dead; /* the projected points go into its vertex */
    f32 end_depth[2];
    GfxOT* ot;
    s32 fin;
    s32 n;
    s32 i;

    ot = gfx_get_ot();
    fin = 0;
    w->center = ctl->dst;
    w->start = ctl->dst;
    w->spark_org = ctl->dst;
    w->dst = ctl->dst;
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    math_world_to_view(&ctl->src, ctl->view, &dead.pos, &end_depth[0]);
    math_world_to_view(&ctl->dst, ctl->view, &dead.pos, &end_depth[1]);
    if (end_depth[0] < end_depth[1]) {
        w->depth = end_depth[0];
    } else {
        w->depth = 0.0f;
    }
    sc.origin.x = w->spark_org.x;
    sc.origin.y = w->spark_org.y;
    sc.origin.z = w->spark_org.z;
    gfx_queue_tex_capture(3, ot, -1);
    fx_ch125_sparks_place(ctl, w, &sc);
    if (w->stage >= 5) {
        fx_sphere32_place(ctl, (struct FxSphere32Work*)w, (struct FxSphere32Scratch*)&sc);
        fx_ch125_mb_place(ctl, w, &sc);
        fx_model8_mtx_r4((struct FxModel8MtxR4Ctl*)ctl, (struct FxModel8MtxR4Work*)w, (struct FxModel8MtxR4Scratch*)&sc);
    }
    fx_ch125_sparks_draw(ctl, w, &sc);
    if (w->stage >= 5) {
        fx_ch125_rays_draw(ctl, w, &sc);
        fx_ch125_shell_draw(ctl, w, &sc);
        fx_model8_draw_r2(ctl, (struct FxModel8DrawR2Work*)w, (struct FxModel8DrawR2Scratch*)&sc);
    }
    gfx_queue_tex_capture(3, ot, (u32)(4.0f * w->depth));
    if (w->stage >= 0) {
        w->boost -= w->boost_rate;
        if (w->boost < 0) {
            w->boost = 0;
        }
    }
    if (w->stage >= 0) {
        for (i = 0; i < 100; i++) {
            w->sprog[i] += w->srate;
            if (w->sprog[i] >= 0x4000) {
                if (w->stage == 1) {
                    w->sprog[i] = 0x4000;
                } else if (w->stage < 3) {
                    w->sprog[i] -= 0x4000;
                    w->spos[i] = ctl->src;
                } else {
                    w->sprog[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 5) {
        if (w->stage < FX_STAGE_END) {
            w->grow += w->grow_rate;
            if (w->grow_max <= w->grow) {
                w->grow = w->grow_max;
            }
        }
        if (w->stage < FX_STAGE_END) {
            w->fade = 0x4000;
        } else {
            w->fade -= w->fade_rate;
            if (w->fade <= 0) {
                w->fade = 0;
            }
        }
    }
    if (w->stage >= 5) {
        if (w->stage < FX_STAGE_END) {
            w->left += 0x1000;
            if (w->left >= 0x4000) {
                w->left = 0x4000;
            }
            w->sphere_prog += w->sphere_rate;
            if (w->sphere_prog > 0x4000) {
                w->sphere_prog = 0x4000;
                w->sphere_done = 1;
            }
        } else {
            w->sphere_prog = 0x4000;
            w->left -= 0x500;
            if (w->left < 0) {
                w->left = 0;
            }
        }
    }
    n = 0;
    if (w->stage >= 5) {
        for (i = 0; i < 8; i++) {
            w->mprog[i] += w->mrate;
            if (w->mprog[i] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->mprog[i] -= 0x4000;
                    w->morg[i] = ctl->dst;
                } else {
                    n++;
                    w->mprog[i] = 0x4000;
                }
            }
        }
        if (n == 8) {
            fin = 1;
        }
    }
    w->frame++;
    if (fin == 2) {
        w->stage = FX_STAGE_DONE;
    }
}
