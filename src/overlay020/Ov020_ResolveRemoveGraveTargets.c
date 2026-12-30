typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
    u16 targetCount : 3;
    u16 unk6_3 : 13;
    u16 targets[5];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
    int targetIndex;
} UnkState;

extern UnkState data_ov020_02280274;
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_021c9d34(int player);
extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern int Ov020_RemoveSlotFromPlay(Ov020Effect *effect, int player, int slot, int flags);
extern u32 Ov020_FindCard(u32 copy);
extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern void func_ov020_021d4874(int player, Ov020CardWord *card, int opposing);

int Ov020_ResolveRemoveGraveTargets(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int location;
    int fromField = Ov020_SlotHasEffect(effect->player, 11, 0x14a0);

    if (effect->effectNegated) {
        return 0;
    }
    if (func_ov020_021c9d34(effect->player) == 0) {
        return 0;
    }
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        data_ov020_02280274.targetIndex = 0;
    case 0x7f:
        if (data_ov020_02280274.targetIndex < effect->targetCount) {
            if (fromField != 0) {
                if (Ov020_IsTargetStillThere(effect, data_ov020_02280274.targetIndex, &location) != 0) {
                    Ov020_RemoveSlotFromPlay(effect, (u8)location, (u8)((u16)location >> 8), 0);
                }
            } else {
                u32 found = Ov020_FindCard(
                        effect->targets[effect->targetCount - 1 - data_ov020_02280274.targetIndex]);
                int area = ((u16)found >> 8) & 0xff;

                if ((u8)area == 14) {
                    Ov020CardWord *card = Ov020_GetCardWord((u8)found, (u8)area, (u16)(found >> 16));

                    func_ov020_021d4874(card->player, card, effect->player != card->player);
                }
            }
            data_ov020_02280274.targetIndex++;
            return 0x7f;
        }
        return 0;
    }
    return 0;
}
