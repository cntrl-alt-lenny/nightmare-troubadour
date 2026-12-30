typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4;
    u16 unk6;
    u16 unk8;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4ac];
    int unk4AC;
    u8 pad4B0[0x18];
    u32 unk4C8;
    u32 pad4CC;
    u8 unk4D0[0x20];
} UnkState;

typedef struct {
    u32 copy : 8;
    u32 player : 1;
    u32 unk0_9 : 23;
} UnkEventDetail;

typedef struct {
    u8 pad0[0xa04];
    u32 unkA04;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern UnkEventDetail data_ov020_02280764[];
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern void func_ov020_021da788(int player, int slot, int bit, int enabled);
extern int func_ov020_0222b798(Ov020Effect *effect, Ov020Effect *previous);
extern int func_ov020_021bdbe4(int copy);
extern int Card_GetFrame(int id);
extern int func_ov020_021bdc34(int player, int copy);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_AskYesNo(int text);
extern void func_ov020_021daea0(int player, int copy);

int Ov020_StartHeartOfTheUnderdog(Ov020Effect *effect, Ov020Effect *previous) {
    char text[0x100];
    u32 i;
    UnkEventDetail *detail;

    switch (data_ov020_02280274.unk4AC) {
    case 0:
        func_ov020_021da788(effect->player, effect->slot, 4, 0);
        if (func_ov020_0222b798(effect, previous) == 0) {
            return -1;
        }
        for (i = 0; i < data_ov020_02280274.unk4C8; i++) {
            if (data_ov020_02280274.unk4D0[i] == 0x19) {
                detail = &data_ov020_02280764[i];
                if (detail->player == effect->player && Card_GetFrame(func_ov020_021bdbe4(detail->copy)) == 0 &&
                    func_ov020_021bdc34(effect->player, detail->copy) >= 0) {
                    effect->unk8 = detail->copy;
                    data_ov020_02280274.unk4AC++;
                    return 0;
                }
            }
        }
        return -1;
    case 1:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.unkA04 = 1;
        } else {
            Ov020_FormatText(text, 0xfa, Card_GetName(effect->id));
            Ov020_AskYesNo((int)text);
        }
        data_ov020_02280274.unk4AC++;
        return 0;
    case 2:
        if (data_ov020_0228204c.unkA04 == 0) {
            return -1;
        }
        func_ov020_021daea0(effect->player, effect->unk8);
        data_ov020_02280274.unk4AC++;
        return 0;
    }
    return 1;
}
