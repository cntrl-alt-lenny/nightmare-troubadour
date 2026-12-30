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

extern UnkState gOv020_Chain;
extern UnkEventDetail gOv020_Chain_EventDetails[];
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern int func_ov020_0222b798(Ov020Effect *effect, Ov020Effect *previous);
extern int Ov020_GetCopyCardId(int copy);
extern int Card_GetFrame(int id);
extern int Ov020_FindInHand(int player, int copy);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_AskYesNo(int text);
extern void Ov020_QueueShowHandCard(int player, int copy);

int Ov020_StartHeartOfTheUnderdog(Ov020Effect *effect, Ov020Effect *previous) {
    char text[0x100];
    u32 i;
    UnkEventDetail *detail;

    switch (gOv020_Chain.unk4AC) {
    case 0:
        Ov020_QueueSetSlotFlag(effect->player, effect->slot, 4, 0);
        if (func_ov020_0222b798(effect, previous) == 0) {
            return -1;
        }
        for (i = 0; i < gOv020_Chain.unk4C8; i++) {
            if (gOv020_Chain.unk4D0[i] == 0x19) {
                detail = &gOv020_Chain_EventDetails[i];
                if (detail->player == effect->player && Card_GetFrame(Ov020_GetCopyCardId(detail->copy)) == 0 &&
                    Ov020_FindInHand(effect->player, detail->copy) >= 0) {
                    effect->unk8 = detail->copy;
                    gOv020_Chain.unk4AC++;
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
        gOv020_Chain.unk4AC++;
        return 0;
    case 2:
        if (data_ov020_0228204c.unkA04 == 0) {
            return -1;
        }
        Ov020_QueueShowHandCard(effect->player, effect->unk8);
        gOv020_Chain.unk4AC++;
        return 0;
    }
    return 1;
}
