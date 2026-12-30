#include "../game/scene2d.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_view.h"

extern struct SoundEntry *func_0202d568(int sound, int slot, int value, int flags);

extern int func_ov020_022688e4(unsigned short *active);
extern void func_ov020_02229f38(int player, int slot, int index, int action);
extern void Ov020_SetCardTextView(int view);
extern void func_ov020_02268614(Ov020_022834ac *menu, int active);

void func_ov020_02268570(Ov020_022834ac *menu) {
    int isDraw = func_ov020_022688e4(&menu->active);
    Ov020BoardWord cursor;
    int action;

    cursor.raw = data_ov020_02280fe0.unk90.raw;
    action = isDraw ? 12 : 11;
    func_ov020_02229f38(cursor.location.player, cursor.location.area, cursor.location.index, action);
    if (data_ov020_022806e8.unkA4 != 0) {
        Ov020_SetCardTextView(0);
    }
    func_ov020_02268614(menu, 0);
    if (isDraw == 0) {
        func_0202d568(0x3a, -1, 0, 1);
    }
}
