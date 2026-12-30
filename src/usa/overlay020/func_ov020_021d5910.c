typedef unsigned int u32;
typedef struct Ov020Effect Ov020Effect;

extern u32 Ov020_MoveSlotsByEffect(Ov020Effect *effect, u32 mask, int kind, int flags);

int func_ov020_021d5910(Ov020Effect *effect, int player, int slot) {
    int bit = slot + (player << 4);
    u32 mask = 1u << bit;
    return (Ov020_MoveSlotsByEffect(effect, mask, 14, 10) & mask) ? 1 : 0;
}
