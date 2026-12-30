typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_GetSlotSpellCounterCount(int player, int slot);
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Card_GetSpellCounterLimit(int id);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov020_IsCardActiveAt(int a, int b, u32 c);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);

void Ov020_QueueChangeCappedCounters(int player, int slot, int change) {
    int count = Ov020_GetSlotSpellCounterCount(player, slot);
    int limit = Card_GetSpellCounterLimit(Ov020_GetSlot(player, slot)->id);

    if (limit == 0) {
        return;
    }
    if (change > 0) {
        if (count < limit) {
            Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x3b), (u16)slot, (u16)change, 0);
        }
        if (Ov020_IsCardActiveAt(player, slot, 0x1817) != 0 && count + change == 5) {
            Ov020_QueueAddSlotEffect(player, slot, Ov020_GetSlot(player, slot)->id,
                    (u16)(((u8)((data_ov020_0228204c.turnPlayer == player) + 1) << 4) | 2), 0);
        }
        if (Ov020_IsCardActiveAt(player, slot, 0x16de) != 0 && count < 4 && count + change >= 4) {
            func_ov020_021e04ec((((unsigned int)player << 31) & 0x80000000) | 0x200000 |
                                        (((u32)slot << 16) & 0x1f0000) |
                                        (Ov020_GetSlot(player, slot)->id & 0xffff),
                    (u16)(Ov020_GetSlot(player, slot)->player +
                          Ov020_GetSlot(player, slot)->index * 2),
                    0);
        }
    } else if (count > 0) {
        Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x3b), (u16)slot, (u16)-change, 1);
    }
}
