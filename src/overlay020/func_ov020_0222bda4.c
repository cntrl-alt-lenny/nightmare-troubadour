typedef struct {
    int unk0;
    int pad4[3];
} Unk_0227c564;

typedef struct {
    int (*unk0)(int player, int card);
    int pad4[3];
} Unk_0227c568;

extern Unk_0227c564 gOv020_AreaActions[];
extern Unk_0227c568 data_ov020_0227c568[];

int func_ov020_0222bda4(int player, int card) {
    unsigned int i;

    for (i = 0; i < 11; i++) {
        if (card == gOv020_AreaActions[i].unk0) {
            return data_ov020_0227c568[i].unk0(player, card);
        }
    }
    return 0;
}
