#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
    u16 unk6;
    u16 targets[5];
} Ov020EffectView;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
    u16 unk6e;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_ReturnSlotsToHand(Ov020Effect *effect, int mask);
extern int Card_IsMonster(int id);
extern int Card_IsToken(int id);
extern int Card_IsFusion(int id);
extern int Ov020_CanSpecialSummon(int player);
extern void Ov020_BeginEventGroup(void);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void Ov020_QueueSetHandOpen(int player, int open);
extern void Ov020_RequestCardPrompt(int player, int effectId);
extern void Ov020_RequestChooseHandCard(int player, int effectId);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
extern int Ov020_FindFreeMonsterZone(int player);
extern void Ov020_RequestCardPromptWithValue(int player, int effectId, int value);
extern void func_ov020_021d4470(int player, u32 mask);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveMajorRiot(Ov020EffectView *effect) {
    int player = data_ov020_0228204c.turnPlayer ^ gOv020_Chain.targetIndex;
    int i, j, mask, id;
    u32 handIndex;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (effect->effectNegated) {
            return 0;
        }
        effect->targets[0] = effect->targets[1] = 0;
        effect->targets[2] = effect->targets[3] = 0;
        mask = Ov020_ReturnSlotsToHand((Ov020Effect *)effect, 0x1f001f);
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 5; j++) {
                if (mask & (1 << (j + i * 16))) {
                    id = Ov020_GetSlot(i, j)->card.id;
                    if (Card_IsMonster(id) != 0 && Card_IsToken(id) == 0 && Card_IsFusion(id) == 0) {
                        effect->targets[Ov020_GetSlot(i, j)->card.player]++;
                    }
                }
            }
        }
        return 0x7f;
    case 0x7f:
        gOv020_Chain.targetIndex = 0;
        gOv020_Chain.resolveValue2 = Ov020_CanSpecialSummon(0) | (Ov020_CanSpecialSummon(1) << 1);
        Ov020_BeginEventGroup();
        return 0x7e;
    case 0x7e:
        if (effect->targets[player] != 0 && Ov020_CountFreeMonsterZones(player) != 0 &&
                ((gOv020_Chain.resolveValue2 >> player) & 1)) {
            handIndex = 0;
            if (handIndex < gOv020_HandCounts[player & 1].value) {
                do {
                    if (Ov020_CountListableCards(player, effect->id, handIndex) != 0) {
                        return 0x7d;
                    }
                } while (++handIndex < gOv020_Duel.players[player & 1].handCount);
            }
            Ov020_QueueSetHandOpen(player, 1);
            return 0x79;
        }
        return 0x78;
    case 0x7d:
        Ov020_RequestCardPrompt(player, effect->id);
        return 0x7c;
    case 0x7c:
        handIndex = 0;
        if (handIndex < gOv020_HandCounts[player & 1].value) {
            do {
                if (Ov020_CountListableCards(player, effect->id, handIndex) != 0) {
                    Ov020_RequestChooseHandCard(player, effect->id);
                    return 0x7b;
                }
            } while (++handIndex < gOv020_Duel.players[player & 1].handCount);
        }
        Ov020_QueueSetHandOpen(player, 1);
        return 0x79;
    case 0x7b:
        func_ov020_02241118(player, &gOv020_Duel.players[player & 1].hand[data_ov020_02282a4c.unk6c], 0, 1, 0);
        effect->targets[player + 2] |= 1 << Ov020_FindFreeMonsterZone(player);
        effect->targets[player]--;
        return effect->targets[player] != 0 ? 0x7c : 0x78;
    case 0x79:
        Ov020_RequestCardPromptWithValue(1 - player, effect->id, 1);
        return 0x78;
    case 0x78:
        Ov020_QueueSetHandOpen(player, 0);
        gOv020_Chain.targetIndex++;
        return gOv020_Chain.targetIndex < 2 ? 0x7e : 0x77;
    case 0x77:
        for (i = 0; i < 2; i++) {
            player = data_ov020_0228204c.turnPlayer ^ i;
            func_ov020_021d4470(player, effect->targets[player + 2]);
        }
        Ov020_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}
