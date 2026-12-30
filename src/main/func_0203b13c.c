#include "game/model_resources.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 numKeys;
    u16 unk2;
    short unk4;
    u16 keysOffset;
} KeyTrack;

extern void *func_0203b120(G3dPatternResource *res, u32 index);

G3dPatternKey *func_0203b13c(G3dPatternResource *res, u32 index, u32 frame) {
    KeyTrack *track = func_0203b120(res, index);
    G3dPatternKey *keys = (G3dPatternKey *)((u8 *)res + track->keysOffset);
    u32 i = (track->unk4 * frame) >> 12;

    while (i != 0 && keys[i].frame >= frame) {
        i--;
    }
    while (i + 1 < track->numKeys && (keys + i + 1)->frame <= frame) {
        i++;
    }
    return &keys[i];
}
