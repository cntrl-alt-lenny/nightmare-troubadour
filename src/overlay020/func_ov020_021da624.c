typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} Unk_021ca8b8;

typedef struct Ov020Node {
    u16 unk0;
    u16 unk2_0 : 4;
    u16 unk2_4 : 4;
    u16 unk2_8 : 8;
    u16 unk4;
    u16 unk6;
} Ov020Node;

typedef union {
    u32 raw;
    struct {
        u32 unk0_0 : 8;
        u32 unk0_8 : 1;
        u32 unk0_9 : 23;
    } bits;
} UnkEvent;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);

int func_ov020_021da624(Ov020Node *node, UnkEvent *event) {
    if (node->unk2_0 == 10) {
        int player = node->unk0 & 0xff;
        int slot = (node->unk0 >> 8) & 0xff;

        if (player != event->bits.unk0_8) {
            if (func_ov020_021ca8b8(player, slot)->unk0_0 == 0x18d1) {
                func_ov020_021e04ec((((unsigned int)player << 31) & 0x80000000) | 0x2c4e18d1,
                                    (u16)(func_ov020_021ca8b8(player, slot)->unk0_22 * 2 +
                                          func_ov020_021ca8b8(player, slot)->unk0_13),
                                    event->raw);
            }
        }
    }
    return 0;
}
