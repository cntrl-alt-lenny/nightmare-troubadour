#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"

typedef struct {
    u8 pad0[0x6c];
    u16 unk6C;
    u16 unk6E;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;
extern int Ov020_ChooseFieldTarget(Ov020Effect *effect, Ov020Effect *previous);
extern void Ov020_ComputeCardStats(int player, int slot, int *stats);
extern void Ov020_RequestNumber(int player, int effectId, int selection);
extern void Ov020_QueueLoseLifePointsAsCost(int player, int amount);

int Ov020_ChooseBarkOfDarkRuler(Ov020Effect *effect, Ov020Effect *previous) {
    int stats[6];
    int location, amount, player, limit, hundreds;

    switch (gOv020_Chain.choiceState) {
    default:
        if (Ov020_ChooseFieldTarget(effect, previous) != 0) {
            gOv020_Chain.choiceState = 10;
        }
        return 0;
    case 10:
        location = Ov020_GetTargetSlot(effect, 0);
        location = (u16)location;
        Ov020_ComputeCardStats((u8)location, (u8)(location >> 8), stats);
        amount = stats[4] > stats[5] ? stats[4] : stats[5];
        player = effect->player;
        limit = gOv020_Duel.players[player & 1].lifePoints - 1;
        if (amount >= limit) {
            amount = limit;
        }
        if (amount >= 0xffff) {
            amount = 0xffff;
        }
        hundreds = amount / 100;
        if (hundreds == 0) {
            effect->targets[2] = 0;
            return 1;
        }
        Ov020_RequestNumber(player, effect->id, hundreds);
        gOv020_Chain.choiceState++;
        return 0;
    case 11:
        amount = data_ov020_02282a4c.unk6C * 100;
        Ov020_QueueLoseLifePointsAsCost(effect->player, amount);
        effect->targets[2] = amount;
        return 1;
    }
}
