typedef unsigned char u8;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern void func_ov020_0224839c(int player, int slot, int *stats);
extern void func_ov020_02248210(int player, int slot, int *stats);

void func_ov020_022481d4(int player, int slot, int *stats) {
    if (data_ov020_0228204c.unk9b0 == player) {
        func_ov020_0224839c(player, slot, stats);
    } else {
        func_ov020_02248210(player, slot, stats);
    }
}
