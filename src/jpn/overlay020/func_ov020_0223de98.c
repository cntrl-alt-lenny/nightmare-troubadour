#include "../game/ov020_shared.h"

extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_IsZoneUsable(int player, int slot);

int func_ov020_0223de98(int player, int area, int index) {
    int slot = area + index;
    int i;
    u16 location;

    if (slot > 4) {
        return 0;
    }
    if (player != 1 - data_ov020_0227d1c0.player) {
        return 0;
    }
    if (Ov020_CanTribute(player, player, slot) == 0) {
        return 0;
    }
    if (data_ov020_0227d1c0.count == 0) {
        if (Ov020_CountFreeMonsterZones(1 - data_ov020_0227d1c0.player) == 0) {
            if (Ov020_IsZoneUsable(player, slot) == 0) {
                return 0;
            }
        }
    } else {
        for (i = 0; i < data_ov020_0227d1c0.count; i++) {
            location = (u8)player | ((u8)slot << 8);
            if (location == data_ov020_0227d1c0.unkC[i]) {
                return 0;
            }
        }
    }
    return 0x800;
}
