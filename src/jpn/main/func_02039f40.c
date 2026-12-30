#include "../game/model_resources.h"
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef long long s64;

void func_02039f40(int *result, int frame, const u32 *track, G3dJointResource *anim) {
    void *data;
    u32 info;
    u32 lower;

    frame >>= 12;
    data = (char *)anim + track[1];
    info = track[0];

    switch (info & 0xc0000000) {
    case 0:
        break;
    default: {
        u32 last = (info & 0x1fff0000) >> 16;

        if (info & 0x40000000) {
            if (frame & 1) {
                if (frame > last) {
                    frame = (last >> 1) + 1;
                    break;
                }
                lower = (u32)frame >> 1;
            } else {
                frame = (u32)frame >> 1;
                break;
            }
        } else if (frame & 3) {
            if (frame > last) {
                frame = (frame & 3) + (last >> 2);
                break;
            }
            if (frame & 1) {
                u32 near, far;

                if (frame & 2) {
                    far = (u32)frame >> 2;
                    near = far + 1;
                } else {
                    near = (u32)frame >> 2;
                    far = near + 1;
                }
                if (info & 0x20000000) {
                    s16 *p = data;

                    int sum = p[near] * 3;

                    sum += p[far];
                    *result = sum >> 2;
                } else {
                    int *p = data;
                    int a = p[near];
                    int b = p[far];
                    s64 twice = (s64)a * 2;
                    s64 weighted = twice + a;

                    *result = (weighted + b) >> 2;
                }
                return;
            }
            lower = (u32)frame >> 2;
        } else {
            frame = (u32)frame >> 2;
            break;
        }

        if (info & 0x20000000) {
            *result = (((s16 *)data)[lower] + ((s16 *)data + lower)[1]) >> 1;
        } else {
            int *p = (int *)data + lower;

            *result = (p[0] >> 1) + (p[1] >> 1);
        }
        return;
    }
    }

    if (info & 0x20000000) {
        *result = ((s16 *)data)[frame];
    } else {
        *result = ((int *)data)[frame];
    }
}
