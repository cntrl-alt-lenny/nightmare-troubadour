typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern u32 Card_GetIcon(int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_02244cfc(int player, int id) {
    int slot;
    int empty;

    if (Card_GetIcon(id) == 2) {
        return id != func_ov020_021ca8b8(player, 10)->unk0;
    }
    empty = 0;
    for (slot = 5; slot < 10; slot++) {
        if (id == func_ov020_021ca8b8(player, slot)->unk0) {
            return 0;
        }
        if (func_ov020_021ca8b8(player, slot)->unk0 == 0) {
            empty++;
        }
    }
    return empty > 1;
}
