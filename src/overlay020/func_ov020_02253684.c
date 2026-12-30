typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u32 unk4[5];
} Ov020Effect;

typedef struct {
    u32 card;
    int (*function)(Ov020Effect *effect, Ov020Effect *previous);
} CardFunctionEntry;

typedef struct {
    int lifePoints;
    u8 pad4[0x7c8];
} UnkPlayer;

typedef struct {
    u8 pad0[0x10];
    int choice;
    u8 pad14[0x4c];
} Ov020AiState;

extern UnkPlayer data_ov020_0228104c[];
extern const CardFunctionEntry gOv020_AiCardRules[0x8b];
extern Ov020AiState data_ov020_0227f858;
extern u32 Card_GetType(int id);
extern int Ov020_CountInGraveByExactId(int side, u32 id);
extern int func_ov020_021efb00(Ov020Effect *effect, Ov020Effect *other);

int func_ov020_02253684(Ov020Effect *effect) {
    Ov020Effect copy = *effect;
    int i = 0;

    if (data_ov020_0228104c[effect->player & 1].lifePoints <= 2000) {
        return 0;
    }
    for (; gOv020_AiCardRules[i].card != 0x1379; i++) {
        copy.id = gOv020_AiCardRules[i].card;
        if (Card_GetType(copy.id) == 0x16 &&
            Ov020_CountInGraveByExactId(1 - effect->player, copy.id) != 0 &&
            gOv020_AiCardRules[i].function(&copy, 0) != 0 &&
            func_ov020_021efb00(&copy, 0) != 0) {
            data_ov020_0227f858.choice = copy.id;
            return 1;
        }
    }
    return 0;
}
