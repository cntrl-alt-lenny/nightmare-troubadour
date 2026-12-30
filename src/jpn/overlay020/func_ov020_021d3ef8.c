#include "../game/ov020_player.h"

extern u16 Ov020_GetCaptureSource(int player, int slot);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);

void func_ov020_021d3ef8(int player, int slot) {
    int source = Ov020_GetCaptureSource(player, slot);

    if (source == 0xffff) {
        return;
    }
    Ov020_DestroySlotBySourceId(source & 0xff, (source >> 8) & 0xff, 1,
            Ov020_GetSlot(player, slot)->card.id);
}
