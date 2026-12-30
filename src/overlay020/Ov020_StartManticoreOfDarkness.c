typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_Card;

typedef struct {
    u8 pad0[0x158];
    Unk_Card hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u8 pad0[0x4ac];
    int startState;
} UnkState;

typedef struct {
    u8 pad0[0xa04];
    int dialogResult;
    u8 padA08[0xa2c - 0xa08];
    int selectedPlayer;
    int selectedArea;
    int selectedIndex;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern UnkPlayer data_ov020_0228104c[];

extern int Ov020_CountFaceUpCardsOf(int player, int id);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_AskYesNo(int text);
extern void func_ov020_021b8a00(int player, int text);
extern int func_ov020_021e9528(int player, int slot, int index);
extern void func_ov020_0224dcf4(int player, int id, int (*filter)(int player, int slot, int index));
extern void func_ov020_0222c5a4(int (*filter)(int player, int slot, int index));
extern int func_ov020_0222c4dc(void);
extern void func_ov020_021d4d9c(int player, Unk_Card *card, int a);
extern int Ov020_SendSlotToGrave(Ov020Effect *effect, int player, int slot);

int Ov020_StartManticoreOfDarkness(Ov020Effect *effect) {
    char text[0x100];

    switch (data_ov020_02280274.startState) {
    case 0:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            if (Ov020_CountFaceUpCardsOf(effect->player, effect->id) != 0) {
                data_ov020_0228204c.dialogResult = 0;
            } else {
                data_ov020_0228204c.dialogResult = 1;
            }
        } else {
            Ov020_FormatText(text, 0xfa, Card_GetName(effect->id));
            Ov020_AskYesNo((int)text);
        }
        data_ov020_02280274.startState++;
        return 0;
    case 1:
        if (data_ov020_0228204c.dialogResult == 0) {
            return -1;
        }
        data_ov020_02280274.startState++;
        return 0;
    case 2:
        func_ov020_021b8a00(effect->player, 0x3a);
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224dcf4(effect->player, effect->id, func_ov020_021e9528);
        } else {
            func_ov020_0222c5a4(func_ov020_021e9528);
        }
        data_ov020_02280274.startState++;
        return 0;
    case 3:
        if (func_ov020_0222c4dc() != 0) {
            if (data_ov020_0228204c.selectedArea == 11) {
                func_ov020_021d4d9c(data_ov020_0228204c.selectedPlayer,
                        &data_ov020_0228104c[data_ov020_0228204c.selectedPlayer & 1]
                            .hand[data_ov020_0228204c.selectedIndex], 0);
            } else {
                Ov020_SendSlotToGrave(effect, data_ov020_0228204c.selectedPlayer,
                        data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
            }
            return 1;
        }
        data_ov020_02280274.startState--;
        return 0;
    default:
        return 1;
    }
}
