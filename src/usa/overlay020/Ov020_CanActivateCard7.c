#include "../game/ov020_effect.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CountFaceUpCardsOfExcept(int player, int cardId, int exceptSlot);
extern int func_ov020_021c250c(int player, int cardId);

int Ov020_CanActivateCard7(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (Ov020_CountFaceUpCardsOfExcept(effect->player, effect->id, effect->slot) >= 2) {
        if (data_ov020_0227fc6c.phase != 0 &&
                func_ov020_021c250c(1 - effect->player, 0x178b) != 0) {
            return 0;
        }
    }
    return 2;
}
