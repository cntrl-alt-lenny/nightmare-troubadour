typedef unsigned int u32;

typedef struct {
    u32 unk0 : 19;
    u32 unk0_19 : 8;
    u32 unk0_27 : 5;
} Entry;

extern Entry *func_ov000_021bc934(int id);

u32 func_ov000_021bc8bc(int id, int index) {
    return func_ov000_021bc934(id)[index].unk0_19;
}
