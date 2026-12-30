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
extern void func_ov020_021ca1e4(int player, int bit, int enabled);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled) {
    if (enabled != ((func_ov020_021ca8b8(player, 0xb)->unk14 >> bit) & 1)) {
        func_ov020_021ca1e4(player, bit, enabled);
        Ov020_QueueCommand((player ? 0x8000 : 0) | 0x21, bit, enabled, 0);
    }
}
