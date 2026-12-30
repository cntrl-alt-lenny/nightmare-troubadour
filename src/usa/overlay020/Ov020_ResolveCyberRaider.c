#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_ResolveDestroyTarget(Ov020Effect *effect, Ov020Effect *unusedPrevious);

int Ov020_ResolveCyberRaider(Ov020Effect *effect, Ov020Effect *context) {
    int packed;

    switch (effect->targets[2]) {
    case 1:
        return Ov020_ResolveDestroyTarget(effect, context);
    case 2:
        if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player +
                Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
            return 0;
        }
        if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
            packed = Ov020_GetTargetSlot(effect, 0);
            if (Ov020_EffectStillFitsSlot(effect, packed & 0xff, ((u16)packed >> 8) & 0xff) != 0) {
                Ov020_ChangeEquipTarget(packed, (u8)effect->player | ((u8)effect->slot << 8));
            }
        }
        return 0;
    }
    return 0;
}
