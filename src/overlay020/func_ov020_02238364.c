typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u8 pad4[0x4];
    u32 unk8;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9e8];
    u32 unk9E8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c4a40(int a, int b, u32 c);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern int Ov020_CountMonsters(int player);
/* Empty list: the definition takes four parameters, but this caller passes a fifth (0) on the stack. */
extern void func_ov020_021d5df0(int a, int b, int c, int d, int unused);
extern void func_ov020_021da788(int player, int slot, int bit, int enabled);

int func_ov020_02238364(int player) {
    while (data_ov020_0228204c.unk9E8 <= 4) {
        int slot = data_ov020_0228204c.unk9E8;
        int id = func_ov020_021ca8b8(player, slot)->id;
        if (func_ov020_021c4a40(player, slot, 0x1338) != 0
                && Ov020_CountMonsters(player) == 1) {
            func_ov020_021ddc08(player, id, slot);
            if (func_ov020_021ca8b8(player, slot)->unk8 == 0) {
                func_ov020_021d5df0(player, slot, 0, 0, 0);
            }
            func_ov020_021da788(player, slot, 0x14, 1);
            data_ov020_0228204c.unk9E8++;
            return 0;
        }
        data_ov020_0228204c.unk9E8++;
    }
    return 1;
}
