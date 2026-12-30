typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

typedef struct {
    char pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    char pad0[0x9b8];
    int unk9b8;
} Unk_0228204c;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Ov020CardWord;

extern Unk_0228204c data_ov020_0228204c;
extern UnkState data_ov020_02280274;
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern int func_ov020_021d4b3c(Ov020Effect *effect, int player, Ov020CardWord *card);

int Ov020_ResolveReturnOfTheDoomed(Ov020Effect *effect) {
    if (data_ov020_0228204c.unk9b8 != 5) {
        if (effect->effectNegated) {
            return 0;
        }
        Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1, 0);
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            return 0;
        }
        func_ov020_021b8a00(effect->player, 0x4d);
        return 0x7f;
    case 0x7f:
        func_ov020_021b9ef0(effect->player, 6, effect->id, 0);
        return 0x7e;
    case 0x7e:
        func_ov020_021d4b3c(effect, effect->player, Ov020_GetChosenListCard());
        return 0x78;
    default:
        return 0;
    }
}
