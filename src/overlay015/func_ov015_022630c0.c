#include "nitro/vec.h"

typedef unsigned char u8;

typedef struct {
    int x;
    int y;
    int z;
} Vec3View;

typedef struct {
    u8 pad0[0x450];
    int unk450;
    int unk454;
} Ov015State;

extern Ov015State data_ov015_0226b4a8;
extern int rand(void);
extern int VEC_Distance(Vec3 *a, Vec3 *b);
extern int func_ov015_02266284(int x, int y);

void func_ov015_022630c0(Vec3View *points, int count) {
    Vec3View center;
    Vec3View pos;
    int i;
    int y;

    center.x = data_ov015_0226b4a8.unk450;
    center.y = data_ov015_0226b4a8.unk454;
    center.z = 0;
retry: /* Retry the entire draw if any point, the centre or the map rejects it. */
    y = (rand() * 0x1c1 / 0x8000 + 0x20) << 12;
    pos.x = (rand() * 0x1c1 / 0x8000 + 0x20) << 12;
    pos.y = y;
    pos.z = 0;
    for (i = 0; i < count; i++) {
        if (VEC_Distance((Vec3 *)&points[i], (Vec3 *)&pos) < 0x64000) {
            goto retry;
        }
    }
    if (VEC_Distance((Vec3 *)&center, (Vec3 *)&pos) < 0x64000) {
        goto retry;
    }
    if (func_ov015_02266284(pos.x >> 13, pos.y >> 13) == 8) {
        goto retry;
    }
    points[count] = pos;
}
