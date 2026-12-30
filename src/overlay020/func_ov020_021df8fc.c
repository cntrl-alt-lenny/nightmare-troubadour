typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
} Ov020Effect;

typedef struct {
    char pad0[0x570];
    int unk570;
    char pad574[0x57c - 0x574];
    int unk57c;
    int unk580;
} UnkState;

typedef struct {
    char pad0[0x9d4];
    int unk9d4;
    char pad9d8[0xa04 - 0x9d8];
    int unka04;
    int unka08;
    char pada0c[0xa18 - 0xa0c];
    int unka18;
    int unka1c;
    int unka20;
    char pada24[0xa30 - 0xa24];
    int unka30;
} Unk_0228204c;

typedef struct {
    char pad0[0x80];
    u16 unk80;
} Unk_02280674;

typedef struct {
    char pad0[0x300];
    u32 unk300_0 : 10;
    u32 unk300_10 : 1;
    u32 unk300_11 : 21;
} Unk_0227ff30;

extern UnkState data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern char data_ov020_0227de40[];
extern Unk_02280674 data_ov020_02280674;
extern Unk_0227ff30 data_ov020_0227ff30;

extern int func_ov020_02220474(Ov020Effect *effect, int player, int applyFilter);
extern int func_ov020_0224a318(int player, Ov020Effect *effect);
extern void Ov020_CopyDialogText(char *destination, unsigned int text);
extern void Ov020_AppendDialogText(char *destination, unsigned int text);
extern int Card_IsMonster(int id);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void func_ov020_021b89c8(int text);
extern void func_ov020_0222c5d8(int kind);
extern void Ov020_SendShortLinkMessage(int message, int first, int second, int third);
extern void func_ov020_0222d5d8(void *previous);
extern void func_ov020_0222d474(int activate, int reply, void *previous);
extern void func_ov020_0222d6bc(void *previous);

int func_ov020_021df8fc(Ov020Effect *effect, int player) {
    char prompt[256];

    switch (data_ov020_02280274.unk570) {
    case 0:
        data_ov020_02280274.unk570++;
        if (gOv020_PlayerTypes[player] != 1 && gOv020_PlayerTypes[player] != 2) {
            if (data_ov020_0228204c.unk9d4 < 0
                || (data_ov020_0228204c.unk9d4 == 0 && func_ov020_02220474(effect, player, 1) == 0)) {
                return 1;
            }
        }
    case 1:
        if (gOv020_PlayerTypes[player] == 1) {
            if (func_ov020_02220474(effect, player, 1) != 0 && func_ov020_0224a318(player, effect) != 0) {
                data_ov020_02280274.unk570 = 11;
                return 0;
            }
            return 1;
        } else if (gOv020_PlayerTypes[player] == 2) {
            data_ov020_02280274.unk570 = 20;
        } else {
            if (func_ov020_02220474(effect, player, 0) == 0) {
                Ov020_CopyDialogText(prompt, 0xcd);
                Ov020_AppendDialogText(prompt, (u32)data_ov020_0227de40);
                Ov020_AppendDialogText(prompt, 0xce);
            } else if (Card_IsMonster(effect->id) != 0) {
                Ov020_FormatText(prompt, 7, Card_GetName(effect->id));
            } else {
                Ov020_FormatText(prompt, 8, Card_GetName(effect->id));
            }
            func_ov020_021b89c8((int)prompt);
            data_ov020_02280274.unk570++;
        }
        return 0;
    case 2:
        if (data_ov020_0228204c.unka04 == 0) {
            return 1;
        }
        data_ov020_02280274.unk570 = 10;
        data_ov020_0228204c.unka18 = 0;
        return 0;
    case 10:
        func_ov020_0222c5d8(5);
        data_ov020_02280274.unk570++;
        return 0;
    case 11:
        if (data_ov020_0228204c.unka18 == 0) {
            data_ov020_02280274.unk570 = 1;
            return 0;
        }
        if (data_ov020_0228204c.unka20 == 3) {
            data_ov020_02280274.unk570 = 30;
            return 0;
        }
        data_ov020_0228204c.unka1c = 1;
        data_ov020_02280274.unk570--;
        return 0;
    case 20:
        Ov020_SendShortLinkMessage(15, data_ov020_02280674.unk80, 0, 0);
        data_ov020_02280274.unk580 = 0;
        data_ov020_0227ff30.unk300_10 = 0;
        data_ov020_02280274.unk570++;
        return 0;
    case 21:
        if (data_ov020_0227ff30.unk300_10 == 0) {
            return 0;
        }
        if (data_ov020_02280274.unk580 == 0) {
            return 1;
        }
        data_ov020_02280274.unk570 = 30;
        return 0;
    case 30:
        switch (data_ov020_0228204c.unka30) {
        case 11:
            if (Card_IsMonster(data_ov020_0228204c.unka08) != 0) {
                func_ov020_0222d5d8(effect);
            } else {
                func_ov020_0222d474(1, 1, effect);
            }
            break;
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            func_ov020_0222d6bc(effect);
            break;
        }
        if (data_ov020_0228204c.unka18 != 0) {
            return 0;
        }
        data_ov020_02280274.unk57c = 0;
        data_ov020_02280274.unk580 = 1;
        return 1;
    default:
        return 1;
    }
}
