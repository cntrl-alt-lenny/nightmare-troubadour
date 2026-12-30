typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x9e8];
    u32 unk9E8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
/* Defined with three parameters, but this caller passes a fourth argument. */
extern int func_ov020_021bc19c(int player, int slot, int effectId, int value);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern void Ov020_QueueUpdateEffectNodeToClear(int player, int slot, int effectId, int value);

int func_ov020_02234948(int turnPlayer) {
    while (data_ov020_0228204c.unk9E8 < 2) {
        int player = turnPlayer ^ data_ov020_0228204c.unk9E8;
        int copy = func_ov020_021bc19c(player, 0xb, 0x14e2, 1);

        if (copy > 0) {
            func_ov020_021e04ec((((unsigned int)player << 31) & 0x80000000) | 0xa5014e2, (u16)copy, 0);
            Ov020_QueueUpdateEffectNodeToClear(player, 0xb, 0x14e2, copy);
            return 0;
        }
        data_ov020_0228204c.unk9E8++;
    }
    return 1;
}
