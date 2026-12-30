#include "../game/ov020_prompt.h"
#include "../game/ov020_summon.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern Ov020CardWord data_ov020_0227e0ac[];

extern int Ov020_CanActivateRitualSummon(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int func_ov020_0221f588(int player, int area, int index);
extern int func_ov020_0221f54c(int player, int area, int index);
extern void func_ov020_0222a188(int (*filter)(int player, int area, int index));
extern int Ov020_ShowRitualTributePrompt(int text, int level);
extern int func_ov020_021c3e78(int player, int copy);
extern void func_ov020_021d2f18(int player, int index);
extern int func_ov020_021c4a60(int player, int slot);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern void Ov020_AddToDuelRecord(int id, int amount);
extern int func_ov020_0221f6d4(Ov020Effect *effect, int player, int area, int index);

int Ov020_ResolveRitualSummon(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    u32 i;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80: {
        int ritualId;
        int j;

        gOv020_Chain.resolveValue = 0;
        if (!Ov020_CanActivateRitualSummon(effect, 0)) {
            return 0;
        }
        ritualId = effect->id;
        if (ritualId == 0x1698 || ritualId == 0x1716) {
            if (gOv020_PlayerTypes[effect->player] == 1) {
                i = 0;
                if (i < gOv020_HandCounts[effect->player & 1].value) {
                    do {
                        if (func_ov020_0221f588(effect->player, 0xb, i)) {
                            u32 id = gOv020_Duel.players[effect->player & 1].hand[i].id;

                            for (j = 0; data_ov020_0227ba24[j].unk0_0 != 0; j++) {
                                if (id == data_ov020_0227ba24[j].unk0_0) {
                                    effect->targets[0] = j;
                                }
                            }
                            return 0x7e;
                        }
                        i++;
                    } while (i < gOv020_Duel.players[effect->player & 1].handCount);
                }
            } else {
                Ov020_ShowPrompt(effect->player, 0x11e);
                func_ov020_0222a188(func_ov020_0221f588);
            }
            return 0x7f;
        } else {
            for (j = 0; data_ov020_0227ba24[j].unk0_13 != 0; j++) {
                if (ritualId == data_ov020_0227ba24[j].unk0_13) {
                    effect->targets[0] = j;
                    break;
                }
            }
            return 0x7e;
        }
    }
    case 0x7f:
        if (Ov020_IsTargetPicked()) {
            u32 id = gOv020_Duel.players[effect->player & 1].hand[data_ov020_0227f9cc.selectedIndex].id;
            int j;

            for (j = 0; data_ov020_0227ba24[j].unk0_0 != 0; j++) {
                if (id == data_ov020_0227ba24[j].unk0_0) {
                    effect->targets[0] = j;
                }
            }
            return 0x7e;
        }
        return 0x80;
    case 0x7e:
        gOv020_Chain.resolveValue = data_ov020_0227ba24[effect->targets[0]].unk0_26;
        gOv020_Chain.resolveValue2 = 0xff;
        if (gOv020_PlayerTypes[effect->player] == 1) {
            return 0x78;
        }
        Ov020_ShowRitualTributePrompt(0xcf, gOv020_Chain.resolveValue);
        return 0x7d;
    case 0x7d:
        func_ov020_0222a188(func_ov020_0221f54c);
        return 0x7c;
    case 0x7c:
        if (Ov020_IsTargetPicked()) {
            int level;

            if (data_ov020_0227f9cc.selectedArea == 0xb) {
                int index = data_ov020_0227f9cc.selectedIndex;
                Ov020CardWord *card = &gOv020_Duel.players[effect->player & 1].hand[index];

                level = func_ov020_021c3e78(effect->player, card->index * 2 + card->player);
                func_ov020_021d2f18(effect->player, index);
            } else {
                int player = data_ov020_0227f9cc.selectedPlayer;
                int slot = data_ov020_0227f9cc.selectedArea + data_ov020_0227f9cc.selectedIndex;

                level = func_ov020_021c4a60(player, slot);
                Ov020_TributeOwnSlot(player, slot);
            }
            gOv020_Chain.resolveValue = gOv020_Chain.resolveValue - level < 0 ? 0 : gOv020_Chain.resolveValue - level;
            gOv020_Chain.resolveValue2 = level < gOv020_Chain.resolveValue2 ? level : gOv020_Chain.resolveValue2;
            if (gOv020_Chain.resolveValue == 0) {
                return 0x64;
            }
        }
        return 0x7d;
    case 0x64:
        for (i = 0; i < gOv020_HandCounts[effect->player & 1].value; i++) {
            if (data_ov020_0227ba24[effect->targets[0]].unk0_0 == gOv020_Duel.players[effect->player & 1].hand[i].id) {
                Ov020_CopyCardWord(data_ov020_0227e0ac, &gOv020_Duel.players[effect->player & 1].hand[i]);
                return 0x63;
            }
        }
        return 0;
    case 0x63:
        Ov020_StartSpecialSummonAskPosition(effect->player, data_ov020_0227e0ac, 1, 1);
        if (effect->player == gOv020_DuelInfo.localPlayer) {
            Ov020_AddToDuelRecord(0xe, 1);
        }
        return 0x62;
    case 0x78: {
        int slot;

        if (gOv020_Chain.resolveValue == 0) {
            return 0x64;
        }
        i = 0;
        if (i < gOv020_HandCounts[effect->player & 1].value) {
            do {
                if (gOv020_Duel.players[effect->player & 1].hand[i].id != 0 &&
                    func_ov020_0221f6d4(effect, effect->player, 0xb, i)) {
                    Ov020CardWord *card = &gOv020_Duel.players[effect->player & 1].hand[i];
                    int level = func_ov020_021c3e78(effect->player, card->index * 2 + card->player);

                    gOv020_Chain.resolveValue = gOv020_Chain.resolveValue - level < 0 ? 0 : gOv020_Chain.resolveValue - level;
                    gOv020_Chain.resolveValue2 = level < gOv020_Chain.resolveValue2 ? level : gOv020_Chain.resolveValue2;
                    func_ov020_021d2f18(effect->player, i);
                    return 0x78;
                }
                i++;
            } while (i < gOv020_Duel.players[effect->player & 1].handCount);
        }
        for (slot = 0; slot < 5; slot++) {
            if (Ov020_GetSlot(effect->player, slot)->card.id != 0 &&
                func_ov020_0221f6d4(effect, effect->player, 0, slot)) {
                int level = func_ov020_021c4a60(effect->player, slot);

                gOv020_Chain.resolveValue = gOv020_Chain.resolveValue - level < 0 ? 0 : gOv020_Chain.resolveValue - level;
                gOv020_Chain.resolveValue2 = level < gOv020_Chain.resolveValue2 ? level : gOv020_Chain.resolveValue2;
                Ov020_TributeOwnSlot(effect->player, slot);
                return 0x78;
            }
        }
        return 0x78;
    }
    }
    return 0;
}
