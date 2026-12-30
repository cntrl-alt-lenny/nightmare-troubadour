typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4b0];
    int choiceState;
} UnkState;

typedef struct {
    u8 pad0[0xa2c];
    int selectedPlayer;
    int selectedArea;
    int selectedIndex;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern int Ov020_CountFittingSlots(Ov020Effect *effect);
extern void Ov020_FormatDialogNumber(char *destination, const char *format, int value);
extern void func_ov020_021b8a00(int player, int text);
extern int Ov020_FitsUnchosenSlot(Ov020Effect *effect, int player, int slot);
extern void func_ov020_0224e1c8(int player, int id, int (*fits)(Ov020Effect *effect, int player, int slot));
extern void func_ov020_0222c508(int value);
extern int func_ov020_0222c4dc(void);
extern void Ov020_AddTarget(Ov020Effect *effect, int player, int slot);

int func_ov020_0221d84c(Ov020Effect *effect) {
    char text[256];

    switch (data_ov020_02280274.choiceState) {
    case 0:
        if (Ov020_CountFittingSlots(effect) < 2) {
            return -1;
        }
        switch (effect->id) {
        case 0x11f0:
            Ov020_FormatDialogNumber(text, (const char *)0x71, 2);
            break;
        case 0x184a:
            Ov020_FormatDialogNumber(text, (const char *)0x116, 2);
            break;
        }
        func_ov020_021b8a00(effect->player, (int)text);
        /* fall through */
    case 2:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, effect->id, Ov020_FitsUnchosenSlot);
        } else {
            func_ov020_0222c508((int)Ov020_FitsUnchosenSlot);
        }
        data_ov020_02280274.choiceState++;
        return 0;
    case 1:
    case 3:
        if (func_ov020_0222c4dc() != 0) {
            Ov020_AddTarget(effect, data_ov020_0228204c.selectedPlayer,
                    data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
            data_ov020_02280274.choiceState++;
            return 0;
        }
        data_ov020_02280274.choiceState--;
        return 0;
    }
    return 1;
}
