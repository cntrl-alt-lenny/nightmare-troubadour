#include <nitro/io.h>
#include "nitro/vec.h"

typedef unsigned short u16;
typedef long long s64;

int VEC_Mag(Vec3 *v) {
    s64 s = (s64)v->x * v->x;
    s += (s64)v->y * v->y;
    s += (s64)v->z * v->z;
    REG_SQRTCNT = 1;
    REG_SQRT_PARAM = s << 2;
    while (REG_SQRTCNT & 0x8000) {
    }
    return ((int)REG_SQRT_RESULT + 1) >> 1;
}
