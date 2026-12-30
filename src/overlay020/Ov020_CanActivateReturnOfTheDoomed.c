#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 choiceOK : 1;
    u16 activationNegated : 1;
    u16 effectNegated : 1;
    u16 sendToGrave : 1;
    u16 trapsProtected : 1;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020EffectView;

extern int Ov020_CountActiveCards(int id);
extern int func_ov020_021f3a44(int player, int a, int copy, int c, int d);

int Ov020_CanActivateReturnOfTheDoomed(Ov020Effect *record) {
    Ov020EffectView *effect = (Ov020EffectView *)record;
    if (Ov020_CountActiveCards(0x1332) > 0) {
        return 0;
    }
    return func_ov020_021f3a44(effect->player, 1, effect->copy, 1, 0) != 0;
}
