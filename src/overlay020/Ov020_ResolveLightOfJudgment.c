#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef int (*TargetFilter)(int player, int area, int index);
extern void func_ov020_0224dcf4(int player, int cardId, TargetFilter filter);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0222c5a4(TargetFilter filter);
extern void func_ov020_021d4d9c(int player, Ov020CardWord *card, int a);
extern int Ov020_SendSlotToGrave(Ov020Effect *effect, int player, int slot);
extern int Ov020_GetOpponentHandOrSlotAction(int player, int area, int index);

int Ov020_ResolveLightOfJudgment(Ov020Effect *effect) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (gOv020_HandCounts[(1 - effect->player) & 1].value == 0) {
            if (Ov020_CountFittingSlots(effect) == 0) {
                return 0;
            }
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224dcf4(effect->player, effect->id, Ov020_GetOpponentHandOrSlotAction);
        } else {
            Ov020_ShowPrompt(effect->player, 0x3a);
            func_ov020_0222c5a4(Ov020_GetOpponentHandOrSlotAction);
        }
        return 0x7f;
    case 0x7f:
        if (Ov020_IsTargetPicked() != 0) {
            if (data_ov020_0228204c.selectedArea == 11) {
                func_ov020_021d4d9c(1 - effect->player,
                        &gOv020_Duel.players[(1 - effect->player) & 1]
                            .hand[data_ov020_0228204c.selectedIndex], 1);
            } else {
                Ov020_SendSlotToGrave(effect, data_ov020_0228204c.selectedPlayer,
                        data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
            }
            return 0;
        }
        return 0x80;
    }
    return 0;
}
