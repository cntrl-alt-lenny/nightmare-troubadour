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

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int func_ov020_021c0274(int player, int slot);
extern int Card_IsFusion(int id);

int Ov020_FitsSlotDeFusion(void *effect, int player, int slot) {
    int id = Ov020_GetSlot(player, slot)->unk0;

    if (slot >= 5) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->unkC == 0) {
        return 0;
    }
    if (func_ov020_021c0274(player, slot) == 0) {
        return 0;
    }
    return Card_IsFusion(id) != 0;
}
