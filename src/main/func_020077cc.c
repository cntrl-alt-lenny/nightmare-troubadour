typedef struct {
    char pad0[0xc60];
    int unkc60;
} Struct_02096fa8;

extern Struct_02096fa8 gSave;

int func_020077cc(int bit, int set) {
    if (set) {
        gSave.unkc60 |= 1 << bit;
    } else {
        gSave.unkc60 &= ~(1 << bit);
    }
    return 1;
}
