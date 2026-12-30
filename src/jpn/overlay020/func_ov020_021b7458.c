#include "../game/ov020_card_word.h"

typedef unsigned char u8;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} Unk_Player;

extern Unk_Player data_ov020_0227e9d0[];

Ov020CardWord func_ov020_021b7458(int player, int id) {
    Ov020CardWord card = {0};
    int index = data_ov020_0227e9d0[player & 1].unk0;

    card.player = player;
    card.id = id;
    card.index = index;
    data_ov020_0227e9d0[player & 1].unk0 = index + 1;
    return card;
}
