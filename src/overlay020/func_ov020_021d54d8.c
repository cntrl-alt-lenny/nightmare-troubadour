typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021d5884(u16 a, u16 b);
extern void func_ov020_021d5660(int a, int b);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021d54d8(int player, u16 first, u16 second) {
    u16 firstId = func_ov020_021ca8b8(first & 0xff, (first >> 8) & 0xff)->id;
    u16 secondId = func_ov020_021ca8b8(second & 0xff, (second >> 8) & 0xff)->id;

    if (firstId == 0 || secondId == 0) {
        return;
    }
    func_ov020_021d5884(first, second);
    func_ov020_021d5884(second, first);
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x3d), first, second, 0);
    func_ov020_021d5660(first, second);
    func_ov020_021d5660(second, first);
}
