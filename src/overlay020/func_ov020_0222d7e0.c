typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x9ec];
    u32 unk9EC;
    int unk9F0;
    u8 pad9F4[0x64];
    int unkA58;
} Unk_0228204c;

typedef struct {
    int unk0;
    u8 pad4[0x10];
    int unk14;
    u8 pad18[4];
    int unk1C;
} Ov020Battle;

extern Unk_0228204c data_ov020_0228204c;
extern Ov020Battle gOv020_Battle;

extern void func_ov020_021da88c(int bit, int value);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int func_ov020_0222d8b4(int player);

int func_ov020_0222d7e0(int player, int setAttackUsed) {
    switch (data_ov020_0228204c.unkA58) {
    case 0:
        data_ov020_0228204c.unk9EC = 6;
        data_ov020_0228204c.unk9F0 = 1;
        func_ov020_021da88c(0, 1);
        if (setAttackUsed != 0) {
            Ov020_QueueCommand((gOv020_Battle.unk0 != 0 ? 0x8000 : 0) | 0x1a, gOv020_Battle.unk1C, 1, 0);
        }
        gOv020_Battle.unk14 = 1;
        data_ov020_0228204c.unkA58++;
        break;
    case 1:
        func_ov020_0222d8b4(player);
        return data_ov020_0228204c.unk9EC >= 9;
    }
    return 0;
}
