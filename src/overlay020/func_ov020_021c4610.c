#include "game/ov020_shared.h"

typedef struct {
    u8 pad0[0x7cc];
} UnkPlayer;

typedef struct {
    UnkPlayer players[2];
    u32 unkF98;
    u32 unkF9C;
} Unk_0228104c;

typedef struct {
    int player;
    int other;
    u8 pad8[0xa0 - 0x8];
    Ov020_021bc960 unkA0[2];
} Ov020Battle;

extern Unk_0228104c data_ov020_0228104c;
extern Ov020Battle gOv020_Battle;
extern Ov020_0227f948 data_ov020_0227f948[];

extern Ov020_021bc960 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c491c(Ov020_0227f948 *side);

int func_ov020_021c4610(int player, int cardId) {
    int slot;
    int count = 0;

    for (slot = 0; slot < 5; slot++) {
        int id = func_ov020_021ca8b8(player, slot)->id;

        if (id == cardId) {
            Ov020_021bc960 *a = func_ov020_021ca8b8(player, slot);
            Ov020_021bc960 *b = func_ov020_021ca8b8(player, slot);

            if (~((a->unk14 >> 1) & 1) & (b->unkC & ~((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1))) {
                if ((data_ov020_0228104c.unkF9C & (1 << ((player << 4) + slot))) == 0) {
                    count++;
                }
            }
        }
    }
    if (data_ov020_0228104c.unkF98 & 1) {
        if (player == gOv020_Battle.player && gOv020_Battle.unkA0[0].id == cardId) {
            if (func_ov020_021c491c(&data_ov020_0227f948[gOv020_Battle.player]) != 0) {
                count++;
            }
        }
        if (player == gOv020_Battle.other && gOv020_Battle.unkA0[1].id == cardId) {
            if (func_ov020_021c491c(&data_ov020_0227f948[1 - gOv020_Battle.player]) != 0) {
                count++;
            }
        }
    }
    return count;
}
