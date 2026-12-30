#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
    u16 unk6e;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern void Ov020_RequestChooseOtherHandCard(int player, int effectId, int value);
extern int Card_IsMonster(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int func_0202ab44(int id);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);
extern void Ov020_DiscardHandCard(int player, int handIndex, int opposing);

int Ov020_ResolveAHeroEmerges(Ov020Effect *effect) {
    int cardId;
    int handIndex;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (gOv020_HandCounts[effect->player & 1].value == 0) {
            return 0;
        }
        Ov020_RequestChooseOtherHandCard(1 - effect->player, effect->id, 0);
        return 0x7f;
    case 0x7f:
        handIndex = data_ov020_02282a4c.unk6c;
        cardId = gOv020_Duel.players[effect->player & 1].hand[handIndex].id;
        if (Card_IsMonster(cardId) != 0 && Card_IsSpecialSummonOnly(cardId) == 0 && func_0202ab44(cardId) != 0) {
            Ov020_StartSpecialSummonAskPosition(effect->player,
                    &gOv020_Duel.players[effect->player & 1].hand[handIndex], 1, 0);
        } else {
            Ov020_DiscardHandCard(effect->player, handIndex, 0);
        }
        return 0;
    }
    return 0;
}
