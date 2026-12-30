typedef struct {
    unsigned char pad0[0x3c0];
    int unk3c0;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);
extern int func_ov000_021c3fa8(int arg0, int arg1);

int func_02013e34(void) {
    UnkStruct_02019a88 *work = func_02019a88();

    work->unk3c0 = func_ov000_021c3fa8(1, 8);
    return 1;
}
