#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_CountListableCards(int player, int card, int filter);
extern void Ov020_RequestCardListChoice(int player, int effectId, int value);
extern void func_ov020_021dbd6c(int player, u16 card, int arg2, int arg3);
extern void Ov020_RequestShowOtherDeck(int player);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveDeSpellGermWeapon(Ov020Effect *effect) {
    int amount = effect->targets[2];
    int i;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        gOv020_Chain.resolveValue =
                Ov020_CountListableCards(1 - effect->player, effect->id, 0) < amount;
        Ov020_RequestCardListChoice(1 - effect->player, effect->id, amount);
        return 0x7f;
    case 0x7f:
        for (i = 0; i < data_ov020_02282a4c.unk6c; i++) {
            func_ov020_021dbd6c(1 - effect->player,
                    Ov020_GetCopyCardId(gOv020_Duel.replyValues[i + 1]), 0, 1);
        }
        return 0x7e;
    case 0x7e:
        if (gOv020_Chain.resolveValue != 0) {
            Ov020_RequestShowOtherDeck(effect->player);
        }
        return 0x7d;
    case 0x7d:
        Ov020_QueueDeckShuffle(1 - effect->player);
        return 0;
    }
    return 0;
}
