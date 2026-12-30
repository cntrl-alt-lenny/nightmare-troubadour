typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Ov020CardWord;

typedef struct {
    char pad0[0x4a0];
    int unk4a0;
} UnkState;

extern UnkState data_ov020_02280274;
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern int func_ov020_021b9e3c(void);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern int func_ov020_021d46c0(int player, Ov020CardWord *card);
extern int func_ov020_021d4b3c(Ov020Effect *effect, int player, Ov020CardWord *card);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveEmblemOfDragonDestroyer(Ov020Effect *effect) {
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            func_ov020_021b8a00(effect->player, 0x15);
            return 0;
        }
        func_ov020_021b8a00(effect->player, 0x37);
        return 0x7e;
    case 0x7e:
        func_ov020_021b9ef0(effect->player, 6, effect->id, 0);
        return 0x7d;
    case 0x7d:
        switch (func_ov020_021b9e3c()) {
        case 0xd:
            func_ov020_021d46c0(effect->player, Ov020_GetChosenListCard());
            break;
        case 0xe:
            func_ov020_021d4b3c(effect, effect->player, Ov020_GetChosenListCard());
            break;
        }
        return 0x7c;
    case 0x7c:
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
