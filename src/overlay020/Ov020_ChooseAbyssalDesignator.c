#include "game/ov020_chain_state.h"

typedef struct {
    u8 pad0[0x6c];
    u16 replyValues[2];
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

extern void func_ov020_02238d44(int player, int low, int high);
extern void Ov020_RequestCardPromptWithValue(int player, int effectId, int value);
extern void Ov020_RequestMonsterType(int player, int effectId);

int Ov020_ChooseAbyssalDesignator(Ov020Effect *effect) {
    switch (gOv020_Chain.choiceState) {
    case 0:
        func_ov020_02238d44(effect->player, 1, 0xff);
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        Ov020_AppendEffectChoice(effect, data_ov020_02282a4c.replyValues[1]);
        Ov020_RequestCardPromptWithValue(1 - effect->player, 0x171f, data_ov020_02282a4c.replyValues[1]);
        gOv020_Chain.choiceState++;
        return 0;
    case 2:
        Ov020_RequestMonsterType(effect->player, effect->id);
        gOv020_Chain.choiceState++;
        return 0;
    case 3:
        Ov020_AppendEffectChoice(effect, data_ov020_02282a4c.replyValues[0] + 1);
        Ov020_RequestCardPromptWithValue(1 - effect->player, 0x1357,
                data_ov020_02282a4c.replyValues[0] + 1);
        gOv020_Chain.choiceState++;
        return 0;
    }
    return 1;
}
