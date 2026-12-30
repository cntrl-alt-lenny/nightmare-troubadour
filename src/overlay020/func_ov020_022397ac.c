typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
    u8 pad9B4[0xa04 - 0x9b4];
    int unkA04;
    u8 padA08[0xa58 - 0xa08];
    int unkA58;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6C;
} Unk_02282a4c;

typedef struct {
    int unk0;
    u8 pad4[0x7cc - 4];
} UnkCount;

typedef struct {
    int unk0;
    u8 pad4[0x7cc - 4];
} UnkPlayer;

extern Unk_0228204c data_ov020_0228204c;
extern int gOv020_PlayerTypes[];
extern Unk_02282a4c data_ov020_02282a4c;
extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];

extern unsigned int Ov020_Random(unsigned int upperBound);
extern int Ov020_CountMonsters(int player);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_AskYesNo(int text);
extern void func_ov020_021b8a00(int player, int text);
extern char *Card_GetTypeName(int type);
extern int func_ov020_021ed0c0(int id, int index);
extern void func_ov020_021b88fc(int text, int first, int second, int third, int fourth, u32 flags);
extern char *Card_GetAttributeName(int attribute);
extern void Ov020_FormatDialogNumber(char *destination, const char *format, int value);

/* Text parameters take either a message number or the address of a string. */
int func_ov020_022397ac(int player, int effectId, int value) {
    char message[256];
    char format[256];
    int numbers[2];
    int i;
    int count;

    switch (data_ov020_0228204c.unkA58) {
    case 0:
        if (gOv020_PlayerTypes[player] == 1) {
            switch (effectId) {
            case 0xfe0:
            case 0x140d:
            case 0x1488:
                data_ov020_02282a4c.unk6C = 1;
                break;
            case 0x1544:
                data_ov020_02282a4c.unk6C = data_ov020_02281058[player & 1].unk0 == 0;
                break;
            case 0x153f:
                data_ov020_02282a4c.unk6C = Ov020_Random(3);
                break;
            case 0x167a:
                data_ov020_02282a4c.unk6C =
                    data_ov020_0228104c[player & 1].unk0 < data_ov020_0228104c[(1 - player) & 1].unk0;
                break;
            case 0x1300:
                data_ov020_02282a4c.unk6C =
                    data_ov020_0228204c.unk9B0 != player &&
                    Ov020_CountMonsters(player) > Ov020_CountMonsters(1 - player);
                break;
            case 0x12fd:
                data_ov020_02282a4c.unk6C = data_ov020_0228104c[player & 1].unk0 < 2000;
                break;
            default:
                data_ov020_02282a4c.unk6C = 0;
                break;
            }
            return 1;
        }
        data_ov020_0228204c.unkA58++;
        return 0;
    case 1:
        switch (effectId) {
        case 0xfe0:
            Ov020_FormatText(message, 0xe3, Card_GetName(effectId));
            Ov020_AskYesNo((int)message);
            break;
        case 0x10d6:
            Ov020_FormatText(message, 0x108, (const char *)0x1ac);
            func_ov020_021b8a00(player, (int)message);
            break;
        case 0x12f3:
            func_ov020_021b8a00(player, 0x11);
            break;
        case 0x135b:
            if (value != 0) {
                func_ov020_021b8a00(player, 0x11);
            } else {
                func_ov020_021b8a00(player, 0xed);
            }
            break;
        case 0x1357:
            Ov020_FormatText(message, 0x108, Card_GetTypeName(value));
            func_ov020_021b8a00(player, (int)message);
            break;
        case 0x139c:
            Ov020_AskYesNo(0xe1);
            break;
        case 0x140d:
            Ov020_AskYesNo(0xb);
            break;
        case 0x1488:
            Ov020_FormatText(message, 0xe, Card_GetName(effectId));
            Ov020_AskYesNo((int)message);
            break;
        case 0x10f8:
        case 0x1298:
        case 0x12c6:
        case 0x1388:
        case 0x14e0:
        case 0x1519:
        case 0x1522:
        case 0x1532:
        case 0x153d:
        case 0x1581:
        case 0x1599:
        case 0x15a5:
        case 0x15e7:
        case 0x15f1:
        case 0x15f7:
        case 0x161e:
        case 0x1656:
        case 0x1679:
        case 0x1685:
        case 0x1686:
        case 0x175a:
        case 0x1776:
        case 0x1841:
        case 0x184e:
            Ov020_FormatText(message, 0x108, (const char *)func_ov020_021ed0c0(effectId, value));
            func_ov020_021b8a00(player, (int)message);
            break;
        case 0x153f: {
            int first = func_ov020_021ed0c0(effectId, 0);
            int second = func_ov020_021ed0c0(effectId, 1);
            int third = func_ov020_021ed0c0(effectId, 2);
            func_ov020_021b88fc(0x104, first, second, third, 0, 0xf);
            break;
        }
        case 0x1544: {
            int first;
            int second;
            u32 options = 0;

            if (data_ov020_02281058[player & 1].unk0 != 0) {
                options |= 1;
            }
            if (Ov020_CountMonsters(player) != 0) {
                options |= 2;
            }
            first = func_ov020_021ed0c0(effectId, 0);
            second = func_ov020_021ed0c0(effectId, 1);
            func_ov020_021b88fc(0x103, first, second, 0, 0, options);
            break;
        }
        case 0x1368:
        case 0x1568:
        case 0x1590:
        case 0x169d:
        case 0x16d3:
        case 0x1803:
            Ov020_FormatText(message, 0x108, Card_GetName(value));
            func_ov020_021b8a00(player, (int)message);
            break;
        case 0x15f3:
            func_ov020_021b8a00(player, 0x7b);
            break;
        case 0x167a:
            Ov020_AskYesNo(0x12a);
            break;
        case 0x16df:
            func_ov020_021b8a00(player, 0x3a);
            break;
        case 0x1717:
            func_ov020_021b8a00(player, 0xd);
            break;
        case 0x171f:
            Ov020_FormatText(message, 0x108, Card_GetAttributeName(value));
            func_ov020_021b8a00(player, (int)message);
            break;
        case 0x1739:
            count = 0;
            for (i = 1; i <= 6; i++) {
                if (value & (1 << i)) {
                    numbers[count++] = i;
                }
            }
            Ov020_FormatDialogNumber(format, (const char *)0x129, numbers[0]);
            Ov020_FormatDialogNumber(message, format, numbers[1]);
            func_ov020_021b8a00(player, (int)message);
            break;
        default:
            Ov020_FormatText(message, 0xfa, Card_GetName(effectId));
            Ov020_AskYesNo((int)message);
            break;
        }
        data_ov020_0228204c.unkA58++;
        return 0;
    default:
        data_ov020_02282a4c.unk6C = data_ov020_0228204c.unkA04;
        return 1;
    }
}
