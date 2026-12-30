typedef struct {
    int unk0;
    int unk4;
} UnkStruct;

extern char data_ov003_021bb224[];
extern void func_ov003_021b7a10(void *, int);
extern void func_ov003_021b7e18(void *);

int func_ov004_021bdc8c(UnkStruct *self) {
    if (self->unk4 != 0) {
        func_ov003_021b7a10(data_ov003_021bb224, 0);
        func_ov003_021b7e18(data_ov003_021bb224);
    }
    return 1;
}
