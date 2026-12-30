typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 unk4;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[3];
} Ov020Effect;

typedef struct {
    u8 pad0[0x4ac];
    int startState;
} UnkState;

typedef struct {
    u8 pad0[0xa28];
    int selectionPlayer;
    int selectedPlayer;
    int selectedArea;
    int selectedIndex;
} Unk_0228204c;

extern int gOv020_PlayerTypes[];
extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;

extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void func_ov020_021b8a00(int player, int text);
extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);
extern void func_ov020_0224e1c8(int player, int id, int (*filter)(Ov020Effect *effect, int player, int slot));
extern void func_ov020_0222c53c(int (*filter)(Ov020Effect *effect, int player, int slot));
extern int func_ov020_0222c4dc(void);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int func_ov020_021c6c60(int player, int slot);

int Ov020_StartSelectAndTributeMonster(void *record, Ov020Effect *previous) {
    Ov020Effect *effect = record;
    char prompt[0x200];
    int tributeId;
    int player, slot;

    switch (data_ov020_02280274.startState) {
    case 0:
        tributeId = 0;
        switch (effect->id) {
        case 0xfe0:
            tributeId = 0xfe0;
            break;
        case 0x167d:
            tributeId = 0xfc9;
            break;
        case 0x1713:
            tributeId = 0xfc9;
            break;
        }
        if (tributeId != 0) {
            Ov020_FormatText(prompt, 0x13, Card_GetName(tributeId));
            /* the text is a message number or the address of a string */
            func_ov020_021b8a00(effect->player, (int)prompt);
        } else {
            func_ov020_021b8a00(effect->player, 0x12);
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, 1, Ov020_EffectFitsSlot);
        } else {
            func_ov020_0222c53c(Ov020_EffectFitsSlot);
        }
        data_ov020_02280274.startState++;
        return 0;
    case 1:
        if (func_ov020_0222c4dc() != 0) {
            slot = data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex;
            player = data_ov020_0228204c.selectedPlayer;
            Ov020_TributeOwnSlot(player, slot);
            switch (effect->id) {
            case 0x14e4:
                effect->targets[0] = Ov020_GetSlotAttack(player, slot);
                effect->choiceCount++;
                break;
            case 0x1768:
                effect->targets[0] = func_ov020_021c6c60(player, slot) + 3;
                effect->choiceCount++;
                break;
            }
            return 1;
        }
        data_ov020_02280274.startState--;
        return 0;
    }
    return 0;
}
