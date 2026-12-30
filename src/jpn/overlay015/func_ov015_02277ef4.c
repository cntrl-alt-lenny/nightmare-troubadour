#include "nitro/vec.h"
#include "../game/ov000_shared.h"

typedef unsigned char u8;

extern int rand(void);
extern int VEC_Distance(Vec3 *a, Vec3 *b);
extern int func_ov015_0227b108(int x, int y);

void func_ov015_02277ef4(Vec3 *points, int count) {
    Vec3 center;
    Vec3 pos;
    int i;
    int y;

    center.x = data_ov015_02280108.unk450;
    center.y = data_ov015_02280108.unk454;
    center.z = 0;
retry: /* Retry the entire draw if any point, the centre or the map rejects it. */
    y = (rand() * 0x1c1 / 0x8000 + 0x20) << 12;
    pos.x = (rand() * 0x1c1 / 0x8000 + 0x20) << 12;
    pos.y = y;
    pos.z = 0;
    for (i = 0; i < count; i++) {
        if (VEC_Distance(&points[i], &pos) < 0x64000) {
            goto retry;
        }
    }
    if (VEC_Distance(&center, &pos) < 0x64000) {
        goto retry;
    }
    if (func_ov015_0227b108(pos.x >> 13, pos.y >> 13) == 8) {
        goto retry;
    }
    points[count] = pos;
}
