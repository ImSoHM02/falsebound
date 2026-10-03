// Adapted from doldecomp/melee libs/dolphin/include/dolphin/card/CARDOpen.h @ 3a2a8c0
#ifndef _DOLPHIN_CARDOPEN_H_
#define _DOLPHIN_CARDOPEN_H_

s32 CARDFastOpen(s32 chan, s32 fileNo, CARDFileInfo* fileInfo);
s32 CARDOpen(s32 chan, const char* fileName, CARDFileInfo* fileInfo);
s32 CARDClose(CARDFileInfo* fileInfo);

#endif // _DOLPHIN_CARDOPEN_H_
