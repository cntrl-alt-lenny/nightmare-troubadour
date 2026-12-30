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
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 18;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_AiCompareBoards(int player);

int func_ov020_022531a8(Ov020Effect *effect) {
    int score;
    int useCard;

    if (effect->slot >= 10) {
        return 0;
    }
    if (Ov020_AiCompareBoards(effect->player) > 0) {
        return 0;
    }
    func_ov020_021ca8b8(effect->player, effect->slot)->unkC = 1;
    score = Ov020_AiCompareBoards(effect->player);
    func_ov020_021ca8b8(effect->player, effect->slot)->unkC = 0;
    useCard = 0;
    if (score > 0) {
        useCard = 1;
    }
    return useCard;
}
