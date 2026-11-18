/* Effect module b152 (effect/effect.h, docs/effect-lib.md). Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x5E4 */

/*
 * The rainbow rite of b152 (bodies local to the module, like b085): a variant of the rite family
 * (src/effect/lib/rite) whose rings, bands, columns and helices take one of eight colours per
 * segment from a hue table filled at the start, with sixteen columns, a lattice of five rows round
 * the source and no light. B152Fx is the effect's work area (+0x30C of the controller, 0x330 bytes),
 * B152Scratch the per-frame scratch of fx_rite_update_b152 (the views of the shared callees
 * fx_rite_v_place_r1 and fx_funnel_lattice_r3 end inside it).
 */
typedef struct B152Fx {
    /* 0x000 */ GameTexBuf* tex0;
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ GameTexBuf* tex2;
    /* 0x00C */ u8 padc[0x14 - 0xC];
    /* 0x014 */ Vec center;
    /* 0x020 */ s32 frame;
    /* 0x024 */ s32 stage;          /* 4: columns spin, 5: open, 0xFFFD..0xFFFF: closing, 0x10000: done */
    /* 0x028 */ s32 autop;
    /* 0x02C */ Vec src;            /* end points, frozen once the effect closes */
    /* 0x038 */ Vec dst;
    /* 0x044 */ s32 fade;
    /* 0x048 */ u8 pad48[4];
    /* 0x04C */ f32 size;
    /* 0x050 */ s32 prog_u;
    /* 0x054 */ s32 rate_u;
    /* 0x058 */ f32 rmax_u;
    /* 0x05C */ f32 radius_u;
    /* 0x060 */ s16 su;
    /* 0x062 */ s16 sv;
    /* 0x064 */ s16 tw;
    /* 0x066 */ s16 th;
    /* 0x068 */ s16 du;
    /* 0x06A */ s16 dv;
    /* 0x06C */ u8 cu[4][8];        /* ring colours: r, g, b, a rows, one column per hue */
    /* 0x08C */ f32 wlmax;
    /* 0x090 */ f32 wl;
    /* 0x094 */ f32 kl;
    /* 0x098 */ s16 s98[6];
    /* 0x0A4 */ u8 cl[8][8];
    /* 0x0E4 */ Vec org[2];         /* band origins (fx_rite_b_place_b152) */
    /* 0x0FC */ f32 ra[2];
    /* 0x104 */ f32 rb[2];
    /* 0x10C */ f32 ra_max;
    /* 0x110 */ f32 rb_max;
    /* 0x114 */ u8 cb1[3][8];
    /* 0x12C */ u8 cb1a;
    /* 0x12D */ u8 cb1_max;
    /* 0x12E */ u8 cb2[3][8];
    /* 0x146 */ u8 cb2a;
    /* 0x147 */ u8 cb2_max;
    /* 0x148 */ s32 ph;
    /* 0x14C */ f32 amp;
    /* 0x150 */ s32 prog_b;
    /* 0x154 */ s32 wc8;
    /* 0x158 */ s32 rate_b;
    /* 0x15C */ s32 prog_v[16];
    /* 0x19C */ s32 rate_v;
    /* 0x1A0 */ f32 rad_v0;
    /* 0x1A4 */ f32 rad_v[16];
    /* 0x1E4 */ f32 dvmax0;
    /* 0x1E8 */ f32 dvmax1;
    /* 0x1EC */ f32 dv0;
    /* 0x1F0 */ f32 dv1;
    /* 0x1F4 */ u8 cv1[3][8];
    /* 0x20C */ u8 cv1a;
    /* 0x20D */ u8 cv1_max;
    /* 0x20E */ u8 cv2[3][8];
    /* 0x226 */ u8 cv2a;
    /* 0x227 */ u8 cv2_max;
    /* 0x228 */ s32 ph_v;
    /* 0x22C */ s32 w22c;
    /* 0x230 */ s32 w230;
    /* 0x234 */ s32 prog_w[2];
    /* 0x23C */ s32 rate_w;
    /* 0x240 */ s32 close_w[2];
    /* 0x248 */ s32 rate_close_w;
    /* 0x24C */ s16 flag_w[2];
    /* 0x250 */ s32 spin_w;
    /* 0x254 */ f32 rmax_w;
    /* 0x258 */ f32 wamax_w;
    /* 0x25C */ f32 wbmax_w;
    /* 0x260 */ f32 rad_w[2];
    /* 0x268 */ f32 wa_w[2];
    /* 0x270 */ f32 wb_w[2];
    /* 0x278 */ s16 s278[6];
    /* 0x284 */ u8 cw[6][8];        /* helix colours: A rgb, B rgb */
    /* 0x2B4 */ u8 amax_w;
    /* 0x2B5 */ u8 amax_w_max;
    /* 0x2B6 */ u8 pad2b6[2];
    /* 0x2B8 */ f32 kh0;
    /* 0x2BC */ f32 kh1;
    /* 0x2C0 */ u8 ch[6][8];        /* lattice colours: A rgb, B rgb */
    /* 0x2F0 */ u8 amax_h[8];
    /* 0x2F8 */ s32 ph_h;
    /* 0x2FC */ s32 prog_h[5];
    /* 0x310 */ s32 rate_h;
    /* 0x314 */ s32 light_lv;
    /* 0x318 */ s32 light_slot;
    /* 0x31C */ s32 light_flags;
    /* 0x320 */ u8 lr;
    /* 0x321 */ u8 lg;
    /* 0x322 */ u8 lb;
    /* 0x323 */ u8 pad323;
    /* 0x324 */ Vec light_pos;
} B152Fx;

typedef struct B152Scratch {
    /* 0x0000 */ Vec dir;
    /* 0x000C */ f32 len;
    /* 0x0010 */ u8 pad10[0x1C - 0x10];
    /* 0x001C */ Vec ring_u[9][9];
    /* 0x03E8 */ Vec line_l[9];
    /* 0x0454 */ Vec org_w[2];
    /* 0x046C */ Vec helix_w[2][64];
    /* 0x0A6C */ u8 alpha_w[2];
    /* 0x0A6E */ u8 pad0a6e[2];
    /* 0x0A70 */ f32 sin_b[2][2][17];
    /* 0x0B80 */ f32 cos_b[2][2][17];
    /* 0x0C90 */ Vec ring_v[16][6][17];
    /* 0x5910 */ Vec org_h[5];
    /* 0x594C */ f32 sin_h[5][2][25];
    /* 0x5D34 */ f32 cos_h[5][2][25];
    /* 0x611C */ u8 alpha_h[5];
    /* 0x6121 */ u8 pad6121[0x6124 - 0x6121];
} B152Scratch;

