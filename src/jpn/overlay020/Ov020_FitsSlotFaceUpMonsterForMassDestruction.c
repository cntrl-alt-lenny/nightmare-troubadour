#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021c4a50(int player, int slot);
extern int func_ov020_021baab8(int player, int slot);
extern int Ov020_GetSlotDefense(int player, int slot);

int Ov020_FitsSlotFaceUpMonsterForMassDestruction(Ov020Effect *effect, int player, int slot) {
    int type;

    if (slot >= 5) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    if (Ov020_CanEffectDestroySlot(effect, player, slot, 0) == 0) {
        return 0;
    }
    type = func_ov020_021c4a50(player, slot);
    switch (effect->id) {
    case 0x1542:
        return 1;
    case 0x1236:
    case 0x166d:
        return func_ov020_021baab8(player, slot) > 0;
    case 0x14e4:
        return Ov020_GetSlotDefense(player, slot) <= effect->targets[0];
    case 0x1233:
        return type == 15;
    case 0x123a:
        return type == 7;
    case 0x123c:
        return type == 10;
    case 0x123d:
        return type == 6;
    case 0x123e:
        return type == 8;
    case 0x1304:
        return type == 18;
    case 0x1305:
        return type == 3;
    case 0x161c:
        return type == effect->targets[0];
    }
    return 0;
}
