typedef struct {
    unsigned char pad0[0x201c];
    int unk201c[4];
} Struct_02094f64;

extern Struct_02094f64 data_02094f64;

void func_020075e4(void) {
    Struct_02094f64 *p = &data_02094f64;
    int i;

    for (i = 0; i < 4; i++) {
        p->unk201c[i] = -1;
    }
}
