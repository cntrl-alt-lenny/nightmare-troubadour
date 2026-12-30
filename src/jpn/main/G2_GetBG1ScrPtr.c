#include "../game/scene2d.h"
/* G2_GetBG1ScrPtr: BG screen base address from DISPCNT and BGxCNT. */

#define DISPCNT (REG_DISPCNT)
#define BG1CNT (REG_BG1CNT)

unsigned short *G2_GetBG1ScrPtr(void) {
    int sz = (BG1CNT & 0x1f00) >> 8;
    int base = (DISPCNT & 0x38000000) >> 27;
    return (unsigned short *)(BG_VRAM + (base << 16) + (sz << 11));
}
