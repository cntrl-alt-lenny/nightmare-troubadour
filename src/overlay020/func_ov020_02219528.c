#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
    u8 pad4[4];
    u16 targets[6];
} Ov020EffectView;

extern Ov020_02280274 data_ov020_02280274;
extern Ov020DuelView data_ov020_0228204c;
extern void func_ov020_021b88fc(int text, int first, int second, int third, int fourth, u32 flags);
extern void Ov020_RequestCardListChoice(int player, int effectId, int value);

int func_ov020_02219528(Ov020EffectView *effect) {
    switch (data_ov020_02280274.choiceState) {
    case 0:
        func_ov020_021b88fc(0x81, 0x198, 0x199, 0, 0, 15);
        data_ov020_02280274.choiceState++;
        return 0;
    case 1:
        switch (data_ov020_0228204c.dialogResult) {
        case 0:
            effect->targets[2] = effect->targets[0];
            break;
        case 1:
            effect->targets[2] = effect->targets[1];
            break;
        }
        Ov020_RequestCardListChoice(1 - effect->player, effect->id, data_ov020_0228204c.dialogResult);
        break;
    }
    return 1;
}
