#include "game/main_shared.h"
#include "game/ov021_shared.h"
#include "game/scene2d.h"

extern int func_0201c010(void *arg0, void *arg1, Main_0201c010 *arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);

void func_ov021_02261ebc(Ov021_02261ebc *arg0, void *arg1, int x, int y, int arg4, int arg5) {
    Main_0201c010 pos;

    pos.x = x << 12;
    pos.y = y << 12;
    func_0201c010(arg1, arg0->unk10[arg5]->cell, &pos, 0, 0, 0, arg4 + 8, arg4, arg0->unk4,
                  arg0->unk0 < 0 ? -arg0->unk0 << 5 : arg0->unk0 << 9, 0, 0);
}
