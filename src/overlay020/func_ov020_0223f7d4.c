typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 player : 1;
    u32 unk0_1 : 8;
    u32 card : 15;
    u32 unk0_24 : 8;
    u8 pad4[4];
    u8 count;
    u8 pad9[3];
    u16 list[3];
    u16 unk12;
    u8 phase;
} Ov020Summon;

typedef struct {
    u8 pad0[0xa2c];
    int selectedPlayer;
    int selectedArea;
    int selectedIndex;
} Unk_0228204c;

typedef int (*TargetFilter)(int player, int area, int index);

extern Ov020Summon data_ov020_0227f840;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern void func_ov020_0224dcf4(int player, int cardId, TargetFilter filter);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0222c5a4(TargetFilter filter);
extern int func_ov020_0222c4dc(void);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int func_ov020_02240cc4(int player, int area, int index);

int func_ov020_0223f7d4(void) {
    char message[256];
    char buffer[256];

    switch (data_ov020_0227f840.phase) {
    case 0:
        if (gOv020_PlayerTypes[data_ov020_0227f840.player] == 1) {
            func_ov020_0224dcf4(data_ov020_0227f840.player, data_ov020_0227f840.card, func_ov020_02240cc4);
        } else {
            Ov020_FormatText(buffer, 0xd1, Card_GetName(data_ov020_0227f840.card));
            Ov020_FormatText(message, (int)buffer, Card_GetName(0x10bc));
            func_ov020_021b8a00(data_ov020_0227f840.player, (int)message);
            func_ov020_0222c5a4(func_ov020_02240cc4);
        }
        data_ov020_0227f840.phase++;
        return 0;
    case 1: {
        int player;
        int slot;
        if (!func_ov020_0222c4dc()) {
            return -1;
        }
        player = data_ov020_0228204c.selectedPlayer;
        slot = data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex;
        Ov020_StartScreenCommand(0x28, player, slot, 0);
        data_ov020_0227f840.count = 1;
        data_ov020_0227f840.list[0] = (u8)player | ((u8)slot << 8);
        return 1;
    }
    }
    return 0;
}
