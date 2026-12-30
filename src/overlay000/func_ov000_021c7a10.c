#include "game/main_shared.h"
#include "game/ov000_shared.h"
#include "game/scene2d.h"

extern int func_0201c010(int arg0, void *arg1, Main_0201c010 *arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);

void func_ov000_021c7a10(Ov000_021c7a10 *arg0, void *arg1, int x, int y, int arg4, int frame) {
    Main_0201c010 pos;

    pos.x = x << 12;
    pos.y = y << 12;
    CellAnimation_SetFrame(arg0->unk10, frame);
    func_0201c010((int)arg1, arg0->unk10->cell, &pos, 0, 0, 0, arg4 + 8, arg4, arg0->unk4, arg0->unk0 << 9, 0, 0);
}
