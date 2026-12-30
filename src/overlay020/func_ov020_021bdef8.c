typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_021bdef8(int copy) {
    int player;
    int slot;

    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 10; slot++) {
            if (func_ov020_021ca8b8(player, slot)->unk0 != 0
                && copy == func_ov020_021ca8b8(player, slot)->unk0_13
                              + func_ov020_021ca8b8(player, slot)->unk0_22 * 2) {
                return (u16)((u8)player | ((u8)slot << 8));
            }
        }
    }
    return -1;
}
