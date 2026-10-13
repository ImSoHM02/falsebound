// Original decompilation work for this project (Dolphin SDK THP audio decoder; Melee has no counterpart).
#include <dolphin.h>

#include <dolphin/thp/thp.h>

static void __THPAudioInitialize(THPAudioDecodeInfo* info, u8* ptr);
static s32 __THPAudioGetNewSample(THPAudioDecodeInfo* info);

/**
 * Decodes one ADPCM audio record (one or two channels, 4-bit samples with a
 * per-byte predictor/scale) into 16-bit PCM. flag == 1 writes the two channels
 * back to back, anything else interleaves them. Returns the sample count.
 */
u32 THPAudioDecode(s16* audioBuffer, u8* audioFrame, s32 flag)
{
    THPAudioRecordHeader* header;
    THPAudioDecodeInfo decInfo;
    u8* left;
    u8* right;
    s16* decLeftPtr;
    s16* decRightPtr;
    s16 yn1;
    s16 yn2;
    u32 i;
    s32 step;
    s32 sample;
    s64 yn;

    if (audioBuffer == NULL || audioFrame == NULL) {
        return 0;
    }

    header = (THPAudioRecordHeader*) audioFrame;
    left = audioFrame + sizeof(THPAudioRecordHeader);
    right = left + header->offsetNextChannel;

    if (flag == 1) {
        decRightPtr = audioBuffer;
        decLeftPtr = audioBuffer + header->sampleSize;
        step = 1;
    } else {
        decRightPtr = audioBuffer;
        decLeftPtr = audioBuffer + 1;
        step = 2;
    }

    if (header->offsetNextChannel == 0) {
        __THPAudioInitialize(&decInfo, left);
        yn1 = header->lYn1;
        yn2 = header->lYn2;
        for (i = 0; i < header->sampleSize; i++) {
            sample = __THPAudioGetNewSample(&decInfo);
            yn = header->lCoef[decInfo.pred][1] * yn2;
            yn += header->lCoef[decInfo.pred][0] * yn1;
            yn += (sample << decInfo.scale) << 11;
            yn <<= 5;
            if ((u16) (yn & 0xFFFF) > 0x8000) {
                yn += 0x10000;
            } else if ((u16) (yn & 0xFFFF) == 0x8000) {
                if ((yn & 0x10000)) {
                    yn += 0x10000;
                }
            }
            if (yn > 2147483647LL) {
                yn = 2147483647LL;
            }
            if (yn < -2147483648LL) {
                yn = -2147483648LL;
            }
            *decLeftPtr = (s16) (yn >> 16);
            decLeftPtr += step;
            *decRightPtr = (s16) (yn >> 16);
            decRightPtr += step;
            yn2 = yn1;
            yn1 = (s16) (yn >> 16);
        }
    } else {
        __THPAudioInitialize(&decInfo, left);
        yn1 = header->lYn1;
        yn2 = header->lYn2;
        for (i = 0; i < header->sampleSize; i++) {
            sample = __THPAudioGetNewSample(&decInfo);
            yn = header->lCoef[decInfo.pred][1] * yn2;
            yn += header->lCoef[decInfo.pred][0] * yn1;
            yn += (sample << decInfo.scale) << 11;
            yn <<= 5;
            if ((u16) (yn & 0xFFFF) > 0x8000) {
                yn += 0x10000;
            } else if ((u16) (yn & 0xFFFF) == 0x8000) {
                if ((yn & 0x10000)) {
                    yn += 0x10000;
                }
            }
            if (yn > 2147483647LL) {
                yn = 2147483647LL;
            }
            if (yn < -2147483648LL) {
                yn = -2147483648LL;
            }
            *decLeftPtr = (s16) (yn >> 16);
            decLeftPtr += step;
            yn2 = yn1;
            yn1 = (s16) (yn >> 16);
        }
        __THPAudioInitialize(&decInfo, right);
        yn1 = header->rYn1;
        yn2 = header->rYn2;
        for (i = 0; i < header->sampleSize; i++) {
            sample = __THPAudioGetNewSample(&decInfo);
            yn = header->rCoef[decInfo.pred][1] * yn2;
            yn += header->rCoef[decInfo.pred][0] * yn1;
            yn += (sample << decInfo.scale) << 11;
            yn <<= 5;
            if ((u16) (yn & 0xFFFF) > 0x8000) {
                yn += 0x10000;
            } else if ((u16) (yn & 0xFFFF) == 0x8000) {
                if ((yn & 0x10000)) {
                    yn += 0x10000;
                }
            }
            if (yn > 2147483647LL) {
                yn = 2147483647LL;
            }
            if (yn < -2147483648LL) {
                yn = -2147483648LL;
            }
            *decRightPtr = (s16) (yn >> 16);
            decRightPtr += step;
            yn2 = yn1;
            yn1 = (s16) (yn >> 16);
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
