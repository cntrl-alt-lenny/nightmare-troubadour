#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_GetRawCardIdAt(int player, int slot, int index);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_QueueShowTargetCopy(int player, int area, int value);
extern void func_ov020_021dba4c(int player, u16 card);
extern void Ov020_QueueShowHandCard(int player, int copy);

int Ov020_ResolveInspection(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int handIndex;
    int id;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player +
            (Ov020_GetSlot(effect->player, effect->slot)->card.index << 1)) {
        return 0;
    }
    if (gOv020_HandCounts[(1 - effect->player) & 1].value != 0) {
        handIndex = Ov020_Random(gOv020_HandCounts[(1 - effect->player) & 1].value);
        id = Ov020_GetRawCardIdAt(1 - effect->player, 11, handIndex);
        Ov020_QueueCommand((u16)(((1 - effect->player) ? 0x8000 : 0) | 0x51), 0, 0, 0);
        Ov020_QueueShowTargetCopy(1 - effect->player, 11,
                gOv020_Duel.players[(1 - effect->player) & 1].hand[handIndex].player +
                (gOv020_Duel.players[(1 - effect->player) & 1].hand[handIndex].index << 1));
        func_ov020_021dba4c(1 - effect->player, id);
        Ov020_QueueShowHandCard(1 - effect->player,
                gOv020_Duel.players[(1 - effect->player) & 1].hand[handIndex].player +
                (gOv020_Duel.players[(1 - effect->player) & 1].hand[handIndex].index << 1));
    }
    return 0;
}
