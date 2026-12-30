#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_FindFaceUpSpellOrTrap(int player, int cardId);
extern int func_ov020_021c1c68(int player);
extern int func_ov020_021c11b0(int a);
extern int Ov020_GetEquippedSlot(int player, int slot);

int Ov020_AiUsesGiantTrunade(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int location;

    if (Ov020_FindFaceUpSpellOrTrap(effect->player, 0x1366) >= 0) {
        return 1;
    }
    if (func_ov020_021c1c68(1 - effect->player) == 0 && func_ov020_021c1c68(effect->player) != 0 &&
            func_ov020_021c11b0(1 - effect->player) > 0) {
        return 1;
    }
    location = Ov020_FindFaceUpSpellOrTrap(effect->player, 0x137d);
    if (location >= 0) {
        location = Ov020_GetEquippedSlot(effect->player, location);
        if (location == 0xffff) {
            return 1;
        }
        switch (Ov020_GetSlot((u8)location, (u8)(location >> 8))->card.id) {
        case 0xfd6:
        case 0x11e4:
            return 1;
        }
    }
    return 0;
}
