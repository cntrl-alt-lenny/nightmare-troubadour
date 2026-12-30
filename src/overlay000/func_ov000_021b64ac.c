typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Button {
    u32 active : 1;
    u32 unk0_1 : 1;
    u32 chosen : 1;
    u32 state : 4;
    u32 x : 9;
    u32 y : 9;
    u32 unk0_25 : 7;
    u8 width;
    u8 height;
    u8 pad6[2];
    u32 unk8 : 16;
    u32 held : 1;
    u32 cleared : 1;
    u32 unk8_18 : 14;
} Button;

extern void Touch_GetPoint(int *x, int *y);
extern u32 Touch_IsPressed(void);
extern u32 Touch_IsHeld(void);
extern u32 func_02006590(void);

void func_ov000_021b64ac(Button *button) {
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
        if (func_02006590()) {
            button->chosen = 1;
            button->state = 0;
        }
    } else {
        if (!Touch_IsHeld() || button->cleared) {
            button->state = 0;
            button->held = 0;
            button->cleared = 0;
        }
    }
}
