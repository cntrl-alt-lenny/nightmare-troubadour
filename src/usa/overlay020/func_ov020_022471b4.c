#include "../game/ov020_duel_labels.h"
#include "../game/ov020_player.h"
#include "../game/ov020_shared.h"

extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);

void func_ov020_022471b4(Ov020Slot (*backup)[5], int player) {
    int i;

    for (i = 0; i < 5; i++) {
        data_ov020_0227d478.unk24[i] = (Ov020_GetSlot(player, i)->flags >> 21) & 1;
    }
    Ov020_CopyDuelBytes(gOv020_Duel_Slots, backup[0], sizeof(backup[0]));
    Ov020_CopyDuelBytes(gOv020_Duel_Player1Monsters, backup[1], sizeof(backup[1]));
}
