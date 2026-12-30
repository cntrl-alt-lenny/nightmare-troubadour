typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 13;
    u16 unk2_14 : 1;
    u16 unk2_15 : 1;
} Ov020Effect;

extern u32 Ov020_MoveSlotsByEffect(Ov020Effect *effect, u32 mask, int kind, int flags);

int func_ov020_021d74d4(Ov020Effect *effect, int player, int slot, int otherPlayer, int kind) {
    int mask = 1 << (slot + player * 16);

    return (Ov020_MoveSlotsByEffect(effect, mask, kind, player != otherPlayer ? 0x20000 : 0)
            & mask) != 0;
}
