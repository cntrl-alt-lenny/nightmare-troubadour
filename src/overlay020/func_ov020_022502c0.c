typedef unsigned int u32;

extern unsigned int Ov020_Random(unsigned int upperBound);
extern int func_ov020_02244aa4(int player, int slot, int excludeConditional);
extern int func_ov020_022507fc(int player, u32 mask, int unk2, int unk3);
extern int Ov020_AiPickRandomSlot(int player, unsigned int mask);

int func_ov020_022502c0(int player, unsigned int mask) {
    int candidates[11];
    unsigned int rejected = 0;
    int count = 0;
    int i;
    int slot;
    int result;

    for (i = 0; i <= 10; i++) {
        if (mask & (1 << (i + player * 16))) {
            candidates[count++] = i;
        }
    }
    for (i = count - 1; i > 0; i--) {
        int other = Ov020_Random(i + 1);
        int temp = candidates[i];
        candidates[i] = candidates[other];
        candidates[other] = temp;
    }
    for (i = 0; i < count; i++) {
        slot = candidates[i];
        if (func_ov020_02244aa4(player, slot, 0)) {
            rejected |= 1 << (slot + player * 16);
        }
    }
    result = func_ov020_022507fc(player, mask ^ rejected, -1, -1);
    if (result >= 0) {
        return result;
    }
    return Ov020_AiPickRandomSlot(player, mask);
}
