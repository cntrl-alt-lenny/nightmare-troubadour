#include "../game/ov020_slot_stats.h"
#include "../game/ov020_slot_effects.h"
#include "../game/ov020_activation.h"

int Ov020_CanActivateCaptureMonster(Ov020Effect *effect, Ov020Effect *context) {
    int player = effect->player;
    int slot = effect->slot;

    if (Ov020_GetCaptureSource(player, slot) != 0xffff) {
        return 0;
    }
    if (Ov020_FindFreeSpellZone(player) == -1) {
        return 0;
    }
    return Ov020_CanActivateOncePerTurn(effect, context);
}
