#include <nitro/g2.h>
#include "../game/ov003_shared.h"

typedef struct {
    int unk0[20];
} FrameTable;

extern const FrameTable data_ov003_021b797c;

int func_ov003_021b53c0(Ov003_021bb224 *self, int visible) {
    FrameTable table = data_ov003_021b797c;
    int frame = table.unk0[(u32)(self->unkD4 / 4) % 20];
    u16 *dest = G2_GetBG2ScrPtr() + 0x27b;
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
        tile = frame * 15 + 0x225;
        for (y = 0; y < 3; y++) {
            for (x = 0; x < 5; x++) {
                *dest++ = tile++ | 0x5000;
            }
            dest += 0x1b;
        }
    }
    return 1;
}
