typedef struct {
    int unk0;
    int unk4;
} UnkStruct;

typedef struct {
    char pad0[0x94];
} Unk_021bb224;

extern Unk_021bb224 data_ov003_021bb224;
extern int func_ov003_021b7c10(void *);

int func_ov004_021bdb44(UnkStruct *self) {
    if (self->unk4 != 0) {
        func_ov003_021b7c10(&data_ov003_021bb224);
    }
    return 1;
}
