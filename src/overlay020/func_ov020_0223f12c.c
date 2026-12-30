typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef int (*TargetFilter)(int player, int area, int index);

typedef struct {
    u32 player : 1;
    u32 unk0_1 : 8;
    u32 card : 15;
    u32 unk0_24 : 8;
    u32 pad4;
    u8 unk8;
    u8 pad9[3];
    u16 unkC[4];
    u8 unk14;
} Ov020Summon;

typedef struct {
    u8 pad0[0xa2c];
    int selectedPlayer;
    int selectedArea;
    int selectedIndex;
} Unk_0228204c;

extern Ov020Summon data_ov020_0227f840;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;

extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0222c5a4(TargetFilter filter);
extern int func_ov020_0222c4dc(void);
extern int func_ov020_02240398(int player, int area, int index);
extern void func_ov020_0224dcf4(int player, int cardId, TargetFilter filter);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

int func_ov020_0223f12c(void) {
    char message[256];
    char templateText[256];
    int player;
    int slot;

    switch (data_ov020_0227f840.unk14) {
    case 0:
        if (gOv020_PlayerTypes[data_ov020_0227f840.player] == 1) {
            func_ov020_0224dcf4(data_ov020_0227f840.player, data_ov020_0227f840.card, func_ov020_02240398);
        } else {
            Ov020_FormatText(templateText, 0xda, Card_GetName(0x13e5));
            Ov020_FormatText(message, (int)templateText, Card_GetName(0x13e7));
            func_ov020_021b8a00(data_ov020_0227f840.player, (int)message);
            func_ov020_0222c5a4(func_ov020_02240398);
        }
        data_ov020_0227f840.unk14++;
        return 0;
    case 1:
        if (func_ov020_0222c4dc() == 0) {
            return -1;
        }
        player = data_ov020_0228204c.selectedPlayer;
        slot = data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex;
        Ov020_StartScreenCommand(0x28, player, slot, 0);
        data_ov020_0227f840.unk8 = 1;
        data_ov020_0227f840.unkC[0] = (u8)player | ((u8)slot << 8);
        data_ov020_0227f840.unk14++;
        return 0;
    case 2:
        if (gOv020_PlayerTypes[data_ov020_0227f840.player] == 1) {
            func_ov020_0224dcf4(data_ov020_0227f840.player, data_ov020_0227f840.card, func_ov020_02240398);
        } else {
            func_ov020_021b8a00(data_ov020_0227f840.player, 4);
            func_ov020_0222c5a4(func_ov020_02240398);
        }
        data_ov020_0227f840.unk14++;
        return 0;
    case 3:
        if (func_ov020_0222c4dc() != 0) {
            player = data_ov020_0228204c.selectedPlayer;
            slot = data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex;
            Ov020_StartScreenCommand(0x28, player, slot, 0);
            data_ov020_0227f840.unk8 = 2;
            data_ov020_0227f840.unkC[1] = (u8)player | ((u8)slot << 8);
            return 1;
        }
        data_ov020_0227f840.unk14 = 0;
        Ov020_StartScreenCommand(0x29, 0, 0, 0);
        return 0;
    }
    return 0;
}