/* The hue of colour slot i: red, yellow, lime, green, cyan, violet, blue, magenta (one switch per table). */
#define B152_HUE(i, r, g, b) \
    switch (i) { \
    case 0: r = 0x80; g = 0; b = 0; break; \
    case 1: r = 0x80; g = 0x80; b = 0; break; \
    case 2: r = 0x40; g = 0x80; b = 0; break; \
    case 3: r = 0; g = 0x80; b = 0; break; \
    case 4: r = 0; g = 0x80; b = 0x80; break; \
    case 5: r = 0x40; g = 0x40; b = 0x80; break; \
    case 6: r = 0; g = 0; b = 0x80; break; \
    case 7: r = 0x80; g = 0; b = 0x80; break; \
    }

static void fx_rite_update_b152(FxWaveCtl* ctl, s32 unused, B152Fx* w);
static void fx_rite_u_place_b152(void* unused, B152Fx* w, B152Scratch* s);
static void fx_rite_u_draw_b152(FxWaveCtl* ctl, B152Fx* w, B152Scratch* s);
static void fx_rite_l_place_b152(void* unused, B152Fx* w, B152Scratch* s);
static void fx_rite_b_place_b152(void* unused, B152Fx* w, B152Scratch* s);
static void fx_rite_b_draw_b152(FxWaveCtl* ctl, B152Fx* w, B152Scratch* s);
static void fx_rite_v_draw_b152(FxWaveCtl* ctl, B152Fx* w, B152Scratch* s);
static void fx_rite_w_place_b152(void* unused, B152Fx* w, B152Scratch* s);
static void fx_rite_w_draw_b152(FxWaveCtl* ctl, B152Fx* w, B152Scratch* s);
static void fx_rite_h_draw_b152(FxWaveCtl* ctl, B152Fx* w, B152Scratch* s);

struct FxRiteVPlaceR1Work;
struct FxRiteVPlaceR1Scratch;
struct FxFunnelLatticeR3Work;
struct FxFunnelLatticeR3Scratch;
static void fx_rite_v_place_r1(void* unused, struct FxRiteVPlaceR1Work* w, struct FxRiteVPlaceR1Scratch* s);
static void fx_funnel_lattice_r3(void* unused, struct FxFunnelLatticeR3Work* w,
                                 struct FxFunnelLatticeR3Scratch* s);

/*
 * Start state (fx_rite_init_b152): loads three textures (5 when one is missing, else 0), resets the
 * controller's scale and fills the work area: rates and sizes of every part and the eight hues of each colour table.
 */
