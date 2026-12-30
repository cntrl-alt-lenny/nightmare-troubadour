typedef struct {
    char pad0[0x24];
    int *unk24;
    int unk28;
    int unk2C[5];
    int unk40[10];
} UnkStruct;

extern int func_ov007_021b7040(UnkStruct *self);

int func_ov007_021b7124(UnkStruct *self) {
    int i;
    int j;
    int again;

    for (i = 0; i < 5; i++) {
        do {
            again = 0;
            self->unk2C[i] = self->unk24[func_ov007_021b7040(self) % self->unk28];
            for (j = 0; j < i; j++) {
                if (self->unk2C[j] == self->unk2C[i]) {
                    again = 1;
                    break;
                }
            }
        } while (again);
    }
    return 1;
}
