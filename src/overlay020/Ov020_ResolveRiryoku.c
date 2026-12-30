typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern int Ov020_GetSlotAttack(int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_TryAddSlotEffect(Ov020Effect *effect, int player, int slot, u16 keyOrSource, u16 kindAndParameter, u16 value);

int Ov020_ResolveRiryoku(Ov020Effect *effect) {
    int first, second;
    int firstPlayer, firstSlot, secondPlayer, secondSlot, half;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &first) != 0
            && Ov020_IsTargetStillThere(effect, 1, &second) != 0) {
        firstPlayer = first & 0xff;
        firstSlot = ((u16)first >> 8) & 0xff;
        secondPlayer = second & 0xff;
        secondSlot = ((u16)second >> 8) & 0xff;
        half = (Ov020_GetSlotAttack(firstPlayer, firstSlot) + 1) >> 1;
        if (func_ov020_021ca8b8(firstPlayer, firstSlot)->unkC == 0) {
            return 0;
        }
        if (func_ov020_021ca8b8(secondPlayer, secondSlot)->unkC == 0) {
            return 0;
        }
        half = half / 10 * 2;
        Ov020_TryAddSlotEffect(effect, firstPlayer, firstSlot, effect->id, 2, half);
        Ov020_TryAddSlotEffect(effect, secondPlayer, secondSlot, effect->id, 2, half + 1);
    }
    return 0;
}
