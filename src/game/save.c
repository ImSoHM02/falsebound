/*
 * Memory card save and load: the message window (save_msg_draw), the file image
 * (checksum, write, read), one helper per CARD API call that the three menu
 * flows (save save_flow_save, load save_flow_load, card check save_flow_check) drive, and
 * the work context set-up. Types and the file layout are in game/save.h.
 */
#include <dolphin/card.h>
#include <dolphin/gx/GXStruct.h>
#include <game/dvd_file.h>
#include <game/game.h>
#include <game/pad.h>
#include <game/save.h>
#include <game/sound_if.h>
#include <string.h>
#include <game/card_data.h>
#include <game/hud.h>
#include <game/text.h>
#include <game/ui.h>
#include <game/unit_8009C110.h>

void save_on_icon_loaded(DvdRequest* req, int ok);
#ifdef TARGET_PC
/* PC build, PC-native saves: the key table of new monsters goes into the image before the checksum; a load checks
 * the image, converts a version 1 file of earlier PC builds and finds the new monsters again by key. Returns what save_checksum would. */
void port_save_image_out(u8* data, u32 size);
int port_save_image_in(SaveCtx* ctx, u8* header, u8* data);
#endif
void save_card_cb(s32 chan, s32 result);
void save_card_detach_cb(s32 chan, s32 result);

/* Fixed strings of the memory card file; save_ctx_init copies them to the stack before strcpy. */
typedef struct SaveName {
    char s[0x20];
} SaveName;
typedef struct SaveComments {
    char s[2][0x20];
} SaveComments;
static const SaveName save_name = { "Yu_Gi_Oh_FK" };
static const SaveComments save_comments = { { "Yu-Gi-Oh!", "The Falsebound Kingdom" } };

/* Round a pointer up to the next 32-byte boundary (the CARD calls need 32-byte aligned buffers). */
#define ROUND_UP32(p) (((uintptr_t)(p) + 0x1F) & ~0x1F)
#define TRIGGER(bits) game_pad_query(0, PAD_Q_TRIGGER, (bits))

int save_is_busy(void)
{
    SaveCtx* ctx = save_get_ctx();
    return ctx->writing;
}

void save_msg_draw(void)
{
    SaveCtx* ctx = save_get_ctx();
    int msg = ctx->shown_message;
    u32 anim = (sys_frame_count_get() / 10) % 3;
    int count;
    int arrow = 0;
    u16 buf[0x12C];
    f32 text_w;
    f32 text_h;
    f32 label1_w;
    f32 label2_w;
    GXColor shadow = { 0, 0, 0, 0x80 };
    f32 half_w = 0.0f;
    f32 half_h = 0.0f;
    f32 extra_w = 0.0f;
    f32 extra_h = 0.0f;
    f32 min_h;
    f32 right;
    f32 lx;
    f32 lx2;

    count = text_get_message(0x12C, buf, msg);
    text_measure(count, buf, &text_w, &text_h, 24.0f, 24.0f, 0.0f);
    if (ctx->choice == -1 || ctx->choice == 1) {
        min_h = 96.0f;
    } else {
        min_h = 96.0f;
    }
    if (min_h < text_h) {
        extra_h = text_h - min_h;
        half_h = extra_h / 2.0f;
    }
    if (504.0f < text_w) {
        extra_w = text_w - 504.0f;
        half_w = extra_w / 2.0f;
    }
    ui_draw_frame_alpha(1, 64.0f - half_w, 128.0f - half_h, 536.0f + extra_w, 200.0f + extra_h, 0x80);
    text_draw_codes_at(&shadow, count, buf, 2.0f + (80.0f - half_w), 2.0f + (144.0f - half_h));
    text_draw_codes_alpha_at(0x80, count, buf, 80.0f - half_w, 144.0f - half_h);

    if (ctx->choice == -1 || ctx->choice == 1) {
        right = 536.0f + (64.0f - half_w) + extra_w;
        if (ctx->state == 0x14) {
            text_measure(text_get_message(0x12C, buf, 0x5A8), buf, &label1_w, &text_h, 24.0f, 24.0f, 0.0f);
            lx = 198.0f - label1_w / 2.0f;
            if (lx < 24.0f + (64.0f - half_w)) {
                lx = 24.0f + (64.0f - half_w);
            }
            text_draw_msg_at(&shadow, 0x5A2, 2.0f + (lx - half_w), 2.0f + (256.0f + half_h));
            text_draw_msg_alpha_at(0x80, 0x5A8, (lx - half_w), (256.0f + half_h));
            text_measure(text_get_message(0x12C, buf, 0x5A9), buf, &label2_w, &text_h, 24.0f, 24.0f, 0.0f);
            lx2 = 466.0f - label2_w / 2.0f;
            if (right - 24.0f < lx2 + label2_w) {
                lx2 = (right - 24.0f) - label2_w;
            }
            text_draw_msg_at(&shadow, 0x5A3, 2.0f + (lx2 + half_w), 2.0f + (256.0f + half_h));
            text_draw_msg_alpha_at(0x80, 0x5A9, (lx2 + half_w), (256.0f + half_h));
        } else if (ctx->state == 0x28) {
            text_measure(text_get_message(0x12C, buf, 0x5AA), buf, &label1_w, &text_h, 24.0f, 24.0f, 0.0f);
            lx = 198.0f - label1_w / 2.0f;
            if (lx < 24.0f + (64.0f - half_w)) {
                lx = 24.0f + (64.0f - half_w);
            }
            text_draw_msg_at(&shadow, 0x5A2, 2.0f + (lx - half_w), 2.0f + (256.0f + half_h));
            text_draw_msg_alpha_at(0x80, 0x5AA, (lx - half_w), (256.0f + half_h));
            text_measure(text_get_message(0x12C, buf, 0x5AB), buf, &label2_w, &text_h, 24.0f, 24.0f, 0.0f);
            lx2 = 466.0f - label2_w / 2.0f;
            if (right - 24.0f < lx2 + label2_w) {
                lx2 = (right - 24.0f) - label2_w;
            }
            text_draw_msg_at(&shadow, 0x5A3, 2.0f + (lx2 + half_w), 2.0f + (256.0f + half_h));
            text_draw_msg_alpha_at(0x80, 0x5AB, (lx2 + half_w), (256.0f + half_h));
        } else {
            text_measure(text_get_message(0x12C, buf, 0x5A2), buf, &label1_w, &text_h, 24.0f, 24.0f, 0.0f);
            lx = 198.0f - label1_w / 2.0f;
            if (lx < 24.0f + (64.0f - half_w)) {
                lx = 24.0f + (64.0f - half_w);
            }
            text_draw_msg_at(&shadow, 0x5A2, 2.0f + (lx - half_w), 2.0f + (256.0f + half_h));
            text_draw_msg_alpha_at(0x80, 0x5A2, (lx - half_w), (256.0f + half_h));
            text_measure(text_get_message(0x12C, buf, 0x5A3), buf, &label2_w, &text_h, 24.0f, 24.0f, 0.0f);
            lx2 = 466.0f - label2_w / 2.0f;
            if (right - 24.0f < lx2 + label2_w) {
                lx2 = (right - 24.0f) - label2_w;
            }
            text_draw_msg_at(&shadow, 0x5A3, 2.0f + (lx2 + half_w), 2.0f + (256.0f + half_h));
            text_draw_msg_alpha_at(0x80, 0x5A3, (lx2 + half_w), (256.0f + half_h));
        }
    }
    if (ctx->state == 0x17) {
        if (ctx->mode == 2) {
            text_measure(text_get_message(0x12C, buf, 0x5AB), buf, &label1_w, &text_h, 24.0f, 24.0f, 0.0f);
            lx = 332.0f - label1_w / 2.0f;
            text_draw_msg_at(&shadow, 0x5A2, 2.0f + (lx - half_w), 2.0f + (256.0f + half_h));
            text_draw_msg_alpha_at(0x80, 0x5AB, (lx - half_w), (256.0f + half_h));
        } else {
            text_measure(text_get_message(0x12C, buf, 0x5A9), buf, &label1_w, &text_h, 24.0f, 24.0f, 0.0f);
            lx = 332.0f - label1_w / 2.0f;
            text_draw_msg_at(&shadow, 0x5A2, 2.0f + (lx - half_w), 2.0f + (256.0f + half_h));
            text_draw_msg_alpha_at(0x80, 0x5A9, (lx - half_w), (256.0f + half_h));
        }
        ui_draw_dashed_rect((int)((lx - 8.0f) - half_w), (int)(252.0f + half_h), (int)(16.0f + label1_w), 0x20, 0x80800080);
    }
    if (ctx->choice == 1) {
        ui_draw_dashed_rect((int)((lx - 8.0f) - half_w), (int)(252.0f + half_h), (int)(16.0f + label1_w), 0x20, 0x80800080);
    }
    if (ctx->choice == -1) {
        ui_draw_dashed_rect((int)((lx2 - 8.0f) + half_w), (int)(252.0f + half_h), (int)(16.0f + label2_w), 0x20, 0x80800080);
    }
    switch (ctx->shown_message) {
    case SAVE_MSG_FORMAT_ASK:
    case SAVE_MSG_SAVE_ASK:
    case SAVE_MSG_DELETE_ASK:
        ui_draw_icon_alpha(0, 6.0f + (108.0f + (12.0f + (80.0f - half_w))), 12.0f + (144.0f - half_h), -1.0f, -1.0f, 0x80);
        break;
    }
    switch (ctx->state) {
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1A:
        arrow = 1;
        break;
    case 6:
        if (ctx->sub == 0) {
            arrow = 1;
        }
        break;
    case 5:
        if (ctx->sub == 1) {
            arrow = 1;
        }
        break;
    case 0x28:
        arrow = 1;
        break;
    }
    if (arrow) {
        ui_draw_icon_alpha(anim + 0x4A, (600.0f + half_w) - 32.0f, (328.0f + half_h) - 24.0f, -1.0f, -1.0f, 0x80);
    }
}

