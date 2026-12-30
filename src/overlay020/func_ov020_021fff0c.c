typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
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
} Unk_Card;

extern UnkState data_ov020_02280274;

extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern Unk_Card *Ov020_GetChosenListCard(void);
extern int func_ov020_021d46c0(int player, Unk_Card *card);
extern void Ov020_QueueDeckShuffle(int player);

int func_ov020_021fff0c(Ov020Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_CountListableCards(effect->player, effect->id, 0) != 0) {
            return 0x7e;
        }
        func_ov020_021b8a00(effect->player, 0x15);
        return 0;
    case 0x7e:
        func_ov020_021b9ef0(effect->player, 6, effect->id, 0);
        return 0x7d;
    case 0x7d:
        func_ov020_021d46c0(effect->player, Ov020_GetChosenListCard());
        return 0x7c;
    case 0x7c:
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
