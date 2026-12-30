#include "game/ov020_shared.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021f01f4(int player, int slotPlayer, int slot, Ov020_021f0114 *other);

int func_ov020_0224da28(int player, int targetId) {
    int i;

    for (i = 5; i < 10; i++) {
        if (func_ov020_021ca8b8(player, i)->unk0 != 0 &&
            func_ov020_021ca8b8(player, i)->unk0 == targetId) {
            if (func_ov020_021f01f4(player, player, i, 0) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
