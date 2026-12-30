typedef unsigned int u32;
typedef unsigned short u16;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021d5884(u16 a, u16 b);
extern void func_ov020_021d5660(int a, int b);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021d55b8(u16 source, u16 destination) {
    int sourcePlayer = source & 0xff;
    int sourceSlot = (source >> 8) & 0xff;
    int targetPlayer = destination & 0xff;
    int targetSlot = (destination >> 8) & 0xff;

    if (func_ov020_021ca8b8(sourcePlayer, sourceSlot)->id == 0) {
        return;
    }
    if (func_ov020_021ca8b8(targetPlayer, targetSlot)->id != 0) {
        return;
    }
    func_ov020_021d5884(source, destination);
    Ov020_QueueCommand((u16)((sourcePlayer ? 0x8000 : 0) | 0x3c), source, destination, 0);
    func_ov020_021d5660(source, destination);
}
