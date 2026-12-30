#include <nitro/shared_work.h>
#include <nitro/io.h>
#include "../../game/cartridge_slot.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef volatile unsigned char vu8;
typedef volatile unsigned int vu32;

#define CARD_BUSY 0x80000000       /* of REG_CARD_CNT */
#define CARD_WORD_READY 0x00800000 /* of REG_CARD_CNT */
#define CARD_READ_DATA 0xb7        /* the command */
#define ROM_PAGE 0x200

/* Reads `size` bytes of the card's ROM by polling the card registers, a page at a time. The words
 * of a page that lie outside the range are read and dropped. `source`, `destination` and `size`
 * are taken to be multiples of 4: only whole words are stored. */
void OSi_ReadCardRom32(u32 source, void *destination, int size) {
    u32 control = (ROM_HEADER_CARD_CNT & ~0x07000000) | 0xa1000000;
    int offset = -(int)(source & (ROM_PAGE - 1)); /* into `destination` */

    while (REG_CARD_CNT & CARD_BUSY) {}
    REG_CARD_MASTER_CNT = 0x80;
    for (source += offset; offset < size; source += ROM_PAGE) {
        REG_CARD_CMD[0] = CARD_READ_DATA;
        REG_CARD_CMD[1] = source >> 24;
        REG_CARD_CMD[2] = source >> 16;
        REG_CARD_CMD[3] = source >> 8;
        REG_CARD_CMD[4] = source;
        REG_CARD_CMD[5] = 0;
        REG_CARD_CMD[6] = 0;
        REG_CARD_CMD[7] = 0;
        REG_CARD_CNT = control;
        {
            u32 status;
            do {
                status = REG_CARD_CNT;
                if (status & CARD_WORD_READY) {
                    u32 data = REG_CARD_DATA;
                    if (offset >= 0 && offset < size)
                        *(u32 *)((u32)destination + offset) = data;
                    offset += 4;
                }
            } while (status & CARD_BUSY);
        }
    }
}
