#include "game/ov020_battle.h"
#include "game/ov020_chain_state.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021c0274(int player, int slot);
extern void func_ov020_021b88fc(int text, int first, int second, int third, int fourth, u32 flags);
extern int Ov020_AiPickEquipTarget(Ov020Effect *effect, int player, int exclude, int allowFallback);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0222c53c(TargetFilter filter);

int func_ov020_0221d18c(Ov020Effect *effect) {
    int available;
    int other;
    int slot;
    int player;

    switch (gOv020_Chain.choiceState) {
    case 0:
        effect->choiceCount = effect->targetCount = 0;
        available = Ov020_CountFittingSlots(effect) > 0;
        other = 0;
        if ((u16)(effect->event + 0xffee) <= 1) {
            player = gOv020_Battle.player;
            slot = gOv020_Battle.slot;
            if (Ov020_GetSlot(player, slot)->card.id != 0
                && Ov020_GetSlot(player, slot)->battlePosition == 0
                && func_ov020_021c0274(player, slot) != 0) {
                if (effect->player != player) {
                    other = 1;
                }
            }
        }
        if (available && other) {
            if (gOv020_PlayerTypes[effect->player] == 1) {
                data_ov020_0228204c.dialogResult = 2;
            } else {
                func_ov020_021b88fc(0x103, 0x1a0, 0x1a1, 0x1a2, 0, 0xf);
            }
        } else if (other) {
            data_ov020_0228204c.dialogResult = 0;
        } else if (available) {
            data_ov020_0228204c.dialogResult = 1;
        }
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        effect->targets[2] = data_ov020_0228204c.dialogResult + 1;
        if (data_ov020_0228204c.dialogResult != 1) {
            Ov020_AddTarget(effect, gOv020_Battle.player, gOv020_Battle.slot);
        }
        if (data_ov020_0228204c.dialogResult == 0) {
            return 1;
        }
        gOv020_Chain.choiceState++;
        return 0;
    case 2:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            slot = Ov020_AiPickEquipTarget(effect, effect->player, -1, 1);
            Ov020_AddTarget(effect, effect->player, slot);
            return 1;
        }
        Ov020_ShowPrompt(effect->player, 0x79);
        func_ov020_0222c53c(Ov020_EffectFitsSlot);
        gOv020_Chain.choiceState++;
        return 0;
    case 3:
        if (Ov020_IsTargetPicked() != 0) {
            Ov020_AddTarget(effect, data_ov020_0228204c.selectedPlayer,
                    data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
            return 1;
        }
        gOv020_Chain.choiceState--;
        return 0;
    }
    return 0;
}
