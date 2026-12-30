typedef struct Ov020Dialog {
    int unk0;
    int unk4;
    char pad8[0x50];
    int *unk58;
    int unk5c;
    int *unk60;
} Ov020Dialog;

extern int func_ov020_021b9da4(int index);

int func_ov020_02262574(Ov020Dialog *dialog, int index) {
    switch (-dialog->unk4) {
    case 0x4a:
    case 0x4b:
    case 0x4c:
        return dialog->unk60[index];
    }
    return func_ov020_021b9da4(dialog->unk58[index]);
}
