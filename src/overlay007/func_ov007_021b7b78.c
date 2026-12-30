typedef struct {
    int unk0;
    int state;
    int unk8;
    int timer;
    char pad10[0x14];
    int *unk24;
    int unk28;
    int unk2C[5];
    int unk40[10];
} UnkStruct;

extern int func_ov007_021b7860(UnkStruct *self);
extern int func_ov007_021b7560(UnkStruct *self);
extern int func_ov007_021b7204(UnkStruct *self);

int func_ov007_021b7b78(UnkStruct *self) {
    switch (self->state) {
    case 0:
        if (self->timer == 3) {
            func_ov007_021b7860(self);
            self->state = 1;
            self->timer = 0;
        }
        break;
    case 1:
        func_ov007_021b7560(self);
        if (self->unk8 != 0) {
            self->unk8 = 0;
            self->state = 2;
            self->timer = 0;
        }
        break;
    case 2:
        func_ov007_021b7204(self);
        if (self->unk8 != 0) {
            self->unk8 = 0;
            self->state = 1;
            self->timer = 0;
        }
        break;
    case 3:
        return 0;
    }
    self->timer++;
    return 1;
}
