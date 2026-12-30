#include "../game/ov020_battle.h"
#include "../game/ov020_duel.h"

typedef struct {
    u16 unk0;
    u16 pad2[3];
} Unk_022821fa;

extern Unk_022821fa data_ov020_0227fb7a[];

void Ov020_DeleteEffectNode(int index) {
    int player;
    int slot;
    int i;
    u32 next = data_ov020_0227fb7a[index].unk0;

    Ov020_ClearDuelBytes(&data_ov020_0227fb74[index], sizeof(Ov020Node));
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 11; slot++) {
            if (index == Ov020_GetSlot(player, slot)->chain) {
                Ov020_GetSlot(player, slot)->chain = (u16)next;
            }
        }
        if (index == gOv020_Battle.savedSlots[player].chain) {
            gOv020_Battle.savedSlots[player].chain = (u16)next;
        }
    }
    for (i = 1; i < 0x100; i++) {
        if (index == gOv020_Duel.nodes[i].next) {
            gOv020_Duel.nodes[i].next = (u16)next;
        }
    }
}
