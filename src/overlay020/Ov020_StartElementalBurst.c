#include "game/ov020_chain.h"
#include "game/ov020_prompt.h"
#include "game/ov020_slot_stats.h"
#include "game/ov020_duel.h"
#include "game/ov020_chain_state.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

extern int func_ov020_021e6610(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021c6474(int player, int slot);
extern int Ov020_TributeOwnSlot(int player, int slot);

int Ov020_StartElementalBurst(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player;
    int slot;

    switch (gOv020_Chain.startState) {
    case 0:
        effect->targets[0] = 0;
        effect->targets[1] = 0;
        Ov020_ShowPrompt(effect->player, 0x12);
        gOv020_Chain.startState++;
        return 0;
    case 1:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, effect->id, func_ov020_021e6610);
        } else {
            /* The callee keeps the address of the check as an int. */
            func_ov020_0222c53c(func_ov020_021e6610);
        }
        gOv020_Chain.startState++;
        return 0;
    case 2:
        if (Ov020_IsTargetPicked() != 0) {
            player = data_ov020_0228204c.selectedPlayer;
            slot = data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex;
            if (Ov020_IsCardActiveAt(player, slot, 0x18c7) != 0) {
                effect->targets[1]++;
            } else {
                effect->targets[0] |= 1 << func_ov020_021c6474(player, slot);
            }
            Ov020_TributeOwnSlot(player, slot);
            if (effect->targets[1] + (int)Ov020_CountSetBits(effect->targets[0]) >= 4) {
                return 1;
            }
        }
        gOv020_Chain.startState--;
        return 0;
    }
    return 0;
}
