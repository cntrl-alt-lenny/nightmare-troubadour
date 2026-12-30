#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int gOv020_PlayerTypes[];
extern Ov020_02280274 data_ov020_02280274;
extern Ov020DuelView data_ov020_0228204c;

extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0224e1c8(int player, int id, int (*fits)(Ov020Effect *effect, int player, int slot));
extern void func_ov020_0222c53c(int (*filter)(Ov020Effect *effect, int player, int slot));
extern int func_ov020_0222c4dc(void);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_SendSlotToGrave(Ov020Effect *effect, int player, int slot);

int Ov020_StartSelectAndSendSlot(Ov020Effect *effect) {
    switch (data_ov020_02280274.startState) {
    case 0:
        func_ov020_021b8a00(effect->player, 0x3a);
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, 1, Ov020_EffectFitsSlot);
        } else {
            func_ov020_0222c53c(Ov020_EffectFitsSlot);
        }
        data_ov020_02280274.startState++;
        return 0;
    case 1:
        if (func_ov020_0222c4dc() != 0) {
            int player = data_ov020_0228204c.selectedPlayer;
            int slot = data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex;

            effect->targets[1] = func_ov020_021ca8b8(player, slot)->unk0;
            Ov020_SendSlotToGrave(effect, player, slot);
            return 1;
        }
        data_ov020_02280274.startState--;
        return 0;
    default:
        return 1;
    }
}
