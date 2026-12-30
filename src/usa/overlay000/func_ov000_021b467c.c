#include "../game/ov000_curve.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u32 Touch_IsHeld(void);
extern u32 func_020064b8(void);
extern void Touch_GetPoint(int *x, int *y);
extern u32 Touch_IsPressed(void);
extern u32 Ov000_FindScrollValue(Ov000Curve *bar);

void func_ov000_021b467c(Ov000Curve *bar) {
    int x, y;
    int part;
    u32 thumbY;

    if (!bar->active) {
        return;
    }
    bar->action = -1;
    bar->thumbY = func_ov000_021b4bc0(bar);
    if (!Touch_IsHeld() && !func_020064b8()) {
        return;
    }
    Touch_GetPoint(&x, &y);
    part = func_ov000_021b49d8(bar, x, y);

    switch (bar->dragging) {
    case 0:
        thumbY = func_ov000_021b4bc0(bar);
        if (Touch_IsPressed()) {
            bar->action = part;
            bar->touched = bar->action;
            bar->repeat = 0;
            if (bar->action == 3) {
                bar->dragging = 1;
                bar->grip = thumbY - y;
            }
        }
        if (bar->touched == part) {
            if (Touch_IsHeld()) {
                bar->action = part;
            }
            if (!(bar->repeat & 0xf)) {
                switch (bar->action) {
                case 0:
                    break;
                case 1:
                    func_ov000_021b4aec(bar);
                    break;
                case 2:
                    func_ov000_021b4a94(bar);
                    break;
                case 3:
                    break;
                case 4:
                    func_ov000_021b4ab4(bar);
                    break;
                case 5:
                    func_ov000_021b4b00(bar);
                    break;
                }
            }
            if (bar->repeat < 16) {
                bar->repeat++;
            } else {
                bar->repeat = 13;
            }
        }
        bar->thumbY = func_ov000_021b4bc0(bar);
        return;
    case 1:
        if (func_020064b8()) {
            bar->dragging = 0;
        } else {
            if ((u32)y < bar->y + bar->arrowHeight - bar->grip) {
                bar->thumbY = bar->y + bar->arrowHeight;
            } else if ((u32)y > bar->y + bar->height - bar->arrowHeight - bar->thumbHeight
                    - bar->grip) {
                bar->thumbY = bar->y + bar->height - bar->arrowHeight - bar->thumbHeight;
            } else {
                bar->thumbY = y + bar->grip;
            }
        }
        bar->value = Ov000_FindScrollValue(bar);
        bar->action = 3;
        return;
    }
}
