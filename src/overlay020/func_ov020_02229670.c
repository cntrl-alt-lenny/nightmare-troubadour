typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 targetCount : 3;
    u16 unk6;
    u32 unk8[4];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021bea3c(int player, int slot);
extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021d74d4(Ov020Effect *effect, int player, int slot, int toPlayer, int toSlot);
extern void func_ov020_021da788(int player, int slot, int bit, int enabled);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);
extern int Ov020_FindFreeSpellZone(int player);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int func_ov020_02229670(void) {
    int pass;
    int player;
    int slot;
    int id;
    int reservation;
    int backSlot;

    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0228204c.unk9B0 ^ pass;
        for (slot = 0; slot <= 4; slot++) {
            id = func_ov020_021ca8b8(player, slot)->id;
            if (func_ov020_021bea3c(player, slot)) {
                reservation = Ov020_GetSlotEffectValue(player, slot, 0x1472);
                if ((u8)reservation == player) {
                    Ov020Effect effect = {0};

                    backSlot = (u8)((u16)reservation >> 8);
                    effect.id = id;
                    effect.copy = (u16)(func_ov020_021ca8b8(player, slot)->player
                            + (func_ov020_021ca8b8(player, slot)->index << 1));
                    effect.player = (u16)player;
                    effect.slot = (u16)slot;
                    effect.category = 1;
                    if (backSlot < 0 || func_ov020_021ca8b8(player, backSlot)->id != 0) {
                        Ov020_DestroySlot(&effect, player, slot);
                        return 1;
                    }
                    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
                        func_ov020_021d74d4(&effect, player, slot, player, backSlot);
                        func_ov020_021da788(player, backSlot, 0x13, 1);
                        return 1;
                    }
                    if ((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1) {
                        func_ov020_021d74d4(&effect, player, slot, player, backSlot);
                        return 1;
                    }
                } else {
                    Ov020_QueueRemoveSlotEffect(player, slot, 0x1472, 1);
                    Ov020_QueueAddSlotEffect(player, slot, 0x1472, 5,
                            (u16)((u8)player | ((u8)(Ov020_FindFreeSpellZone(player) < 0
                                    ? 0 : Ov020_FindFreeSpellZone(player)) << 8)));
                }
            }
        }
    }
    return 0;
}
