#include "game/ov020_board.h"

typedef struct Ov020Board Ov020Board;
typedef struct Ov020BoardMarkers Ov020BoardMarkers;
typedef struct Ov020BoardView Ov020BoardView;

extern void Ov020_PrepareCardRotations(void);
extern void func_ov020_02267658(Ov020BoardMarkers *self);
extern void func_ov020_02266eb0(void *board);
extern void func_ov020_0226638c(Ov020Board *board);
extern void func_ov020_02266c38(Ov020Board *board);
extern void func_ov020_02266778(Ov020BoardView *board);
extern void func_ov020_022660c4(Ov020Board *board);
extern void func_ov020_02265fc8(Ov020BoardEntries *entries);
extern void func_ov020_022659b4(Ov020BoardMarkers *self);

void func_ov020_02266f90(void *board) {
    Ov020_PrepareCardRotations();
    func_ov020_02267658(board);
    func_ov020_02266eb0(board);
    func_ov020_0226638c(board);
    func_ov020_02266c38(board);
    func_ov020_02266778(board);
    func_ov020_022660c4(board);
    func_ov020_02265fc8(board);
    func_ov020_022659b4(board);
}
