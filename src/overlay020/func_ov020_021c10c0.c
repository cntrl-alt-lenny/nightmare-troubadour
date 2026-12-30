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
extern int func_ov020_021c2d98(int cardId);
extern int func_ov020_021c4a40(int a, int b, u32 c);

int func_ov020_021c10c0(int player) {
    int slot;

    for (slot = 0; slot < 5; slot++) {
        if (func_ov020_021ca8b8(player, slot)->unk0 != 0) {
            if (func_ov020_021c2d98(0x10f4) == 0 || func_ov020_021c4a40(player, slot, 0x13cd) == 0) {
                return 1;
            }
        }
    }
    return 0;
}