int save_checksum(SaveCtx* ctx)
{
    u8* image;
    u8* area;
    u16* header;
    int sum;
#ifdef TARGET_PC
    int i; /* PC: the image can hold more than 0xFFFF halfwords (a 16-bit counter would never reach n) */
#else
    u16 i;
#endif
    u16 old;
    u16* p;
    int n;
    image = (u8*)ROUND_UP32(ctx + 1);
    area = image + ctx->icon_area_size;
    header = (u16*)ROUND_UP32(area);
    p = (u16*)(area + SAVEFILE_HEADER_AREA_SIZE);
    n = ctx->data_size >> 1;
    sum = 0;
    old = *header;
    *header = 0;
    for (i = 0; i < n; i++) {
        sum ^= *p;
        p++;
    }
    *header = sum ^ SAVEFILE_CHECKSUM_KEY;
    return (u16)(sum ^ SAVEFILE_CHECKSUM_KEY) == old;
}

int save_write(SaveCtx* ctx)
{
    int ret = 0;
    u8* image;
    u8* comment2;
    u8* banner;
    u8* area;
    u8* header;
    u8* data;
    int prev;
    int story;
    u32 size;
    DvdRequest* req;

    image = (u8*)ROUND_UP32(ctx + 1);
    comment2 = (u8*)ROUND_UP32(image + 0x20);
    banner = (u8*)ROUND_UP32(image + SAVEFILE_ICON_OFFSET);
    area = image + ctx->icon_area_size;
    header = (u8*)ROUND_UP32(area);
    data = area + SAVEFILE_HEADER_AREA_SIZE;
    ctx->message = SAVE_MSG_SAVING;
    if (ctx->step == 0 && ctx->substep == 0) {
        prev = dvd_loader_pause(1);
        story = game_get_story();
        if (story == 0) {
            req = dvd_request_queue_simple(0x40000000, "icon/card_y.bin", banner, -1, save_on_icon_loaded, NULL);
        } else if (story == 1) {
            req = dvd_request_queue_simple(0x40000000, "icon/card_s.bin", banner, -1, save_on_icon_loaded, NULL);
        } else {
            req = dvd_request_queue_simple(0x40000000, "icon/card_j.bin", banner, -1, save_on_icon_loaded, NULL);
        }
        if (req != NULL) {
            ctx->substep = 1;
        }
        dvd_loader_pause(prev);
    }
    if (ctx->step == 1) {
        ctx->card_result = CARDGetStatus(ctx->chan, ctx->file.fileNo, &ctx->stat);
        switch (ctx->card_result) {
        case CARD_RESULT_FATAL_ERROR:
            ctx->message = SAVE_MSG_FATAL;
            ret = 2;
            break;
        case CARD_RESULT_NOCARD:
            ctx->message = SAVE_MSG_NO_CARD;
            ret = 2;
            break;
        case CARD_RESULT_NOFILE:
            ctx->message = SAVE_MSG_NO_DATA;
            ret = 2;
            break;
        case CARD_RESULT_NOPERM:
            ctx->message = SAVE_MSG_SAVE_FAILED;
            ret = 2;
            break;
        case CARD_RESULT_READY:
            ctx->step = 2;
            ctx->substep = 0;
            break;
        case CARD_RESULT_BUSY:
            break;
        }
    }
    if (ctx->step == 2) {
        CARDSetCommentAddr(&ctx->stat, 0);
        CARDSetIconAddr(&ctx->stat, SAVEFILE_ICON_OFFSET);
        CARDSetBannerFormat(&ctx->stat, CARD_STAT_BANNER_RGB5A3);
        CARDSetIconFormat(&ctx->stat, 0, CARD_STAT_ICON_RGB5A3);
        CARDSetIconFormat(&ctx->stat, 1, CARD_STAT_ICON_RGB5A3);
        CARDSetIconFormat(&ctx->stat, 2, CARD_STAT_ICON_RGB5A3);
        CARDSetIconFormat(&ctx->stat, 3, CARD_STAT_ICON_RGB5A3);
        CARDSetIconFormat(&ctx->stat, 4, CARD_STAT_ICON_RGB5A3);
        CARDSetIconFormat(&ctx->stat, 5, CARD_STAT_ICON_NONE);
        CARDSetIconSpeed(&ctx->stat, 0, CARD_STAT_SPEED_SLOW);
        CARDSetIconSpeed(&ctx->stat, 1, CARD_STAT_SPEED_MIDDLE);
        CARDSetIconSpeed(&ctx->stat, 2, CARD_STAT_SPEED_SLOW);
        CARDSetIconSpeed(&ctx->stat, 3, CARD_STAT_SPEED_SLOW);
        CARDSetIconSpeed(&ctx->stat, 4, CARD_STAT_SPEED_SLOW);
        CARDSetIconSpeed(&ctx->stat, 5, CARD_STAT_SPEED_END);
        CARDSetIconAnim(&ctx->stat, CARD_STAT_ANIM_LOOP);
        ctx->step = 3;
    }
    if (ctx->step == 3) {
        ctx->card_result = CARDGetSectorSize(ctx->chan, &ctx->sector_size);
        switch (ctx->card_result) {
        case CARD_RESULT_FATAL_ERROR:
            ctx->message = SAVE_MSG_FATAL;
            ret = 2;
            break;
        case CARD_RESULT_NOCARD:
            ctx->message = SAVE_MSG_NO_CARD;
            ret = 2;
            break;
        case CARD_RESULT_WRONGDEVICE:
            break;
        case CARD_RESULT_READY:
            ctx->step = 4;
            break;
        }
    }
    if (ctx->step == 4) {
        if (ctx->substep == 0) {
            strcpy((char*)image, ctx->comment1);
            strcpy((char*)comment2, ctx->comment2);
            memcpy(data, ctx->data, ctx->data_size);
#ifdef TARGET_PC
            port_save_image_out(data, ctx->data_size);
#endif
            save_checksum(ctx);
            ((SaveFileHeader*)header)->version = SAVEFILE_VERSION;
            size = (ctx->file_size + (ctx->sector_size - 1)) & ~(ctx->sector_size - 1);
            ctx->detach_fired = 0;
            ctx->callback_fired = 0;
            ctx->async_result = CARDWriteAsync(&ctx->file, image, size, 0, save_card_cb);
            if (ctx->async_result == 0) {
                ctx->substep = 1;
            } else if (ctx->async_result != CARD_RESULT_BUSY) {
                ctx->substep = 1;
                ctx->card_result = ctx->async_result;
                ctx->callback_fired = 1;
            }
        }
        if (ctx->substep == 1 && ctx->callback_fired != 0) {
            switch (ctx->card_result) {
            case CARD_RESULT_FATAL_ERROR:
                ctx->message = SAVE_MSG_FATAL;
                ret = 2;
                break;
            case CARD_RESULT_NOCARD:
                ctx->message = SAVE_MSG_NO_CARD;
                ret = 2;
                break;
            case CARD_RESULT_NOFILE:
                ctx->message = SAVE_MSG_SAVE_FAILED;
                ret = 2;
                break;
            case CARD_RESULT_NOPERM:
                ctx->message = SAVE_MSG_SAVE_FAILED;
                ret = 2;
                break;
            case CARD_RESULT_IOERROR:
                ctx->message = SAVE_MSG_DAMAGED;
                ret = 2;
                break;
            case CARD_RESULT_LIMIT:
                ctx->message = SAVE_MSG_SAVE_FAILED;
                ret = 2;
                break;
            case CARD_RESULT_CANCELED:
                ctx->message = SAVE_MSG_SAVE_FAILED;
                ret = 2;
                break;
            case CARD_RESULT_READY:
                ctx->step = 5;
                ctx->substep = 0;
                break;
            case CARD_RESULT_BUSY:
                break;
            }
        }
    }
    if (ctx->step == 5) {
        if (ctx->substep == 0) {
            ctx->detach_fired = 0;
            ctx->callback_fired = 0;
            ctx->async_result = CARDSetStatusAsync(ctx->chan, ctx->file.fileNo, &ctx->stat, save_card_cb);
            if (ctx->async_result == 0) {
                ctx->substep = 1;
            } else if (ctx->async_result != CARD_RESULT_BUSY) {
                ctx->substep = 1;
                ctx->card_result = ctx->async_result;
                ctx->callback_fired = 1;
            }
        }
        if (ctx->substep == 1 && ctx->callback_fired != 0) {
            switch (ctx->card_result) {
            case CARD_RESULT_FATAL_ERROR:
                ctx->message = SAVE_MSG_FATAL;
                ret = 2;
                break;
            case CARD_RESULT_NOCARD:
                ctx->message = SAVE_MSG_NO_CARD;
                ret = 2;
                break;
            case CARD_RESULT_NOFILE:
                ctx->message = SAVE_MSG_NO_DATA;
                ret = 2;
                break;
            case CARD_RESULT_NOPERM:
                ctx->message = SAVE_MSG_SAVE_FAILED;
                ret = 2;
                break;
            case CARD_RESULT_IOERROR:
                ctx->message = SAVE_MSG_DAMAGED;
                ret = 2;
                break;
            case CARD_RESULT_READY:
                ctx->message = SAVE_MSG_SAVED;
                ret = 1;
                ctx->step = 0;
                ctx->substep = 0;
                break;
            case CARD_RESULT_BUSY:
                break;
            }
        }
    }
    return ret;
}

