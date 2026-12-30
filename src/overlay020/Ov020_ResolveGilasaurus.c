#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_CountListableCards(int player, int card, int filter);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern void Ov020_RequestCardPrompt(int player, int effectId);
extern void Ov020_RequestGraveCardChoice(int player, int effectId, int value);
extern int Ov020_FindInGrave(int player, int idx);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);

int Ov020_ResolveGilasaurus(Ov020Effect *effect) {
    int side;
    Ov020CardWord *card;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountListableCards(1 - effect->player, effect->id, 0) == 0) {
            return 0;
        }
        if (Ov020_CountFreeMonsterZones(1 - effect->player) == 0) {
            return 0;
        }
        if (Ov020_CanSpecialSummon(1 - effect->player) == 0) {
            return 0;
        }
        Ov020_RequestCardPrompt(1 - effect->player, effect->id);
        return 0x7f;
    case 0x7f:
        if (data_ov020_02282a4c.unk6c == 0) {
            return 0;
        }
        Ov020_RequestGraveCardChoice(1 - effect->player, effect->id, 0);
        return 0x7e;
    case 0x7e:
        side = 1 - effect->player;
        card = &gOv020_Duel.players[side & 1].grave[Ov020_FindInGrave(side, data_ov020_02282a4c.unk6c)];
        Ov020_StartSpecialSummonAskPosition(side, card, 1, 0x20);
        return 0x7d;
    default:
        return 0;
    }
}
