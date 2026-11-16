/*
 * One frame of the 256-mote whirl of the b015 family (b015, b036, b136, z039): points the effect's transform
 * along the line between two points (the source and the destination, or the host's two later points once the
 * `flag` is set), builds the matrix the draws use, places and draws the motes on a scratch area on the stack and
 * advances every mote's progress by rate + tick * step. A mote that passes the end (0x4000) restarts at the
 * source and counts a lap while the effect runs (mode below 0xFFFF) and otherwise stops there and counts as
 * done. With all 256 done the effect is over (mode 0x10000).
 */
struct FxPartDrawR1Host;
struct FxPartDrawR1Work;
static void fx_part_draw_r1(struct FxPartDrawR1Host* host, struct FxPartDrawR1Work* w, FxPartScratch* s);

static inline void fx_motes256_aim(FxWaveCtl* ctl, Vec* from, Vec* to)
{
    Vec d;
    f32 len;

    PSVECSubtract(to, from, &d);
    len = fx_sqrtf(d.x * d.x + d.z * d.z);
    ctl->rx = (s32)(32768.0f * fx_atan2(len, d.y) / 3.1415927f);
    ctl->ry = (s32)(32768.0f * fx_atan2(d.x, d.z) / 3.1415927f);
    ctl->rz = 0;
}

static void fx_motes256_step(FxWaveCtl* ctl, s32 unused, FxMotes256bWork* w)
{
    FxMotes256bScratch scratch;
    Vec to;
    Vec from;
    Vec to2;
    Vec from2;
    s32 i;
    s32 finished;

    finished = 0;
    w->center = ctl->src;
    if (w->flag == 0) {
        ctl->pos = ctl->src;
        from = ctl->pos;
        to = ctl->dst;
        fx_motes256_aim(ctl, &from, &to);
    } else {
        ctl->pos = ctl->src;
        from2 = ctl->v8c;
        to2 = ctl->v14c;
        fx_motes256_aim(ctl, &from2, &to2);
    }
    fx_beam_mtx(ctl);
    fx_motes256b_place((FxMotes256bHost*)ctl, w, &scratch);
    fx_part_draw_r1((struct FxPartDrawR1Host*)ctl, (struct FxPartDrawR1Work*)w, (FxPartScratch*)&scratch);
    for (i = 0; i < 256; i++) {
        if (0xFFFF <= w->mode && w->prog[i] < 0) {
            w->prog[i] = 0x4000;
        } else {
            w->prog[i] += w->tick * w->tick_step + w->rate;
        }
        if (w->prog[i] > 0x4000) {
            w->start[i] = ctl->src;
            if (w->mode < 0xFFFF) {
                w->prog[i] -= 0x4000;
                w->lap[i] += 1;
            } else {
                finished++;
                w->prog[i] = 0x4000;
            }
        }
    }
    if (finished == 256) {
        w->mode = 0x10000;
    }
    w->tick++;
}
