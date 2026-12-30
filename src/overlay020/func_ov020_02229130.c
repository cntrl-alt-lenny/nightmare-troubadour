typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
} Unk_0228204c;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_0228204c data_ov020_0228204c;

extern int func_ov020_021c4a40(int a, int b, u32 c);
extern int Ov020_GetEquippedSlot(int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);

int func_ov020_02229130(void) {
    int player;
    int slot;
    int pass;

    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0228204c.unk9B0 ^ pass;
        for (slot = 0; slot <= 4; slot++) {
            if (func_ov020_021c4a40(player, slot, 0x14fc) != 0) {
                int target = Ov020_GetEquippedSlot(player, slot);

                if (target != 0xffff) {
                    int targetPlayer;
                    int targetSlot;

                    targetSlot = (u8)((u16)target >> 8);
                    targetPlayer = (u8)target;

                    if (func_ov020_021ca8b8(targetPlayer, targetSlot)->unk0 != 0 &&
                            func_ov020_021ca8b8(targetPlayer, targetSlot)->unkC == 0) {
                        Ov020_DestroySlotBySourceId(player, slot, 0, 0);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
