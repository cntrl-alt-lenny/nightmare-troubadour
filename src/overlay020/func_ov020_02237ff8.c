typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9e8];
    u32 unk9e8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c4a40(int a, int b, u32 c);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern void func_ov020_021dd8cc(int player, int amount, int byOpponent, u16 cardId);

int func_ov020_02237ff8(int player) {
    while (data_ov020_0228204c.unk9e8 < 10) {
        int side = player ^ (data_ov020_0228204c.unk9e8 / 5);
        int slot = data_ov020_0228204c.unk9e8 % 5 + 5;
        int id = func_ov020_021ca8b8(side, slot)->unk0;

        if (func_ov020_021c4a40(side, slot, 0x1406) != 0) {
            func_ov020_021ddc08(side, id, slot);
            func_ov020_021dd8cc(player, 500, player != side, 0x1406);
            data_ov020_0228204c.unk9e8++;
            return 0;
        }
        data_ov020_0228204c.unk9e8++;
    }
    return 1;
}