void save_on_icon_loaded(DvdRequest* req, int ok)
{
    SaveCtx* ctx = save_get_ctx();
    if (ok) {
        ctx->step = 1;
        ctx->substep = 0;
    } else {
        ctx->step = 0;
        ctx->substep = 0;
    }
}

int save_card_close(SaveCtx* ctx)
{
    int ret = 0;
    if (ctx->step == 0) {
        if (ctx->file_open != 0) {
            ctx->card_result = CARDClose(&ctx->file);
            switch (ctx->card_result) {
            case CARD_RESULT_FATAL_ERROR:
                ctx->message = SAVE_MSG_FATAL;
                ret = 2;
                break;
            case CARD_RESULT_NOCARD:
                ctx->message = SAVE_MSG_NO_CARD;
                ret = 2;
                break;
            case CARD_RESULT_WRONGDEVICE:
                break;
            case CARD_RESULT_READY:
                ctx->step = 1;
                break;
            }
        } else {
            ctx->step = 1;
        }
    }
    if (ctx->step == 1) {
        ctx->card_result = CARDUnmount(ctx->chan);
        switch (ctx->card_result) {
        case CARD_RESULT_FATAL_ERROR:
            ctx->message = SAVE_MSG_FATAL;
            ret = 2;
            break;
        case CARD_RESULT_NOCARD:
            ctx->step = 0;
            ret = 1;
            break;
        case CARD_RESULT_WRONGDEVICE:
            break;
        case CARD_RESULT_READY:
            ctx->step = 0;
            ret = 1;
            break;
        }
    }
    return ret;
}

int save_card_delete(SaveCtx* ctx)
{
    int ret = 0;
    ctx->message = SAVE_MSG_DELETING;
    if (ctx->substep == 0) {
        ctx->detach_fired = 0;
        ctx->callback_fired = 0;
        ctx->async_result = CARDDeleteAsync(ctx->chan, ctx->file_name, save_card_cb);
        if (ctx->async_result == 0) {
            ctx->substep = 1;
        } else if (ctx->async_result != CARD_RESULT_BUSY) {
            ctx->substep = 1;
            ctx->card_result = ctx->async_result;
            ctx->callback_fired = 1;
        }
    }
    if (ctx->substep == 1 && ctx->callback_fired != 0) {
        switch (ctx->card_result) {
        case CARD_RESULT_FATAL_ERROR:
            ctx->message = SAVE_MSG_FATAL;
            ret = 2;
            break;
        case CARD_RESULT_NOCARD:
            ctx->message = SAVE_MSG_NO_CARD;
            ret = 2;
            break;
        case CARD_RESULT_IOERROR:
            ctx->message = SAVE_MSG_DAMAGED;
            ret = 2;
            break;
        case CARD_RESULT_READY:
            ctx->message = SAVE_MSG_DELETED;
            ret = 1;
            ctx->step = 0;
            ctx->substep = 0;
            break;
        case CARD_RESULT_WRONGDEVICE:
            break;
        }
    }
    return ret;
}

int save_card_create(SaveCtx* ctx)
{
    int ret = 0;
    u32 size;
    ctx->message = SAVE_MSG_SAVING;
    if (ctx->step == 0) {
        ctx->card_result = CARDGetSectorSize(ctx->chan, &ctx->sector_size);
        switch (ctx->card_result) {
        case CARD_RESULT_FATAL_ERROR:
            ctx->message = SAVE_MSG_FATAL;
            ret = 2;
            break;
        case CARD_RESULT_NOCARD:
            ctx->message = SAVE_MSG_NO_CARD;
            ret = 2;
            break;
        case CARD_RESULT_WRONGDEVICE:
            break;
        case CARD_RESULT_READY:
            ctx->step = 1;
            break;
        }
    }
    if (ctx->step == 1) {
        if (ctx->substep == 0) {
            size = (ctx->file_size + (ctx->sector_size - 1)) & ~(ctx->sector_size - 1);
            ctx->detach_fired = 0;
            ctx->callback_fired = 0;
            ctx->async_result = CARDCreateAsync(ctx->chan, ctx->file_name, size, &ctx->file, save_card_cb);
            if (ctx->async_result == 0) {
                ctx->substep = 1;
            } else if (ctx->async_result != CARD_RESULT_BUSY) {
                ctx->substep = 1;
                ctx->card_result = ctx->async_result;
                ctx->callback_fired = 1;
            }
        }
        if (ctx->substep == 1 && ctx->callback_fired != 0) {
            switch (ctx->card_result) {
            case CARD_RESULT_FATAL_ERROR:
                ctx->message = SAVE_MSG_FATAL;
                ret = 2;
                break;
            case CARD_RESULT_NOCARD:
                ctx->message = SAVE_MSG_NO_CARD;
                ret = 2;
                break;
            case CARD_RESULT_EXIST:
                ctx->message = SAVE_MSG_SAVE_FAILED;
                ret = 2;
                break;
            case CARD_RESULT_NOENT:
                ctx->message = SAVE_MSG_NO_SPACE;
                ret = 2;
                break;
            case CARD_RESULT_INSSPACE:
                ctx->message = SAVE_MSG_NO_SPACE;
                ret = 2;
                break;
            case CARD_RESULT_NAMETOOLONG:
                ctx->message = SAVE_MSG_SAVE_FAILED;
                ret = 2;
                break;
            case CARD_RESULT_IOERROR:
                ctx->message = SAVE_MSG_DAMAGED;
                ret = 2;
                break;
            case CARD_RESULT_READY:
                ret = 1;
                ctx->step = 0;
                ctx->substep = 0;
                break;
            case CARD_RESULT_BROKEN:
            case CARD_RESULT_NOFILE:
            case CARD_RESULT_WRONGDEVICE:
                break;
            }
        }
    }
    return ret;
}

int save_card_format(SaveCtx* ctx)
{
    int ret = 0;
    ctx->message = SAVE_MSG_FORMATTING;
    if (ctx->substep == 0) {
        ctx->detach_fired = 0;
        ctx->callback_fired = 0;
        ctx->async_result = CARDFormatAsync(ctx->chan, save_card_cb);
        if (ctx->async_result == 0) {
            ctx->substep = 1;
        } else if (ctx->async_result != CARD_RESULT_BUSY) {
            ctx->substep = 1;
            ctx->card_result = ctx->async_result;
            ctx->callback_fired = 1;
        }
    }
    if (ctx->substep == 1 && ctx->callback_fired != 0) {
        switch (ctx->card_result) {
        case CARD_RESULT_FATAL_ERROR:
            ctx->message = SAVE_MSG_FATAL;
            ret = 2;
            break;
        case CARD_RESULT_NOCARD:
            ctx->message = SAVE_MSG_NO_CARD;
            ret = 2;
            break;
        case CARD_RESULT_IOERROR:
            ctx->message = SAVE_MSG_DAMAGED;
            ret = 2;
            break;
        case CARD_RESULT_READY:
            ctx->message = SAVE_MSG_FORMATTED;
            ret = 1;
            ctx->step = 0;
            ctx->substep = 0;
            break;
        case CARD_RESULT_WRONGDEVICE:
            break;
        }
    }
    return ret;
}

