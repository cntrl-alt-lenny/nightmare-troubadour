#include "../game/ov020_player.h"

extern int Ov020_GetEquippedSlot(int player, int slot);
extern void Ov020_QueueRemoveSlotLinkBySource(int player, int slot, int source, int all);

void Ov020_UnlinkViserDesOnControlChange(int from, int to) {
    int player = from & 0xff;
    int slot = (from >> 8) & 0xff;
    int equipped;

    if (player == (to & 0xff)) {
        return;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return;
    }
    if (Ov020_GetSlot(player, slot)->card.id != 0x14ac) {
        return;
    }
    equipped = Ov020_GetEquippedSlot(player, slot);
    if (equipped == 0xffff) {
        return;
    }
    Ov020_QueueRemoveSlotLinkBySource(equipped & 0xff, ((u16)equipped >> 8) & 0xff,
            (u16)((u8)player | ((u8)slot << 8)), 1);
}
