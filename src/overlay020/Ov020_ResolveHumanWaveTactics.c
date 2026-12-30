#include "game/ov020_chain_state.h"
#include "game/ov020_list_actions.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4;
    u16 unk6;
    u16 targets[5];
} Ov020EffectView;

extern int func_ov020_021bc3bc(int player, int slot, int effectId);
extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern void Ov020_ShowPrompt(int player, int text);
extern void Ov020_BeginEventGroup(void);
extern void Ov020_EndEventGroup(void);
extern int Ov020_CountFreeMonsterZones(int player);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);
extern int func_ov020_021bde6c(int player, int copy);
extern void Ov020_DestroyDeckCard(int player, int index, int opposing);
extern void Ov020_RequestShowOtherDeck(int player);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveHumanWaveTactics(Ov020EffectView *effect, Ov020EffectView *context) {
    int count = func_ov020_021bc3bc(effect->player, 0xb, effect->id);
    Ov020CardWord *card;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CanActivateSpecialSummonWithFreeZone((Ov020Effect *)effect, (Ov020Effect *)context) == 0) {
            return 0;
        }
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            Ov020_ShowPrompt(effect->player, 0xd);
            return 0x64;
        }
        Ov020_ShowPrompt(effect->player, 0x30);
        return 0x7f;
    case 0x7f:
        if (count >= 0x20) {
            count = 0x20;
        }
        Ov020_OpenCardList(effect->player, count + 6, effect->id, 0);
        return 0x7e;
    case 0x7e:
        gOv020_Chain.resolveValue = 0;
        effect->targets[0] = data_ov020_0228204c.dialogResult;
        Ov020_BeginEventGroup();
        return 0x7d;
    case 0x7d:
        if (gOv020_Chain.resolveValue < effect->targets[0]) {
            if (Ov020_CountFreeMonsterZones(effect->player) != 0) {
                Ov020_StartSpecialSummonAskPosition(effect->player, Ov020_GetListCardByOrder(gOv020_Chain.resolveValue + 1), 1,
                                    effect->id << 16);
            } else {
                card = Ov020_GetListCardByOrder(gOv020_Chain.resolveValue + 1);
                Ov020_DestroyDeckCard(effect->player,
                                      func_ov020_021bde6c(effect->player,
                                                          Ov020_GetListCardByOrder(gOv020_Chain.resolveValue + 1)->index * 2 +
                                                              card->player),
                                      0);
            }
            gOv020_Chain.resolveValue++;
            return 0x7d;
        }
        Ov020_EndEventGroup();
        return effect->targets[0] < count ? 0x64 : 0x63;
    case 0x64:
        Ov020_RequestShowOtherDeck(1 - effect->player);
        return 0x63;
    case 0x63:
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
