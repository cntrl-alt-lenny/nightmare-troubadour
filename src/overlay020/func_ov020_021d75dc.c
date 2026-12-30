typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u32 unk4[5];
} Ov020Effect;

extern u32 Ov020_MoveSlotsByEffect(Ov020Effect *effect, u32 mask, int kind, int flags);

int func_ov020_021d75dc(int player, int slot) {
    Ov020Effect effect = {0};
    u32 mask = 1 << (slot + player * 16);

    effect.player = player;
    return (mask & Ov020_MoveSlotsByEffect(&effect, mask, 0xe, 0x20)) != 0;
}
