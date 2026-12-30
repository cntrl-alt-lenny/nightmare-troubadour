typedef struct {
    char pad0[0x578];
} Ov020BoardEntries;

typedef struct {
    Ov020BoardEntries entries;
    int unk578;
    char pad57C[0x28];
    int unk5A4;
    char pad5A8[0x20];
    int linkCount;
    int linkTimer;
    int unk5D0;
    int unk5D4;
} Ov020BoardView;

extern int Ov020_AreBoardCardsAnimating(Ov020BoardEntries *board);

int func_ov020_02268fa8(Ov020BoardView *board) {
    if (board->unk578 != 0) {
        return 1;
    }
    if (board->unk5A4 != 0) {
        return 1;
    }
    if (board->linkTimer != 0) {
        return 1;
    }
    if (board->unk5D0 == 4 && board->unk5D4 < 0x100) {
        return 1;
    }
    return Ov020_AreBoardCardsAnimating(&board->entries);
}
