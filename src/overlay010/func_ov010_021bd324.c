typedef unsigned int u32;

typedef struct Script Script;

typedef struct {
    Script *script;
    Script *unk4;
    char pad8[0xc];
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    char pad28[0x1c];
    int unk44;
    int unk48;
    char pad4c[4];
    int unk50[92];
    int unk1c0[60];
    int *unk2b0;
    int unk2b4;
    int unk2b8;
    char pad2bc[0x40];
    char unk2fc[0x48][0x20];
} UnkStruct;

typedef struct {
    short unk0;
    short unk2;
    short unk4;
    short unk6;
    int unk8;
    int unkc;
} Unk021bfb20;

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

typedef struct {
    char pad0[0x1c];
    int unk1c;
} Struct_02094160;

typedef int (*Compare)(const int *a, const int *b);

extern Unk021bfb20 data_ov010_021bfb20[];
extern HeapInfo data_02096f64;
extern ScrollBar data_ov003_021bb310;
extern RectTable data_ov010_021bfa38;
extern char data_ov010_021c0870[];
extern char data_ov010_021c0844[];
extern char data_020900a0[];
extern char data_ov010_021bfb90[];
extern Struct_02094160 gSharedState;

extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int ScriptObject_GetValueThunk(void *object, int index);
extern int func_ov010_021bc47c(UnkStruct *arg0);
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(char *o, void *p);
extern int func_02027984(int arg0, int *cards, int max);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *arg0, int arg1);
extern void Copy32(const void *src, void *dst, unsigned int size);
extern u32 Card_GetId(int index);
extern int Card_IsToken(int id);
extern int func_020274c8(int arg0);
extern int func_02027480(int arg0);
extern int func_ov003_021b8ab4(ScrollBar *bar);
extern int func_ov010_021bb7cc(UnkStruct *arg0);
extern int func_ov010_021bbd54(UnkStruct *arg0);
extern void func_02057ab0(void *base, int count, int size, Compare compare);
extern int func_ov010_021bb77c(const int *a, const int *b);
extern int func_ov010_021bf268(void *self, int value);
extern int func_ov010_021bf35c(void *self, int value);
extern int func_ov010_021beb20(void *self, int value);
extern Script *func_0201f130(void *entry);
extern int Script_Start(Script *script);
extern int sprintf(char *dst, const char *fmt, ...);

