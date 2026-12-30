#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020EffectView;

extern Ov020PlayerCount data_ov020_02281060[];
extern Ov020PlayerCount data_ov020_0228105c[];

extern int Ov020_CountInHand(int player, int cardId);
extern int Ov020_CountSlotMatches(int player, int cardId);

int Ov020_AiRepliesWithExchangeOfTheSpirit(Ov020EffectView *effect) {
    int player = effect->player;
    int opponent = 1 - player;
    u32 count = data_ov020_02281060[opponent & 1].count;

    if (count >= data_ov020_0228105c[opponent & 1].count) {
        return 0;
    }
    if (count >= data_ov020_02281060[player & 1].count) {
        return 0;
    }
    if (count != 0) {
        if (Ov020_CountInHand(player, 0x12f9) != 0 ||
                Ov020_CountSlotMatches(effect->player, 0x12f9) != 0) {
            return 0;
        }
    }
    return 1;
}
