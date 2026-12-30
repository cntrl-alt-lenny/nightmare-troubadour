#include "../game/ov020_board.h"

typedef struct Ov020Board Ov020Board;
typedef struct Ov020BoardMarkers Ov020BoardMarkers;
typedef struct Ov020BoardView Ov020BoardView;

extern void Ov020_PrepareCardRotations(void);
extern void func_ov020_02265058(Ov020BoardMarkers *self);
extern void func_ov020_022648b0(void *board);
extern void func_ov020_02263d8c(Ov020Board *board);
extern void func_ov020_02264638(Ov020Board *board);
extern void func_ov020_02264178(Ov020BoardView *board);
extern void func_ov020_02263ac4(Ov020Board *board);
extern void func_ov020_022639c8(Ov020BoardEntries *entries);
extern void func_ov020_022633b4(Ov020BoardMarkers *self);

void func_ov020_02264990(void *board) {
    Ov020_PrepareCardRotations();
    func_ov020_02265058(board);
    func_ov020_022648b0(board);
    func_ov020_02263d8c(board);
    func_ov020_02264638(board);
    func_ov020_02264178(board);
    func_ov020_02263ac4(board);
    func_ov020_022639c8(board);
    func_ov020_022633b4(board);
}
