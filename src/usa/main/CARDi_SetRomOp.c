#include <nitro/io.h>
#include "../game/card_service.h"

void CARDi_SetRomOp(unsigned int cmd, unsigned int arg) {
    while (REG_CARD_CNT & 0x80000000) {
    }
    REG_CARD_MASTER_CNT = 0xc0;
    REG_CARD_CMD[0] = cmd >> 24;
    REG_CARD_CMD[1] = cmd >> 16;
    REG_CARD_CMD[2] = cmd >> 8;
    REG_CARD_CMD[3] = cmd;
    REG_CARD_CMD[4] = arg >> 24;
    REG_CARD_CMD[5] = arg >> 16;
    REG_CARD_CMD[6] = arg >> 8;
    REG_CARD_CMD[7] = arg;
}
