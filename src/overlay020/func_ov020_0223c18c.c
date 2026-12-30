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
extern Ov020_02282a4c data_ov020_02282a4c;
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c0420(int a, int b, int c);

int func_ov020_0223c18c(int player, int area, int index) {
    int slot = area + index;

    if (slot > 4) {
        return 0;
    }
    if (Ov020_CanTribute(data_ov020_0228204c.turnPlayer, player, slot) == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 0;
    }
    return func_ov020_021c0420(player, slot, player != data_ov020_02282a4c.unk5e) ? 0 : 0x800;
}
