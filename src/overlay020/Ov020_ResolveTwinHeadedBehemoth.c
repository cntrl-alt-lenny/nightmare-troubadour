typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x414];
    Ov020CardWord unk414[0xee];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];

extern int Ov020_CanActivateReviveUnmarkedSelf(Ov020Effect *effect, Ov020Effect *context);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int func_ov020_021bdd4c(int player, int idx);
extern int func_ov020_021c5168(int player, int gravePlayer, int graveIndex);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);

int Ov020_ResolveTwinHeadedBehemoth(Ov020Effect *effect, Ov020Effect *context) {
    int graveIndex;

    if (Ov020_CanActivateReviveUnmarkedSelf(effect, context) == 0) {
        return 0;
    }
    Ov020_QueueAddPlayerEffect(effect->player, effect->id, 5, 0);
    graveIndex = func_ov020_021bdd4c(effect->player, effect->copy);
    if (graveIndex >= 0 && func_ov020_021c5168(effect->player, effect->player, graveIndex) != 0) {
        func_ov020_022410f8(effect->player, &data_ov020_0228104c[effect->player & 1].unk414[graveIndex], 1, 1);
    }
    return 0;
}
