typedef unsigned short u16;

typedef struct {
    char pad0[0x88];
    int unk88;
    char pad8c[8];
    int unk94;
} UnkOv022_02267e44;

typedef struct {
    char pad0[0x44];
    u16 unk44;
} Unk02094c60;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern Unk02094c60 data_02094c60;

extern unsigned int Touch_IsHeld(void);
extern int func_02006590(void);
extern void Touch_GetStartPoint(int *x, int *y);
extern void Touch_GetPoint(int *x, int *y);
extern void func_ov022_02261574(void);
extern void func_ov022_02261508(void);

void func_ov022_02261210(void) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
    int x, y, startY;

    scene->unk94 = 0;
    if (Touch_IsHeld() != 0 || func_02006590() != 0) {
        Touch_GetStartPoint(&x, &startY);
        Touch_GetPoint(&x, &y);
        if (startY >= 160) {
            return;
        }
        y -= 5 - scene->unk88;
        x -= 13;
        if (y < 107 || y >= 133) {
            return;
        }
        if (x >= 23 && x < 105) {
            scene->unk94 = 1;
            if (func_02006590() != 0) {
                func_ov022_02261574();
            }
        }
        if (x >= 127 && x < 209) {
            scene->unk94 = 2;
            if (func_02006590() != 0) {
                func_ov022_02261508();
            }
        }
    } else {
        if (data_02094c60.unk44 & 1) {
            scene->unk94 = 1;
            func_ov022_02261574();
        } else if (data_02094c60.unk44 & 2) {
            scene->unk94 = 2;
            func_ov022_02261508();
        }
    }
}
