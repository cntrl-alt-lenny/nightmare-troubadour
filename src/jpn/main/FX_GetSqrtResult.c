#include <nitro/io.h>
#include "../game/runtime_math.h"

int FX_GetSqrtResult(void) {
    while (REG_SQRTCNT & 0x8000) {
        ;
    }
    return (REG_SQRT_RESULT + 0x200) >> 10;
}
