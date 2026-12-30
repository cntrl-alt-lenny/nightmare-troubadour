typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 pad12;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_HasSameName(int first, int second);

int func_ov020_021c2dfc(int player, int slot) {
    int i;
    int j;
    int count;
    int id = func_ov020_021ca8b8(player, slot)->unk0;

    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    count = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            if (i == player && j == slot) {
                continue;
            }
            /* The original makes this call and does not use its result. */
            func_ov020_021ca8b8(i, j);
            if (func_ov020_021ca8b8(i, j)->unkC != 0 &&
                    Card_HasSameName(func_ov020_021ca8b8(i, j)->unk0, id) != 0) {
                count++;
            }
        }
    }
    return count;
}
