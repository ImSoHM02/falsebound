/*
 * Places the 9 points of a bolt: the bolt starts at the work-area origin plus the scratch direction scaled by
 * the progress / 16384, and its points are spread over the direction scaled by the remaining time (the time
 * left, clamped to 0..0x4000) in eighths.
 */
typedef struct FxLine9Work {
    /* 0x000 */ u8 pad0[0x80];
    /* 0x080 */ Vec origin;
    /* 0x08C */ u8 pad8c[0xE8 - 0x8C];
    /* 0x0E8 */ s32 life;
    /* 0x0EC */ u8 padec[4];
    /* 0x0F0 */ s32 prog;
} FxLine9Work;

typedef struct FxLine9Scratch {
    /* 0x000 */ Vec dir;
    /* 0x00C */ u8 padc[0x624 - 0xC];
    /* 0x624 */ Vec pts[9];
} FxLine9Scratch;

static void fx_line9_place(void* unused, FxLine9Work* w, FxLine9Scratch* s)
{
    Vec head;
    s32 head_prog;
    s32 tail_prog;
    s32 k;
    f32 span_x;
    f32 span_y;
    f32 span_z;

    head_prog = w->prog;
    if (head_prog < 0) {
        head_prog = 0;
    } else if (head_prog > 0x4000) {
        head_prog = 0x4000;
    }
    head.x = (s->dir.x * (f32)head_prog) / 16384.0f;
    head.y = (s->dir.y * (f32)head_prog) / 16384.0f;
    head.z = (s->dir.z * (f32)head_prog) / 16384.0f;
    PSVECAdd(&w->origin, &head, &head);
    tail_prog = w->life - w->prog;
    if (tail_prog < 0) {
        tail_prog = 0;
    } else if (tail_prog > 0x4000) {
        tail_prog = 0x4000;
    }
    span_x = (s->dir.x * (f32)tail_prog) / 16384.0f;
    span_y = (s->dir.y * (f32)tail_prog) / 16384.0f;
    span_z = (s->dir.z * (f32)tail_prog) / 16384.0f;
    for (k = 0; k <= 8; k++) {
        s->pts[k].x = span_x * (f32)k / 8.0f;
        s->pts[k].y = span_y * (f32)k / 8.0f;
        s->pts[k].z = span_z * (f32)k / 8.0f;
        PSVECAdd(&head, &s->pts[k], &s->pts[k]);
    }
}
