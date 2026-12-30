struct SoundEntry;

typedef struct {
    char pad0[0x5d0];
    int unk5d0;
    char pad5d4[0xc];
    int unk5e0;
    int unk5e4;
} BoardView;

extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

void func_ov020_0226762c(BoardView *board, int target, int targetSlot) {
    board->unk5d0 = 4;
    board->unk5e0 = target;
    board->unk5e4 = targetSlot;
    Sound_PlayEffect(0x30, -1, 0, 1);
}
