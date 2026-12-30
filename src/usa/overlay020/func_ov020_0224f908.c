#include "../game/ov020_card_tables.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CanUseFaceUpEffect(Ov020Effect *effect, Ov020Effect *other);
extern int Ov020_CanPlayHandOrSetCard(Ov020Effect *effect, Ov020Effect *other);
extern int func_ov020_021ebfc8(Ov020Effect *self);
extern void func_ov020_02229f38(int player, int slot, int index, int action);
extern int func_ov020_021c3e50(int player, u32 cardId);
extern int func_ov020_02242608(int player);

int func_ov020_0224f908(int player, const CardFunctionEntry *rule) {
    int slot;
    int handIndex;
    u32 id = rule->card;

    for (slot = 0; slot <= 10; slot++) {
        if (id == Ov020_GetSlot(player, slot)->card.id &&
            !((Ov020_GetSlot(player, slot)->flags >> 5) & 1) &&
            !((Ov020_GetSlot(player, slot)->flags >> 1) & 1)) {
            Ov020Effect effect = {0};
            int canUse;

            effect.id = (u16)id;
            effect.player = (u16)player;
            effect.slot = (u16)slot;
            effect.swapPlayer = 0;
            effect.copy = (u16)(Ov020_GetSlot(player, slot)->card.player +
                Ov020_GetSlot(player, slot)->card.index * 2);
            if (Ov020_GetSlot(player, slot)->faceUp != 0) {
                canUse = Ov020_CanUseFaceUpEffect(&effect, 0);
            } else {
                canUse = Ov020_CanPlayHandOrSetCard(&effect, 0);
            }
            if (canUse && !func_ov020_021ebfc8(&effect) && rule->function(&effect, 0)) {
                data_ov020_0227fc6c.selectionPlayer = player;
                func_ov020_02229f38(player, slot, 0, 3);
                data_ov020_0227fc6c.actionRunning = 1;
                return 1;
            }
        }
    }

    handIndex = func_ov020_021c3e50(player, rule->card);
    if (handIndex >= 0 && func_ov020_02242608(player)) {
        Ov020Effect effect = {0};

        effect.id = gOv020_Duel.players[player & 1].hand[handIndex].id;
        effect.player = (u16)player;
        effect.slot = 11;
        effect.swapPlayer = 0;
        effect.copy = (u16)(gOv020_Duel.players[player & 1].hand[handIndex].player +
            gOv020_Duel.players[player & 1].hand[handIndex].index * 2);
        if (Ov020_CanPlayHandOrSetCard(&effect, 0) && !func_ov020_021ebfc8(&effect) &&
            rule->function(&effect, 0)) {
            data_ov020_0227fc6c.selectionPlayer = player;
            func_ov020_02229f38(player, 11, handIndex, 3);
            data_ov020_0227fc6c.actionRunning = 1;
            return 1;
        }
    }
    return 0;
}
