typedef int BOOL;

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
extern void func_02028d60(int arg0);
extern BOOL Wireless_HasActivity(void);

void func_0202905c(int arg0, int arg1) {
    gCardText.unk5C = arg0;
    gCardText.unk60 = arg1;
    func_02028d60(0);
    gCardText.unk4 = -1;
    gCardText.unk14 = 0;
    gCardText.unkC = Wireless_HasActivity() ? 0xf0 : 0x100;
}
