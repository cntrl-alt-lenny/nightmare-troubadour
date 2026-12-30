typedef struct {
    int unk0;
    int unk4;
} Dialog;

int func_ov020_0225ec08(Dialog *dialog) {
    switch (dialog->unk4) {
    case 0xc:
    case 0x20:
        return 0;
    }
    return dialog->unk0;
}
