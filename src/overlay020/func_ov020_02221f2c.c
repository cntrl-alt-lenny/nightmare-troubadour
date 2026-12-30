typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int Ov020_CanTribute(int player, int a, int b);
extern int Ov020_IsUnaffectedBySpell(int a, int b, int c);
extern Unk_021ca8b8 *Ov020_GetSlot(int a, int b);
extern int func_ov020_021c6c60(int a, int b);

int func_ov020_02221f2c(int player) {
    int i;
    int j;
    int total = 0;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            if (Ov020_CanTribute(player, i, j) && !Ov020_IsUnaffectedBySpell(i, j, 0) &&
                (player == i || Ov020_GetSlot(i, j)->unkC != 0)) {
                total += func_ov020_021c6c60(i, j);
            }
        }
    }
    return total;
}
