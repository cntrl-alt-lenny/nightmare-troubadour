#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
} Ov020EffectView;

extern Ov020_02280274 data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern Ov020DuelView data_ov020_0228204c;
extern void func_ov020_021b8a00(int player, int text);
extern int Ov020_CanActivateWithAnyMonsterInHand(Ov020EffectView *effect, Ov020EffectView *unusedContext);
extern int Ov020_AskYesNo(int text);
extern void Ov020_RequestDiscard(s32 player, s32 count, s32 monstersOnly, s32 opposingEffect);

int Ov020_ResolveTheCheerfulCoffin(Ov020EffectView *effect, Ov020EffectView *previous) {
    int player = effect->player;

    if (effect->effectNegated) {
        return 0;
    }
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        data_ov020_02280274.targetIndex = 3;
        func_ov020_021b8a00(effect->player, 0x29);
        return 0x7d;
    case 0x7f:
        if (data_ov020_02280274.targetIndex == 0) {
            return 0;
        }
        if (Ov020_CanActivateWithAnyMonsterInHand(effect, previous) == 0) {
            return 0;
        }
        if (gOv020_PlayerTypes[player] == 1) {
            data_ov020_0228204c.dialogResult = 0;
        } else {
            Ov020_AskYesNo(0x28);
        }
        return 0x7e;
    case 0x7e:
        return data_ov020_0228204c.dialogResult ? 0x7d : 0;
    case 0x7d:
        Ov020_RequestDiscard(player, 1, 1, 0);
        data_ov020_02280274.targetIndex--;
        return 0x7f;
    }
    return 0;
}
