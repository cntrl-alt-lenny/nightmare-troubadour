#include "game/ov020_ai_filter.h"
#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020EffectView;

typedef int (*Ov020SlotTest)(Ov020EffectView *effect, int player, int slot);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0222c508(Ov020SlotTest test);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern void func_ov020_0224dcf4(int player, int cardId, Ov020AiFilter filter);
extern void func_ov020_0222c5a4(Ov020AiFilter filter);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);
extern int Ov020_CountSlotsWhere(Ov020EffectView *effect, Ov020SlotTest test);
extern int Ov020_AskYesNo(int text);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);
extern int Ov020_FitsSlotMagicalDimension(Ov020EffectView *effect, int player, int slot);
extern int func_ov020_021fbca4(int player, int area, int filter);
extern int Ov020_FitsSlotDestroyAllMonsters(Ov020EffectView *effect, int player, int slot);

int Ov020_ResolveMagicalDimension(Ov020EffectView *effect) {
    u32 i;
    u32 count;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CountFittingSlots((Ov020Effect *)effect) == 0) {
            return 0;
        }
        count = gOv020_HandCounts[effect->player & 1].value;
        for (i = 0; i < count; i++) {
            if (Ov020_CountListableCards(effect->player, effect->id, i) != 0) {
                return 0x7f;
            }
            count = gOv020_Duel.players[effect->player & 1].handCount;
        }
        return 0;
    case 0x7f:
        Ov020_ShowPrompt(effect->player, 0x12);
        func_ov020_0222c508(Ov020_FitsSlotMagicalDimension);
        return 0x7e;
    case 0x7e:
        if (Ov020_IsTargetPicked() == 0) {
            return 0x7f;
        }
        Ov020_TributeOwnSlot(data_ov020_0228204c.selectedPlayer,
                data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
        return 0x7d;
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
        gOv020_Chain.resolveValue = data_ov020_0228204c.selectedIndex;
        return 0x7b;
    case 0x7b:
        Ov020_StartSpecialSummonAskPosition(effect->player,
                &gOv020_Duel.players[effect->player & 1].hand[gOv020_Chain.resolveValue], 1,
                effect->id << 16);
        return 0x7a;
    case 0x7a:
        if (Ov020_CountSlotsWhere(effect, Ov020_FitsSlotDestroyAllMonsters) == 0) {
            return 0;
        }
        Ov020_AskYesNo(0x68);
        return 0x79;
    case 0x79:
        if (data_ov020_0228204c.dialogResult == 0) {
            return 0;
        }
        func_ov020_0222c508(Ov020_FitsSlotDestroyAllMonsters);
        return 0x78;
    case 0x78:
        if (Ov020_IsTargetPicked() == 0) {
            return 0x7a;
        }
        Ov020_DestroySlot((Ov020Effect *)effect, data_ov020_0228204c.selectedPlayer, data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
        return 0;
    }
    return 0;
}
