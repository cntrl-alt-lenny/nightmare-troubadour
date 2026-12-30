#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
    u16 unk6e;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_CountListableCards(int player, int card, int filter);
extern void Ov020_RequestCardListChoice(int player, int effectId, int value);
extern int Ov020_FindInHand(int player, int copy);
extern void func_ov020_021d4d9c(int player, void *card, int a);
extern void func_ov020_021dbd6c(int player, u16 card, int arg2, int arg3);
extern void Ov020_QueueDeckShuffle(int player);
extern void Ov020_QueueSetHandOpen(int player, int open);
extern void Ov020_ShowPrompt(int player, int text);
extern void Ov020_RequestShowOtherDeck(int player);

int Ov020_ResolveAbyssalDesignator(Ov020Effect *effect) {
    u16 declared = (u8)effect->targets[0] | ((u8)effect->targets[1] << 8);
    int handIndex;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountListableCards(1 - effect->player, effect->id, declared) == 0) {
            return 0x78;
        }
        Ov020_RequestCardListChoice(1 - effect->player, effect->id, declared);
        return 0x7f;
    case 0x7f:
        handIndex = Ov020_FindInHand(1 - effect->player, data_ov020_02282a4c.unk6e);
        if (handIndex >= 0) {
            func_ov020_021d4d9c(1 - effect->player,
                    &gOv020_Duel.players[(1 - effect->player) & 1].hand[handIndex], 1);
        } else {
            func_ov020_021dbd6c(1 - effect->player, data_ov020_02282a4c.unk6c, 0, 1);
        }
        Ov020_QueueDeckShuffle(1 - effect->player);
        return 0;
    case 0x78:
        Ov020_QueueSetHandOpen(1 - effect->player, 1);
        Ov020_ShowPrompt(effect->player, 0xd);
        return 0x77;
    case 0x77:
        Ov020_RequestShowOtherDeck(effect->player);
        return 0x76;
    case 0x76:
        Ov020_QueueSetHandOpen(1 - effect->player, 0);
        return 0;
    }
    return 0;
}
