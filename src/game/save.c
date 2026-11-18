/*
 * Memory card save and load: the message window (save_msg_draw) and the file
 * image (checksum, write, read). There is one helper per CARD API call. The three
 * menu flows drive them: save save_flow_save, load save_flow_load, card check
 * save_flow_check. The unit also sets up the work context. Types and the file
 * layout are in game/save.h.
 */
#include <dolphin/card.h>
#include <dolphin/gx/GXStruct.h>
#include <game/dvd_file.h>
#include <game/align.h>
#include <game/game.h>
#include <game/pad.h>
#include <game/save.h>
#include <game/sound_if.h>
#include <string.h>
#include <game/card_data.h>
#include <game/hud.h>
#include <game/text.h>
#include <game/ui.h>
#include <game/scene.h>

void save_on_icon_loaded(DvdRequest* req, int ok);
#ifdef TARGET_PC
/* PC: PC-native saves, with the new monsters' key table before the checksum. Returns what save_checksum would. */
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

#define TRIGGER(bits) game_pad_query(0, PAD_Q_TRIGGER, (bits))

/* Non-zero while the card is being created or written; main then blocks the soft reset. */
int save_is_busy(void)
{
    SaveCtx* ctx = save_get_ctx();
    return ctx->writing;
}

/* Draws the message window of the running card screen: the text, the two choice buttons or the single OK button, the
   dashed cursor and the blinking arrow. */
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
        if (ctx->state == SAVE_STATE_NEEDS_FORMAT) {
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
        } else if (ctx->state == SAVE_STATE_CORRUPT) {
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
    if (ctx->state == SAVE_STATE_ERROR) {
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
    case SAVE_STATE_NEEDS_FORMAT:
    case SAVE_STATE_OVERWRITE_ASK:
    case SAVE_STATE_GO_ON_ASK:
    case SAVE_STATE_ERROR:
    case SAVE_STATE_DATA_EXISTS:
    case SAVE_STATE_FINISHED:
    case 0x1A:
        arrow = 1;
        break;
    case SAVE_STATE_CREATE:
        if (ctx->sub == 0) {
            arrow = 1;
        }
        break;
    case SAVE_STATE_FORMAT:
        if (ctx->sub == 1) {
            arrow = 1;
        }
        break;
    case SAVE_STATE_CORRUPT:
        arrow = 1;
        break;
    }
    if (arrow) {
        ui_draw_icon_alpha(anim + 0x4A, (600.0f + half_w) - 32.0f, (328.0f + half_h) - 24.0f, -1.0f, -1.0f, 0x80);
    }
}

/* Writes the payload's checksum into the file header and returns whether it equals the value the header held before. */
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

/* Builds the file image (comments, the story's banner and icons, header, payload) and writes it with its card status.
   Steps once per frame: 0 pending, 1 saved, 2 failed. */
int save_write(SaveCtx* ctx)
{
    int ret = SAVE_PENDING;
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
    if (ctx->step == SAVE_WRITE_LOAD_ICONS && ctx->substep == SAVE_SUB_ISSUE) {
        prev = dvd_loader_pause(1);
        story = game_get_story();
        if (story == 0) {
            req = dvd_request_queue_simple(DVD_ID_FILE, "icon/card_y.bin", banner, -1, save_on_icon_loaded, NULL);
        } else if (story == 1) {
            req = dvd_request_queue_simple(DVD_ID_FILE, "icon/card_s.bin", banner, -1, save_on_icon_loaded, NULL);
        } else {
            req = dvd_request_queue_simple(DVD_ID_FILE, "icon/card_j.bin", banner, -1, save_on_icon_loaded, NULL);
        }
        if (req != NULL) {
            ctx->substep = SAVE_SUB_WAIT;
        }
        dvd_loader_pause(prev);
    }
    if (ctx->step == SAVE_WRITE_GET_STATUS) {
        ctx->card_result = CARDGetStatus(ctx->chan, ctx->file.fileNo, &ctx->stat);
        switch (ctx->card_result) {
        case CARD_RESULT_FATAL_ERROR:
            ctx->message = SAVE_MSG_FATAL;
            ret = SAVE_FAILED;
            break;
        case CARD_RESULT_NOCARD:
            ctx->message = SAVE_MSG_NO_CARD;
            ret = SAVE_FAILED;
            break;
        case CARD_RESULT_NOFILE:
            ctx->message = SAVE_MSG_NO_DATA;
            ret = SAVE_FAILED;
            break;
        case CARD_RESULT_NOPERM:
            ctx->message = SAVE_MSG_SAVE_FAILED;
            ret = SAVE_FAILED;
            break;
        case CARD_RESULT_READY:
            ctx->step = SAVE_WRITE_SET_ICONS;
            ctx->substep = SAVE_SUB_ISSUE;
            break;
        case CARD_RESULT_BUSY:
            break;
        }
    }
    if (ctx->step == SAVE_WRITE_SET_ICONS) {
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
        ctx->step = SAVE_WRITE_SECTOR;
    }
    if (ctx->step == SAVE_WRITE_SECTOR) {
        ctx->card_result = CARDGetSectorSize(ctx->chan, &ctx->sector_size);
        switch (ctx->card_result) {
        case CARD_RESULT_FATAL_ERROR:
            ctx->message = SAVE_MSG_FATAL;
            ret = SAVE_FAILED;
            break;
        case CARD_RESULT_NOCARD:
            ctx->message = SAVE_MSG_NO_CARD;
            ret = SAVE_FAILED;
            break;
        case CARD_RESULT_WRONGDEVICE:
            break;
        case CARD_RESULT_READY:
            ctx->step = SAVE_WRITE_DATA;
            break;
        }
    }
    if (ctx->step == SAVE_WRITE_DATA) {
        if (ctx->substep == SAVE_SUB_ISSUE) {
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
                ctx->substep = SAVE_SUB_WAIT;
            } else if (ctx->async_result != CARD_RESULT_BUSY) {
                ctx->substep = SAVE_SUB_WAIT;
                ctx->card_result = ctx->async_result;
                ctx->callback_fired = 1;
            }
        }
        if (ctx->substep == SAVE_SUB_WAIT && ctx->callback_fired != 0) {
            switch (ctx->card_result) {
            case CARD_RESULT_FATAL_ERROR:
                ctx->message = SAVE_MSG_FATAL;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_NOCARD:
                ctx->message = SAVE_MSG_NO_CARD;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_NOFILE:
                ctx->message = SAVE_MSG_SAVE_FAILED;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_NOPERM:
                ctx->message = SAVE_MSG_SAVE_FAILED;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_IOERROR:
                ctx->message = SAVE_MSG_DAMAGED;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_LIMIT:
                ctx->message = SAVE_MSG_SAVE_FAILED;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_CANCELED:
                ctx->message = SAVE_MSG_SAVE_FAILED;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_READY:
                ctx->step = SAVE_WRITE_STATUS;
                ctx->substep = SAVE_SUB_ISSUE;
                break;
            case CARD_RESULT_BUSY:
                break;
            }
        }
    }
    if (ctx->step == SAVE_WRITE_STATUS) {
        if (ctx->substep == SAVE_SUB_ISSUE) {
            ctx->detach_fired = 0;
            ctx->callback_fired = 0;
            ctx->async_result = CARDSetStatusAsync(ctx->chan, ctx->file.fileNo, &ctx->stat, save_card_cb);
            if (ctx->async_result == 0) {
                ctx->substep = SAVE_SUB_WAIT;
            } else if (ctx->async_result != CARD_RESULT_BUSY) {
                ctx->substep = SAVE_SUB_WAIT;
                ctx->card_result = ctx->async_result;
                ctx->callback_fired = 1;
            }
        }
        if (ctx->substep == SAVE_SUB_WAIT && ctx->callback_fired != 0) {
            switch (ctx->card_result) {
            case CARD_RESULT_FATAL_ERROR:
                ctx->message = SAVE_MSG_FATAL;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_NOCARD:
                ctx->message = SAVE_MSG_NO_CARD;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_NOFILE:
                ctx->message = SAVE_MSG_NO_DATA;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_NOPERM:
                ctx->message = SAVE_MSG_SAVE_FAILED;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_IOERROR:
                ctx->message = SAVE_MSG_DAMAGED;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_READY:
                ctx->message = SAVE_MSG_SAVED;
                ret = SAVE_DONE;
                ctx->step = SAVE_WRITE_LOAD_ICONS;
                ctx->substep = SAVE_SUB_ISSUE;
                break;
            case CARD_RESULT_BUSY:
                break;
            }
        }
    }
    return ret;
}

