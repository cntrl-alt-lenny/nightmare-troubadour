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
extern int func_ov020_021c63d4(int player, int slot, int attribute);

int func_ov020_02229f60(int player) {
    int slot;

    for (slot = 0; slot <= 4; slot++) {
        if (func_ov020_021ca8b8(player, slot)->unk0 != 0 && func_ov020_021ca8b8(player, slot)->unkC != 0) {
            if (func_ov020_021c63d4(player, slot, 1) == 0) {
                return 1;
            }
        }
    }
    return 0;
}
