typedef unsigned int u32;

typedef struct {
    unsigned char pad0[0xd74];
    u32 unkd74_0 : 1;
    u32 unkd74_1 : 4;
    u32 unkd74_5 : 4;
    int unkd74_9 : 8;
    u32 unkd74_17 : 15;
} UnkStruct_0227c6c8;

extern UnkStruct_0227c6c8 data_ov011_0227c6c8;
extern int func_ov011_0226815c(int param0, int param1, int param2);

int func_ov011_02268128(void) {
    return func_ov011_0226815c(data_ov011_0227c6c8.unkd74_1, data_ov011_0227c6c8.unkd74_5, data_ov011_0227c6c8.unkd74_9);
}
