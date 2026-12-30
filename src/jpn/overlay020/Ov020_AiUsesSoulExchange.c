#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021c1568(int player, int slotPlayer, int slot);
extern int Ov020_AiWantsOpponentForTribute(Ov020Effect *effect, Ov020Effect *unusedPrevious);

int Ov020_AiUsesSoulExchange(Ov020Effect *effect, Ov020Effect *previous) {
    int i;

    for (i = 0; i < 5; i++) {
        if (Ov020_GetSlot(1 - effect->player, i)->card.id != 0) {
            if (func_ov020_021c1568(effect->player, 1 - effect->player, i) != 0) {
                return 0;
            }
        }
    }
    return Ov020_AiWantsOpponentForTribute(effect, previous);
}
