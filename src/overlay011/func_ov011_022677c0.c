typedef unsigned int u32;

typedef struct {
    unsigned char pad0[0xd74];
    u32 unkd74_0 : 1;
    u32 unkd74_1 : 4;
    u32 unkd74_5 : 4;
    u32 unkd74_9 : 23;
} UnkStruct_0227c6c8;

extern UnkStruct_0227c6c8 data_ov011_0227c6c8;
extern void func_ov011_022677e8(int param0, int param1);

void func_ov011_022677c0(void) {
    func_ov011_022677e8(data_ov011_0227c6c8.unkd74_1, data_ov011_0227c6c8.unkd74_5);
}
