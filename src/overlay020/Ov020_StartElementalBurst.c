#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020_02280274 data_ov020_02280274;
extern Ov020DuelView data_ov020_0228204c;
extern int gOv020_PlayerTypes[];
extern void func_ov020_021b8a00(int player, int text);
extern int func_ov020_021e6610(Ov020Effect *effect, int player, int slot);
extern void func_ov020_0224e1c8(int player, int id, int (*fits)(Ov020Effect *effect, int player, int slot));
extern void func_ov020_0222c53c(int (*filter)(Ov020Effect *effect, int player, int slot));
extern int func_ov020_0222c4dc(void);
extern int func_ov020_021c4a40(int a, int b, u32 c);
extern int func_ov020_021c6474(int player, int slot);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern int func_ov020_021da6f8(u32 mask);

int Ov020_StartElementalBurst(Ov020Effect *effect) {
    int player;
    int slot;

    switch (data_ov020_02280274.startState) {
    case 0:
        effect->discardChoice = 0;
        effect->targets[1] = 0;
        func_ov020_021b8a00(effect->player, 0x12);
        data_ov020_02280274.startState++;
        return 0;
    case 1:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, effect->id, func_ov020_021e6610);
        } else {
            /* The callee keeps the address of the check as an int. */
            func_ov020_0222c53c(func_ov020_021e6610);
        }
        data_ov020_02280274.startState++;
        return 0;
    case 2:
        if (func_ov020_0222c4dc() != 0) {
            player = data_ov020_0228204c.selectedPlayer;
            slot = data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex;
            if (func_ov020_021c4a40(player, slot, 0x18c7) != 0) {
                effect->targets[1]++;
            } else {
                effect->discardChoice |= 1 << func_ov020_021c6474(player, slot);
            }
            Ov020_TributeOwnSlot(player, slot);
            if (effect->targets[1] + func_ov020_021da6f8(effect->discardChoice) >= 4) {
                return 1;
            }
        }
        data_ov020_02280274.startState--;
        return 0;
    }
    return 0;
}
