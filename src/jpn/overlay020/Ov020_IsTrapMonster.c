#include "../game/ov020_player.h"

extern int Ov020_SlotHasEffectKind(int player, int slot, int effectId, int kind);

int Ov020_IsTrapMonster(int player, int slot) {
    switch (Ov020_GetSlot(player, slot)->card.id) {
    case 0x1472:
    case 0x1636:
    case 0x172f:
    case 0x1809:
        if (Ov020_SlotHasEffectKind(player, slot, 0x1472, 5) != 0) {
            return 1;
        }
        break;
    }
    return 0;
}
