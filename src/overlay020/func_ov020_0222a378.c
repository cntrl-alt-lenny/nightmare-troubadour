typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern void func_ov020_021d3e0c(int player, int slot, int amount);

void func_ov020_0222a378(int side, int count) {
    int player;
    int slot;
    int amount = count << (side * 8);

    for (player = 0; player < 2; player++) {
        for (slot = 5; slot < 10; slot++) {
            if (Ov020_GetSlot(player, slot)->unk0 == 0x1361) {
                if (~((Ov020_GetSlot(player, slot)->unk14 >> 1) & 1) &
                        (Ov020_GetSlot(player, slot)->unkC &
                         ~((Ov020_GetSlot(player, slot)->unk14 >> 5) & 1))) {
                    func_ov020_021d3e0c(player, slot, amount);
                }
            }
        }
    }
}
