#include "nitro/vec.h"

typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int x;
    int y;
    int z;
} Vec3View;

typedef struct {
    u32 info;
    u32 offset;
} RotTrack;

typedef struct {
    unsigned char pad0[0xc];
    u32 unkC;
    u32 unk10;
} JointAnm;

extern int func_0203b274(int *mtx, s16 *array3, s16 *array5, u32 info);

static inline void CrossRows(int *mtx) {
    int x = (mtx[1] * mtx[5] - mtx[2] * mtx[4]) >> 12;
    int y = (mtx[2] * mtx[3] - mtx[0] * mtx[5]) >> 12;
    int z = (mtx[0] * mtx[4] - mtx[1] * mtx[3]) >> 12;

    mtx[6] = x;
    mtx[7] = y;
    mtx[8] = z;
}

void func_0203b760(int *mtx, int frame, const RotTrack *track, const JointAnm *anm) {
    s16 *array3;
    s16 *array5;
    u32 first;
    u32 last;
    u32 index;
    u32 info;
    u16 *indices;

    index = frame >> 12;
    array3 = (s16 *)((char *)anm + anm->unkC);
    array5 = (s16 *)((char *)anm + anm->unk10);
    info = track->info;
    indices = (u16 *)((char *)anm + track->offset);

    switch (info & 0xc0000000) {
    case 0:
        break;
    default: {
        last = (info & 0x1fff0000) >> 16;
        if (info & 0x40000000) {
            if (index & 1) {
                if (index > last) {
                    index = (last >> 1) + 1;
                    break;
                }
                first = index >> 1;
            } else {
                index >>= 1;
                break;
            }
        } else if (index & 3) {
            if (index > last) {
                index = (index & 3) + (last >> 2);
                break;
            }
            if (index & 1) {
                int tmp[9];
                u32 near;
                u32 far;
                int cross = 0;

                if (index & 2) {
                    far = index >> 2;
                    near = far + 1;
                } else {
                    near = index >> 2;
                    far = near + 1;
                }
                cross |= func_0203b274(mtx, array3, array5, indices[near]);
                cross |= func_0203b274(tmp, array3, array5, indices[far]);
                mtx[0] = mtx[0] * 3 + tmp[0];
                mtx[1] = mtx[1] * 3 + tmp[1];
                mtx[2] = mtx[2] * 3 + tmp[2];
                mtx[3] = mtx[3] * 3 + tmp[3];
                mtx[4] = mtx[4] * 3 + tmp[4];
                mtx[5] = mtx[5] * 3 + tmp[5];
                VEC_Normalize((const Vec3 *)((Vec3View *)&mtx[0]), (Vec3 *)((Vec3View *)&mtx[0]));
                VEC_Normalize((const Vec3 *)((Vec3View *)&mtx[3]), (Vec3 *)((Vec3View *)&mtx[3]));
                if (!cross) {
                    mtx[6] = mtx[6] * 3 + tmp[6];
                    mtx[7] = mtx[7] * 3 + tmp[7];
                    mtx[8] = mtx[8] * 3 + tmp[8];
                    VEC_Normalize((const Vec3 *)((Vec3View *)&mtx[6]), (Vec3 *)((Vec3View *)&mtx[6]));
                } else {
                    CrossRows(mtx);
                }
                return;
            }
            first = index >> 2;
        } else {
            index >>= 2;
            break;
        }

        int tmp[9];
        int cross = 0;

        cross |= func_0203b274(mtx, array3, array5, indices[first]);
        cross |= func_0203b274(tmp, array3, array5, *(indices + first + 1));
        mtx[0] += tmp[0];
        mtx[1] += tmp[1];
        mtx[2] += tmp[2];
        mtx[3] += tmp[3];
        mtx[4] += tmp[4];
        mtx[5] += tmp[5];
        VEC_Normalize((const Vec3 *)((Vec3View *)&mtx[0]), (Vec3 *)((Vec3View *)&mtx[0]));
        VEC_Normalize((const Vec3 *)((Vec3View *)&mtx[3]), (Vec3 *)((Vec3View *)&mtx[3]));
        if (!cross) {
            mtx[6] += tmp[6];
            mtx[7] += tmp[7];
            mtx[8] += tmp[8];
            VEC_Normalize((const Vec3 *)((Vec3View *)&mtx[6]), (Vec3 *)((Vec3View *)&mtx[6]));
        } else {
            CrossRows(mtx);
        }
        return;
    }
    }

    if (func_0203b274(mtx, array3, array5, indices[index])) {
        CrossRows(mtx);
    }
}
