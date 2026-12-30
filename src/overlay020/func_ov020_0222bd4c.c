typedef struct {
    int unk0;
    int pad4[3];
} Unk_0227c564;

typedef struct {
    int (*run)(int player, int card);
    int pad4[3];
} AreaAction;

extern const Unk_0227c564 data_ov020_0227c560[];
extern const AreaAction gOv020_AreaActions[];

void func_ov020_0222bd4c(int player, int card) {
    unsigned int i;

    for (i = 0; i < 11; i++) {
        if (card == data_ov020_0227c560[i].unk0) {
            gOv020_AreaActions[i].run(player, card);
            return;
        }
    }
}
