typedef struct {
    char pad0[0xc60];
    int unkc60;
} Struct_02096fa8;

extern Struct_02096fa8 data_02096fa8;

int func_020077cc(int bit, int set) {
    if (set) {
        data_02096fa8.unkc60 |= 1 << bit;
    } else {
        data_02096fa8.unkc60 &= ~(1 << bit);
    }
    return 1;
}
