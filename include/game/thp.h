/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * The movie (THP) player, src/game/thp.c, 0x800CAF74-0x800CCF1C. It is the
 * Dolphin SDK "THPSimple" demo player folded into one structure that lives in
 * the game arena (game_arena_base + 0xC8000, 0x2AB0 bytes), driven by a
 * detached thread (priority 9) that runs a small state machine, by DVD read
 * callbacks (the THP file is read one frame at a time through the game's file
 * loader, request ids 0x5000xxxx) and by the AI DMA callback that mixes the
 * movie's audio into the sound driver's output buffer. Video frames are
 * decoded with the SDK's THPVideoDecode (src/dolphin/thp/THPDec.c) into three
 * planes (Y, U, V) that fn_800CB014 draws as a 640x480 quad with a 4 stage TEV
 * that does the YUV to RGB conversion. Audio is decoded with THPAudioDecode
 * into a ring of six buffers.
 *
 * Scene 10 (SCENE_MOVIE) drives it: fn_800CD... no, scene 10 calls
 * fn_800CB8A4 each logic frame (decode the next frame), fn_800CAF74 from the
 * HUD pass (draw) and fn_800CC794 on exit (see docs/game-structs.md).
 */
#ifndef GAME_THP_H
#define GAME_THP_H

#include <dolphin/ai.h>
#include <dolphin/os.h>
#include <dolphin/types.h>

/* How many decoded-but-not-yet-shown frames the reader keeps ahead (read ring). */
#define MOVIE_READ_BUFS 20
/* Audio buffers of the decode-to-mixer ring. */
#define MOVIE_AUDIO_BUFS 6
/* Offset of the player in the game arena. */
#define MOVIE_ARENA_OFFSET 0xC8000

/* stage values (MovieState.stage) */
#define MOVIE_STAGE_IDLE 0
#define MOVIE_STAGE_STOPPED 1
#define MOVIE_STAGE_OPEN 2    /* file name set, waiting to read the header */
#define MOVIE_STAGE_PLAYING 12

/* The 0x30 byte THP file header (version 1.0). */
typedef struct MovieHeader {
    /* 0x00 */ char magic[4]; /* "THP" */
    /* 0x04 */ u32 version;   /* 0x00010000 */
    /* 0x08 */ u32 max_buffer_size;
    /* 0x0C */ u32 max_audio_samples;
    /* 0x10 */ f32 fps;
    /* 0x14 */ u32 num_frames;
    /* 0x18 */ u32 first_frame_size;
    /* 0x1C */ u32 data_size;
    /* 0x20 */ u32 component_offset;
    /* 0x24 */ u32 offsets_offset;
    /* 0x28 */ u32 first_frame_offset;
    /* 0x2C */ u32 last_frame_offset;
} MovieHeader;

/* Component table at THP header.component_offset: how many components a frame holds and what each is (0 video, 1 audio). */
typedef struct MovieCompInfo {
    /* 0x00 */ u32 num_components;
    /* 0x04 */ u8 frame_comp[16];
} MovieCompInfo; /* size 0x14 */

typedef struct MovieVideoInfo {
    /* 0x0 */ u32 width;
    /* 0x4 */ u32 height;
} MovieVideoInfo; /* size 8 (THP 1.0) */

typedef struct MovieAudioInfo {
    /* 0x0 */ u32 channels;
    /* 0x4 */ u32 frequency;
    /* 0x8 */ u32 samples;
} MovieAudioInfo; /* size 0xC (THP 1.0) */

/* One slot of the frame ring: the raw (still compressed) frame as read from the disc. */
typedef struct MovieBuf {
    /* 0x0 */ u8* data;
    /* 0x4 */ u32 frame;  /* number of the frame held */
    /* 0x8 */ s32 filled; /* 1 once the read finished, until the frame is decoded */
} MovieBuf;

/* The three planes THPVideoDecode writes and the number of the frame they hold. */
typedef struct MoviePlanes {
    /* 0x0 */ u8* y;
    /* 0x4 */ u8* u;
    /* 0x8 */ u8* v;
    /* 0xC */ s32 cur_frame; /* -1 before the first frame is decoded */
} MoviePlanes; /* size 0x10 */

