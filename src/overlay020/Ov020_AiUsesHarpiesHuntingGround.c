typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int Ov020_CountSpellsAndTraps(int a);
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);

int Ov020_AiUsesHarpiesHuntingGround(Ov020Effect *effect) {
    if (Ov020_CountSpellsAndTraps(1 - effect->player) != 0) {
        return Ov020_GetSlot(effect->player, 10)->unk0 == 0;
    }
    return 0;
}
