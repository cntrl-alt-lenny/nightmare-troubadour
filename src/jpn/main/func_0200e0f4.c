#include "../game/object3d.h"
#include <nnsys/fnd_heap.h>
#include <nitro/mi.h>
#include "../game/main_shared.h"

struct NodeAnimationFile {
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
};

extern void func_02007458(void *block, int group);

NodeAnimation *func_0200e0f4(NodeAnimationFile *file) {
    NodeAnimation *animation = NNS_FndAllocFromExpHeapEx(data_02095644.unk2c, sizeof(NodeAnimation), 32);

    if (animation) {
        func_02007458(animation, 0);
    }
    if (animation) {
        MI_CpuClear32(animation, sizeof(NodeAnimation));
        animation->frameCount = file->frameCount;
        animation->scales = (int *)((char *)file + file->scaleOffset);
        animation->rotations = (int *)((char *)file + file->rotationOffset);
        animation->translations = (int *)((char *)file + file->translationOffset);
        animation->unk10 = file->unk34;
        animation->tracks = (NodeTrack *)((char *)file + file->trackOffset);
    }
    return animation;
}
