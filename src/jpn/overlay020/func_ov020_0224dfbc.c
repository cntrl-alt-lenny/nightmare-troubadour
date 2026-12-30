#include "../game/ov020_player.h"

extern unsigned int Ov020_Random(unsigned int upperBound);
extern int func_ov020_022426bc(int player, int slot, int unk2);
extern int func_ov020_0224e3f8(int player, u32 mask, int unk2, int unk3);
extern int func_ov020_0224e0d0(int player, u32 mask);

int func_ov020_0224dfbc(int player, u32 mask, int unk2) {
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
        if (Ov020_GetSlot(player, slot)->faceUp != 0) {
            if (func_ov020_022426bc(player, slot, unk2) != 0) {
                return slot;
            }
        }
    }
    slot = func_ov020_0224e3f8(player, mask, 1, 1);
    if (slot >= 0) {
        return slot;
    }
    return func_ov020_0224e0d0(player, mask);
}
