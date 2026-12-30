typedef unsigned int u32;

typedef struct {
    char pad0[0xa0];
    int player;
    int count;
    int first;
    char padAC[0x10];
    u32 revealed[4];
} Ov020HandView;

extern void Ov020_RefreshHandView(Ov020HandView *hand, int index, int clearRevealed);

void func_ov020_02259e78(Ov020HandView *hand, int index) {
    int i;

    for (i = 0; i < 4; i++) {
        if (i == index / 32) {
            u32 mask = (1 << (index & 0x1f)) - 1;
            u32 word = hand->revealed[i];
            hand->revealed[i] = word & mask;
            hand->revealed[i] |= ~mask & (word >> 1);
        } else if (i > index / 32) {
            hand->revealed[i] >>= 1;
        }
    }
    hand->count--;
    Ov020_RefreshHandView(hand, hand->first, 0);
}
