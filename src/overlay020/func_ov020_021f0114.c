#include "game/ov020_shared.h"

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWordView;

typedef struct {
    u8 pad0[0x158];
    Ov020CardWordView hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];

extern int func_ov020_021efb00(Ov020Effect *effect, Ov020Effect *other);

int func_ov020_021f0114(int player, int index, Ov020_021f0114 *other) {
    Ov020_021f0114 card = {0};

    card.id = data_ov020_0228104c[player & 1].hand[index].id;
    card.player = (u16)player;
    card.slot = 11;
    card.swapPlayer = 0;
    card.copy = (u16)(data_ov020_0228104c[player & 1].hand[index].player +
        data_ov020_0228104c[player & 1].hand[index].index * 2);
    return func_ov020_021efb00((Ov020Effect *)&card, (Ov020Effect *)other);
}
