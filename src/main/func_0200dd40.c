#include "game/memory_clear.h"

typedef unsigned short u16;
typedef struct {
    char pad00[0x2c];
    void *unk2c;
} HeapInfo;

typedef struct {
    u16 count, duration;
    unsigned char *values;
} ColourCurve;

typedef struct {
    int active, unk4;
    u16 unk8, unkA;
    ColourCurve **curves;
} ColourTrack;

typedef struct {
    int count;
    ColourTrack **tracks;
} ColourTracks;

typedef struct {
    int active, unk4;
    u16 unk8, unkA;
    int curveOffset;
} ColourFileTrack;

typedef struct {
    u16 count, duration;
    int valueOffset;
} ColourFileCurve;

typedef struct {
    char pad00[0x18];
    int count, trackOffset;
} ColourTrackFile;

extern HeapInfo data_02096f64;
extern void *NNS_FndAllocFromExpHeapEx(void *heap, unsigned int requested, int align);
extern void func_02007564(void *block, int group);

static inline void *AllocForGroup(int size, int align, int group) {
    void *block = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, size, align);
    if (block) {
        func_02007564(block, group);
    }
    return block;
}

ColourTracks *func_0200dd40(ColourTrackFile *file) {
    ColourTracks *animation;
    int count;
    int i, j;
    ColourFileTrack *tracks;
    ColourFileCurve *curves;

    animation = AllocForGroup(sizeof(ColourTracks), 32, 0);
    if (animation) {
        MI_CpuClear32(animation, sizeof(ColourTracks));
        count = file->count;
        animation->count = count;
        animation->tracks = AllocForGroup(count * sizeof(ColourTrack *), 32, 0);
        if (!animation->tracks) {
            goto allocationFailed;
        }
        for (i = 0; i < count; i++) {
            animation->tracks[i] = AllocForGroup(sizeof(ColourTrack), 32, 0);
            if (!animation->tracks[i]) {
                goto allocationFailed;
            }
            animation->tracks[i]->curves = AllocForGroup(13 * sizeof(ColourCurve *), 32, 0);
            if (!animation->tracks[i]->curves) {
                goto allocationFailed;
            }
            for (j = 0; j < 13; j++) {
                animation->tracks[i]->curves[j] = AllocForGroup(sizeof(ColourCurve), 32, 0);
                if (!animation->tracks[i]->curves[j]) {
                    goto allocationFailed;
                }
            }
        }
        tracks = (ColourFileTrack *)((char *)file + file->trackOffset);
        for (i = 0; i < count; i++) {
            curves = (ColourFileCurve *)((char *)file + tracks[i].curveOffset);
            animation->tracks[i]->active = tracks[i].active;
            if (tracks[i].active) {
                animation->tracks[i]->unk4 = tracks[i].unk4;
                animation->tracks[i]->unk8 = tracks[i].unk8;
                animation->tracks[i]->unkA = tracks[i].unkA;
                for (j = 0; j < 13; j++) {
                    animation->tracks[i]->curves[j]->count = curves[j].count;
                    animation->tracks[i]->curves[j]->duration = curves[j].duration;
                    animation->tracks[i]->curves[j]->values = (unsigned char *)file + curves[j].valueOffset;
                }
            }
        }
    }
    return animation;
allocationFailed: /* Leave the nested colour allocations on the first failed request. */
    return 0;
}
