#include "game/ov020_effect.h"

extern int func_02029a50(int id);
extern int Ov020_CountSpellsAndTraps(int a);

int func_ov020_021bed84(Ov020Effect *effect) {
    int target;

    switch (func_02029a50(effect->id)) {
    case 1:
        return 1;
    case 2:
        target = Ov020_GetTargetSlot(effect, 0);
        return (u8)((u16)target >> 8) >= 5;
    case 3:
        return Ov020_CountSpellsAndTraps(1 - effect->player) > 0;
    case 4:
        switch (effect->id) {
        case 0x12fd:
        case 0x1517:
            switch (effect->event) {
            case 0x1f:
            case 0x20:
            case 0x21:
                return 0;
            }
            return 1;
        case 0x14de:
            return effect->targets[0] == 1;
        }
        return 0;
    }
    return 0;
}
