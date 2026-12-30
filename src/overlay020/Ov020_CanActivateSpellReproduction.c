#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020EffectView;

extern int func_ov020_021ed7c4(Ov020Effect *effect);
extern int func_ov020_021f38d4(int player, int count, int excludedCopy, int unk3, int unk4);
extern int Ov020_CountListableCards(int player, int card, int filter);

int Ov020_CanActivateSpellReproduction(Ov020EffectView *effect) {
    if (func_ov020_021f38d4(effect->player, func_ov020_021ed7c4((Ov020Effect *)effect), effect->copy, 0, 1) != 0) {
        return Ov020_CountListableCards(effect->player, effect->id, 0) > 0 ? 1 : 0;
    }
    return 0;
}
