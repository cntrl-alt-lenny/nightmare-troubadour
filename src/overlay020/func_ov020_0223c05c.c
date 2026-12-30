#include "game/ov020_shared.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Ov020DuelView data_ov020_0228204c;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_0223c05c(int player, int area, int index) {
    int slot = area + index;

    if (player != data_ov020_0228204c.unka50) {
        return 0;
    }
    if (slot > 4) {
        return 0;
    }
    return func_ov020_021ca8b8(player, slot)->unk0 ? 0x800 : 0;
}
