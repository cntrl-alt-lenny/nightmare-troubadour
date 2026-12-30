typedef unsigned int u32;

typedef struct Script Script;

typedef struct {
    char unk0[0x20];
    int unk20;
    int unk24;
} UnkEntry;

typedef struct {
    Script *unk0;
    int unk4;
    int unk8;
    UnkEntry unkC[70];
    int unkAFC;
    int unkB00;
    int unkB04;
} UnkState;

extern char data_02088100[];
extern const char data_ov003_021b9990[];
extern char data_ov003_021bb224[];

extern Script *func_0201f130(void *entry);
extern int Script_Start(Script *script);
extern int func_020202b8(int index, char *text);
extern u32 Card_GetId(int index);
extern int sprintf(char *dst, const char *fmt, ...);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int func_ov003_021b7b0c(void *self, int card);

int func_ov003_021b6be8(UnkState *self) {
    int i;
    int j;
    int index;
    void *object;

    self->unk0 = func_0201f130(data_02088100);
    Script_Start(self->unk0);
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 10; j++) {
            UnkEntry *entry;

            index = i * 10 + j;
            entry = &self->unkC[index];
            entry->unk0[0] = 0;
            entry->unk20 = -1;
            entry->unk24 = 0;
            func_020202b8(index + 1, entry->unk0);
            entry->unk20 = index + 1 < 0x434 ? Card_GetId(index + 1) : 0;
            sprintf(entry->unk0, data_ov003_021b9990, entry->unk20);
        }
    }

    ScriptObject_SetValue(Script_FindObject(self->unk0, 4, 0), 0, 1);
    object = Script_FindObject(self->unk0, 5, 0);
    ScriptObject_SetValue(object, 3, self->unkAFC * 20 + 0x26);
    ScriptObject_SetValue(object, 4, self->unkB00 * 32 + 0x10);
    ScriptObject_SetValue(object, 0, 0x81);
    ScriptObject_SetValue(Script_FindObject(self->unk0, 5, 1), 0, 1);

    for (i = 0; i < 7; i++) {
        int flags = 0;

        if (i < 6) {
            flags |= 0xc1;
        }
        for (j = 0; j < 10; j++) {
            index = i * 10 + j;
            object = Script_FindObject(self->unk0, 5, index + 2);
            ScriptObject_SetValue(object, 2, index + 1);
            ScriptObject_SetValue(object, 3, j * 20 + 0x26);
            ScriptObject_SetValue(object, 4, i * 32 + 0x10);
            ScriptObject_SetValue(object, 0, flags);
        }
    }

    func_ov003_021b7b0c(data_ov003_021bb224,
        self->unkC[(self->unkB04 + self->unkB00) * 10 + self->unkAFC].unk20);
    return 1;
}
