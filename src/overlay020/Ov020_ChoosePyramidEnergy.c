#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020_02280274 data_ov020_02280274;
extern Ov020DuelView data_ov020_0228204c;
extern void func_ov020_021b88fc(int text, int first, int second, int third, int fourth, u32 flags);
extern void Ov020_RequestCardListChoice(int player, int effectId, int value);

int Ov020_ChoosePyramidEnergy(Ov020Effect *effect) {
    switch (data_ov020_02280274.choiceState) {
    case 0:
        func_ov020_021b88fc(0x7f, 0x198, 0x199, 0, 0, 15);
        data_ov020_02280274.choiceState++;
        return 0;
    case 1:
        Ov020_AppendEffectChoice(effect, data_ov020_0228204c.dialogResult + 1);
        Ov020_RequestCardListChoice(1 - effect->player, effect->id, data_ov020_0228204c.dialogResult);
        return 1;
    }
    return 0;
}
