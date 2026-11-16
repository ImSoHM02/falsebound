/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project (docs/sound-splits.md).
 *
 * State of the Konami sound driver: one 0x32A28 byte object at 0x80251760 reached through the
 * pointer g_sd. Layout recovered from the offsets used by src/sound/sd_master.cpp and
 * sd_stream.cpp (the other units use more of it, those parts are still opaque padding).
 *
 *   0x00000  6 stream banks    (0xE0 each: a 0x20 header, two SndSound entries)
 *   0x00540  8 group banks     (0x6020 each: a 0x20 header, 256 SndSound entries)
 *   0x30640  64 voices         (0x40 each)
 *   0x31680  6 stream records  (0xEC each)
 *   0x31C08  8 group records   (0x68 each)
 *   0x32054  event queue indices, 6 pending stream requests (0x30 each) at 0x32064
 *   0x32184  event queue (32 entries of 0x14 bytes)
 *   0x325A8  settings: volumes, output mode, random seed at 0x32A00
 *
 * Names are provisional. Offsets are the evidence.
 */
#ifndef SOUND_DRIVER_STATE_H
#define SOUND_DRIVER_STATE_H

#include <dolphin/ar.h>
#include <dolphin/ax.h>
#include <dolphin/axfx.h>
#include <dolphin/dvd.h>
#include <dolphin/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Voice flag bits (SndVoice.flags): which master volume applies, and what the voice belongs to. */
#define SND_VF_VOL_B 0x10000   /* master volume B (volume_b) */
#define SND_VF_VOL_A 0x20000   /* master volume A (volume_a) */
#define SND_VF_VOL_C 0x40000   /* master volume C (volume_c) */
#define SND_VF_VOL_MASK 0x70000
#define SND_VF_STREAM_MASK 0x180000 /* voice of a streamed (str.pac) sound */
#define SND_VF_STREAM 0x80000
#define SND_VF_STREAM_B 0x100000
#define SND_VF_GROUP_MASK 0x600000  /* voice of a one-shot (grp.pac) sound */
#define SND_VF_GROUP 0x200000
#define SND_VF_GROUP_B 0x400000
#define SND_VF_GROUP_PLAY 0x10000000 /* on every voice the one-shot players start; never read */

/* Stream flag bits (SndStream.flags, copied to its voices): header flags or-ed with the request's volume class. */
#define SND_SF_STEREO 0x20000000 /* two voices: both sounds of the stream bank play */

/*
 * Steps of the stream loader (the stream record's step field, sd_stream_loader_step). An event's code
 * (SndEvent.code) is the step the loader takes up when it handles the event.
 */
#define SND_LOAD_START 0xA     /* read the str.pac header of the stream's sound */
#define SND_LOAD_NEXT 0x64     /* read the next piece of sample data into the ARAM ring */
#define SND_LOAD_END 0x270F    /* finish the event (also the code of a cancelled one) */

/* One fade/volume ramp (0x1C bytes). cur is the integer volume (0 to 0x7F), fixed the same in 16.16. */
typedef struct SndFade {
    /* 0x00 */ u32 cmd;    /* pending command bits (0x1000, 0x2000, 0x4000, 0x8000) */
    /* 0x04 */ s32 cur;
    /* 0x08 */ s32 target;
    /* 0x0C */ s32 fixed;
    /* 0x10 */ s32 delta;
    /* 0x14 */ s32 timer;  /* stream fades only */
    /* 0x18 */ s32 mode;   /* stream fades only: 1 linear, 2 timed */
} SndFade;                 /* size 0x1C */

/*
 * One sound entry of a bank (0x60 bytes). The bytes come straight from the pack file (grp.pac or str.pac, big
 * endian; a file image): they are copied into the bank, not parsed.
 */
typedef struct SndSound {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ u32 sample_rate;
    /* 0x0C */ u16 loop_flag;
    /* 0x0E */ u16 format;      /* AX address format: 0 ADPCM, 10 PCM16, 25 PCM8 */
    /* 0x10 */ u32 loop_addr;   /* sample addresses in the bank's ARAM region (nibbles), added to the group base */
    /* 0x14 */ u32 end_addr;
    /* 0x18 */ u32 cur_addr;
    /* 0x1C */ u16 coef[16];    /* ADPCM coefficients */
    /* 0x3C */ u16 gain;
    /* 0x3E */ u16 pred_scale;
    /* 0x40 */ u16 yn1;
    /* 0x42 */ u16 yn2;
    /* 0x44 */ u16 loop_pred_scale;
    /* 0x46 */ u16 loop_yn1;
    /* 0x48 */ u16 loop_yn2;
    /* 0x4A */ u16 excl_class;  /* a sound of the same class still playing in the group is stopped first (0 none) */
    /* 0x4C */ u16 priority;
    /* 0x4E */ u16 volume;
    /* 0x50 */ u16 pan;         /* 0 left to 0x80 right */
    /* 0x52 */ u16 span;        /* surround */
    /* 0x54 */ u8 pad54[0x0C];
} SndSound;                     /* size 0x60 */

