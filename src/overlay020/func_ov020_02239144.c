typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xa48];
    int unkA48;
    int unkA4C;
    int unkA50;
    u32 unkA54;
} Unk_0228204c;

typedef struct {
    int unk0;
    int unk4;
} Ov020DuelInfo;

typedef struct {
    u8 pad0[0x300];
    u32 unk300_0 : 14;
    u32 unk300_14 : 1;
    u32 unk300_15 : 17;
} Unk_0227ff30;

typedef struct {
    u8 pad0[0x5c];
    u16 unk5C;
    u16 unk5E;
} Unk_02282a4c;

extern Unk_0228204c data_ov020_0228204c;
extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_0227ff30 data_ov020_0227ff30;
extern Unk_02282a4c data_ov020_02282a4c;
extern u16 data_ov020_02282ab8[];

extern int func_ov020_0223abac(int player, int a, int b);
extern int func_ov020_0223aa80(int player, int opposing, int count);
extern int func_ov020_0223a900(int player, int flag, int count);
extern int func_ov020_0223a558(int player, int a, int b);
extern int func_ov020_0223a100(int player, int a);
extern int func_ov020_0223b56c(int player);
extern int func_ov020_0223c23c(int player, int excludeKey, int count);
extern int func_ov020_0223bc9c(int player, int a, int b);
extern int func_ov020_0223b858(int player, int a);
extern int func_ov020_0223b654(int player, int options);
extern int func_ov020_0223b160(int player, int a);
extern int func_ov020_0223b158(int player);
extern int func_ov020_0223bb48(int player, int a, int b);
extern int func_ov020_022397ac(int player, int a, int b);
extern int func_ov020_0222d7e0(int player, int a);
extern int func_ov020_0223955c(void);
extern int func_ov020_022393e4(void);
extern int func_ov020_0223afd8(int player, int effectId, int amount);
extern void Ov020_SendLinkMessage(int message, int header, void *payload, int bytes);

int func_ov020_02239144(void) {
    int finished;

    if (data_ov020_0228204c.unkA4C == 0) {
        return 0;
    }
    if (data_ov020_0228204c.unkA48 != 0 &&
            data_ov020_0228204c.unkA50 == (gOv020_DuelInfo.unk4 ^ 1)) {
        finished = data_ov020_0227ff30.unk300_14;
    } else {
        switch (data_ov020_0228204c.unkA54) {
        case 1:
        case 2:
            finished = func_ov020_0223abac(data_ov020_0228204c.unkA50,
                    data_ov020_02282a4c.unk5C, data_ov020_02282a4c.unk5E);
            break;
        case 3:
            finished = func_ov020_0223aa80(data_ov020_0228204c.unkA50,
                    data_ov020_02282a4c.unk5C, data_ov020_02282a4c.unk5E);
            break;
        case 4:
            finished = func_ov020_0223a900(data_ov020_0228204c.unkA50,
                    data_ov020_02282a4c.unk5C, data_ov020_02282a4c.unk5E);
            break;
        case 5:
            finished = func_ov020_0223a558(data_ov020_0228204c.unkA50,
                    data_ov020_02282a4c.unk5C, data_ov020_02282a4c.unk5E);
            break;
        case 6:
            finished = func_ov020_0223a100(data_ov020_0228204c.unkA50,
                    data_ov020_02282a4c.unk5C);
            break;
        case 7:
            finished = func_ov020_0223b56c(data_ov020_0228204c.unkA50);
            break;
        case 8:
            finished = func_ov020_0223c23c(data_ov020_0228204c.unkA50,
                    data_ov020_02282a4c.unk5C, data_ov020_02282a4c.unk5E);
            break;
        case 9:
            finished = func_ov020_0223bc9c(data_ov020_0228204c.unkA50,
                    data_ov020_02282a4c.unk5C, data_ov020_02282a4c.unk5E);
            break;
        case 10:
            finished = func_ov020_0223b858(data_ov020_0228204c.unkA50,
                    data_ov020_02282a4c.unk5C);
            break;
        case 11:
            finished = func_ov020_0223b654(data_ov020_0228204c.unkA50,
                    data_ov020_02282a4c.unk5C);
            break;
        case 12:
            finished = func_ov020_0223b160(data_ov020_0228204c.unkA50,
                    data_ov020_02282a4c.unk5C);
            break;
        case 13:
            finished = func_ov020_0223b158(data_ov020_0228204c.unkA50);
            break;
        case 14:
            finished = func_ov020_0223bb48(data_ov020_0228204c.unkA50,
                    data_ov020_02282a4c.unk5C, data_ov020_02282a4c.unk5E);
            break;
        case 15:
            finished = func_ov020_022397ac(data_ov020_0228204c.unkA50,
                    data_ov020_02282a4c.unk5C, data_ov020_02282a4c.unk5E);
            break;
        case 16:
            finished = func_ov020_0222d7e0(data_ov020_0228204c.unkA50,
                    data_ov020_02282a4c.unk5C);
            break;
        case 17:
            finished = func_ov020_0223955c();
            break;
        case 18:
            finished = func_ov020_022393e4();
            break;
        case 19:
            finished = func_ov020_0223afd8(data_ov020_0228204c.unkA50,
                    data_ov020_02282a4c.unk5C, data_ov020_02282a4c.unk5E);
            break;
        default:
            return 1;
        }
    }
    if (finished != 0) {
        if (data_ov020_0228204c.unkA48 != 0 &&
                data_ov020_0228204c.unkA50 == gOv020_DuelInfo.unk4) {
            Ov020_SendLinkMessage(0x1e, -1, data_ov020_02282ab8, 0x10);
        }
        data_ov020_0228204c.unkA4C = 0;
    }
    return 1;
}
