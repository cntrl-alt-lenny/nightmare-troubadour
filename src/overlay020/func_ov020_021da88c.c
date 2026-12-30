typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xf98];
    u32 unkF98;
} Unk_0228104c;

extern Unk_0228104c data_ov020_0228104c;

extern void Ov020_SetDuelFlag(int bit, int value);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021da88c(int bit, int value) {
    if (value == ((data_ov020_0228104c.unkF98 >> bit) & 1)) {
        return;
    }
    Ov020_SetDuelFlag(bit, value);
    Ov020_QueueCommand(9, (u16)bit, (u16)value, 0);
}
