#include "game/ov020_dialog.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_list.h"
#include "game/ov020_shared.h"

extern char *DialogText_Get(int index);
extern int sprintf(char *dst, const char *fmt, ...);
extern void func_ov020_02260674(Ov020Dialog *dialog);
extern void func_ov020_02261c9c(Ov020Dialog *dialog);
extern int func_ov020_021b9e2c(void);
extern void func_ov020_02261088(Ov020Dialog *dialog, int rows);
extern void func_ov020_0225e61c(Ov020Dialog *dialog, int arg1);
extern void func_ov020_022629ec(Ov020DialogButton *button, int x, int y, int label, int tiles, int value);
extern int func_ov020_021b9e9c(void);
extern int func_ov020_0225ed84(Ov020Dialog *dialog);
extern void func_ov020_0226a7bc(Ov020_022834ac *menu, int index);

void func_ov020_02260380(Ov020Dialog *dialog, int kind) {
    char buffer[0x100];
    char *text;

    if (kind < 5) {
        text = DialogText_Get(0x246 + (kind - 1) * 2 +
                (gOv020_CardList.player == (gOv020_DuelInfo.localPlayer ^ 1)));
    } else if (kind == 5) {
        text = DialogText_Get(0x24f);
    } else if (kind >= 8 && kind <= 0x26) {
        sprintf(buffer, DialogText_Get(0x251), kind - 6);
        text = buffer;
    } else if (kind >= 0x29 && kind <= 0x47) {
        sprintf(buffer, DialogText_Get(0x252), kind - 0x27);
        text = buffer;
    } else {
        text = DialogText_Get(0x250);
    }
    func_ov020_02261258(dialog, -kind, text, 0);
    func_ov020_02260674(dialog);
    func_ov020_02261c9c(dialog);
    dialog->unk24 = 0;
    dialog->count = func_ov020_021b9e2c();
    dialog->cursor = 0;
    dialog->sort = 0;
    func_ov020_02261088(dialog, 0);
    func_ov020_0225e61c(dialog, 0);
    if (kind <= 5) {
        func_ov020_022629ec(&dialog->buttons[0], 13, 16, 11, 0xac40, 0);
        dialog->options = 1;
        dialog->selection = dialog->cancel = 0;
    } else if (func_ov020_021b9e9c() > 1) {
        func_ov020_022629ec(&dialog->buttons[1], 9, 16, 13, 0xa040, 0);
        func_ov020_022629ec(&dialog->buttons[2], 9, 16, 12, 0xac40, 0);
        func_ov020_022629ec(&dialog->buttons[0], 17, 16, 10, 0xb840, 0);
        dialog->buttons[2].active = 0;
        dialog->buttons[2].pressTicks = 0;
        dialog->options = 3;
        dialog->selection = 0;
    } else {
        func_ov020_022629ec(&dialog->buttons[0], 13, 16, 10, 0xac40, 0);
        dialog->options = 1;
        dialog->selection = 0;
    }
    if (func_ov020_021b9e2c() > 6) {
        int y;
        int count;

        if (dialog->slider.shown != 1) {
            dialog->slider.shown = 1;
            dialog->slider.grabOffset = -1;
        }
        y = func_ov020_0225ed84(dialog);
        dialog->slider.x = 28;
        dialog->slider.y = y + 104;
        dialog->slider.width = 22;
        dialog->slider.border = 25;
        dialog->slider.thumbSize = 28;
        dialog->slider.trackLength = 150;
        dialog->slider.pageSize = 6;
        dialog->slider.horizontal = 1;
        count = func_ov020_021b9e2c();
        dialog->slider.min = 0;
        dialog->slider.max = count - 6;
        dialog->slider.grabOffset = -1;
    }
    func_ov020_0226a7bc(&data_ov020_022834ac, 0);
}
