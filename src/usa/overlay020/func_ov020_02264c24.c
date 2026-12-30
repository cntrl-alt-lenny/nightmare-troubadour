#include "../game/ov020_board.h"

typedef struct Ov020Board Ov020Board;
typedef struct Ov020BoardMarkers Ov020BoardMarkers;
typedef struct Ov020BoardView Ov020BoardView;

extern void Ov020_PrepareCardRotations(void);
extern void func_ov020_022652ec(Ov020BoardMarkers *self);
extern void func_ov020_02264b44(void *board);
extern void func_ov020_02264020(Ov020Board *board);
extern void func_ov020_022648cc(Ov020Board *board);
extern void func_ov020_0226440c(Ov020BoardView *board);
extern void func_ov020_02263d58(Ov020Board *board);
extern void func_ov020_02263c5c(Ov020BoardEntries *entries);
extern void func_ov020_02263648(Ov020BoardMarkers *self);

void func_ov020_02264c24(void *board) {
    Ov020_PrepareCardRotations();
    func_ov020_022652ec(board);
    func_ov020_02264b44(board);
    func_ov020_02264020(board);
    func_ov020_022648cc(board);
    func_ov020_0226440c(board);
    func_ov020_02263d58(board);
    func_ov020_02263c5c(board);
    func_ov020_02263648(board);
}