typedef struct SndStreamBank {
    /* 0x00 */ u8 header[0x20];
    /* 0x20 */ SndSound sound[2];
} SndStreamBank;                /* size 0xE0 */

typedef struct SndGroupBank {
    /* 0x00 */ u32 sample_size; /* bytes of sample data behind the 0x6020 byte bank header */
    /* 0x04 */ s32 count;      /* number of sounds in the bank, 0 = no bank loaded */
    /* 0x08 */ u8 header[0x18];
    /* 0x20 */ SndSound sound[256];
} SndGroupBank;                 /* size 0x6020 */

/* An AX voice and what it plays (0x40 bytes). */
typedef struct SndVoice {
    /* 0x00 */ AXVPB* vpb;
    /* 0x04 */ u32 flags;    /* SND_VF_*; 0 = free */
    /* 0x08 */ u32 state;    /* bit 0 releasing, 0x10 / 0x200 paused by the driver, 0x80 starting, 0x7B0 ... */
    /* 0x0C */ u32 age;      /* frames since start (stops counting at -1) */
    /* 0x10 */ s32 owner;    /* group or stream index */
    /* 0x14 */ s32 slot;     /* sound slot / channel inside the owner */
    /* 0x18 */ s32 excl_class; /* SndSound.excl_class of the sound */
    /* 0x1C */ s32 mix_vol;  /* base mixer volume of the sound */
    /* 0x20 */ s32 pan;
    /* 0x24 */ s32 span;
    /* 0x28 */ s32 vol;      /* current 0 to 0x7F */
    /* 0x2C */ s32 vol_target;
    /* 0x30 */ s32 vol_fixed;
    /* 0x34 */ s32 vol_delta;
    /* 0x38 */ u16 sound_id; /* sound id (0x9nbb) of a sequence entry, 0 otherwise */
    /* 0x3A */ u16 pad3A;
    /* 0x3C */ s32 seq_key;  /* key of the sequence that started the voice, 0 none */
} SndVoice;                  /* size 0x40 */

/* A streamed sound (0xEC bytes). */
typedef struct SndStream {
    /* 0x00 */ u32 flags;      /* SND_SF_STEREO, SND_VF_* volume class, 0x40000000 / 0x80000000: request kind */
    /* 0x04 */ u32 state;      /* 0x10 / 0x200 paused, 0x20, 0x80, 0x7F0, 0x80000000 / 0x40000000 */
    /* 0x08 */ s32 mask;  /* streams started together (bit n = stream n), handed to sd_streams_stop */
    /* 0x0C */ s32 timer;
    /* 0x10 */ s32 load_step;  /* step of the stream loader (SND_LOAD_*; other values are its inner steps) */
    /* 0x14 */ u16 sound_id;   /* id of the request that started the stream (SndStreamReq.id) */
    /* 0x16 */ u16 pad16;
    /* 0x18 */ s32 id;
    /* 0x1C */ s32 key;
    /* 0x20 */ s32 voice[2];   /* indices into the voice table, -1 none */
    /* 0x28 */ s32 aram_addr;
    /* 0x2C */ s32 aram_size;
    /* 0x30 */ u32 chunk_count; /* number of pieces of the ARAM ring (aram_size / 0x40000) */
    /* 0x34 */ s32 chunk_size; /* bytes of one piece of the ARAM ring: aram_size divided by the number of pieces */
    /* 0x38 */ s32 play_chunk; /* the piece the voice plays now */
    /* 0x3C */ u32 fill_chunk; /* the piece filled next; the serial of the next event (wraps at the number of pieces) */
    /* 0x40 */ SndFade fade[3];
    /* 0x94 */ u32 pitch_flags;
    /* 0x98 */ s32 pitch;     /* sample rate */
    /* 0x9C */ s32 pitch_target;
    /* 0xA0 */ s32 pitch_fixed;
    /* 0xA4 */ s32 pitch_delta;
    /* 0xA8 */ s32 pitch_timer; /* the pitch ramp's timer and mode, laid out as SndFade.timer / .mode */
    /* 0xAC */ s32 pitch_mode;
    /* 0xB0 */ s32 fB0;
    /* 0xB4 */ s32 read_offset; /* bytes of sample data read so far (read offset past the 0xE0 header) */
    /* 0xB8 */ s32 file_offset; /* where the stream's entry starts in str.pac (SndStreamReq.file_offset) */
    /* 0xBC */ s32 mono;
    /* 0xC0 */ s32 reading;     /* 1 while data is read into the ring (progress events posted), 0 at the end */
    /* 0xC4 */ s32 loops;       /* loop_flag of the stream's sound */
    /* 0xC8 */ s32 loop_addr;   /* loop_addr of the stream's sound */
    /* 0xCC */ s32 end_addr;   /* end address of the sample data (nibbles) */
    /* 0xD0 */ u32 loop_hi;
    /* 0xD4 */ u32 loop_end;
    /* 0xD8 */ u32 pos;
    /* 0xDC */ u32 pos_prev;
    /* 0xE0 */ s32 end_off;
    /* 0xE4 */ AXPBADPCMLOOP adpcm_loop;
    /* 0xEA */ u16 padEA;
} SndStream;                   /* size 0xEC */

