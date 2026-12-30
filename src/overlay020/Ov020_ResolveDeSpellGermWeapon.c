typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4;
    u16 unk6;
    u16 targets[4];
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
    int unk4a4;
} UnkState;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

typedef struct {
    u8 pad0[0x1a6c];
    u16 unk1A6C[8];
} UnkDuel;

extern UnkState data_ov020_02280274;
extern Unk_02282a4c data_ov020_02282a4c;
extern UnkDuel data_ov020_0228104c;

extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_02238ce8(int player, int effectId, int value);
extern int func_ov020_021bdbe4(int copy);
extern void func_ov020_021dbd6c(int player, u16 card, int arg2, int arg3);
extern void func_ov020_02238da8(int player);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveDeSpellGermWeapon(Ov020Effect *effect) {
    int amount = effect->targets[2];
    int i;

    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        data_ov020_02280274.unk4a4 =
                Ov020_CountListableCards(1 - effect->player, effect->id, 0) < amount;
        func_ov020_02238ce8(1 - effect->player, effect->id, amount);
        return 0x7f;
    case 0x7f:
        for (i = 0; i < data_ov020_02282a4c.unk6c; i++) {
            func_ov020_021dbd6c(1 - effect->player,
                    func_ov020_021bdbe4(data_ov020_0228104c.unk1A6C[i + 1]), 0, 1);
        }
        return 0x7e;
    case 0x7e:
        if (data_ov020_02280274.unk4a4 != 0) {
            func_ov020_02238da8(effect->player);
        }
        return 0x7d;
    case 0x7d:
        Ov020_QueueDeckShuffle(1 - effect->player);
        return 0;
    }
    return 0;
}
