typedef struct {
    int unk0;
    int unk4;
    int unk8;
} UnkState;

extern void func_ov003_021b6be8(UnkState *self);
extern int func_ov003_021b6720(UnkState *self);

int func_ov003_021b6e88(UnkState *self) {
    switch (self->unk4) {
    case 0:
        if (self->unk8 == 3) {
            func_ov003_021b6be8(self);
            self->unk4 = 1;
            self->unk8 = 0;
        }
        break;
    case 1:
        if (func_ov003_021b6720(self)) {
            self->unk4 = 2;
            self->unk8 = 0;
        }
        break;
    case 2:
        if (self->unk8 > 10) {
            self->unk4 = 1;
            self->unk8 = 0;
        }
        break;
    case 3:
        return 0;
    }
    self->unk8++;
    return 1;
}
