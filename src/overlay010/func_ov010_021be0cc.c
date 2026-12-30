typedef struct Script Script;

typedef struct {
    Script *script;
    void *unk4;
    char pad8[0xc];
    int unk14;
    int unk18;
    char pad1c[0x18];
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    char pad44[4];
    int unk48;
    int unk4c;
    int unk50[23];
    int unkac[23];
    int unk108[106];
    void *unk2b0;
    char pad2b4[8];
    char unk2bc[0x20];
    char unk2dc[0x20];
    char unk2fc[0x48][0x20];
} UnkStruct;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

typedef struct {
    short unk0;
    short unk2;
    short unk4;
    short unk6;
} Rect;

typedef struct {
    Rect rects[5];
} RectTable;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    Rect unk14[5];
} ScrollBar;

extern HeapInfo data_02096f64;
extern char data_0208edc0[];
extern char data_ov010_021c0870[];
extern char data_ov010_021c0844[];
extern ScrollBar data_ov003_021bb310;
extern RectTable data_ov010_021bfa60;

extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *p);
extern int func_0201efbc(void *ptr);
extern Script *func_0201f130(void *entry);
extern int Script_Start(Script *script);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int func_ov010_021bc54c(UnkStruct *arg0, int show);
extern int func_ov010_021bc4b0(UnkStruct *arg0);
extern int func_ov010_021bc47c(UnkStruct *arg0);
extern int func_ov010_021bc170(UnkStruct *arg0);
extern int func_ov010_021bbeb0(UnkStruct *arg0);
extern int func_ov010_021bb96c(UnkStruct *arg0);
extern int func_020202b8(int index, char *text);
extern int func_ov010_021bf28c(void *self, int value);
extern int func_ov010_021bf280(void *self, int value);
extern int func_ov010_021bf274(void *self, int value);
extern int func_ov010_021bf2dc(void *self, int value);
extern int func_ov010_021bf370(void *self, int value);
extern int func_ov010_021bf35c(void *self, int value);
extern int func_ov010_021beb20(void *self, int value);
extern int func_ov003_021b8ab4(ScrollBar *bar);

int func_ov010_021be0cc(UnkStruct *self) {
    void *entries;
    int index;
    int i;

    entries = self->unk2b0;
    if (entries != 0) {
        func_02007320(entries);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, entries);
        self->unk2b0 = 0;
    }
    if (self->unk4 != 0) {
        func_0201efbc(self->unk4);
        self->unk4 = 0;
    }
    if (self->script == 0) {
        self->script = func_0201f130(data_0208edc0);
        Script_Start(self->script);
    }
    ScriptObject_SetValue(Script_FindObject(self->script, 4, 0), 0, 1);
    ScriptObject_SetValue(Script_FindObject(self->script, 4, 1), 0, 1);
    ScriptObject_SetValue(Script_FindObject(self->script, 4, 2), 0, 0);
    ScriptObject_SetValue(Script_FindObject(self->script, 5, 0), 0, 0);
    func_ov010_021bc54c(self, 1);
    if (self->unk38 == 0) {
        func_ov010_021bc4b0(self);
        self->unk38 = 1;
    }
    func_ov010_021bc47c(self);
    func_ov010_021bc170(self);
    func_ov010_021bbeb0(self);
    func_ov010_021bb96c(self);
    func_020202b8(0, self->unk2bc);
    self->unk2dc[0] = 0;
    func_020202b8(1, self->unk2dc);
    for (i = 0; i < 0x48; i++) {
        char *text = self->unk2fc[i];

        text[0] = 0;
        func_020202b8(i + 2, text);
    }
    index = self->unk18 + self->unk14;
    func_ov010_021bf28c(data_ov010_021c0870, self->unkac[index]);
    func_ov010_021bf280(data_ov010_021c0870, self->unk108[index]);
    func_ov010_021bf274(data_ov010_021c0870, self->unk50[index] <= 0 ? 1 : 0);
    func_ov010_021bf2dc(data_ov010_021c0870, self->unk50[index] > 0 ? 1 : 0);
    func_ov010_021bf370(data_ov010_021c0870, self->unk50[index]);
    func_ov010_021bf35c(data_ov010_021c0870, 0);
    func_ov010_021beb20(data_ov010_021c0844, 0);
    self->unk3c = 1;
    if (self->unk40 != 0) {
        ScrollBar *bar = &data_ov003_021bb310;
        RectTable table = data_ov010_021bfa60;

        func_ov003_021b8ab4(&data_ov003_021bb310);
        data_ov003_021bb310.unk0 = 0;
        for (i = 0; i < 5; i++) {
            bar->unk14[i].unk0 = table.rects[i].unk0;
            bar->unk14[i].unk2 = table.rects[i].unk2;
            bar->unk14[i].unk4 = table.rects[i].unk4;
            bar->unk14[i].unk6 = table.rects[i].unk6;
        }
        bar->unk4 = self->unk18;
        bar->unk8 = self->unk4c - 6;
        bar->unkC = 6;
        bar->unk10 = self->unk14;
    }
    self->unk48 = 0;
    return 1;
}
