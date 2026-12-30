typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x9e8];
    u32 unk9E8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern u32 Ov020_FindCard(u32 copy);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);

int func_ov020_02234a8c(int turnPlayer) {
    while (data_ov020_0228204c.unk9E8 < 2) {
        int player = turnPlayer ^ data_ov020_0228204c.unk9E8;
        int copy = Ov020_GetSlotEffectValue(player, 0xb, 0x1466);

        if (copy > 0) {
            if ((((u16)Ov020_FindCard(copy) >> 8) & 0xff) == 0xe) {
                func_ov020_021e04ec((((unsigned int)player << 31) & 0x80000000) | 0xa4e1466, (u16)copy, 0);
            }
            Ov020_QueueRemoveSlotEffect(player, 0xb, 0x1466, 0);
            return 0;
        }
        data_ov020_0228204c.unk9E8++;
    }
    return 1;
}
