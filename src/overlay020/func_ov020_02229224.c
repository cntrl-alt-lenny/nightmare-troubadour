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

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern void Ov020_QueueSetSlotCounter(int player, int slot, int value);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern void Ov020_QueueLoseLifePointsByEffect(int player, int amount, int byOpponent, u16 cardId);

int func_ov020_02229224(void) {
    int changed = 0;
    int pass;
    int player;
    int slot;
    int id;
    int affected;

    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0228204c.unk9B0 ^ pass;
        for (slot = 5; slot < 10; slot++) {
            id = Ov020_GetSlot(player, slot)->unk0;
            if (id == 0x14bf && Ov020_GetSlot(player, slot)->unk10 != 0) {
                Ov020_QueueSetSlotCounter(player, slot, 0);
                if (~((Ov020_GetSlot(player, slot)->unk14 >> 1) & 1) &
                        (Ov020_GetSlot(player, slot)->unkC &
                         ~((Ov020_GetSlot(player, slot)->unk14 >> 5) & 1))) {
                    affected = data_ov020_0228204c.unk9B0;
                    func_ov020_021ddc08(player, id, slot);
                    Ov020_QueueLoseLifePointsByEffect(affected,
                            ((Ov020_GetSlot(player, slot)->unk10 >> (affected * 8)) & 0xff) * 500,
                            affected != player, 0x1717);
                    affected ^= 1;
                    Ov020_QueueLoseLifePointsByEffect(affected,
                            ((Ov020_GetSlot(player, slot)->unk10 >> (affected * 8)) & 0xff) * 500,
                            affected != player, 0x1717);
                    changed = 1;
                }
            }
        }
    }
    return changed;
}
