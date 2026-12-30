#include "../game/ov020_slot_stats.h"
#include "../game/ov020_core.h"
#include "../game/ov020_player.h"

extern const short data_ov020_02273f84[7][8];

int func_ov020_021c5038(int player, int slot, int otherPlayer, int otherSlot) {
    Ov020CardStats stats;
    u32 i;
    int j;
    int mask;

    if (otherSlot < 5 && Ov020_GetSlot(otherPlayer, otherSlot)->faceUp != 0 &&
        slot < 5 && Ov020_GetSlot(player, slot)->faceUp != 0) {
        Ov020_ComputeCardStats(player, slot, &stats);
        switch (stats.values[1]) {
        case 0xd:
            if (player == otherPlayer &&
                Ov020_IsCardActiveAt(otherPlayer, otherSlot, 0x13a0) != 0 &&
                Ov020_GetSlot(otherPlayer, otherSlot)->battlePosition != 0) {
                return 1;
            }
            break;
        case 0xf:
            if (player == otherPlayer &&
                Ov020_IsCardActiveAt(otherPlayer, otherSlot, 0x1399) != 0) {
                return 1;
            }
            break;
        }
        if (stats.values[2] != 0 && stats.values[2] < 7) {
            mask = 1 << stats.values[2];
            if (Ov020_IsCardActiveAt(player, slot, 0x18c7) != 0) {
                mask |= 0x78;
            }
            for (i = 0; i < 7; i++) {
                if (Ov020_IsCardActiveAt(otherPlayer, otherSlot, data_ov020_02273f84[i][0]) != 0) {
                    for (j = 1; j < 7; j++) {
                        if ((mask & (1 << j)) && data_ov020_02273f84[i][j] != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
