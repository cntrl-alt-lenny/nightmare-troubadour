typedef unsigned char u8;

typedef struct {
    u8 pad0[0x458];
    int unk458;
    int unk45C;
} Ov000State;

extern Ov000State data_ov015_0226b4a8;

void func_ov015_02261580(int *x, int *y) {
    *x = data_ov015_0226b4a8.unk458;
    *y = data_ov015_0226b4a8.unk45C;
}