int func_ov010_021bd324(UnkStruct *self) {
    int i;
    int *entries;
    int count;
    int row;
    int first;
    int y;

    ScriptObject_SetValue(Script_FindObject(self->script, 4, 2), 0, 1);
    ScriptObject_SetValue(Script_FindObject(self->script, 4, 1), 0, 0);
    ScriptObject_SetValue(Script_FindObject(self->script, 4, 3), 0, 0);
    ScriptObject_SetValue(Script_FindObject(self->script, 5, 1), 0, 0);
    {
        int value;
        int i;
        Unk021bfb20 *entry;

        for (i = 0, entry = data_ov010_021bfb20; i < 7; i++, entry++) {
            if (entry->unk8 == 1) {
                void *object = Script_FindObject(self->script, 5, entry->unk8 + 2);

                value = ScriptObject_GetValueThunk(object, 0) | 0x20;
                ScriptObject_SetValue(object, 4, entry->unk2 - 4);
                ScriptObject_SetValue(object, 0, value);
            } else {
                ScriptObject_SetValue(Script_FindObject(self->script, 5, entry->unk8 + 2), 0, 0);
            }
        }
    }
    for (i = 0; i < 18; i++) {
        ScriptObject_SetValue(Script_FindObject(self->script, 5, i + 9), 0, 0);
    }
    for (i = 0; i < 12; i++) {
        ScriptObject_SetValue(Script_FindObject(self->script, 5, i + 27), 0, 0);
    }
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk24 = 0;
    func_ov010_021bc47c(self);
    entries = self->unk2b0;
    if (entries != 0) {
        func_02007320(entries);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, entries);
        self->unk2b0 = 0;
    }
    count = self->unk50[self->unk18 + self->unk14];
    if (count > 0) {
        self->unk2b4 = func_02027984(count, self->unk1c0, 60);
        entries = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, sizeof(self->unk1c0), 4);
        if (entries != 0) {
            func_02007564(entries, 0);
        }
        self->unk2b0 = entries;
        Copy32(self->unk1c0, self->unk2b0, sizeof(self->unk1c0));
    } else {
        entries = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, 1100 * sizeof(int), 4);
        if (entries != 0) {
            func_02007564(entries, 0);
        }
        self->unk2b0 = entries;
        self->unk2b4 = 0;
        for (i = 0; i < 0x433; i++) {
            int id = Card_GetId(i + 1);

            if (!Card_IsToken(id) && func_020274c8(id)) {
                self->unk2b0[self->unk2b4++] = id;
            }
        }
    }
    self->unk2b8 = (self->unk2b4 + 11) / 12;
    self->unk44 = self->unk2b8 > 5 ? 1 : 0;
    if (self->unk44 != 0) {
        ScrollBar *bar = &data_ov003_021bb310;
        RectTable table = data_ov010_021bfa38;

        func_ov003_021b8ab4(&data_ov003_021bb310);
        data_ov003_021bb310.unk0 = 0;
        for (i = 0; i < 5; i++) {
            bar->unk14[i].unk0 = table.rects[i].unk0;
            bar->unk14[i].unk2 = table.rects[i].unk2;
            bar->unk14[i].unk4 = table.rects[i].unk4;
            bar->unk14[i].unk6 = table.rects[i].unk6;
        }
        bar->unk4 = self->unk24;
        bar->unk8 = self->unk2b8 - 5;
        bar->unkC = 5;
        bar->unk10 = self->unk20;
        func_ov010_021bb7cc(self);
        func_ov010_021bbd54(self);
    }
    func_02057ab0(self->unk2b0, self->unk2b4, sizeof(int), func_ov010_021bb77c);
    {
        int index = (self->unk24 + self->unk20) * 12 + self->unk1c;
        void *detail = data_ov010_021c0870;
        void *picture = data_ov010_021c0844;
        int card = index < self->unk2b4 ? self->unk2b0[index] : 0;

        func_ov010_021bf268(detail, func_020274c8(card) == 0 ? 1 : 0);
        func_ov010_021bf35c(detail, card);
        if (!func_020274c8(card) || !func_02027480(card)) {
            card = 0;
        }
        func_ov010_021beb20(picture, card);
    }
    if (self->unk4 == 0) {
        self->unk4 = func_0201f130(data_020900a0);
        Script_Start(self->unk4);
    }
    ScriptObject_SetValue(Script_FindObject(self->unk4, 5, 0), 0, 1);
    for (row = 0, first = 0, y = 0x30; row < 6; first += 12, y += 0x1e, row++) {
        int column;
        int x;

        for (column = 0, x = 0x12; column < 12; x += 0x13, column++) {
            int index = column + first;
            int value = 0;
            void *object;
            char *text;

            if (row < 5 && index < self->unk2b4) {
                value |= 0x521;
            }
            object = Script_FindObject(self->unk4, 5, index + 1);
            ScriptObject_SetValue(object, 2, index + 2);
            ScriptObject_SetValue(object, 3, x);
            ScriptObject_SetValue(object, 4, y);
            ScriptObject_SetValue(object, 0x11, 3);
            ScriptObject_SetValue(object, 0x12, 1);
            ScriptObject_SetValue(object, 0, value);
            text = self->unk2fc[index];
            sprintf(text, data_ov010_021bfb90,
                    index < self->unk2b4 && func_020274c8(self->unk2b0[index]) ? self->unk2b0[index] : 0);
        }
    }
    self->unk48 = 0;
    gSharedState.unk1c = 1;
    return 1;
}
