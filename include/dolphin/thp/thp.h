// Adapted from doldecomp/melee libs/dolphin/include/dolphin/thp/thp.h @ 3a2a8c0
// Rewritten for the older Dolphin SDK revision of the THP decoder used by
// this game: the file info is 0x6BC bytes (Melee's is 0x908) and the decoder
// keeps its state in file-scope statics instead of passing it around.
#ifndef THP_H
#define THP_H

#include <dolphin/os.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef u8 THPSample;
typedef s16 THPCoeff;
typedef f32 THPQuantTab[64];

typedef struct _THPHuffmanTab {
    /* 0x00 */ u8 quick[32];
    /* 0x20 */ u8 increment[32];
    /* 0x40 */ u8* Vij;
    /* 0x44 */ s32 maxCode[18];
    /* 0x8C */ s32 valPtr[18];
    /* 0xD4 */ u8 pad[0xE0 - 0xD4];
} THPHuffmanTab; // size = 0xE0

typedef struct _THPComponent {
    /* 0x0 */ u8 quantizationTableSelector;
    /* 0x1 */ u8 DCTableSelector;
    /* 0x2 */ u8 ACTableSelector;
    /* 0x4 */ THPCoeff predDC;
} THPComponent; // size = 0x6

typedef struct _THPFileInfo {
    /* 0x000 */ THPQuantTab quantTabs[3];
    /* 0x300 */ THPHuffmanTab huffmanTabs[4];
    /* 0x680 */ THPComponent components[3];
    /* 0x692 */ u16 xPixelSize;
    /* 0x694 */ u16 yPixelSize;
    /* 0x696 */ u16 MCUsPerRow;
    /* 0x698 */ u16 decompressedY;
    /* 0x69C */ u8* c;
    /* 0x6A0 */ u32 currByte;
    /* 0x6A4 */ u32 cnt;
    /* 0x6A8 */ u8 validHuffmanTabs;
    /* 0x6A9 */ u8 RST;
    /* 0x6AA */ u16 nMCU;
    /* 0x6AC */ u16 currMCU;
    /* 0x6B0 */ u8* dLC[3];
} THPFileInfo; // size = 0x6BC

/**
 * Header of one audio record of a THP frame. The samples are ADPCM nibbles
 * that follow the header.
 */
typedef struct _THPAudioRecordHeader {
    /* 0x00 */ u32 offsetNextChannel;
    /* 0x04 */ u32 sampleSize;
    /* 0x08 */ s16 lCoef[8][2];
    /* 0x28 */ s16 rCoef[8][2];
    /* 0x48 */ s16 lYn1;
    /* 0x4A */ s16 lYn2;
    /* 0x4C */ s16 rYn1;
    /* 0x4E */ s16 rYn2;
} THPAudioRecordHeader; // size = 0x50

typedef struct _THPAudioDecodeInfo {
    /* 0x0 */ u8* ptr;
    /* 0x4 */ u32 offsetNibbles;
    /* 0x8 */ u8 pred;
    /* 0x9 */ u8 scale;
    /* 0xA */ s16 yn1; // unused by the decoder; size 0x10 sets THPAudioDecode's frame
    /* 0xC */ s16 yn2;
} THPAudioDecodeInfo; // size = 0x10

u32 THPVideoDecode(void* file, void* tileY, void* tileU, void* tileV,
                   void* workArea);
BOOL THPInit(void);
u32 THPAudioDecode(s16* audioBuffer, u8* audioFrame, s32 flag);

#ifdef __cplusplus
}
#endif

#endif // THP_H
