#include "game/ov020_shared.h"

typedef struct {
    int player;
    int other;
    int pad8[5];
    int slot;
    int otherSlot;
    u8 pad24[0xa0 - 0x24];
    Ov020_021bc960 savedSlots[2];
} Ov020Battle;

typedef struct Ov020Node {
    u16 unk0;
    u16 unk2_0 : 4;
    u16 unk2_4 : 4;
    u16 unk2_8 : 8;
    u16 unk4;
    u16 unk6;
} Ov020Node;

extern Ov020Battle gOv020_Battle;
extern Ov020Node data_ov020_022821f4[];

u16 func_ov020_021bc960(int sourcePlayer, int sourceSlot) {
    u16 index;
    int i;

    for (i = 0; i < 2; i++) {
        index =gOv020_Battle.savedSlots[i].chain;

        while (index != 0) {
            Ov020Node *node = &data_ov020_022821f4[index];

            index = node->unk6;
            if (node->unk2_0 >= 6) {
                int source =node->unk0;
                u8 side = source;
                u8 slot = (u16)source >> 8;

                if (side == sourcePlayer && slot == sourceSlot) {
                    if (i == 0) {
                        return (u8)gOv020_Battle.player | ((u8)gOv020_Battle.slot << 8);
                    }
                    return (u8)gOv020_Battle.other | ((u8)gOv020_Battle.otherSlot << 8);
                }
            }
        }
    }
    return 0xffff;
}
