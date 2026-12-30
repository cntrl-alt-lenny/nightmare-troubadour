typedef struct {
    void *unk0;
} UnkStruct;

extern int func_0201efbc(void *);
extern int func_ov007_021b6fdc(UnkStruct *, int);

int func_ov007_021b7c38(UnkStruct *self) {
    if (self->unk0 != 0) {
        func_0201efbc(self->unk0);
        self->unk0 = 0;
    }
    func_ov007_021b6fdc(self, 0);
    return 1;
}
