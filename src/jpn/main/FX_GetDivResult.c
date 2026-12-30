#include <nitro/io.h>
typedef unsigned short u16;
typedef long long s64;

int FX_GetDivResult(void) {
    while (REG_DIVCNT & 0x8000) {
    }
    return (int)((REG_DIV_RESULT + 0x80000) >> 20);
}
