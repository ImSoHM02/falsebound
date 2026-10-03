// Adapted from doldecomp/melee libs/dolphin/include/dolphin/card/CARDDelete.h @ 3a2a8c0
#ifndef _DOLPHIN_CARDDELETE_H_
#define _DOLPHIN_CARDDELETE_H_

s32 CARDFastDeleteAsync(s32 chan, s32 fileNo, CARDCallback callback);
long CARDFastDelete(long chan, long fileNo);
s32 CARDDeleteAsync(s32 chan, char* fileName, CARDCallback callback);
s32 CARDDelete(s32 chan, char* fileName);

#endif // _DOLPHIN_CARDDELETE_H_
