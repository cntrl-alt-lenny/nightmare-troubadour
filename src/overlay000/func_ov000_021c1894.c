typedef struct CellAnimation CellAnimation;

typedef struct {
    void *unk0;
    void *unk4;
} Unk184;

typedef struct {
    void *unk0;
    int unk4;
    CellAnimation *unk8[24];
    Unk184 unk68;
} Portrait;

extern void func_0201bc9c(void *arg0, CellAnimation **arg1, Unk184 *arg2);

void func_ov000_021c1894(Portrait *portrait) {
    if (portrait->unk68.unk0 == 0) {
        return;
    }
    func_0201bc9c(portrait->unk0, portrait->unk8, &portrait->unk68);
    portrait->unk68.unk0 = portrait->unk68.unk4 = 0;
}
