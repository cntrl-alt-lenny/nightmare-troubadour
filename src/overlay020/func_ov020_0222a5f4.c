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
    u16 unk10;
    u16 chain;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_0228204c data_ov020_0228204c;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c4a40(int a, int b, u32 c);
extern int func_ov020_021bce70(int player, int slot, int sourceId);
extern int func_ov020_021c2dfc(int player, int slot);
extern int func_ov020_021c45c8(int player, int cardId);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern void Ov020_QueueShowActiveCardEffects(int player, int cardId);
extern unsigned int Ov020_DestroySlotsBySourceCardId(int player, int sourceCardId, int mask);

int func_ov020_0222a5f4(void) {
    int pass;
    int player;
    int slot;

    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0228204c.unk9B0 ^ pass;
        for (slot = 0; slot < 5; slot++) {
            func_ov020_021ca8b8(player, slot);
            if (func_ov020_021c4a40(player, slot, 0x1343)) {
                int duplicates = 0;
                int targetPlayer;
                int targetSlot;

                for (targetPlayer = 0; targetPlayer < 2; targetPlayer++) {
                    for (targetSlot = 0; targetSlot < 5; targetSlot++) {
                        if (func_ov020_021ca8b8(targetPlayer, targetSlot)->unk0 != 0 &&
                                func_ov020_021ca8b8(targetPlayer, targetSlot)->unkC != 0 &&
                                func_ov020_021bce70(targetPlayer, targetSlot, 0x1343) == 0) {
                            if (func_ov020_021c2dfc(targetPlayer, targetSlot)) {
                                duplicates |= 1 << (targetSlot + targetPlayer * 16);
                            } else {
                                Ov020_QueueAddSlotEffect(targetPlayer, targetSlot,
                                        (u8)player | ((u8)slot << 8), 9, 0);
                            }
                        }
                    }
                }
                if (duplicates) {
                    int side = data_ov020_0228204c.unk9B0 ^
                            (func_ov020_021c45c8(data_ov020_0228204c.unk9B0, 0x1343) == 0);

                    Ov020_QueueShowActiveCardEffects(-1, 0x1343);
                    Ov020_DestroySlotsBySourceCardId(side, 0x1343, duplicates);
                    return 1;
                }
                return 0;
            }
        }
    }
    return 0;
}
