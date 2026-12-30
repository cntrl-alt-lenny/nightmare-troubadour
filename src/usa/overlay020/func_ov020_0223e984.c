#include "../game/ov020_player.h"
#include "../game/ov020_shared.h"

extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_IsZoneUsable(int player, int slot);
extern int Card_HasSameName(int first, int second);
extern int func_ov020_021baeec(int player, int slot, int sourceId);

int func_ov020_0223e984(int player, int area, int index) {
    int slot = area + index;

    if (slot > 4) {
        return 0;
    }
    if (Ov020_CanTribute(data_ov020_0227d460.player, player, slot) == 0) {
        return 0;
    }
    if (data_ov020_0227d460.player != player) {
        if (Ov020_GetSlot(player, slot)->faceUp == 0) {
            return 0;
        }
    }
    if (Ov020_CountFreeMonsterZones(data_ov020_0227d460.player) == 0) {
        if (data_ov020_0227d460.player != player) {
            return 0;
        }
        if (Ov020_IsZoneUsable(player, slot) == 0) {
            return 0;
        }
    }
    switch (data_ov020_0227d460.card) {
    case 0x112e:
        if (Card_HasSameName(Ov020_GetSlot(player, slot)->card.id, 0x112d) &&
                func_ov020_021baeec(player, slot, 0x1238)) {
            return 0x800;
        }
        break;
    case 0x128c:
        if (Card_HasSameName(Ov020_GetSlot(player, slot)->card.id, 0xff8) &&
                func_ov020_021baeec(player, slot, 0x1238)) {
            return 0x800;
        }
        break;
    }
    return 0;
}
