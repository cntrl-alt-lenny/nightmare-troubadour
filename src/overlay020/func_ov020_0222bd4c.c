typedef struct {
    int unk0;
    int pad4[3];
} Unk_0227c564;

typedef struct {
    int (*run)(int player, int card);
    int pad4[3];
} AreaAction;

extern const Unk_0227c564 gOv020_AreaActions[];
extern const AreaAction data_ov020_0227c56c[];

void func_ov020_0222bd4c(int player, int card) {
    unsigned int i;

    for (i = 0; i < 11; i++) {
        if (card == gOv020_AreaActions[i].unk0) {
            data_ov020_0227c56c[i].run(player, card);
            return;
        }
    }
}
