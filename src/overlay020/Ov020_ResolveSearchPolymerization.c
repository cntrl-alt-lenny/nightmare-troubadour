typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_Card;

typedef struct {
    u8 pad0[0x298];
    Unk_Card unk298[(0x7cc - 0x298) / 4];
} UnkPlayer;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
} UnkState;

extern UnkState data_ov020_02280274;
extern UnkPlayer data_ov020_0228104c[];
extern int func_ov020_021bfa10(int player, int cardId);
extern int func_ov020_021d46c0(int player, Unk_Card *card);
extern void func_ov020_021b8a00(int player, int text);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveSearchPolymerization(Ov020Effect *effect) {
    int index;

    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        index = func_ov020_021bfa10(effect->player, 0x12e5);
        if (index < 0 || !func_ov020_021d46c0(effect->player,
                &data_ov020_0228104c[effect->player & 1].unk298[index])) {
            func_ov020_021b8a00(effect->player, 0x15);
        }
        return 0x64;
    case 0x64:
        Ov020_QueueDeckShuffle(effect->player);
        return 1;
    }
    return 0;
}
