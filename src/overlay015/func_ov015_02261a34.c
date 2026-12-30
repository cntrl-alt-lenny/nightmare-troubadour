#include "game/main_shared.h"
#include "game/ov015_shared.h"
#include "game/scene2d.h"

extern Ov015Work data_ov015_0226a4a8;
extern int func_0201c010(void *arg0, void *arg1, Main_0201c010 *arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);

void func_ov015_02261a34(int x, int y, int frame) {
    CellAnimation *sprite = data_ov015_0226a4a8.unk30;
    Main_0201c010 position;

    CellAnimation_SetFrame(sprite, frame + 10);
    position.x = x << 12;
    position.y = y << 12;
    func_0201c010((void *)1, sprite->cell, &position, 0, 0, 0, 0x10, 0, 0x80, 0, 0, 0);
}
