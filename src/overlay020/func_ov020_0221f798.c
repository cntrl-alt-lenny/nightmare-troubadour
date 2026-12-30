typedef unsigned short u16;

typedef struct {
    u16 id;
    char pad2[0x16];
} Ov020Effect;

typedef struct {
    char pad0[0x588];
    int unk588;
    int unk58c;
    int unk590;
} UnkState;

typedef struct {
    int unk0;
    int unk4;
} Ov020DuelInfo;

typedef struct {
    char pad0[0x9d4];
    int unk9d4;
    char pad9d8[0x2c];
    int unka04;
    char pada08[0x10];
    int unka18;
    int unka1c;
    int unka20;
    char pada24[8];
    int unka2c;
    int unka30;
    int unka34;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Ov020DuelInfo gOv020_DuelInfo;
extern Ov020Effect data_ov020_02280574[];
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern char data_ov020_0227e064[];

extern int func_ov020_02220474(Ov020Effect *effect, int player, int applyFilter);
extern int func_ov020_0224a318(int player, Ov020Effect *effect);
extern int func_ov020_022205f4(int player, int applyFilter);
extern int func_ov020_0224a404(int player);
extern void Ov020_SendShortLinkMessage(int message, int first, int second, int third);
extern void Ov020_CopyDialogText(char *destination, unsigned int text);
extern void Ov020_AppendDialogText(char *destination, unsigned int text);
extern int Card_IsMonster(int id);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void func_ov020_022200a4(char *destination);
extern void func_ov020_021b89c8(int text);
extern void func_ov020_0222c5d8(int kind);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

int func_ov020_0221f798(void) {
    char prompt[0x100];
    Ov020Effect *card;
    int player = gOv020_DuelInfo.unk4;
    int pass;

    card = 0;
    if (data_ov020_02280274.unk58c != 0) {
        card = &data_ov020_02280574[data_ov020_02280274.unk590 - 1];
    }
    switch (data_ov020_02280274.unk588) {
    case 0:
        if (gOv020_PlayerTypes[player] == 1) {
            if (data_ov020_02280274.unk58c != 0) {
                if (func_ov020_02220474(card, player, 1) != 0 &&
                        func_ov020_0224a318(player, card) != 0) {
                    data_ov020_02280274.unk588 = 4;
                    return 0;
                }
            } else {
                if (func_ov020_022205f4(player, 1) != 0 &&
                        func_ov020_0224a404(player) != 0) {
                    data_ov020_02280274.unk588 = 4;
                    return 0;
                }
            }
            Ov020_SendShortLinkMessage(0x10, 0, 0, 0);
            return 1;
        }
        pass = 0;
        if (data_ov020_0228204c.unk9d4 < 0) {
            pass = 1;
        } else if (data_ov020_0228204c.unk9d4 == 0) {
            if (data_ov020_02280274.unk58c != 0) {
                pass = func_ov020_02220474(card, player, 1) == 0;
            } else {
                pass = func_ov020_022205f4(player, 1) == 0;
            }
        }
        if (pass) {
            Ov020_SendShortLinkMessage(0x10, 0, 0, 0);
            return 1;
        }
        data_ov020_02280274.unk588++;
    case 1:
        if (data_ov020_02280274.unk58c != 0) {
            if (func_ov020_02220474(card, player, 0) == 0) {
                Ov020_CopyDialogText(prompt, 0xcd);
                Ov020_AppendDialogText(prompt, (unsigned int)data_ov020_0227e064);
                Ov020_AppendDialogText(prompt, 0xce);
            } else if (Card_IsMonster(card->id) != 0) {
                Ov020_FormatText(prompt, 7, Card_GetName(card->id));
            } else {
                Ov020_FormatText(prompt, 8, Card_GetName(card->id));
            }
        } else {
            if (func_ov020_022205f4(player, 0) == 0) {
                Ov020_CopyDialogText(prompt, 0xcc);
                Ov020_AppendDialogText(prompt, (unsigned int)data_ov020_0227e064);
                Ov020_AppendDialogText(prompt, 0xce);
            } else {
                func_ov020_022200a4(prompt);
            }
        }
        func_ov020_021b89c8((int)prompt);
        data_ov020_02280274.unk588++;
        return 0;
    case 2:
        if (data_ov020_0228204c.unka04 != 0) {
            data_ov020_02280274.unk588++;
            data_ov020_0228204c.unka18 = 0;
            return 0;
        }
        Ov020_SendShortLinkMessage(0x10, 0, 0, 0);
        return 1;
    case 3:
        if (data_ov020_02280274.unk58c != 0) {
            func_ov020_0222c5d8(5);
        } else {
            func_ov020_0222c5d8(4);
        }
        data_ov020_02280274.unk588++;
        return 0;
    case 4:
        if (data_ov020_0228204c.unka18 == 0) {
            data_ov020_02280274.unk588 = 1;
            return 0;
        }
        if (data_ov020_0228204c.unka20 != 3) {
            data_ov020_0228204c.unka1c = 1;
            data_ov020_02280274.unk588--;
            return 0;
        }
        data_ov020_0228204c.unka18 = 0;
        if (data_ov020_02280274.unk58c != 0) {
            Ov020_QueueCommand((data_ov020_0228204c.unka2c != 0 ? 0x8000 : 0) | 0x60, 0, 0, 0);
        }
        data_ov020_02280274.unk588++;
        return 0;
    case 5:
        if (data_ov020_02280274.unk58c != 0) {
            Ov020_SendShortLinkMessage(0x11, (u16)data_ov020_0228204c.unka2c,
                    (u16)data_ov020_0228204c.unka30, (u16)data_ov020_0228204c.unka34);
        } else {
            Ov020_SendShortLinkMessage(0xe, (u16)data_ov020_0228204c.unka2c,
                    (u16)data_ov020_0228204c.unka30, (u16)data_ov020_0228204c.unka34);
        }
        return 1;
    }
    return 1;
}
