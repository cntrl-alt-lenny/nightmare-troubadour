#include "../game/ov020_choose_targets.h"

/* Opposing slots first, then own slots. Later choices may use either side. */
int Ov020_FitsOpponentThenOwnSlot(Ov020Effect *effect, int player, int slot) {
    if (Ov020_EffectFitsSlot(effect, player, slot) == 0) {
        return 0;
    }
    switch (effect->choiceCount) {
    case 0: return player != effect->player;
    case 1: return player == effect->player;
    }
    return 1;
}
