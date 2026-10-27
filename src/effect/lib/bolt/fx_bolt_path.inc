#ifndef FX_BOLT_PATH_INC
#define FX_BOLT_PATH_INC
/*
 * The jagged path of a bolt: n points from a to b, the inner ones offset at random by up to amp times the segment
 * length (in hundredths), written to pp. An inline helper on a block passed by pointer in the original: n, amp and
 * pp are read back from the block (the stores through pp may alias it). `n` first holds the segment count and then
 * the random range (the original's reuse, lane SL255: only then is the range a late split web, which gives the draw
 * loops of every bolt body their registers).
 */
typedef struct FxBoltPath {
    s32 n;
    f32 amp;
    Vec a;
    Vec b;
    Vec* pp;
} FxBoltPath;

static inline void fx_bolt_path(FxBoltPath* hx)
{
    Vec step;
    s32 n;
    s32 half;
    Vec* pp;
    s32 k;
    Vec* a;

    n = hx->n - 1;
    step.x = (hx->b.x - hx->a.x) / (f32)n;
    step.y = (hx->b.y - hx->a.y) / (f32)n;
    step.z = (hx->b.z - hx->a.z) / (f32)n;
    n = (s32)(200.0f * (hx->amp * PSVECMag(&step)));
    half = n >> 1;
    a = &hx->a;
    pp = hx->pp;
    *pp = hx->a;
    pp++;
    for (k = 1; k < hx->n - 1; k++) {
        pp->x = a->x + step.x * (f32)k + (f32)(FX_MOD((rand() >> 4), n) - half) / 100.0f;
        pp->y = a->y + step.y * (f32)k + (f32)(FX_MOD((rand() >> 4), n) - half) / 100.0f;
        pp->z = a->z + step.z * (f32)k + (f32)(FX_MOD((rand() >> 4), n) - half) / 100.0f;
        pp++;
    }
    *pp = hx->b;
}

static inline void fx_prim_hdr(GfxPrim* p, u32 flags, u32 tag, u64 prog)
{
    p->flags = flags;
    p->tag = tag;
    p->count_m1 = 3;
    p->tex_layers = 0;
    p->vtx_prog = prog;
    p->next = NULL;
}

#endif
