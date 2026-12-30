#include "../game/ov020_effect.h"

extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_IsZoneUsable(int player, int slot);

int Ov020_FitsSlotTributeDoll(Ov020Effect *effect, int player, int slot) {
    if (Ov020_CanTribute(effect->player, player, slot) == 0) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
        if (effect->player != player) {
            return 0;
        }
        if (Ov020_IsZoneUsable(player, slot) == 0) {
            return 0;
        }
    }
    return 1;
}
