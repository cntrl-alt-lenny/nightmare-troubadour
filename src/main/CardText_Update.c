typedef struct CardText {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    char pad18[0x8];
    int unk20;
    char pad24[0x34];
    int unk58;
    int unk5C;
    int unk60;
} CardText;

extern CardText gCardText;

int CardText_Update(void) {
    if (gCardText.unk0 == 0) {
        return 0;
    }
    gCardText.unk58++;
    if (gCardText.unk20 != 0) {
        gCardText.unk10++;
        if (gCardText.unk10 >= gCardText.unk8 + 0x60) {
            gCardText.unk10 = 0;
        }
    }
    return 1;
}
