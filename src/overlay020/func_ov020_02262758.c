typedef struct DialogButton {
    int active;
    int unk4;
    int label;
    int x;
    int y;
    int unk14;
    int unk18;
    int unk1c;
} DialogButton;

void func_ov020_02262758(DialogButton *button) {
    if (button->active == 0) {
        return;
    }
    button->unk4 = 0;
    if (button->label >= 15) {
        if (button->unk18 == 16) {
            button->unk18 = 0;
        }
    }
    if (button->unk18 == 0) {
        return;
    }
    button->unk18 = (button->unk18 + 1) % 17;
}
