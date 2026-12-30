#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 pad2_6 : 10;
    u16 unk4_0 : 13;
    u16 targetCount : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[6];
} Ov020EffectView;

extern int gOv020_PlayerTypes[];
extern Ov020_02280274 data_ov020_02280274;
extern Ov020DuelView data_ov020_0228204c;

extern void func_ov020_021b88fc(int text, int first, int second, int third, int fourth, u32 flags);
extern void Ov020_RequestCardListChoice(int player, int effectId, int value);

int Ov020_ChooseMooyanCurry(Ov020EffectView *effect) {
    int player = effect->player;

    if (gOv020_PlayerTypes[player] == 1) {
        Ov020_AppendEffectChoice((Ov020Effect *)effect, player);
        return 1;
    }
    switch (data_ov020_02280274.choiceState) {
    case 0:
        effect->choiceCount = effect->targetCount = 0;
        func_ov020_021b88fc(0x67, 0x196, 0x197, 0, 0, 0xf);
        data_ov020_02280274.choiceState++;
        return 0;
    case 1:
        Ov020_AppendEffectChoice((Ov020Effect *)effect, player ^ data_ov020_0228204c.dialogResult);
        Ov020_RequestCardListChoice(1 - effect->player, effect->id, data_ov020_0228204c.dialogResult);
        data_ov020_02280274.choiceState++;
        return 0;
    }
    return 1;
}
