#include "../game/ov020_view.h"

int func_ov020_022669a8(Ov020BoardView *board) {
    if (board->unk578 != 0) {
        return 1;
    }
    if (board->unk5A4 != 0) {
        return 1;
    }
    if (board->unk5CC != 0) {
        return 1;
    }
    if (board->unk5D0 == 4 && board->unk5D4 < 0x100) {
        return 1;
    }
    return Ov020_AreBoardCardsAnimating(&board->entries);
}