static s32 fx_rite_init_b152(FxWaveCtl* ctl, s32 unused, B152Fx* w)
{
    s32 ret;
    s32 i;
    int j;
    u8 cr;
    u8 cg;
    u8 cb;

    w->tex0 = (GameTexBuf*)asset_get_image(4, 0, 0x2A);
    w->tex = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex2 = (GameTexBuf*)asset_get_image(4, 0, 2);
    if (w->tex0 != NULL && w->tex != NULL && w->tex2 != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->frame = 0;
    w->stage = 0;
    w->autop = -1;
    w->size = 2.5f;
    w->fade = 0;
    w->prog_u = 0;
    w->rate_u = 0x800;
    w->rmax_u = 1.0f;
    w->radius_u = w->rmax_u;
    w->su = 1;
    w->sv = 0x10;
    w->tw = 0x40;
    w->th = 0x80;
    w->du = (w->tw / 8) * 2;
    w->dv = (w->th / 8) * 2;
    for (i = 0; i < 8; i++) {
        B152_HUE(i, cr, cg, cb)
        w->cu[0][i] = cr;
        w->cu[1][i] = cg;
        w->cu[2][i] = cb;
        w->cu[3][i] = 0x80;
    }
    w->wlmax = 4.0f;
    w->wl = w->wlmax;
    w->kl = 6.0f;
    w->s98[0] = 1;
    w->s98[1] = 0x10;
    w->s98[2] = 0x80;
    w->s98[3] = 0x80;
    w->s98[4] = 0;
    w->s98[5] = 0;
    for (i = 0; i < 8; i++) {
        B152_HUE(i, cr, cg, cb)
        w->cl[0][i] = cr;
        w->cl[1][i] = cg;
        w->cl[2][i] = cb;
        w->cl[3][i] = 0x80;
        w->cl[4][i] = 0x80;
        w->cl[5][i] = 0x80;
        w->cl[6][i] = 0x80;
        w->cl[7][i] = 0x80;
    }
    w->ra[0] = 0.0f;
    w->rb[0] = 0.0f;
    w->prog_b = 0;
    w->ra[1] = 0.0f;
    w->rb[1] = 0.0f;
    w->wc8 = 0;
    w->ra_max = 4.0f;
    w->rb_max = 8.0f;
    for (i = 0; i < 8; i++) {
        B152_HUE(i, cr, cg, cb)
        w->cb1[0][i] = 0xFF;
        w->cb1[1][i] = 0xFF;
        w->cb1[2][i] = 0xFF;
        w->cb1_max = 0xFF;
        w->cb1a = w->cb1_max;
        w->cb2[0][i] = cr;
        w->cb2[1][i] = cg;
        w->cb2[2][i] = cb;
        w->cb2_max = 0xFF;
        w->cb2a = w->cb2_max;
    }
    w->ph = 0x800;
    w->amp = 1.05f;
    w->rate_b = 0x200;
    w->rad_v0 = 2.0f;
    w->dvmax0 = 1.0f;
    w->dvmax1 = 2.0f;
    w->dv0 = w->dvmax0;
    w->dv1 = w->dvmax1;
    for (j = 0; j < 16; j++) {
        w->prog_v[j] = (j * -0x8000) / 16;
        w->rad_v[j] = w->rad_v0;
    }
    w->rate_v = 0x600;
    w->w230 = 0x500;
    for (i = 0; i < 8; i++) {
        B152_HUE(i, cr, cg, cb)
        w->cv1[0][i] = 0x80;
        w->cv1[1][i] = 0x80;
        w->cv1[2][i] = 0x80;
        w->cv1_max = 0x80;
        w->cv1a = w->cv1_max;
        w->cv2[0][i] = cr;
        w->cv2[1][i] = cg;
        w->cv2[2][i] = cb;
        w->cv2_max = 0x80;
        w->cv2a = w->cv1_max;
    }
    w->ph_v = 0;
    w->w22c = 0;
    w->rmax_w = 16.0f;
    w->wamax_w = 1.0f;
    w->wbmax_w = 1.0f;
    for (i = 0; i < 2; i++) {
        w->prog_w[i] = 0;
        w->close_w[i] = 0;
        w->flag_w[i] = 0;
        if (i == 0) {
            w->rad_w[i] = w->rmax_w;
            w->wa_w[i] = w->wamax_w;
            w->wb_w[i] = w->wbmax_w;
        } else {
            w->rad_w[i] = w->rmax_w * w->size;
            w->wa_w[i] = w->wamax_w * w->size;
            w->wb_w[i] = w->wbmax_w * w->size;
        }
    }
    for (i = 0; i < 8; i++) {
        B152_HUE(i, cr, cg, cb)
        w->cw[0][i] = 0x80;
        w->cw[1][i] = 0x80;
        w->cw[2][i] = 0x80;
        w->cw[3][i] = cr;
        w->cw[4][i] = cg;
        w->cw[5][i] = cb;
    }
    w->amax_w_max = 0x80;
    w->amax_w = w->amax_w_max;
    w->rate_w = 0x1000;
    w->rate_close_w = 0x400;
    w->spin_w = 0x200;
    w->s278[0] = 0x80;
    w->s278[1] = 0x80;
    w->s278[2] = 0;
    w->s278[3] = 0;
    w->s278[4] = 0x20;
    w->s278[5] = 0x20;
    for (i = 0; i < 5; i++) {
        w->prog_h[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        B152_HUE(i, cr, cg, cb)
        w->ch[0][i] = 0x80;
        w->ch[1][i] = 0x80;
        w->ch[2][i] = 0x80;
        w->ch[3][i] = cr;
        w->ch[4][i] = cg;
        w->ch[5][i] = cb;
        w->amax_h[i] = 0x80;
    }
    w->kh0 = 32.0f;
    w->kh1 = 8.0f;
    w->ph_h = 0x555;
    w->rate_h = 0x300;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lr = 0;
    w->lg = 0x40;
    w->lb = 0xFF;
    return ret;
}

/*
 * One frame (fx_rite_update_b152): the end points follow the controller until the effect closes, the
 * transform is built from them as in the rite, the parts are placed and drawn (the rings only while their size is
 * above 0 and their progress inside (0, 0x8000), the columns while their width is above 0), and the stages
 * advance: 0 grows the first band, 1 the first helix and the lattice, 4 the rings (to stage 5) and spins the
 * columns, 5 the second helix; 0xFFFD closes the first helix, 0xFFFE lets the rings and columns run out and 0xFFFF
 * fades the second band and helix. A fade of 0x4000 ends it (stage 0x10000).
 */
static void fx_rite_update_b152(FxWaveCtl* ctl, s32 unused, B152Fx* w)
{
    B152Scratch sc;
    B152Scratch* sc_ptr = &sc;
    Vec beam_b;
    Vec beam_a;
    s32 fade_c;
    s32 fade_t;
    s32 i;

    fade_c = w->fade;
    if (fade_c > 0x4000) {
        fade_c = 0x4000;
    }
    if (w->stage < FX_STAGE_END) {
        w->src = ctl->src;
        w->dst = ctl->dst;
    }
    ctl->pos = w->src;
    beam_a = w->src;
    beam_b = w->dst;
    fx_beam_aim(ctl, &beam_a, &beam_b);
    fx_beam_mtx(ctl);
    PSVECSubtract(&w->dst, &w->src, &sc_ptr->dir);
    sc_ptr->len = PSVECMag(&sc_ptr->dir);
    fx_rite_u_place_b152(ctl, w, &sc);
    fx_rite_l_place_b152(ctl, w, &sc);
    fx_rite_b_place_b152(ctl, w, &sc);
    fx_rite_v_place_r1(ctl, (struct FxRiteVPlaceR1Work*)w, (struct FxRiteVPlaceR1Scratch*)&sc);
    fx_rite_w_place_b152(ctl, w, &sc);
    fx_funnel_lattice_r3(ctl, (struct FxFunnelLatticeR3Work*)w, (struct FxFunnelLatticeR3Scratch*)&sc);
    if (0.0f < w->rmax_u && w->prog_u > 0 && w->prog_u < 0x8000) {
        fx_rite_u_draw_b152(ctl, w, &sc);
    }
    fx_rite_b_draw_b152(ctl, w, &sc);
    if (0.0f < w->dvmax1) {
        fx_rite_v_draw_b152(ctl, w, &sc);
    }
    fx_rite_w_draw_b152(ctl, w, &sc);
    fx_rite_h_draw_b152(ctl, w, &sc);
    if (w->stage >= 0) {
        if (w->stage < FX_STAGE_END) {
            w->ra[0] = (w->ra_max * (f32)w->prog_b) / 16384.0f;
            w->rb[0] = (w->rb_max * (f32)w->prog_b) / 16384.0f;
            w->prog_b += w->rate_b;
            if (w->prog_b >= 0x4000) {
                w->prog_b = 0x4000;
            }
        } else {
            w->ra[0] = 0.0f;
            w->rb[0] = 0.0f;
        }
    }
    if (w->stage >= 1) {
        if (w->stage < FX_STAGE_CLOSE_EARLY) {
            w->prog_w[0] += w->rate_w;
            if (w->prog_w[0] > 0x4000) {
                w->prog_w[0] = 0x4000;
            }
            sc_ptr->alpha_w[0] = w->amax_w;
        } else {
            w->close_w[0] += w->rate_close_w;
            if (w->close_w[0] >= 0x4000) {
                w->close_w[0] = 0x4000;
            }
            fade_t = 0x4000 - w->close_w[0];
            w->wa_w[0] = (w->wamax_w * (f32)fade_t) / 16384.0f;
            w->wb_w[0] = (w->wbmax_w * (f32)fade_t) / 16384.0f;
            sc_ptr->alpha_w[0] = (w->amax_w * fade_t) / 16384;
        }
    }
    if (w->stage >= 1) {
        w->prog_h[0] += w->rate_h;
        if (w->prog_h[0] > 0x4000) {
            w->prog_h[0] = 0x4000;
        }
    }
    if (w->stage >= 4) {
        if (w->stage < FX_STAGE_CLOSE) {
            w->prog_u += w->rate_u;
            if (w->prog_u >= 0x4000) {
                w->prog_u = 0x4000;
                if (w->stage < 5) {
                    w->stage = 5;
                }
            }
        } else {
            w->prog_u += w->rate_v;
            if (0x8000 <= w->prog_u) {
                w->prog_u = 0x8000;
            }
        }
    }
    if (w->stage >= 4) {
        for (i = 0; i < 16; i++) {
            w->prog_v[i] += w->rate_v;
            if (0x8000 <= w->prog_v[i]) {
                if (w->stage < FX_STAGE_CLOSE) {
                    w->prog_v[i] -= 0x8000;
                } else {
                    w->prog_v[i] = 0x8000;
                }
            }
        }
    }
    if (w->stage >= 5) {
        if (w->stage < FX_STAGE_END) {
            w->prog_w[1] += w->rate_w;
            if (w->prog_w[1] > 0x4000) {
                w->prog_w[1] = 0x4000;
            }
            sc_ptr->alpha_w[1] = w->amax_w;
        } else {
            w->rad_w[1] = w->size * (w->rmax_w + (w->rmax_w * (f32)fade_c) / 16384.0f);
            w->wa_w[1] = w->size * (w->wamax_w + (w->wamax_w * (f32)fade_c) / 16384.0f);
            w->wb_w[1] = w->size * (w->wbmax_w + (w->wbmax_w * (f32)fade_c) / 16384.0f);
            sc_ptr->alpha_w[1] = (w->amax_w * (0x4000 - fade_c)) / 16384;
        }
    }
    if (w->stage < 4) {
        w->ra[1] = 0.0f;
        w->rb[1] = 0.0f;
    } else if (w->stage < 5) {
        w->ra[0] = w->ra_max;
        w->rb[0] = w->rb_max;
        w->ra[1] = w->ra_max;
        w->rb[1] = w->rb_max;
    } else if (w->stage < FX_STAGE_END) {
        ctl->running = 1;
        w->ra[1] = w->ra_max * w->size;
        w->rb[1] = w->rb_max * w->size;
    } else {
        fade_t = 0x4000 - fade_c;
        w->ra[1] = w->size * (w->ra_max + (w->ra_max * (f32)fade_c) / 16384.0f);
        w->rb[1] = w->size * (w->rb_max + (w->rb_max * (f32)fade_c) / 16384.0f);
        w->cb1a = (w->cb1_max * fade_t) / 16384;
        w->cb2a = (w->cb2_max * fade_t) / 16384;
    }
    if (w->fade >= 0x4000) {
        w->fade = 0x4000;
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
    w->frame++;
}
/* @text 0x1BCC fx_rite_u_place_b152 (size 0x154) */
/*
 * Places the nine stacked rings (fx_rite_u_place_b152): ring j has nine points (a full turn in 8
 * steps) of radius `radius_u` at the height len * t / 16384, t = prog_u - j * 0x800 clamped. The rings turn
 * against the frame counter, each one 0x2883 further than the one below.
 */
static void fx_rite_u_place_b152(void* unused, B152Fx* w, B152Scratch* s)
{
    s32 j;
    s32 k;
    s32 progress;
    s32 angle;
    s32 base;
    f32 radius;
    f32 ring_y;

    radius = w->radius_u;
    base = -w->frame * 0x992;
    for (j = 0; j <= 8; j++, base += 0x2883) {
        progress = w->prog_u - (j * 0x4000) / 8;
        if (progress < 0) {
            progress = 0;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        ring_y = (s->len * (f32)progress) / 16384.0f;
        for (k = 0; k <= 8; k++) {
            angle = base + (k * 0x10000) / 8;
            s->ring_u[j][k].x = radius * math_sin(angle);
            s->ring_u[j][k].y = ring_y;
            s->ring_u[j][k].z = radius * math_sin(angle + 0x4000);
        }
    }
}
/* @text 0x1D20 fx_rite_u_draw_b152 (size 0x5C8) */
/*
 * Draws the rings (fx_rite_u_draw_b152): 8 x 8 textured quads between neighbouring rings, scrolled with
 * the frame counter, quad k coloured from hue k (left edge) to hue k + 1 (right edge). Every quad is drawn twice,
 * the second time with the texture mirrored.
 */
static void fx_rite_u_draw_b152(FxWaveCtl* ctl, B152Fx* w, B152Scratch* s)
{
    FxQuadT q;
    Vec pts[4];
    f32 depth[2];
    s32 j;
    s32 k;
    GfxOT* ot;
    s16 tsu;
    s16 tsv;
    s16 cell_v;
    s16 u_pos;
    s32 u_end;
    s32 v_end;
    s16 v_pos;
    s32 v_end2;
    s16 v_pos2;
    s16 cell_u;
    s32 pt_a;
    s32 pt_b;

    ot = gfx_get_ot();
    tsu = w->su * w->frame;
    tsv = w->sv * w->frame;
    cell_u = w->du;
    cell_v = w->dv;
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    prim_set_tex_keep_mode(&q.q.hdr, w->tex0, 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.0f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.0f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 1.0f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.q.hdr, 1);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    for (j = 0; j < 8; j++) {
        v_pos = j * w->dv - tsv;
        v_end = v_pos + cell_v;
        v_pos2 = (j + 1) * w->dv - tsv;
        v_end2 = v_pos2 + cell_v;
        for (k = 0; k < 8; k++) {
            pt_a = k % 8;
            pt_b = (k + 1) % 8;
            q.q.v[0].color.r = w->cu[0][pt_a];
            q.q.v[0].color.g = w->cu[1][pt_a];
            q.q.v[0].color.b = w->cu[2][pt_a];
            q.q.v[0].color.a = w->cu[3][pt_a];
            q.q.v[1].color.r = w->cu[0][pt_b];
            q.q.v[1].color.g = w->cu[1][pt_b];
            q.q.v[1].color.b = w->cu[2][pt_b];
            q.q.v[1].color.a = w->cu[3][pt_b];
            q.q.v[2].color.r = q.q.v[1].color.r;
            q.q.v[2].color.g = q.q.v[1].color.g;
            q.q.v[2].color.b = q.q.v[1].color.b;
            q.q.v[2].color.a = q.q.v[1].color.a;
            q.q.v[3].color.r = q.q.v[0].color.r;
            q.q.v[3].color.g = q.q.v[0].color.g;
            q.q.v[3].color.b = q.q.v[0].color.b;
            q.q.v[3].color.a = q.q.v[0].color.a;
            u_pos = tsu + k * w->du;
            u_end = u_pos + cell_u;
            q.q.v[0].uv.u = (f32)u_pos / (f32)w->tw;
            q.q.v[0].uv.v = (f32)v_pos / (f32)w->th;
            q.q.v[1].uv.u = (f32)u_end / (f32)w->tw;
            q.q.v[1].uv.v = (f32)v_pos / (f32)w->th;
            q.q.v[2].uv.u = (f32)u_end / (f32)w->tw;
            q.q.v[2].uv.v = (f32)v_end / (f32)w->th;
            q.q.v[3].uv.u = (f32)u_pos / (f32)w->tw;
            q.q.v[3].uv.v = (f32)v_end / (f32)w->th;
            pts[0] = s->ring_u[j][k];
            pts[1] = s->ring_u[j][k + 1];
            pts[2] = s->ring_u[j + 1][k + 1];
            pts[3] = s->ring_u[j + 1][k];
            math_prim_to_view(pts, ctl->full, &q.q.hdr, depth);
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
            u_pos = k * w->du - tsu;
            u_end = u_pos + cell_u;
            q.q.v[0].uv.u = (f32)u_pos / (f32)w->tw;
            q.q.v[0].uv.v = (f32)v_pos2 / (f32)w->th;
            q.q.v[1].uv.u = (f32)u_end / (f32)w->tw;
            q.q.v[1].uv.v = (f32)v_pos2 / (f32)w->th;
            q.q.v[2].uv.u = (f32)u_end / (f32)w->tw;
            q.q.v[2].uv.v = (f32)v_end2 / (f32)w->th;
            q.q.v[3].uv.u = (f32)u_pos / (f32)w->tw;
            q.q.v[3].uv.v = (f32)v_end2 / (f32)w->th;
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
}
/* @text 0x22E8 fx_rite_l_place_b152 (size 0x124) */
/* The nine points of the line from the source towards the target (fx_rite_l_place_b152). */
static void fx_rite_l_place_b152(void* unused, B152Fx* w, B152Scratch* s)
{
    s32 j;
    s32 progress;

    for (j = 0; j <= 8; j++) {
        progress = w->prog_u - (j * 0x4000) / 8;
        if (progress < 0) {
            progress = 0;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        s->line_l[j].x = (s->dir.x * (f32)progress) / 16384.0f;
        s->line_l[j].y = (s->dir.y * (f32)progress) / 16384.0f;
        s->line_l[j].z = (s->dir.z * (f32)progress) / 16384.0f;
        PSVECAdd(&w->src, &s->line_l[j], &s->line_l[j]);
    }
}
/* @text 0x240C fx_rite_b_place_b152 (size 0x20C) */
/*
 * Places the two bands (fx_rite_b_place_b152): band i sits on the line at prog_u (the first one 0x4000
 * behind) and has two circles of radius ra[i] and rb[i] (times `amp` and turned by `ph` on odd frames) of 17
 * points, turning with the frame counter.
 */
static void fx_rite_b_place_b152(void* unused, B152Fx* w, B152Scratch* s)
{
    s32 frame_no;
    s32 off;
    s32 i;
    s32 j;
    s32 k;
    s32 progress;
    s32 angle;
    f32 amp;
    f32 radius;

    frame_no = w->frame;
    amp = 1.0f;
    off = 0;
    if (frame_no % 2 != 0) {
        off = w->ph;
        amp = w->amp;
    }
    off += frame_no * 0x1537;
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            progress = w->prog_u - 0x4000;
        } else {
            progress = w->prog_u;
        }
        if (progress < 0) {
            progress = 0;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        w->org[i].x = (s->dir.x * (f32)progress) / 16384.0f;
        w->org[i].y = (s->dir.y * (f32)progress) / 16384.0f;
        w->org[i].z = (s->dir.z * (f32)progress) / 16384.0f;
        PSVECAdd(&w->src, &w->org[i], &w->org[i]);
        for (j = 0; j < 2; j++) {
            if (j == 0) {
                radius = w->ra[i] * amp;
            } else {
                radius = w->rb[i] * amp;
            }
            for (k = 0; k <= 16; k++) {
                angle = off + (k * 0x10000) / 16;
                s->sin_b[i][j][k] = radius * math_sin(angle);
                s->cos_b[i][j][k] = radius * math_sin(angle + 0x4000);
            }
        }
    }
}
/* @text 0x2618 fx_rite_b_draw_b152 (size 0x50C) */
/*
 * Draws the two bands (fx_rite_b_draw_b152): each band origin is moved to view space. The first circle
 * is drawn as eight fan quads (the origin in the white colour 1, the rim in hues i, i + 1, i + 2), the ring between
 * the two circles as sixteen quads (hues inside, nothing outside). The depth of the second band is biased by its
 * second radius.
 */
static void fx_rite_b_draw_b152(FxWaveCtl* ctl, B152Fx* w, B152Scratch* s)
{
    FxQuadCP q;
    GfxPrim dead;
    FxProjSlot vpx;
    f32 depth;
    s32 j;
    s32 m;
    s32 i;
    s32 hue_a;
    s32 hue_b;
    s32 hue_c;
    GfxOT* ot;
    s32 bias;

    ot = gfx_get_ot();
    dead.flags = GFX_PRIM_POINTS;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (j = 0; j < 2; j++) {
        math_world_to_view(&w->org[j], ctl->view, &vpx.pos, &depth);
        if (j == 0) {
            bias = 0;
        } else {
            bias = (s32)w->rb[j];
        }
        for (m = 0; m < 2; m++) {
            if (m == 0) {
                for (i = 0; i < 16; i += 2) {
                    hue_a = i % 8;
                    hue_b = (i + 1) % 8;
                    hue_c = (i + 2) % 8;
                    q.v[0].color.r = w->cb1[0][hue_a];
                    q.v[0].color.g = w->cb1[1][hue_a];
                    q.v[0].color.b = w->cb1[2][hue_a];
                    q.v[0].color.a = w->cb1a;
                    q.v[1].color.r = w->cb2[0][hue_a];
                    q.v[1].color.g = w->cb2[1][hue_a];
                    q.v[1].color.b = w->cb2[2][hue_a];
                    q.v[1].color.a = w->cb2a;
                    q.v[2].color.r = w->cb2[0][hue_b];
                    q.v[2].color.g = w->cb2[1][hue_b];
                    q.v[2].color.b = w->cb2[2][hue_b];
                    q.v[2].color.a = w->cb2a;
                    q.v[3].color.r = w->cb2[0][hue_c];
                    q.v[3].color.g = w->cb2[1][hue_c];
                    q.v[3].color.b = w->cb2[2][hue_c];
                    q.v[3].color.a = w->cb2a;
                    q.v[0].pos = vpx.pos;
                    q.v[1].pos = vpx.pos;
                    q.v[2].pos = vpx.pos;
                    q.v[3].pos = vpx.pos;
                    q.v[1].pos.x += s->sin_b[j][0][i];
                    q.v[1].pos.y += s->cos_b[j][0][i];
                    q.v[2].pos.x += s->sin_b[j][0][i + 1];
                    q.v[2].pos.y += s->cos_b[j][0][i + 1];
                    q.v[3].pos.x += s->sin_b[j][0][i + 2];
                    q.v[3].pos.y += s->cos_b[j][0][i + 2];
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - (f32)bias)));
                }
            } else {
                for (i = 0; i < 16; i++) {
                    hue_a = i % 8;
                    hue_b = (i + 1) % 8;
                    q.v[0].color.r = w->cb2[0][hue_a];
                    q.v[0].color.g = w->cb2[1][hue_a];
                    q.v[0].color.b = w->cb2[2][hue_a];
                    q.v[0].color.a = w->cb2a;
                    q.v[1].color.r = w->cb2[0][hue_b];
                    q.v[1].color.g = w->cb2[1][hue_b];
                    q.v[1].color.b = w->cb2[2][hue_b];
                    q.v[1].color.a = w->cb2a;
                    q.v[2].color.r = w->cb2[0][hue_b];
                    q.v[2].color.g = w->cb2[1][hue_b];
                    q.v[2].color.b = w->cb2[2][hue_b];
                    q.v[2].color.a = 0;
                    q.v[3].color.r = w->cb2[0][hue_a];
                    q.v[3].color.g = w->cb2[1][hue_a];
                    q.v[3].color.b = w->cb2[2][hue_a];
                    q.v[3].color.a = 0;
                    q.v[0].pos = vpx.pos;
                    q.v[1].pos = vpx.pos;
                    q.v[2].pos = vpx.pos;
                    q.v[3].pos = vpx.pos;
                    q.v[0].pos.x += s->sin_b[j][0][i];
                    q.v[0].pos.y += s->cos_b[j][0][i];
                    q.v[1].pos.x += s->sin_b[j][0][i + 1];
                    q.v[1].pos.y += s->cos_b[j][0][i + 1];
                    q.v[2].pos.x += s->sin_b[j][1][i + 1];
                    q.v[2].pos.y += s->cos_b[j][1][i + 1];
                    q.v[3].pos.x += s->sin_b[j][1][i];
                    q.v[3].pos.y += s->cos_b[j][1][i];
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - (f32)bias)));
                }
            }
        }
    }
}
#include "effect/lib/rite/fx_rite_v_place_r1.inc" /* @text 0x2B24 */
/* @text 0x2CFC fx_rite_v_draw_b152 (size 0x3B0) */
/*
 * Draws the sixteen columns (fx_rite_v_draw_b152) whose progress is in (0, 0x4000): column e takes hue
 * e % 8. Between neighbouring rings 16 quads, the two outer ring pairs fading towards nothing, the inner ones
 * colour 1 / colour 2 mixes. The depth is biased by 1.
 */
