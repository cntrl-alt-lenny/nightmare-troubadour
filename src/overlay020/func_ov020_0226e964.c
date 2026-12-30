typedef struct Ov020StatusPanel {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    int unk10;
    int unk14;
    int unk18;
    int unk1c[2];
    char pad24[8];
    int unk2c[2];
    int unk34[2];
    int unk3c[2];
    int unk44[2];
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
} Ov020StatusPanel;

void func_ov020_0226e964(Ov020StatusPanel *panel) {
    panel->unk0 = 0;
    panel->unk4 = 0;
    panel->unk58 = 0;
    panel->unk8 = 0;
    panel->unk1c[0] = 0;
    panel->unk1c[1] = 0;
    panel->unk34[0] = 0;
    panel->unk34[1] = 0;
    panel->unk2c[0] = 0;
    panel->unk2c[1] = 0;
    panel->unk3c[0] = 0;
    panel->unk3c[1] = 0;
    panel->unk44[0] = 0;
    panel->unk44[1] = 0;
    panel->unk50 = -1;
    panel->unk4c = 0;
    panel->unkc = -1;
    panel->unk18 = 0;
    panel->unk10 = 7;
    panel->unk60 = 0;
}
