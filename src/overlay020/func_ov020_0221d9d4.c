#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020_02280274 data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern Ov020DuelView data_ov020_0228204c;

extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0224e1c8(int player, int id, int (*fits)(Ov020Effect *effect, int player, int slot));
extern void func_ov020_0222c53c(int (*filter)(Ov020Effect *effect, int player, int slot));
extern int func_ov020_0222c4dc(void);
extern int Ov020_FitsUnchosenSlot(Ov020Effect *effect, int player, int slot);

int func_ov020_0221d9d4(Ov020Effect *effect) {
    switch (data_ov020_02280274.choiceState) {
    case 0:
        if (Ov020_CountFittingSlots(effect) < 2) {
            return 1;
        }
        data_ov020_02280274.choiceState++;
        return 0;
    case 1:
        func_ov020_021b8a00(effect->player, 0x69);
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, effect->id, Ov020_FitsUnchosenSlot);
        } else {
            func_ov020_0222c53c(Ov020_FitsUnchosenSlot);
        }
        data_ov020_02280274.choiceState++;
        return 0;
    case 3:
        func_ov020_021b8a00(effect->player, 0x6a);
        func_ov020_0222c53c(Ov020_FitsUnchosenSlot);
        data_ov020_02280274.choiceState++;
        return 0;
    case 2:
    case 4:
        if (func_ov020_0222c4dc() != 0) {
            Ov020_AddTarget(effect, data_ov020_0228204c.selectedPlayer,
                            data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
            data_ov020_02280274.choiceState++;
            return 0;
        }
        data_ov020_02280274.choiceState--;
        return 0;
    default:
        return 1;
    }
}
