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

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c4a40(int a, int b, u32 c);
extern int func_ov020_021eef38(u32 packed, int copy, int value);
extern void func_ov020_02238d8c(int player, int id);
extern void func_ov020_021dff9c(u32 packed, int copy);

int func_ov020_0223769c(int player, int card) {
    if (data_ov020_0228204c.unk9E8 == 0) {
        data_ov020_0228204c.unk9E8 = 5;
        while (data_ov020_0228204c.unk9E8 < 10) {
            int slot = data_ov020_0228204c.unk9E8;

            if (func_ov020_021c4a40(player, slot, card) != 0) {
                if (func_ov020_021eef38((((unsigned int)player << 31) & 0x80000000) | 0x4200000
                                    | ((slot << 16) & 0x1f0000) | (card & 0xffff),
                            (u16)(func_ov020_021ca8b8(player, slot)->player
                                    + (func_ov020_021ca8b8(player, slot)->index << 1)),
                            0) != 0) {
                    func_ov020_02238d8c(player, card);
                    return 0;
                }
            }
            data_ov020_0228204c.unk9E8++;
        }
    } else if (data_ov020_02282a4c.unk6c != 0) {
        int slot = data_ov020_0228204c.unk9E8;
        int id = func_ov020_021ca8b8(player, slot)->id;

        func_ov020_021dff9c((((unsigned int)player << 31) & 0x80000000) | 0x4200000
                        | ((slot << 16) & 0x1f0000) | (id & 0xffff),
                (u16)(func_ov020_021ca8b8(player, slot)->player
                        + (func_ov020_021ca8b8(player, slot)->index << 1)));
        data_ov020_0228204c.unk9E8 = 0;
        return 0;
    }
    return 1;
}
