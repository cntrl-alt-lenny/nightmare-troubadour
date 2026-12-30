typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4;
    u16 unk6;
    u16 targets[5];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_Card;

typedef struct {
    u8 pad0[0x158];
    Unk_Card hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
} UnkState;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
    u16 unk6e;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern UnkPlayer data_ov020_0228104c[];
extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_02238ce8(int player, int effectId, int value);
extern int func_ov020_021bdc34(int player, int copy);
extern void func_ov020_021d4d9c(int player, void *card, int a);
extern void func_ov020_021dbd6c(int player, u16 card, int arg2, int arg3);
extern void Ov020_QueueDeckShuffle(int player);
extern void Ov020_QueueSetHandOpen(int player, int open);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_02238da8(int player);

int Ov020_ResolveAbyssalDesignator(Ov020Effect *effect) {
    u16 declared = (u8)effect->targets[0] | ((u8)effect->targets[1] << 8);
    int handIndex;

    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (Ov020_CountListableCards(1 - effect->player, effect->id, declared) == 0) {
            return 0x78;
        }
        func_ov020_02238ce8(1 - effect->player, effect->id, declared);
        return 0x7f;
    case 0x7f:
        handIndex = func_ov020_021bdc34(1 - effect->player, data_ov020_02282a4c.unk6e);
        if (handIndex >= 0) {
            func_ov020_021d4d9c(1 - effect->player,
                    &data_ov020_0228104c[(1 - effect->player) & 1].hand[handIndex], 1);
        } else {
            func_ov020_021dbd6c(1 - effect->player, data_ov020_02282a4c.unk6c, 0, 1);
        }
        Ov020_QueueDeckShuffle(1 - effect->player);
        return 0;
    case 0x78:
        Ov020_QueueSetHandOpen(1 - effect->player, 1);
        func_ov020_021b8a00(effect->player, 0xd);
        return 0x77;
    case 0x77:
        func_ov020_02238da8(effect->player);
        return 0x76;
    case 0x76:
        Ov020_QueueSetHandOpen(1 - effect->player, 0);
        return 0;
    }
    return 0;
}
