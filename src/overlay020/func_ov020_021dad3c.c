typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x9a8];
    u32 unk9a8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021dad3c(int player) {
    u32 seed = data_ov020_0228204c.unk9a8;

    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x4c), (u16)seed, (u16)(seed >> 16), 0);
}
