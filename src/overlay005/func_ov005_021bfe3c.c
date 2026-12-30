typedef struct Script Script;
typedef struct UnkStruct_021bb224 UnkStruct_021bb224;

typedef struct {
    Script *script;
    int unk4;
    int unk8;
    int unkc;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
} UnkStruct;

extern UnkStruct_021bb224 data_ov003_021bb224;
extern char data_0208daf0[];

extern int Script_GetSharedValue(int index);
extern int func_0201efbc(void *ptr);
extern int func_ov005_021bfcd8(UnkStruct *self, int show);
extern Script *func_0201f130(void *entry);
extern int Script_Start(Script *script);
extern int func_ov005_021bfd54(UnkStruct *self, int arg1, int arg2);
extern int func_ov003_021b7a10(UnkStruct_021bb224 *self, int show);
extern int func_ov003_021b7a7c(UnkStruct_021bb224 *self, int arg1);
extern int func_ov003_021b7e18(UnkStruct_021bb224 *self);
extern int func_ov003_021b7af0(UnkStruct_021bb224 *self, int value);
extern int func_ov003_021b7b0c(UnkStruct_021bb224 *self, int card);
extern int func_ov003_021b7c5c(UnkStruct_021bb224 *self);
extern int func_0201eda0(void);
extern int func_ov003_021b7e5c(UnkStruct_021bb224 *self, int value);

int func_ov005_021bfe3c(UnkStruct *self) {
    UnkStruct_021bb224 *view = &data_ov003_021bb224;
    int value;

    switch (self->unk4) {
    case 0:
        if (self->unk8 == 6) {
            self->unk4 = 1;
            self->unk8 = 0;
        }
        break;
    case 1:
        if (self->script != 0) {
            if ((Script_GetSharedValue(0) & 4) == 0) {
                func_0201efbc(self->script);
                self->script = 0;
                self->unk20 = 0;
                func_ov005_021bfcd8(self, 0);
            } else if (self->unkc == 3) {
                func_ov005_021bfcd8(self, 1);
            }
        } else {
            if ((Script_GetSharedValue(0) & 4) != 0) {
                self->script = func_0201f130(data_0208daf0);
                Script_Start(self->script);
                value = self->unk20;
                self->unk20 = 0;
                func_ov005_021bfd54(self, value, 0);
                func_ov005_021bfcd8(self, 0);
            }
            self->unkc = 0;
        }
        if (self->unk14 != 0) {
            if ((Script_GetSharedValue(0) & 8) == 0) {
                func_ov003_021b7a10(view, 0);
                func_ov003_021b7a7c(view, 0);
                func_ov003_021b7e18(view);
                self->unk1c = 0;
                self->unk14 = 0;
            } else {
                if (self->unk10 == 10) {
                    func_ov003_021b7a10(view, 1);
                    func_ov003_021b7a7c(view, 1);
                }
                self->unk18 += 2;
                if (self->unk18 > 0x1f) {
                    self->unk18 = 0x1f;
                }
                func_ov003_021b7af0(view, self->unk18);
                func_ov003_021b7b0c(view, self->unk1c);
                func_ov003_021b7c5c(view);
            }
        } else {
            if (func_0201eda0() > 0 && (Script_GetSharedValue(0) & 8) != 0) {
                func_ov003_021b7e5c(view, 3);
                func_ov003_021b7af0(view, 0);
                func_ov003_021b7a10(view, 0);
                func_ov003_021b7a7c(view, 0);
                func_ov003_021b7b0c(view, self->unk1c);
                func_ov003_021b7c5c(view);
                self->unk14 = 1;
                self->unk18 = 0;
            }
            self->unk10 = 0;
        }
        self->unkc++;
        self->unk10++;
        break;
    case 2:
        return 0;
    }
    self->unk8++;
    return 1;
}
