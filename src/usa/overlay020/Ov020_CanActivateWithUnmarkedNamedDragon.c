#include "../game/ov020_effect.h"

extern int Ov020_CountFaceUpCardsOf(int player, int id);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);

int Ov020_CanActivateWithUnmarkedNamedDragon(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int requiredId;

    switch (effect->id) {
    case 0x175b:
        requiredId = 0xfa7;
        break;
    case 0x17f6:
        requiredId = 0xff8;
        break;
    }
    if (Ov020_CountFaceUpCardsOf(effect->player, requiredId) == 0) {
        return 0;
    }
    return Ov020_SlotHasEffect(effect->player, 11, requiredId) == 0;
}
