typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c63d4(int player, int slot, int attribute);

int func_ov020_021c40b4(int player, int attribute, int exceptSlot) {
    int slot;
    int count = 0;

    for (slot = 0; slot < 5; slot++) {
        if (slot != exceptSlot
                && func_ov020_021ca8b8(player, slot)->unk0 != 0
                && func_ov020_021ca8b8(player, slot)->unkC != 0
                && func_ov020_021c63d4(player, slot, attribute) != 0) {
            count++;
        }
    }
    return count;
}
