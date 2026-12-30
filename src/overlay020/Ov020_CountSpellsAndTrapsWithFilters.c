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
extern int func_ov020_021bea3c(int player, int slot);

int Ov020_CountSpellsAndTrapsWithFilters(int player, int countFaceUp, int countFaceDown,
        int includeFieldZone) {
    int i;
    int count = 0;
    int limit = includeFieldZone ? 11 : 10;

    for (i = 0; i < limit; i++) {
        if (func_ov020_021ca8b8(player, i)->unk0 != 0 &&
                (i >= 5 || func_ov020_021bea3c(player, i) != 0)) {
            int accept = 0;

            if (countFaceUp == 0 && countFaceDown == 0) {
                accept = 1;
            }
            if (countFaceUp != 0 && func_ov020_021ca8b8(player, i)->unkC != 0) {
                accept = 1;
            }
            if (countFaceDown != 0 && func_ov020_021ca8b8(player, i)->unkC == 0) {
                accept = 1;
            }
            if (accept != 0) {
                count++;
            }
        }
    }
    return count;
}
