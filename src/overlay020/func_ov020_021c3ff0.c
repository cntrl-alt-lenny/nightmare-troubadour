typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c2c04(int player, int slot);

int func_ov020_021c3ff0(int player, int cardId) {
    int slot;
    int count = 0;

    for (slot = 0; slot <= 10; slot++) {
        if (func_ov020_021ca8b8(player, slot)->id == cardId) {
            if (func_ov020_021c2c04(player, slot) == 0) {
                count++;
            }
        }
    }
    return count;
}
