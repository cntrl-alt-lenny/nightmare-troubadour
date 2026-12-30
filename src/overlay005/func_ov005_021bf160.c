typedef struct {
    void *unk0;
} UnkStruct;

extern void func_0201efbc(void *);
extern void func_ov005_021beb4c(UnkStruct *, int);

int func_ov005_021bf160(UnkStruct *self) {
    if (self->unk0 != 0) {
        func_0201efbc(self->unk0);
        self->unk0 = 0;
    }
    func_ov005_021beb4c(self, 0);
    return 1;
}
