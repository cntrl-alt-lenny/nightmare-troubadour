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
extern void func_02028898(int arg0);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

void func_02028be4(void) {
    if (gCardText.unk0 != 0 && gCardText.unk20 != 0 && gCardText.unk14 != 0) {
        func_02028898(1);
        Sound_PlayEffect(0x35, -1, 0, 1);
    }
}
