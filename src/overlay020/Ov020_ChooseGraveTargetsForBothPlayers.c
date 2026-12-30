#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void Ov020_RequestGraveCardChoice(int player, int card, int filter);
extern int Ov020_FindInGrave(int player, int idx);
extern void Ov020_QueueShowTargetCopy(int player, int area, int value);

int Ov020_ChooseGraveTargetsForBothPlayers(Ov020Effect *effect) {
    int player = effect->player ^ gOv020_Chain.handlerState;

    switch (gOv020_Chain.choiceState) {
    case 0:
        effect->choiceCount = effect->targetCount = 0;
        gOv020_Chain.handlerState = 0;
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        if (Ov020_CountFreeMonsterZones(player) && Ov020_CanSpecialSummon(player) &&
                Ov020_CountListableCards(player, effect->id, effect->copy)) {
            Ov020_RequestGraveCardChoice(player, effect->id, effect->copy);
            gOv020_Chain.choiceState++;
        } else {
            data_ov020_02282a4c.unk6c = 0;
            gOv020_Chain.choiceState += 2;
        }
        return 0;
    case 2: {
        int index = Ov020_FindInGrave(player, data_ov020_02282a4c.unk6c);
        Ov020CardWord *cards = gOv020_Duel.players[player & 1].grave;

        Ov020_QueueShowTargetCopy(cards[index].player, 14, cards[index].index * 2 + cards[index].player);
        gOv020_Chain.choiceState++;
        return 0;
    }
    case 3:
        effect->targets[player] = data_ov020_02282a4c.unk6c;
        effect->choiceCount = 2;
        if (++gOv020_Chain.handlerState >= 2) {
            gOv020_Chain.choiceState++;
        } else {
            gOv020_Chain.choiceState = 1;
        }
        return 0;
    default:
        return 1;
    }
}
