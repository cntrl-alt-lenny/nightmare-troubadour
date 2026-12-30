typedef struct Script Script;

typedef struct {
    char pad0[0x5fc];
    int unk5fc;
} Struct_02096fa8;

typedef struct {
    Script *script;
    char pad4[0x10];
    char unk14[5][0x20];
    int unkb4[20];
    int unk104[20];
    int unk154[20];
    int unk1a4;
    char pad1a8[4];
    int unk1ac;
    char pad1b0[0x18];
    int unk1c8;
    int unk1cc;
    int unk1d0;
    int unk1d4;
    int unk1d8;
    char pad1dc[0x10];
    int unk1ec;
    char pad1f0[0x14];
    int unk204;
    int unk208;
} UnkStruct;

typedef struct {
    int unk0;
} UnkIndex;

/* The old index is copied as a struct: the original reads it again for the copy. */
typedef struct {
    char pad0[0x36c];
    int unk36c;
    UnkIndex unk370;
    UnkIndex unk374;
    int unk378;
    char pad37c[8];
    int unk384;
} Unk021c0b60;

typedef struct {
    char pad0[0x24];
    int unk24;
} Unk021b7a04;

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

extern Struct_02096fa8 data_02096fa8;
extern char data_0208cad0[];
extern char data_ov005_021c05e8[];
extern char *data_ov005_021c0468[];
extern Unk021c0b60 data_ov005_021c0b60;
extern char data_ov005_021c0b6c[][0x20];
extern char data_ov005_021c05f8[];
extern char data_ov005_021c0dec[];
extern char data_ov005_021c0608[];
extern Unk021b7a04 data_ov005_021c0ef4;
extern ScrollBar data_ov003_021bb310;
extern RectTable data_ov005_021c0440;

extern int func_02027984(int arg0, int *cards, int max);
extern int func_020274c8(int arg0);
extern Script *func_0201f130(void *entry);
extern int Script_Start(Script *script);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int sprintf(char *dst, const char *fmt, ...);
extern int func_020202b8(int index, char *text);
extern int func_ov005_021bbca0(UnkStruct *self);
extern int func_ov005_021bbba8(UnkStruct *self);
extern int func_ov005_021bba00(UnkStruct *self);
extern int func_ov005_021bbd9c(UnkStruct *self, int value);
extern int func_ov005_021bfd3c(Unk021b7a04 *self, int value);
extern int func_ov003_021b8ab4(ScrollBar *bar);

static inline void setText(int index, char *name) {
    char *text = data_ov005_021c0b6c[index];

    text[0] = 0;
    sprintf(text, data_ov005_021c05f8, name);
}

int func_ov005_021bd700(UnkStruct *self) {
    int cards[60];
    int count;
    int owned;
    int x;
    int slot;
    void *object;
    int i;
    int j;
    int index;

    self->unk1c8 = data_02096fa8.unk5fc;
    self->unk1cc = self->unk1c8;
    self->unk1d0 = 0;
    self->unk1d8 = 0;
    for (i = 0; i < self->unk1a4; i++) {
        count = func_02027984(self->unk104[i], cards, 60);
        owned = 0;
        for (j = 0; j < count; j++) {
            if (func_020274c8(cards[j]) != 0) {
                owned++;
            }
        }
        self->unk154[i] = count == 0 ? 0 : owned * 100 / count;
    }
    if (self->script == 0) {
        self->script = func_0201f130(data_0208cad0);
        Script_Start(self->script);
    }
    ScriptObject_SetValue(Script_FindObject(self->script, 4, 0), 0, 1);
    ScriptObject_SetValue(Script_FindObject(self->script, 4, 1), 0, 1);
    for (slot = 0, x = 0x20; slot < 5; x += 0x30, slot++) {
        object = Script_FindObject(self->script, 5, slot);
        ScriptObject_SetValue(object, 2, slot);
        ScriptObject_SetValue(object, 3, x);
        ScriptObject_SetValue(object, 4, 0x54);
        ScriptObject_SetValue(object, 15, 1);
        ScriptObject_SetValue(object, 16, 1);
        ScriptObject_SetValue(object, 0, slot < self->unk1a4 ? 0xb1 : 0);
    }
    for (i = 0; i < 5; i++) {
        char *text = self->unk14[i];

        text[0] = 0;
        sprintf(text, data_ov005_021c05e8, data_ov005_021c0468[self->unkb4[self->unk1ec + i]]);
        func_020202b8(i, text);
    }
    for (i = 0; i < 10; i++) {
        ScriptObject_SetValue(Script_FindObject(self->script, 5, i + 5), 0, 0);
    }
    func_ov005_021bbca0(self);
    func_ov005_021bbba8(self);
    func_ov005_021bba00(self);
    func_ov005_021bbd9c(self, self->unk1c8);
    data_ov005_021c0b60.unk36c = self->unk1a4;
    index = self->unk1ac;
    if (index != data_ov005_021c0b60.unk370.unk0) {
        data_ov005_021c0b60.unk374 = data_ov005_021c0b60.unk370;
        data_ov005_021c0b60.unk370.unk0 = index;
        data_ov005_021c0b60.unk384 = 1;
    }
    for (i = 0; i < self->unk1a4; i++) {
        setText(i, data_ov005_021c0468[self->unkb4[i]]);
    }
    sprintf(data_ov005_021c0dec, data_ov005_021c0608, &data_ov005_021c0b6c[self->unk1ac][8]);
    data_ov005_021c0b60.unk378 = self->unk104[self->unk1ac];
    func_ov005_021bfd3c(&data_ov005_021c0ef4, self->unk154[self->unk1ac]);
    self->unk204 = 1;
    if (self->unk208 != 0) {
        ScrollBar *bar = &data_ov003_021bb310;
        RectTable table = data_ov005_021c0440;

        func_ov003_021b8ab4(&data_ov003_021bb310);
        data_ov003_021bb310.unk0 = 1;
        for (i = 0; i < 5; i++) {
            bar->unk14[i].unk0 = table.rects[i].unk0;
            bar->unk14[i].unk2 = table.rects[i].unk2;
            bar->unk14[i].unk4 = table.rects[i].unk4;
            bar->unk14[i].unk6 = table.rects[i].unk6;
        }
        bar->unk4 = self->unk1ec;
        bar->unk8 = self->unk1a4 - 5;
        bar->unkC = 5;
        bar->unk10 = self->unk1d4;
    }
    return 1;
}
