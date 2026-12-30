typedef struct Script Script;

typedef struct {
    short unk0;
    short unk2;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
} Unk021be8c0;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
} Unk021bea50;

typedef struct {
    Script *script;
    char pad4[0x10];
    int unk14;
    int unk18;
    char pad1C[0x10];
    int unk2C;
    char pad30[4];
    int unk34;
    char pad38[0x24];
    int unk5C;
    int unk60;
    int unk64;
} Unk021bb7d0;

extern Unk021be8c0 data_ov004_021be8c0[][5];
extern int data_ov004_021be694[];
extern Unk021bea50 data_ov004_021bea50[];

extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void func_0202d420(void);
extern int func_0202d370(void);
extern void func_0202e214(int, int);
extern int Script_GetSharedValue(int index);
extern void func_020202fc(int, int);
extern void func_0202d7fc(int a, int b, int c, int d);
extern int func_ov004_021bb7d0(Unk021bb7d0 *self, int arg);
extern void *Script_FindObject(Script *script, int type, int index);
extern int ScriptObject_GetValueThunk(void *object, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);

int func_ov004_021bb840(Unk021bb7d0 *self) {
    Unk021be8c0 *entry = &data_ov004_021be8c0[self->unk18][self->unk14];
    int changed = 0;
    int playing = 0;

    if (entry->unk10 == 10) {
        self->unk2C = 1;
        Sound_PlayEffect(0x42, -1, 0, 1);
        func_0202d420();
        if (func_0202d370() == 4) {
            func_0202e214(0x8f00000, 0x1e);
        }
        func_020202fc(0, Script_GetSharedValue(0) | 0x2000);
    } else if (entry->unk10 == 11) {
        changed = 1;
        self->unk60--;
        if (self->unk60 < 0) {
            self->unk60 = 0x26;
        }
    } else if (entry->unk10 == 12) {
        self->unk60++;
        if (self->unk60 >= 0x27) {
            self->unk60 = 0;
        }
        changed = 1;
    } else if (entry->unk10 == 13) {
        self->unk34 = 0;
        func_020202fc(0, Script_GetSharedValue(0) & ~0x1000);
        func_0202e214(0x8f00000, 0);
        changed = 1;
    } else if (entry->unk10 == 14) {
        self->unk34 = 1;
        self->unk5C = data_ov004_021bea50[data_ov004_021be694[self->unk60]].unk0;
        self->unk64 = 0;
        func_020202fc(0, Script_GetSharedValue(0) | 0x1000);
        func_0202d7fc(self->unk5C, 1, 0, -1);
        changed = 1;
        playing = 1;
    }
    if (changed) {
        func_ov004_021bb7d0(self, playing);
    }
    if (entry->unk4 >= 0) {
        void *object = Script_FindObject(self->script, 5, entry->unk4 + 2);
        int flags = ScriptObject_GetValueThunk(object, 0) | 8;

        ScriptObject_SetValue(object, 0, flags);
    }
    return 1;
}
