typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 13;
    u16 targetCount : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[6];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x4b0];
    int unk4b0;
} UnkState;

typedef struct {
    u8 pad0[0xa04];
    int unkA04;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern int gOv020_PlayerTypes[];
extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern u32 Ov020_FindCard(u32 copy);
extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern void Ov020_AppendEffectChoice(Ov020Effect *effect, u16 value);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_AskYesNo(int text);

int Ov020_ChooseLinkedCopyFromEffect(Ov020Effect *effect) {
    char text[0x100];
    int copy;
    int id;
    u32 found;

    switch (data_ov020_02280274.unk4b0) {
    case 0:
        effect->choiceCount = effect->targetCount = 0;
        copy = Ov020_GetSlotEffectValue(effect->player, 0xb, 0x1415);
        if (copy >= 0) {
            found = Ov020_FindCard(copy);
            id = Ov020_GetCardWord((u8)found, (u8)((u16)found >> 8), (u16)(found >> 16))->id;
            Ov020_AppendEffectChoice(effect, (u16)copy);
            Ov020_QueueRemoveSlotEffect(effect->player, 0xb, effect->id, 0);
        } else {
            return -1;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.unkA04 = 1;
        } else {
            Ov020_FormatText(text, 0x35, Card_GetName(id));
            Ov020_AskYesNo((int)text);
        }
        data_ov020_02280274.unk4b0++;
        return 0;
    case 1:
        if (data_ov020_0228204c.unkA04 != 0) {
            return 1;
        }
        return -1;
    default:
        return 1;
    }
}
