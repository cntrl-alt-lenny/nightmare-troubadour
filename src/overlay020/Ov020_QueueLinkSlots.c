typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern void Ov020_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov020_QueueIncrementOrResetSlotCounter(int player, int slot, int value);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov020_IsCardActiveAt(int a, int b, u32 c);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern void func_ov020_02220e5c(int event, u32 details);

void Ov020_QueueLinkSlots(int player, u16 source, u16 target, int kind) {
    int sourcePlayer = source & 0xff;
    int sourceSlot = (source >> 8) & 0xff;
    int targetPlayer = target & 0xff;
    int targetSlot = (target >> 8) & 0xff;

    /* The original makes this call and does not use its result. */
    Ov020_GetSlot(targetPlayer, targetSlot);
    if (kind == 10) {
        if (Ov020_GetSlot(sourcePlayer, sourceSlot)->id == 0x13ea) {
            Ov020_QueueSetSlotCounter(sourcePlayer, sourceSlot, 1 - targetPlayer);
        }
        Ov020_QueueIncrementOrResetSlotCounter(sourcePlayer, sourceSlot, 0);
    }
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x41), source, target, (u16)kind);
    if (Ov020_IsCardActiveAt(targetPlayer, targetSlot, 0x13c3) != 0) {
        func_ov020_021e04ec(((targetPlayer << 31) & 0x80000000) | 0x30200000
                                    | ((targetSlot << 16) & 0x1f0000)
                                    | (Ov020_GetSlot(targetPlayer, targetSlot)->id & 0xffff),
                (u16)(Ov020_GetSlot(targetPlayer, targetSlot)->index * 2
                        + Ov020_GetSlot(targetPlayer, targetSlot)->player),
                source | (target << 16));
    }
    func_ov020_02220e5c(0x18, source | (target << 16));
}
