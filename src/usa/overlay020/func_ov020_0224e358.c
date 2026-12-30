#include "../game/ov020_player.h"

extern unsigned int Ov020_Random(unsigned int upperBound);
extern u32 Card_GetIcon(int id);

int func_ov020_0224e358(int player, u32 mask) {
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
        if ((Ov020_GetSlot(player, slot)->flags >> 1) & 1) {
            switch (Card_GetIcon(Ov020_GetSlot(player, slot)->card.id)) {
            case 2:
            case 3:
            case 4:
                return slot;
            }
        }
    }
    for (i = 0; i < count; i++) {
        int slot = candidates[i];
        if (Ov020_GetSlot(player, slot)->faceUp != 0) {
            if (!((Ov020_GetSlot(player, slot)->flags >> 1) & 1)) {
                return slot;
            }
        }
    }
    for (i = 0; i < count; i++) {
        int slot = candidates[i];
        if (Ov020_GetSlot(player, slot)->faceUp == 0) {
            if ((Ov020_GetSlot(player, slot)->flags >> 19) & 1) {
                return slot;
            }
        }
    }
    if (count <= 0) {
        return -1;
    }
    return candidates[Ov020_Random(count)];
}
