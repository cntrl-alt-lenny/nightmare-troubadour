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

int Ov020_CountMonstersWithFilters(int player, int faceUpOnly, int attackOnly) {
    int i;
    int count = 0;

    for (i = 0; i < 5; i++) {
        if (Ov020_GetSlot(player, i)->unk0 != 0) {
            int a = 0;
            int b = 0;
            if (faceUpOnly == 0 || Ov020_GetSlot(player, i)->unkC != 0) {
                a = 1;
            }
            if (attackOnly == 0 || Ov020_GetSlot(player, i)->unk8 == 0) {
                b = 1;
            }
            if (a != 0 && b != 0) {
                count++;
            }
        }
    }
    return count;
}
