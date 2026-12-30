typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u16 unk4_0 : 1;
    u16 activationNegated : 1;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[6];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x414];
    Ov020CardWord grave[(0x7cc - 0x414) / 4];
} UnkPlayer;

extern int func_ov020_021bdd4c(int player, int idx);
extern int func_ov020_021d48dc(Ov020Effect *effect, int player, Ov020CardWord *card);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern UnkPlayer data_ov020_0228104c[];

int Ov020_ResolveGraverobber(Ov020Effect *effect) {
    int graveIndex;
    Ov020CardWord *grave;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->choiceCount == 1) {
        graveIndex = func_ov020_021bdd4c(1 - effect->player, effect->targets[0]);
        if (graveIndex >= 0) {
            grave = data_ov020_0228104c[(1 - effect->player) & 1].grave;
            func_ov020_021d48dc(effect, 1 - effect->player, &grave[graveIndex]);
            Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1,
                                       (u16)(grave[graveIndex].player + (grave[graveIndex].index << 1)));
        }
    }
    return 0;
}
