#include "game/ov020_chain_state.h"

typedef struct {
    u8 pad0[0x6e];
    u16 unk6e;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_CountListableCards(int player, int card, int filter);
extern void Ov020_RequestCardListChoice(int player, int effectId, int value);
extern void Ov020_QueueDeckShuffle(int player);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_QueueFlipDeckTopDisplay(int player);
extern void Ov020_QueueShowTargetAtDeckTop(int player);
extern void Ov020_RequestCardPrompt(int player, int effectId);
extern void Ov020_RequestShowOtherDeck(int player);

int Ov020_ResolveJadeInsectWhistle(Ov020Effect *effect) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountListableCards(1 - effect->player, effect->id, 0) == 0) {
            return 0x78;
        }
        Ov020_RequestCardListChoice(1 - effect->player, effect->id, 0);
        return 0x7f;
    case 0x7f:
        Ov020_QueueDeckShuffle(1 - effect->player);
        Ov020_QueueCommand((u16)(((1 - effect->player) ? 0x8000 : 0) | 0x55), 0xd,
                data_ov020_02282a4c.unk6e, 0);
        Ov020_QueueFlipDeckTopDisplay(1 - effect->player);
        Ov020_QueueShowTargetAtDeckTop(1 - effect->player);
        Ov020_QueueFlipDeckTopDisplay(1 - effect->player);
        return 0;
    case 0x78:
        Ov020_RequestCardPrompt(1 - effect->player, effect->id);
        return 0x77;
    case 0x77:
        Ov020_RequestShowOtherDeck(effect->player);
        return 0x76;
    case 0x76:
        Ov020_QueueDeckShuffle(1 - effect->player);
        return 0;
    default:
        return 0;
    }
}
