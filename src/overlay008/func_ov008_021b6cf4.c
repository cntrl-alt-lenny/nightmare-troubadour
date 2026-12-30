typedef struct {
    void *unk0;
} UnkStruct;

extern void func_0201efbc(void *);
extern void func_0202e214(int, int);

int func_ov008_021b6cf4(UnkStruct *self) {
    if (self->unk0 != 0) {
        func_0201efbc(self->unk0);
        self->unk0 = 0;
    }
    func_0202e214(0x8f00000, 0);
    func_0202e214(0x8f00001, 0);
    return 1;
}
