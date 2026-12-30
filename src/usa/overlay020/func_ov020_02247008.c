#include "../game/ov020_player.h"

extern void Ov020_ClearDuelBytes(void *dst, int size);
extern int Ov020_FindFreeMonsterZone(int player);

int func_ov020_02247008(int player, int id, int position, int tributeCount, u16 *tributes) {
    int i;
    int slot;

    for (i = 0; i < tributeCount; i++) {
        int pair = tributes[i];
        Ov020_ClearDuelBytes(Ov020_GetSlot(pair & 0xff, (pair >> 8) & 0xff), sizeof(Ov020Slot));
    }
    slot = Ov020_FindFreeMonsterZone(player);
    if (slot >= 0) {
        Ov020_GetSlot(player, slot)->card.id = id;
        Ov020_GetSlot(player, slot)->faceUp = 1;
        Ov020_GetSlot(player, slot)->battlePosition = position;
    }
    return slot;
}
