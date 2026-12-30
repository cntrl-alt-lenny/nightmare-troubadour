#include "game/ov020_shared.h"

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021efeb0(Ov020Effect *effect, Ov020Effect *other);
extern int func_ov020_021efb00(Ov020Effect *effect, Ov020Effect *other);

int func_ov020_021f01f4(int player, int side, int slot, Ov020_021f0114 *other) {
    Ov020_021f0114 card = {0};
    int id;

    id = func_ov020_021ca8b8(side, slot)->id;
    if (id == 0) {
        return 0;
    }
    card.player = (u16)side;
    card.slot = (u16)slot;
    card.id = id;
    card.swapPlayer = (u16)(player != side);
    card.copy = (u16)(func_ov020_021ca8b8(side, slot)->player +
        func_ov020_021ca8b8(side, slot)->index * 2);
    if (func_ov020_021ca8b8(side, slot)->unkC != 0) {
        return func_ov020_021efeb0((Ov020Effect *)&card, (Ov020Effect *)other);
    }
    return func_ov020_021efb00((Ov020Effect *)&card, (Ov020Effect *)other);
}
