/*
 * One frame of part A of the spray effects (b004 family): places and draws the 128 big motes and the 48 small
 * ones on a scratch area on the stack, lights the scene (the light fades in over the first stages, stays up and
 * fades out when the effect closes) and advances the state. The small motes restart at the source until stage
 * 0xFFFE (from stage 2 on a restarted mote is of the second kind); the big ones move by a rate plus a sine of
 * their number, restart at the source and target, and raise the controller's `running` flag while one is in the
 * last quarter of its flight. At stage 0xFFFF both groups run out; with both done the stage is 0x10000.
 */
struct FxMotes128Host;
struct FxMotes128Work;
struct FxMotes128Scratch;
struct FxMotes48Host;
struct FxMotes48Work;
struct FxMotes48Scratch;
static void fx_motes128_place(struct FxMotes128Host* host, struct FxMotes128Work* w, struct FxMotes128Scratch* s);
static void fx_motes48_place(struct FxMotes48Host* host, struct FxMotes48Work* w, struct FxMotes48Scratch* s);
static void fx_spray_a_draw(FxWaveHost230* host, FxSprayA* w, FxSprayScratchA* s);
static void fx_spray_a_draw48(FxWaveHost230* host, FxSprayA* w, FxSprayScratchA* s);

static void fx_spray_a_update(FxWaveCtl* ctl, s32 unused, FxSprayA* w)
{
    FxSprayScratchA sc;
    s32 i;
    s32 ang;
    s32 q;
    s32 fin48;
    s32 fin128;
    s32 done;
    s32 glow;

    fn_800A1998();
    fin48 = 0;
    done = 0;
    glow = 0;
    if (w->stage <= 2 && w->k48 < 0.0f) {
        w->k48 = ctl->src.y;
        if (w->stage == 2) {
            w->stage = 3;
        }
    }
    sc.k = 15.0f;
    fx_motes128_place((struct FxMotes128Host*)ctl, (struct FxMotes128Work*)w, (struct FxMotes128Scratch*)&sc);
    fx_motes48_place((struct FxMotes48Host*)ctl, (struct FxMotes48Work*)w, (struct FxMotes48Scratch*)&sc);
    fx_spray_a_draw((FxWaveHost230*)ctl, w, &sc);
    fx_spray_a_draw48((FxWaveHost230*)ctl, w, &sc);
    if (w->stage < 0x10000) {
        HSD_LightPointDesc desc = { 0.99f, 3.5f, 2 };
        GXColor col;

        w->light_pos = ctl->src;
        if (w->stage <= 1) {
            if (w->light_lv < 0x1000) {
                w->light_lv += 0x200;
                if (w->light_lv > 0x1000) {
                    w->light_lv = 0x1000;
                }
            }
        } else if (w->stage < 0xFFFF) {
            if (w->light_lv < 0x4000) {
                w->light_lv += 0x200;
                if (w->light_lv > 0x4000) {
                    w->light_lv = 0x4000;
                }
            }
        } else {
            if (w->light_lv > 0) {
                w->light_lv -= 0x200;
                if (w->light_lv < 0) {
                    w->light_lv = 0;
                }
            }
        }
        col.r = (w->lcol[0] * w->light_lv) / 16384;
        col.g = (w->lcol[1] * w->light_lv) / 16384;
        col.a = 0xFF;
        col.b = (w->lcol[2] * w->light_lv) / 16384;
        fn_800A46E4(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        fn_800A3740(w->light_slot);
    }
    for (i = 0; i < 48; i++) {
        if (w->stage >= 2 && w->prog48[i] < 0) {
            w->kind[i] = 1;
        }
        if (w->stage > 0xFFFE && w->prog48[i] < 0) {
            w->prog48[i] = 0x4000;
        }
        w->prog48[i] += w->rate48;
        if (w->prog48[i] >= 0x4000) {
            if (w->stage < 0xFFFE) {
                w->prog48[i] -= 0x4000;
                w->start48[i] = ctl->src;
                if (w->stage >= 2) {
                    w->kind[i] = 1;
                }
            } else {
                fin48++;
                w->prog48[i] = 0x4000;
            }
        }
    }
    if (fin48 == 0x30) {
        done = 1;
    }
    fin128 = 0;
    if (w->stage >= 2) {
        ang = 0;
        for (i = 0; i < 128; i++) {
            q = w->prog[i];
            if (q >= 0x3000 && q < 0x4000) {
                glow = 1;
                if (w->stage < 3) {
                    w->stage = 4;
                }
            }
            if (w->stage >= 0xFFFF && w->prog[i] < 0) {
                w->prog[i] = 0x4000;
            } else {
                w->prog[i] = (f32)w->prog[i] + ((f32)w->rate + (f32)w->rate_sin * fn_800A99F4(ang));
            }
            if (w->prog[i] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->prog[i] -= 0x4000;
                    w->start[i] = ctl->src;
                    w->end[i] = ctl->dst;
                } else {
                    fin128++;
                    w->prog[i] = 0x4000;
                }
            }
            ang += 0x3565;
        }
    }
    if (fin128 == 0x80) {
        done++;
    }
    w->frame++;
    if (glow != 0) {
        ctl->running = 1;
    }
    if (done == 2) {
        w->stage = 0x10000;
        ctl->running = 0;
    }
}
