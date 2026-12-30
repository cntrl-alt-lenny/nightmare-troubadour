typedef struct {
    char pad0[0x5fc];
    int unk5fc;
} Struct_02096fa8;

extern Struct_02096fa8 data_02096fa8;
extern void *func_02019a88(void);

/* The result of func_02019a88 is not used here. */
void func_02018af0(int count) {
    func_02019a88();
    data_02096fa8.unk5fc += count;
}
