typedef unsigned char u8;

typedef struct {
    char pad0[0x458];
    int unk458;
    int unk45C;
} Ov000State;

typedef struct {
    u8 unk0;
    u8 unk1;
} Struct_021c7c14;

extern Ov000State data_ov015_0226b4a8;
extern const Struct_021c7c14 data_ov000_021c7c14[];

extern int func_02018b28(int arg0);
extern int func_ov015_02266284(int x, int y);
extern u8 func_ov015_02264dec(int row, int column);

int func_ov000_021c26d8(void) {
    int area = func_02018b28(0) - 1;
    int spot = func_ov015_02264dec(area, func_ov015_02266284(data_ov015_0226b4a8.unk458 >> 13, data_ov015_0226b4a8.unk45C >> 13));
    int i = 1;

    while (area != data_ov000_021c7c14[i].unk0 || spot != data_ov000_021c7c14[i].unk1) {
        i++;
    }
    return i;
}
