#include "game/ov020_card_word.h"

typedef struct {
    u16 command;
    u16 a;
    u16 b;
    u16 c;
    u8 pad8[0x80c - 0x8];
    int active;
    int step;
} UnkCommandQueue;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 1;
    u32 unk0_15 : 7;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWordView;

typedef struct {
    Ov020CardWordView card;
    int unk4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

typedef union {
    struct {
        u16 player : 1;
        u16 area : 5;
        u16 index : 8;
        u16 faceUp : 1;
        u16 battlePosition : 1;
    };
    u16 raw;
} Ov020CardLocation;

extern UnkCommandQueue gOv020_CommandQueue;
extern int Ov020_GetRawCardIdAt(int player, int slot, int index);
extern void func_ov020_021be508(int player, int slot, Ov020CardWord *card, int value, int active);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021be388(int player, int slot, Ov020CardWord *card, int active);
extern int func_ov020_021be5ec(int player);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

void func_ov020_021cb1e0(void) {
    int player = (gOv020_CommandQueue.command & 0x8000) ? 1 : 0;
    int area = gOv020_CommandQueue.a & 0xff;
    int offset = (gOv020_CommandQueue.a >> 8) & 0xff;
    int cardId = gOv020_CommandQueue.b;
    int flags = gOv020_CommandQueue.c;
    Ov020CardLocation packed;

    packed.player = (u16)player;
    packed.area = (u16)area;
    packed.index = (u16)offset;
    packed.faceUp = (u16)(flags % 10);
    packed.battlePosition = (u16)(flags / 10);
    if (Ov020_GetRawCardIdAt(player, area, offset) != 0) {
        ((Ov020CardWordView *)Ov020_GetCardWord(player, area, offset))->id = cardId;
    } else {
        Ov020CardWordView slot = {0};

        slot.id = cardId;
        slot.player = player;
        slot.unk0_14 = 1;
        if (area < 5) {
            func_ov020_021be508(player, area, (Ov020CardWord *)&slot, packed.battlePosition, packed.faceUp);
            func_ov020_021ca8b8(player, area)->unk14 &= ~0x100000;
        } else if (area <= 10) {
            func_ov020_021be388(player, area, (Ov020CardWord *)&slot, packed.faceUp);
            func_ov020_021ca8b8(player, area)->unk14 &= ~0x80000;
        }
        ((Ov020CardWordView *)Ov020_GetCardWord(player, area, 0))->index = func_ov020_021be5ec(player);
    }
    Ov020_StartScreenCommand(0x1c, packed.raw, cardId, 0);
    gOv020_CommandQueue.active = 0;
}
