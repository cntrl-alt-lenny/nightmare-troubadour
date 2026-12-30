#include "../game/ov020_player.h"
#include "../game/ov020_shared.h"

extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int func_ov020_021c16ac(int tributingPlayer, int player, int slot);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_IsZoneUsable(int player, int slot);

int func_ov020_0223e238(int player, int area, int index) {
    int slot = area + index;
    int i;
    u16 location;

    if (slot > 4) {
        return 0;
    }
    if (data_ov020_0227d460.unk12_1) {
        if (Ov020_CanTribute(data_ov020_0227d460.player, player, slot) == 0) {
            return 0;
        }
    } else {
        if (func_ov020_021c16ac(data_ov020_0227d460.player, player, slot) == 0) {
            return 0;
        }
    }
    if (data_ov020_0227d460.count == 0) {
        switch (Ov020_GetSlot(player, slot)->card.id) {
        case 0x13e5:
        case 0x13e7:
            return 0x800;
        default:
            return 0;
        }
    }
    for (i = 0; i < data_ov020_0227d460.count; i++) {
        location = (u8)player | ((u8)slot << 8);
        if (location == data_ov020_0227d460.unkC[i]) {
            return 0;
        }
    }
    if (Ov020_CountFreeMonsterZones(data_ov020_0227d460.player) == 0) {
        if ((data_ov020_0227d460.unkC[0] & 0xff) != data_ov020_0227d460.player ||
            Ov020_IsZoneUsable(data_ov020_0227d460.unkC[0] & 0xff,
                                (data_ov020_0227d460.unkC[0] >> 8) & 0xff) == 0) {
            if (player != data_ov020_0227d460.player || Ov020_IsZoneUsable(player, slot) == 0) {
                return 0;
            }
        }
    }
    return 0x800;
}
