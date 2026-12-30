typedef unsigned int u32;
typedef struct Ov020Effect Ov020Effect;

extern u32 Ov020_MoveSlotsByEffect(Ov020Effect *effect, u32 mask, int kind, int flags);

u32 func_ov020_021d7510(Ov020Effect *effect, u32 mask) {
    return Ov020_MoveSlotsByEffect(effect, mask, 14, 0);
}
