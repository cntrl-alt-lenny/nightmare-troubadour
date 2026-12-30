#include <nitro/io.h>
#include <nitro/types.h>
#include <nitro/mi.h>

int G3X_GetVectorMtx(int *out) {
    volatile unsigned int *gxstat = &REG_GXSTAT;
    if (*gxstat & 0x08000000) {
        return -1;
    }
    MI_Copy36B(REG_VECMTX_RESULT, out);
    return 0;
}
