/* Records of overlay 19 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV019_SHARED_H_
#define GAME_OV019_SHARED_H_

#include "types.h"
#include "game/library_objects.h"
#include "game/ov000_shared.h"

typedef struct Ov019_0225fb00 {
    void *unk0;
    void *unk4[2];
    void *unkC[3];
    G3dModel *unk18;
    Ov000RenderObj unk1c;
} Ov019_0225fb00;                   /* 0x70 bytes */

typedef struct Ov019_0225fd68 {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    char unk10[0x80];
    void *unk90;
    void *unk94;
} Ov019_0225fd68;                   /* 0x98 bytes */

#endif /* GAME_OV019_SHARED_H_ */
