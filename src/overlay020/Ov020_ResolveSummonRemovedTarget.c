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
    u16 targets[3];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Ov020CardWord;

typedef struct {
    char pad0[0x590];
    Ov020CardWord removed[0x8f];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern u32 Ov020_FindCard(u32 copy);
extern int func_ov020_021c5014(int player, int cardPlayer, int index);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);

int Ov020_ResolveSummonRemovedTarget(Ov020Effect *effect) {
    u32 location;
    int index;
    int area;
    int player;
    u16 cardIndex;

    if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
        return 0;
    }
    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (effect->choiceCount == 1) {
        location = Ov020_FindCard(effect->targets[0]);
        index = (location >> 16) & 0xffff;
        area = ((u16)location >> 8) & 0xff;
        player = location & 0xff;
        cardIndex = index;
        if (area == 15) {
            if (func_ov020_021c5014(effect->player, player, cardIndex) != 0) {
                func_ov020_022410f8(effect->player,
                        &data_ov020_0228104c[(u8)location & 1].removed[(u16)index], 1, 0);
            }
        }
    }
    return 0;
}
