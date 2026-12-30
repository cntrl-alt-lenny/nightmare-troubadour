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
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 targetCount : 3;
    u16 unk6_3 : 13;
    u16 targets[4];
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

typedef struct {
    u8 pad0[0x4b0];
    int unk4b0;
    int unk4b4;
} UnkState;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern Unk_02282a4c data_ov020_02282a4c;
extern UnkPlayer data_ov020_0228104c[];
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_02238d08(int player, int card, int filter);
extern int func_ov020_021bdd4c(int player, int idx);
extern void func_ov020_021d45b4(int player, int area, int value);

int Ov020_ChooseGraveTargetsForBothPlayers(Ov020Effect *effect) {
    int player = effect->player ^ data_ov020_02280274.unk4b4;

    switch (data_ov020_02280274.unk4b0) {
    case 0:
        effect->targetCount = effect->unk4_13 = 0;
        data_ov020_02280274.unk4b4 = 0;
        data_ov020_02280274.unk4b0++;
        return 0;
    case 1:
        if (Ov020_CountFreeMonsterZones(player) && Ov020_CanSpecialSummon(player) &&
                Ov020_CountListableCards(player, effect->id, effect->copy)) {
            func_ov020_02238d08(player, effect->id, effect->copy);
            data_ov020_02280274.unk4b0++;
        } else {
            data_ov020_02282a4c.unk6c = 0;
            data_ov020_02280274.unk4b0 += 2;
        }
        return 0;
    case 2: {
        int index = func_ov020_021bdd4c(player, data_ov020_02282a4c.unk6c);
        Ov020CardWord *cards = data_ov020_0228104c[player & 1].unk414;

        func_ov020_021d45b4(cards[index].player, 14, cards[index].index * 2 + cards[index].player);
        data_ov020_02280274.unk4b0++;
        return 0;
    }
    case 3:
        effect->targets[player] = data_ov020_02282a4c.unk6c;
        effect->targetCount = 2;
        if (++data_ov020_02280274.unk4b4 >= 2) {
            data_ov020_02280274.unk4b0++;
        } else {
            data_ov020_02280274.unk4b0 = 1;
        }
        return 0;
    default:
        return 1;
    }
}
