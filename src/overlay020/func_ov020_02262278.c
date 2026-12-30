typedef struct {
    char pad0[0x38];
    int unk38;
} Ov020Dialog;

typedef struct {
    char pad0[0xa4];
    int unkA4;
    int unkA8;
    int unkAC;
} Unk_02282ac8;

typedef struct Unk_022834ac Unk_022834ac;

extern Unk_02282ac8 data_ov020_02282ac8;
extern Unk_022834ac data_ov020_022834ac;
extern void Ov020_SetCardTextView(int view);
extern void func_ov020_0226a980(Unk_022834ac *menu, int active);

void func_ov020_02262278(Ov020Dialog *dialog) {
    int delay;

    dialog->unk38 = 1;
    delay = data_ov020_02282ac8.unkAC;
    if (delay < 16) {
        delay = 16;
    }
    data_ov020_02282ac8.unkAC = delay;
    if (data_ov020_02282ac8.unkA4 != 0) {
        Ov020_SetCardTextView(0);
    }
    func_ov020_0226a980(&data_ov020_022834ac, 0);
}
