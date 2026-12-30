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

int func_ov020_021c25d4(int arg) {
    int player;
    int slot;

    for (player = 0; player < 2; player++) {
        for (slot = 5; slot < 10; slot++) {
            if (func_ov020_021ca8b8(player, slot)->unk0 != 0 &&
                    (~((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1) &
                     (func_ov020_021ca8b8(player, slot)->unkC &
                      ~((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1))) != 0 &&
                    func_ov020_021ca8b8(player, slot)->unk0 == 0x1358 &&
                    arg == func_ov020_021ca8b8(player, slot)->unk10) {
                return 1;
            }
        }
    }
    return 0;
}