static void fx_rite_v_draw_b152(FxWaveCtl* ctl, B152Fx* w, B152Scratch* s)
{
    FxQuadCP q;
    Vec pts[4];
    FxPrim1 dead;
    f32 depth;
    s32 e;
    s32 r;
    s32 k;
    s32 hue;
    GfxOT* ot;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (e = 0; e < 16; e++) {
        hue = e % 8;
        for (r = 0; r < 5; r++) {
            if (w->prog_v[e] > 0 && w->prog_v[e] < 0x4000) {
                if (r == 0) {
                    q.v[0].color.r = 0;
                    q.v[0].color.g = 0;
                    q.v[0].color.b = 0;
                    q.v[0].color.a = 0;
                    q.v[1].color.r = 0;
                    q.v[1].color.g = 0;
                    q.v[1].color.b = 0;
                    q.v[1].color.a = 0;
                    q.v[2].color.r = w->cv2[0][hue];
                    q.v[2].color.g = w->cv2[1][hue];
                    q.v[2].color.b = w->cv2[2][hue];
                    q.v[2].color.a = w->cv2a;
                    q.v[3].color.r = w->cv2[0][hue];
                    q.v[3].color.g = w->cv2[1][hue];
                    q.v[3].color.b = w->cv2[2][hue];
                    q.v[3].color.a = w->cv2a;
                } else if (r == 1) {
                    q.v[0].color.r = w->cv2[0][hue];
                    q.v[0].color.g = w->cv2[1][hue];
                    q.v[0].color.b = w->cv2[2][hue];
                    q.v[0].color.a = w->cv2a;
                    q.v[1].color.r = w->cv2[0][hue];
                    q.v[1].color.g = w->cv2[1][hue];
                    q.v[1].color.b = w->cv2[2][hue];
                    q.v[1].color.a = w->cv2a;
                    q.v[2].color.r = w->cv1[0][hue];
                    q.v[2].color.g = w->cv1[1][hue];
                    q.v[2].color.b = w->cv1[2][hue];
                    q.v[2].color.a = w->cv1a;
                    q.v[3].color.r = w->cv1[0][hue];
                    q.v[3].color.g = w->cv1[1][hue];
                    q.v[3].color.b = w->cv1[2][hue];
                    q.v[3].color.a = w->cv1a;
                } else if (r == 2) {
                    q.v[0].color.r = w->cv1[0][hue];
                    q.v[0].color.g = w->cv1[1][hue];
                    q.v[0].color.b = w->cv1[2][hue];
                    q.v[0].color.a = w->cv1a;
                    q.v[1].color.r = w->cv1[0][hue];
                    q.v[1].color.g = w->cv1[1][hue];
                    q.v[1].color.b = w->cv1[2][hue];
                    q.v[1].color.a = w->cv1a;
                    q.v[2].color.r = w->cv2[0][hue];
                    q.v[2].color.g = w->cv2[1][hue];
                    q.v[2].color.b = w->cv2[2][hue];
                    q.v[2].color.a = w->cv2a;
                    q.v[3].color.r = w->cv2[0][hue];
                    q.v[3].color.g = w->cv2[1][hue];
                    q.v[3].color.b = w->cv2[2][hue];
                    q.v[3].color.a = w->cv2a;
                } else {
                    q.v[0].color.r = w->cv2[0][hue];
                    q.v[0].color.g = w->cv2[1][hue];
                    q.v[0].color.b = w->cv2[2][hue];
                    q.v[0].color.a = w->cv2a;
                    q.v[1].color.r = w->cv2[0][hue];
                    q.v[1].color.g = w->cv2[1][hue];
                    q.v[1].color.b = w->cv2[2][hue];
                    q.v[1].color.a = w->cv2a;
                    q.v[2].color.r = 0;
                    q.v[2].color.g = 0;
                    q.v[2].color.b = 0;
                    q.v[2].color.a = 0;
                    q.v[3].color.r = 0;
                    q.v[3].color.g = 0;
                    q.v[3].color.b = 0;
                    q.v[3].color.a = 0;
                }
                for (k = 0; k < 16; k++) {
                    pts[0] = s->ring_v[e][r][k];
                    pts[1] = s->ring_v[e][r][k + 1];
                    pts[2] = s->ring_v[e][r + 1][k + 1];
                    pts[3] = s->ring_v[e][r + 1][k];
                    math_prim_to_view(pts, ctl->full, &q.hdr, &depth);
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * depth) - 1);
                }
            }
        }
    }
}
/* @text 0x30AC fx_rite_w_place_b152 (size 0x1D8) */
/*
 * Places the two helices (fx_rite_w_place_b152): helix i (64 points) round the source (i = 0) or the
 * target (i = 1), its radius rad_w[i] (x 1.05 on even frames) times its progress. The two angles run on from one
 * helix to the next and turn with spin_w per frame.
 */
