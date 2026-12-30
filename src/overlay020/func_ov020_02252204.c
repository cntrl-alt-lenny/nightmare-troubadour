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

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CountFittingSlotsOf(Ov020Effect *effect, int player);

int func_ov020_02252204(Ov020Effect *effect) {
    int targets;

    if (func_ov020_021ca8b8(effect->player, effect->slot)->unk14 >> 20 & 1) {
        return 0;
    }
    effect->category = 1;
    targets = Ov020_CountFittingSlotsOf(effect, 1 - effect->player);
    effect->category = 3;
    return targets != 0;
}
