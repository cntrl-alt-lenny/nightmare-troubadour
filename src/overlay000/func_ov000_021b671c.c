typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 active : 1;
    u32 unk0_1 : 1;
    u32 dragging : 4;
    u32 x : 9;
    u32 y : 9;
    u32 width : 8;
    u8 height;
    u8 arrowHeight;
    u8 thumbHeight;
    u8 pad7;
    u16 value;
    u16 total;
    u32 page : 8;
    int grip : 9;
    u32 thumbY : 9;
    int action : 4;
    u32 unkC_30 : 2;
    int touched : 4;
    u32 repeat : 5;
} Ov000Curve;

extern int func_ov000_021b6c60(Ov000Curve *bar);
extern u32 Touch_IsHeld(void);
extern u32 func_02006590(void);
extern void Touch_GetPoint(int *x, int *y);
extern int func_ov000_021b6a78(Ov000Curve *bar, u32 x, u32 y);
extern u32 Touch_IsPressed(void);
extern void func_ov000_021b6b8c(Ov000Curve *bar);
extern void func_ov000_021b6b34(Ov000Curve *bar);
extern void func_ov000_021b6b54(Ov000Curve *bar);
extern void func_ov000_021b6ba0(Ov000Curve *bar);
extern u32 Ov000_FindScrollValue(Ov000Curve *bar);

void func_ov000_021b671c(Ov000Curve *bar) {
    int x, y;
    int part;
    u32 thumbY;

    if (!bar->active) {
        return;
    }
    bar->action = -1;
    bar->thumbY = func_ov000_021b6c60(bar);
    if (!Touch_IsHeld() && !func_02006590()) {
        return;
    }
    Touch_GetPoint(&x, &y);
    part = func_ov000_021b6a78(bar, x, y);

    switch (bar->dragging) {
    case 0:
        thumbY = func_ov000_021b6c60(bar);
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
                    func_ov000_021b6b8c(bar);
                    break;
                case 2:
                    func_ov000_021b6b34(bar);
                    break;
                case 3:
                    break;
                case 4:
                    func_ov000_021b6b54(bar);
                    break;
                case 5:
                    func_ov000_021b6ba0(bar);
                    break;
                }
            }
            if (bar->repeat < 16) {
                bar->repeat++;
            } else {
                bar->repeat = 13;
            }
        }
        bar->thumbY = func_ov000_021b6c60(bar);
        return;
    case 1:
        if (func_02006590()) {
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