/* DVD callback of the banner and icon file: moves save_write on to its card step, or back to the request on a failed
   load. */
void save_on_icon_loaded(DvdRequest* req, int ok)
{
    SaveCtx* ctx = save_get_ctx();
    if (ok) {
        ctx->step = SAVE_WRITE_GET_STATUS;
        ctx->substep = SAVE_SUB_ISSUE;
    } else {
        ctx->step = SAVE_WRITE_LOAD_ICONS;
        ctx->substep = SAVE_SUB_ISSUE;
    }
}

/* Closes the open file and unmounts the card. A missing card counts as done. */
int save_card_close(SaveCtx* ctx)
{
    int ret = SAVE_PENDING;
    if (ctx->step == 0) {
        if (ctx->file_open != 0) {
            ctx->card_result = CARDClose(&ctx->file);
            switch (ctx->card_result) {
            case CARD_RESULT_FATAL_ERROR:
                ctx->message = SAVE_MSG_FATAL;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_NOCARD:
                ctx->message = SAVE_MSG_NO_CARD;
                ret = SAVE_FAILED;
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
            ret = SAVE_FAILED;
            break;
        case CARD_RESULT_NOCARD:
            ctx->step = 0;
            ret = SAVE_DONE;
            break;
        case CARD_RESULT_WRONGDEVICE:
            break;
        case CARD_RESULT_READY:
            ctx->step = 0;
            ret = SAVE_DONE;
            break;
        }
    }
    return ret;
}

/* Deletes the save file. */
int save_card_delete(SaveCtx* ctx)
{
    int ret = SAVE_PENDING;
    ctx->message = SAVE_MSG_DELETING;
    if (ctx->substep == SAVE_SUB_ISSUE) {
        ctx->detach_fired = 0;
        ctx->callback_fired = 0;
        ctx->async_result = CARDDeleteAsync(ctx->chan, ctx->file_name, save_card_cb);
        if (ctx->async_result == 0) {
            ctx->substep = SAVE_SUB_WAIT;
        } else if (ctx->async_result != CARD_RESULT_BUSY) {
            ctx->substep = SAVE_SUB_WAIT;
            ctx->card_result = ctx->async_result;
            ctx->callback_fired = 1;
        }
    }
    if (ctx->substep == SAVE_SUB_WAIT && ctx->callback_fired != 0) {
        switch (ctx->card_result) {
        case CARD_RESULT_FATAL_ERROR:
            ctx->message = SAVE_MSG_FATAL;
            ret = SAVE_FAILED;
            break;
        case CARD_RESULT_NOCARD:
            ctx->message = SAVE_MSG_NO_CARD;
            ret = SAVE_FAILED;
            break;
        case CARD_RESULT_IOERROR:
            ctx->message = SAVE_MSG_DAMAGED;
            ret = SAVE_FAILED;
            break;
        case CARD_RESULT_READY:
            ctx->message = SAVE_MSG_DELETED;
            ret = SAVE_DONE;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            break;
        case CARD_RESULT_WRONGDEVICE:
            break;
        }
    }
    return ret;
}

/* Creates the save file at the file size rounded up to the card's sector size. */
int save_card_create(SaveCtx* ctx)
{
    int ret = SAVE_PENDING;
    u32 size;
    ctx->message = SAVE_MSG_SAVING;
    if (ctx->step == 0) {
        ctx->card_result = CARDGetSectorSize(ctx->chan, &ctx->sector_size);
        switch (ctx->card_result) {
        case CARD_RESULT_FATAL_ERROR:
            ctx->message = SAVE_MSG_FATAL;
            ret = SAVE_FAILED;
            break;
        case CARD_RESULT_NOCARD:
            ctx->message = SAVE_MSG_NO_CARD;
            ret = SAVE_FAILED;
            break;
        case CARD_RESULT_WRONGDEVICE:
            break;
        case CARD_RESULT_READY:
            ctx->step = 1;
            break;
        }
    }
    if (ctx->step == 1) {
        if (ctx->substep == SAVE_SUB_ISSUE) {
            size = (ctx->file_size + (ctx->sector_size - 1)) & ~(ctx->sector_size - 1);
            ctx->detach_fired = 0;
            ctx->callback_fired = 0;
            ctx->async_result = CARDCreateAsync(ctx->chan, ctx->file_name, size, &ctx->file, save_card_cb);
            if (ctx->async_result == 0) {
                ctx->substep = SAVE_SUB_WAIT;
            } else if (ctx->async_result != CARD_RESULT_BUSY) {
                ctx->substep = SAVE_SUB_WAIT;
                ctx->card_result = ctx->async_result;
                ctx->callback_fired = 1;
            }
        }
        if (ctx->substep == SAVE_SUB_WAIT && ctx->callback_fired != 0) {
            switch (ctx->card_result) {
            case CARD_RESULT_FATAL_ERROR:
                ctx->message = SAVE_MSG_FATAL;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_NOCARD:
                ctx->message = SAVE_MSG_NO_CARD;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_EXIST:
                ctx->message = SAVE_MSG_SAVE_FAILED;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_NOENT:
                ctx->message = SAVE_MSG_NO_SPACE;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_INSSPACE:
                ctx->message = SAVE_MSG_NO_SPACE;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_NAMETOOLONG:
                ctx->message = SAVE_MSG_SAVE_FAILED;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_IOERROR:
                ctx->message = SAVE_MSG_DAMAGED;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_READY:
                ret = SAVE_DONE;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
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

/* Formats the card. */
int save_card_format(SaveCtx* ctx)
{
    int ret = SAVE_PENDING;
    ctx->message = SAVE_MSG_FORMATTING;
    if (ctx->substep == SAVE_SUB_ISSUE) {
        ctx->detach_fired = 0;
        ctx->callback_fired = 0;
        ctx->async_result = CARDFormatAsync(ctx->chan, save_card_cb);
        if (ctx->async_result == 0) {
            ctx->substep = SAVE_SUB_WAIT;
        } else if (ctx->async_result != CARD_RESULT_BUSY) {
            ctx->substep = SAVE_SUB_WAIT;
            ctx->card_result = ctx->async_result;
            ctx->callback_fired = 1;
        }
    }
    if (ctx->substep == SAVE_SUB_WAIT && ctx->callback_fired != 0) {
        switch (ctx->card_result) {
        case CARD_RESULT_FATAL_ERROR:
            ctx->message = SAVE_MSG_FATAL;
            ret = SAVE_FAILED;
            break;
        case CARD_RESULT_NOCARD:
            ctx->message = SAVE_MSG_NO_CARD;
            ret = SAVE_FAILED;
            break;
        case CARD_RESULT_IOERROR:
            ctx->message = SAVE_MSG_DAMAGED;
            ret = SAVE_FAILED;
            break;
        case CARD_RESULT_READY:
            ctx->message = SAVE_MSG_FORMATTED;
            ret = SAVE_DONE;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            break;
        case CARD_RESULT_WRONGDEVICE:
            break;
        }
    }
    return ret;
}

/* Checks the card has room for a new file: three blocks and one free file entry. */
int save_card_check_space(SaveCtx* ctx)
{
    int ret = SAVE_PENDING;
    ctx->message = SAVE_MSG_CHECKING;
    ctx->card_result = CARDFreeBlocks(ctx->chan, &ctx->free_bytes, &ctx->free_files);
    switch (ctx->card_result) {
    case CARD_RESULT_FATAL_ERROR:
        ctx->message = SAVE_MSG_FATAL;
        ret = SAVE_FAILED;
        break;
    case CARD_RESULT_NOCARD:
        ctx->message = SAVE_MSG_NO_CARD;
        ret = SAVE_FAILED;
        break;
    case CARD_RESULT_READY:
#ifdef TARGET_PC
        /* PC: the room the file needs (its size rounded up to the sector), not the console's three blocks */
        if (ctx->free_bytes >= (s32) ((ctx->file_size + (ctx->sector_size - 1)) & ~(ctx->sector_size - 1)) && ctx->free_files >= 1) {
#else
        if (ctx->free_bytes >= 0x6000 && ctx->free_files >= 1) {
#endif
            ret = SAVE_DONE;
        } else {
            ctx->message = SAVE_MSG_NO_SPACE;
            ret = SAVE_FAILED;
        }
        break;
    case CARD_RESULT_BROKEN:
        ctx->message = SAVE_MSG_NEEDS_FORMAT;
        ret = SAVE_FAILED;
        break;
    case CARD_RESULT_WRONGDEVICE:
        break;
    }
    return ret;
}

/* Reads the header and payload, checks the checksum and version and copies a good payload into GameData. */
int save_read(SaveCtx* ctx)
{
    int ret = SAVE_PENDING;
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
        if (ctx->substep == SAVE_SUB_ISSUE) {
            ctx->detach_fired = 0;
            ctx->callback_fired = 0;
            ctx->async_result = CARDReadAsync(&ctx->file, header, ctx->data_size_aligned + SAVEFILE_HEADER_AREA_SIZE,
                                              ctx->icon_area_size, save_card_cb);
            if (ctx->async_result == 0) {
                ctx->substep = SAVE_SUB_WAIT;
            } else if (ctx->async_result != CARD_RESULT_BUSY) {
                ctx->substep = SAVE_SUB_WAIT;
                ctx->card_result = ctx->async_result;
                ctx->callback_fired = 1;
            }
        }
        if (ctx->substep == SAVE_SUB_WAIT && ctx->callback_fired != 0) {
            switch (ctx->card_result) {
            case CARD_RESULT_FATAL_ERROR:
                ctx->message = SAVE_MSG_FATAL;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_NOCARD:
                ctx->message = SAVE_MSG_NO_CARD;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_NOFILE:
                ctx->message = SAVE_MSG_NO_DATA;
                break;
            case CARD_RESULT_NOPERM:
                ctx->message = SAVE_MSG_LOAD_FAILED;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_LIMIT:
                ctx->message = SAVE_MSG_LOAD_FAILED;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_CANCELED:
                ctx->message = SAVE_MSG_LOAD_FAILED;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_READY:
                ctx->message = SAVE_MSG_LOADED;
                ret = SAVE_DONE;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
#ifdef TARGET_PC
                if (port_save_image_in(ctx, header, data)) {
#else
                if (save_checksum(ctx)) {
#endif
                    if (((SaveFileHeader*)header)->version == SAVEFILE_VERSION) {
                        memcpy(ctx->data, data, ctx->data_size);
                    } else {
                        ctx->message = SAVE_MSG_DATA_CORRUPT;
                        ret = SAVE_FAILED;
                    }
                } else {
                    ctx->message = SAVE_MSG_DATA_CORRUPT;
                    ret = SAVE_FAILED;
                }
                break;
            case CARD_RESULT_WRONGDEVICE:
                break;
            }
        }
    }
    return ret;
}

/* Opens the save file; on success the file stays open until save_card_close. */
int save_card_open(SaveCtx* ctx)
{
    int ret = SAVE_PENDING;
    ctx->message = SAVE_MSG_CHECKING;
    ctx->card_result = CARDOpen(ctx->chan, ctx->file_name, &ctx->file);
    switch (ctx->card_result) {
    case CARD_RESULT_FATAL_ERROR:
        ctx->message = SAVE_MSG_FATAL;
        ret = SAVE_FAILED;
        break;
    case CARD_RESULT_NOCARD:
        ctx->message = SAVE_MSG_NO_CARD;
        ret = SAVE_FAILED;
        break;
    case CARD_RESULT_NOFILE:
        ctx->message = SAVE_MSG_NO_DATA;
        ret = SAVE_FAILED;
        break;
    case CARD_RESULT_NOPERM:
        ctx->message = SAVE_MSG_LOAD_FAILED;
        ret = SAVE_FAILED;
        break;
    case CARD_RESULT_BROKEN:
        ctx->message = SAVE_MSG_NEEDS_FORMAT;
        ret = SAVE_FAILED;
        break;
    case CARD_RESULT_READY:
        ret = SAVE_DONE;
        ctx->file_open = 1;
        break;
    case CARD_RESULT_IOERROR:
    case CARD_RESULT_BUSY:
        break;
    }
    return ret;
}

/* Probes, mounts and checks the card again while a dialog shows. Sets retry to 1 when the card is gone and to 2 once
   one is back, which sends the flow back to its first mount. */
int save_card_mount(SaveCtx* ctx)
{
    int ret = SAVE_PENDING;
    if (ctx->step == 0) {
        ctx->card_result = CARDProbeEx(ctx->chan, &ctx->mem_size, (s32*)&ctx->sector_size);
        switch (ctx->card_result) {
        case CARD_RESULT_FATAL_ERROR:
            ctx->message = SAVE_MSG_FATAL;
            ret = SAVE_FAILED;
            break;
        case CARD_RESULT_NOCARD:
            ctx->message = SAVE_MSG_NO_CARD;
            ret = SAVE_FAILED;
            ctx->retry = 1;
            break;
        case CARD_RESULT_WRONGDEVICE:
            ctx->message = SAVE_MSG_WRONG_DEVICE;
            ret = SAVE_FAILED;
            break;
        case CARD_RESULT_READY:
            if (ctx->sector_size == 0x2000) {
                if (ctx->retry == 1) {
                    ctx->retry = 2;
                    ret = SAVE_DONE;
                    ctx->step = 0;
                    ctx->substep = SAVE_SUB_ISSUE;
                } else {
                    ctx->step = 1;
                    ctx->substep = SAVE_SUB_ISSUE;
                }
            } else {
                ctx->message = SAVE_MSG_BAD_SECTOR;
                ret = SAVE_FAILED;
            }
            break;
        }
    }
    if (ctx->step == 1) {
        if (ctx->substep == SAVE_SUB_ISSUE) {
            ctx->detach_fired = 0;
            ctx->callback_fired = 0;
            ctx->detach_result = 0;
            ctx->async_result = CARDMountAsync(ctx->chan, ctx, save_card_detach_cb, save_card_cb);
            if (ctx->async_result == 0) {
                ctx->substep = SAVE_SUB_WAIT;
            } else if (ctx->async_result != CARD_RESULT_BUSY) {
                ctx->substep = SAVE_SUB_WAIT;
                ctx->card_result = ctx->async_result;
                ctx->callback_fired = 1;
            }
        }
        if (ctx->substep == SAVE_SUB_WAIT) {
            if (ctx->detach_fired != 0 && ctx->detach_result == CARD_RESULT_NOCARD) {
                ctx->retry = 1;
                ctx->card_result = ctx->detach_result;
                ctx->message = SAVE_MSG_NO_CARD;
                ret = SAVE_FAILED;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
            } else if (ctx->callback_fired != 0) {
                switch (ctx->card_result) {
                case CARD_RESULT_FATAL_ERROR:
                    ctx->message = SAVE_MSG_FATAL;
                    ret = SAVE_FAILED;
                    break;
                case CARD_RESULT_WRONGDEVICE:
                    ctx->message = SAVE_MSG_WRONG_DEVICE;
                    ret = SAVE_FAILED;
                    break;
                case CARD_RESULT_NOCARD:
                    ctx->message = SAVE_MSG_NO_CARD;
                    ctx->retry = 1;
                    ret = SAVE_FAILED;
                    break;
                case CARD_RESULT_IOERROR:
                    ctx->message = SAVE_MSG_DAMAGED;
                    ret = SAVE_FAILED;
                    break;
                case CARD_RESULT_BROKEN:
                    ctx->step = 2;
                    ctx->substep = SAVE_SUB_ISSUE;
                    break;
                case CARD_RESULT_ENCODING:
                    ret = SAVE_FAILED;
                    break;
                case CARD_RESULT_READY:
                    ctx->step = 2;
                    ctx->substep = SAVE_SUB_ISSUE;
                    break;
                case CARD_RESULT_BUSY:
                    break;
                }
            }
        }
    }
    if (ctx->step == 2) {
        if (ctx->substep == SAVE_SUB_ISSUE) {
            ctx->detach_fired = 0;
            ctx->callback_fired = 0;
            ctx->async_result = CARDCheckAsync(ctx->chan, save_card_cb);
            if (ctx->async_result == 0) {
                ctx->substep = SAVE_SUB_WAIT;
            } else if (ctx->async_result != CARD_RESULT_BUSY) {
                ctx->substep = SAVE_SUB_WAIT;
                ctx->card_result = ctx->async_result;
                ctx->callback_fired = 1;
            }
        }
        if (ctx->substep == SAVE_SUB_WAIT && ctx->callback_fired != 0) {
            switch (ctx->card_result) {
            case CARD_RESULT_FATAL_ERROR:
                ctx->message = SAVE_MSG_FATAL;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_NOCARD:
                ctx->message = SAVE_MSG_NO_CARD;
                ctx->retry = 1;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_BROKEN:
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_ENCODING:
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_IOERROR:
                ctx->message = SAVE_MSG_DAMAGED;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_READY:
                if (ctx->retry == 1) {
                    ctx->retry = 2;
                }
                ctx->step = 0;
                ret = SAVE_DONE;
                ctx->substep = SAVE_SUB_ISSUE;
                break;
            case CARD_RESULT_BUSY:
                break;
            }
        }
    }
    return ret;
}

/* First mount of a flow: probes the card, mounts it and checks its file system. */
int save_card_mount_first(SaveCtx* ctx)
{
    int ret = SAVE_PENDING;
    ctx->message = SAVE_MSG_CHECKING;
    if (ctx->step == 0) {
        ctx->card_result = CARDProbeEx(ctx->chan, &ctx->mem_size, (s32*)&ctx->sector_size);
        switch (ctx->card_result) {
        case CARD_RESULT_FATAL_ERROR:
            ctx->message = SAVE_MSG_FATAL;
            ret = SAVE_FAILED;
            break;
        case CARD_RESULT_NOCARD:
            ctx->message = SAVE_MSG_NO_CARD;
            ret = SAVE_FAILED;
            break;
        case CARD_RESULT_WRONGDEVICE:
            ctx->message = SAVE_MSG_WRONG_DEVICE;
            ret = SAVE_FAILED;
            break;
        case CARD_RESULT_READY:
            if (ctx->sector_size == 0x2000) {
                ctx->step = 1;
                ctx->substep = SAVE_SUB_ISSUE;
            } else {
                ctx->message = SAVE_MSG_BAD_SECTOR;
                ret = SAVE_FAILED;
            }
            break;
        }
    }
    if (ctx->step == 1) {
        if (ctx->substep == SAVE_SUB_ISSUE) {
            ctx->detach_fired = 0;
            ctx->callback_fired = 0;
            ctx->detach_result = 0;
            ctx->async_result = CARDMountAsync(ctx->chan, ctx, save_card_detach_cb, save_card_cb);
            if (ctx->async_result == 0) {
                ctx->substep = SAVE_SUB_WAIT;
            } else if (ctx->async_result != CARD_RESULT_BUSY) {
                ctx->substep = SAVE_SUB_WAIT;
                ctx->card_result = ctx->async_result;
                ctx->callback_fired = 1;
            }
        }
        if (ctx->substep == SAVE_SUB_WAIT) {
            if (ctx->detach_fired != 0 && ctx->detach_result == CARD_RESULT_NOCARD) {
                ctx->card_result = ctx->detach_result;
                ctx->message = SAVE_MSG_NO_CARD;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                ret = SAVE_FAILED;
            } else if (ctx->callback_fired != 0) {
                switch (ctx->card_result) {
                case CARD_RESULT_FATAL_ERROR:
                    ctx->message = SAVE_MSG_FATAL;
                    ret = SAVE_FAILED;
                    break;
                case CARD_RESULT_WRONGDEVICE:
                    ctx->message = SAVE_MSG_WRONG_DEVICE;
                    ret = SAVE_FAILED;
                    break;
                case CARD_RESULT_NOCARD:
                    ctx->message = SAVE_MSG_NO_CARD;
                    ret = SAVE_FAILED;
                    break;
                case CARD_RESULT_IOERROR:
                    ctx->message = SAVE_MSG_DAMAGED;
                    ret = SAVE_FAILED;
                    break;
                case CARD_RESULT_BROKEN:
                    ctx->step = 2;
                    ctx->substep = SAVE_SUB_ISSUE;
                    break;
                case CARD_RESULT_ENCODING:
                    ctx->message = SAVE_MSG_NEEDS_FORMAT;
                    ret = SAVE_FAILED;
                    break;
                case CARD_RESULT_READY:
                    ctx->step = 2;
                    ctx->substep = SAVE_SUB_ISSUE;
                    break;
                case CARD_RESULT_BUSY:
                    break;
                }
            }
        }
    }
    if (ctx->step == 2) {
        if (ctx->substep == SAVE_SUB_ISSUE) {
            ctx->detach_fired = 0;
            ctx->callback_fired = 0;
            ctx->async_result = CARDCheckAsync(ctx->chan, save_card_cb);
            if (ctx->async_result == 0) {
                ctx->substep = SAVE_SUB_WAIT;
            } else if (ctx->async_result != CARD_RESULT_BUSY) {
                ctx->substep = SAVE_SUB_WAIT;
                ctx->card_result = ctx->async_result;
                ctx->callback_fired = 1;
            }
        }
        if (ctx->substep == SAVE_SUB_WAIT && ctx->callback_fired != 0) {
            switch (ctx->card_result) {
            case CARD_RESULT_FATAL_ERROR:
                ctx->message = SAVE_MSG_FATAL;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_NOCARD:
                ctx->message = SAVE_MSG_NO_CARD;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_BROKEN:
                ctx->message = SAVE_MSG_NEEDS_FORMAT;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_ENCODING:
                ctx->message = SAVE_MSG_NEEDS_FORMAT;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_IOERROR:
                ctx->message = SAVE_MSG_DAMAGED;
                ret = SAVE_FAILED;
                break;
            case CARD_RESULT_READY:
                ctx->step = 0;
                ret = SAVE_DONE;
                ctx->substep = SAVE_SUB_ISSUE;
                break;
            case CARD_RESULT_BUSY:
                break;
            }
        }
    }
    return ret;
}

/* Save screen. mode 0 leaves after an error or a cancel; modes 1 and 2 ask first whether to go on without saving (texts
   0x650 and 0x649). */
int save_flow_save(int mode)
{
    SaveCtx* ctx = save_get_ctx();
    int ret = 0;
    int msg;
    int res;

    msg = ctx->shown_message;
    if (ctx->state == SAVE_STATE_INIT) {
        save_ctx_init();
        ctx->mode = 1;
        ctx->state = SAVE_STATE_MOUNT;
    }
    ctx->writing = 0;
    if (ctx->state == SAVE_STATE_MOUNT) {
        /* Mount the card; a broken card asks to format. */
        res = save_card_mount_first(ctx);
        msg = ctx->message;
        if (res == SAVE_DONE) {
            ctx->state = SAVE_STATE_OPEN;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
        } else if (res == SAVE_FAILED) {
            switch (ctx->card_result) {
            case CARD_RESULT_BROKEN:
            case CARD_RESULT_ENCODING:
                ctx->state = SAVE_STATE_NEEDS_FORMAT;
                break;
            default:
                ctx->state = SAVE_STATE_ERROR;
                break;
            }
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            snd_play(SE_ERROR);
        }
    } else if (ctx->state == SAVE_STATE_OPEN) {
        /* Open the file: an existing one asks to overwrite, a missing one goes to the space check. */
        res = save_card_open(ctx);
        msg = ctx->message;
        if (res == SAVE_DONE) {
            ctx->state = SAVE_STATE_OVERWRITE_ASK;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
        } else if (res == SAVE_FAILED) {
            switch (ctx->card_result) {
            case CARD_RESULT_NOFILE:
                ctx->state = SAVE_STATE_CHECK_SPACE;
                msg = SAVE_MSG_CHECKING;
                break;
            case CARD_RESULT_BROKEN:
                ctx->state = SAVE_STATE_NEEDS_FORMAT;
                snd_play(SE_ERROR);
                break;
            case CARD_RESULT_IOERROR:
            default:
                ctx->state = SAVE_STATE_ERROR;
                snd_play(SE_ERROR);
                break;
            }
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
        }
    } else if (ctx->state == SAVE_STATE_CHECK_SPACE) {
        /* Check the free space for a new file. */
        res = save_card_check_space(ctx);
        msg = ctx->message;
        if (res == SAVE_DONE) {
            ctx->state = SAVE_STATE_CREATE;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
        } else if (res == SAVE_FAILED) {
            switch (ctx->card_result) {
            case CARD_RESULT_BROKEN:
                ctx->state = SAVE_STATE_NEEDS_FORMAT;
                break;
            case CARD_RESULT_READY:
                ctx->state = SAVE_STATE_ERROR;
                break;
            default:
                ctx->state = SAVE_STATE_ERROR;
                break;
            }
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            snd_play(SE_ERROR);
        }
    } else if (ctx->state == SAVE_STATE_CREATE) {
        /* "Press A to begin saving", then create the file. */
        if (ctx->sub == 0) {
            msg = SAVE_MSG_SAVE_ASK;
            res = save_card_mount(ctx);
            if (res == SAVE_DONE) {
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
            } else if (res == SAVE_FAILED) {
                msg = ctx->message;
                ctx->state = SAVE_STATE_ERROR;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                snd_play(SE_ERROR);
            }
            if (TRIGGER(PAD_BUTTON_A)) {
                ctx->sub = 1;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                snd_play(SE_DECIDE);
            } else if (TRIGGER(PAD_BUTTON_B)) {
                ctx->state = SAVE_STATE_CLOSE_CANCEL;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                snd_play(SE_CANCEL);
            }
        } else {
            ctx->writing = 1;
            res = save_card_create(ctx);
            msg = ctx->message;
            if (res == SAVE_DONE) {
                ctx->state = SAVE_STATE_WRITE;
                ctx->sub = 1;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
            } else if (res == SAVE_FAILED) {
                ctx->state = SAVE_STATE_ERROR;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                snd_play(SE_ERROR);
            }
        }
    } else if (ctx->state == SAVE_STATE_WRITE) {
        /* Write the image. */
        ctx->writing = 1;
        res = save_write(ctx);
        msg = ctx->message;
        if (res == SAVE_DONE) {
            ctx->state = SAVE_STATE_FINISHED;
            ctx->sub = 0;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            snd_play(SE_DONE);
        } else if (res == SAVE_FAILED) {
            ctx->state = SAVE_STATE_ERROR;
            ctx->sub = 0;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            snd_play(SE_ERROR);
        }
    } else if (ctx->state == SAVE_STATE_FORMAT) {
        /* Format, then wait for A on the result before the save goes on. */
        if (ctx->sub == 0) {
            res = save_card_format(ctx);
            msg = ctx->message;
            if (res == SAVE_DONE) {
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                ctx->sub = 1;
            } else if (res == SAVE_FAILED) {
                ctx->state = SAVE_STATE_ERROR;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                ctx->sub = 0;
                snd_play(SE_ERROR);
            }
        } else {
            res = save_card_mount(ctx);
            if (TRIGGER(PAD_BUTTON_A)) {
                ctx->state = SAVE_STATE_CREATE;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                ctx->sub = 0;
                snd_play(SE_DECIDE);
            }
            if (res == SAVE_DONE) {
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
            } else if (res == SAVE_FAILED) {
                msg = ctx->message;
                ctx->state = SAVE_STATE_ERROR;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                snd_play(SE_ERROR);
            }
        }
    } else if (ctx->state == SAVE_STATE_NEEDS_FORMAT) {
        /* The card needs formatting: Format or Continue without saving, then the format question. */
        res = save_card_mount(ctx);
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
                    ctx->state = SAVE_STATE_CLOSE_CANCEL;
                    ctx->sub = 0;
                    ctx->step = 0;
                    ctx->substep = SAVE_SUB_ISSUE;
                    snd_play(SE_CANCEL);
                }
                ctx->choice = 0;
            }
            if (TRIGGER(PAD_BUTTON_B)) {
                ctx->state = SAVE_STATE_CLOSE_CANCEL;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                ctx->choice = 0;
                snd_play(SE_CANCEL);
            }
        } else if (ctx->sub == 2) {
            msg = SAVE_MSG_FORMAT_ASK;
            if (TRIGGER(PAD_BUTTON_A)) {
                ctx->state = SAVE_STATE_FORMAT;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                snd_play(SE_DECIDE);
            } else if (TRIGGER(PAD_BUTTON_B)) {
                ctx->state = SAVE_STATE_CLOSE_CANCEL;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                snd_play(SE_CANCEL);
            }
        }
        if (res == SAVE_DONE) {
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
        } else if (res == SAVE_FAILED) {
            switch (ctx->card_result) {
            case CARD_RESULT_NOCARD:
                ctx->state = SAVE_STATE_ERROR;
                msg = ctx->message;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                snd_play(SE_ERROR);
                ctx->choice = 0;
                break;
            }
            if (ctx->detach_result == CARD_RESULT_NOCARD) {
                ctx->state = SAVE_STATE_ERROR;
                msg = ctx->message;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                snd_play(SE_ERROR);
                ctx->choice = 0;
            }
        }
    } else if (ctx->state == SAVE_STATE_OVERWRITE_ASK) {
        /* Overwrite the existing file? */
        msg = SAVE_MSG_OVERWRITE_ASK;
        res = save_card_mount(ctx);
        if (ctx->sub == 0) {
            ctx->choice = -1;
            ctx->sub = 1;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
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
                    ctx->state = SAVE_STATE_WRITE;
                    snd_play(SE_DECIDE);
                } else if (ctx->choice == -1) {
                    ctx->state = SAVE_STATE_CLOSE_CANCEL;
                    snd_play(SE_CANCEL);
                }
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                ctx->choice = 0;
            }
            if (TRIGGER(PAD_BUTTON_B)) {
                ctx->state = SAVE_STATE_CLOSE_CANCEL;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                ctx->choice = 0;
                snd_play(SE_CANCEL);
            }
        }
        if (res == SAVE_DONE) {
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
        } else if (res == SAVE_FAILED) {
            msg = ctx->message;
            ctx->state = SAVE_STATE_ERROR;
            ctx->sub = 0;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            ctx->choice = 0;
            snd_play(SE_ERROR);
        }
    } else if (ctx->state == SAVE_STATE_ERROR) {
        /* An error message: A leaves; a swapped card starts over. */
        res = save_card_mount(ctx);
        if (res == SAVE_DONE) {
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            ctx->sub = 0;
            if (ctx->retry == 2) {
                ctx->retry = 0;
                ctx->state = SAVE_STATE_MOUNT;
            }
        } else if (res == SAVE_FAILED) {
            msg = ctx->message;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
        }
        if (TRIGGER(PAD_BUTTON_A)) {
            ctx->state = SAVE_STATE_CLOSE_CANCEL;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            snd_play(SE_DECIDE);
        }
    } else if (ctx->state == SAVE_STATE_FINISHED) {
        /* Saved: A leaves. */
        if (TRIGGER(PAD_BUTTON_A)) {
            ctx->state = SAVE_STATE_CLOSE_DONE;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            snd_play(SE_DECIDE);
        }
    } else if (ctx->state == SAVE_STATE_GO_ON_ASK) {
        /* After a cancel or error: leave, or start over. */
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
                    ctx->substep = SAVE_SUB_ISSUE;
                    ctx->choice = 0;
                    ctx->state = SAVE_STATE_INIT;
                    snd_play(SE_DECIDE);
                } else if (ctx->choice == -1) {
                    ctx->state = SAVE_STATE_MOUNT;
                    ctx->sub = 0;
                    ctx->step = 0;
                    ctx->substep = SAVE_SUB_ISSUE;
                    ctx->choice = 0;
                    snd_play(SE_CANCEL);
                }
            }
            if (TRIGGER(PAD_BUTTON_B)) {
                ctx->state = SAVE_STATE_MOUNT;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                ctx->choice = 0;
                snd_play(SE_CANCEL);
            }
        }
    }
    /* Close the card and finish, or ask the leave question first in modes 1 and 2. */
    if (ctx->state == SAVE_STATE_CLOSE_DONE || ctx->state == SAVE_STATE_CLOSE_CANCEL) {
        res = save_card_close(ctx);
        if (res == SAVE_DONE) {
            if (ctx->state == SAVE_STATE_CLOSE_DONE) {
                ctx->sub = 0;
                ret = SAVE_FLOW_DONE;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                ctx->state = SAVE_STATE_INIT;
            } else if (mode == 0) {
                ctx->sub = 0;
                ret = SAVE_FLOW_DONE;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                ctx->state = SAVE_STATE_INIT;
            } else {
                ctx->sub = 0;
                ret = 0;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                ctx->state = SAVE_STATE_GO_ON_ASK;
            }
        } else if (res == SAVE_FAILED) {
            if (mode == 0) {
                ctx->sub = 0;
                ret = SAVE_FLOW_DONE;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                ctx->state = SAVE_STATE_INIT;
            } else {
                ctx->sub = 0;
                ret = 0;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                ctx->state = SAVE_STATE_GO_ON_ASK;
            }
        }
    }
    ctx->shown_message = msg;
    return ret;
}

