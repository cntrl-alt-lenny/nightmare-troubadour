#include "../game/ov020_effect.h"

extern int func_ov020_021eb500(Ov020Effect *effect);
extern void Ov020_RequestSendHandAsCost(int player, int count, int monstersOnly, int spellsOnly);

int Ov020_StartSpellReproduction(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int count = func_ov020_021eb500(effect);
    if (count > 0) {
        Ov020_RequestSendHandAsCost(effect->player, count, 0, 1);
    }
    return 1;
}
