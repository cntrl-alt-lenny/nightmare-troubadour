typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 pad12;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern void Ov020_QueueSetSlotCounter(int player, int slot, int value);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern void Ov020_QueueLoseLifePointsByEffect(int player, int amount, int byOpponent, u16 cardId);

int func_ov020_02229940(void) {
    int changed = 0;
    int player, slot, i, amount, other;
    int id;

    for (i = 0; i < 2; i++) {
        player = data_ov020_0228204c.unk9b0 ^ i;
        other = 1 - player;
        for (slot = 0; slot <= 4; slot++) {
            id = Ov020_GetSlot(player, slot)->unk0;
            amount = Ov020_GetSlot(player, slot)->unk10;
            if (id == 0x144d && amount != 0) {
                Ov020_QueueSetSlotCounter(player, slot, 0);
                if (~((Ov020_GetSlot(player, slot)->unk14 >> 1) & 1) &
                        (Ov020_GetSlot(player, slot)->unkC &
                         ~((Ov020_GetSlot(player, slot)->unk14 >> 5) & 1))) {
                    func_ov020_021ddc08(player, id, slot);
                    /* The outer loop counter is reused here, as in the original. */
                    for (i = 0; i < amount; i++) {
                        Ov020_QueueLoseLifePointsByEffect(other, 500, 1, 0x144d);
                    }
                    changed = 1;
                }
            }
        }
    }
    return changed;
}
