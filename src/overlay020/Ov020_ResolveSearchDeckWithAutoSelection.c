typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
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
extern void func_ov020_021b9ef0(int player, int kind, int card, int filter);
extern void Ov020_SetChosenListIndex(int index);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern void func_ov020_021d46c0(int player, Ov020CardWord *card);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveSearchDeckWithAutoSelection(Ov020Effect *effect) {
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_CountListableCards(effect->player, effect->id, 0) != 0) {
            return 0x7f;
        }
        func_ov020_021b8a00(effect->player, 0x15);
        return 0;
    case 0x7f:
        if (effect->id == 0x139d) {
            func_ov020_021b9ef0(effect->player, 6, effect->id, 0);
        } else {
            Ov020_SetChosenListIndex(0);
        }
        return 0x7e;
    case 0x7e:
        func_ov020_021d46c0(effect->player, Ov020_GetChosenListCard());
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
