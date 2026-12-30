#include "game/ov020_player.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x5e];
    u16 unk5e;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov020_IsUnaffectedBySpell(int a, int b, int c);

int func_ov020_0223c18c(int player, int area, int index) {
    int slot = area + index;

    if (slot > 4) {
        return 0;
    }
    if (Ov020_CanTribute(data_ov020_0228204c.turnPlayer, player, slot) == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    return Ov020_IsUnaffectedBySpell(player, slot, player != data_ov020_02282a4c.unk5e) ? 0 : 0x800;
}
