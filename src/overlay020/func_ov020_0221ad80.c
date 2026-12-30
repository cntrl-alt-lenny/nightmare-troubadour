#include "game/ov020_chain_state.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0222c53c(int (*filter)(Ov020Effect *effect, int player, int slot));
extern int func_ov020_021c6c60(int player, int slot);
extern int Ov020_TributeOwnSlot(int player, int slot);

int func_ov020_0221ad80(Ov020Effect *effect) {
    int player;
    int slot;
    int i;

    switch (gOv020_Chain.choiceState) {
    case 0:
        effect->choiceCount = effect->targetCount = 0;
        if (gOv020_PlayerTypes[effect->player] == 1) {
            for (i = 0; i < 2; i++) {
                player = (i == 0) ^ effect->player;
                for (slot = 0; slot <= 4; slot++) {
                    if (Ov020_EffectFitsSlot(effect, player, slot)) {
                        Ov020_AppendEffectChoice(effect, func_ov020_021c6c60(player, slot));
                        Ov020_TributeOwnSlot(player, slot);
                        return 1;
                    }
                }
            }
            return 1;
        }
        Ov020_ShowPrompt(effect->player, 0x12);
        func_ov020_0222c53c(Ov020_EffectFitsSlot);
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        if (Ov020_IsTargetPicked()) {
            player = data_ov020_0228204c.selectedPlayer;
            slot = data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex;
            Ov020_AppendEffectChoice(effect, func_ov020_021c6c60(player, slot));
            Ov020_TributeOwnSlot(player, slot);
            return 1;
        }
        gOv020_Chain.choiceState--;
        return 0;
    default:
        return 0;
    }
}
