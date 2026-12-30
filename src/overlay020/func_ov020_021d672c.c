typedef unsigned char u8;
typedef unsigned short u16;

extern int func_ov020_021bc2ac(int player, int slot, int effectId, int value);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021d672c(int player, int slot, int effectId, int value) {
    int node = func_ov020_021bc2ac(player, slot, effectId, value);

    if (node == 0) {
        return;
    }
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x37), (u16)((u8)slot | ((u8)node << 8)), 0, 0);
}
