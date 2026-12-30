typedef struct Node Node;

typedef struct {
    Node *node;
    int depth;
} NodeEntry;

typedef struct {
    char pad0[0x24];
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    char pad38[0x14];
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    char pad5C[0x10];
    NodeEntry *unk6C;
    int unk70;
    int unk74;
} UnkStruct;

typedef struct {
    char pad0[0x2c];
    char *unk2c;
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
extern ScrollBar data_ov003_021bb310;
extern RectTable data_ov006_021bf1ac;

extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(char *o, int p);
extern int func_ov006_021bca84(UnkStruct *self, int arg);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *arg0, int arg1);
extern void func_ov003_021b8ab4(ScrollBar *bar);

int func_ov006_021bcac0(UnkStruct *self) {
    NodeEntry *entries;
    int cursor;
    int position;
    int i;

    entries = self->unk6C;
    if (entries != 0) {
        func_02007320(entries);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)entries);
        self->unk6C = 0;
    }
    self->unk70 = func_ov006_021bca84(self, 0);
    entries = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, self->unk70 * sizeof(NodeEntry), 4);
    if (entries != 0) {
        func_02007564(entries, 0);
    }
    self->unk6C = entries;
    func_ov006_021bca84(self, 1);
    self->unk4C = self->unk70 - 1 > 8 ? 1 : 0;
    if (self->unk24 == 0) {
        cursor = self->unk28;
        position = self->unk30;
    } else {
        cursor = self->unk2C;
        position = self->unk34;
    }
    if (self->unk4C != 0) {
        ScrollBar *bar = &data_ov003_021bb310;
        RectTable table = data_ov006_021bf1ac;

        func_ov003_021b8ab4(&data_ov003_021bb310);
        data_ov003_021bb310.unk0 = 0;
        for (i = 0; i < 5; i++) {
            bar->unk14[i].unk0 = table.rects[i].unk0;
            bar->unk14[i].unk2 = table.rects[i].unk2;
            bar->unk14[i].unk4 = table.rects[i].unk4;
            bar->unk14[i].unk6 = table.rects[i].unk6;
        }
        bar->unk4 = position;
        bar->unk8 = self->unk70 - 9;
        bar->unkC = 8;
        bar->unk10 = cursor;
    }
    return 1;
}
