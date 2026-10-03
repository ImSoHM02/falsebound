// Adapted from doldecomp/melee libs/dolphin/include/dolphin/card/CARDCreate.h @ 3a2a8c0
#ifndef _DOLPHIN_CARDCREATE_H_
#define _DOLPHIN_CARDCREATE_H_

s32 CARDCreateAsync(s32 chan, const char* fileName, u32 size,
                    CARDFileInfo* fileInfo, CARDCallback callback);
long CARDCreate(long chan, char* fileName, unsigned long size,
                struct CARDFileInfo* fileInfo);

#endif // _DOLPHIN_CARDCREATE_H_
