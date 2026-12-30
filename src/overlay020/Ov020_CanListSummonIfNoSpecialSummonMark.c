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

extern int Ov020_CanSpecialSummon(int player);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CountListableCards(int player, int card, int filter);

int Ov020_CanListSummonIfNoSpecialSummonMark(Ov020Effect *effect) {
    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if ((func_ov020_021ca8b8(effect->player, effect->slot)->unk14 >> 17) & 1) {
        return 0;
    }
    return Ov020_CountListableCards(effect->player, effect->id, 0) > 0 ? 1 : 0;
}
