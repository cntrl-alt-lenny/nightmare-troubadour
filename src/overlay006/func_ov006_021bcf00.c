typedef struct {
    char pad0[0x50];
    int unk50;
    void *unk54;
    void *unk58;
    char pad5C[0x18];
    int unk74;
} UnkStruct;

extern int * func_ov006_021bce90(UnkStruct *self, void *a, int b);

void *func_ov006_021bcf00(UnkStruct *self, int arg) {
    return func_ov006_021bce90(self, self->unk50 == 0 ? self->unk54 : self->unk58, arg);
}
