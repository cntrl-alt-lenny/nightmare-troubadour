typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9e8];
    u32 unk9E8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Ov020_IsCardActiveAt(int a, int b, u32 c);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);

int func_ov020_022346c0(int turnPlayer) {
    while (data_ov020_0228204c.unk9E8 < 10) {
        u32 index = data_ov020_0228204c.unk9E8;
        int player = turnPlayer ^ (index / 5);
        int slot = index % 5 + 5;
        int id = Ov020_GetSlot(player, slot)->id;

        if (Ov020_IsCardActiveAt(player, slot, 0x17f8) != 0) {
            func_ov020_021e04ec((((unsigned int)player << 31) & 0x80000000) | 0xa000000
                            | (((player ^ turnPlayer) << 24) & 0x1000000) | 0x200000
                            | ((slot << 16) & 0x1f0000) | (id & 0xffff),
                    (u16)(Ov020_GetSlot(player, slot)->player
                            + (Ov020_GetSlot(player, slot)->index << 1)),
                    0);
            data_ov020_0228204c.unk9E8++;
            return 0;
        }
        data_ov020_0228204c.unk9E8++;
    }
    return 1;
}
