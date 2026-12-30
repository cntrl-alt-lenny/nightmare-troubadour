#include "game/ov020_ai_filter.h"
#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x6c];
    u16 replyValues[2];
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_RunCanActivateTest(Ov020Effect *effect, Ov020Effect *context);
extern void func_ov020_0224dcf4(int player, int cardId, Ov020AiFilter filter);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0222c5a4(Ov020AiFilter filter);
extern void Ov020_QueueShowHandCard(int player, int copy);
extern void Ov020_RequestDieRoll(int player, int effectId);
extern void func_ov020_021d4d9c(int player, Ov020CardWord *card, int a);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int func_ov020_021fbca4(int player, int area, int filter);

int Ov020_ResolveLevelConversionLab(Ov020Effect *effect, Ov020Effect *previous) {
    int handIndex;
    int roll;
    int copy;
    Ov020CardWord *card;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_RunCanActivateTest(effect, previous) == 0) {
            return 0;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224dcf4(effect->player, effect->id, func_ov020_021fbca4);
        } else {
            Ov020_ShowPrompt(effect->player, 0x49);
            func_ov020_0222c5a4(func_ov020_021fbca4);
        }
        return 0x7f;
    case 0x7f:
        if (Ov020_IsTargetPicked() == 0) {
            return 0x80;
        }
        handIndex = data_ov020_0228204c.selectedIndex;
        gOv020_Chain.resolveValue = handIndex;
        card = &gOv020_Duel.players[effect->player & 1].hand[handIndex];
        Ov020_QueueShowHandCard(effect->player, card->index * 2 + card->player);
        return 0x7e;
    case 0x7e:
        Ov020_RequestDieRoll(effect->player, effect->slot);
        return 0x7d;
    case 0x7d:
        roll = data_ov020_02282a4c.replyValues[0];
        if (roll == 1) {
            func_ov020_021d4d9c(effect->player,
                    &gOv020_Duel.players[effect->player & 1].hand[gOv020_Chain.resolveValue], 0);
        } else {
            card = &gOv020_Duel.players[effect->player & 1].hand[gOv020_Chain.resolveValue];
            copy = card->index * 2 + card->player;
            Ov020_QueueAddPlayerEffect(0, effect->id, 1, (u16)((u8)copy | ((u8)roll << 8)));
        }
        return 0;
    }
    return 0;
}
