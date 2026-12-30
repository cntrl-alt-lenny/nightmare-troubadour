#include "game/ov020_chain_state.h"
#include "game/ov020_list_entries.h"
#include "game/ov020_player.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

extern int Ov020_ReturnSlotToDeck(Ov020Effect *effect, int player, int slot);
extern int Ov020_PassesRevivalMarkCheck(Ov020CardWord *card);
extern int func_ov020_02218e3c(int fusionId);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern int Ov020_CountActiveCards(int id);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_AskYesNo(int text);
extern void Ov020_BeginEventGroup(void);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int arg2, u32 arg3);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveDeFusion(Ov020Effect *effect) {
    int location = Ov020_GetTargetSlot(effect, 0);
    int player = (u8)location;
    int slot = (u8)((u16)location >> 8);

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80: {
        int required;
        if (!Ov020_IsTargetStillThere(effect, 0, 0)) {
            return 0;
        }
        if (!Ov020_EffectStillFitsSlot(effect, player, slot)) {
            return 0;
        }
        effect->targets[1] = Ov020_GetSlot(player, slot)->card.id;
        Ov020_ReturnSlotToDeck(effect, player, slot);
        if (!Ov020_PassesRevivalMarkCheck(&Ov020_GetSlot(player, slot)->card)) {
            return 0;
        }
        required = func_ov020_02218e3c(effect->targets[1]);
        if (required != Ov020_CountListableCards(effect->player, effect->id,
                (u16)((u8)player | ((u8)slot << 8)))) {
            return 0;
        }
        return Ov020_CountActiveCards(0x159d) ? 0 : 0x7f;
    }
    case 0x7f: {
        int count = func_ov020_02218e3c(effect->targets[1]);
        if (!Ov020_CanSpecialSummon(effect->player)) {
            return 0;
        }
        if (Ov020_CountFreeMonsterZones(effect->player) < count) {
            return 0;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.dialogResult = 1;
        } else {
            Ov020_AskYesNo(0x59);
        }
        return 0x7e;
    }
    case 0x7e:
        if (!data_ov020_0228204c.dialogResult) {
            return 0;
        }
        gOv020_Chain.targetIndex = 0;
        Ov020_BeginEventGroup();
        return 0x7d;
    case 0x7d: {
        int count = func_ov020_02218e3c(effect->targets[1]);
        Ov020_StartSpecialSummonAskPosition(effect->player,
                &gOv020_CardListCards[gOv020_Chain.targetIndex], 1, 0x20);
        gOv020_Chain.targetIndex++;
        return gOv020_Chain.targetIndex < count ? 0x7d : 0x7c;
    }
    case 0x7c:
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
