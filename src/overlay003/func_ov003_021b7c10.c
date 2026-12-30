typedef struct {
    char pad0[0x64];
    int unk64;
    char pad68[4];
    int unk6C;
    char pad70[0x14];
    int unk84;
    int unk88;
    int unk8C;
    int unk90;
} UnkStruct;

extern int func_ov003_021b7718(UnkStruct *self);
extern int func_ov003_021b7460(UnkStruct *self, int);

int func_ov003_021b7c10(UnkStruct *self) {
    if (self->unk84 > self->unk88) {
        func_ov003_021b7718(self);
    }
    if (self->unk64 != 0 && self->unk6C != 0) {
        func_ov003_021b7460(self, self->unk90);
    }
    return 1;
}
