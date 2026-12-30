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
extern int func_ov020_021c4a40(int a, int b, u32 c);

int func_ov020_021c3f48(int player, u32 arg1, int arg2) {
    int slot;
    int count = 0;

    for (slot = 0; slot < 5; slot++) {
        if (func_ov020_021ca8b8(player, slot)->unk0 != 0 &&
                func_ov020_021c4a40(player, slot, arg1) != 0 &&
                arg2 == func_ov020_021ca8b8(player, slot)->unk8) {
            count++;
        }
    }
    return count;
}
