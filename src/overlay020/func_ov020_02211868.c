typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[4];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u8 pad0[0x414];
    UnkCard unk414[(0x7cc - 0x414) / 4];
} UnkPlayer;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

extern UnkState data_ov020_02280274;
extern UnkPlayer data_ov020_0228104c[];
extern int func_ov020_021bdd4c(int player, int idx);
extern void func_ov020_021d53cc(int player, int copy, int flag);
extern void Ov020_QueueDeckShuffle(int player);

int func_ov020_02211868(Ov020Effect *effect) {
    int index;

    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (effect->choiceCount != 0) {
            index = func_ov020_021bdd4c(effect->player, effect->targets[effect->choiceCount - 1]);
            if (index >= 0) {
                func_ov020_021d53cc(effect->player,
                        data_ov020_0228104c[effect->player & 1].unk414[index].player
                                + data_ov020_0228104c[effect->player & 1].unk414[index].index * 2, 1);
            }
            effect->choiceCount--;
            return 0x80;
        }
        return 0x7f;
    case 0x7f:
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
