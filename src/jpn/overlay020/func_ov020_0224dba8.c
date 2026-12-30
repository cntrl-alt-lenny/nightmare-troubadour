#include "../game/ov020_core.h"
#include "../game/ov020_player.h"

extern unsigned int Ov020_Random(unsigned int upperBound);
extern int func_ov020_021be4c4(int player, int slot, int a);
extern int func_ov020_021bac78(int player, int slot, int sourceId);
extern int func_ov020_022426bc(int player, int slot, int excludeConditional);
extern int func_ov020_0224e3f8(int player, u32 mask, int unk2, int unk3);
extern int Ov020_AiPickRandomSlot(int player, unsigned int mask);

int func_ov020_0224dba8(int player, u32 mask, int limitTo1400) {
    int candidates[11];
    Ov020CardStats stats;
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
        if (player != func_ov020_021be4c4(player, slot, 1)) {
            return slot;
        }
    }
    for (i = 0; i < count; i++) {
        int slot = candidates[i];
        switch (Ov020_GetSlot(player, slot)->card.id) {
        case 0xfd6:
        case 0x11e4:
        case 0x14f3:
        case 0x163f:
            return slot;
        }
    }
    for (i = 0; i < count; i++) {
        int slot = candidates[i];
        if (func_ov020_021bac78(player, slot, 0x149d)) {
            return slot;
        }
        if (func_ov020_021bac78(player, slot, 0x1286)) {
            return slot;
        }
        if (func_ov020_021bac78(player, slot, 0x13f3)) {
            return slot;
        }
        if (func_ov020_021bac78(player, slot, 0x14b2)) {
            return slot;
        }
    }
    for (i = 0; i < count; i++) {
        int slot = candidates[i];
        if (func_ov020_022426bc(player, slot, 0)) {
            excluded |= 1 << (slot + baseShift);
        }
    }
    result = func_ov020_0224e3f8(player, mask ^ excluded, -1, -1);
    if (limitTo1400) {
        if (result >= 0) {
            Ov020_ComputeCardStats(player, result, &stats);
            if ((stats.attack > stats.defense ? stats.attack : stats.defense) <= 1400) {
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
