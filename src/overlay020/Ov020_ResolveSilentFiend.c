typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[4];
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
    Ov020CardWord grave[95];
    u8 pad590[0x7cc - 0x590];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];

extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern u32 Ov020_FindCard(u32 copy);
extern int func_ov020_021c5168(int player, int gravePlayer, int graveIndex);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);

int Ov020_ResolveSilentFiend(Ov020Effect *effect) {
    if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
        return 0;
    }
    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (effect->choiceCount == 1) {
        u32 location = Ov020_FindCard(effect->targets[0]);
        u16 low = location;
        u8 area = low >> 8;
        u8 gravePlayer = location;
        u16 graveIndex = location >> 16;

        if (area == 0xe && func_ov020_021c5168(effect->player, gravePlayer, graveIndex) != 0) {
            func_ov020_02241118(effect->player, &data_ov020_0228104c[gravePlayer & 1].grave[graveIndex],
                    1, 1, (effect->id << 16) | 0x20);
            return 0x7f;
        }
    }
    return 0;
}
