typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 copy : 8;
    u32 player : 1;
    u32 unk0_9 : 4;
    u32 position : 1;
    u32 unk0_14 : 18;
} UnkEvent;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
    u8 pad6[0x14 - 6];
    UnkEvent unk14;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern u32 Ov020_FindCard(u32 copy);
extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);

int Ov020_ResolveTimeMachine(Ov020Effect *effect) {
    UnkEvent *event;
    int packed;
    int player, area, index;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZones(effect->player) != 0 && Ov020_CanSpecialSummon(effect->player) != 0) {
        event = &effect->unk14;
        packed = Ov020_FindCard(event->copy);
        player = (u8)packed;
        area = (u8)((u16)packed >> 8);
        index = (u16)((u32)packed >> 16);
        if (area == 0xe) {
            func_ov020_02241118(event->player, Ov020_GetCardWord(player, area, index), 1, event->position, 0x20);
        }
    }
    return 0;
}
