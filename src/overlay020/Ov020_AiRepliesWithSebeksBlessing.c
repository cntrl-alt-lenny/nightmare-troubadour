#include "game/ov020_duel.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    char pad4[0x10];
    u16 amount;
} Ov020AmountEffect;

extern int Ov020_AiRateLifeGain(int player);

int Ov020_AiRepliesWithSebeksBlessing(Ov020AmountEffect *effect) {
    u16 *amount = &effect->amount;

    if (Ov020_AiRateLifeGain(effect->player) >= 2) {
        return 1;
    }
    if (gOv020_Duel.players[effect->player & 1].lifePoints <= 1000 || *amount >= 1500) {
        return 1;
    }
    return 0;
}
