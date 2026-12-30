#include "../game/main_shared.h"
#include "../game/ov015_shared.h"

#include "../game/scene2d.h"
#include "../game/sprite_cell.h"
#include "../game/background_load.h"

extern Sprite *func_0201be68(int engine, const SpriteCell *cell, const int *position, unsigned short affine, int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset, int paletteOffset, int mode, int mosaic);
extern Sprite *func_0201a8a0(GraphicsLoadRequest *load, int index, int x, int y, int order);

void func_ov015_0227b3c8(int arg0, int x, int y) {
    /* A record symbol changes the loads of the table address here. */
    Ov015_0226b854 *text = Ov015_GetTextTable();
    CellAnimation *sprite = data_ov015_02281348.unk30;
    int position[2];

    CellAnimation_SetFrame(sprite, 7);
    position[0] = x << 12;
    position[1] = y << 12;
    func_0201be68(1, sprite->currentCell, position, 0, 0, 0, 0x11, 2, 0x80, 0, 0, 0);
    text->load.flags = (text->load.flags & ~0xc00) | 0x800;
    func_0201a8a0(&text->load, arg0, x + 4, y + 4, 0x11);
}
