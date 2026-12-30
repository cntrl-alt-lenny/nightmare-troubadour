#include "game/ov020_chain_state.h"

typedef struct {
    u8 pad0[0x6c];
    u16 unk6C;
    u16 unk6E;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;
extern void func_ov020_02238d44(int player, int low, int high);
extern void Ov020_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov020_RequestCardPromptWithValue(int player, int effectId, int value);

int Ov020_ChooseAttribute(Ov020Effect *effect) {
    int value;

    switch (gOv020_Chain.choiceState) {
    case 0:
        effect->targetCount = 0;
        effect->choiceCount = effect->targetCount;
        func_ov020_02238d44(effect->player, 1, 0xff);
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        value = data_ov020_02282a4c.unk6E;
        Ov020_QueueSetSlotCounter(effect->player, effect->slot, value);
        Ov020_AppendEffectChoice(effect, value);
        Ov020_RequestCardPromptWithValue(1 - effect->player, 0x171f, value);
        gOv020_Chain.choiceState++;
        return 0;
    }
    return 1;
}
