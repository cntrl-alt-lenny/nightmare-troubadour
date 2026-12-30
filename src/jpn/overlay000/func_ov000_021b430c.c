#include "../game/ov000_core.h"

typedef unsigned char u8;
typedef unsigned int u32;

extern void Touch_GetPoint(int *x, int *y);
extern u32 Touch_IsPressed(void);
extern u32 Touch_IsHeld(void);
extern u32 func_02006488(void);

void func_ov000_021b430c(Ov000Button *button) {
    int x, y;
    int hit = 0;
    int height;

    if (!button->active) {
        return;
    }
    Touch_GetPoint(&x, &y);
    height = button->height;
    if (!height) {
        int radius = (u32)button->width >> 1;
        int dy = y - (button->y + radius);
        int dx = x - (button->x + radius);

        if (dx * dx + dy * dy < radius * radius) {
            hit = 1;
        }
    } else {
        if ((u32)x > button->x && (u32)x < button->x + button->width && (u32)y > button->y
            && (u32)y < button->y + height) {
            hit = 1;
        }
    }
    if (hit) {
        if (Touch_IsPressed()) {
            button->held = 1;
        }
        if (!button->held) {
            return;
        }
        if (Touch_IsHeld()) {
            button->state = 1;
            return;
        }
        if (func_02006488()) {
            button->chosen = 1;
            button->state = 0;
        }
    } else {
        if (!Touch_IsHeld() || button->released) {
            button->state = 0;
            button->held = 0;
            button->released = 0;
        }
    }
}
