#include "game/ov020_effect.h"
#include "game/ov020_player.h"
#include "game/ov020_player_types.h"

extern int func_ov020_0224e4dc(Ov020Effect *effect, Ov020Effect *previous, int card);
extern int Ov020_ChoosePlayerFieldTarget(Ov020Effect *effect, Ov020Effect *previous);

int func_ov020_0221d100(Ov020Effect *effect, Ov020Effect *previous) {
    int card = effect->id;

    if (card != Ov020_GetSlot(effect->player, effect->slot)->card.id) {
        return -1;
    }
    if (gOv020_PlayerTypes[effect->player] == 1) {
        return func_ov020_0224e4dc(effect, previous, card);
    }
    return Ov020_ChoosePlayerFieldTarget(effect, previous);
}
