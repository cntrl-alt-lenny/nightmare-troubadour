#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 13;
    u16 targetCount : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[6];
} Ov020EffectView;

extern Ov020_02280274 data_ov020_02280274;
extern Ov020DuelView data_ov020_0228204c;
extern int gOv020_PlayerTypes[];
extern void func_ov020_021b8a00(int player, int text);
extern int Ov020_AskYesNo(int text);
extern void func_ov020_0224e1c8(int player, int id, int (*filter)(Ov020Effect *effect, int player, int slot));
extern void func_ov020_0222c53c(int (*filter)(Ov020Effect *effect, int player, int slot));
extern int func_ov020_0222c4dc(void);

int func_ov020_0221a18c(Ov020Effect *record, int unused) {
    Ov020EffectView *effect = (Ov020EffectView *)record;
    switch (data_ov020_02280274.choiceState) {
    case 0:
        effect->choiceCount = effect->targetCount = 0;
        if (Ov020_CountFittingSlots((Ov020Effect *)effect) == 0) {
            return -1;
        }
        switch (effect->id) {
        case 0x140a:
        case 0x148a:
            func_ov020_021b8a00(effect->player, 0xf);
            data_ov020_0228204c.dialogResult = 1;
            break;
        case 0x1476:
            if (gOv020_PlayerTypes[effect->player] == 1) {
                data_ov020_0228204c.dialogResult = 1;
            } else {
                Ov020_AskYesNo(0xe2);
            }
            break;
        }
        data_ov020_02280274.choiceState++;
        return 0;
    case 1:
        if (data_ov020_0228204c.dialogResult == 0) {
            return -1;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, effect->id, Ov020_EffectFitsSlot);
        } else {
            func_ov020_0222c53c(Ov020_EffectFitsSlot);
        }
        data_ov020_02280274.choiceState++;
        return 0;
    case 2:
        if (func_ov020_0222c4dc() == 0) {
            data_ov020_02280274.choiceState = 0;
            return 0;
        }
        Ov020_AddTarget((Ov020Effect *)effect, data_ov020_0228204c.selectedPlayer, data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
        data_ov020_02280274.choiceState++;
        return 0;
    default:
        return 1;
    }
}
