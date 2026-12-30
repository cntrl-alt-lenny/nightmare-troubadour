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
extern int func_0202bf88(int id);

int func_ov020_021c3d90(int player) {
    int slot;
    int count = 0;

    for (slot = 0; slot < 5; slot++) {
        if (func_ov020_021ca8b8(player, slot)->unkC != 0 &&
                func_0202bf88(func_ov020_021ca8b8(player, slot)->unk0) != 0) {
            count++;
        }
    }
    return count;
}