static void fx_rite_w_place_b152(void* unused, B152Fx* w, B152Scratch* s)
{
    s32 i;
    s32 k;
    s32 tmp;
    s32 turn_a;
    s32 turn_b;
    f32 radius_w;
    f32 pt_y;
    f32 pt_xz;
    f32 radius;

    tmp = w->spin_w * w->frame;
    turn_a = tmp + 0x5863;
    turn_b = tmp + 0x2356;
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            s->org_w[i] = w->src;
        } else {
            s->org_w[i] = w->dst;
        }
        if (w->frame % 2 != 0) {
            radius_w = w->rad_w[i];
        } else {
            radius_w = 1.05f * w->rad_w[i];
        }
        tmp = w->prog_w[i];
        if (tmp < 0) {
            tmp = 0;
        }
        for (k = 0; k < 64; k++) {
            radius = (radius_w * (f32)tmp) / 16384.0f;
            pt_y = radius * math_sin(turn_a);
            pt_xz = radius * math_sin(turn_a + 0x4000);
            s->helix_w[i][k].x = pt_xz * math_sin(turn_b);
            s->helix_w[i][k].y = pt_y;
            s->helix_w[i][k].z = pt_xz * math_sin(turn_b + 0x4000);
            PSVECAdd(&s->org_w[i], &s->helix_w[i][k], &s->helix_w[i][k]);
            turn_a += 0x2358;
            turn_b += 0x5358;
        }
    }
}
/* @text 0x3284 fx_rite_w_draw_b152 (size 0x364) */
/*
 * Draws the two helices (fx_rite_w_draw_b152) while their alpha is above 0 and their progress above 0:
 * every point becomes a textured strip from the helix origin to the point (fx_strip_quad, widths wa_w/wb_w), from
 * colour A of hue k % 8 (with the helix alpha) at the origin to colour B (alpha 0) at the point.
 */
