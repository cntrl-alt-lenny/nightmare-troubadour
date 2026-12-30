#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern u16 Ov020_GetCaptureSource(int player, int slot);

int func_ov020_021e56cc(Ov020Effect *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    if (effect->player != player) {
        return 0;
    }
    switch (Ov020_GetSlot(player, slot)->card.id) {
    case 0x1281:
    case 0x1284:
        return Ov020_GetCaptureSource(player, slot) == 0xffff;
    }
    return 0;
}
