#include "../game/main_shared.h"
#include "../game/ov021_shared.h"
#include "../game/sprite_cell.h"

extern Sprite *func_0201be68(int engine, const SpriteCell *cell, const int *position, unsigned short affine, int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset, int paletteOffset, int mode, int mosaic);

void func_ov021_02278ed8(Ov021_02262028 *arg0, int engine, int x, int y, int arg4, int arg5) {
    int pos[2];

    pos[0] = x << 12;
    pos[1] = y << 12;
    func_0201be68(engine, arg0->unk10[arg5]->currentCell, pos, 0, 0, 0, arg4 + 8, arg4, arg0->unk4, arg0->unk0 < 0 ? -arg0->unk0 << 5 : arg0->unk0 << 9, 0, 0);
}