static void fx_rite_w_draw_b152(FxWaveCtl* ctl, B152Fx* w, B152Scratch* s)
{
    FxQuadT q;
    f32 seg_depth[2];
    Vec seg_view[2];
    Vec end_a;
    Vec end_b;
    Vec out[4];
    FxPrim1 dead;
    f32 width_a;
    f32 width_b;
    GfxOT* ot;
    s32 k;
    s32 e;
    s32 hue;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    u8 tail_r;
    u8 tail_g;
    u8 tail_b;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    prim_set_tex_keep_mode(&q.q.hdr, w->tex, 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.0f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.0f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 1.0f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.q.hdr, 1);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    for (e = 0; e < 2; e++) {
        if (s->alpha_w[e] != 0 && w->prog_w[e] > 0) {
            width_a = w->wa_w[e];
            width_b = w->wb_w[e];
            math_world_to_view(&s->org_w[e], ctl->view, &dead.pos, &seg_depth[0]);
            seg_view[0] = dead.pos;
            ca = s->alpha_w[e];
            for (k = 0; k < 64; k++) {
                hue = k % 8;
                cr = w->cw[0][hue];
                cg = w->cw[1][hue];
                cb = w->cw[2][hue];
                tail_r = w->cw[3][hue];
                tail_g = w->cw[4][hue];
                tail_b = w->cw[5][hue];
                q.q.v[0].color.r = cr;
                q.q.v[0].color.g = cg;
                q.q.v[0].color.b = cb;
                q.q.v[0].color.a = ca;
                q.q.v[1].color.r = cr;
                q.q.v[1].color.g = cg;
                q.q.v[1].color.b = cb;
                q.q.v[1].color.a = ca;
                q.q.v[2].color.r = tail_r;
                q.q.v[2].color.g = tail_g;
                q.q.v[2].color.b = tail_b;
                q.q.v[2].color.a = 0;
                q.q.v[3].color.r = tail_r;
                q.q.v[3].color.g = tail_g;
                q.q.v[3].color.b = tail_b;
                q.q.v[3].color.a = 0;
                math_world_to_view(&s->helix_w[e][k], ctl->view, &dead.pos, &seg_depth[1]);
                seg_view[1] = dead.pos;
                end_b = dead.pos;
                end_a = seg_view[0];
                fx_strip_quad(out, end_a, end_b, seg_depth, width_a, width_b);
                q.q.v[0].pos = out[0];
                q.q.v[1].pos = out[1];
                q.q.v[2].pos = out[2];
                q.q.v[3].pos = out[3];
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * seg_depth[0]));
            }
        }
    }
}
#include "effect/lib/funnel/fx_funnel_lattice_r3.inc" /* @text 0x35E8 */
/* @text 0x3808 fx_rite_h_draw_b152 (size 0x350) */
/*
 * Draws the lattice (fx_rite_h_draw_b152; fx_funnel_lattice_r3 filled the tables): each of the five rows
 * whose progress is in (0, 0x4000) is moved to view space and drawn as 24 quads, fading from nothing (colour B) at
 * the outer radius to colour A with the row's alpha at the inner one. The hue follows frame % 8, except the blue
 * byte of each colour, which the original reads with the row index (kept; the never-taken else branch reads
 * every byte with frame % 8, also kept, found by defuse_check). The depth is biased by 1.
 */
