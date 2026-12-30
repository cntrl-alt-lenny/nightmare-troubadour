#include "game/memory_clear.h"

typedef struct {
    char pad0[0x2c];
    char *unk2c;
} HeapInfo;

typedef struct NodeAnimationFile {
    char pad0[0x18];
    int frameCount;
    int unk1c;
    int scaleOffset;
    int unk24;
    int rotationOffset;
    int unk2c;
    int translationOffset;
    int unk34;
    int trackOffset;
} NodeAnimationFile;

typedef struct NodeAnimation {
    int frameCount;
    int *scales;
    int *rotations;
    int *translations;
    int unk10;
    void *tracks;
} NodeAnimation;

extern HeapInfo data_02096f64;
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *block, int group);

NodeAnimation *func_0200e2e8(NodeAnimationFile *file) {
    NodeAnimation *animation = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, sizeof(NodeAnimation), 32);

    if (animation) {
        func_02007564(animation, 0);
    }
    if (animation) {
        MI_CpuClear32(animation, sizeof(NodeAnimation));
        animation->frameCount = file->frameCount;
        animation->scales = (int *)((char *)file + file->scaleOffset);
        animation->rotations = (int *)((char *)file + file->rotationOffset);
        animation->translations = (int *)((char *)file + file->translationOffset);
        animation->unk10 = file->unk34;
        animation->tracks = (char *)file + file->trackOffset;
    }
    return animation;
}
