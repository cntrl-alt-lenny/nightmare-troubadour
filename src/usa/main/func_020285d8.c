#include "../game/card_text.h"

typedef struct {
    int unk0[20];
} FrameTable;

extern const FrameTable data_02069064;

void func_020285d8(int visible) {
    FrameTable table = data_02069064;
    int frame = table.unk0[(u32)(gCardText.unk58 / 4) % 20];
    u16 *dest = Layer_GetMap(gCardText.unk5c) + 0x27b;
    int y;
    int x;
    int tile;

    if (visible == 0 || frame < 0) {
        for (y = 0; y < 3; y++) {
            for (x = 0; x < 5; x++) {
                *dest++ = 0;
            }
            dest += 0x1b;
        }
    } else {
        tile = frame * 15 + 0x238;
        for (y = 0; y < 3; y++) {
            for (x = 0; x < 5; x++) {
                *dest++ = tile++ | 0xd000;
            }
            dest += 0x1b;
        }
    }
}
