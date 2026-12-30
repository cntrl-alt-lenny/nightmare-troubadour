#include <nitro/io.h>
#include "nitro/vec.h"

typedef unsigned short u16;
typedef long long s64;

int VEC_Distance(Vec3 *a, Vec3 *b) {
    s64 s = (s64)(a->x - b->x) * (a->x - b->x);
    s += (s64)(a->y - b->y) * (a->y - b->y);
    s += (s64)(a->z - b->z) * (a->z - b->z);
    REG_SQRTCNT = 1;
    REG_SQRT_PARAM = s << 2;
    while (REG_SQRTCNT & 0x8000) {
    }
    return ((int)REG_SQRT_RESULT + 1) >> 1;
}
