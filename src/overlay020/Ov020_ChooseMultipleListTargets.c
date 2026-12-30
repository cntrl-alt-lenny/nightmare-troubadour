typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 13;
    u16 targetCount : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[6];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u8 pad0[0x4b0];
    int choiceState;
    int unk4b4;
} UnkState;

typedef struct {
    u8 pad0[0xa04];
    u32 unkA04;
} Unk_0228204c;

extern UnkState gOv020_Chain;
extern Unk_0228204c data_ov020_0228204c;

extern int func_ov020_0222b798(Ov020Effect *effect, Ov020Effect *previous);
extern void Ov020_FormatDialogNumber(char *destination, const char *format, int value);
extern void Ov020_ShowPrompt(int player, int text);
extern void Ov020_OpenCardList(int player, int mode, int card, int filter);
extern UnkCard *Ov020_GetListCardByOrder(int index);
extern void Ov020_SelectListCardByOrder(int index);
extern int func_ov020_021b9e3c(void);
extern void Ov020_QueueShowTargetCopy(int player, int area, int value);
extern void Ov020_AppendEffectChoice(Ov020Effect *effect, u16 value);

int Ov020_ChooseMultipleListTargets(Ov020Effect *effect, Ov020Effect *previous) {
    char prompt[256];
    int listMode;
    int message = 0x37;
    UnkCard *chosen;

    switch (effect->id) {
    case 0x1359:
        listMode = 0x2a;
        break;
    case 0x16d6:
        listMode = 8;
        message = 0x116;
        break;
    case 0x148b:
    case 0x1714:
    case 0x17f1:
        listMode = 8;
        break;
    case 0x1630:
    case 0x16a8:
    case 0x17f7:
        message = 0x5e;
        listMode = 8;
        break;
    }
    switch (gOv020_Chain.choiceState) {
    case 0:
        effect->targetCount = 0;
        effect->choiceCount = effect->targetCount;
        if (!func_ov020_0222b798(effect, previous)) {
            return 1;
        }
        /* The format is a message number here. */
        Ov020_FormatDialogNumber(prompt, (const char *)message, listMode - 6);
        Ov020_ShowPrompt(effect->player, (int)prompt);
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        Ov020_OpenCardList(effect->player, listMode, effect->id, 0);
        gOv020_Chain.choiceState++;
        gOv020_Chain.unk4b4 = 0;
        return 0;
    case 2:
        if (gOv020_Chain.unk4b4++ < data_ov020_0228204c.unkA04) {
            chosen = Ov020_GetListCardByOrder(gOv020_Chain.unk4b4);
            Ov020_SelectListCardByOrder(gOv020_Chain.unk4b4);
            Ov020_QueueShowTargetCopy(chosen->player, func_ov020_021b9e3c(),
                    chosen->player + chosen->index * 2);
            Ov020_AppendEffectChoice(effect, chosen->player + chosen->index * 2);
            return 0;
        }
        gOv020_Chain.choiceState++;
        return 0;
    }
    return 1;
}
