#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u32 unk8[4];
} Ov020EffectView;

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
extern int func_ov020_021efb00(Ov020Effect *effect, Ov020Effect *other);

int func_ov020_021ef124(int player, int slot, int id) {
    Ov020EffectView card = {0};

    card.id = id;
    card.player = (u16)player;
    card.slot = (u16)slot;
    card.copy = (u16)(func_ov020_021ca8b8(player, slot)->player +
        func_ov020_021ca8b8(player, slot)->index * 2);
    card.event = 0;
    return func_ov020_021efb00((Ov020Effect *)&card, 0);
}
