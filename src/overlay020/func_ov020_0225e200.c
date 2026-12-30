typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    int active;
    int unk4;
    int label;
    int x;
    int y;
    int unk14;
    int unk18;
    int unk1c;
} DialogButton;

typedef struct {
    char pad0[0x24];
    u8 shown;
    char pad25[0x17];
    int top;
} Ov020Slider;

typedef struct {
    int unk0;
    int mode;
    char pad8[0x8];
    int unk10;
    int unk14;
    char pad18[0x4];
    int unk1c;
    char pad20[0x4];
    int unk24;
    char pad28[0x18];
    int unk40;
    char pad44[0xc];
    int unk50;
    char pad54[0x130];
    int unk184;
    DialogButton unk188[3];
    Ov020Slider unk1e8;
} Dialog;

typedef struct SoundEntry SoundEntry;

extern void Touch_GetPoint(int *x, int *y);
extern int func_ov020_0225ed84(Dialog *dialog);
extern int Ov020_HandleSliderTouch(Ov020Slider *slider);
extern void func_ov020_0225ed9c(void *dialog);
extern int func_ov020_021b9e2c(void);
extern u32 Touch_IsPressed(void);
extern void func_ov020_0225e61c(Dialog *dialog, int arg1);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);
extern void func_ov020_0225cc10(Point *out, Dialog *dialog, int index);
extern void func_ov020_0225f06c(void *dialog, int index);
extern int func_02006498(void);
extern int func_ov020_021b9e9c(void);
extern void func_ov020_0226282c(DialogButton *button);
extern int func_ov020_02262988(DialogButton *button, int x, int y);
extern int func_ov020_0225f738(Dialog *dialog, int index);
extern u32 Touch_IsHeld(void);
extern u32 func_02006590(void);

void func_ov020_0225e200(Dialog *dialog) {
    int x, y;
    Point first, point, last;
    int i, visibleCount;

    Touch_GetPoint(&x, &y);
    y -= func_ov020_0225ed84(dialog);
    if (Ov020_HandleSliderTouch(&dialog->unk1e8)) {
        int index = dialog->unk1e8.shown ? dialog->unk1e8.top : 0;
        if (dialog->unk24 != index) {
            dialog->unk24 = index;
            func_ov020_0225ed9c(dialog);
        }
        return;
    }
    visibleCount = func_ov020_021b9e2c() > 6 ? 6 : func_ov020_021b9e2c();
    if (y >= 24 && y < 40 && x >= 36 && x < 228) {
        int index = (x - 36) / 24;
        if (Touch_IsPressed()) {
            func_ov020_0225e61c(dialog, index);
            dialog->unk50 = 0;
            Sound_PlayEffect(0x3a, -1, 0, 1);
            return;
        }
    }
    func_ov020_0225cc10(&point, dialog, 0);
    first = point;
    if (y >= first.y - 16 && y < first.y + 16) {
        int touchX = x;

        if (touchX < first.x - 16) {
            if (dialog->unk24 > 0) {
                if (--dialog->unk40 <= -16) {
                    dialog->unk40 = -8;
                    func_ov020_0225f06c(dialog, dialog->unk24 - 1);
                    Sound_PlayEffect(0x38, -1, 0, 3);
                    dialog->unk50 = 0;
                }
            }
            return;
        }
        func_ov020_0225cc10(&last, dialog, visibleCount - 1);
        if (touchX < last.x + 16) {
            if ((touchX - (first.x - 20)) % 32 < 8) {
                dialog->unk14 = 1;
            } else {
                int index = dialog->unk24 + (touchX - (first.x - 16)) / 32;
                if (dialog->unk1c != index) {
                    func_ov020_0225f06c(dialog, index);
                    Sound_PlayEffect(0x38, -1, 0, 3);
                    dialog->unk50 = 0;
                } else if (func_02006498()) {
                    int limit = func_ov020_021b9e9c();
                    if (limit > 1) {
                        if (dialog->unk188[1].active) {
                            func_ov020_0226282c(&dialog->unk188[1]);
                        } else if (dialog->unk188[2].active) {
                            func_ov020_0226282c(&dialog->unk188[2]);
                        }
                    } else if (limit) {
                        func_ov020_0226282c(&dialog->unk188[0]);
                    }
                }
                dialog->unk1c = index;
            }
            dialog->unk40 = 0;
            return;
        }
        if (dialog->unk24 + 6 < func_ov020_021b9e2c()) {
            if (++dialog->unk40 >= 16) {
                dialog->unk40 = 8;
                func_ov020_0225f06c(dialog, dialog->unk24 + 6);
                Sound_PlayEffect(0x38, -1, 0, 3);
                dialog->unk50 = 0;
            }
        }
        return;
    }
    dialog->unk40 = 0;
    for (i = 0; i < dialog->unk184; i++) {
        if (func_ov020_02262988(&dialog->unk188[i], x, y)) {
            dialog->unk10 = i;
            dialog->unk50 = 1;
            if (func_ov020_0225f738(dialog, dialog->unk1c)) {
                if (Touch_IsHeld()) {
                    dialog->unk188[i].unk4 = 1;
                    return;
                }
                if (func_02006590()) {
                    func_ov020_0226282c(&dialog->unk188[i]);
                }
                return;
            }
        }
    }
}
