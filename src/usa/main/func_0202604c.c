#include "../game/scene2d.h"
typedef struct {
    unsigned short first : 6;
    unsigned short pad : 2;
    unsigned short second : 6;
} WindowMasks;

extern void GXx_SetMasterBrightness_(unsigned short *reg, int brightness);

int func_0202604c(void) {
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, 0);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
    REG_DISPCNT &= ~0xe000;
    REG_DB_DISPCNT &= ~0xe000;
    ((volatile WindowMasks *)&REG_WININ)->first = 0x20;
    ((volatile WindowMasks *)&REG_WININ)->second = 0x20;
    ((volatile WindowMasks *)&REG_WINOUT)->first = 0x20;
    ((volatile WindowMasks *)&REG_DB_WININ)->first = 0x20;
    ((volatile WindowMasks *)&REG_DB_WININ)->second = 0x20;
    ((volatile WindowMasks *)&REG_DB_WINOUT)->first = 0x20;
    REG_BLDCNT = 0;
    REG_DB_BLDCNT = 0;
    return 1;
}
