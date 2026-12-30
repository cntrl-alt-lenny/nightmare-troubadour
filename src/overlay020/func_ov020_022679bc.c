typedef struct {
    char pad0[0x588];
    int unk588[2];
} BoardMarkers;

void func_ov020_022679bc(BoardMarkers *board) {
    board->unk588[0] = board->unk588[1] = 0;
}
