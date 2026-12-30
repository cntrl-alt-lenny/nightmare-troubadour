typedef unsigned char u8;
typedef unsigned short u16;

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021d66e0(int player, int slot, int node, u16 kind, u16 value) {
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x37),
            (u16)((u8)slot | ((u8)node << 8)), kind, value);
}
