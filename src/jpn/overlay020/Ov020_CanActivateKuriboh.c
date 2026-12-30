#include "../game/ov020_effect.h"
#include "../game/ov020_turn_view.h"

int Ov020_CanActivateKuriboh(Ov020Effect *effect, Ov020Effect *previous) {
    int player;

    if (previous != 0) {
        return 0;
    }
    player = effect->player;
    if (player == data_ov020_0227f9cc.turnPlayer) {
        return 0;
    }
    if (data_ov020_0227f9cc.phase != 3) {
        return 0;
    }
    if (effect->event == 0xe) {
        return effect->damage.bits.target == player;
    }
    return 0;
}