/* A one-shot sound group (0x68 bytes). */
typedef struct SndGroup {
    /* 0x00 */ u32 flags;      /* 0x7F0: busy bits */
    /* 0x04 */ s32 entry;     /* DVD entry number of grp.pac, -1 none */
    /* 0x08 */ s32 bank;       /* index of the loaded bank in grp.pac, -1 none */
    /* 0x0C */ u32 aram_base;  /* start of the bank's ARAM region (in samples units: ARAM base + offset) */
    /* 0x10 */ s32 aram_size;
    /* 0x14 */ SndFade fade[3];
} SndGroup;                    /* size 0x68 */

/* A stream request waiting for its stream to become free (0x30 bytes). */
typedef struct SndStreamReq {
    /* 0x00 */ u16 id;
    /* 0x02 */ u16 pad02;
    /* 0x04 */ s32 path;
    /* 0x08 */ s32 key;
    /* 0x0C */ s32 file_offset;  /* copied to SndStream.file_offset */
    /* 0x10 */ u32 flags;
    /* 0x14 */ s32 stop_delay;     /* time until the stream stops (0 = plays on; -5 per tick) */
    /* 0x18 */ s32 fade_in_time;   /* fade slot 0 runs from 0 to fade_in_volume over this time when the stream starts */
    /* 0x1C */ s32 fade_in_volume;
    /* 0x20 */ s32 volume1;        /* start volume of fade slot 1 (sd_streams_set_volume) */
    /* 0x24 */ s32 volume2;        /* start volume of fade slot 2 */
    /* 0x28 */ u32 mask;
    /* 0x2C */ u32 pending;
} SndStreamReq;                /* size 0x30 */

/* A queued group bank load (0xC bytes). */
typedef struct SndGroupReq {
    /* 0x0 */ s32 group;
    /* 0x4 */ s32 entry;   /* DVD entry number of grp.pac */
    /* 0x8 */ u32 offset;  /* where the bank sits in grp.pac (an entry of the header table) */
} SndGroupReq;             /* size 0xC */

/* An event for the host (0x14 bytes). */
typedef struct SndEvent {
    /* 0x00 */ s32 stream;
    /* 0x04 */ s32 id;
    /* 0x08 */ s32 code;       /* SND_LOAD_START started, SND_LOAD_NEXT progress, SND_LOAD_END cancelled */
    /* 0x0C */ u32 flags;
    /* 0x10 */ s32 serial;
} SndEvent;                    /* size 0x14 */

/* A running timed sound sequence (sd_seq_start starts it, sd_seq_step steps it every 16 frames); seq_slot holds 4. */
typedef struct SndSeqSlot {
    /* 0x0 */ u16 id;    /* id of the sequence (0 = slot free) */
    /* 0x2 */ u16 pad;
    /* 0x4 */ s32 key;   /* its key: sequences with the same key replace each other */
} SndSeqSlot;

