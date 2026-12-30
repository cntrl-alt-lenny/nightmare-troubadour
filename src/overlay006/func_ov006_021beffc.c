typedef struct {
    void *unk0;
} UnkStruct;

extern void func_0201efbc(void *);
extern void func_ov006_021beb94(UnkStruct *, int);

int func_ov006_021beffc(UnkStruct *self) {
    if (self->unk0 != 0) {
        func_0201efbc(self->unk0);
        self->unk0 = 0;
    }
    func_ov006_021beb94(self, 0);
    return 1;
}
