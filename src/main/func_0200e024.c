#include "game/memory_clear.h"

typedef unsigned short u16;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

typedef struct {
    int keyCount;
    int unk4;
    float *values;
    u16 *durations;
} MatrixCurve;

typedef struct {
    int active;
    u16 unk4, unk6;
    MatrixCurve **curves;
} MatrixTrack;

typedef struct {
    int count;
    MatrixTrack **tracks;
} MatrixTracks;

typedef struct {
    int active;
    u16 unk4, unk6;
    int curveOffset;
} MatrixFileTrack;

typedef struct {
    int keyCount;
    int unk4;
    int valueOffset, durationOffset;
} MatrixFileCurve;

typedef struct {
    char pad0[0x18];
    int count;
    int trackOffset;
} MatrixTrackFile;

extern HeapInfo data_02096f64;
extern void *NNS_FndAllocFromExpHeapEx(void *heap, unsigned int requested, int align);
extern void func_02007564(void *block, int group);

MatrixTracks *func_0200e024(MatrixTrackFile *file) {
    MatrixTracks *animation;
    int count;
    int i, j;
    MatrixFileCurve *curves;
    MatrixFileTrack *track;
    void *block;

    animation = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, sizeof(MatrixTracks), 0x20);
    if (animation) {
        func_02007564(animation, 0);
    }
    if (animation) {
        MI_CpuClear32(animation, sizeof(MatrixTracks));
        count = file->count;
        animation->count = count;
        block = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, count * sizeof(MatrixTrack *), 0x20);
        if (block) {
            func_02007564(block, 0);
        }
        animation->tracks = block;
        if (!animation->tracks) {
            goto allocationFailed;
        }
        for (i = 0; i < count; i++) {
            block = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, sizeof(MatrixTrack), 0x20);
            if (block) {
                func_02007564(block, 0);
            }
            animation->tracks[i] = block;
            if (!animation->tracks[i]) {
                goto allocationFailed;
            }
            block = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, 5 * sizeof(MatrixCurve *), 0x20);
            if (block) {
                func_02007564(block, 0);
            }
            animation->tracks[i]->curves = block;
            if (!animation->tracks[i]->curves) {
                goto allocationFailed;
            }
            for (j = 0; j < 5; j++) {
                block = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, sizeof(MatrixCurve), 0x20);
                if (block) {
                    func_02007564(block, 0);
                }
                animation->tracks[i]->curves[j] = block;
                if (!animation->tracks[i]->curves[j]) {
                    goto allocationFailed;
                }
            }
        }
        track = (MatrixFileTrack *)((char *)file + file->trackOffset);
        for (i = 0; i < count; i++, track++) {
            curves = (MatrixFileCurve *)((char *)file + track->curveOffset);
            animation->tracks[i]->active = track->active;
            animation->tracks[i]->unk4 = track->unk4;
            animation->tracks[i]->unk6 = track->unk6;
            for (j = 0; j < 5; j++) {
                animation->tracks[i]->curves[j]->keyCount = curves[j].keyCount;
                animation->tracks[i]->curves[j]->values = (float *)((char *)file + curves[j].valueOffset);
                animation->tracks[i]->curves[j]->durations = (u16 *)((char *)file + curves[j].durationOffset);
            }
        }
    }
    return animation;
allocationFailed: /* Leave the nested matrix allocations on the first failed request. */
    return 0;
}
