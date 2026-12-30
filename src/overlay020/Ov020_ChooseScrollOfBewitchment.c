#include "game/ov020_chain_state.h"

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_ChooseEquipTarget(Ov020Effect *effect, Ov020Effect *previous);
extern int func_ov020_021c6474(int player, int slot);
extern void func_ov020_02238d44(int player, int low, int high);
extern void Ov020_RequestCardPromptWithValue(int player, int effectId, int value);

int Ov020_ChooseScrollOfBewitchment(Ov020Effect *effect, Ov020Effect *previous) {
    int target;
    int attribute;

    switch (gOv020_Chain.choiceState) {
    case 0:
    case 1:
        if (Ov020_ChooseEquipTarget(effect, previous) != 0) {
            gOv020_Chain.choiceState = 2;
        }
        return 0;
    case 2:
        target = Ov020_GetTargetSlot(effect, 0);
        attribute = func_ov020_021c6474(target & 0xff, (u8)((u16)target >> 8));
        func_ov020_02238d44(effect->player, 1, (1 << (attribute - 1)) ^ 0xff);
        gOv020_Chain.choiceState++;
        return 0;
    case 3:
        attribute = 1;
        while ((data_ov020_02282a4c.unk6c & (1 << (attribute - 1))) == 0) {
            attribute++;
        }
        Ov020_AppendEffectChoice(effect, attribute);
        Ov020_RequestCardPromptWithValue(1 - effect->player, 0x171f, attribute);
        gOv020_Chain.choiceState++;
        return 0;
    default:
        return 1;
    }
}
