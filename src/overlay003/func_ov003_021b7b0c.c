typedef unsigned short u16;

typedef struct Script Script;

typedef struct {
    int unk0;
    Script *unk4;
    int unk8;
    char unkC[0x58];
    int unk64;
    char pad68[8];
    int unk70;
    char pad74[0xc];
    int unk80;
    char pad84[0xc];
    int unk90;
} UnkStruct;

typedef struct {
    char pad0[0x44];
    u16 unk44;
} Unk02094c60;

extern const char data_ov003_021b9aec[];
extern Unk02094c60 data_02094c60;
extern int sprintf(char *dst, const char *fmt, ...);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int func_ov003_021b7154(UnkStruct *self);
extern int func_ov003_021b7570(UnkStruct *self, int);
extern int func_ov003_021b7794(UnkStruct *self);
extern int func_ov003_021b7890(UnkStruct *self);

int func_ov003_021b7b0c(UnkStruct *self, int card) {
    char *name;

    if (self->unk80 != card) {
        self->unk80 = card;
        name = self->unkC;
        sprintf(name, data_ov003_021b9aec, self->unk70 == 0 ? self->unk80 : 0);
        ScriptObject_SetValue(Script_FindObject(self->unk4, 3, 2), 0, 0x40);
        func_ov003_021b7890(self);
        func_ov003_021b7794(self);
        if (self->unk70 == 0) {
            if (self->unk64 != 0) {
                func_ov003_021b7570(self, 0);
            }
            func_ov003_021b7154(self);
        } else {
            self->unk90 = 0;
        }
    } else if (self->unk90 != 0 && (data_02094c60.unk44 & 0x300)) {
        Sound_PlayEffect(0x35, -1, 0, 1);
        if (self->unk70 == 0 && self->unk64 != 0) {
            func_ov003_021b7570(self, 1);
        }
    }
    return 1;
}
