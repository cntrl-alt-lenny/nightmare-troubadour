#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020_02280274 data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern Ov020DuelView data_ov020_0228204c;
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0224e1c8(int player, int id, int (*fits)(Ov020Effect *effect, int player, int slot));
extern void func_ov020_0222c53c(int (*filter)(Ov020Effect *effect, int player, int slot));
extern int func_ov020_0222c4dc(void);
extern int func_ov020_021d7510(Ov020Effect *effect, int mask);

int Ov020_StartCathedralOfNobles(Ov020Effect *effect) {
    switch (data_ov020_02280274.startState) {
    case 0:
        func_ov020_021b8a00(effect->player, 0x3a);
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, effect->id, Ov020_EffectFitsSlot);
        } else {
            func_ov020_0222c53c(Ov020_EffectFitsSlot);
        }
        data_ov020_02280274.startState++;
        return 0;
    case 1:
        if (func_ov020_0222c4dc()) {
            data_ov020_02280274.startState++;
            return 0;
        }
        data_ov020_02280274.startState--;
        return 0;
    case 2: {
        int player = data_ov020_0228204c.selectedPlayer;
        int slot = data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex;

        func_ov020_021d7510(effect, (1 << (slot + (player << 4)))
                | (1 << (effect->slot + (effect->player << 4))));
        return 1;
    }
    }
    return 1;
}
