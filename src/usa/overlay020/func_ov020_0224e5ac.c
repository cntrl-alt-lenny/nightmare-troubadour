typedef int (*Ov020AiScore)(int player, int slot);

int func_ov020_0224e5ac(int player, unsigned int mask, Ov020AiScore scoreSlot) {
    int candidates[11];
    int count = 0;
    int bestSlot;
    int bestScore;
    int slot;
    int score;
    int i;

    for (i = 0; i <= 10; i++) {
        if (mask & (1 << (i + player * 16))) {
            candidates[count++] = i;
        }
    }
    bestSlot = -1;
    bestScore = 0;
    for (i = 0; i < count; i++) {
        slot = candidates[i];
        score = scoreSlot(player, slot);
        if (score > bestScore) {
            bestScore = score;
            bestSlot = slot;
        }
    }
    return bestSlot;
}
