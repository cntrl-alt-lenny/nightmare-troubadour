typedef struct {
    char pad0[0x14];
    int unk14;
} Unk021bfe0c;

extern char data_ov003_021bb224[];
extern int func_ov003_021b7c10(void *self);

int func_ov005_021bfe0c(Unk021bfe0c *self) {
    if (self->unk14 != 0) {
        func_ov003_021b7c10(data_ov003_021bb224);
    }
    return 1;
}
