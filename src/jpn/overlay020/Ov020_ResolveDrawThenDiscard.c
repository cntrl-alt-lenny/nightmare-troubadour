#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_QueueEffectDraw(int player, int count);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void Ov020_RequestDiscard(s32 player, s32 count, s32 monstersOnly, s32 opposingEffect);

int Ov020_ResolveDrawThenDiscard(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int side;
    int drawCount = 0;

    switch (effect->id) {
    case 0x12cc:
        drawCount = 3;
        side = effect->targets[0] & 1;
        break;
    case 0x187d:
        drawCount = 2;
        side = effect->player;
        break;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        gOv020_Chain.resolveValue = gOv020_HandCounts[side & 1].value;
        Ov020_QueueEffectDraw(side, drawCount);
        return 0x7f;
    case 0x7f: {
        u32 count = gOv020_HandCounts[side & 1].value;
        u32 i;
        int hits = 0;
        int delta = count - gOv020_Chain.resolveValue;
        int amount;

        i = 0;
        if (i < count) {
            Ov020CardWord *card;
            Ov020Player *player = &gOv020_Duel.players[side & 1];

            card = player->hand;
            do {
                if (Ov020_SlotHasEffectValue(side, 11, 0x12a1, card->player + card->index * 2) != 0) {
                    hits++;
                }
                i++;
                card++;
            } while (i < player->handCount);
        }
        amount = delta - 1;
        if (hits > 1) {
            amount -= hits - 1;
        }
        if (amount > 0) {
            Ov020_RequestDiscard(side, amount, 0, 0);
        }
        return 0x7e;
    }
    }
    return 0;
}
