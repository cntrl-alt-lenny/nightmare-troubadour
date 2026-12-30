typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern unsigned int Ov020_Random(unsigned int upperBound);
extern int func_ov020_021c06bc(int player, int slot, int a);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021bce70(int player, int slot, int sourceId);
extern int func_ov020_02244aa4(int player, int slot, int excludeConditional);
extern int func_ov020_022507fc(int player, u32 mask, int unk2, int unk3);
extern void func_ov020_021c73f0(int player, int slot, int *stats);
extern int Ov020_AiPickRandomSlot(int player, unsigned int mask);

int func_ov020_0224ffac(int player, u32 mask, int limitTo1400) {
    int candidates[11];
    int stats[7];
    u32 excluded = 0;
    int baseShift = player << 4;
    int i, shift, result;
    int count = 0;

    i = 0;
    shift = baseShift;
    for (; i <= 10; i++) {
        if (mask & (1 << shift)) {
            candidates[count] = i;
            count++;
        }
        shift++;
    }
    for (i = count - 1; i > 0; i--) {
        int j = Ov020_Random(i + 1);
        int swap = candidates[i];
        candidates[i] = candidates[j];
        candidates[j] = swap;
    }
    for (i = 0; i < count; i++) {
        int slot = candidates[i];
        if (player != func_ov020_021c06bc(player, slot, 1)) {
            return slot;
        }
    }
    for (i = 0; i < count; i++) {
        int slot = candidates[i];
        switch (func_ov020_021ca8b8(player, slot)->unk0) {
        case 0xfd6:
        case 0x11e4:
        case 0x14f3:
        case 0x163f:
            return slot;
        }
    }
    for (i = 0; i < count; i++) {
        int slot = candidates[i];
        if (func_ov020_021bce70(player, slot, 0x149d)) {
            return slot;
        }
        if (func_ov020_021bce70(player, slot, 0x1286)) {
            return slot;
        }
        if (func_ov020_021bce70(player, slot, 0x13f3)) {
            return slot;
        }
        if (func_ov020_021bce70(player, slot, 0x14b2)) {
            return slot;
        }
    }
    for (i = 0; i < count; i++) {
        int slot = candidates[i];
        if (func_ov020_02244aa4(player, slot, 0)) {
            excluded |= 1 << (slot + baseShift);
        }
    }
    result = func_ov020_022507fc(player, mask ^ excluded, -1, -1);
    if (limitTo1400) {
        if (result >= 0) {
            func_ov020_021c73f0(player, result, stats);
            if ((stats[4] > stats[5] ? stats[4] : stats[5]) <= 1400) {
                return result;
            }
        }
        return -1;
    }
    if (result < 0) {
        result = Ov020_AiPickRandomSlot(player, mask);
    }
    return result;
}
