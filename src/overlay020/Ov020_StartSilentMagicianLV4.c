typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x4ac];
    int startState;
} UnkState;

typedef struct {
    u8 pad0[0xa04];
    int dialogResult;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_AskYesNo(int text);
extern int Ov020_SendSlotToGrave(Ov020Effect *effect, int player, int slot);
extern void func_ov020_02238d8c(int player, int id);

int Ov020_StartSilentMagicianLV4(Ov020Effect *effect, struct Ov020Effect *arg) {
    char text[0x100];

    if (effect->event != 2) {
        return 1;
    }
    switch (data_ov020_02280274.startState) {
    case 0:
        if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->player +
                func_ov020_021ca8b8(effect->player, effect->slot)->index * 2) {
            return -1;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.dialogResult = 1;
        } else {
            Ov020_FormatText(text, 0xec, Card_GetName(effect->id));
            Ov020_AskYesNo((int)text);
        }
        data_ov020_02280274.startState++;
        return 0;
    case 1:
        if (data_ov020_0228204c.dialogResult != 0) {
            Ov020_SendSlotToGrave(effect, effect->player, effect->slot);
        } else {
            func_ov020_02238d8c(1 - effect->player, 0x10d6);
            data_ov020_02280274.startState++;
            return 0;
        }
        return 1;
    case 2:
        return -1;
    default:
        return 1;
    }
}
