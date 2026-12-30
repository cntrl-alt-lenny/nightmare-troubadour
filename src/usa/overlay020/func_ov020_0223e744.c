#include "../game/ov020_player.h"
#include "../game/ov020_shared.h"

extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_IsZoneUsable(int player, int slot);

int func_ov020_0223e744(int player, int area, int index) {
    int slot = area + index;
    int i, otherSlot;

    if (slot > 4) {
        return 0;
    }
    if (Ov020_CanTribute(data_ov020_0227d460.player, player, slot) == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id != data_ov020_0227d460.count + 0x1119) {
        return 0;
    }
    if (player != data_ov020_0227d460.player) {
        if (Ov020_GetSlot(player, slot)->faceUp == 0) {
            return 0;
        }
    }
    if (Ov020_CountFreeMonsterZones(data_ov020_0227d460.player) == 0) {
        if (player == data_ov020_0227d460.player) {
            if (Ov020_IsZoneUsable(player, slot) != 0) {
                return 0x800;
            }
        }
        for (i = 0; i < data_ov020_0227d460.count; i++) {
            int location = data_ov020_0227d460.unkC[i];
            if (data_ov020_0227d460.player == (u8)location) {
                if (Ov020_IsZoneUsable(location & 0xff, (location >> 8) & 0xff) != 0) {
                    return 0x800;
                }
            }
        }
        for (i = data_ov020_0227d460.count + 1; i < 3; i++) {
            for (otherSlot = 0; otherSlot <= 4; otherSlot++) {
                if (Ov020_GetSlot(data_ov020_0227d460.player, otherSlot)->card.id == i + 0x1119) {
                    if (Ov020_CanTribute(data_ov020_0227d460.player, data_ov020_0227d460.player, otherSlot) != 0) {
                        if (Ov020_IsZoneUsable(data_ov020_0227d460.player, otherSlot) != 0) {
                            return 0x800;
                        }
                    }
                }
            }
        }
        return 0;
    }
    return 0x800;
}
