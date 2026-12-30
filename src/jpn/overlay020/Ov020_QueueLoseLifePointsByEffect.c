typedef unsigned short u16;
typedef unsigned int u32;

typedef union {
    struct {
        u32 amount : 16;
        u32 player : 1;
    } bits;
    u32 packed;
} LifePointEvent;

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_022267e4(int player);
extern void func_ov020_0221ea74(int event, u32 packed);

void Ov020_QueueLoseLifePointsByEffect(int player, int amount, int byOpponent, u16 cardId) {
    LifePointEvent event;

    if (amount == 0) {
        return;
    }
    if (byOpponent != 0 && Ov020_SlotHasEffect(player, 11, 0x1805) != 0) {
        return;
    }
    if (Ov020_SlotHasEffect(player, 11, 0x1850) != 0) {
        return;
    }
    if (amount > 0xffff) {
        amount = 0xffff;
    }
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x24), (u16)amount, 0, 0);
    if (cardId != 0x159b) {
        func_ov020_022267e4(player);
    }
    event.bits.player = player;
    event.bits.amount = amount;
    func_ov020_0221ea74(0x10, event.packed);
}
