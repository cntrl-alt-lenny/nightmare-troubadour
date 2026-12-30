#include "game/ov020_chain_state.h"
#include "game/ov020_list_actions.h"

extern int Ov020_GetCopyCardId(int copy);
extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern void Ov020_ShowPrompt(int player, int text);
extern int Ov020_CountFreeMonsterZones(int player);
extern void Ov020_BeginEventGroup(void);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int arg2, u32 arg3);
extern void Ov020_EndEventGroup(void);
extern void Ov020_RequestShowOtherDeck(int player);
extern void Ov020_QueueDeckShuffle(int player);

int func_ov020_0220655c(Ov020Effect *effect, Ov020Effect *previous) {
    int card = Ov020_GetCopyCardId(effect->packedTargets[0].copy);
    int count;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
            return 0;
        }
        effect->targets[1] = Ov020_CountListableCards(effect->player, effect->id, card);
        count = effect->targets[1];
        if (count == 0) {
            Ov020_ShowPrompt(effect->player, 0xd);
            return 0x7c;
        }
        if (count >= Ov020_CountFreeMonsterZones(effect->player)) {
            count = Ov020_CountFreeMonsterZones(effect->player);
        }
        effect->targets[1] = count;
        Ov020_ShowPrompt(effect->player, 0x11d);
        return 0x7e;
    case 0x7e:
        Ov020_OpenCardList(effect->player,
                (effect->targets[1] < 0x20 ? effect->targets[1] : 0x20) + 6,
                effect->id, card);
        effect->targets[0] = 0;
        Ov020_BeginEventGroup();
        return 0x7d;
    case 0x7d:
        if (effect->targets[0] < effect->targets[1]) {
            Ov020_StartSpecialSummonAskPosition(effect->player, Ov020_GetListCardByOrder(effect->targets[0] + 1), 1,
                    effect->id << 16);
            effect->targets[0]++;
            return 0x7d;
        }
        Ov020_EndEventGroup();
        return 0x7b;
    case 0x7c:
        Ov020_RequestShowOtherDeck(1 - effect->player);
        return 0x7b;
    case 0x7b:
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
