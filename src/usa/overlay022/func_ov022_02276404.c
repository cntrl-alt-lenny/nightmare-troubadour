#include "../game/sprite_cell.h"
#include "../game/ov022_shared.h"

typedef unsigned short u16;

typedef struct {
    int x;
    int y;
} Vec2;

extern void CellAnimation_SetFrame(CellAnimation *sprite, u16 frame);
extern Sprite *func_0201be68(int engine, const SpriteCell *cell, const int *position, unsigned short affine, int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset, int paletteOffset, int mode, int mosaic);

void func_ov022_02276404(Ov022_02267e44Part2B40 *arg0, int engine, int x, int y, int arg4, int frame) {
    int pos[2];

    pos[0] = x << 12;
    pos[1] = y << 12;
    CellAnimation_SetFrame(arg0->unk10[0], frame);
    func_0201be68(engine, arg0->unk10[0]->currentCell, pos, 0, 0, 0, arg4 + 8, arg4, arg0->unk4, arg0->unk0 << 9, 0, 0);
}
