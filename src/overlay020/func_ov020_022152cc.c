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
} Ov020CardWord;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
} UnkState;

extern UnkState data_ov020_02280274;
extern int Ov020_RunCanActivateTest(Ov020Effect *effect, Ov020Effect *context);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern void func_ov020_021dbd6c(int player, u16 card, int arg2, int arg3);
extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);
extern void func_ov020_02238da8(int player);
extern void Ov020_QueueDeckShuffle(int player);

int func_ov020_022152cc(Ov020Effect *effect, Ov020Effect *previous) {
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (Ov020_RunCanActivateTest(effect, previous) == 0) {
            return 0;
        }
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            func_ov020_021b8a00(effect->player, 0xd);
            return 0x78;
        }
        func_ov020_021b9ef0(effect->player, 6, effect->id, 0);
        return 0x7f;
    case 0x7f:
        func_ov020_021dbd6c(effect->player, Ov020_GetChosenListCard()->id, 0, 0);
        return 0x7e;
    case 0x7e:
        Ov020_DealEffectDamage(effect, 1 - effect->player, 500);
        return 0x64;
    case 0x78:
        func_ov020_02238da8(1 - effect->player);
        return 0x64;
    case 0x64:
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