static void fx_rite_h_draw_b152(FxWaveCtl* ctl, B152Fx* w, B152Scratch* s)
{
    f32 depth;
    FxProjSlot vpx;
    FxQuadCP q;
    GfxPrim dead;
    s32 hue;
    s32 e;
    s32 k;
    s32 m;
    GfxOT* ot;

    hue = w->frame % 8;
    ot = gfx_get_ot();
    dead.flags = GFX_PRIM_POINTS;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (e = 0; e < 5; e++) {
        if (w->prog_h[e] > 0 && w->prog_h[e] < 0x4000) {
            math_world_to_view(&s->org_h[e], ctl->view, &vpx.pos, &depth);
            for (m = 0; m < 1; m++) {
                if (m == 0) {
                    q.v[0].color.r = w->ch[3][hue];
                    q.v[0].color.g = w->ch[4][hue];
                    q.v[0].color.b = w->ch[5][e];
                    q.v[0].color.a = 0;
                    q.v[1].color.r = w->ch[3][hue];
                    q.v[1].color.g = w->ch[4][hue];
                    q.v[1].color.b = w->ch[5][e];
                    q.v[1].color.a = 0;
                    q.v[2].color.r = w->ch[0][hue];
                    q.v[2].color.g = w->ch[1][hue];
                    q.v[2].color.b = w->ch[2][e];
                    q.v[2].color.a = s->alpha_h[e];
                    q.v[3].color.r = w->ch[0][hue];
                    q.v[3].color.g = w->ch[1][hue];
                    q.v[3].color.b = w->ch[2][e];
                    q.v[3].color.a = s->alpha_h[e];
                } else {
                    q.v[0].color.r = w->ch[0][hue];
                    q.v[0].color.g = w->ch[1][hue];
                    q.v[0].color.b = w->ch[2][hue];
                    q.v[0].color.a = s->alpha_h[e];
                    q.v[1].color.r = w->ch[0][hue];
                    q.v[1].color.g = w->ch[1][hue];
                    q.v[1].color.b = w->ch[2][hue];
                    q.v[1].color.a = s->alpha_h[e];
                    q.v[2].color.r = w->ch[3][hue];
                    q.v[2].color.g = w->ch[4][hue];
                    q.v[2].color.b = w->ch[5][hue];
                    q.v[2].color.a = 0;
                    q.v[3].color.r = w->ch[3][hue];
                    q.v[3].color.g = w->ch[4][hue];
                    q.v[3].color.b = w->ch[5][hue];
                    q.v[3].color.a = 0;
                }
                for (k = 0; k < 24; k++) {
                    q.v[0].pos = vpx.pos;
                    q.v[1].pos = vpx.pos;
                    q.v[2].pos = vpx.pos;
                    q.v[3].pos = vpx.pos;
                    q.v[0].pos.x += s->sin_h[e][m][k];
                    q.v[0].pos.y += s->cos_h[e][m][k];
                    q.v[1].pos.x += s->sin_h[e][m][k + 1];
                    q.v[1].pos.y += s->cos_h[e][m][k + 1];
                    q.v[2].pos.x += s->sin_h[e][m + 1][k + 1];
                    q.v[2].pos.y += s->cos_h[e][m + 1][k + 1];
                    q.v[3].pos.x += s->sin_h[e][m + 1][k];
                    q.v[3].pos.y += s->cos_h[e][m + 1][k];
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * depth) - 1);
                }
            }
        }
    }
}
#include "effect/lib/trail/fx_trails_step.inc" /* @text 0x3B58 */
#include "effect/lib/trail/fx_trails_place.inc" /* @text 0x3CF0 */
#include "effect/lib/trail/fx_trails_draw.inc" /* @text 0x3EAC */
/* The trail start as an uncalled library copy (its literals 0.8 and 0.3 sit here in the pool); the module's own
 * trail start is defined after _unresolved. */
