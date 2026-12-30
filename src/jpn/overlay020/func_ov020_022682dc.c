#include "../game/scene2d.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_view.h"

extern struct SoundEntry *func_0202d528(int sound, int slot, int value, int flags);

extern int func_ov020_02268650(unsigned short *active);
extern void func_ov020_02229cb0(int player, int slot, int index, int action);
extern void Ov020_SetCardTextView(int view);
extern void func_ov020_02268380(Ov020_022834ac *menu, int active);

void func_ov020_022682dc(Ov020_022834ac *menu) {
    int isDraw = func_ov020_02268650(&menu->active);
    Ov020BoardWord cursor;
    int action;

    cursor.raw = data_ov020_02280d40.unk90.raw;
    action = isDraw ? 12 : 11;
    func_ov020_02229cb0(cursor.location.player, cursor.location.area, cursor.location.index, action);
    if (data_ov020_02280448.unkA4 != 0) {
        Ov020_SetCardTextView(0);
    }
    func_ov020_02268380(menu, 0);
    if (isDraw == 0) {
        func_0202d528(0x3a, -1, 0, 1);
    }
}
