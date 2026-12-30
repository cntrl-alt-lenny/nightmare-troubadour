#include "../game/main_shared.h"
#include "../game/scene2d.h"
#include "../game/sprite_cell.h"
#include "../game/ov001_shared.h"

extern void G2d_ApplyCellFrame(CellAnimation *sprite, int frame);
extern Sprite *func_0201be68(int engine, const SpriteCell *cell, const int *position, unsigned short affine, int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset, int paletteOffset, int mode, int mosaic);

void func_ov001_02276df0(int engine, CellAnimation *sprite, int firstFrame, int value, int x, unsigned int y, int width, int digits, int showZeros, int arg9, int arg10) {
    int pos[2];
    u16 frame;

    x += (width * (digits - 1)) << 12;
    if (value != 0) {
        while ((value | showZeros) != 0 && digits-- != 0) {
            frame = firstFrame + value % 10;
            value /= 10;
            pos[0] = x;
            pos[1] = y;
            G2d_ApplyCellFrame(sprite, frame);
            func_0201be68(engine, sprite->currentCell, pos, 0, 0, 0, 0, 1, arg9, arg10, 0, 0);
            x -= width << 12;
        }
    } else {
        while (digits-- != 0) {
            pos[0] = x;
            pos[1] = y;
            frame = firstFrame;
            G2d_ApplyCellFrame(sprite, frame);
            /* The original passes 2 here, not engine. */
            func_0201be68(2, sprite->currentCell, pos, 0, 0, 0, 0, 1, arg9, arg10, 0, 0);
            x -= width << 12;
            if (showZeros == 0) {
                return;
            }
        }
    }
}
