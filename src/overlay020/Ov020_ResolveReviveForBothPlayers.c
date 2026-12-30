#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_turn_view.h"

extern int Ov020_CanSpecialSummon(int player);
extern void Ov020_BeginEventGroup(void);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_FindInGrave(int player, int idx);
extern int Ov020_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern int Card_IsSpecialSummonOnly(int card);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int arg2, u32 arg3);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveReviveForBothPlayers(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player = data_ov020_0228204c.turnPlayer ^ gOv020_Chain.resolveValue;
    int canSummon;
    int graveIndex;
    Ov020CardWord *card;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        gOv020_Chain.resolveValue = 0;
        canSummon = Ov020_CanSpecialSummon(0);
        gOv020_Chain.resolveValue2 = canSummon | (Ov020_CanSpecialSummon(1) << 1);
        Ov020_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        if (Ov020_CountFreeMonsterZones(player) != 0 &&
                ((gOv020_Chain.resolveValue2 >> player) & 1) && effect->targets[player] != 0) {
            graveIndex = Ov020_FindInGrave(player, effect->targets[player]);
            if (graveIndex >= 0 && Ov020_CanSpecialSummonFromGrave(player, player, graveIndex) != 0) {
                card = &gOv020_Duel.players[player & 1].grave[graveIndex];
                switch (effect->id) {
                case 0x133b:
                    Ov020_StartSpecialSummonAskPosition(player, card, Card_IsSpecialSummonOnly(card->id) != 0, 0x20);
                    break;
                case 0x1365:
                    func_ov020_02241118(player, card, 0, 1, 0x20);
                    break;
                }
            }
        }
        return 0x7e;
    case 0x7e:
        gOv020_Chain.resolveValue++;
        return gOv020_Chain.resolveValue >= 2 ? 0x64 : 0x7f;
    case 0x64:
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
