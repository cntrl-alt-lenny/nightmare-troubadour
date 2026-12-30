/* Copy the sixteen matrix elements only when the result is ready. */
#include <nitro/g3.h>
#include <nitro/mi.h>
#include <nitro/types.h>

int G3X_GetClipMtx(void *matrix) {
    vu32 *gxstat = (vu32 *)0x04000600;
    if (*gxstat & 0x08000000) {
        return -1;
    }
    MI_Copy64B((const int *)0x04000640, matrix);
    return 0;
}
