typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 pad12;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c6474(int player, int slot);

int func_ov020_021c303c(int player) {
    int slot;

    for (slot = 0; slot < 5; slot++) {
        if (func_ov020_021ca8b8(player, slot)->unk0 != 0 &&
                func_ov020_021ca8b8(player, slot)->unkC != 0) {
            int kind;

            if (func_ov020_021ca8b8(player, slot)->unk0 == 0x18c7) {
                return 0;
            }
            kind = func_ov020_021c6474(player, slot);
            if (kind != 3 && kind != 4 && kind != 5) {
                return 0;
            }
        }
    }
    return 1;
}
