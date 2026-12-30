#include "game/ov020_ai_filter.h"
#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4;
    u16 unk6;
    u16 targets[4];
} Ov020EffectView;

extern int Ov020_ReturnSlotToHand(Ov020Effect *effect, int player, int slot);
extern int Ov020_FindInHand(int player, int copy);
extern u32 Card_GetLevel(int id);
extern int Ov020_CanActivateSummonFromHandList(Ov020Effect *effect, Ov020Effect *context);
extern int func_ov020_021fbca4(int player, int area, int filter);
extern void func_ov020_0224dcf4(int player, int cardId, Ov020AiFilter filter);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0222c5a4(Ov020AiFilter filter);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);

int Ov020_ResolveBeastSoulSwap(Ov020EffectView *effect, Ov020EffectView *context) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_IsTargetStillThere((Ov020Effect *)effect, 0, 0) != 0) {
            int target = Ov020_GetTargetSlot((Ov020Effect *)effect, 0);
            int player = target & 0xff;
            int slot = ((u16)target >> 8) & 0xff;

            if (Ov020_EffectStillFitsSlot((Ov020Effect *)effect, player, slot) != 0) {
                Ov020Slot *place = Ov020_GetSlot(player, slot);

                gOv020_Chain.targetIndex =
                    Ov020_GetSlot(player, slot)->card.index * 2 + place->card.player;
                Ov020_ReturnSlotToHand((Ov020Effect *)effect, player, slot);
                return 0x7f;
            }
        }
        return 0;
    case 0x7f:
        if (Ov020_FindInHand(effect->player, gOv020_Chain.targetIndex) < 0) {
            return 0;
        }
        effect->targets[2] = Card_GetLevel(Ov020_GetCopyCardId(gOv020_Chain.targetIndex));
        if (Ov020_CanActivateSummonFromHandList((Ov020Effect *)effect, (Ov020Effect *)context) != 0) {
            return 0x7d;
        }
        return 0;
    case 0x7d:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224dcf4(effect->player, effect->id, func_ov020_021fbca4);
        } else {
            Ov020_ShowPrompt(effect->player, 0x11e);
            func_ov020_0222c5a4(func_ov020_021fbca4);
        }
        return 0x7c;
    case 0x7c:
        if (Ov020_IsTargetPicked() == 0) {
            return 0x7d;
        }
        Ov020_StartSpecialSummonAskPosition(effect->player,
            &gOv020_Duel.players[effect->player & 1].hand[data_ov020_0228204c.selectedIndex], 1,
            effect->id << 16);
        return 0;
    }
    return 0;
}
