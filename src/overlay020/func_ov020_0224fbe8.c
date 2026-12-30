typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_0202b314(int id);

int func_ov020_0224fbe8(int player, int slot) {
    if (func_0202b314(func_ov020_021ca8b8(player, slot)->unk0) != 0) {
        if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
            return 1;
        }
    }
    return 0;
}
