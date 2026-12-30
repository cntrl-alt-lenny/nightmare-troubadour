typedef struct {
    char pad0[0x10];
    int unk10;
} Unk021bfe0c;

extern char data_ov003_021bb224[];
extern int func_ov003_021b7c10(void *self);

int func_ov010_021bf4e4(Unk021bfe0c *self) {
    if (self->unk10 != 0) {
        func_ov003_021b7c10(data_ov003_021bb224);
    }
    return 1;
}
