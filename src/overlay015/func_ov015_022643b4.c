#include "game/main_shared.h"
#include "game/ov015_shared.h"
#include "game/scene2d.h"

typedef struct {
    u8 pad0[0x14];
    u16 unk14_0 : 10;
    u16 unk14_10 : 2;
    u16 unk14_12 : 4;
} Unk0226b854;

extern Ov015Work data_ov015_0226a4a8;
extern u8 data_ov015_0226b854[];
extern int func_0201c010(void *arg0, void *arg1, Main_0201c010 *arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);
extern int func_0201aa54(Unk0226b854 *self, int arg1, int x, int y, int arg4);

void func_ov015_022643b4(int arg0, int x, int y) {
    Unk0226b854 *text = (Unk0226b854 *)data_ov015_0226b854;
    CellAnimation *sprite = data_ov015_0226a4a8.unk30;
    Main_0201c010 position;

    CellAnimation_SetFrame(sprite, 7);
    position.x = x << 12;
    position.y = y << 12;
    func_0201c010((void *)1, sprite->cell, &position, 0, 0, 0, 0x11, 2, 0x80, 0, 0, 0);
    text->unk14_10 = 2;
    func_0201aa54(text, arg0, x + 4, y + 4, 0x11);
}
