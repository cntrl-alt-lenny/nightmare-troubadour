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
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int Ov020_CountFittingSlotsOf(Ov020Effect *effect, int player);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021bfe00(int player, int slot, int cardId);

int Ov020_AiRepliesWithCollectedPower(Ov020Effect *effect) {
    int i;

    if (Ov020_CountFittingSlotsOf(effect, effect->player) == 0) {
        return 0;
    }
    for (i = 5; i < 10; i++) {
        if (func_ov020_021ca8b8(1 - effect->player, i)->unk0 != 0 &&
            func_ov020_021ca8b8(1 - effect->player, i)->unkC != 0) {
            if (func_ov020_021bfe00(1 - effect->player, i,
                                    func_ov020_021ca8b8(1 - effect->player, i)->unk0) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