int save_card_check_space(SaveCtx* ctx)
{
    int ret = 0;
    ctx->message = SAVE_MSG_CHECKING;
    ctx->card_result = CARDFreeBlocks(ctx->chan, &ctx->free_bytes, &ctx->free_files);
    switch (ctx->card_result) {
    case CARD_RESULT_FATAL_ERROR:
        ctx->message = SAVE_MSG_FATAL;
        ret = 2;
        break;
    case CARD_RESULT_NOCARD:
        ctx->message = SAVE_MSG_NO_CARD;
        ret = 2;
        break;
    case CARD_RESULT_READY:
#ifdef TARGET_PC
        /* PC: the room the file needs (its size rounded up to the sector), not the console's three blocks */
        if (ctx->free_bytes >= (s32) ((ctx->file_size + (ctx->sector_size - 1)) & ~(ctx->sector_size - 1)) && ctx->free_files >= 1) {
#else
        if (ctx->free_bytes >= 0x6000 && ctx->free_files >= 1) {
#endif
            ret = 1;
        } else {
            ctx->message = SAVE_MSG_NO_SPACE;
            ret = 2;
        }
        break;
    case CARD_RESULT_BROKEN:
        ctx->message = SAVE_MSG_NEEDS_FORMAT;
        ret = 2;
        break;
    case CARD_RESULT_WRONGDEVICE:
        break;
    }
    return ret;
}

int save_read(SaveCtx* ctx)
{
    int ret = 0;
    u8* image;
    u8* area;
    u8* header;
    u8* data;

    image = (u8*)ROUND_UP32(ctx + 1);
    area = image + ctx->icon_area_size;
    header = (u8*)ROUND_UP32(area);
    data = area + SAVEFILE_HEADER_AREA_SIZE;
    ctx->message = SAVE_MSG_LOADING;
    if (ctx->step == 0) {
        if (ctx->substep == 0) {
            ctx->detach_fired = 0;
            ctx->callback_fired = 0;
            ctx->async_result = CARDReadAsync(&ctx->file, header, ctx->data_size_aligned + SAVEFILE_HEADER_AREA_SIZE,
                                              ctx->icon_area_size, save_card_cb);
            if (ctx->async_result == 0) {
                ctx->substep = 1;
            } else if (ctx->async_result != CARD_RESULT_BUSY) {
                ctx->substep = 1;
                ctx->card_result = ctx->async_result;
                ctx->callback_fired = 1;
            }
        }
        if (ctx->substep == 1 && ctx->callback_fired != 0) {
            switch (ctx->card_result) {
            case CARD_RESULT_FATAL_ERROR:
                ctx->message = SAVE_MSG_FATAL;
                ret = 2;
                break;
            case CARD_RESULT_NOCARD:
                ctx->message = SAVE_MSG_NO_CARD;
                ret = 2;
                break;
            case CARD_RESULT_NOFILE:
                ctx->message = SAVE_MSG_NO_DATA;
                break;
            case CARD_RESULT_NOPERM:
                ctx->message = SAVE_MSG_LOAD_FAILED;
                ret = 2;
                break;
            case CARD_RESULT_LIMIT:
                ctx->message = SAVE_MSG_LOAD_FAILED;
                ret = 2;
                break;
            case CARD_RESULT_CANCELED:
                ctx->message = SAVE_MSG_LOAD_FAILED;
                ret = 2;
                break;
            case CARD_RESULT_READY:
                ctx->message = SAVE_MSG_LOADED;
                ret = 1;
                ctx->step = 0;
                ctx->substep = 0;
#ifdef TARGET_PC
                if (port_save_image_in(ctx, header, data)) {
#else
                if (save_checksum(ctx)) {
#endif
                    if (((SaveFileHeader*)header)->version == SAVEFILE_VERSION) {
                        memcpy(ctx->data, data, ctx->data_size);
                    } else {
                        ctx->message = SAVE_MSG_DATA_CORRUPT;
                        ret = 2;
                    }
                } else {
                    ctx->message = SAVE_MSG_DATA_CORRUPT;
                    ret = 2;
                }
                break;
            case CARD_RESULT_WRONGDEVICE:
                break;
            }
        }
    }
    return ret;
}

int save_card_open(SaveCtx* ctx)
{
    int ret = 0;
    ctx->message = SAVE_MSG_CHECKING;
    ctx->card_result = CARDOpen(ctx->chan, ctx->file_name, &ctx->file);
    switch (ctx->card_result) {
    case CARD_RESULT_FATAL_ERROR:
        ctx->message = SAVE_MSG_FATAL;
        ret = 2;
        break;
    case CARD_RESULT_NOCARD:
        ctx->message = SAVE_MSG_NO_CARD;
        ret = 2;
        break;
    case CARD_RESULT_NOFILE:
        ctx->message = SAVE_MSG_NO_DATA;
        ret = 2;
        break;
    case CARD_RESULT_NOPERM:
        ctx->message = SAVE_MSG_LOAD_FAILED;
        ret = 2;
        break;
    case CARD_RESULT_BROKEN:
        ctx->message = SAVE_MSG_NEEDS_FORMAT;
        ret = 2;
        break;
    case CARD_RESULT_READY:
        ret = 1;
        ctx->file_open = 1;
        break;
    case CARD_RESULT_IOERROR:
    case CARD_RESULT_BUSY:
        break;
    }
    return ret;
}

int save_card_mount(SaveCtx* ctx)
{
    int ret = 0;
    if (ctx->step == 0) {
        ctx->card_result = CARDProbeEx(ctx->chan, &ctx->mem_size, (s32*)&ctx->sector_size);
        switch (ctx->card_result) {
        case CARD_RESULT_FATAL_ERROR:
            ctx->message = SAVE_MSG_FATAL;
            ret = 2;
            break;
        case CARD_RESULT_NOCARD:
            ctx->message = SAVE_MSG_NO_CARD;
            ret = 2;
            ctx->retry = 1;
            break;
        case CARD_RESULT_WRONGDEVICE:
            ctx->message = SAVE_MSG_WRONG_DEVICE;
            ret = 2;
            break;
        case CARD_RESULT_READY:
            if (ctx->sector_size == 0x2000) {
                if (ctx->retry == 1) {
                    ctx->retry = 2;
                    ret = 1;
                    ctx->step = 0;
                    ctx->substep = 0;
                } else {
                    ctx->step = 1;
                    ctx->substep = 0;
                }
            } else {
                ctx->message = SAVE_MSG_BAD_SECTOR;
                ret = 2;
            }
            break;
        }
    }
    if (ctx->step == 1) {
        if (ctx->substep == 0) {
            ctx->detach_fired = 0;
            ctx->callback_fired = 0;
            ctx->detach_result = 0;
            ctx->async_result = CARDMountAsync(ctx->chan, ctx, save_card_detach_cb, save_card_cb);
            if (ctx->async_result == 0) {
                ctx->substep = 1;
            } else if (ctx->async_result != CARD_RESULT_BUSY) {
                ctx->substep = 1;
                ctx->card_result = ctx->async_result;
                ctx->callback_fired = 1;
            }
        }
        if (ctx->substep == 1) {
            if (ctx->detach_fired != 0 && ctx->detach_result == CARD_RESULT_NOCARD) {
                ctx->retry = 1;
                ctx->card_result = ctx->detach_result;
                ctx->message = SAVE_MSG_NO_CARD;
                ret = 2;
                ctx->step = 0;
                ctx->substep = 0;
            } else if (ctx->callback_fired != 0) {
                switch (ctx->card_result) {
                case CARD_RESULT_FATAL_ERROR:
                    ctx->message = SAVE_MSG_FATAL;
                    ret = 2;
                    break;
                case CARD_RESULT_WRONGDEVICE:
                    ctx->message = SAVE_MSG_WRONG_DEVICE;
                    ret = 2;
                    break;
                case CARD_RESULT_NOCARD:
                    ctx->message = SAVE_MSG_NO_CARD;
                    ctx->retry = 1;
                    ret = 2;
                    break;
                case CARD_RESULT_IOERROR:
                    ctx->message = SAVE_MSG_DAMAGED;
                    ret = 2;
                    break;
                case CARD_RESULT_BROKEN:
                    ctx->step = 2;
                    ctx->substep = 0;
                    break;
                case CARD_RESULT_ENCODING:
                    ret = 2;
                    break;
                case CARD_RESULT_READY:
                    ctx->step = 2;
                    ctx->substep = 0;
                    break;
                case CARD_RESULT_BUSY:
                    break;
                }
            }
        }
    }
    if (ctx->step == 2) {
        if (ctx->substep == 0) {
            ctx->detach_fired = 0;
            ctx->callback_fired = 0;
            ctx->async_result = CARDCheckAsync(ctx->chan, save_card_cb);
            if (ctx->async_result == 0) {
                ctx->substep = 1;
            } else if (ctx->async_result != CARD_RESULT_BUSY) {
                ctx->substep = 1;
                ctx->card_result = ctx->async_result;
                ctx->callback_fired = 1;
            }
        }
        if (ctx->substep == 1 && ctx->callback_fired != 0) {
            switch (ctx->card_result) {
            case CARD_RESULT_FATAL_ERROR:
                ctx->message = SAVE_MSG_FATAL;
                ret = 2;
                break;
            case CARD_RESULT_NOCARD:
                ctx->message = SAVE_MSG_NO_CARD;
                ctx->retry = 1;
                ret = 2;
                break;
            case CARD_RESULT_BROKEN:
                ret = 2;
                break;
            case CARD_RESULT_ENCODING:
                ret = 2;
                break;
            case CARD_RESULT_IOERROR:
                ctx->message = SAVE_MSG_DAMAGED;
                ret = 2;
                break;
            case CARD_RESULT_READY:
                if (ctx->retry == 1) {
                    ctx->retry = 2;
                }
                ctx->step = 0;
                ret = 1;
                ctx->substep = 0;
                break;
            case CARD_RESULT_BUSY:
                break;
            }
        }
    }
    return ret;
}

int save_card_mount_first(SaveCtx* ctx)
{
    int ret = 0;
    ctx->message = SAVE_MSG_CHECKING;
    if (ctx->step == 0) {
        ctx->card_result = CARDProbeEx(ctx->chan, &ctx->mem_size, (s32*)&ctx->sector_size);
        switch (ctx->card_result) {
        case CARD_RESULT_FATAL_ERROR:
            ctx->message = SAVE_MSG_FATAL;
            ret = 2;
            break;
        case CARD_RESULT_NOCARD:
            ctx->message = SAVE_MSG_NO_CARD;
            ret = 2;
            break;
        case CARD_RESULT_WRONGDEVICE:
            ctx->message = SAVE_MSG_WRONG_DEVICE;
            ret = 2;
            break;
        case CARD_RESULT_READY:
            if (ctx->sector_size == 0x2000) {
                ctx->step = 1;
                ctx->substep = 0;
            } else {
                ctx->message = SAVE_MSG_BAD_SECTOR;
                ret = 2;
            }
            break;
        }
    }
    if (ctx->step == 1) {
        if (ctx->substep == 0) {
            ctx->detach_fired = 0;
            ctx->callback_fired = 0;
            ctx->detach_result = 0;
            ctx->async_result = CARDMountAsync(ctx->chan, ctx, save_card_detach_cb, save_card_cb);
            if (ctx->async_result == 0) {
                ctx->substep = 1;
            } else if (ctx->async_result != CARD_RESULT_BUSY) {
                ctx->substep = 1;
                ctx->card_result = ctx->async_result;
                ctx->callback_fired = 1;
            }
        }
        if (ctx->substep == 1) {
            if (ctx->detach_fired != 0 && ctx->detach_result == CARD_RESULT_NOCARD) {
                ctx->card_result = ctx->detach_result;
                ctx->message = SAVE_MSG_NO_CARD;
                ctx->step = 0;
                ctx->substep = 0;
                ret = 2;
            } else if (ctx->callback_fired != 0) {
                switch (ctx->card_result) {
                case CARD_RESULT_FATAL_ERROR:
                    ctx->message = SAVE_MSG_FATAL;
                    ret = 2;
                    break;
                case CARD_RESULT_WRONGDEVICE:
                    ctx->message = SAVE_MSG_WRONG_DEVICE;
                    ret = 2;
                    break;
                case CARD_RESULT_NOCARD:
                    ctx->message = SAVE_MSG_NO_CARD;
                    ret = 2;
                    break;
                case CARD_RESULT_IOERROR:
                    ctx->message = SAVE_MSG_DAMAGED;
                    ret = 2;
                    break;
                case CARD_RESULT_BROKEN:
                    ctx->step = 2;
                    ctx->substep = 0;
                    break;
                case CARD_RESULT_ENCODING:
                    ctx->message = SAVE_MSG_NEEDS_FORMAT;
                    ret = 2;
                    break;
                case CARD_RESULT_READY:
                    ctx->step = 2;
                    ctx->substep = 0;
                    break;
                case CARD_RESULT_BUSY:
                    break;
                }
            }
        }
    }
    if (ctx->step == 2) {
        if (ctx->substep == 0) {
            ctx->detach_fired = 0;
            ctx->callback_fired = 0;
            ctx->async_result = CARDCheckAsync(ctx->chan, save_card_cb);
            if (ctx->async_result == 0) {
                ctx->substep = 1;
            } else if (ctx->async_result != CARD_RESULT_BUSY) {
                ctx->substep = 1;
                ctx->card_result = ctx->async_result;
                ctx->callback_fired = 1;
            }
        }
        if (ctx->substep == 1 && ctx->callback_fired != 0) {
            switch (ctx->card_result) {
            case CARD_RESULT_FATAL_ERROR:
                ctx->message = SAVE_MSG_FATAL;
                ret = 2;
                break;
            case CARD_RESULT_NOCARD:
                ctx->message = SAVE_MSG_NO_CARD;
                ret = 2;
                break;
            case CARD_RESULT_BROKEN:
                ctx->message = SAVE_MSG_NEEDS_FORMAT;
                ret = 2;
                break;
            case CARD_RESULT_ENCODING:
                ctx->message = SAVE_MSG_NEEDS_FORMAT;
                ret = 2;
                break;
            case CARD_RESULT_IOERROR:
                ctx->message = SAVE_MSG_DAMAGED;
                ret = 2;
                break;
            case CARD_RESULT_READY:
                ctx->step = 0;
                ret = 1;
                ctx->substep = 0;
                break;
            case CARD_RESULT_BUSY:
                break;
            }
        }
    }
    return ret;
}

int save_flow_save(int mode)
{
    SaveCtx* ctx = save_get_ctx();
    int ret = 0;
    int msg;
    int r;

    msg = ctx->shown_message;
    if (ctx->state == 0) {
        save_ctx_init();
        ctx->mode = 1;
        ctx->state = 1;
    }
    ctx->writing = 0;
    if (ctx->state == 1) {
        r = save_card_mount_first(ctx);
        msg = ctx->message;
        if (r == 1) {
            ctx->state = 2;
            ctx->step = 0;
            ctx->substep = 0;
        } else if (r == 2) {
            switch (ctx->card_result) {
            case CARD_RESULT_BROKEN:
            case CARD_RESULT_ENCODING:
                ctx->state = 0x14;
                break;
            default:
                ctx->state = 0x17;
                break;
            }
            ctx->step = 0;
            ctx->substep = 0;
            snd_play(SE_ERROR);
        }
    } else if (ctx->state == 2) {
        r = save_card_open(ctx);
        msg = ctx->message;
        if (r == 1) {
            ctx->state = 0x15;
            ctx->step = 0;
            ctx->substep = 0;
        } else if (r == 2) {
            switch (ctx->card_result) {
            case CARD_RESULT_NOFILE:
                ctx->state = 4;
                msg = SAVE_MSG_CHECKING;
                break;
            case CARD_RESULT_BROKEN:
                ctx->state = 0x14;
                snd_play(SE_ERROR);
                break;
            case CARD_RESULT_IOERROR:
            default:
                ctx->state = 0x17;
                snd_play(SE_ERROR);
                break;
            }
            ctx->step = 0;
            ctx->substep = 0;
        }
    } else if (ctx->state == 4) {
        r = save_card_check_space(ctx);
        msg = ctx->message;
        if (r == 1) {
            ctx->state = 6;
            ctx->step = 0;
            ctx->substep = 0;
        } else if (r == 2) {
            switch (ctx->card_result) {
            case CARD_RESULT_BROKEN:
                ctx->state = 0x14;
                break;
            case CARD_RESULT_READY:
                ctx->state = 0x17;
                break;
            default:
                ctx->state = 0x17;
                break;
            }
            ctx->step = 0;
            ctx->substep = 0;
            snd_play(SE_ERROR);
        }
    } else if (ctx->state == 6) {
        if (ctx->sub == 0) {
            msg = SAVE_MSG_SAVE_ASK;
            r = save_card_mount(ctx);
            if (r == 1) {
                ctx->step = 0;
                ctx->substep = 0;
            } else if (r == 2) {
                msg = ctx->message;
                ctx->state = 0x17;
                ctx->step = 0;
                ctx->substep = 0;
                snd_play(SE_ERROR);
            }
            if (TRIGGER(PAD_BUTTON_A)) {
                ctx->sub = 1;
                ctx->step = 0;
                ctx->substep = 0;
                snd_play(SE_DECIDE);
            } else if (TRIGGER(PAD_BUTTON_B)) {
                ctx->state = 0xB;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = 0;
                snd_play(SE_CANCEL);
            }
        } else {
            ctx->writing = 1;
            r = save_card_create(ctx);
            msg = ctx->message;
            if (r == 1) {
                ctx->state = 8;
                ctx->sub = 1;
                ctx->step = 0;
                ctx->substep = 0;
            } else if (r == 2) {
                ctx->state = 0x17;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = 0;
                snd_play(SE_ERROR);
            }
        }
    } else if (ctx->state == 8) {
        ctx->writing = 1;
        r = save_write(ctx);
        msg = ctx->message;
        if (r == 1) {
            ctx->state = 0x19;
            ctx->sub = 0;
            ctx->step = 0;
            ctx->substep = 0;
            snd_play(SE_DONE);
        } else if (r == 2) {
            ctx->state = 0x17;
            ctx->sub = 0;
            ctx->step = 0;
            ctx->substep = 0;
            snd_play(SE_ERROR);
        }
    } else if (ctx->state == 5) {
        if (ctx->sub == 0) {
            r = save_card_format(ctx);
            msg = ctx->message;
            if (r == 1) {
                ctx->step = 0;
                ctx->substep = 0;
                ctx->sub = 1;
            } else if (r == 2) {
                ctx->state = 0x17;
                ctx->step = 0;
                ctx->substep = 0;
                ctx->sub = 0;
                snd_play(SE_ERROR);
            }
        } else {
            r = save_card_mount(ctx);
            if (TRIGGER(PAD_BUTTON_A)) {
                ctx->state = 6;
                ctx->step = 0;
                ctx->substep = 0;
                ctx->sub = 0;
                snd_play(SE_DECIDE);
            }
            if (r == 1) {
                ctx->step = 0;
                ctx->substep = 0;
            } else if (r == 2) {
                msg = ctx->message;
                ctx->state = 0x17;
                ctx->step = 0;
                ctx->substep = 0;
                snd_play(SE_ERROR);
            }
        }
    } else if (ctx->state == 0x14) {
        r = save_card_mount(ctx);
        if (ctx->sub == 0) {
            ctx->choice = -1;
            msg = SAVE_MSG_NEEDS_FORMAT;
            ctx->sub = 1;
        } else if (ctx->sub == 1) {
            msg = SAVE_MSG_NEEDS_FORMAT;
            if (TRIGGER(PAD_BUTTON_LEFT) || TRIGGER(PAD_STICK_LEFT)) {
                ctx->choice = 1;
                snd_play(SE_CURSOR);
            } else if (TRIGGER(PAD_BUTTON_RIGHT) || TRIGGER(PAD_STICK_RIGHT)) {
                ctx->choice = -1;
                snd_play(SE_CURSOR);
            }
            if (TRIGGER(PAD_BUTTON_A)) {
                if (ctx->choice == 1) {
                    ctx->sub = 2;
                    snd_play(SE_DECIDE);
                } else if (ctx->choice == -1) {
                    ctx->state = 0xB;
                    ctx->sub = 0;
                    ctx->step = 0;
                    ctx->substep = 0;
                    snd_play(SE_CANCEL);
                }
                ctx->choice = 0;
            }
            if (TRIGGER(PAD_BUTTON_B)) {
                ctx->state = 0xB;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = 0;
                ctx->choice = 0;
                snd_play(SE_CANCEL);
            }
        } else if (ctx->sub == 2) {
            msg = SAVE_MSG_FORMAT_ASK;
            if (TRIGGER(PAD_BUTTON_A)) {
                ctx->state = 5;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = 0;
                snd_play(SE_DECIDE);
            } else if (TRIGGER(PAD_BUTTON_B)) {
                ctx->state = 0xB;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = 0;
                snd_play(SE_CANCEL);
            }
        }
        if (r == 1) {
            ctx->step = 0;
            ctx->substep = 0;
        } else if (r == 2) {
            switch (ctx->card_result) {
            case CARD_RESULT_NOCARD:
                ctx->state = 0x17;
                msg = ctx->message;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = 0;
                snd_play(SE_ERROR);
                ctx->choice = 0;
                break;
            }
            if (ctx->detach_result == CARD_RESULT_NOCARD) {
                ctx->state = 0x17;
                msg = ctx->message;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = 0;
                snd_play(SE_ERROR);
                ctx->choice = 0;
            }
        }
    } else if (ctx->state == 0x15) {
        msg = SAVE_MSG_OVERWRITE_ASK;
        r = save_card_mount(ctx);
        if (ctx->sub == 0) {
            ctx->choice = -1;
            ctx->sub = 1;
            ctx->step = 0;
            ctx->substep = 0;
        } else {
            if (TRIGGER(PAD_BUTTON_LEFT) || TRIGGER(PAD_STICK_LEFT)) {
                ctx->choice = 1;
                snd_play(SE_CURSOR);
            } else if (TRIGGER(PAD_BUTTON_RIGHT) || TRIGGER(PAD_STICK_RIGHT)) {
                ctx->choice = -1;
                snd_play(SE_CURSOR);
            }
            if (TRIGGER(PAD_BUTTON_A)) {
                if (ctx->choice == 1) {
                    ctx->state = 8;
                    snd_play(SE_DECIDE);
                } else if (ctx->choice == -1) {
                    ctx->state = 0xB;
                    snd_play(SE_CANCEL);
                }
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = 0;
                ctx->choice = 0;
            }
            if (TRIGGER(PAD_BUTTON_B)) {
                ctx->state = 0xB;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = 0;
                ctx->choice = 0;
                snd_play(SE_CANCEL);
            }
        }
        if (r == 1) {
            ctx->step = 0;
            ctx->substep = 0;
        } else if (r == 2) {
            msg = ctx->message;
            ctx->state = 0x17;
            ctx->sub = 0;
            ctx->step = 0;
            ctx->substep = 0;
            ctx->choice = 0;
            snd_play(SE_ERROR);
        }
    } else if (ctx->state == 0x17) {
        r = save_card_mount(ctx);
        if (r == 1) {
            ctx->step = 0;
            ctx->substep = 0;
            ctx->sub = 0;
            if (ctx->retry == 2) {
                ctx->retry = 0;
                ctx->state = 1;
            }
        } else if (r == 2) {
            msg = ctx->message;
            ctx->step = 0;
            ctx->substep = 0;
        }
        if (TRIGGER(PAD_BUTTON_A)) {
            ctx->state = 0xB;
            ctx->step = 0;
            ctx->substep = 0;
            snd_play(SE_DECIDE);
        }
    } else if (ctx->state == 0x19) {
        if (TRIGGER(PAD_BUTTON_A)) {
            ctx->state = 0xA;
            ctx->step = 0;
            ctx->substep = 0;
            snd_play(SE_DECIDE);
        }
    } else if (ctx->state == 0x16) {
        msg = mode == 1 ? 0x650 : 0x649;
        if (ctx->sub == 0) {
            ctx->choice = -1;
            ctx->sub = 1;
        } else {
            if (TRIGGER(PAD_BUTTON_LEFT) || TRIGGER(PAD_STICK_LEFT)) {
                ctx->choice = 1;
                snd_play(SE_CURSOR);
            } else if (TRIGGER(PAD_BUTTON_RIGHT) || TRIGGER(PAD_STICK_RIGHT)) {
                ctx->choice = -1;
                snd_play(SE_CURSOR);
            }
            if (TRIGGER(PAD_BUTTON_A)) {
                if (ctx->choice == 1) {
                    ctx->sub = 0;
                    ret = SAVE_FLOW_DONE;
                    ctx->step = 0;
                    ctx->substep = 0;
                    ctx->choice = 0;
                    ctx->state = 0;
                    snd_play(SE_DECIDE);
                } else if (ctx->choice == -1) {
                    ctx->state = 1;
                    ctx->sub = 0;
                    ctx->step = 0;
                    ctx->substep = 0;
                    ctx->choice = 0;
                    snd_play(SE_CANCEL);
                }
            }
            if (TRIGGER(PAD_BUTTON_B)) {
                ctx->state = 1;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = 0;
                ctx->choice = 0;
                snd_play(SE_CANCEL);
            }
        }
    }
    if (ctx->state == 0xA || ctx->state == 0xB) {
        r = save_card_close(ctx);
        if (r == 1) {
            if (ctx->state == 0xA) {
                ctx->sub = 0;
                ret = SAVE_FLOW_DONE;
                ctx->step = 0;
                ctx->substep = 0;
                ctx->state = 0;
            } else if (mode == 0) {
                ctx->sub = 0;
                ret = SAVE_FLOW_DONE;
                ctx->step = 0;
                ctx->substep = 0;
                ctx->state = 0;
            } else {
                ctx->sub = 0;
                ret = 0;
                ctx->step = 0;
                ctx->substep = 0;
                ctx->state = 0x16;
            }
        } else if (r == 2) {
            if (mode == 0) {
                ctx->sub = 0;
                ret = SAVE_FLOW_DONE;
                ctx->step = 0;
                ctx->substep = 0;
                ctx->state = 0;
            } else {
                ctx->sub = 0;
                ret = 0;
                ctx->step = 0;
                ctx->substep = 0;
                ctx->state = 0x16;
            }
        }
    }
    ctx->shown_message = msg;
    return ret;
}

int save_flow_load(int unused)
{
    SaveCtx* ctx = save_get_ctx();
    int ret = 0;
    int msg;
    int r;

    msg = ctx->shown_message;
    if (ctx->state == 0) {
        save_ctx_init();
        ctx->mode = 2;
        ctx->state = 1;
    }
    if (ctx->state == 1) {
        r = save_card_mount_first(ctx);
        msg = ctx->message;
        if (r == 1) {
            ctx->state = 2;
            ctx->step = 0;
            ctx->substep = 0;
        } else if (r == 2) {
            ctx->state = 0x17;
            ctx->step = 0;
            ctx->substep = 0;
            snd_play(SE_ERROR);
        }
    } else if (ctx->state == 2) {
        r = save_card_open(ctx);
        msg = ctx->message;
        if (r == 1) {
            ctx->state = 3;
            ctx->step = 0;
            ctx->substep = 0;
        } else if (r == 2) {
            ctx->state = 0x17;
            ctx->step = 0;
            ctx->substep = 0;
            snd_play(SE_ERROR);
        }
    } else if (ctx->state == 3) {
        r = save_read(ctx);
        if (r == 1) {
            ctx->state = 0x19;
            ctx->step = 0;
            ctx->substep = 0;
            snd_play(SE_DONE);
        } else if (r == 2) {
            if (ctx->message == SAVE_MSG_DATA_CORRUPT) {
                ctx->state = 0x28;
            } else {
                ctx->state = 0x17;
            }
            ctx->step = 0;
            ctx->substep = 0;
            snd_play(SE_ERROR);
        }
        msg = ctx->message;
    } else if (ctx->state == 0x28) {
        r = save_card_mount(ctx);
        if (ctx->sub == 0) {
            ctx->choice = -1;
            msg = SAVE_MSG_DATA_CORRUPT;
            ctx->sub = 1;
        } else if (ctx->sub == 1) {
            msg = SAVE_MSG_DATA_CORRUPT;
            if (TRIGGER(PAD_BUTTON_LEFT) || TRIGGER(PAD_STICK_LEFT)) {
                ctx->choice = 1;
                snd_play(SE_CURSOR);
            } else if (TRIGGER(PAD_BUTTON_RIGHT) || TRIGGER(PAD_STICK_RIGHT)) {
                ctx->choice = -1;
                snd_play(SE_CURSOR);
            }
            if (TRIGGER(PAD_BUTTON_A)) {
                if (ctx->choice == 1) {
                    ctx->sub = 2;
                    snd_play(SE_DECIDE);
                } else if (ctx->choice == -1) {
                    ctx->state = 0xC;
                    ctx->sub = 0;
                    ctx->step = 0;
                    ctx->substep = 0;
                    snd_play(SE_DECIDE);
                }
                ctx->choice = 0;
            }
            if (TRIGGER(PAD_BUTTON_B)) {
                ctx->state = 0xB;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = 0;
                ctx->choice = 0;
                snd_play(SE_CANCEL);
            }
        } else if (ctx->sub == 2) {
            msg = SAVE_MSG_DELETE_ASK;
            if (TRIGGER(PAD_BUTTON_A)) {
                ctx->state = 0x29;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = 0;
                snd_play(SE_DECIDE);
            } else if (TRIGGER(PAD_BUTTON_B)) {
                ctx->state = 0xB;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = 0;
                snd_play(SE_CANCEL);
            }
        }
        if (r == 1) {
            ctx->step = 0;
            ctx->substep = 0;
        } else if (r == 2) {
            switch (ctx->card_result) {
            case CARD_RESULT_NOCARD:
                ctx->state = 0x17;
                msg = ctx->message;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = 0;
                snd_play(SE_ERROR);
                ctx->choice = 0;
                break;
            }
            if (ctx->detach_result == CARD_RESULT_NOCARD) {
                ctx->state = 0x17;
                msg = ctx->message;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = 0;
                snd_play(SE_ERROR);
                ctx->choice = 0;
            }
        }
    } else if (ctx->state == 0x29) {
        r = save_card_delete(ctx);
        msg = ctx->message;
        if (r == 1) {
            ctx->state = 0x17;
            ctx->sub = 0;
            ctx->step = 0;
            ctx->substep = 0;
            snd_play(SE_DONE);
        } else if (r == 2) {
            ctx->state = 0x17;
            ctx->sub = 0;
            ctx->step = 0;
            ctx->substep = 0;
            snd_play(SE_ERROR);
        }
    } else if (ctx->state == 0x17) {
        r = save_card_mount(ctx);
        if (r == 1) {
            ctx->step = 0;
            ctx->substep = 0;
            ctx->sub = 0;
            if (ctx->retry == 2) {
                ctx->retry = 0;
                ctx->state = 1;
            }
        } else if (r == 2) {
            msg = ctx->message;
            ctx->step = 0;
            ctx->substep = 0;
        }
        if (TRIGGER(PAD_BUTTON_A)) {
            ctx->state = 0xB;
            ctx->step = 0;
            ctx->substep = 0;
            snd_play(SE_DECIDE);
        }
    } else if (ctx->state == 0x19) {
        if (TRIGGER(PAD_BUTTON_A)) {
            ctx->state = 0xA;
            ctx->step = 0;
            ctx->substep = 0;
            snd_play(SE_DECIDE);
        }
    }
    if (ctx->state == 0xA || ctx->state == 0xB || ctx->state == 0xC) {
        r = save_card_close(ctx);
        if (r == 1) {
            if (ctx->state == 0xA) {
                ret = SAVE_FLOW_DONE;
            } else if (ctx->state == 0xC) {
                ret = SAVE_FLOW_ERASED;
            } else {
                ret = SAVE_FLOW_CANCELLED;
            }
            ctx->sub = 0;
            ctx->step = 0;
            ctx->substep = 0;
            ctx->state = 0;
        } else if (r == 2) {
            if (ctx->state == 0xA) {
                ret = SAVE_FLOW_DONE;
            } else if (ctx->state == 0xC) {
                ret = SAVE_FLOW_ERASED;
            } else {
                ret = SAVE_FLOW_CANCELLED;
            }
            ctx->sub = 0;
            ctx->step = 0;
            ctx->substep = 0;
        }
    }
    if (msg == SAVE_MSG_NEEDS_FORMAT) {
        msg = SAVE_MSG_NEEDS_FORMAT_LOAD;
    }
    ctx->shown_message = msg;
    return ret;
}

int save_flow_check(int unused)
{
    SaveCtx* ctx = save_get_ctx();
    int ret = 0;
    int msg;
    int r;

    msg = ctx->shown_message;
    if (ctx->state == 0) {
        save_ctx_init();
        ctx->mode = 0;
        ctx->state = 1;
    }
    if (ctx->state == 1) {
        r = save_card_mount_first(ctx);
        msg = ctx->message;
        if (r == 1) {
            ctx->state = 2;
            ctx->step = 0;
            ctx->substep = 0;
        } else if (r == 2) {
            switch (ctx->card_result) {
            case CARD_RESULT_BROKEN:
            case CARD_RESULT_ENCODING:
                ctx->state = 0x14;
                break;
            default:
                ctx->state = 0x17;
                snd_play(SE_ERROR);
                break;
            }
            ctx->step = 0;
            ctx->substep = 0;
        }
    } else if (ctx->state == 2) {
        r = save_card_open(ctx);
        msg = ctx->message;
        if (r == 1) {
            ctx->state = 0x18;
            ctx->step = 0;
            ctx->substep = 0;
            snd_play(SE_ERROR);
        } else if (r == 2) {
            switch (ctx->card_result) {
            case CARD_RESULT_NOFILE:
                ctx->state = 4;
                msg = SAVE_MSG_CHECKING;
                break;
            case CARD_RESULT_BROKEN:
                ctx->state = 0x14;
                break;
            case CARD_RESULT_IOERROR:
            default:
                ctx->state = 0x17;
                snd_play(SE_ERROR);
                break;
            }
            ctx->step = 0;
            ctx->substep = 0;
        }
    } else if (ctx->state == 4) {
        r = save_card_check_space(ctx);
        msg = ctx->message;
        if (r == 1) {
            ctx->state = 0xA;
            ctx->step = 0;
            ctx->substep = 0;
        } else if (r == 2) {
            switch (ctx->card_result) {
            case CARD_RESULT_BROKEN:
                ctx->state = 0x14;
                snd_play(SE_ERROR);
                break;
            case CARD_RESULT_READY:
                ctx->state = 0x17;
                snd_play(SE_ERROR);
                break;
            default:
                ctx->state = 0x17;
                snd_play(SE_ERROR);
                break;
            }
            ctx->step = 0;
            ctx->substep = 0;
        }
    } else if (ctx->state == 5) {
        r = save_card_format(ctx);
        msg = ctx->message;
        if (r == 1) {
            ctx->state = 0x19;
            ctx->step = 0;
            ctx->substep = 0;
            snd_play(SE_DONE);
        } else if (r == 2) {
            ctx->state = 0x17;
            ctx->step = 0;
            ctx->substep = 0;
            snd_play(SE_ERROR);
        }
    } else if (ctx->state == 0x14) {
        r = save_card_mount(ctx);
        if (ctx->sub == 0) {
            ctx->choice = -1;
            msg = SAVE_MSG_NEEDS_FORMAT;
            ctx->sub = 1;
        } else if (ctx->sub == 1) {
            msg = SAVE_MSG_NEEDS_FORMAT;
            if (TRIGGER(PAD_BUTTON_LEFT) || TRIGGER(PAD_STICK_LEFT)) {
                ctx->choice = 1;
                snd_play(SE_CURSOR);
            } else if (TRIGGER(PAD_BUTTON_RIGHT) || TRIGGER(PAD_STICK_RIGHT)) {
                ctx->choice = -1;
                snd_play(SE_CURSOR);
            }
            if (TRIGGER(PAD_BUTTON_A)) {
                if (ctx->choice == 1) {
                    ctx->sub = 2;
                    snd_play(SE_DECIDE);
                } else if (ctx->choice == -1) {
                    ctx->state = 0x16;
                    ctx->sub = 0;
                    ctx->step = 0;
                    ctx->substep = 0;
                    snd_play(SE_CANCEL);
                }
                ctx->choice = 0;
            }
            if (TRIGGER(PAD_BUTTON_B)) {
                ctx->state = 0x16;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = 0;
                ctx->choice = 0;
                snd_play(SE_CANCEL);
            }
        } else if (ctx->sub == 2) {
            msg = SAVE_MSG_FORMAT_ASK;
            if (TRIGGER(PAD_BUTTON_A)) {
                ctx->state = 5;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = 0;
                snd_play(SE_DECIDE);
            } else if (TRIGGER(PAD_BUTTON_B)) {
                ctx->state = 0x16;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = 0;
                snd_play(SE_CANCEL);
            }
        }
        if (r == 1) {
            ctx->step = 0;
            ctx->substep = 0;
        } else if (r == 2) {
            switch (ctx->card_result) {
            case CARD_RESULT_NOCARD:
                ctx->state = 0x17;
                msg = ctx->message;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = 0;
                snd_play(SE_ERROR);
                ctx->choice = 0;
                break;
            }
            if (ctx->detach_result == CARD_RESULT_NOCARD) {
                ctx->state = 0x17;
                msg = ctx->message;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = 0;
                snd_play(SE_ERROR);
                ctx->choice = 0;
            }
        }
    } else if (ctx->state == 0x17) {
        r = save_card_mount(ctx);
        if (r == 1) {
            ctx->step = 0;
            ctx->substep = 0;
            ctx->sub = 0;
            if (ctx->retry == 2) {
                ctx->retry = 0;
                ctx->state = 1;
            }
        } else if (r == 2) {
            msg = ctx->message;
            ctx->step = 0;
            ctx->substep = 0;
        }
        if (TRIGGER(PAD_BUTTON_A)) {
            ctx->state = 0x16;
            ctx->step = 0;
            ctx->substep = 0;
            snd_play(SE_DECIDE);
        }
    } else if (ctx->state == 0x18) {
        msg = SAVE_MSG_DATA_EXISTS;
        r = save_card_mount(ctx);
        if (r == 1) {
            ctx->step = 0;
            ctx->substep = 0;
        } else if (r == 2) {
            msg = ctx->message;
            ctx->state = 0x17;
            ctx->step = 0;
            ctx->substep = 0;
            snd_play(SE_ERROR);
        }
        if (TRIGGER(PAD_BUTTON_A)) {
            ctx->state = 0xA;
            snd_play(SE_DECIDE);
        } else if (TRIGGER(PAD_BUTTON_B)) {
            ctx->state = 0xB;
            snd_play(SE_CANCEL);
        }
    } else if (ctx->state == 0x16) {
        msg = SAVE_MSG_START_ANYWAY;
        if (ctx->sub == 0) {
            ctx->choice = -1;
            ctx->sub = 1;
        } else {
            if (TRIGGER(PAD_BUTTON_LEFT) || TRIGGER(PAD_STICK_LEFT)) {
                ctx->choice = 1;
                snd_play(SE_CURSOR);
            } else if (TRIGGER(PAD_BUTTON_RIGHT) || TRIGGER(PAD_STICK_RIGHT)) {
                ctx->choice = -1;
                snd_play(SE_CURSOR);
            }
            if (TRIGGER(PAD_BUTTON_A)) {
                if (ctx->choice == 1) {
                    ctx->state = 0xA;
                    snd_play(SE_DECIDE);
                } else if (ctx->choice == -1) {
                    ctx->state = 0xB;
                    snd_play(SE_CANCEL);
                }
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = 0;
                ctx->choice = 0;
            }
            if (TRIGGER(PAD_BUTTON_B)) {
                ctx->state = 0xB;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = 0;
                ctx->choice = 0;
                snd_play(SE_CANCEL);
            }
        }
    } else if (ctx->state == 0x19) {
        if (TRIGGER(PAD_BUTTON_A)) {
            ctx->state = 0xA;
            ctx->step = 0;
            ctx->substep = 0;
            snd_play(SE_DECIDE);
        }
    }
    if (ctx->state == 0xA || ctx->state == 0xB) {
        r = save_card_close(ctx);
        if (r == 1) {
            ret = ctx->state == 0xA ? SAVE_FLOW_DONE : SAVE_FLOW_CANCELLED;
            ctx->sub = 0;
            ctx->step = 0;
            ctx->substep = 0;
            ctx->state = 0;
        } else if (r == 2) {
            ret = ctx->state == 0xA ? SAVE_FLOW_DONE : SAVE_FLOW_CANCELLED;
            ctx->sub = 0;
            ctx->step = 0;
            ctx->substep = 0;
        }
    }
    ctx->shown_message = msg;
    return ret;
}

int save_ctx_init(void)
{
    SaveCtx* ctx = save_get_ctx();
    SaveName name = save_name;
    SaveComments comments = save_comments;

    ctx->chan = 0;
    ctx->mem_size = 0;
    ctx->sector_size = 0;
    ctx->icon_area_size = SAVEFILE_ICON_OFFSET + SAVEFILE_ICON_SIZE;
    ctx->icon_area_size = (ctx->icon_area_size + 0x1FF) & ~0x1FF;
    ctx->data = game_get_save_payload(&ctx->data_size);
    ctx->data_size_aligned = (ctx->data_size + 0x1FF) & ~0x1FF;
    ctx->file_size = ctx->icon_area_size + ctx->data_size_aligned + SAVEFILE_HEADER_AREA_SIZE;
    ctx->free_bytes = 0;
    ctx->free_files = 0;
    ctx->detach_result = 0;
    ctx->async_result = 0;
    ctx->card_result = 0;
    ctx->state = 0;
    ctx->sub = 0;
    ctx->step = 0;
    ctx->substep = 0;
    ctx->file_open = 0;
    ctx->message = SAVE_MSG_CHECKING;
    ctx->shown_message = ctx->message;
    ctx->choice = 0;
    ctx->writing = 0;
    ctx->retry = 0;
    ctx->detach_fired = 0;
    ctx->callback_fired = 0;
    strcpy(ctx->file_name, name.s);
    strcpy(ctx->comment1, comments.s[0]);
    strcpy(ctx->comment2, comments.s[1]);
    ctx->mode = 0;
    return 0;
}

void save_card_cb(s32 chan, s32 result)
{
    SaveCtx* ctx = save_get_ctx();
    ctx->callback_fired = 1;
    if (chan == ctx->chan) {
        ctx->card_result = result;
    }
}

void save_card_detach_cb(s32 chan, s32 result)
{
    SaveCtx* ctx = save_get_ctx();
    ctx->detach_fired = 1;
    if (chan == ctx->chan) {
        ctx->detach_result = result;
    }
}
