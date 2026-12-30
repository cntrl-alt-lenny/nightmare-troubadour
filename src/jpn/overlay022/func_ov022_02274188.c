#include "../game/main_shared.h"
#include "../game/sprite_cell.h"
#include "../game/ov022_shared.h"

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} Unk_10;

extern Sprite *func_0201be20(int engine, const SpriteCell *cell, const int *position, unsigned short affine, int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset, int paletteOffset, int mode, int mosaic);

void func_ov022_02274188(Ov022_02267e44Part2B40 *arg0, int engine, int x, int y, int arg4, int arg5)
{
    int pos[2];

    pos[0] = x << 12;
    pos[1] = y << 12;
    func_0201be20(engine, arg0->unk10[arg5]->currentCell, pos, 0, 0, 0, arg4 + 8, arg4, arg0->unk4, arg0->unk0 << 9, 0, 0);
}
