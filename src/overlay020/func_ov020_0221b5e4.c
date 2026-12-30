typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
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
    Ov020CardWord unk414[(0x7cc - 0x414) / 4];
} UnkPlayer;

extern UnkPlayer gOv020_Duel[];
extern int data_ov020_02276770[];
extern int Ov020_FindLastInGraveByName(int player, int card);
extern void Ov020_QueueShowTargetCopy(int player, int area, int value);
extern void Ov020_AppendEffectChoice(Ov020Effect *effect, u16 value);

int func_ov020_0221b5e4(Ov020Effect *effect) {
    int i;

    for (i = 0; i < 3; i++) {
        int index = Ov020_FindLastInGraveByName(effect->player, data_ov020_02276770[i]);

        if (index >= 0) {
            Ov020CardWord *cards = gOv020_Duel[effect->player & 1].unk414;
            int value = cards[index].index * 2 + cards[index].player;

            Ov020_QueueShowTargetCopy(effect->player, 14, value);
            Ov020_AppendEffectChoice(effect, value);
        } else {
            return -1;
        }
    }
    return 1;
}
