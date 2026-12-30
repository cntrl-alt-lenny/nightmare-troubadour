typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021d3e7c(int player, int slot, int disabled);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021d43d0(int player, int area, int copy) {
    if (area <= 10) {
        if (copy == func_ov020_021ca8b8(player, area)->player + (func_ov020_021ca8b8(player, area)->index << 1)) {
            func_ov020_021d3e7c(player, area, 1);
        }
    }
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x42), (u16)area, (u16)copy, 0);
}
