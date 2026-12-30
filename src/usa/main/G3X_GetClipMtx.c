#include <nitro/io.h>
/* Copy the sixteen matrix elements only when the result is ready. */
#include <nitro/g3.h>
#include <nitro/mi.h>
#include <nitro/types.h>

int G3X_GetClipMtx(void *matrix) {
    volatile unsigned int *gxstat = &REG_GXSTAT;
    if (*gxstat & 0x08000000) {
        return -1;
    }
    MI_Copy64B(REG_CLIPMTX_RESULT, matrix);
    return 0;
}
