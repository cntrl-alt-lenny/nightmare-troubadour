#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020_02280274 data_ov020_02280274;
extern Ov020PlayerCount data_ov020_0228105c[];
extern Ov020DuelView data_ov020_0228204c;
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0222c53c(int (*filter)(Ov020Effect *effect, int player, int slot));
extern int func_ov020_0222c4dc(void);
extern int Ov020_TributeOwnSlot(int player, int slot);

int Ov020_StartDeSpellGermWeapon(Ov020Effect *effect) {
    int count = data_ov020_0228105c[(1 - effect->player) & 1].count;

    switch (data_ov020_02280274.startState) {
    case 0:
        func_ov020_021b8a00(effect->player, 0x74);
        effect->targets[2] = 0;
        data_ov020_02280274.startState++;
        return 0;
    case 1:
        if (Ov020_CountFittingSlots(effect) == 0) {
            return 1;
        }
        if (effect->targets[2] >= count) {
            return 1;
        }
        func_ov020_0222c53c(Ov020_EffectFitsSlot);
        data_ov020_02280274.startState++;
        return 0;
    case 2:
        if (func_ov020_0222c4dc()) {
            Ov020_TributeOwnSlot(data_ov020_0228204c.selectedPlayer,
                    data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
            effect->targets[2]++;
            data_ov020_02280274.startState--;
            return 0;
        }
        if (effect->targets[2] != 0) {
            return 1;
        }
        data_ov020_02280274.startState--;
        return 0;
    }
    return 0;
}
