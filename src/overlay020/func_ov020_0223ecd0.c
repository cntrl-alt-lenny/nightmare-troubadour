typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 1;
    u32 unk0_1 : 8;
    u32 unk0_9 : 15;
    u32 unk0_24 : 8;
    u8 pad4[0x4];
    u8 unk8;
    u8 pad9[0xb];
    u8 unk14;
    u8 unk15;
    u8 unk16;
} Ov020Summon;

typedef struct {
    u8 pad0[0xa2c];
    int unka2c;
    int unka30;
    int unka34;
} Unk_0228204c;

typedef struct UnkCard UnkCard;

extern Ov020Summon data_ov020_0227f840;
extern Unk_0228204c data_ov020_0228204c;
extern int gOv020_PlayerTypes[];

extern int func_ov020_0223d2c4(int cardId);
extern char *Card_GetTypeName(int type);
extern char *Card_GetAttributeName(int attribute);
extern u32 Card_GetAttribute(int id);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void Ov020_FormatDialogNumber(char *destination, const char *format, int value);
extern void Ov020_ShowPrompt(int player, const char *text);
extern void Ov020_OpenCardList(int player, int mode, int card, int filter);
extern UnkCard *Ov020_GetListCardByOrder(int index);
extern void func_ov020_021d4874(int player, UnkCard *card, int opposing);
extern void func_ov020_0224dcf4(int player, int id, int (*filter)(int player, int slot, int index));
extern void func_ov020_0222c570(int (*filter)(int player, int slot, int index));
extern int Ov020_IsTargetPicked(void);
extern int Ov020_RemoveOwnSlotFromPlay(int player, int slot, int flags);
extern int func_ov020_02240574(int player, int area, int index);

int func_ov020_0223ecd0(void) {
    char message[256];
    char format[256];
    char *materialName;
    int required;

    switch (data_ov020_0227f840.unk14) {
    case 0:
        required = func_ov020_0223d2c4(data_ov020_0227f840.unk0_9);
        switch (data_ov020_0227f840.unk0_9) {
        case 0x1466:
            materialName = Card_GetTypeName(3);
            break;
        case 0x16c9:
        case 0x16cb:
        case 0x16e4:
            materialName = Card_GetAttributeName(data_ov020_0227f840.unk16 ? 2 : 1);
            break;
        default:
            materialName = Card_GetAttributeName(Card_GetAttribute(data_ov020_0227f840.unk0_9));
            break;
        }
        data_ov020_0227f840.unk15 = required;
        if (Ov020_SlotHasEffect(data_ov020_0227f840.unk0_0, 0xb, 0x14a0)) {
            if (required >= 2) {
                Ov020_FormatText(format, 0xd6, materialName);
                Ov020_FormatDialogNumber(message, format, required);
            } else {
                Ov020_FormatText(message, 0xd8, materialName);
            }
            data_ov020_0227f840.unk14 = 5;
        } else {
            if (required >= 2) {
                Ov020_FormatText(format, 0xd7, materialName);
                Ov020_FormatDialogNumber(message, format, required);
            } else {
                Ov020_FormatText(message, 0xd9, materialName);
            }
            data_ov020_0227f840.unk14++;
        }
        if (gOv020_PlayerTypes[data_ov020_0227f840.unk0_0] != 1) {
            Ov020_ShowPrompt(data_ov020_0227f840.unk0_0, message);
        }
        return 0;
    case 1:
        Ov020_OpenCardList(data_ov020_0227f840.unk0_0,
                (data_ov020_0227f840.unk15 < 0x20 ? data_ov020_0227f840.unk15 : 0x20) + 6,
                data_ov020_0227f840.unk0_9, data_ov020_0227f840.unk16);
        data_ov020_0227f840.unk14++;
        data_ov020_0227f840.unk15 = 0;
        return 0;
    case 2:
        required = func_ov020_0223d2c4(data_ov020_0227f840.unk0_9);
        data_ov020_0227f840.unk15++;
        if (data_ov020_0227f840.unk15 <= required) {
            func_ov020_021d4874(data_ov020_0227f840.unk0_0,
                    Ov020_GetListCardByOrder(data_ov020_0227f840.unk15), 0);
            return 0;
        } else {
            data_ov020_0227f840.unk14++;
            return 0;
        }
    case 3:
        if (data_ov020_0227f840.unk0_9 == 0x16c9 || data_ov020_0227f840.unk0_9 == 0x16cb
                || data_ov020_0227f840.unk0_9 == 0x16e4) {
            if (data_ov020_0227f840.unk16++ == 0) {
                data_ov020_0227f840.unk14 = 0;
                return 0;
            }
        }
        data_ov020_0227f840.unk8 = 0;
        return 1;
    case 5:
        if (gOv020_PlayerTypes[data_ov020_0227f840.unk0_0] == 1) {
            func_ov020_0224dcf4(data_ov020_0227f840.unk0_0, data_ov020_0227f840.unk0_9,
                    func_ov020_02240574);
        } else {
            func_ov020_0222c570(func_ov020_02240574);
        }
        data_ov020_0227f840.unk14++;
        return 0;
    case 6:
        if (Ov020_IsTargetPicked()) {
            Ov020_RemoveOwnSlotFromPlay(data_ov020_0228204c.unka2c,
                    data_ov020_0228204c.unka30 + data_ov020_0228204c.unka34, 0);
            data_ov020_0227f840.unk15--;
            if (data_ov020_0227f840.unk15 == 0) {
                data_ov020_0227f840.unk14 = 3;
                return 0;
            }
        }
        data_ov020_0227f840.unk14--;
        return 0;
    }
    return 0;
}
