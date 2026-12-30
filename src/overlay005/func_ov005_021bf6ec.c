typedef struct Script Script;

typedef struct {
    Script *script;
    int unk4;
    int unk8;
    char padc[0x36c];
    int unk378;
    char pad37c[8];
    int unk384;
} UnkStruct;

typedef struct Unk021c0ef4 Unk021c0ef4;

extern Unk021c0ef4 data_ov005_021c0ef4;
extern int func_ov005_021bf4cc(UnkStruct *self);
extern int func_0201f454(UnkStruct *self);
extern int func_0201edf0(Script *script);
extern int func_ov005_021bf3d8(UnkStruct *self);
extern int func_ov005_021bf1e8(UnkStruct *self);
extern int func_ov005_021bfd54(Unk021c0ef4 *self, int arg1, int arg2);
extern void func_020202fc(int, int);

int func_ov005_021bf6ec(UnkStruct *self) {
    switch (self->unk4) {
    case 0:
        if (self->unk8 == 3) {
            func_ov005_021bf4cc(self);
            self->unk4 = 1;
            self->unk8 = 0;
        }
        break;
    case 1:
        if (func_0201f454(self) == 0) {
            self->unk4 = 2;
            self->unk8 = 0;
        }
        break;
    case 2:
        if (func_0201edf0(self->script) == 0) {
            self->script = 0;
            self->unk4 = 4;
            self->unk8 = 0;
        } else {
            func_ov005_021bf3d8(self);
            if (self->unk384 != 0) {
                self->unk4 = 3;
                self->unk8 = 0;
            }
        }
        break;
    case 3:
        func_ov005_021bf1e8(self);
        if (self->unk8 >= 8) {
            func_ov005_021bfd54(&data_ov005_021c0ef4, self->unk378, 0);
            self->unk384 = 0;
            self->unk4 = 2;
            self->unk8 = 0;
        }
        break;
    case 4:
        self->unk4 = 5;
        self->unk8 = 0;
    case 5:
        return 0;
    }
    func_020202fc(6, self->unk4);
    self->unk8++;
    return 1;
}
