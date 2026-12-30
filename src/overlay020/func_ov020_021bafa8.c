typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[0xa08];
    int unkA08;
    u8 padA0C[0xa18 - 0xa0c];
    int unkA18;
    int actionRunning;
    int unkA20;
    u8 padA24[0xa2c - 0xa24];
    int unkA2C;
    int unkA30;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

extern void func_ov020_0222d418(int action);
extern void func_ov020_0222d59c(void);
extern int func_ov020_02240124(int choice, int special, int option);
extern void func_ov020_0222d474(int activate, int reply, void *previous);
extern int Card_IsMonster(int id);
extern void func_ov020_0222d5d8(void *previous);
extern void func_ov020_0222d364(int unused, int player, int filter);
extern void func_ov020_0222d6bc(void *previous);
extern void func_ov020_0222d28c(void);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);

void func_ov020_021bafa8(void) {
    int action = data_ov020_0228204c.unkA20;

    switch (action) {
    case 8:
    case 9:
        func_ov020_0222d418((u16)action);
        return;
    case 5:
        func_ov020_0222d59c();
        return;
    case 6:
        func_ov020_02240124(0, 0, 1);
        return;
    case 7:
        func_ov020_0222d474(0, 0, 0);
        return;
    case 4:
        func_ov020_02240124(1, 0, 1);
        return;
    case 2:
        func_ov020_02240124(1, 1, 0);
        return;
    case 3: {
        int area = data_ov020_0228204c.unkA30;

        switch (area) {
        case 11:
            if (Card_IsMonster(data_ov020_0228204c.unkA08)) {
                func_ov020_0222d5d8(0);
                return;
            }
            func_ov020_0222d474(1, 0, 0);
            return;
        case 12:
        case 13:
        case 14:
        case 15:
            func_ov020_0222d364(0, data_ov020_0228204c.unkA2C, area);
            return;
        default:
            func_ov020_0222d6bc(0);
            return;
        }
    }
    case 10:
        func_ov020_0222d28c();
        return;
    case 1:
        func_ov020_021b9ef0(data_ov020_0228204c.unkA2C, data_ov020_0228204c.unkA30 - 11, -1,
                data_ov020_0228204c.unkA30);
        data_ov020_0228204c.unkA18 = 0;
        return;
    default:
        data_ov020_0228204c.unkA18 = 0;
        return;
    }
}
