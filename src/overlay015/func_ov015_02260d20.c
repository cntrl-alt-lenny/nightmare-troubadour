typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x14];
} Ov000Item;

typedef struct {
    u8 pad0[0xeb0];
    Ov000Item unkEB0[4];
    Ov000Item unkF00;
    u8 padF14[0x1450 - 0xf14];
    int unk1450;
    int unk1454;
    u8 pad1458[0x14ac - 0x1458];
    u32 unk14AC_0 : 4;
    u32 unk14AC_4 : 8;
    u32 unk14AC_12 : 20;
} Ov015Work;

typedef struct {
    u8 pad0[0x42];
    u16 unk42;
} Unk02094c60;

extern Ov015Work data_ov015_0226a4a8;
extern int data_ov015_0226b8f0;
extern int data_ov015_0226b8f4;
extern u8 data_ov015_0226b970[4];
extern int data_ov015_0226b8e8;
extern int data_ov015_0226b8ec;
extern int data_ov015_0226a4a0;
extern Unk02094c60 data_02094c60;
extern const short gSinCosTable[];

extern void Touch_GetPoint(int *x, int *y);
extern unsigned int Touch_IsHeld(void);
extern int func_ov015_02261298(int keys, int speed, int *dx, int *dy);
extern void func_ov015_0226171c(int value);
extern int func_ov015_0226174c(void);
extern int func_ov000_021b6420(Ov000Item *item);
extern void func_ov015_02264848(int x, int y, int width, int height);
extern int func_ov015_02261abc(void);

void func_ov015_02260d20(int arg0) {
    Ov015Work *work = &data_ov015_0226a4a8;
    int *speedX;
    int *speedY;
    int *scrollX;
    int *scrollY;
    u8 *arrows;
    int x;
    int y;
    int i;
    u32 j;
    int angle;

    Touch_GetPoint(&x, &y);
    scrollX = &data_ov015_0226b8f0;
    scrollY = &data_ov015_0226b8f4;
    arrows = data_ov015_0226b970;
    for (i = 0; i < 4; i++) {
        arrows[i] = 0;
    }
    speedX = &data_ov015_0226b8e8;
    speedY = &data_ov015_0226b8ec;
    if (arg0 == 0) {
        if (Touch_IsHeld()) {
            if (x < 24) {
                *speedX = -((3 - x * 3 / 24) << 12);
            } else if (x > 232) {
                *speedX = (3 - (256 - x) * 3 / 24) << 12;
            } else {
                *speedX = 0;
            }
            if (y < 24) {
                *speedY = -((3 - y * 3 / 24) << 12);
            } else if (y > 168) {
                *speedY = (3 - (192 - y) * 3 / 24) << 12;
            } else {
                *speedY = 0;
            }
        } else {
            *speedX = 0;
            *speedY = 0;
        }
        if (!Touch_IsHeld()) {
            angle = work->unk14AC_4;
            if (func_ov015_02261298(data_02094c60.unk42,
                                    (((0x1000 - gSinCosTable[((angle * 64 + 0x4000) >> 4) * 2]) * 0x2000) >> 12) + 0x2000,
                                    speedX, speedY)) {
                angle += 4;
                if (angle > 0xff) {
                    angle = 0xff;
                }
                work->unk14AC_4 = angle;
                func_ov015_0226171c(1);
            } else {
                work->unk14AC_4 = 0;
            }
        }
        if (!func_ov015_0226174c() && (data_02094c60.unk42 & 0x300)) {
            data_ov015_0226a4a0 = 1;
        } else {
            for (j = 0; j < 4; j++) {
                if (func_ov000_021b6420(&work->unkEB0[j])) {
                    data_ov015_0226a4a0 = 1;
                }
            }
            if (func_ov000_021b6420(&work->unkF00)) {
                data_ov015_0226a4a0 = 1;
            }
        }
    }
    if (*speedX > 0) {
        arrows[2] = 1;
    } else if (*speedX < 0) {
        arrows[3] = 1;
    }
    if (*speedY > 0) {
        arrows[1] = 1;
    } else if (*speedY < 0) {
        arrows[0] = 1;
    }
    if (data_ov015_0226a4a0 == 0) {
        *scrollX += *speedX;
        *scrollY += *speedY;
    }
    if (*scrollX >= 0x100000) {
        arrows[2] = 2;
        *scrollX = 0x100000;
    }
    if (*scrollX <= 0) {
        arrows[3] = 2;
        *scrollX = 0;
    }
    if (*scrollY >= 0x140000) {
        arrows[1] = 2;
        *scrollY = 0x140000;
    }
    if (*scrollY <= 0) {
        arrows[0] = 2;
        *scrollY = 0;
    }
    func_ov015_02264848(*scrollX, *scrollY, 0x100000, 0x140000);
    if (!Touch_IsHeld()) {
        return;
    }
    if (!func_ov015_02261abc()) {
        return;
    }
    if (arg0 != 0) {
        return;
    }
    work->unk1450 = (x << 12) + *scrollX;
    work->unk1454 = (y << 12) + *scrollY;
}
