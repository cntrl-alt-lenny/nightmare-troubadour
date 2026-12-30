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

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Ov020_CountFittingSlotsOf(Ov020Effect *effect, int player);

int Ov020_AiHasFlipTargetAfterPlacement(Ov020Effect *effect) {
    int targets;

    if (Ov020_GetSlot(effect->player, effect->slot)->unk14 >> 20 & 1) {
        return 0;
    }
    effect->category = 1;
    targets = Ov020_CountFittingSlotsOf(effect, 1 - effect->player);
    effect->category = 3;
    return targets != 0;
}
