typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x44];
    u16 unk44;
} Unk02094c60;

extern Unk02094c60 data_02094c60;

extern u32 Touch_IsHeld(void);
extern u32 func_02006590(void);
extern void Touch_GetStartPoint(int *x, int *y);
extern void Touch_GetPoint(int *x, int *y);
extern void func_ov022_02261630(void);

int func_ov022_0226145c(void) {
    int isPressed = 0;
    int x, y, startY;

    if (Touch_IsHeld() != 0 || func_02006590() != 0) {
        Touch_GetStartPoint(&x, &startY);
        Touch_GetPoint(&x, &y);
        if (startY >= 0xa0 && y >= 0xa0 && x >= 0x58 && x < 0xd8) {
            isPressed = 1;
            if (func_02006590() != 0) {
                func_ov022_02261630();
            }
        }
    } else if (data_02094c60.unk44 & 0x800) {
        isPressed = 1;
        func_ov022_02261630();
    }
    return isPressed;
}
