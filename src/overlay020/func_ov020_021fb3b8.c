typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 2;
    u16 unk4_2 : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

typedef struct {
    u32 raw;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

extern UnkState data_ov020_02280274;
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern void func_ov020_021d46c0(int player, Ov020CardWord *card);
extern void func_ov020_02238da8(int player);
extern void Ov020_QueueDeckShuffle(int player);

int func_ov020_021fb3b8(Ov020Effect *effect) {
    if (effect->unk4_2) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            func_ov020_021b8a00(effect->player, 0x15);
            return 0x78;
        }
        func_ov020_021b8a00(effect->player, 0x16);
        return 0x7f;
    case 0x7f:
        func_ov020_021b9ef0(effect->player, 6, effect->id, 0);
        return 0x7e;
    case 0x7e:
        func_ov020_021d46c0(effect->player, Ov020_GetChosenListCard());
        return 0x64;
    case 0x78:
        func_ov020_02238da8(1 - effect->player);
        return 0x64;
    case 0x64:
        Ov020_QueueDeckShuffle(effect->player);
        return 1;
    }
    return 0;
}
