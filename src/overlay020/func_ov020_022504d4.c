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
extern u32 Card_GetIcon(int id);

int func_ov020_022504d4(int player, u32 mask) {
    int candidates[11];
    int i;
    int shift;
    int count = 0;

    shift = (player << 4) + 5;
    for (i = 5; i <= 10; i++) {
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
        int slot = candidates[i];
        if ((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1) {
            switch (Card_GetIcon(func_ov020_021ca8b8(player, slot)->unk0)) {
            case 2:
            case 3:
            case 4:
                return slot;
            }
        }
    }
    for (i = 0; i < count; i++) {
        int slot = candidates[i];
        if (func_ov020_021ca8b8(player, slot)->unkC != 0) {
            if (!((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1)) {
                return slot;
            }
        }
    }
    for (i = 0; i < count; i++) {
        int slot = candidates[i];
        if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
            if ((func_ov020_021ca8b8(player, slot)->unk14 >> 19) & 1) {
                return slot;
            }
        }
    }
    if (count <= 0) {
        return -1;
    }
    return candidates[Ov020_Random(count)];
}