/* Load screen. A corrupt file offers to delete it. */
int save_flow_load(int unused)
{
    SaveCtx* ctx = save_get_ctx();
    int ret = 0;
    int msg;
    int res;

    msg = ctx->shown_message;
    if (ctx->state == SAVE_STATE_INIT) {
        save_ctx_init();
        ctx->mode = 2;
        ctx->state = SAVE_STATE_MOUNT;
    }
    if (ctx->state == SAVE_STATE_MOUNT) {
        /* Mount the card. */
        res = save_card_mount_first(ctx);
        msg = ctx->message;
        if (res == SAVE_DONE) {
            ctx->state = SAVE_STATE_OPEN;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
        } else if (res == SAVE_FAILED) {
            ctx->state = SAVE_STATE_ERROR;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            snd_play(SE_ERROR);
        }
    } else if (ctx->state == SAVE_STATE_OPEN) {
        /* Open the save file. */
        res = save_card_open(ctx);
        msg = ctx->message;
        if (res == SAVE_DONE) {
            ctx->state = SAVE_STATE_READ;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
        } else if (res == SAVE_FAILED) {
            ctx->state = SAVE_STATE_ERROR;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            snd_play(SE_ERROR);
        }
    } else if (ctx->state == SAVE_STATE_READ) {
        /* Read and check the file. */
        res = save_read(ctx);
        if (res == SAVE_DONE) {
            ctx->state = SAVE_STATE_FINISHED;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            snd_play(SE_DONE);
        } else if (res == SAVE_FAILED) {
            if (ctx->message == SAVE_MSG_DATA_CORRUPT) {
                ctx->state = SAVE_STATE_CORRUPT;
            } else {
                ctx->state = SAVE_STATE_ERROR;
            }
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            snd_play(SE_ERROR);
        }
        msg = ctx->message;
    } else if (ctx->state == SAVE_STATE_CORRUPT) {
        /* The file is corrupt: Delete or Continue without saving, then the delete question. */
        res = save_card_mount(ctx);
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
                    ctx->state = SAVE_STATE_CLOSE_ERASED;
                    ctx->sub = 0;
                    ctx->step = 0;
                    ctx->substep = SAVE_SUB_ISSUE;
                    snd_play(SE_DECIDE);
                }
                ctx->choice = 0;
            }
            if (TRIGGER(PAD_BUTTON_B)) {
                ctx->state = SAVE_STATE_CLOSE_CANCEL;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                ctx->choice = 0;
                snd_play(SE_CANCEL);
            }
        } else if (ctx->sub == 2) {
            msg = SAVE_MSG_DELETE_ASK;
            if (TRIGGER(PAD_BUTTON_A)) {
                ctx->state = SAVE_STATE_DELETE;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                snd_play(SE_DECIDE);
            } else if (TRIGGER(PAD_BUTTON_B)) {
                ctx->state = SAVE_STATE_CLOSE_CANCEL;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                snd_play(SE_CANCEL);
            }
        }
        if (res == SAVE_DONE) {
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
        } else if (res == SAVE_FAILED) {
            switch (ctx->card_result) {
            case CARD_RESULT_NOCARD:
                ctx->state = SAVE_STATE_ERROR;
                msg = ctx->message;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                snd_play(SE_ERROR);
                ctx->choice = 0;
                break;
            }
            if (ctx->detach_result == CARD_RESULT_NOCARD) {
                ctx->state = SAVE_STATE_ERROR;
                msg = ctx->message;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                snd_play(SE_ERROR);
                ctx->choice = 0;
            }
        }
    } else if (ctx->state == SAVE_STATE_DELETE) {
        /* Delete the file. */
        res = save_card_delete(ctx);
        msg = ctx->message;
        if (res == SAVE_DONE) {
            ctx->state = SAVE_STATE_ERROR;
            ctx->sub = 0;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            snd_play(SE_DONE);
        } else if (res == SAVE_FAILED) {
            ctx->state = SAVE_STATE_ERROR;
            ctx->sub = 0;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            snd_play(SE_ERROR);
        }
    } else if (ctx->state == SAVE_STATE_ERROR) {
        /* An error message: A leaves; a swapped card starts over. */
        res = save_card_mount(ctx);
        if (res == SAVE_DONE) {
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            ctx->sub = 0;
            if (ctx->retry == 2) {
                ctx->retry = 0;
                ctx->state = SAVE_STATE_MOUNT;
            }
        } else if (res == SAVE_FAILED) {
            msg = ctx->message;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
        }
        if (TRIGGER(PAD_BUTTON_A)) {
            ctx->state = SAVE_STATE_CLOSE_CANCEL;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            snd_play(SE_DECIDE);
        }
    } else if (ctx->state == SAVE_STATE_FINISHED) {
        /* Loaded: A leaves. */
        if (TRIGGER(PAD_BUTTON_A)) {
            ctx->state = SAVE_STATE_CLOSE_DONE;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            snd_play(SE_DECIDE);
        }
    }
    /* Close the card and report done, cancelled or erased. */
    if (ctx->state == SAVE_STATE_CLOSE_DONE || ctx->state == SAVE_STATE_CLOSE_CANCEL || ctx->state == SAVE_STATE_CLOSE_ERASED) {
        res = save_card_close(ctx);
        if (res == SAVE_DONE) {
            if (ctx->state == SAVE_STATE_CLOSE_DONE) {
                ret = SAVE_FLOW_DONE;
            } else if (ctx->state == SAVE_STATE_CLOSE_ERASED) {
                ret = SAVE_FLOW_ERASED;
            } else {
                ret = SAVE_FLOW_CANCELLED;
            }
            ctx->sub = 0;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            ctx->state = SAVE_STATE_INIT;
        } else if (res == SAVE_FAILED) {
            if (ctx->state == SAVE_STATE_CLOSE_DONE) {
                ret = SAVE_FLOW_DONE;
            } else if (ctx->state == SAVE_STATE_CLOSE_ERASED) {
                ret = SAVE_FLOW_ERASED;
            } else {
                ret = SAVE_FLOW_CANCELLED;
            }
            ctx->sub = 0;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
        }
    }
    if (msg == SAVE_MSG_NEEDS_FORMAT) {
        msg = SAVE_MSG_NEEDS_FORMAT_LOAD;
    }
    ctx->shown_message = msg;
    return ret;
}

