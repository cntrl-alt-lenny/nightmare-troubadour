typedef unsigned int u32;

typedef struct {
    char pad0[4];
    u32 pad4 : 3;
    u32 unk4_3 : 1;
} Struct_02096fa8;

extern Struct_02096fa8 data_02096fa8;

int func_ov020_0226ac7c(void *unused, int x) {
    if (data_02096fa8.unk4_3) {
        return x >= 208;
    }
    return x < 48;
}
