typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    Ov020CardWord card;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int player;
    int other;
    int unk8;
    u8 padC[0x1c - 0xc];
    int slot;
    int otherSlot;
} Ov020Battle;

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
extern Ov020Battle gOv020_Battle;

extern int func_ov020_021eea6c(Ov020Effect *effect);
extern void func_ov020_021b8a00(int player, int text);
extern int func_ov020_0222b798(Ov020Effect *effect, Ov020Effect *previous);
extern int Ov020_CountMonsters(int player);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_AskYesNo(const char *text);
extern void func_ov020_02238d8c(int player, int id);

int Ov020_StartOptionalActivation(Ov020Effect *effect, Ov020Effect *previous) {
    int player = effect->player ^ effect->swapPlayer;

    switch (data_ov020_02280274.startState) {
    case 0:
        if (func_ov020_021eea6c(effect)) {
            func_ov020_021b8a00(player, 0x107);
            return -1;
        }
        if (!func_ov020_0222b798(effect, previous)) {
            return -1;
        }
        if (gOv020_PlayerTypes[player] == 1) {
            switch (effect->id) {
            case 0x10d6:
                data_ov020_0228204c.dialogResult = Ov020_CountMonsters(player) > 1;
                break;
            case 0x12a3:
                data_ov020_0228204c.dialogResult =
                    func_ov020_021ca8b8(effect->player, effect->slot)->unk8 == 0;
                break;
            case 0x1657:
                if (gOv020_Battle.player != gOv020_Battle.other) {
                    if (effect->copy !=
                        func_ov020_021ca8b8(effect->player, effect->slot)->card.copyLow +
                        func_ov020_021ca8b8(effect->player, effect->slot)->card.copyHigh * 2) {
                        data_ov020_0228204c.dialogResult = 1;
                        break;
                    }
                    if (effect->player == gOv020_Battle.player &&
                        func_ov020_021ca8b8(gOv020_Battle.other, gOv020_Battle.otherSlot)->card.id != 0) {
                        data_ov020_0228204c.dialogResult = 1;
                        break;
                    }
                }
                data_ov020_0228204c.dialogResult = 0;
                break;
            case 0x154c:
                data_ov020_0228204c.dialogResult = 0;
                break;
            default:
                data_ov020_0228204c.dialogResult = 1;
                break;
            }
        } else {
            char text[0x100];
            int id = effect->id;
            int format = 0xfa;

            switch (id) {
            case 0x10d6:
                format = 0x17;
                break;
            case 0x10df:
                format = 0x18;
                break;
            case 0x1294:
                format = 0x2f;
                break;
            case 0x12a7:
                id = 0x12a1;
                format = 0x47;
                break;
            case 0x10e7:
                format = 0x18;
                break;
            }
            Ov020_FormatText(text, format, Card_GetName(id));
            Ov020_AskYesNo(text);
        }
        data_ov020_02280274.startState++;
        return 0;
    case 1:
        if (data_ov020_0228204c.dialogResult == 0) {
            switch (effect->id) {
            case 0x17cc:
                break;
            default:
                func_ov020_02238d8c(1 - player, 0x10d6);
                break;
            }
            data_ov020_02280274.startState++;
            return 0;
        }
        return 1;
    case 2:
        return -1;
    }
    return 1;
}
