#include "../game/ov020_effect.h"

extern int Ov020_FitsSlotFaceUpMonsterForMassDestruction(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021e4544(Ov020Effect *effect, int player, int slot);

int Ov020_FitsSlotBurstBreath(Ov020Effect *self, int player, int slot) {
    if (self->choiceCount != 0) {
        return Ov020_FitsSlotFaceUpMonsterForMassDestruction(self, player, slot);
    }
    return func_ov020_021e4544(self, player, slot);
}
