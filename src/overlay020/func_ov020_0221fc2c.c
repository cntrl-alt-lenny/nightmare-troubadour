typedef struct {
    char pad0[0x4c8];
    int unk4c8;
    char pad4cc[0xa8];
    int unk574;
    int unk578;
    int unk57c;
    int unk580;
} UnkState;

typedef struct {
    char pad0[0x9b0];
    int unk9b0;
    char pad9b4[0x20];
    int unk9d4;
    char pad9d8[0x2c];
    int unka04;
    int unka08;
    char pada0c[0xc];
    int unka18;
    int unka1c;
    int unka20;
    char pada24[8];
    int unka2c;
    int unka30;
} Unk_0228204c;

typedef struct {
    char pad0[0x300];
    unsigned int unk300_0 : 10;
    unsigned int unk300_10 : 1;
    unsigned int unk300_11 : 21;
} Unk_0227ff30;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern Unk_0227ff30 data_ov020_0227ff30;
extern int gOv020_PlayerTypes[];
extern char data_ov020_0227e064[];

extern int func_ov020_021ba614(void);
extern int func_ov020_0222b3e8(void);
extern int func_ov020_0222ab60(void);
extern int func_ov020_022205f4(int player, int mode);
extern int func_ov020_0224a404(int player);
extern void Ov020_CopyDialogText(char *destination, unsigned int text);
extern void Ov020_AppendDialogText(char *destination, unsigned int text);
extern void func_ov020_022200a4(char *destination);
extern void func_ov020_021b89c8(int text);
extern void func_ov020_0222c5d8(int kind);
extern void func_ov020_02220d9c(int kind);
extern int Card_IsMonster(int id);
extern void func_ov020_0222d5d8(void *previous);
extern void func_ov020_0222d474(int activate, int reply, void *previous);
extern void func_ov020_0222d364(int unused, int player, int filter);
extern void func_ov020_0222d6bc(void *previous);

int func_ov020_0221fc2c(void) {
    char prompt[0x100];
    int step = data_ov020_02280274.unk574;
    int player = data_ov020_02280274.unk578;

    switch (step) {
    case 0:
        if (func_ov020_021ba614() != 0) {
            return 1;
        }
        if (func_ov020_0222b3e8() != 0) {
            return 0;
        }
        if (func_ov020_0222ab60() != 0) {
            return 0;
        }
        data_ov020_02280274.unk580 = 0;
        data_ov020_02280274.unk574++;
        if (gOv020_PlayerTypes[player] != 1 && gOv020_PlayerTypes[player] != 2) {
            if (data_ov020_0228204c.unk9d4 < 0 ||
                    (data_ov020_0228204c.unk9d4 == 0 && func_ov020_022205f4(player, 1) == 0)) {
                data_ov020_02280274.unk574 = 50;
                return 0;
            }
        }
    case 1:
        if (gOv020_PlayerTypes[player] == 1) {
            if (func_ov020_022205f4(player, 1) != 0 && func_ov020_0224a404(player) != 0) {
                data_ov020_02280274.unk574 = 11;
            } else {
                data_ov020_02280274.unk574 = 50;
            }
        } else if (gOv020_PlayerTypes[player] == 2) {
            data_ov020_02280274.unk574 = 20;
        } else {
            if (func_ov020_022205f4(player, 0) == 0) {
                Ov020_CopyDialogText(prompt, 0xcc);
                Ov020_AppendDialogText(prompt, (unsigned int)data_ov020_0227e064);
                Ov020_AppendDialogText(prompt, 0xce);
            } else {
                func_ov020_022200a4(prompt);
            }
            func_ov020_021b89c8((int)prompt);
            data_ov020_02280274.unk574++;
        }
        return 0;
    case 2:
        if (data_ov020_0228204c.unka04 == 0) {
            data_ov020_02280274.unk574 = 50;
            return 0;
        }
        data_ov020_02280274.unk574 = 10;
        data_ov020_0228204c.unka18 = 0;
        return 0;
    case 10:
        func_ov020_0222c5d8(4);
        data_ov020_02280274.unk574++;
        return 0;
    case 11:
        if (data_ov020_0228204c.unka18 == 0) {
            data_ov020_02280274.unk574 = 1;
            return 0;
        }
        if (data_ov020_0228204c.unka20 == 3) {
            data_ov020_02280274.unk574 = 30;
            return 0;
        }
        data_ov020_0228204c.unka1c = 1;
        data_ov020_02280274.unk574 = step - 1;
        return 0;
    case 20:
        func_ov020_02220d9c(1);
        data_ov020_02280274.unk580 = 0;
        data_ov020_0227ff30.unk300_10 = 0;
        data_ov020_02280274.unk574++;
        return 0;
    case 21:
        if (!data_ov020_0227ff30.unk300_10) {
            return 0;
        }
        if (data_ov020_02280274.unk580 == 0) {
            data_ov020_02280274.unk574 = 50;
            return 0;
        }
        data_ov020_02280274.unk574 = 30;
        return 0;
    case 30:
        switch (data_ov020_0228204c.unka30) {
        case 11:
            if (Card_IsMonster(data_ov020_0228204c.unka08) != 0) {
                func_ov020_0222d5d8(0);
            } else {
                func_ov020_0222d474(1, 0, 0);
            }
            break;
        case 12:
        case 13:
        case 14:
        case 15:
            func_ov020_0222d364(0, data_ov020_0228204c.unka2c, data_ov020_0228204c.unka30);
            break;
        default:
            func_ov020_0222d6bc(0);
            break;
        }
        if (data_ov020_0228204c.unka18 != 0) {
            return 0;
        }
        data_ov020_02280274.unk580 = 1;
        data_ov020_02280274.unk57c = 0;
        return 1;
    case 50:
        data_ov020_02280274.unk578 = 1 - player;
        if (data_ov020_02280274.unk578 == data_ov020_0228204c.unk9b0) {
            data_ov020_02280274.unk4c8 = 0;
            data_ov020_02280274.unk57c = 0;
            return 1;
        }
        data_ov020_02280274.unk574 = 0;
        return 0;
    }
    return 1;
}
