#include "game/ov020_shared.h"

typedef struct {
    u8 pad0[0x7cc];
} UnkPlayer;

typedef struct {
    UnkPlayer players[2];
    u32 unkF98;
} Unk_0228104c;

typedef struct {
    int player;
    int other;
    u8 pad8[0xa0 - 0x8];
    Ov020_021bc960 unkA0[2];
} Ov020Battle;

extern Unk_0228104c data_ov020_0228104c;
extern Ov020Battle gOv020_Battle;

extern Ov020_021bc960 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_021c3eac(int player) {
    int count = 0;
    int i;

    for (i = 0; i <= 10; i++) {
        if (func_ov020_021ca8b8(player, i)->id != 0) {
            count++;
        }
    }
    if (data_ov020_0228104c.unkF98 & 1) {
        if (player == gOv020_Battle.player && gOv020_Battle.unkA0[0].id != 0) {
            count++;
        }
        if (player == gOv020_Battle.other && gOv020_Battle.unkA0[1].id != 0) {
            count++;
        }
    }
    return count;
}
