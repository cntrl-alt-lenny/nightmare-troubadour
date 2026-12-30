typedef struct {
    char pad0[0x58];
    int *unk58;
} Dialog;

extern int Ov020_GetListSelectionOrder(int index);

int func_ov020_022624c0(Dialog *dialog, int index) {
    return Ov020_GetListSelectionOrder(dialog->unk58[index]);
}
