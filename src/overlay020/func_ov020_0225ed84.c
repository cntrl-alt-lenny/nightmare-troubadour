typedef struct {
    char pad0[0x2c];
    int height;
} Ov020Dialog;

int func_ov020_0225ed84(Ov020Dialog *dialog) {
    return 88 - (dialog->height << 3) / 2;
}
