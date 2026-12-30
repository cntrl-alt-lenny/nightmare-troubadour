typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x9b4];
    u32 unk9B4;
    u8 pad9B8[0x4c];
    int unkA04;
    u8 padA08[0x10];
    int unkA18;
    u8 padA1C[8];
    int unkA24;
    int unkA28;
    int unkA2C;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

extern void func_ov020_021b8a00(int player, int text);
extern int Ov020_AskYesNo(int text);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_0222d28c(void) {
    switch (data_ov020_0228204c.unkA24) {
    case 0:
        if (data_ov020_0228204c.unk9B4 + 1 < 10) {
            func_ov020_021b8a00(data_ov020_0228204c.unkA28, 0x52);
            data_ov020_0228204c.unkA18 = 0;
            return;
        }
        Ov020_AskYesNo(6);
        data_ov020_0228204c.unkA24++;
        return;
    case 1:
        if (data_ov020_0228204c.unkA04 != 0) {
            Ov020_QueueCommand((data_ov020_0228204c.unkA2C != 0 ? 0x8000 : 0) | 0x22, 1, 0, 0);
        }
        data_ov020_0228204c.unkA18 = 0;
        return;
    }
}
