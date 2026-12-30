#include "../game/ov020_dialog.h"
#include "../game/ov020_shared.h"

extern void Ov020_SetCardTextView(int view);
extern void func_ov020_02268380(Ov020_022834ac *menu, int active);

void func_ov020_0225fccc(Ov020Dialog *dialog) {
    int delay;

    dialog->unk38 = 1;
    delay = data_ov020_02280448.unkAC;
    if (delay < 16) {
        delay = 16;
    }
    data_ov020_02280448.unkAC = delay;
    if (data_ov020_02280448.unkA4 != 0) {
        Ov020_SetCardTextView(0);
    }
    func_ov020_02268380(&data_ov020_02280e28, 0);
}
