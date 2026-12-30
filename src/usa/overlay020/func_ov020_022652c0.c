#include "../game/scene2d.h"

extern struct SoundEntry *func_0202d568(int sound, int slot, int value, int flags);

typedef struct {
    char pad0[0x5d0];
    int unk5d0;
    char pad5d4[0xc];
    int unk5e0;
    int unk5e4;
} BoardView;

void func_ov020_022652c0(BoardView *board, int target, int targetSlot) {
    board->unk5d0 = 4;
    board->unk5e0 = target;
    board->unk5e4 = targetSlot;
    func_0202d568(0x30, -1, 0, 1);
}
