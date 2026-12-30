#include "../game/ov020_duel.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_021ed3e8(Ov020Effect *effect);
extern int func_0202a7d4(int id);
extern int func_ov020_021eba78(Ov020Effect *effect);
extern int Ov020_CountActiveCards(int id);
extern u32 Card_GetIcon(int id);
extern int Ov020_FindFreeSpellZone(int player);

int Ov020_CheckEffectActivation(Ov020Effect *effect, Ov020Effect *other) {
    int side = effect->player ^ effect->swapPlayer;
    int cost;

    if (func_ov020_021ed3e8(effect)) {
        return 0;
    }
    if (other) {
        int speed = func_0202a7d4(effect->id);

        if (speed < func_0202a7d4(other->id)) {
            return 0;
        }
    }
    cost = func_ov020_021eba78(effect);
    if (effect->slot == 11) {
        cost += Ov020_CountActiveCards(0x132c) * 500;
    }
    if (gOv020_Duel.players[side & 1].lifePoints <= cost) {
        if (side == gOv020_DuelInfo.localPlayer) {
            data_ov020_0227fc6c.actionBlockReason = 23;
        }
        return 0;
    }
    if (effect->slot == 11 && effect->category == 0 && Card_GetIcon(effect->id) != 2) {
        int slot = Ov020_FindFreeSpellZone(effect->player);
        int result;

        Ov020_GetSlot(effect->player, slot)->faceUp = 1;
        Ov020_GetSlot(effect->player, slot)->card =
            *(Ov020CardWord *)Ov020_GetCardWordByCopy(effect->copy);
        effect->slot = (u16)slot;
        result = func_ov020_02229638(effect, other);
        effect->slot = 11;
        Ov020_ClearDuelBytes(Ov020_GetSlot(effect->player, slot), sizeof(Ov020Slot));
        return result;
    }
    return func_ov020_02229638(effect, other);
}