/* Card check of NEW GAME: warns when a save file exists already, or asks whether to start anyway when the game cannot
   be saved. */
int save_flow_check(int unused)
{
    SaveCtx* ctx = save_get_ctx();
    int ret = 0;
    int msg;
    int res;

    msg = ctx->shown_message;
    if (ctx->state == SAVE_STATE_INIT) {
        save_ctx_init();
        ctx->mode = 0;
        ctx->state = SAVE_STATE_MOUNT;
    }
    if (ctx->state == SAVE_STATE_MOUNT) {
        /* Mount the card; a broken card asks to format. */
        res = save_card_mount_first(ctx);
        msg = ctx->message;
        if (res == SAVE_DONE) {
            ctx->state = SAVE_STATE_OPEN;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
        } else if (res == SAVE_FAILED) {
            switch (ctx->card_result) {
            case CARD_RESULT_BROKEN:
            case CARD_RESULT_ENCODING:
                ctx->state = SAVE_STATE_NEEDS_FORMAT;
                break;
            default:
                ctx->state = SAVE_STATE_ERROR;
                snd_play(SE_ERROR);
                break;
            }
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
        }
    } else if (ctx->state == SAVE_STATE_OPEN) {
        /* Open the file: an existing one shows the overwrite warning, a missing one goes to the space check. */
        res = save_card_open(ctx);
        msg = ctx->message;
        if (res == SAVE_DONE) {
            ctx->state = SAVE_STATE_DATA_EXISTS;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            snd_play(SE_ERROR);
        } else if (res == SAVE_FAILED) {
            switch (ctx->card_result) {
            case CARD_RESULT_NOFILE:
                ctx->state = SAVE_STATE_CHECK_SPACE;
                msg = SAVE_MSG_CHECKING;
                break;
            case CARD_RESULT_BROKEN:
                ctx->state = SAVE_STATE_NEEDS_FORMAT;
                break;
            case CARD_RESULT_IOERROR:
            default:
                ctx->state = SAVE_STATE_ERROR;
                snd_play(SE_ERROR);
                break;
            }
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
        }
    } else if (ctx->state == SAVE_STATE_CHECK_SPACE) {
        /* Check the free space for a new file. */
        res = save_card_check_space(ctx);
        msg = ctx->message;
        if (res == SAVE_DONE) {
            ctx->state = SAVE_STATE_CLOSE_DONE;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
        } else if (res == SAVE_FAILED) {
            switch (ctx->card_result) {
            case CARD_RESULT_BROKEN:
                ctx->state = SAVE_STATE_NEEDS_FORMAT;
                snd_play(SE_ERROR);
                break;
            case CARD_RESULT_READY:
                ctx->state = SAVE_STATE_ERROR;
                snd_play(SE_ERROR);
                break;
            default:
                ctx->state = SAVE_STATE_ERROR;
                snd_play(SE_ERROR);
                break;
            }
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
        }
    } else if (ctx->state == SAVE_STATE_FORMAT) {
        /* Format the card. */
        res = save_card_format(ctx);
        msg = ctx->message;
        if (res == SAVE_DONE) {
            ctx->state = SAVE_STATE_FINISHED;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            snd_play(SE_DONE);
        } else if (res == SAVE_FAILED) {
            ctx->state = SAVE_STATE_ERROR;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            snd_play(SE_ERROR);
        }
    } else if (ctx->state == SAVE_STATE_NEEDS_FORMAT) {
        /* The card needs formatting: Format or Continue without saving, then the format question. */
        res = save_card_mount(ctx);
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
                    ctx->state = SAVE_STATE_GO_ON_ASK;
                    ctx->sub = 0;
                    ctx->step = 0;
                    ctx->substep = SAVE_SUB_ISSUE;
                    snd_play(SE_CANCEL);
                }
                ctx->choice = 0;
            }
            if (TRIGGER(PAD_BUTTON_B)) {
                ctx->state = SAVE_STATE_GO_ON_ASK;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                ctx->choice = 0;
                snd_play(SE_CANCEL);
            }
        } else if (ctx->sub == 2) {
            msg = SAVE_MSG_FORMAT_ASK;
            if (TRIGGER(PAD_BUTTON_A)) {
                ctx->state = SAVE_STATE_FORMAT;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                snd_play(SE_DECIDE);
            } else if (TRIGGER(PAD_BUTTON_B)) {
                ctx->state = SAVE_STATE_GO_ON_ASK;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                snd_play(SE_CANCEL);
            }
        }
        if (res == SAVE_DONE) {
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
        } else if (res == SAVE_FAILED) {
            switch (ctx->card_result) {
            case CARD_RESULT_NOCARD:
                ctx->state = SAVE_STATE_ERROR;
                msg = ctx->message;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                snd_play(SE_ERROR);
                ctx->choice = 0;
                break;
            }
            if (ctx->detach_result == CARD_RESULT_NOCARD) {
                ctx->state = SAVE_STATE_ERROR;
                msg = ctx->message;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                snd_play(SE_ERROR);
                ctx->choice = 0;
            }
        }
    } else if (ctx->state == SAVE_STATE_ERROR) {
        /* An error message: A goes on to the start-anyway question. */
        res = save_card_mount(ctx);
        if (res == SAVE_DONE) {
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            ctx->sub = 0;
            if (ctx->retry == 2) {
                ctx->retry = 0;
                ctx->state = SAVE_STATE_MOUNT;
            }
        } else if (res == SAVE_FAILED) {
            msg = ctx->message;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
        }
        if (TRIGGER(PAD_BUTTON_A)) {
            ctx->state = SAVE_STATE_GO_ON_ASK;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            snd_play(SE_DECIDE);
        }
    } else if (ctx->state == SAVE_STATE_DATA_EXISTS) {
        /* Save data exists already: A starts the game, B cancels. */
        msg = SAVE_MSG_DATA_EXISTS;
        res = save_card_mount(ctx);
        if (res == SAVE_DONE) {
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
        } else if (res == SAVE_FAILED) {
            msg = ctx->message;
            ctx->state = SAVE_STATE_ERROR;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            snd_play(SE_ERROR);
        }
        if (TRIGGER(PAD_BUTTON_A)) {
            ctx->state = SAVE_STATE_CLOSE_DONE;
            snd_play(SE_DECIDE);
        } else if (TRIGGER(PAD_BUTTON_B)) {
            ctx->state = SAVE_STATE_CLOSE_CANCEL;
            snd_play(SE_CANCEL);
        }
    } else if (ctx->state == SAVE_STATE_GO_ON_ASK) {
        /* "Start game anyway?" Yes or No. */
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
                    ctx->state = SAVE_STATE_CLOSE_DONE;
                    snd_play(SE_DECIDE);
                } else if (ctx->choice == -1) {
                    ctx->state = SAVE_STATE_CLOSE_CANCEL;
                    snd_play(SE_CANCEL);
                }
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                ctx->choice = 0;
            }
            if (TRIGGER(PAD_BUTTON_B)) {
                ctx->state = SAVE_STATE_CLOSE_CANCEL;
                ctx->sub = 0;
                ctx->step = 0;
                ctx->substep = SAVE_SUB_ISSUE;
                ctx->choice = 0;
                snd_play(SE_CANCEL);
            }
        }
    } else if (ctx->state == SAVE_STATE_FINISHED) {
        /* Formatted: A starts the game. */
        if (TRIGGER(PAD_BUTTON_A)) {
            ctx->state = SAVE_STATE_CLOSE_DONE;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            snd_play(SE_DECIDE);
        }
    }
    /* Close the card and report done or cancelled. */
    if (ctx->state == SAVE_STATE_CLOSE_DONE || ctx->state == SAVE_STATE_CLOSE_CANCEL) {
        res = save_card_close(ctx);
        if (res == SAVE_DONE) {
            ret = ctx->state == SAVE_STATE_CLOSE_DONE ? SAVE_FLOW_DONE : SAVE_FLOW_CANCELLED;
            ctx->sub = 0;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
            ctx->state = SAVE_STATE_INIT;
        } else if (res == SAVE_FAILED) {
            ret = ctx->state == SAVE_STATE_CLOSE_DONE ? SAVE_FLOW_DONE : SAVE_FLOW_CANCELLED;
            ctx->sub = 0;
            ctx->step = 0;
            ctx->substep = SAVE_SUB_ISSUE;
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
    ctx->state = SAVE_STATE_INIT;
    ctx->sub = 0;
    ctx->step = 0;
    ctx->substep = SAVE_SUB_ISSUE;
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

/* CARD callback of the async calls: records the result for the slot in use. */
void save_card_cb(s32 chan, s32 result)
{
    SaveCtx* ctx = save_get_ctx();
    ctx->callback_fired = 1;
    if (chan == ctx->chan) {
        ctx->card_result = result;
    }
}

/* CARD detach callback of the mount: records a card pulled out while mounted. */
void save_card_detach_cb(s32 chan, s32 result)
{
    SaveCtx* ctx = save_get_ctx();
    ctx->detach_fired = 1;
    if (chan == ctx->chan) {
        ctx->detach_result = result;
    }
}
