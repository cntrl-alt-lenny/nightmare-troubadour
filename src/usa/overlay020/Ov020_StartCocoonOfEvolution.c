#include "../game/ov020_effect.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);

int Ov020_StartCocoonOfEvolution(Ov020Effect *unusedEffect, Ov020Effect *unusedPrevious) {
    Ov020_QueueSetPlayerFlag(data_ov020_0227fc6c.selectedPlayer, 17, 1);
    return 1;
}
