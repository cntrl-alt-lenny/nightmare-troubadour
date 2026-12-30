#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_0202bc14(int id);
extern int func_0202b960(int id, int *a);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_IsZoneUsable(int player, int slot);

int Ov020_FitsSlotLevelUp(Ov020Effect *effect, int player, int slot) {
    int id = Ov020_GetSlot(player, slot)->card.id;

    if (id == 0) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    if (effect->player != player) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    if (func_0202bc14(id) == 0) {
        return 0;
    }
    if (func_0202b960(id, 0) == 0) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZones(effect->player) == 0 &&
            Ov020_IsZoneUsable(player, slot) == 0) {
        return 0;
    }
    return 1;
}
