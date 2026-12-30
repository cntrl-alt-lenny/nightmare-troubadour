typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4;
    u16 unk6;
    u16 targets[3];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Unk_Card;

typedef struct {
    char pad0[0x298];
    Unk_Card deck[0x14d];
} UnkPlayer;

typedef struct {
    char pad0[0x4a0];
    int unk4a0;
} UnkState;

extern UnkState data_ov020_02280274;
extern UnkPlayer data_ov020_0228104c[];
extern void func_ov020_021dadcc(int player);
extern void func_ov020_021d4550(int player);
extern int Card_HasSameName(int first, int second);
extern int func_ov020_021d46c0(int player, Unk_Card *card);
extern void Ov020_SendDeckTopToGrave(int player, int count, int opposingEffect);

int Ov020_ResolveArchfiendsOath(Ov020Effect *effect) {
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        func_ov020_021dadcc(effect->player);
        func_ov020_021d4550(effect->player);
        if (Card_HasSameName(data_ov020_0228104c[effect->player & 1].deck[0].id,
                effect->targets[0]) != 0) {
            func_ov020_021d46c0(effect->player, &data_ov020_0228104c[effect->player & 1].deck[0]);
        } else {
            Ov020_SendDeckTopToGrave(effect->player, 1, 0);
        }
        return 0;
    }
    return 0;
}
