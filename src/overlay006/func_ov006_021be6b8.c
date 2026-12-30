typedef struct {
    void *unk0;
    char pad4[0x4c];
    int unk50;
} UnkStruct;

extern void func_0201efbc(void *ptr);
extern int func_ov006_021bd004(); /* defined without parameters, but the caller passes the state */
extern void func_ov006_021bc970(UnkStruct *self, int arg1);

int func_ov006_021be6b8(UnkStruct *self) {
    if (self->unk0 != 0) {
        func_0201efbc(self->unk0);
        self->unk0 = 0;
    }
    self->unk50 = 0;
    func_ov006_021bd004(self);
    self->unk50 = 1;
    func_ov006_021bd004(self);
    func_ov006_021bc970(self, 0);
    return 1;
}
