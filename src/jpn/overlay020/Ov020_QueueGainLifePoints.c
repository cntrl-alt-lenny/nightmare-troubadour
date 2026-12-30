typedef unsigned short u16;
typedef unsigned int u32;

typedef union {
    struct {
        u32 amount : 16;
        u32 player : 1;
        u32 unk0_17 : 15;
    } bits;
    u32 packed;
} LifePointEvent;

extern int func_ov020_021c23c8(int player, int cardId);
extern void Ov020_QueueShowActiveCardEffects(int player, u16 cardId);
extern void Ov020_QueueLoseLifePointsByEffect(int player, int amount, int byOpponent, u16 cardId);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_0221ea74(int event, u32 details);
extern void func_ov020_022276c4(int player);

void Ov020_QueueGainLifePoints(int player, int amount) {
    int other;
    LifePointEvent event;

    if (amount == 0) {
        return;
    }
    other = 1 - player;
    if (func_ov020_021c23c8(other, 0x1256) != 0) {
        Ov020_QueueShowActiveCardEffects(other, 0x1256);
        Ov020_QueueLoseLifePointsByEffect(player, amount, 1, 0x1256);
        return;
    }
    if (amount > 0xffff) {
        amount = 0xffff;
    }
    Ov020_QueueCommand((player != 0 ? 0x8000 : 0) | 0x23, amount, 4, 0);
    /* Only bits 0 to 16 are supplied. The upper 15 bits are unspecified. */
    event.bits.player = player;
    event.bits.amount = amount;
    func_ov020_0221ea74(0x11, event.packed);
    func_ov020_022276c4(player);
}
