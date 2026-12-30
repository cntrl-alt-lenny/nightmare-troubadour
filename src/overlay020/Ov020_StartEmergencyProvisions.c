#include "game/ov020_chain_state.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0222c098(int player, int slot, int index, int action);
extern void func_ov020_0224e1c8(int player, int id, int (*fits)(Ov020Effect *effect, int player, int slot));
extern void func_ov020_0222c53c(int (*filter)(Ov020Effect *effect, int player, int slot));
extern int Ov020_SendSlotToGrave(Ov020Effect *effect, int player, int slot);

int Ov020_StartEmergencyProvisions(Ov020Effect *self, Ov020Effect *other) {
    switch (gOv020_Chain.startState) {
    case 0:
        self->targets[0] = 0;
        Ov020_ShowPrompt(self->player, 0x3a);
        if (gOv020_PlayerTypes[self->player] == 1) {
            if (other->player == self->player && Ov020_EffectFitsSlot(self, other->player, other->slot) != 0) {
                data_ov020_0228204c.selectionPlayer = self->player;
                func_ov020_0222c098(other->player, other->slot, 0, 0xb);
                gOv020_Chain.startState++;
                return 0;
            }
            func_ov020_0224e1c8(self->player, self->id, Ov020_EffectFitsSlot);
        } else {
            func_ov020_0222c53c(Ov020_EffectFitsSlot);
        }
        gOv020_Chain.startState++;
        return 0;
    case 2:
        if (Ov020_CountFittingSlots(self) == 0) {
            return 1;
        }
        if (gOv020_PlayerTypes[self->player] == 1) {
            return 1;
        }
        func_ov020_0222c53c(Ov020_EffectFitsSlot);
        gOv020_Chain.startState = 4;
        return 0;
    case 3:
        return 1;
    case 1:
    case 4:
        if (Ov020_IsTargetPicked() == 0) {
            gOv020_Chain.startState--;
        } else {
            Ov020_SendSlotToGrave(self, data_ov020_0228204c.selectedPlayer,
                    data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
            self->targets[0]++;
            gOv020_Chain.startState = 2;
        }
        return 0;
    }
    return 1;
}
