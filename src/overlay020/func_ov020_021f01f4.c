typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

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
} Ov020Effect;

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

int func_ov020_021f01f4(int player, int side, int slot, Ov020Effect *other) {
    Ov020Effect card = {0};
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
        return func_ov020_021efeb0(&card, other);
    }
    return func_ov020_021efb00(&card, other);
}
