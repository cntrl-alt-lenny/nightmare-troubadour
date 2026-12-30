#include "game/ov020_chain_state.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0224e1c8(int player, int card, int (*fits)(Ov020Effect *effect, int player, int slot));
extern void func_ov020_0222c53c(int (*filter)(Ov020Effect *effect, int player, int slot));
extern int Ov020_SendSlotsToGrave(Ov020Effect *effect, int mask);

int Ov020_StartCathedralOfNobles(Ov020Effect *effect) {
    switch (gOv020_Chain.startState) {
    case 0:
        Ov020_ShowPrompt(effect->player, 0x3a);
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, effect->id, Ov020_EffectFitsSlot);
        } else {
            func_ov020_0222c53c(Ov020_EffectFitsSlot);
        }
        gOv020_Chain.startState++;
        return 0;
    case 1:
        if (Ov020_IsTargetPicked()) {
            gOv020_Chain.startState++;
            return 0;
        }
        gOv020_Chain.startState--;
        return 0;
    case 2: {
        int player = data_ov020_0228204c.selectedPlayer;
        int slot = data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex;

        Ov020_SendSlotsToGrave(effect, (1 << (slot + (player << 4)))
                | (1 << (effect->slot + (effect->player << 4))));
        return 1;
    }
    }
    return 1;
}
