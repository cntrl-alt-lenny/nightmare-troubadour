typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 5;
    u16 unk4_5 : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u8 pad0[0x4ac];
    int unk4ac;
} UnkState;

typedef struct {
    u8 pad0[0xa04];
    u32 unkA04;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Ov020_StartMarkOncePerTurn(Ov020Effect *effect, Ov020Effect *unusedPrevious);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int kind, int card, int filter);
extern UnkCard *func_ov020_021b9a04(int index);
extern void func_ov020_021d4874(int player, UnkCard *card, int opposing);

int Ov020_StartStrikeNinja(Ov020Effect *effect, Ov020Effect *previous) {
    int i;

    switch (data_ov020_02280274.unk4ac) {
    case 0:
        Ov020_QueueAddPlayerEffect(effect->player, 0x16b8, 1, effect->unk4_5);
        Ov020_StartMarkOncePerTurn(effect, previous);
        func_ov020_021b8a00(effect->player, 0x56);
        data_ov020_02280274.unk4ac++;
        return 0;
    case 1:
        func_ov020_021b9ef0(effect->player, 8, effect->id, 0);
        data_ov020_02280274.unk4ac++;
        return 0;
    case 2:
        for (i = 0; i < data_ov020_0228204c.unkA04; i++) {
            func_ov020_021d4874(effect->player, func_ov020_021b9a04(i + 1), 0);
        }
        return 1;
    }
    return 1;
}
