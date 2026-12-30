#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

extern u32 data_ov020_02280824[];

extern int Ov020_CanActivateFusionFromList(Ov020Effect *effect, Ov020Effect *previous);
extern void Ov020_ShowPrompt(int player, int text);
extern void Ov020_OpenCardList(int player, int mode, int card, int filter);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern int func_ov020_022188c0(int player, int fusionId);
extern int func_ov020_02218e3c(int fusionId);
extern void func_ov020_02218de4(void);
extern int Ov020_GetOwnFusionMaterialAction(int player, int slot, int index);
extern void func_ov020_0222c5a4(int (*filter)(int player, int slot, int index));
extern int Ov020_IsTargetPicked(void);
extern int Ov020_GetRawCardIdAt(int player, int slot, int index);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern void func_ov020_02218d20(int card);
extern int func_0202a3b0(int id);
extern u32 Ov020_FindCard(u32 copy);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_PayChainEnergyCost(int player);
extern void func_ov020_021d4d9c(int player, Ov020CardWord *card, int a);
extern void Ov020_QueueRemoveFromPlayByHandCopy(int player, Ov020CardWord *card, int flags);
extern int func_ov020_021d75dc(int player, int slot);
extern int Ov020_RemoveSlotFromPlay(Ov020Effect *effect, int player, int slot, int flags);
extern int Ov020_FindFreeMonsterZone(int player);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int arg2, u32 arg3);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int Ov020_ResolveFusionSummon(Ov020Effect *effect, Ov020Effect *previous) {
    int player = effect->player ^ effect->swapPlayer;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CanActivateFusionFromList(effect, previous) == 0) {
            return 0;
        }
        Ov020_ShowPrompt(effect->player, 0x5b);
        return 0x7f;
    case 0x7f:
        Ov020_OpenCardList(player, 6, effect->id, 0);
        return 0x7e;
    case 0x7e:
        gOv020_Chain.fusionId = Ov020_GetChosenListCard()->id;
        if (func_ov020_022188c0(player, (u16)gOv020_Chain.fusionId) == 0) {
            return 0;
        }
        gOv020_Chain.required = func_ov020_02218e3c((u16)gOv020_Chain.fusionId);
        gOv020_Chain.blockSubstitutes = 0;
        gOv020_Chain.index = 0;
        if (gOv020_PlayerTypes[player] == 1) {
            return 0x64;
        }
        func_ov020_02218de4();
        switch (gOv020_Chain.required) {
        case 2:
            Ov020_ShowPrompt(player, 0x5c);
            break;
        case 3:
            Ov020_ShowPrompt(player, 0x5d);
            break;
        }
        return 0x7d;
    case 0x7d:
        func_ov020_0222c5a4(Ov020_GetOwnFusionMaterialAction);
        return 0x7c;
    case 0x7c:
        if (Ov020_IsTargetPicked() != 0) {
            int card = Ov020_GetRawCardIdAt(data_ov020_0228204c.selectedPlayer,
                    data_ov020_0228204c.selectedArea, data_ov020_0228204c.selectedIndex);
            u32 copy = ((Ov020CardWord *)Ov020_GetCardWord(data_ov020_0228204c.selectedPlayer,
                    data_ov020_0228204c.selectedArea, data_ov020_0228204c.selectedIndex))->player
                    + ((Ov020CardWord *)Ov020_GetCardWord(data_ov020_0228204c.selectedPlayer,
                    data_ov020_0228204c.selectedArea, data_ov020_0228204c.selectedIndex))->index * 2;

            Ov020_StartScreenCommand(0x2b, data_ov020_0228204c.selectedPlayer,
                    data_ov020_0228204c.selectedArea, data_ov020_0228204c.selectedIndex);
            func_ov020_02218d20(card);
            data_ov020_02280824[gOv020_Chain.index] = copy;
            if (func_0202a3b0(card) != 0) {
                gOv020_Chain.blockSubstitutes = 1;
            }
            gOv020_Chain.index++;
            if (gOv020_Chain.index < gOv020_Chain.required) {
                return 0x7d;
            }
            gOv020_Chain.index = 0;
            return 0x64;
        }
        Ov020_StartScreenCommand(0x2c, 0, 0, 0);
        return 0x7e;
    case 0x64:
        if (gOv020_Chain.index == 0) {
            int i;

            for (i = gOv020_Chain.required - 1; i >= 0; i--) {
                u32 location = Ov020_FindCard(gOv020_Chain.chosenCopies[i]);

                Ov020_QueueCommand((u16)((player != 0 ? 0x8000 : 0) | 0x49),
                        (u8)((u16)location >> 8), (u16)(location >> 16), 0);
            }
        }
        if (gOv020_Chain.index < gOv020_Chain.required) {
            u32 location = Ov020_FindCard(data_ov020_02280824[gOv020_Chain.index]);
            int area = (u8)((u16)location >> 8);

            if ((u8)area == 11) {
                int index = (u16)(location >> 16);

                Ov020_QueueCommand((u16)((player != 0 ? 0x8000 : 0) | 0x4a), 11, (u16)index, 0);
                Ov020_PayChainEnergyCost(player);
                if (effect->id != 0x149c) {
                    func_ov020_021d4d9c(player, &gOv020_Duel.players[player & 1].hand[index], 0x20);
                } else {
                    Ov020_QueueRemoveFromPlayByHandCopy(player, &gOv020_Duel.players[player & 1].hand[index], 0x10);
                }
            } else {
                int slot = (u8)area + (u16)(location >> 16);

                Ov020_QueueCommand((u16)((player != 0 ? 0x8000 : 0) | 0x4a), (u16)slot, 0, 0);
                if (effect->id != 0x149c) {
                    func_ov020_021d75dc(player, slot);
                } else {
                    Ov020_RemoveSlotFromPlay(effect, player, slot, 0x10);
                }
            }
            gOv020_Chain.index++;
            return 0x64;
        }
        return 0x63;
    case 0x63:
        Ov020_QueueCommand((u16)((player != 0 ? 0x8000 : 0) | 0x4b),
                (u16)gOv020_Chain.fusionId, (u16)gOv020_Chain.required, 0);
        gOv020_Chain.targetIndex = Ov020_FindFreeMonsterZone(player);
        Ov020_StartSpecialSummonAskPosition(player, Ov020_GetChosenListCard(), 1, 1);
        return 0x62;
    case 0x62: {
        u32 i;

        for (i = 0; i < gOv020_Chain.required; i++) {
            Ov020_QueueAddSlotEffect(player, gOv020_Chain.targetIndex, 0x12e5, 5,
                    (u16)gOv020_Chain.chosenCopies[i]);
        }
        return 0;
    }
    }
    return 0;
}
