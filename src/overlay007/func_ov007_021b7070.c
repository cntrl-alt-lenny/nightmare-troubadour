typedef struct {
    char pad0[0x24];
    int *unk24;
    int unk28;
    int unk2C[5];
    int unk40[10];
} UnkStruct;

extern int func_ov007_021b7040(UnkStruct *self);

int func_ov007_021b7070(UnkStruct *self) {
    int i;
    int j;
    int again;
    int count;

    for (i = 0; i < 10; i++) {
        do {
            again = 0;
            self->unk40[i] = func_ov007_021b7040(self) % 5;
            count = 0;
            for (j = 0; j < i; j++) {
                if (self->unk40[j] == self->unk40[i]) {
                    count++;
                }
            }
            if (count >= 2) {
                again = 1;
            }
        } while (again);
    }
    return 1;
}
