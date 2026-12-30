#include "../game/ov020_chain_state.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_021b675c(int text, int first, int second, int third, int fourth, u32 flags);
extern void Ov020_RequestCardPromptWithValue(int player, int effectId, int value);

int func_ov020_02217138(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.choiceState) {
    case 0:
        func_ov020_021b675c(0x81, 0x198, 0x199, 0, 0, 15);
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        switch (data_ov020_0227f9cc.dialogResult) {
        case 0:
            effect->targets[2] = effect->targets[0];
            break;
        case 1:
            effect->targets[2] = effect->targets[1];
            break;
        }
        Ov020_RequestCardPromptWithValue(1 - effect->player, effect->id, data_ov020_0227f9cc.dialogResult);
        break;
    }
    return 1;
}
