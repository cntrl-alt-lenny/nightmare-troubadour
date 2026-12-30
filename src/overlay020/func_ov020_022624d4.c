typedef struct {
    int unk0;
    int mode;
    char pad8[0x50];
    int *entries;
} Ov020Dialog;

extern int func_ov020_021b9d8c(int index);

int func_ov020_022624d4(Ov020Dialog *dialog, int index) {
    int listKind = -dialog->mode;

    switch (listKind) {
    case 0x4a:
    case 0x4b:
    case 0x4c:
        return 0;
    }
    return func_ov020_021b9d8c(dialog->entries[index]);
}
