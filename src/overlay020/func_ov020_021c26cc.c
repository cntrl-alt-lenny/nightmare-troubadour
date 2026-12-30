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

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int func_ov020_021c27a8(int player, int slot);
extern int func_ov020_021c9eec(int player);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_HasFaceUpToonWorld(int arg);
extern int Card_IsToon(int id);
extern int Card_IsSpecialSummonOnly(int card);

int func_ov020_021c26cc(int player, int slot) {
    if (Ov020_GetSlot(player, slot)->unkC != 0) {
        return 0;
    }
    if (func_ov020_021c27a8(player, slot) == 0) {
        return 0;
    }
    if (func_ov020_021c9eec(player) == 0) {
        return 0;
    }
    if (Ov020_CanSpecialSummon(player) == 0 || Ov020_HasFaceUpToonWorld(player) == 0) {
        int id = Ov020_GetSlot(player, slot)->unk0;

        if (Card_IsToon(id) != 0 && Card_IsSpecialSummonOnly(id) != 0) {
            return 0;
        }
    }
    return 1;
}
