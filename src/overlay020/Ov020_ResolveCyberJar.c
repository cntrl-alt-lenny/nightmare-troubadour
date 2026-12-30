#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_turn_view.h"

extern Ov020CardWord data_ov020_0228072c;

extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);
extern int func_ov020_021d7084(Ov020Effect *effect, int battleSide);
extern int Ov020_CanSpecialSummon(int player);
extern void Ov020_QueueWait(int threshold);
extern void Ov020_BeginEventGroup(void);
extern void func_ov020_021ddb08(int player, u16 cardId);
extern int Ov020_IsCardVisible(int player, int area, int index);
extern void Ov020_QueueFlipDeckTopDisplay(int player);
extern void Ov020_QueueShowTargetAtDeckTop(int player);
extern int Card_IsMonster(int id);
extern u32 Card_GetLevel(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_0202ab44(int id);
extern void Ov020_SendDeckTopToGrave(int player, int count, int opposingEffect);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);
extern int Ov020_FindFreeMonsterZone(int player);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_021d4470(int player, u32 mask);
extern void Ov020_QueueHandShuffle(int player);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveCyberJar(Ov020Effect *effect) {
    int i;
    int side;
    u16 id;
    Ov020CardWord *card;
    int player;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        Ov020_DestroySlots(effect, 0x1f001f);
        if (effect->event == 0x15) {
            func_ov020_021d7084(effect, 0);
            func_ov020_021d7084(effect, 1);
        }
        return 0x7f;
    case 0x7f:
        gOv020_Chain.resolveValue = data_ov020_0228204c.turnPlayer;
        gOv020_Chain.resolveValue2 = 5;
        effect->targets[0] = effect->targets[1] = 0;
        effect->targets[2] = Ov020_CanSpecialSummon(0);
        effect->targets[3] = Ov020_CanSpecialSummon(1);
        Ov020_QueueWait(30);
        Ov020_BeginEventGroup();
        return 0x7e;
    case 0x7e:
        player = gOv020_Chain.resolveValue;
        if (gOv020_Duel_DeckCount[player & 1].value != 0) {
            card = gOv020_Duel.players[player & 1].deck;
            id = card->id;
            side = card->player;
            func_ov020_021ddb08(player, id);
            if (!Ov020_IsCardVisible(player, 0xd, 0)) {
                Ov020_QueueFlipDeckTopDisplay(player);
            }
            Ov020_QueueShowTargetAtDeckTop(player);
            if (Card_IsMonster(id) && (int)Card_GetLevel(id) < 5 && !Card_IsSpecialSummonOnly(id)) {
                if (Ov020_CountFreeMonsterZones(side) > 0 && func_0202ab44(id) &&
                    effect->targets[side + 2] != 0) {
                    Ov020_CopyCardWord(&data_ov020_0228072c, card);
                    return 0x7d;
                }
                Ov020_SendDeckTopToGrave(player, 1, 0);
                return 0x7a;
            }
            return 0x7c;
        }
        return 0x7a;
    case 0x7d:
        side = data_ov020_0228072c.player;
        Ov020_StartSpecialSummonAskPosition(side, &data_ov020_0228072c, 0, 0);
        effect->targets[side] |= 1 << Ov020_FindFreeMonsterZone(side);
        return 0x7a;
    case 0x7c:
        Ov020_QueueCommand((gOv020_Chain.resolveValue ? 0x8000 : 0) | 0x53, 1, 1, 0);
        return 0x7a;
    case 0x7a:
        if (--gOv020_Chain.resolveValue2 > 0) {
            return 0x7e;
        }
        gOv020_Chain.resolveValue = 1 - gOv020_Chain.resolveValue;
        gOv020_Chain.resolveValue2 = 5;
        return gOv020_Chain.resolveValue != data_ov020_0228204c.turnPlayer ? 0x7e : 0x78;
    case 0x78:
        for (i = 0; i < 2; i++) {
            player = data_ov020_0228204c.turnPlayer ^ i;
            func_ov020_021d4470(player, effect->targets[player]);
        }
        for (i = 0; i < 2; i++) {
            Ov020_QueueHandShuffle(data_ov020_0228204c.turnPlayer ^ i);
        }
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