typedef struct SndState {
    /* 0x00000 */ SndStreamBank stream_bank[6];
    /* 0x00540 */ SndGroupBank group_bank[8];
    /* 0x30640 */ SndVoice voice[64];
    /* 0x31640 */ u8 pad31640[0x40];
    /* 0x31680 */ SndStream stream[6];
    /* 0x31C08 */ SndGroup group[8];
    /* 0x31F48 */ u8 pad31F48[4];
    /* 0x31F4C */ DVDFileInfo grp_pack_file;   /* sd_intr/grp.pac, the header read by sd_read_pack_headers */
    /* 0x31F88 */ DVDFileInfo str_pack_file;   /* sd_strm/str.pac */
    /* 0x31FC4 */ u8 pad31FC4[0x3C];
    /* 0x32000 */ s32 grp_header_ready;        /* set by the read callbacks of sd_read_pack_headers */
    /* 0x32004 */ s32 str_header_ready;
    /* 0x32008 */ u8 pad32008[0x4C];
    /* 0x32054 */ u32 ev_head;     /* event queue: next entry to hand out */
    /* 0x32058 */ u32 ev_tail;     /* next free entry (32 entries, wraps with & 0x1F) */
    /* 0x3205C */ s32 ev_stream;   /* stream of the event being handled, -1 none */
    /* 0x32060 */ s32 xfer;       /* bytes of the current stream read (see sd_stream_loader_step) */
    /* 0x32064 */ SndStreamReq req[6];
    /* 0x32184 */ SndEvent event[32];
    /* 0x32404 */ DVDFileInfo stream_file;   /* the file of the stream read in progress (str.pac entry) */
    /* 0x32440 */ u32 greq_head;   /* bank load queue: next request to run */
    /* 0x32444 */ u32 greq_tail;   /* next free entry (16 entries) */
    /* 0x32448 */ u32 bank_load_step;   /* step of the bank loader (sd_bank_loader_step), 0 idle */
    /* 0x3244C */ SndGroupReq greq[16];  /* pending bank loads (head greq_head, tail greq_tail, busy bank_load_step) */
    /* 0x3250C */ DVDFileInfo group_file;     /* grp.pac, bank loads of sd_bank_loader_step */
    /* 0x32548 */ u8 pad32548[0x20];
    /* 0x32568 */ ARQRequest arq_stream;       /* stream data to ARAM */
    /* 0x32588 */ ARQRequest arq_group;        /* bank data to ARAM */
    /* 0x325A8 */ u32 aram_chunk;
    /* 0x325AC */ s32 unused_limit;   /* first value of sd_set_voice_limits; not read */
    /* 0x325B0 */ s32 one_shot_max;   /* most one-shot voices at once (sd_make_room frees one above it) */
    /* 0x325B4 */ s32 volume_b;
    /* 0x325B8 */ s32 volume_a;
    /* 0x325BC */ s32 volume_c;
    /* 0x325C0 */ u32 busy_flags;  /* 2: stream read in flight, 4: bank read in flight (the callbacks clear them) */
    /* 0x325C4 */ u8 pad325C4[4];
    /* 0x325C8 */ s32 stereo;
    /* 0x325CC */ u8 pad325CC[0x1E4];
    /* 0x327B0 */ struct AXFX_REVERBSTD reverb; /* AXFXReverbStd state, set up by sd_reverb_setup */
    /* 0x32904 */ u8 pad32904[0xFC];
    /* 0x32A00 */ u32 seed;
    /* 0x32A04 */ u32 seq_frame;   /* frame counter of sd_seq_step */
    /* 0x32A08 */ SndSeqSlot seq_slot[4]; /* the running sequences */
} SndState;                    /* size 0x32A28 */


/*
 * Stride views. The original code reaches the per-voice, per-stream, per-request and per-event records by stepping
 * a pointer through the state object in record-sized strides and using big member offsets (g_sd + i * stride, then
 * the member offset). These types reproduce that addressing: SND_VIEW(SndVoiceView, i, 0x40)->voice.
 */
typedef struct SndVoiceView { u8 pad[0x30640]; SndVoice voice; } SndVoiceView;
typedef struct SndStreamView { u8 pad[0x31680]; SndStream stream; } SndStreamView;
typedef struct SndReqView { u8 pad[0x32064]; SndStreamReq req; } SndReqView;
typedef struct SndEventView { u8 pad[0x32184]; SndEvent event; } SndEventView;
/* The *HiView types: the same views from g_sd + 0x30000 (the address is formed as base + i * stride + 0x30000). */
typedef struct SndVoiceHiView { u8 pad[0x640]; SndVoice voice; } SndVoiceHiView;
typedef struct SndBankView { u8 pad[0x540]; SndGroupBank bank; } SndBankView;
typedef struct SndSeqView { u8 pad[0x32A08]; SndSeqSlot seq; } SndSeqView;
typedef struct SndSeqHiView { u8 pad[0x2A08]; SndSeqSlot seq; } SndSeqHiView;
typedef struct SndStreamHiView { u8 pad[0x1680]; SndStream stream; } SndStreamHiView;
typedef struct SndGroupHiView { u8 pad[0x1C08]; SndGroup group; } SndGroupHiView;
typedef struct SndGreqHiView { u8 pad[0x244C]; SndGroupReq greq; } SndGreqHiView;
#define SND_HI_VIEW(T, i, stride) ((T*)((char*)g_sd + 0x30000 + (i) * (stride)))
#define SND_VIEW(T, i, stride) ((T*)((char*)g_sd + (i) * (stride)))

extern SndState* g_sd;

#ifdef __cplusplus
}
#endif

#endif /* SOUND_DRIVER_STATE_H */
