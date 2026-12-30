typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 unk4_2 : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u8 pad0[0x10];
    UnkCard cards[1];
} Ov020CardList;

extern UnkState data_ov020_02280274;
extern Ov020CardList gOv020_CardList;
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_021b8a00(int player, int text);
extern void Ov020_QueueDeckShuffle(int player);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_021dadcc(int player);
extern void Ov020_QueueWait(int threshold);

int Ov020_ResolveDrillBug(Ov020Effect *effect) {
    if (effect->unk4_2) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            func_ov020_021b8a00(effect->player, 13);
            return 0;
        }
        Ov020_QueueDeckShuffle(effect->player);
        Ov020_QueueCommand((effect->player ? 0x8000 : 0) | 0x55, 13,
                gOv020_CardList.cards[0].player + gOv020_CardList.cards[0].index * 2, 0);
        return 0x7f;
    case 0x7f:
        func_ov020_021dadcc(effect->player);
        Ov020_QueueWait(30);
        func_ov020_021dadcc(effect->player);
        return 0;
    }
    return 0;
}
