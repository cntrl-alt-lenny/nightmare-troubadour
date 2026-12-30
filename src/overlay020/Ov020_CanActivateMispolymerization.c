#include "game/ov020_effect.h"

/* The effect record, with the event detail at 0x14 seen as a byte. */
typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u8 pad4[0x10];
    u8 unk14;
    u8 pad15[3];
} Ov020EffectView;

extern int func_ov020_021bdbe4(int idx);
extern int Card_IsRitualMonster(int id);

int Ov020_CanActivateMispolymerization(Ov020Effect *record) {
    Ov020EffectView *effect = (Ov020EffectView *)record;
    if (effect->event != 8) {
        return 0;
    }
    return Card_IsRitualMonster(func_ov020_021bdbe4(effect->unk14));
}
