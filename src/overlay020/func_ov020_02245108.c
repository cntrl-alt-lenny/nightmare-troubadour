typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 13;
    u32 unk0_13 : 19;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_0224839c(int player, int slot, int *stats);
extern void func_ov020_02248210(int player, int slot, int *stats);

int func_ov020_02245108(int viewer, int player, int exclude, int useAttack, int useDefence) {
    int stats[6];
    int bestSlot;
    int score;
    int i;
    int bestScore;

    bestSlot = -1;
    bestScore = -1;
    for (i = 0; i < 5; i++) {
        if (i != exclude && func_ov020_021ca8b8(player, i)->unk0_0 != 0) {
            score = 0;
            if (viewer == player) {
                func_ov020_0224839c(player, i, stats);
            } else {
                func_ov020_02248210(player, i, stats);
            }
            if (useAttack != 0) {
                score = stats[4];
                if (score < 0) {
                    score = 0;
                }
            }
            if (useDefence != 0) {
                if (score <= stats[5]) {
                    score = stats[5];
                }
            }
            if (score > bestScore) {
                bestSlot = i;
                bestScore = score;
            }
        }
    }
    return bestSlot;
}
