extern unsigned int Ov020_Random(unsigned int upperBound);
extern void func_ov020_02248210(int player, int slot, int *stats);

int func_ov020_022507fc(int player, unsigned int mask, int attackOrder, int defenceOrder) {
    int candidates[11];
    int stats[6];
    int bestValue = -1;
    int bestSlot = -1;
    int i, shift, j, temp, slot, value;
    int count = 0;

    shift = player << 4;
    for (i = 0; i <= 4; i++) {
        if (mask & (1 << shift)) {
            candidates[count] = i;
            count++;
        }
        shift++;
    }
    for (i = count - 1; i > 0; i--) {
        j = Ov020_Random(i + 1);
        temp = candidates[i];
        candidates[i] = candidates[j];
        candidates[j] = temp;
    }
    for (i = 0; i < count; i++) {
        slot = candidates[i];
        value = 0;
        func_ov020_02248210(player, slot, stats);
        if (attackOrder && defenceOrder) {
            value = stats[4] > stats[5] ? stats[4] : stats[5];
        } else if (attackOrder) {
            value = stats[4];
        } else if (defenceOrder) {
            value = stats[5];
        }
        if (bestValue < 0) {
            bestSlot = slot;
            bestValue = value;
        } else {
            int better = 0;

            if (attackOrder > 0 && value > bestValue) {
                better = 1;
            }
            if (attackOrder < 0 && value < bestValue) {
                better = 1;
            }
            if (defenceOrder > 0 && value > bestValue) {
                better = 1;
            }
            if (defenceOrder < 0 && value < bestValue) {
                better = 1;
            }
            if (better) {
                bestSlot = slot;
                if (attackOrder > 0) {
                    bestValue = value > bestValue ? value : bestValue;
                }
                if (attackOrder < 0) {
                    bestValue = value < bestValue ? value : bestValue;
                }
                if (defenceOrder > 0) {
                    bestValue = value > bestValue ? value : bestValue;
                }
                if (defenceOrder < 0) {
                    bestValue = value < bestValue ? value : bestValue;
                }
            }
        }
    }
    return bestSlot;
}
