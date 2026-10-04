// Original decompilation work for this project (Dolphin SDK THP audio decoder; Melee has no counterpart).
#include <dolphin.h>

#include <dolphin/thp/thp.h>

static void __THPAudioInitialize(THPAudioDecodeInfo* info, u8* ptr);
static s32 __THPAudioGetNewSample(THPAudioDecodeInfo* info);

/**
 * Decodes one ADPCM audio record (one or two channels, 4-bit samples with a
 * per-byte predictor/scale) into 16-bit PCM. flag == 1 writes the two channels
 * back to back, anything else interleaves them. Returns the sample count.
 *
 * Still not byte-exact: 10 instruction words differ, all in register numbers
 * of the stereo path (buf1 and the hoisted step*2 trade r28/r29). `low` is
 * unused; its position in the declaration list is needed for the frame layout.
 */
u32 THPAudioDecode(s16* audioBuffer, u8* audioFrame, s32 flag)
{
    s16* buf1;
    THPAudioRecordHeader* header;
    u32 low;
    THPAudioDecodeInfo decInfo;
    u8* ptr;
    u8* ptr2;
    s16* buf2;
    s32 step;
    s16 yn1;
    u32 i;
    s16 yn2;
    s32 sample;
    s64 acc;
    s16 out;

    if (audioBuffer == NULL || audioFrame == NULL) {
        return 0;
    }

    header = (THPAudioRecordHeader*) audioFrame;
    ptr = audioFrame + sizeof(THPAudioRecordHeader);
    ptr2 = ptr + header->offsetNextChannel;

    if (flag == 1) {
        buf2 = audioBuffer;
        buf1 = audioBuffer + header->sampleSize;
        step = 1;
    } else {
        buf2 = audioBuffer;
        buf1 = audioBuffer + 1;
        step = 2;
    }

    if (header->offsetNextChannel == 0) {
        __THPAudioInitialize(&decInfo, ptr);
        yn1 = header->lYn1;
        yn2 = header->lYn2;
        for (i = 0; i < header->sampleSize; i++) {
            sample = __THPAudioGetNewSample(&decInfo);
            acc = (s64) (header->lCoef[decInfo.pred][1] * yn2);
            acc += header->lCoef[decInfo.pred][0] * yn1;
            acc += (sample << decInfo.scale) << 11;
            acc <<= 5;
            if ((u16) (acc & 0xFFFF) > 0x8000) {
                acc += 0x10000;
            } else if ((u16) (acc & 0xFFFF) == 0x8000 && (acc & 0x10000) != 0) {
                acc += 0x10000;
            }
            if (acc > 0x7FFFFFFF) {
                acc = 0x7FFFFFFF;
            }
            if (acc < -0x80000000LL) {
                acc = -0x80000000LL;
            }
            acc >>= 16;
            *buf1 = (s16) acc;
            yn2 = yn1;
            out = (s16) acc;
            yn1 = out;
            *buf2 = out;
            buf1 += step;
            buf2 += step;
        }
    } else {
        __THPAudioInitialize(&decInfo, ptr);
        yn1 = header->lYn1;
        yn2 = header->lYn2;
        for (i = 0; i < header->sampleSize; i++) {
            sample = __THPAudioGetNewSample(&decInfo);
            acc = (s64) (header->lCoef[decInfo.pred][1] * yn2);
            acc += header->lCoef[decInfo.pred][0] * yn1;
            acc += (sample << decInfo.scale) << 11;
            acc <<= 5;
            if ((u16) (acc & 0xFFFF) > 0x8000) {
                acc += 0x10000;
            } else if ((u16) (acc & 0xFFFF) == 0x8000 && (acc & 0x10000) != 0) {
                acc += 0x10000;
            }
            if (acc > 0x7FFFFFFF) {
                acc = 0x7FFFFFFF;
            }
            if (acc < -0x80000000LL) {
                acc = -0x80000000LL;
            }
            acc >>= 16;
            *buf1 = (s16) acc;
            yn2 = yn1;
            yn1 = (s16) acc;
            buf1 += step;
        }
        __THPAudioInitialize(&decInfo, ptr2);
        yn1 = header->rYn1;
        yn2 = header->rYn2;
        for (i = 0; i < header->sampleSize; i++) {
            sample = __THPAudioGetNewSample(&decInfo);
            acc = (s64) (header->rCoef[decInfo.pred][1] * yn2);
            acc += header->rCoef[decInfo.pred][0] * yn1;
            acc += (sample << decInfo.scale) << 11;
            acc <<= 5;
            if ((u16) (acc & 0xFFFF) > 0x8000) {
                acc += 0x10000;
            } else if ((u16) (acc & 0xFFFF) == 0x8000 && (acc & 0x10000) != 0) {
                acc += 0x10000;
            }
            if (acc > 0x7FFFFFFF) {
                acc = 0x7FFFFFFF;
            }
            if (acc < -0x80000000LL) {
                acc = -0x80000000LL;
            }
            acc >>= 16;
            *buf2 = (s16) acc;
            yn2 = yn1;
            yn1 = (s16) acc;
            buf2 += step;
        }
    }

    return header->sampleSize;
}

static s32 __THPAudioGetNewSample(THPAudioDecodeInfo* info)
{
    s32 sample;

    if ((info->offsetNibbles & 0xF) == 0) {
        info->pred = (u8) ((*info->ptr >> 4) & 0x7);
        info->scale = (u8) (*info->ptr & 0xF);
        info->ptr++;
        info->offsetNibbles += 2;
    }

    if (info->offsetNibbles & 1) {
        sample = (s32) ((*info->ptr << 28) >> 28);
        info->ptr++;
        // Dead read after the increment: it keeps the pointer store ahead of
        // the shift in the scheduler (found with the permuter), no code is emitted.
        (void) *info->ptr;
    } else {
        sample = (s32) (((*info->ptr & 0xF0) << 24) >> 28);
    }
    info->offsetNibbles++;
    return sample;
}

static void __THPAudioInitialize(THPAudioDecodeInfo* info, u8* ptr)
{
    info->ptr = ptr;
    info->offsetNibbles = 2;
    info->pred = (u8) ((*info->ptr >> 4) & 0x7);
    info->scale = (u8) (*info->ptr & 0xF);
    info->ptr++;
}
