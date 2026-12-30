typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern u32 Card_GetLevel(int id);
extern int Card_IsSpecialSummonOnly(int card);

int func_ov020_0224fb3c(int player, int slot) {
    int id = Ov020_GetSlot(player, slot)->unk0;

    if ((int)Card_GetLevel(id) > 4 || Card_IsSpecialSummonOnly(id) != 0) {
        return 1;
    }
    return 0;
}
