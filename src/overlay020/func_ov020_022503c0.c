typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern unsigned int Ov020_Random(unsigned int upperBound);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_02244aa4(int player, int slot, int unk2);
extern int func_ov020_022507fc(int player, u32 mask, int unk2, int unk3);
extern int func_ov020_022504d4(int player, u32 mask);

int func_ov020_022503c0(int player, u32 mask, int unk2) {
    int candidates[11];
    int slot;
    int i;
    int shift;
    int count = 0;

    shift = player << 4;
    for (i = 0; i <= 10; i++) {
        if (mask & (1u << shift)) {
            candidates[count] = i;
            count++;
        }
        shift++;
    }
    for (i = count - 1; i > 0; i--) {
        int random = Ov020_Random(i + 1);
        int swap = candidates[i];
        candidates[i] = candidates[random];
        candidates[random] = swap;
    }
    for (i = 0; i < count; i++) {
        slot = candidates[i];
        if (func_ov020_021ca8b8(player, slot)->unkC != 0) {
            if (func_ov020_02244aa4(player, slot, unk2) != 0) {
                return slot;
            }
        }
    }
    slot = func_ov020_022507fc(player, mask, 1, 1);
    if (slot >= 0) {
        return slot;
    }
    return func_ov020_022504d4(player, mask);
}
