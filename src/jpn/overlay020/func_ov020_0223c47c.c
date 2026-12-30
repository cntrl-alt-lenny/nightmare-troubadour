#include "../game/ov020_chain_state.h"
#include "../game/ov020_player.h"
#include "../game/ov020_shared.h"

extern int Ov020_IsSlotProhibited(int player, int slot);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_IsZoneUsable(int player, int slot);

int func_ov020_0223c47c(int player, int area, int index) {
    int cardId;
    u32 i;
    int slot = area + index;

    if (slot > 10) {
        return 0;
    }
    if (player != data_ov020_0227d1c0.player) {
        return 0;
    }
    cardId = Ov020_GetSlot(player, slot)->card.id;
    if (cardId == 0) {
        return 0;
    }
    if (Ov020_IsSlotProhibited(player, slot) != 0) {
        return 0;
    }
    if (data_ov020_0227d1c0.count == 0) {
        if (Ov020_CountFreeMonsterZones(data_ov020_0227d1c0.player) == 0) {
            if (Ov020_IsZoneUsable(player, slot) == 0) {
                return 0;
            }
        }
    }
    for (i = 0; i < gOv020_Chain.materialCount; i++) {
        if (cardId == gOv020_Chain.materialCodes[i]) {
            return 0x800;
        }
    }
    return 0;
}
