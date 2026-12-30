typedef unsigned char u8;

typedef struct DialogButton {
    int active;
    int unk4;
    int label;
    int x;
    int y;
    int tiles;
    int unk18;
    int unk1c;
} DialogButton;

typedef struct {
    char pad0[0x10];
    int unk10;
    char pad14[4];
    int unk18;
    char pad1c[4];
    int unk20;
    int unk24;
    char pad28[0x28];
    int unk50;
    int unk54;
    char pad58[0x12c];
    int unk184;
    DialogButton buttons[3];
    char pad1e8[4];
    int unk1ec;
    int unk1f0;
    char pad1f4[0x10];
    int unk204;
    char pad208[4];
    u8 unk20c;
    char pad20d[3];
    int unk210;
    int unk214;
    int unk218;
    int unk21c;
    u8 unk220;
    char pad221[7];
    int unk228;
    int unk22c;
    int unk230;
} Ov020Dialog;

typedef struct {
    int unk0;
    int localPlayer;
} Ov020DuelInfo;

typedef struct {
    int player;
} Ov020CardList;

typedef struct {
    char pad0[0x2c];
    int actions[5];
    int unk40[5];
    int unk54[5];
    int unk68;
    int unk6c;
    int unk70;
} Ov020ActionMenu;

extern Ov020DuelInfo gOv020_DuelInfo;
extern Ov020CardList gOv020_CardList;
extern Ov020ActionMenu data_ov020_022834ac;

extern char *DialogText_Get(int index);
extern int sprintf(char *dst, const char *fmt, ...);
extern void func_ov020_02261258(void *dialog, int mode, const char *text, int arg3);
extern void func_ov020_02260674(Ov020Dialog *dialog);
extern void func_ov020_02261c9c(Ov020Dialog *dialog);
extern int func_ov020_021b9e2c(void);
extern void func_ov020_02261088(Ov020Dialog *dialog, int rows);
extern void func_ov020_0225e61c(Ov020Dialog *dialog, int arg1);
extern void func_ov020_022629ec(DialogButton *button, int x, int y, int label, int tiles, int value);
extern int func_ov020_021b9e9c(void);
extern int func_ov020_0225ed84(Ov020Dialog *dialog);
extern void func_ov020_0226a7bc(Ov020ActionMenu *menu, int index);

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
    dialog->unk20 = func_ov020_021b9e2c();
    dialog->unk50 = 0;
    dialog->unk54 = 0;
    func_ov020_02261088(dialog, 0);
    func_ov020_0225e61c(dialog, 0);
    if (kind <= 5) {
        func_ov020_022629ec(&dialog->buttons[0], 13, 16, 11, 0xac40, 0);
        dialog->unk184 = 1;
        dialog->unk10 = dialog->unk18 = 0;
    } else if (func_ov020_021b9e9c() > 1) {
        func_ov020_022629ec(&dialog->buttons[1], 9, 16, 13, 0xa040, 0);
        func_ov020_022629ec(&dialog->buttons[2], 9, 16, 12, 0xac40, 0);
        func_ov020_022629ec(&dialog->buttons[0], 17, 16, 10, 0xb840, 0);
        dialog->buttons[2].active = 0;
        dialog->buttons[2].unk18 = 0;
        dialog->unk184 = 3;
        dialog->unk10 = 0;
    } else {
        func_ov020_022629ec(&dialog->buttons[0], 13, 16, 10, 0xac40, 0);
        dialog->unk184 = 1;
        dialog->unk10 = 0;
    }
    if (func_ov020_021b9e2c() > 6) {
        int y;
        int count;

        if (dialog->unk20c != 1) {
            dialog->unk20c = 1;
            dialog->unk204 = -1;
        }
        y = func_ov020_0225ed84(dialog);
        dialog->unk1ec = 28;
        dialog->unk1f0 = y + 104;
        dialog->unk210 = 22;
        dialog->unk214 = 25;
        dialog->unk218 = 28;
        dialog->unk21c = 150;
        dialog->unk230 = 6;
        dialog->unk220 = 1;
        count = func_ov020_021b9e2c();
        dialog->unk228 = 0;
        dialog->unk22c = count - 6;
        dialog->unk204 = -1;
    }
    func_ov020_0226a7bc(&data_ov020_022834ac, 0);
}