/* One slot of the audio ring: decoded 16 bit stereo samples waiting for the mixer. */
typedef struct MovieAudioBuf {
    /* 0x0 */ s16* base;
    /* 0x4 */ s16* cur;    /* next sample the mixer takes */
    /* 0x8 */ u32 remain;  /* samples (L and R pairs) left; 0 = empty */
} MovieAudioBuf;

/* The player state, 0x24C bytes (cleared when a movie is opened). */
typedef struct MovieState {
    /* 0x000 */ MovieHeader hdr;
    /* 0x030 */ MovieCompInfo comp;
    /* 0x044 */ MovieVideoInfo video;
    /* 0x04C */ MovieAudioInfo audio;
    /* 0x058 */ MovieBuf rbuf[MOVIE_READ_BUFS];
    /* 0x148 */ MovieAudioBuf abuf[MOVIE_AUDIO_BUFS];
    /* 0x190 */ MoviePlanes planes;
    /* 0x1A0 */ char path[0x80];
    /* 0x220 */ u8* buf_base; /* start of the memory the frame/audio buffers are carved from */
    /* 0x224 */ u8* work;     /* THPVideoDecode work area (right behind them) */
    /* 0x228 */ f32 vol_cur;
    /* 0x22C */ f32 vol_target;
    /* 0x230 */ f32 vol_step; /* added per sample while fade_left != 0 */
    /* 0x234 */ u32 next_off;  /* file offset of the next frame to read */
    /* 0x238 */ u32 next_size; /* its size (taken from the previous frame's header) */
    /* 0x23C */ s32 fade_left; /* samples of the volume fade left */
    /* 0x240 */ u32 read_frame; /* next frame number to read */
    /* 0x244 */ u8 read_idx;    /* ring slot the next read goes to */
    /* 0x245 */ u8 disp_idx;    /* ring slot the next decode takes */
    /* 0x246 */ u8 audio_wr;    /* audio ring slot the decoder fills */
    /* 0x247 */ u8 audio_rd;    /* audio ring slot the mixer drains */
    /* 0x248 */ u8 stage;       /* open state machine, see fn_800CC0B4; 0xC = playing */
    /* 0x249 */ u8 pending;     /* header reads still in flight */
    /* 0x24A */ u8 has_audio : 1;
    /* 0x24A */ u8 audio_on : 1;
    /* 0x24A */ u8 paused : 1;
    /* 0x24A */ u8 loop : 1;
    /* 0x24A */ u8 error : 1;
    /* 0x24B */ u8 pad_24B;
} MovieState; /* size 0x24C */

typedef struct MoviePlayer {
    /* 0x0000 */ u8 scratch[0x40];   /* DMA aligned landing area of the header reads (copied to the state by fn_800CC020) */
    /* 0x0040 */ s16 dma[2][0x140];  /* the two AI DMA buffers, 160 stereo samples each */
    /* 0x0540 */ MovieState st;
    /* 0x078C */ u8 pad_78C[4];
    /* 0x0790 */ OSThread thread;    /* 0x310 bytes */
    /* 0x0AA0 */ u8 stack[0x2000];
    /* 0x2AA0 */ AIDCallback old_cb; /* the sound driver's AI DMA callback this one replaced */
    /* 0x2AA4 */ u32 prev_buf;       /* DMA buffer the old callback queued one call ago */
    /* 0x2AA8 */ u32 cur_src;        /* DMA buffer the old callback queued last (mixed with the movie audio) */
    /* 0x2AAC */ u8 buf_idx;         /* DMA buffer being filled */
    /* 0x2AAD */ u8 mode;            /* 0 own DMA, 1 and 2 mix into the sound driver's output */
    /* 0x2AAE */ u8 pad_2AAE[2];
} MoviePlayer; /* size 0x2AB0 */

/* fn_800CAF74 and the rest: see src/game/thp.c for what each does. */
int fn_800CAF74(s32 slot);
int fn_800CB014(f32 x, f32 y, f32 z, f32 w, f32 h);
int fn_800CB6F4(void);
int fn_800CB738(void);
int fn_800CB8A4(void);
int fn_800CBA78(int fade, f32 volume);
int fn_800CBBD8(int on);
int fn_800CBC88(int pause);
int fn_800CBD28(void);
int fn_800CBD9C(void);
int fn_800CC590(void);
int fn_800CC64C(char* path, int loop);
int fn_800CC74C(int index, int loop);
int fn_800CC794(void);
int fn_800CCD4C(int mode);

#endif /* GAME_THP_H */
