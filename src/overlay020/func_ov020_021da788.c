typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021ca198(int player, int slot, int bit, int enabled);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021da788(int player, int slot, int bit, int enabled) {
    if (enabled == ((func_ov020_021ca8b8(player, slot)->unk14 >> bit) & 1)) {
        return;
    }
    func_ov020_021ca198(player, slot, bit, enabled);
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x29), slot, bit, enabled);
}
