typedef unsigned char u8;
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
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
    u32 pad9B4;
    int unk9B8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov020_CountFittingSlots(Ov020Effect *effect);

int Ov020_CanActivateStandbyTributeForTwoTargets(Ov020Effect *effect) {
    if (effect->player != data_ov020_0228204c.unk9B0) {
        return 0;
    }
    if (data_ov020_0228204c.unk9B8 != 1) {
        return 0;
    }
    if (func_ov020_021ca8b8(effect->player, effect->slot)->unkC == 0) {
        return 0;
    }
    if (Ov020_CanTribute(effect->player, effect->player, effect->slot) == 0) {
        return 0;
    }
    return Ov020_CountFittingSlots(effect) >= 2 ? 2 : 0;
}
