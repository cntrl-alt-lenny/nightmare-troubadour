#include "game/main_shared.h"
#include "game/ov015_shared.h"

/* Declaring the table as a record changes the address loads for its members. */
extern u8 data_ov015_0226b854[];
#include "game/scene2d.h"
#include "game/sprite_cell.h"
#include "game/background_load.h"

extern Sprite *func_0201c010(int engine, const SpriteCell *cell, const int *position, unsigned short affine, int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset, int paletteOffset, int mode, int mosaic);
extern Sprite *func_0201aa54(GraphicsLoadRequest *load, int index, int x, int y, int order);

void func_ov015_022643b4(int arg0, int x, int y) {
    Ov015_0226b854 *text = (Ov015_0226b854 *)data_ov015_0226b854;
    CellAnimation *sprite = data_ov015_0226a4a8.unk30;
    int position[2];

    CellAnimation_SetFrame(sprite, 7);
    position[0] = x << 12;
    position[1] = y << 12;
    func_0201c010(1, sprite->currentCell, position, 0, 0, 0, 0x11, 2, 0x80, 0, 0, 0);
    text->load.flags = (text->load.flags & ~0xc00) | 0x800;
    func_0201aa54(&text->load, arg0, x + 4, y + 4, 0x11);
}
