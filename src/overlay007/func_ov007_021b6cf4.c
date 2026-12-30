typedef struct {
    void *unk0;
} UnkStruct;

extern int func_0201efbc(void *);
extern int func_ov007_021b692c(UnkStruct *, int);
extern int func_0202e214(int, int);

int func_ov007_021b6cf4(UnkStruct *self) {
    if (self->unk0 != 0) {
        func_0201efbc(self->unk0);
        self->unk0 = 0;
    }
    func_ov007_021b692c(self, 0);
    func_0202e214(0x8f00004, 0);
    return 1;
}
