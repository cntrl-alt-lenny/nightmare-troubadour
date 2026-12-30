typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0;
    char unk4;
    char pad5;
    char unk6[0x11];
    char unk17;
    char pad18[0x10];
} ListRow;

typedef struct {
    char pad0[0xa];
    u16 unka;
} ScrollBar;

typedef struct {
    char pad0[0x50];
    int unk50;
    char pad54[0x1c];
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    char pad80[8];
    int unk88;
    int unk8c;
    char pad90[8];
    int unk98;
    ListRow unk9c[4];
    ListRow unk13c[4];
    ScrollBar unk1dc;
} UnkOv022_02267e44;

typedef struct {
    char pad0[0x44];
    u16 unk44;
    u16 unk46;
} Unk02094c60;

struct SoundEntry;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern Unk02094c60 data_02094c60;

extern int func_ov022_02261044(int index, ListRow *row);
extern void func_ov000_021b671c(void *list);
extern int func_ov000_021b6bc8(void *list);
extern unsigned int Touch_IsHeld(void);
extern int func_02006590(void);
extern void Touch_GetStartPoint(int *x, int *y);
extern void Touch_GetPoint(int *x, int *y);
extern void func_ov022_02260f14(int index);
extern void func_ov000_021b6bc0(void *list, int value);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int func_ov022_0226145c(void);
extern int func_ov022_02261378(void);
extern void func_ov022_0226170c(int arg0, int arg1);

void func_ov022_022609c8(void) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
    int button = 2;
    int isReturn = 0;
    int i;
    int x;
    int y;
    int startX;
    int startY;

    scene->unk8c = -1;
    if (scene->unk70 >= 0x100) {
        return;
    }
    scene->unk78 = 0;
    scene->unk88 = scene->unk88 < 0 ? 0 : scene->unk88;
    for (i = scene->unk7c; i < 32; i++) {
        if (func_ov022_02261044(i, 0)) {
            scene->unk7c = scene->unk7c > i + 1 ? scene->unk7c : i + 1;
            scene->unk1dc.unka = scene->unk7c * 8;
        }
    }
    if (scene->unk7c >= 3) {
        scene->unk98 = 8;
    }
    for (i = 0; i < 4; i++) {
        int index = i + scene->unk88 / 64;

        func_ov022_02261044(index, &scene->unk9c[index % 4]);
    }
    if (scene->unk70 == 0) {
        func_ov000_021b671c(&scene->unk1dc);
        scene->unk88 = func_ov000_021b6bc8(&scene->unk1dc) * 8;
        if (Touch_IsHeld() || func_02006590()) {
            Touch_GetStartPoint(&startX, &startY);
            Touch_GetPoint(&x, &y);
            if (startX >= 0 && startX < 0xec && y < 0xa0 && startY < 0xa0) {
                int listY = scene->unk88 + y;
                int row = listY / 64;
                int rowY = listY % 64;
                int slot;

                if (rowY < 4 || rowY >= 60) {
                    scene->unk50 = 1;
                }
                scene->unk74 = row;
                slot = row % 4;
                if (scene->unk13c[slot].unk0 == 1 || scene->unk13c[slot].unk0 >= 0xfa0) {
                    scene->unk8c = slot;
                    if (func_02006590()) {
                        func_ov022_02260f14(row);
                    }
                }
            }
        } else if (data_02094c60.unk44 & 1) {
            if (scene->unk74 * 64 >= scene->unk88 &&
                scene->unk74 * 64 + 64 <= scene->unk88 + 0xa0 &&
                func_ov022_02261044(scene->unk74, 0)) {
                scene->unk8c = scene->unk74 % 4;
                if (scene->unk13c[scene->unk74 % 4].unk0 == 1 ||
                    scene->unk13c[scene->unk74 % 4].unk0 >= 0xfa0) {
                    func_ov022_02260f14(scene->unk74);
                }
            }
        } else {
            int count = 0;
            int last = 0;

            for (i = 0; i < scene->unk7c; i++) {
                if (func_ov022_02261044(i, 0)) {
                    last = i;
                    count++;
                }
            }
            if (count == 0) {
                scene->unk50 = 1;
            }
            if (count == 1) {
                scene->unk74 = last;
            } else if (data_02094c60.unk46 & 0x40) {
                int index;

                for (index = scene->unk74 - 1; index >= 0; index--) {
                    if (func_ov022_02261044(index, 0)) {
                        scene->unk74 = index;
                        if (scene->unk74 * 64 < scene->unk88) {
                            scene->unk88 = scene->unk74 * 64;
                        } else if (scene->unk74 * 64 + 64 > scene->unk88 + 0xa0) {
                            scene->unk88 = scene->unk74 * 64 - 0x60;
                        }
                        func_ov000_021b6bc0(&scene->unk1dc, scene->unk88 / 8);
                        Sound_PlayEffect(0x38, -1, 0, 1);
                        break;
                    }
                }
            } else if (data_02094c60.unk46 & 0x80) {
                int index;

                for (index = scene->unk74 + 1; index < scene->unk7c; index++) {
                    if (func_ov022_02261044(index, 0)) {
                        scene->unk74 = index;
                        if (scene->unk74 * 64 < scene->unk88) {
                            scene->unk88 = scene->unk74 * 64;
                        } else if (scene->unk74 * 64 + 64 > scene->unk88 + 0xa0) {
                            scene->unk88 = scene->unk74 * 64 - 0x60;
                        }
                        func_ov000_021b6bc0(&scene->unk1dc, scene->unk88 / 8);
                        Sound_PlayEffect(0x38, -1, 0, 1);
                        break;
                    }
                }
            }
        }
        button = func_ov022_0226145c();
        isReturn = func_ov022_02261378();
    }
    func_ov022_0226170c(button + 3, isReturn);
}