#include "effect/lib/trail/fx_trail_init_lib.inc"
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* The trail start is defined after _unresolved. */
static s32 fx_trail_init_b152(void* unused0, s32 unused1, FxTrailWork* w);
/* @text 0x30 _unresolved (size 0x3BC) */

/* The controller of b152: the wave controller, the rainbow rite at +0x30C and the trail work area after it. */
typedef struct B152Ctl {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x30C */ B152Fx fx;
} B152Ctl;

/*
 * The effect function: starts the rite and the trails, then every frame finds the two end points, steps the
 * trails, steps the rite from frame 0x19, stops the trails at 0x23, spins the columns at 0x2C and closes the rite
 * in three steps (0xFFFD at 0x64, 0xFFFE at 0x6E, 0xFFFF at 0x78). While closing the fade runs at 0x300 a frame.
 */
s32 _unresolved(B152Ctl* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    B152Fx* part = &w->fx;
    FxTrailWork* trails = (FxTrailWork*)(part + 1);
    Vec dir;
    s32 tgt_model;
    s32 src_model;
    s32 ret;

    if (cmd >= 0) {
        fx_rite_init_b152(&w->ctl, cmd, part);
        fx_trail_init_b152(w, cmd, trails);
        w->ctl.done = 0;
        w->ctl.frame = 0;
        w->ctl.t = 0;
        w->ctl.scale.x = 1.0f;
        w->ctl.scale.y = 1.0f;
        w->ctl.scale.z = 1.0f;
        w->ctl.rx = 0;
        w->ctl.ry = 0;
        w->ctl.rz = 0;
        fx_set_target_joints(0x71, 1);
        return 0;
    }
    w->ctl.running = 0;
    cam_copy_view_mtx(w->ctl.view);
    cam_get_billboard_mtx(w->ctl.base);
    tgt_model = effect_get_arg_c();
    src_model = effect_get_arg_b();
    battle_model_attach_pos(tgt_model, 0, &w->ctl.src);
    battle_model_attach_pos(src_model, 0, &w->ctl.p2);
    PSVECSubtract(&w->ctl.p2, &w->ctl.src, &w->ctl.dir);
    if (w->ctl.frame == 0) {
        w->ctl.mid0 = w->ctl.src;
        w->ctl.dst = w->ctl.p2;
        w->ctl.dir0 = w->ctl.dir;
    }
    dir = w->ctl.dir;
    w->ctl.dirs.x = dir.x * (f32)w->ctl.t / 65536.0f;
    w->ctl.dirs.y = dir.y * (f32)w->ctl.t / 65536.0f;
    w->ctl.dirs.z = dir.z * (f32)w->ctl.t / 65536.0f;
    if (w->ctl.frame >= 0 && trails->mode < 0x10000) {
        fx_trails_step((FxTrailHost*)w, cmd, trails);
    }
    if (w->ctl.frame >= 0x19 && part->stage < FX_STAGE_DONE) {
        fx_rite_update_b152(&w->ctl, cmd, part);
    }
    if (w->ctl.frame >= 0x23 && trails->mode < 0xFFFF) {
        trails->mode = 0xFFFF;
    }
    if (w->ctl.frame >= 0x2C && part->stage < 4) {
        part->stage = 4;
    }
    if (w->ctl.frame >= 0x64 && part->stage < FX_STAGE_CLOSE_EARLY) {
        part->stage = FX_STAGE_CLOSE_EARLY;
    }
    if (w->ctl.frame >= 0x6E && part->stage < FX_STAGE_CLOSE) {
        part->stage = FX_STAGE_CLOSE;
    }
    if (w->ctl.frame >= 0x78 && part->stage < FX_STAGE_END) {
        part->stage = FX_STAGE_END;
    }
    if (part->stage == FX_STAGE_END) {
        part->fade += 0x300;
        if (part->fade >= 0x4000) {
            part->fade = 0x4000;
        }
    }
    if (part->stage == FX_STAGE_DONE) {
        w->ctl.done = FX_STAGE_DONE;
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.running != 0) {
        return EFFECT_RESULT_HIT_HOLD;
    }
    ret = EFFECT_RESULT_DONE;
    if (w->ctl.done != FX_STAGE_DONE) {
        ret = 0;
    }
    return ret;
}

/* @text 0x3EC fx_trail_init_b152 (size 0x1F8) */

#define FXTI_NAME fx_trail_init_b152
#define FXTI_SPREAD 0x5800
#define FXTI_BASE 0x200
#define FXTI_SPEED 0x50
#define FXTI_RADIUS 16.0f
#define FXTI_WIDTH 0.4f
#define FXTI_K32C 0.2f
#define FXTI_STEP 0x600
#define FXTI_COL_A0 0x40
#define FXTI_COL_A1 0x40
#define FXTI_COL_A2 0x80
#define FXTI_COL_B0 0x40
#define FXTI_COL_B1 0x40
#define FXTI_COL_B2 0x80
#include "effect/lib/trail/fx_trail_init.inc"
